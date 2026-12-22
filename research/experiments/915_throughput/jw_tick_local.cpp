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
AI VI qu(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI ft(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned m7(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool d9(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI unsigned long long tk(){return __builtin_ia32_rdtsc();}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
#else
AI VI qu(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI ft(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned m7(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool d9(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI unsigned long long tk(){return 0;}AI void ftz(){}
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
#define E static
#define L const
#define Zg ;for(
#define K continue;
#define M unsigned
#define D uint32_t
#define H float
#define Zl vector
#define Zm size_t
#define Zn uint64_t
#define Zo false;
#define Y ;if(
#define Zq i=0;i
#define V auto
#define J [505]
#define U s.p
#define Zu begin()
#define Zv struct
#define Zw void
#define Zx u=0;u<N;u++)
#define Zy memcpy(
#define Zz inline
#define Z0 push_back(
#define Z1 elapsed()
#define Z2 qj[j]
#define Z3 qd&s
#define Z4 bool
#define Z5 __builtin_shuffle
#define Z6 Z Zq
#define O R Zo
#define Z8 Z j=0;j
#define F ){S
#define Ya L Z3,L qv&m
#define Yb Z3,L qv&m
#define Yc L Z3
#define Yd Z k=0;k
#define Ye S a=m.a,b=m.b,c
#define Yf R true;
#define Yg Zl<S
#define W s.PO
#define C ;Z
#define Yj (S a,S b)
#define Yk -numeric_limits<X>::infinity()
#define Yl Z k
#define Ym s.PP
#define Yn __builtin_convertvector
#define Yo [&](S
#define Yp L S
#define Yq s.zd
#define T ){if(
#define Ys else
#define Yt 524287)
#define Yu while(IN[IP]>='0'&&IN[IP]<=
#define Yv a=m.a,b=m.b,c
#define Yw sizeof
#define Yx S a
#define Yy E Zz
#define Yz (VF*)
#define Y0 Z j
#define Y1 Z w=0;w<WN;w++
#define Y2 Z6<N;i++
#define Q min(
#define Y4 alignas(32
#define Y5 break;
#define I ;S
#define Y7 ;}if(
#define Y8 ;fill_n
#define Y9 .size()
#define Xa resize
#define P max(
#define Xc E Zw
#define Xd E S
#define Xe Z8<N;j++
#define Xf constexpr
#define Xg E X
#define Xh empty()
#define Xi U[k]
#define Xj Z6<n;i++
#define Xk 131071)
#define Xl .001*s.qm
#define Xm assign(
#define Xn int16_t
#define Xo second
#define Xp s,m)
#define Xq >>19)*.000002
#define Xr clamp(
#define Xs Ys if(
#define Xt Z v=0;v<N;v++
#define Xu >>17)
#define Xv [512]
#define B ;X
#define Xx s.at
#define Xy nth_element
#define Xz short
#define X0 L H
#define X1 Yq[v]
#define X2 m.c
#define X3 ;Yd<N;k++
#define X4 &65535
#define X5 qh.qn
#define X6 M long long
#define X7 x=U[a],y=U
#define X8 m.a
#define X9 Yw(S)
#define Va X z2,X qg,X
#define Vb *s.qm-0.002*rv
#define Vc data()
#define Vd (IN[IP++]-'0')
#define Ve while(
#define Vf s.zt
#define Vg L X
#define Vh N;k++
#define Vi U[i]
#define Vj X qg,X qb
#define Vk copy_n
#define Vl (S)
#define Vm template
#define Vn zg.ql
#define Vo r.ql
#define Vp k+1]
#define Vq IN[IP]==
#define Vr u][v]
#define Vs i][j]
#define Vt Yo i,S j
#define Vu qh.qs[u]
#define Vv r=0;r<qT;r
#define Vw )C a=0;a<N;
#define Vx p6.end(),greater<H>())
#define Vy zg.qs()
#define Vz m.xa
#define V0 __builtin_ctzll
#define V1 Yy Z4
#define V2 .clear()
#define V3 *Yz(m
#define V4 >>32)
#define V5 m.b
#define V6 Zg Zm
#define V7 m.dC
#define V8 qc::qt
#define V9 Z6<N;++i
#define Ua v=0;v<N;++v
#define Ub {0,1,2,3,4,5,6
#define Uc tk()
#define Ud swap
#define Ue N-1
#define Uf X2+1
#define Ug Gi+=m.pe;s.Ei+=m.pg
#define Uh 1.0
#define Ui __builtin_ctz
#define Uj qs()
#define Uk end()
#define Ul )K X
#define Um memset
#define Un F u
#define Uo L Yg>
#define Up RNG&zg
#define Uq s.q9+=V7;s.Ug;s.k5(
#define Ur s.q9
#define Us L VF*
#define Ut Yl=a;k
#define Uu qg,qb,zb-1)){kn.wb
#define Uv qp(s);
#define Uw S((
#define Ux E Xf S
#define Uy hi[v]
#define Uz v:z9[u]
#define U0 C w=0;w
#define U1 Z a=0;a
#define U2 lo[v]
#define U3 zj(0,Ue)
#define U4 ;R
#define U5 >>19)
#define U6 p[k]
#define U7 hi[u]
#define U8 Zl<H>
#define U9 s,zg,m
#define Wa s.qm*.001
#define Wb v=0;Yu'9')v=v*10
#define Wc x=U[p1],y=U[p2
#define Wd E Z4
#define We L VI
#define Wf Z2]
#define Wg qg,qb
#define Wh ja.q7
#define Wi W[b]-W[a]
#define Wj Ym[b]-Ym[a]
#define Wk ph[x]+vp[y]
#define Wl char
#define Wm L D qR=0x1FFFFu;m.pe=Uw n1&qR
#define Wn 0;X
#define Wo =Vl zi()
#define Wp (k+1)*G.KS]
#define Wq y==x||y==x+1)O
#define Wr Yj{R(a<0||b<0)
#define Ws (Zm
#define Wt ){X
#define Wu ;}Zw
#define Wv ;}Ys
#define Ww (VI)
#define Wx i++)
Zv RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Uj{s^=s<<13;s^=s>>7;s^=s<<17;R s;}X h3(){R(Uj>>11)*(Uh/9007199254740992.0);}S ql(S n){R Vl(((Uj V4*(Zn)(D)n)V4;}};E L Wl*envs(L Wl*k,L Wl*d){L Wl*v=getenv(k)U4 v?v:d;}E Zl<Wl>IN;E Zm IP=0;Xc fh(){IN.Xa(1<<22);Zm j8=0 Zg;;T j8==IN Y9)IN.Xa(IN Y9*2);Zm r=fread(IN.Vc+j8,1,IN Y9-j8,stdin)Y r==0)Y5 j8+=r;}IN.Xa(j8);IN.Z0 0);}Xc u0(){Ve IN[IP]&&(Vq' '||Vq'\n'||Vq'\r'||Vq'\t'||Vq'\v'||Vq'\f'))IP++;}E ll zi(){u0();ll Wb+Vd;R v;}E D vv(){u0();D Wb+(D)Vd;v*=1000;if(Vq'.'){IP++;D zm=100;Yu'9'){v+=zm*(D)Vd;zm/=10;}}R v;}Xg w3(){u0()B Wb+Vd Y Vq'.'){IP++B f=0.1;Yu'9'){v+=Vd*f;f*=0.1;}}R v;}Xd N;E ll L0,qP;E Zl<X>Qv;E Zl<ll>qQ,x0,dn;E Zl<D>SR;E Zl<Yg>>z9,jk;E Yg>lo,hi;Xg j9,qB;Yy D sr Wr?0u:SR[Ws)a*N+b];}Yy X sv Wr?0.0:(X)(SR[Ws)a*N+b]&0x1FFFFu)*0.001;}Yy X rv Wr?0.0:(X)(SR[Ws)a*N+b]Xu*0.001;}Yy X wr(X G){R qB==0?0.0:log(P j9+G,1e-12));}Xg qx=Uh;Yy X wt(X G,X qm,X dG T qB==0)R 0.0;if(qm>Uh||j9+G+dG<Uh)R wr(G+dG)-wr(G)B x=dG*qm;if(x>=0.05||x<=-0.05)R wr(G+dG)-wr(G)U4 x*(Uh-x*(0.5-x*(Uh/3.0-x*0.25)));}Yy X u1(X z Wt zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t w4=(int32_t)(12102203.0f*(H)zc+1064986823.0f);H r;Zy&r,&w4,Yw r)B v=z>-20.0?(X)r:0.0;R z>=0.0?Uh:v;}Wd x4;E ll jl;E ll x5(Uo&p){ll h4=0,c=jl;Z a:p){c+=x0[a]*h4;h4+=qQ[a];}R c;}Xc yu(Uo&p,ll&Gi,ll&Ei){Gi=Ei=0;Yd+1<Vh){D v=SR[Ws)U6*N+p[Vp];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xc dq(Uo&p,X&G,X&qN){ll Gi,Ei;yu(p,Gi,Ei);G=(X)Gi*0.001;qN=(X)Ei*0.001;}Xg ds(Uo&p Wt G,qN;dq(p,G,qN)U4 wr(G)-(X)x5(p)/(X)qP-0.002*qN;}Wd zf(Uo&p T(S)p Y9!=N)O Yg>zd(N,-1)X3 T U6<0||U6>=N||zd[U6]!=-1)O zd[U6]=k;}Z Zx{if(zd[u]<lo[u]||zd[u]>U7)O Z Uz)if(zd[u]>=zd[v])O}Yf}Zv e8{S o,p;Xn e,l;};E e8 yv J;E Yg>p7;Xd kw=0;E Zl<Zn>kx,kr;V1 w5 Yj{R(kx[Ws)a*kw+(b>>6)]>>(b&63))&1ULL;}V1 w6 Yj{L Zn*da=&kr[Ws)a*kw],*ab=&kx[Ws)b*kw]U0<kw;++w)if(da[w]&ab[w])Yf O}V1 p8 Yj{R a!=b&&!w5(a,b)&&P lo[a]+1,lo[b])<=Q hi[a]+1,hi[b])&&!w6(a,b);}CW Xc ka(){Yg>ky(N,0)C Zx Z Uz)ky[v]++;p7 V2;Yg>st;Z Zx if(!ky[u])st.Z0 u);Ve!st.Xh Un=st.back();st.pop_back();p7.Z0 u)C Uz)if(--ky[v]==0)st.Z0 v);}S qS=(N+63)/64;kw=qS;Zl<Zn>w7(Ws)N*qS,0),cv(Ws)N*qS,0)C i=Ue;i>=0;i--Un=p7[i]C Uz){w7[Ws)u*qS+v/64]|=1ULL<<(v%64)U0<qS;w++)w7[Ws)u*qS+w]|=w7[Ws)v*qS+w];}}Y2 F v=p7[i]C u:jk[v]){cv[Ws)v*qS+u/64]|=1ULL<<(u%64)U0<qS;w++)cv[Ws)v*qS+w]|=cv[Ws)u*qS+w];}}kx=cv;kr=w7;V yw=[&](L Zl<Zn>&bs,S u){Yg>vq;Z w=0;w<qS;w++){Zn x=bs[Ws)u*qS+w];Ve x F b=V0(x);vq.Z0 w*64+b);x&=x-1;}}R vq;}C round=0;round<4;round++){Z4 js=Zo Z i=Ue;i>=0;i--Un=p7[i];Yg>d=yw(w7,u)Y d.Xh)K Yg>hs;Z v:d)hs.Z0 Uy);sort(hs.Zu,hs.Uk)I qi=U7 V6 k=0;k<hs Y9;k++)qi=Q qi,hs[k]-Vl(k+1))Y qi<U7){U7=qi;js=true;}}Y2 F v=p7[i];Yg>a=yw(cv,v)Y a.Xh)K Yg>ls;Z u:a)ls.Z0 lo[u]);sort(ls.rbegin(),ls.rend())I qi=U2 V6 k=0;k<ls Y9;k++)qi=P qi,ls[k]+Vl(k+1))Y qi>U2){U2=qi;js=true;}}if(!js)Y5}}Wd fi(L Zl<Wl>&kz,S qy,Yg>*vq=nullptr){Yg>ky(N,0)C Zx if(!kz[u])Z Uz)ky[v]++;Zl<Yg>>u2(N+1);priority_queue<pair<S,S>,Zl<pair<S,S>>,greater<pair<S,S>>>p9;V yx=Yo v,S k T U2<=k)p9.push({Uy,v});Ys u2[U2].Z0 v);}C Zx if(!kz[u]&&ky[u]==0)yx(u,qy)C k=qy;k<Vh){Z v:u2[k])p9.push({Uy,v});u2[k]V2 Y p9.Xh)O V[h,v]=p9.top();p9.pop()Y h<k)O if(vq)vq->Z0 v)C w:z9[v])if(--ky[w]==0)yx(w,k+1);}Yf}Vm<class w8,class dw>E Yg>jt(w8 k2,dw dx){Yg>k3(N),bd(N),vw;Zl<Wl>kz(N)C Ua){k3[v]=jk[v]Y9;++bd[Uy
];}Yd<N;++k F qn=0,w9=k Zg;w9<N;++w9){qn+=bd[w9]Y qn>=w9-k+1)Y5}S qi=-1,zs=k?vw.back():-1;X zq=Yk C Ua T kz[v]||k3[v]||U2>k||Uy>w9||Uy<k Ul x=k2(zs,v)Y x>zq){qi=v;zq=x;}}if(qi<0)R{};vw.Z0 qi);kz[qi]=1;--bd[hi[qi]]C v:z9[qi])--k3[v];dx(qi);}R vw;}E Yg>k4(L function<X(S,S)>&k2){R jt(k2,[]Vl{});}E Yg>pd(Uo&fj){Yg>ua(N)X3)ua[fj[k]]=k;R k4(Yo,S v){R-(X)ua[v];});}Xg kb=Uh;Yy X cw Yj{R sv(a,b)-0.002*kb*rv(a,b);}Xg jm(S v){R qQ[v]==0?1e18:(X)x0[v]/(X)qQ[v];}HX E D qe J J;Zv e9{S v;e9(ll x=0):v(S(x)){}operator ll()L{R v;}};Zv qd{Yg>p,zd;e9 PO[520],PP[520];D zt Xv={};ll q9=0,Gi=0,Ei=Wn G=0,qN=0,qm=Uh;Zw k5(){G=(X)Gi*0.001;qN=(X)Ei*0.001;qm=(j9+G>=Uh)?(Uh/(j9+G)):2.0 Wu xx(Uo&rb){p=rb;zd.Xm N,0);U3;q9=x5(p);yu(p,Gi,Ei);k5()Wu zj(Yx,S c){Ut<=c;k++){zd[U6]=k;PO[Vp=PO[k]+qQ[U6];PP[Vp=PP[k]+x0[U6];}Yl=P a-1,0);k<=c;k++)u3(k)Wu u3(S k Un=U6;zt[u]=k+1<N?qe[u][p[Vp]:0;}X qD()L{R wr(G)-(X)q9*qx-0.002*qN;}S at(S k)L{R(k<0||k>=N)?-1:U6;}};Zv qv{S xa=0,a=0,b=0,c=0,pe=0,pg=0,j=0;ll dC=0;};Yy Zw xq(Yc,qv&m F Yv=X2;S pa=Xx(a-1),x1=U[a],xb=U[b-1],y1=U[b],yc=U[c],nc=Xx(c+1);D o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wm)+(n2&qR)+(n3&qR))-Uw o1&qR)+(o2&qR)+(o3&qR));m.pg=Uw n1 Xu+(n2 Xu+(n3 Xu)-Uw o1 Xu+(o2 Xu+(o3 Xu);ll OA=Wi,PA=Wj,OB=W[c+1]-W[b],PB=Ym[c+1]-Ym[b];V7=OB*PA-OA*PB;}V1 qk(Ya F Yv=X2,dy=b-a,dz=c-b+1;if(dy<=dz){Ut<b;k++)Z y:z9[Xi]F q=Yq[y]Y q>=b&&q<=c)O}}Ys{Yl=b;k<=c;k++)Z x:jk[Xi]F q=Yq[x]Y q>=a&&q<b)O}}Yf}V1 vr(Ya F Yv=X2,dy=b-a,dz=c-b+1;Ut<b;k++)if(k+dz>hi[Xi])O Yl=b;k<=c;k++)if(k-dy<lo[Xi])O R qk(Xp;}Yy Zw u4(Yb F*p=U.Vc+X8,x=V5-X8,y=Uf-V5,t J Y x<y){Zy t,p,X9*x);memmove(p,p+x,X9*y);Zy p+y,t,X9*x)Wv{Zy t,p+x,X9*y);memmove(p+y,p,X9*x);Zy p,t,X9*y);}s.zj(X8,X2);}Yy Zw vx(Yc,qv&m F p1=X8,p2=X2;S Wc],a=Xx(p1-1),b=U[p1+1],c=U[p2-1],d=Xx(p2+1);D o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wm)+(n2&qR)+(n3&qR)+(n4&qR))-Uw o1&qR)+(o2&qR)+(o3&qR)+(o4&qR));m.pg=Uw n1 Xu+(n2 Xu+(n3 Xu+(n4 Xu)-Uw o1 Xu+(o2 Xu+(o3 Xu+(o4 Xu);ll OM=W[p2]-W[p1+1],PM=Ym[p2]-Ym[p1+1];V7=(qQ[y]-qQ[x])*PM+qQ[y]*x0[x]+OM*x0[x]-qQ[x]*x0[y]-OM*x0[y];}V1 x6(Ya F p1=X8,p2=X2,Wc]C z:z9[x]F q=Yq[z]Y q>p1&&q<=p2)O}Z z:jk[y]F q=Yq[z]Y q>=p1&&q<p2)O}Yf}V1 ju(Ya F p1=X8,p2=X2,Wc]Y hi[x]<p2||lo[y]>p1)O R x6(Xp;}Yy Zw wu(Yb){Ud(U[X8],U[X2]);s.zj(X8,X2);}Yy S ub(Up T N<=1)R 1;Zn r=Vy;D rc=(D)(r V4,rd=(D)r;S lim=(rd<3435973837u)?Q Ue,12):(Ue)U4 1+Vl(((Zn)rc*(D)lim)V4;}E Zl<Yg>>ze;E Yg>uc,kl;Xg ph J,vp J,qo J J,jh,u5,k6;Xd zb;Xg bg J J,cx;E ll d3 J J;Xd d4 J,ma J;Xc u6(){Z Zx{S l=0,n=0;ll a J;Xt)if(u!=v T w5(u,v)||Uy<=lo[u])++l;Xs!w5(v,u)&&U2<U7)a[n++]=qQ[v]*x0[u]-qQ[u]*x0[v];}sort(a,a+n);ll*p=d3[u];p[l]=0;Yd<n;++k)p[l+Vp=p[l+k]+a[k]I x=d4[u]=P l,lo[u]),y=ma[u]=Q l+n,U7);ll xd=*min_element(p+x,p+y+1)C k=x;k<=y;k++)U6-=xd;}Z Zx Xt F l=P d4[u],d4[v]-1),r=Q ma[u],ma[v]-1)Y l>r){bg[Vr=1e5;K}V f=Yo k){R d3[u][k]+d3[v][Vp;};Ve l<r F m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Ys r=m;}bg[Vr=qx*f(l);}}Xc jo(X t){jh=.72;u5=.55;k6=.48;zb=4;Z u=0;u<N;++u)Z Ua)qo[Vr=p8(u,v)?sv(u,v)*t-.002*rv(u,v)-cx*bg[Vr:-1e9;Z z6=0;z6<zb;++z6){V9 Wt qi=-1e6,Xo=qi;Z8<N;++j Wt q=z6%2?qo[j][i]-ph[j]:qo[Vs-vp[j]Y q>qi)Xo=qi,qi=q;Xs q>Xo)Xo=q Y7 qi<-10)qi=0;if(Xo<-10)Xo=qi;X&x=z6%2?vp[i]:ph[i];x=.55*x+.45*(u5*Xo+(1-u5)*qi);}}}Xc jv(Yc){Z z6=0;z6<2;++z6)
{V9 Wt qi=-1e6;Z8<N;++j T Yq[z6%2?i:j]==1+Yq[z6%2?j:i]Ul q=z6%2?qo[j][i]-ph[j]:qo[Vs-vp[j];qi=P q,qi)Y7 qi<-10 Ul&x=z6%2?vp[i]:ph[i];x=(x+qi)*.5;}}}Xc zz(){ze.Xm N,{}Vw++a){V&jg=ze[a]C b=0;b<N;++b)if(p8(a,b))jg.Z0 b)I qn=Q 24,S(jg Y9));partial_sort(jg.Zu,jg.Zu+qn,jg.Uk,Yo x,S y){R qo[a][x]-jh*vp[x]>qo[a][y]-jh*vp[y];});jg.Xa(qn);}uc.Xm(Zm)N*24,0);kl.Xm N,0 Vw++a){kl[a]=Vl ze[a]Y9;copy(ze[a].Zu,ze[a].Uk,uc.Zu+Ws)a*24);}}Zv ud{S qs J[16];M Wl cy J[16][16],jd J[16];Zw vy(){Y2)Z8<qn;j++F n=0;Yd<qn;k++)if(qs[i][k]>=0&&qs[i][k]!=qs[Vs)cy[Vs[n++]=k;jd[Vs=n;}}S ue(S i,S j,M uf F n=jd[Vs;R n?cy[Vs[(uf*n)>>8]:j;}S qn=0,qj=Wn ks[16]{};Zw d5(Yc,X k7 T qn==16 F bh=0,d6=-1,mc=0;S re[16]{};Yd<Ue;++k){V jg=qs[Xi];Z8<16;j++)re[j]+=jg[j]==U[Vp;}Z6<16;i++T re[i]>d6)d6=re[i],bh=i;if(ks[i]<ks[mc])mc=i;}qj=d6*10>=N*9?bh:mc;if(k7<ks[qj])R;}ks[qj]=k7;V9)qs[Vi][qj]=Xx(i+1);qj=(qj+1)&15;qn=Q qn+1,16);vy();}};E ud qh;Xd zk J,zp J;Xd ug J,x7 J,na;Xd cz,pk;Xg c2,yy;Xc kc(Yc,Up T N<4)R;Xg ev J,md J;Z6+1<N;++i F a=Vi,b=U[i+1];ev[i]=sv(a,b)Vb(a,b)I me=0;Z8<X5;j++)me+=qh.qs[a][j]==b;ug[a]=me;ev[i]+=c2*(.001+40*s.qm)*me/16.;md[i]=ev[i];}na=0;ug[U.back()]=0;Xe)if(ug[j]<cz)x7[na++]=j;S c3=((Ue)*58)/100;Xy(md,md+c3,md+(Ue))B thr=md[c3]I qy=0;V9 T i+1==N||ev[i]<thr||i-qy+1>=16||!Vn(16)){Yl=qy;k<=i;++k){zk[Xi]=i-k+1;zp[Xi]=k-qy+1;}qy=i+1;}}}Xd uh J,xy=0;Xg yz J;Xc k8(Yc){E pair<X,S>xg J;S n=0;Yd+1<N;++k F a=Xi,b=U[Vp B v=sv(a,b)Vb(a,b);xg[n++]={v-P v,yz[a])-k6*vp[b],a};}xy=P 1,Q n,N/10));Xy(xg,xg+xy-1,xg+n);Z6<xy;++i)uh[i]=xg[i].Xo;}Wd pl(Yc,Up,qv&m,M qf=0){Zn r0=Vy;D b0=(D)(r0 V4,b1=(D)r0;if(N>=5&&b0<(qf?3650722201u:2018634629u)F x=Vl(((Zn)b1*(D)N)V4,y;{Yp xb=Yq[uh[((b1>>16)*(D)xy)>>16]],h5=-Vl((xy!=0)&((b1&0xFFFFu)<16384u));x=(xb&h5)|(x&~h5);}Yp px=U[x];L D cs=Q qf?qf:24u,(D)kl[px]);Zn r1=Vy I pn=0;if(qf&&X5>=4&&(r1 V4<1073741824u F v=qh.qs[px][Vn(X5)]Y v<0)O y=X1;}Xs!cs||(D)(r1 V4<687194767u)y=Vl(((Zn)(D)r1*(D)N)V4;Ys{D k1=1u+(D)(((Zn)(D)r1*cs)V4 I y4=uc[Ws)px*24+Vn(Vl k1)];y=Yq[y4&0xFFFF];pn=y4>>16 Y7 Wq Zn r2=Vy I rg=(qf||(D)(r2 V4<2576980378u)?Q 6,N):N;S kd=1+Vl(((Zn)(D)r2*(D)rg)V4;L Z4 lt=x<y;Z4 sd=(r2&1ULL)!=0;if(pn&&((r2>>40)&3ULL))sd=(pn==2)Y qf&&((r2>>42)&7ULL)<3ULL F rh=sd?zk[U[y]]:zp[px];kd=rh;}S a1=sd?x+1:P 0,x-kd+1),b1p=sd?y:x+1,c1=sd?Q Ue,y+kd-1):y-1;S b2=sd?Q x,y+kd):P y+1,x-kd+1);Vz=0;X8=lt?a1:y;V5=lt?b1p:b2;X2=lt?c1:x;xq(Xp;Yf}if(N>=3&&b1<1073741824u F p1=Vn(N),d=1+ub(zg),p2=p1+d;if(p2>=N)O Vz=1;X8=p1;X2=p2;V5=-1;vx(Xp;Yf}D rl=(D)(Vy V4 I j8=1+(rl>=2362232013u)+(rl>=3435973837u)Y rl>=3951369912u)j8=4+Vn(5)I d=ub(zg),i=Vn(N);L Z4 fw=(Vy&1ULL)!=0;Vz=0;X8=fw?i:i-d;V5=fw?i+j8:i;X2=fw?i+j8+d-1:i+j8-1;if(X8<0||V5<=X8||X2<V5||X2>=N)O xq(Xp;Yf}V1 ri(Yc,Up,qv&m,S km,S ui){Zn r=Vy I x=Vn(N),y Y(r&7)<2&&xy)x=Yq[uh[Vn(xy)]]I u=U[x]Y(r&24)&&kl[u])y=Yq[uc[24*u+Vn(1+Vn(Q 12,kl[u])))]X4];Xs(r&32)&&X5>=4 F v=Vu[Vn(X5)]Y v<0)O y=X1 Wv y=Vn(N)Y Wq Yx=Q x+1,y),c=P x+1,y)I p=1+Vn(km),q=1+Vn(km)Y(r&192)==0)p=zk[U[y]],q=zp[u]Y((r>>12)&15)<(M)ui)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wv b=a+p,d=c+q;if(a<0||b>=c||d>N)O Vz=2;X8=a;V5=b;X2=d-1;m.j=c;V bi=Vt F x=Xx(i-1),y=Xx(j-1),v=Xx(i),w=Xx(j);D l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.pe+=Uw t&Xk+(z&Xk)-Uw l&Xk+(h&Xk);m.pg+=Uw t Xu+(z Xu)-Uw l Xu+(h Xu);};bi(a,c);bi(b,d);V7=(W[d]-W[b])*(Ym[c]-Ym[a])-(Ym
[d]-Ym[b])*(W[c]-W[a]);Yf}V1 uj(Ya F Yv=m.j,d=Uf;Ut<b;k++)Z v:z9[Xi])if(X1>=b&&X1<d)O Yl=c;k<d;k++)Z v:jk[Xi])if(X1>=b&&X1<c)O Yf}V1 mf(Ya F Yv=m.j,d=Uf;Ut<b;k++)if(k+d-b>hi[Xi])O Yl=c;k<d;k++)if(k+a-c<lo[Xi])O S xz=d-c-(b-a)Y xz)Yl=b;k<c;k++)if(k+xz<lo[Xi]||k+xz>hi[Xi])O R uj(Xp;}Xc wv(Yb F Yv=m.j,d=Uf;S uk J;V p=U.Vc;copy(p+a,p+b,uk);copy(p+c,p+d,uk+(b-a));memmove(p+a+(d-c),p+b,(c-b)*X9);copy(uk,uk+(b-a),p+d-(b-a));copy(uk+(b-a),uk+(b-a)+(d-c),p+a);s.zj(a,d-1);}V1 xr(Ya){R Vz==2?mf(Xp:Vz==0?vr(Xp:ju(Xp;}Yy Zw zx(Yb T Vz==2)wv(Xp;Xs Vz==0)u4(Xp;Ys wu(Xp;Uq);}Yy X x8(Ya,S mg,X qg=Uh T mg==0)R-(X)V7*qx;Vg v=wt(s.G,s.qm,(X)m.pe*0.001)-qg*(X)V7*qx-(X)m.pg*2e-6;R(Ur+V7>qP&&V7>0)?Yk:v;}Xg k9(Yc,Up,S mg Wt vz=0;S d7=0;Z it=0;it<4000&&d7<600;it++){qv m Y!pl(U9)Ul d=x8(s,m,mg)Y d<0&&isfinite(d)){vz+=-d;d7++;}}R d7?(vz/d7)/0.9:1e-6;}E qd xs;Xg ke=Yk;Xc qp(Yc T Ur>qP)R;X f=s.qD()Y f>ke){ke=f;xs=s;}}Xc ul(Z3,Up,X q6){qd va=s;X T0=k9(s,zg,0),qL=T0,z2=Uh/qL,qy=Z1 Zg long it=0;Ur>qP;it++T(it&255)==0 Wt t=Z1 Y t>q6)Y5 X q4=(t-qy)/P 1e-9,q6-qy);qL=T0*pow(1e-4,q4);z2=Uh/qL;}qv m Y!pl(U9)Ul d=x8(s,m,0)Y d<0&&zg.h3()>=u1(d*z2))K if(!xr(Xp)K zx(Xp Y Ur<va.q9)va=s;}s=std::move(va);}Zv qc{Ux qz=1000000;Z4 z8=Zo S q7=0,q5 J={},qO[520],zn J;Y4)Xn fk[528]{},fl[528]{},qo[528]{};Zw d8(Yc){Yd<N;++k F&w=zn[Xi];w=Xr w+(qO[k]?2:-1),4,20);}xx(s);Yd<N;++k)q5[Vp=q5[k]+qO[k];q7=q5[N];}Xd qt(S v,S k){R P{0,U2-k,k-Uy})Wu kt(Yc,S k F v=Xi;fk[k]=U2-k;fl[k]=k-Uy;qo[k]=zn[v];qO[k]=qo[k]*qt(v,k)Wu xx(Yc){Yd<N;++k)kt(s,k);}S xe(L qv&m)L{R q7?q5[Uf]-q5[X8]:0;}S u7(Yx,S b,S e)L{E L VH id=Ub,7,8,9,10,11,12,13,14,15};VH vz{},h6{};V u8=[](L Xn*p)AL{VH v;Zy&v,p,Yw v)U4 v;}C r=0;r<2;r++){L Xz sh=r?a-b:e-b;Yp to=r?e:b;Z i=r?b:a;i<to;i+=16){VH x=u8(fk+i)-sh,y=u8(fl+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}Y i+16>to)d&=id<Xz(to-i);h6|=d>8;vz+=d*u8(qo+i)Y7!d9(h6))R qz Y7 d9(vz))R 0;VI t=(Ww vz<<16>>16)+(Ww vz>>16)U4 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qG=Xz __attribute__((__vector_size__(16)));Vm<class u9>Z4 er(S xh,S to,S sh,S&q8,u9&x9)L{if(xh>to)Yf S i=xh;E L qG id=Ub,7};qG vz{},nb{};V u8=[](L Xn*p){qG v;Zy&v,p,Yw v)U4 v;}Zg;i<=to;i+=8){qG x=u8(fk+i)-Xz(sh),y=u8(fl+i)+Xz(sh);qG d=x>y?x:y;d=d>nb?d:nb;if(i+7>to)d&=id<=Xz(to-i);qG jw=d>Xz(8)Y __builtin_memcmp(&jw,&nb,Yw jw))O vz+=d*u8(qo+i);}q8+=vz[0]+vz[1]+vz[2]+vz[3]+vz[4]+vz[5]+vz[6]+vz[7]U4!x9(q8);}Vm<class u9>S ji(Ya,S vs,u9 x9)L{if(z8)R 0;L Ye=X2;if(Vz==2 F j=m.j,d=c+1,z=-vs Y!er(a,b-1,d-b,z,x9)||!er(j,c,a-j,z,x9)||!er(b,j-1,d-j-b+a,z,x9))R qz;R z Y7 Vz F X7[c],u=qt(x,c),v=qt(y,a)Y P u,v)>8)R qz;R qo[a]*u+qo[c]*v-qO[a]-qO[c]Y7 fl[a]+c-b+1>8||fk[b]+b-a>8)R qz;Yp z=u7(a,b,c+1)U4 z==qz?z:z-vs Wu jp(Ya,S q8 T z8)R;Yp bj=q7;q7+=q8;Yp a=X8,c=X2;if(Vz==1){kt(s,a);kt(s,c)Wv Ut<=c;++k)kt(s,k)Y q7){Yl=bj?a:0;k<=(bj?c:Ue);++k)q5[Vp=q5[k]+qO[k]Y bj&&q8)Yl=c+2;k<=Vh)q5[k]+=q8;}}};Xg c4;E Vg um=0.253,c5=1.29,ya=1.16;E Vg rj=2.4;Xc mh(Yc,S u F i=Yq[u],qn=Wn r=1./(.001+38*Q.01,s.qm))B xg[24],zm=0.002+100.0*s.qm;S*jg=uc.Vc+24*u;Z v:ze[u]F j=X1,p=Xx(j-1)B u3=sv(u,v)Vb(u,v),rn=sv(p,v)Vb(p,v)I dv=V8(v,i+(i<j)),du=V8(u,j-(i<j));ll et,eu;if(i<j){ll om=W[j]-W[i+1],pm=Ym[j]-Ym[i+1];et=qQ[v]*pm-x0[v]*om;eu=om*x0[u]-pm*qQ[u]Wv{ll om1=W[i+1]-W[j+1],pm1=Ym[i+1]-Ym[j+1],om2=W[i]-W[j],pm2=Ym[i]-Ym[j];et=om1*x0[v]-pm1*qQ[v];eu=qQ[u]*pm2-x0[u]*om2;}X c6=zm*Q 0.5,0.06
*dv)+Xr 0.65*X(et)*qx,-0.5*zm,2.0*zm)B c7=zm*Q 0.5,0.06*du)+Xr 0.65*X(eu)*qx,-0.5*zm,2.0*zm)I y4=((c6<=c7?2:1)<<16)|v;X y5=p<0?0:rn-ph[p]B zq=u3-c4*bg[Vr-k6*y5-(1-k6)*vp[v]*jh-Q c6,c7)-zm*(0.25*abs(i-j)/N)Y p>=0)zq-=yy*zm*(ug[p]/16.0)Y v==ze[u].front())zq+=.35*zm;X z=u3*r,h7=z-(vp[v]+ph[u])*r,di=abs(i+1-j),ro=r*bg[Vr B pu=eu*(r*qx),pv=et*(r*qx)B vb=Xr Q pu+.1*du,pv+.1*dv),-1.,3.)B ja=.29*Q 8.,.2*Q du,dv))-.74*Q 1.,.2*du)-.54*Q 1.,.2*dv)B jb=1.9*z+3.02*h7-1.16*P 0.,h7)-1.18*y5*r-1.37*Q 1.,ro);jb+=ja-.4*Q 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==ze[u].front());jb-=c5*(p>=0?ug[p]/16.:0.);jb-=ya*(.39*Xr pu,-1.,3.)+.25*Xr pv,-1.,3.)-.24*Xr Q pu,pv),-1.,2.)+.71*vb+.51*Xr vb,0.,2.));zq=(1.-um)*zq*(r*4.9)+um*jb-rj*(i+1==j)I k=qn++;Ve k&&xg[k-1]<zq){xg[k]=xg[k-1];jg[k]=jg[k-1];--k;}xg[k]=zq;jg[k]=y4;}}Xg jx(Yc Wt vz=0.0;Z Ua)vz+=abs(X(qQ[v])*Ym[N]-X(x0[v])*W[N])*qx;R Xr 0.003*N/(vz+0.1),0.45,4.0);}Xd pq J[32],mi[25][32];Xc mj(S u,M sh F cs=Q sh,(M)kl[u]);Z6<32;++i F h=mi[cs][i];pq[u][i]=cs?uc[u*24+h]:u;}}Xc ml(M sh){Z6<=N;Wx qe[i][N]=qe[N][i]=0;Yl=1;k<=24;++k Wt c8=0,g=0;S j=0;Z i=1;i<=k;++i)g+=Uh/i;Z6<k;++i){c8+=g/k;g-=Uh/(i+1);Ve j<32&&(j+.5)<32*c8)mi[k][j++]=i;}}Z u=0;u<N;++u){mj(u,sh)C Ua)qe[Vr=(sr(u,v)&Xk+((sr(u,v)Xu<<19);}}Xd mm=2,rp=6,mo=3;V1 c9(Yc,Up,qv&m){Zn r=Vy I u=Uw Zn(D(r))*N)V4 Y S(r>>56&15)<pk&&na)u=x7[((r>>16 X4)*na)>>16];Xs(r&3)==0&&xy)u=uh[((r>>16 X4)*xy)>>16]I id=0,x=Yq[u],e=pq[u][(r>>35)&31]I v=e X4;if(Uw r>>47)&7)<mm&&X5>=4){id=((r>>56)*X5)>>8;v=Vu[id]Y v<0||Xx(x+1)==v){id=qh.ue(u,id,(r>>4)&255);v=Vu[id]Y v<0)O}e=v;}S y=X1 Y Wq Z4 jc=x<y;Z4 zo=((e>>16)&&((r>>40)&3))?Z4(e Xu:Z4(r>>42&1)I kd=1+Uw(r>>50 X4)*rp)>>14)Y Uw r>>43)&7)<mo)kd=zo?zk[v]:zp[u];{if(zo?(x+S(jc)<U2-8||x+S(jc)>Uy+8):(y-S(jc)<lo[u]-8||y-S(jc)>U7+8))O}if(!(e>>16)&&mm>S(r>>47&7)&&X5>=4 F bk=id;kd=1;if(zo){Ve y+kd<N&&qh.qs[U[y+kd-1]][bk]==U[y+kd])++kd Wv{Ve x>=kd&&qh.qs[U[x-kd]][bk]==U[x+1-kd])++kd;}}S z=zo?y+kd:x+1-kd;Yx=X8=jc?Q x+1,P 0,z)):y;S b=V5=jc?(zo?y:x+1):Q x,P y+1,z))I c=jc?P y,Q N,z)):x+1;X2=c-1;S i=a?U[a-1]:N,j=U[b-1],k=U[c-1],A=U[a],qO=U[b],qM=c==N?N:U[c];D g=qe[i][qO]+qe[j][qM]+qe[k][A],h=Vf[i]+Vf[j]+Vf[k];m.pe=S(g&Yt-S(h&Yt;m.pg=S(g U5-S(h U5;V7=(W[c]-W[b])*(Wj)-(Ym[c]-Ym[b])*(Wi);Yf}Xd ku J[6],xc J,ga;Xg gb,je;E Xn vc J J;Yy S vd(Yc,Yx,S c Un=U[a-1],v=U[c-1],X7[c]U4 vc[u][y]+vc[v][x]-vc[u][x]-vc[v][y];}Xc un(Yc,S u F a=Yq[u]+1,n=0,k[6]Y a<N)Z z=0;z<kl[u];z++F b=Yq[uc[24*u+z]X4]I d=abs(b-a)Y!b||d<2)K S v=U[b-1],X7[b]I A=V8(x,b)+V8(y,a)I qP=V8(u,b-1)+V8(v,a-1)I g=vd(s,a,b)-S(gb*28000*(X(d)/N+.16*Q 9,Q A,qP))))Y n>=6&&g<=k[5])K S t=Q n,5);Ve t&&k[t-1]<g)k[t]=k[t-1],ku[u][t]=ku[u][t-1],--t;k[t]=g;ku[u][t]=y;n=Q 6,n+1);}xc[u]=n;}V1 gc(Yc,RNG&r,qv&m,S km,S ui Un=Vo(N),x=Yq[u]+1 Y!xc[u]||x>=N)O S y=Yq[ku[u][Vo(1+Vo(xc[u]))]]Y x>y)Ud(x,y)Y!x||x+1>=y)O Yx=0,b=0,c=0,d=Wn qi=-1e99;Z8<ga;j++){Zn w=r.Uj I i=1+Uw(w V4*km)V4 I k=(w&15)<(M)ui?i:1+Uw(w>>8 X4)*km)>>16)I A=x-(w&16?i:0),qM=y-(w&16?k:0),qP=A+i,qO=qM+k Y!A||A<0||qP>=qM||qO>=N)K S f=w&16?vd(s,A,qM):vd(s,qP,qO);ll q9=(W[qO]-W[qP])*(Ym[qM]-Ym[A])-(Ym[qO]-Ym[qP])*(W[qM]-W[A])B q=f-q9*je;if(q>qi)qi=q,a=A,b=qP,c=qM,d=qO,V7=q9 Y7!a)O Vz=2;X8=a;V5=b;X2=d-1;m.j=c;V jy=Vt F x=U[i-1],y=U[j-1],v=Vi,w=U[j];D l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.pe+=Uw t&Xk+(z&Xk)-Uw l&Xk+(h&Xk);m.pg+=Uw t Xu+(
z Xu)-Uw l Xu+(h Xu);};jy(a,c);jy(b,d);Yf}Xg v0[4096];Xd mp,mr;V1 fan(Yc,RNG&r,qv&m,Va gf,X&zr){Zn a=r.Uj,b=r.Uj I u=Uw Zn(D(a))*N)V4 Y S(a>>56&15)<pk&&na)u=x7[((a>>16 X4)*na)>>16];Xs!(a&3)&&xy)u=uh[((a>>16 X4)*xy)>>16]I i=Yq[u]+1,e=pq[u][a>>35&31],v=e X4;if(S(a>>46&7)<mm&&X5>=4){v=Vu[(a>>56)*X5>>8]Y v<0)O e=v;}S j=X1 Y i==j||i-1==j)O Z4 zo=e>>16&&(a>>40&3)?Z4(e Xu:Z4(a>>42&1)Y zo?V8(v,i-(i>j))>8:V8(u,j-(i<=j))>8)O S x=i==N?N:Vi,y=!j?N:U[j-1];ll q=W[j]-W[i],p=Ym[j]-Ym[i]B qK=qx*qg*p,qF=qx*qg*q;S kd=S(a>>43&7)<mo?(zo?zk[v]:zp[u]):1+Uw(a>>50)*mr)>>14)I mn=i<j?(zo?j+1:0):j+1,mx=i<j?(zo?N:i-1):i-1;if(mn>mx)O S k=zo?Q mx,j+kd):P mn,i-kd);D l=qe[Vr,h=Vf[u]+Vf[y];Vg zm=Wa;X th=1/z2,qi=0;S ms=-1;Z t=0;t<mp;t++F w=k+(zo?t:-t)Y w>mx||w<mn)w=zo?mn+t-1:mx-t+1;if(w<mn||w>mx)Y5 S o=w?U[w-1]:N,d=w<N?U[w]:N;D ge=l+qe[y][d]+qe[o][x],vs=h+Vf[o]I dg=S(ge&Yt-S(vs&Yt,dr=S(ge U5-S(vs U5 B xf=v0[b&4095]*th;X z=gf+dg*zm-dr*2e-6-(W[w]-W[i])*qK+(Ym[w]-Ym[i])*qF+xf;if(z>qi){qi=z;zr=xf;ms=w;m.pe=dg;m.pg=dr;Y5}b>>=12 Y7 ms<0)O k=ms;X8=Q{i,j,k});X2=P{i,j,k})-1;V5=i+j+k-X8-X2-1;V7=(W[k]-W[i])*p-(Ym[k]-Ym[i])*q;Yf}Xd uq,ps;Wd rq(Yb,qc&w,X xf,Vj,RNG&r F Yv=Uf;Z4 zw=b-a<c-b;if(Q b-a,c-b)>4||c-a<3)O Zn gg[8]={};V&jg=zw?kr:kx;V jy=Yo v){V*p=&jg[kw*v]C z=0;z<kw;z++)gg[z]|=p[z];}I l=zw?b:a,h=zw?c:b;Yl=zw?a:b;k<(zw?b:c);k++)jy(Xi)I p J,t J,n=0,f=0;Z4 mt=ps&&Vo(16)<ps;S kf=-1;Z d=0;d<h-l;d++F k=zw?l+d:h-d-1,x=Xi;Z4 mv=gg[x>>6]>>(x&63)&1 Y!mv&&mt&&k==kf){mv=true;jy(x)Y7 mv T n>=uq)O t[n++]=x;if(mt&&((zw?zk[x]:zp[x])>1))kf=k+(zw?1:-1)Wv p[a+f++]=x Y7!n||!f)O if(zw){copy(U.Zu+a,U.Zu+b,p+a+f);copy(t,t+n,p+c-n)Wv{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(U.Zu+b,U.Zu+c,p+a+n);}S dg=0,de=0,ji=-w.xe(m),u=Xx(a-1),v=u;ll po=W[a],dc=0;Z i=a;i<=c;i++F x=i==c?Xx(c):p[i],y=Xx(i);D j=sr(u,x),k=sr(v,y);dg+=S(j&Xk-S(k&Xk;de+=S(j Xu-S(k Xu;u=x;v=y;if(i==c)Y5 S d=V8(x,i)Y d>8)O ji+=d*w.zn[x];dc+=(po-W[Yq[x]])*x0[x];po+=qQ[x]Y7 Ur+dc>qP||dg*Xl-de*2e-6-qg*dc*qx+xf<=qb*ji)O copy(p+a,p+c,U.Zu+a);s.zj(a,c-1);Ur+=dc;s.Gi+=dg;s.Ei+=de;s.k5();w.jp(s,m,ji);Yf}Xg y6[65536],bl,v1;Xd gh,bn;Wd mw(Yc,RNG&r,qv&m,Va qb,X&zr F a=(xy&&Vo(4)==0)?(Yq[uh[Vo(xy)]]+1)%N:Vo(N)I j8=Q N-a,Vo(16)<bn?zk[U[a]]:1+Vo(gh))I b=a+j8,X7[b-1],fb=0,fc=N-j8;Z i=a;i<b;i++Un=Vi;fb=P fb,lo[u]-i+a);fc=Q fc,U7-i+a)C v:jk[u])if(X1<a)fb=P fb,X1+1)C Uz)if(X1>=b)fc=Q fc,X1-j8)Y7 fb>fc)O S l=Xx(a-1),h=Xx(b);V zq=Vt){D z=sr(i,j)U4 S(z&Xk*Wa-S(z Xu*2.e-6;}B jh=qg*qx*(Wj),bo=qg*qx*(Wi)B c0=zq(l,x)+zq(y,h)-zq(l,h)-jh*W[a]+bo*Ym[a];M rt=r.Uj X4;X qL=bl/z2,ss=0;S zd=-1;X qi=c0+qL*v1*y6[r.Uj X4]-Q 2.e-3,qb*8)C k=fb;k<=fc+j8;k++T(k>=a&&k<=b)||(k<a?k:k-j8)<fb||(k<a?k:k-j8)>fc)K S i=Xx(k-1),j=Xx(k)B z=zq(i,x)+zq(y,j)-zq(i,j)-jh*W[k]+bo*Ym[k]B nx=y6[(rt+k)X4]*qL;if(z+nx>qi)qi=z+nx,zd=k,ss=nx Y7 zd<0)O X8=Q a,zd);X2=P b,zd)-1;V5=zd<a?a:b;xq(Xp;zr=P 0.,ss);Yf}Xd nd,my J[12],nr J;Xc zu(){Xt F n=Wn ua[12]C Zx{if(qo[Vr<-1e6 Ul x=qo[Vr-jh*ph[u]I t=Q 11,n)Y n==12&&x<=ua[11])K Ve t&&x>ua[t-1])ua[t]=ua[t-1],my[v][t]=my[v][t-1],t--;ua[t]=x;my[v][t]=u;n=Q 12,n+1);}nr[v]=n;}}Xd pt;Xg jq,kg,ur;Xg y7,mz,m0,z3;E array<ll,3>m1[24];Xd zh;Xd ne,ve;Xg y8;Xd fm J J;Xd bp,m2;Vm<class qL,class qG>AL Yy Zw h8(qL*A,S x,S y,S first,S Xo){qL t[528];Yp n=x+y,qS=32/Yw(qL);V zr=[](qL*to,L qL*xh,S n,qL jy)AL{S i=0;qG v Zg;i+qS
<=n;i+=qS){Zy&v,xh+i,32);v+=jy;Zy to+i,&v,32)Y7 i<n T n>=qS){Zy&v,xh+n-qS,32);v+=jy;Zy to+n-qS,&v,32)Wv for(;i<n;Wx to[i]=xh[i]+jy;}};zr(t,A,n,0);zr(A,t+x,y,first);zr(A+y,t,x,Xo);}Yy Zw yb(Z3,qc&w,L qv&m,S q8 T w.z8){zx(Xp;R;}Yp a=X8,x=V5-a,y=Uf-V5,n=x+y,e=a+n,q=Q x,y)I*p=U.Vc Y q<=4){E We id=Ub,7};E L VS is=Ub,7};L Z4 up=x<=y;Yp l=n-q,xh=up?q:-q,first=up?0:q,cn=a+(up?l:0),ru=up?a:V5;Yp dO=up?S(W[a]-W[V5]):S(W[e]-W[V5]),dP=up?S(Ym[a]-Ym[V5]):S(Ym[e]-Ym[V5])I ww[4];Yd<q;k++)ww[k]=p[ru+k]I*L TO=(S*)W+1,*L TP=(S*)Ym+1;V xz=Yo o)AL{Yp k=a+first+o;We in=id<l-o;L VS is2=is<Xz(l-o);V nf=Yo*A,S jy)AL{VI v,w;Zy&v,A+k+xh,32);Zy&w,A+k,32);v=in?v+jy:w;Zy A+k,&v,32);};V ng=[&](Xn*A,S jy)AL{VS v,w;Zy&v,A+k+xh,16);Zy&w,A+k,16);v=is2?v+Xz(jy):w;Zy A+k,&v,16)U4 v;};nf(p,0);nf(TO,dO);nf(TP,dP);ng(w.fk,xh);ng(w.fl,-xh);ng(w.qo,0);}Y up)Z o=0;o<l;o+=8)xz(o);Ys Z o=(l-1)&~7;o>=0;o-=8)xz(o)I uo=TO[cn-1],up2=TP[cn-1];Yd<q;k++){Yp v=ww[k],z=cn+k;L V&f=yv[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fk[z]=f.e-z;w.fl[z]=z-f.l;w.qo[z]=w.zn[v];}Ut<e;k++)Yq[U6]=k Wv{S*z=p+a,t J Y x<y){Zy t,z,X9*x);memmove(z,z+x,X9*y);Zy z+y,t,X9*x)Wv{Zy t,z+x,X9*y);memmove(z+y,z,X9*x);Zy z,t,X9*y);}ll o=W[a],r=Ym[a]C k=a;k<e;k++F v=U6;V&z=yv[v];X1=k;W[Vp=o+=z.o;Ym[Vp=r+=z.p;w.fk[k]=z.e-k;w.fl[k]=k-z.l;w.qo[k]=w.zn[v];}}S bj=w.q7;w.q7+=q8;if(bj||w.q7 F qy=bj?w.q5[a]:0;Ut<e;k+=8){VS u,v,c;Zy&u,w.fk+k,16);Zy&v,w.fl+k,16);Zy&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yn(u,VI);Zy w.qO+k,&d,32);}Ut<e;k++)w.q5[Vp=qy+=w.qO[k]Y w.q7 T!bj)fill(w.q5+1,w.q5+a+1,0)Y!bj)fill(w.q5+e+1,w.q5+N+1,qy);Xs q8)Yl=e+1;k<=Vh)w.q5[k]+=q8;}}if(X8)s.u3(X8-1);s.u3(X8+y-1);s.u3(X2);Uq);}Zv v2{S yd J[16],qj=0;Z4 x7=Zo Zw xv(){Z Zx fill_n(yd[u],16,-1)C Zx Z t=0;t<X5;t++F v=Vu[t]Y v>=0)yd[v][t]=u;}}Zv ni{S i,j,k;}I gi(Yc,S g,ni*rx,S cp T!x7||X5<4)R 0;Yp u=U[g-1],v=U[g]I m=0,l=0,r=0,vs[4],vq[4],t=qj;V nj=Vt,S k T i<j?(k<i||k>j):(k>j&&k<i))rx[m++]={i,j,k};}Y++qj>=X5)qj=0;V jy=Vt,S t F a=U[i-1],b=U[j]I h=i-1,k=j+1;h=P 0,i-zp[a]),k=Q N,j+zk[b]);nj(i,j,k);nj(i,j,h);};Xf S wx=2;Z z=0;z<X5;z++){t=(t+1==X5?0:t+1);Yx=yd[v][t],b=Vu[t]Y a==u||b==v)K S i=a==-1?-1:Yq[a]+1,j=b==-1?-1:Yq[b]Y i==-1&&j==-1)K Z4 p=l<wx&&a!=-1&&i!=g+1,q=r<wx&&b!=-1&&j+1!=g;Z x=0;x<l;x++)if(vs[x]==a)p=Zo Z x=0;x<r;x++)if(vq[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nj(g,j,i)Y p){vs[l++]=a;jy(i,g,t)Y7 q){vq[r++]=b;jy(g,j,t)Y7 l>=wx&&r>=wx)Y5}R m;}}zy;Zv Tide{S at=2048,gj[32768]I xv(ll c,ll g,ll e)L{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;R t>>49;}Z4 bq(Ya,X jz)L{R at-gj[xv(Ur+V7,s.Gi+m.pe,s.Ei+m.pg)]<=32 Wu kh(Yc){gj[xv(Ur,s.Gi,s.Ei)]=++at;}}ye;Xd br[24][3],bt[24][3];Zv ry{X zl=0,yf=0,j2,ko,j3,xd=0,rr[506],bb[506];H rf[506],bf[506];Zw xx(){zl=0 Wu jp(Yc,X q4){j2=Xl;ko=.001+38*Q.01,s.qm)B xl J;Vk(ph,N,rr);Vk(vp,N,bb);rr[N]=bb[N]=-1e9;Yd<Ue;k++Un=Xi,v=U[Vp;M e=Vf[u];xl[k]=ph[u]+vp[v]-(e&Yt*j2+(e Xq;}S x=Ue-P 1,N/32);Xy(xl,xl+x,xl+Ue)B h=xl[x]+.035*ko Y!xd)xd=h;Ys xd+=.22*(h-xd);yf=P.03*ko,xd);zl=.855;zl*=Xr.958-q4,0.,.16)*6.25;j3=.70*ko;Z u=0;u<=N;u++)rf[u]=H(rr[u]-yf),bf[u]=H(bb[u]);}Zz H cq(S u,S v,D e)L{X z=rr[u]+bb[v]-(e&Yt*j2+(e Xq;R H(zl*Xr z-yf,0.,j3));}Zz X y9(S x,S y,S z,S A,S qP,S qM,D e,D f,D g,D h,D i,D j)L{R cq(x,qP,e)+cq(y,qM,f)+cq(z,A,g)-cq(x,A,h)-cq(y,qP,i)-cq(z,qM,j);}
Zz X jy(Ya)L{if(!zl||Vz)R 0.;Ye=X2;S x=a?U[a-1]:N,y=U[b-1],z=U[c],A=U[a],qP=U[b],qM=c+1<N?U[c+1]:N;R y9(x,y,z,A,qP,qM,qe[x][qP],qe[y][qM],qe[z][A],Vf[x],Vf[y],Vf[z]);}}z4;Zv bu{Zv Way{Xz a,b;S fn;};Zv rz{Way fd[2];};rz r3 J J;Zv wa{Xz i,j,x,y;};wa kh(Ya,S g F l=X8,c=V5,h=Uf;S xe=g==l?h:g==c?l:c,gk=g==l?c:g==c?h:l;Yx=U[g-1],b=U[g],x=Xx(xe-1),y=Xx(gk)U4{(Xz)a,(Xz)b,(Xz)x,(Xz)y}Wu wb(wa u T x4)Ud(u.i,u.j),Ud(u.x,u.y);V&h=r3[u.i][u.j]I n=2;S k=0;Ve k<n-1&&(h.fd[k].a!=u.x||h.fd[k].b!=u.y))k++Zg;k;k--)h.fd[k]=h.fd[k-1];h.fd[0]={u.x,u.y,ye.at};}S fo(Yc,S g,v2::ni*cp,S tc F a=U[g-1],b=U[g];V&h=x4?r3[b][a]:r3[a][b]I n=2;Z v=0;v<n;v++){V q=h.fd[v]Y!q.fn)Y5 S x=q.a,y=q.b;if(x4)Ud(x,y)I i=x<0?0:Yq[x]+1,j=y<0?N:Yq[y]Y i==g||j==g)K V jy=Yo p,S q,S k T p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)R;if(p<q?(p<k&&k<q):(k<=q||k>=p))R;if(k==q||k==p)R;cp[tc++]={p,q,k};}Y j<N)jy(g,j,i);Xs i>0)jy(i,g,j);}R tc;}}kn;E X6 TS[12];E long TN[12];Zv Memo{Zv Cell{M xg;S fn;H us;}gl[65536];M vt(Ya){M x=U[X8]*509+U[V5],y=U[X2]*509+U[V5-1];M z=(Xx(X8-1)+1)*509+Xx(Uf)+1;R x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gm;Xd jr;Wd kv;Ux gn=5;Wd xm(Z3,qc&w,L qv&m,X us,Vj,S zb T zb==zh)kv=false,jr=8;TN[0]++;X6 q0=Uc,q1;M xv=gm.vt(Xp;V&m3=gm.gl[xv>>16];H nk=us;if(m3.fn&&m3.xg==xv&&ye.at-m3.fn<1024&&us<=m3.us+.024*z3)O S vs=w.xe(m);m1[zb]={Ur,s.Gi,s.Ei};V no=[]Vl{O}I v=w.ji(s,m,vs,no)Y v==w.qz)O q1=Uc;TS[1]+=q1-q0;yb(s,w,m,v);us-=v*qb;q0=Uc;TS[2]+=q0-q1;TN[1]++I nl[3]={X8,X8+Uf-V5,Uf}I g=-1;X gp=1e5;V wc=Yo k T k<=0||k>=N)R;S x=U[k-1],y=Xi;D e=Vf[x]B z=(e&Yt*Xl-.002*((e U5*.001)-ph[x]-vp[y]Y z<gp)g=k,gp=z;}C t=0;t<3;t++F k=nl[t];wc(k);br[zb][t]=Xx(k-1);bt[zb][t]=Xx(k);}Yl=zb+1;k<=zh;k++)Z8<3;j++F x=br[k][j]Y x>=0&&Xx(Yq[x]+1)==bt[k][j])wc(Yq[x]+1)Y7 g>0 Un=U[g-1],v=U[g]I j3=Q kl[u],m2)I n=Q nd,nr[v])B qi=zb?-kg:0.,yg=Wn j4=zb?-kg-mz*z3:0.;X we=zb?m0*z3:0.;qv ut,vf;S gq=N,gs=N;L Z4 pw=zb&&!kv;X Xo=qi,ki=0.;S nm=j3+n;S m4=nm?bp:0;q1=Uc;TS[3]+=q1-q0;v2::ni jd[64]I tc=zy.gi(s,g,jd,gn);tc=kn.fo(s,g,jd,tc);q0=Uc;TS[4]+=q0-q1;Y4)Xd ci[136],cj[136],ck[136]I ns=0;Yp*qK=U.Vc,*qF=Yq.Vc;L e9*TO=W,*TP=Ym;Z t=tc;t--;){V&o=jd[t]Y o.i==o.j||o.i==o.j+1)K ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k Y7 m4 F pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],h9[12]C z0=0;z0<nm;z0++F z=j3==n?(z0>>1)+((z0&1)?j3:0):z0,i=g,j=g;if(z<j3)j=qF[uc[u*24+z]X4];Ys i=qF[my[v][z-j3]]+1;L Z4 in=i>j;Yp a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;h9[z0]=2*Uw i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Z t=0,z=0,kd=1;t<m4;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=P l0[z],k0[z]-kd);ck[ns+1]=Q h1[z],k1[z]+kd);ns+=h9[z]Y++z==nm)z=0,++kd;}}Z t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;q1=Uc;TS[5]+=q1-q0;We qR=Ww{}+524287;X0 sf=Xl,cf=qg*qx,pf=qb,sc=.72*z3,sl=z4.j2,li=z4.j3,st=z4.zl,rm=us;Yp*lk=(Yp*)Vf,*jn=(Yp*)qe;V fp=[](VI x)AL{R Yn(x,VF);};V m5=[&](VI q)AL{VI x=qu(qK,q-(q>0?Ww{}+1:Ww{}))U4 q==0?Ww{}+N:x;};V yh=[&](VI q)AL{VI x=qu(qK,q+(q==N))U4 q==N?Ww{}+N:x;};V wy=[&](VI x,VI y,VI e)AL{VF z=(VF)qu(z4.rf,x)+(VF)qu(z4.bf,y)-fp(e&qR)*sl+fp(Ww((VU)e U5)*2e-6f;z=z>0?z:(VF){}U4 z<li?z:(VF){}+li;};Y4)E H wf[136];E M Wl z6[17];{X0 gp=H(j4)-1e-6f;Z t=0;t<ns;t+=8){We qE=*(VI*)(ci+t),qJ=*(VI*)(cj+t),qT=*(VI*)(ck+t),ew=qE<qJ?qE:qJ,r4=qE+qJ-ew,qH=ew<qT?ew:qT,qO=r4>qT?r4:qT,qM=qE+qJ+qT-qH-qO;VI ok=(qT!=ew)&(qT!=r4)&~((qH==X8)&(qO==Uf
)&(qM==nl[1]))Y!w.z8)ok&=(ft(w.fl,qH)+qO-qM<=8)&(ft(w.fk,qM)+qM-qH<=8);We x1=m5(qE),y1=yh(qE),x2=m5(qJ),y2=yh(qJ),x3=m5(qT),y3=yh(qT);We f1=qu(jn,x1*505+y2),f2=qu(jn,x2*505+y3),f3=qu(jn,x3*505+y1);We l1=qu(lk,x1),l2=qu(lk,x2),l3=qu(lk,x3);L VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);We po=qu(TO,qE),pp=qu(TP,qE);VF m6=rm+fp(Ww(A&(VU)qR)-Ww(qC&(VU)qR))*sf-fp(Ww(A U5-Ww(qC U5)*2e-6f-(fp(qu(TO,qT)-po)*fp(qu(TP,qJ)-pp)-fp(qu(TP,qT)-pp)*fp(qu(TO,qJ)-po))*cf;if(w.q7)m6+=pf*fp(qu(w.q5,qO)-qu(w.q5,qH))Y st){ok&=m6+sc>gp;m6+=st*(wy(x1,y2,f1)+wy(x2,y3,f2)+wy(x3,y1,f3)-wy(x1,y1,l1)-wy(x2,y2,l2)-wy(x3,y3,l3));}*Yz(wf+t)=m6;z6[t>>3]=m7(ok&(m6>gp));}}q0=Uc;TS[6]+=q0-q1;Z t=0;t<ns;t+=8){for(M f=z6[t>>3];f;f&=f-1 T wf[t+Ui(f)]<=H(j4)-1e-6f)K Yp q=t+Ui(f),i=ci[q],j=cj[q],k=ck[q],a=Q i,j),b=P i,j),qH=Q a,k),qO=P b,k),qM=a+b+k-qH-qO;Yp xi=i?qK[i-1]:N,yi=i<N?qK[i]:N,xj=j?qK[j-1]:N,yj=qK[j],xk=k?qK[k-1]:N,yk=k<N?qK[k]:N;L ll po=TO[i],pp=TP[i];qv h;h.a=qH;h.b=qM;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);D e1=qe[xi][yj],e2=qe[xj][yk],e3=qe[xk][yi],A=e1+e2+e3,qC=Vf[xi]+Vf[xj]+Vf[xk];h.pe=S(A&Yt-S(qC&Yt;h.pg=S(A U5-S(qC U5 B m6=us+h.pe*Xl-.000002*h.pg-h.dC*qg*qx;S d=w.xe(h)B bv=0;if(z4.zl T m6+qb*d+.72*z3<=j4)K m6+=bv=z4.y9(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vf[xi],Vf[xj],Vf[xk])Y7 m6+qb*d<=j4)K X6 q2=Uc I p=w.ji(s,h,d,Yo z){R m6<=qb*z+j4;});TS[8]+=Uc-q2;TN[2]++Y p==w.qz||m6<=qb*p+j4 Ul fu=us+x8(s,h,1,qg)+bv;X jz=fu-qb*p;if(jz<=j4)K array<ll,3>xg{Ur+h.dC,s.Gi+h.pe,s.Ei+h.pg}I ix=zb;Ve ix<=zh&&m1[ix]!=xg)ix++Y ix<=zh)K if(jz>0 T ye.bq(s,h,jz)||!qk(s,h))K TS[7]+=Uc-q0;V bw=kn.kh(s,h,g)Y zb&&jr){--jr;if(xm(s,w,h,p*qb,Uu(bw);Yf}}kn.wb(bw);yb(s,w,h,p);Yf}{V nn=Yo x,S y,D e T x==N||y==N)R 0.;X q=Wk U4 q-(e&Yt*Xl+.002*((e U5*.001);}B cp=P{nn(xi,yj,e1),nn(xj,yk,e2),nn(xk,yi,e3)});jz+=Q we,y7*cp)Y jz<=(pw?Xo:qi))K S x=qK[qH],y=qK[qO-1]Y ne-fm[x][y]<ve)jz-=y8*z3;if(jz<=(pw?Xo:qi)||!qk(s,h))K if(jz>qi T pw)vf=ut,Xo=qi,ki=yg;qi=jz;ut=h;yg=fu;gq=x;gs=y;}Xs h.a!=ut.a||h.b!=ut.b||h.c!=ut.c){vf=h;Xo=jz;ki=fu;}j4=P j4,(pw?Xo:qi)-we);}}}TS[7]+=Uc-q0;if(ut.b){bu::wa fd=kn.kh(s,ut,g)Y xm(s,w,ut,yg,Uu(fd);Yf}fm[gq][gs]=ne;if(vf.b&&!kv){kv=true;bu::wa fd=kn.kh(s,vf,g)Y xm(s,w,vf,ki,Uu(fd);Yf}}}}qv m8;m8.a=X8;m8.c=X2;m8.b=nl[1];m8.dC=-V7;m8.pe=-m.pe;m8.pg=-m.pg;q1=Uc;yb(s,w,m8,-v);TS[2]+=Uc-q1;m3={xv,ye.at,nk};O}Zv m9{S wz=0,n J,zs J;Zw jp(Yc){++wz X3 Un=Xi,v=Xx(k+1)Y n[u]&&zs[u]==v)n[u]++;Ys n[u]=1,zs[u]=v;}}X zl Yj L{R n[a]&&zs[a]==b?Q 1.,X(n[a])/P wz,1)):0.;}}xt;Zv wg{using bx=Zn;Ux qR=3841,qI=8192,qT=12288,qJ=4096;Zv Arc{Xz v,kf;};Zv bz{S r5,qs;X wf;};Zv r6{bx xg;S ta;ll yl;bx ex;};Zv Map{r6 v3[qR+1]I qn=0;S jg[qI]={};Xn first[4][qJ],qs[4][qR+1];Zw xx(){qn=0;Um(jg,0,Yw(jg));Um(first,0,Yw first);}S qj(bx x){M g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Ve jg[g]&&v3[jg[g]].xg!=x)g=(g+1)&(qI-1)U4 g;}S jy(bx x,bx ex=0 F&i=jg[qj(x)]Y!i){i=++qn;v3[i]={x,-1,0,ex}C b=0;b<4;b++){V&w=first[b][(ex>>(b*12))&(qJ-1)];qs[b][i]=w;w=i;}}R i;}}tb[2];bz gt[2][qT];Arc td J[qT];Xn p[qR]J;bx xg Xv,w4[qR],sa J,te[qR]I n=0;S size=3840;X qy=0.283,qs=qy;wg(){RNG r(93979)C z=0;z<512;z++){xg[z]=(r.Uj&~511ull)|z;if(z<505)sa[z]=r.Uj&~(bx(qJ-1)<<((z&3)*12));}}Zw d5(Yc,X q4 T q4<qs||n>=size||n>=qR-1)R;Vk(U.Vc,N,p[n++]);qs+=(.985-qy)/size Wu wh(Z3,X jw,S ym=0,X qg=1.){Vk(U.Vc,N,p[n])I r=n+1-ym Y8(w4,r,0)Y8(te,r,0);Map*x=tb,*y=tb+1;bz*u=gt[0],*v=gt[1];x->xx();x->v3[x->jy(0)].ta=0;u[0]={N,-1,
0}B j2=Wa;X qi=1e-12;S end=-1,r7=-1;X zr=0;V w=[&]Yj{D h=qe[a][b]U4(h&Yt*j2-(h Xq;}I by[qR]X3 T!(k&3)&&Z1>jw)Y5 y->xx();Z8<r;j++F v=p[j+ym][k];w4[j]^=xg[v];te[j]^=sa[v];by[j]=y->jy(w4[j],te[j]);}S q=0;S bk=Xi,yy=k?U[k-1]:N;zr+=w(yy,bk)-W[k]*x0[bk]*qx*qg;Z h=1;h<=x->qn;h++){r6&xh=x->v3[h]Y xh.ta<0)K Z b=0;b<4;b++)Z t=y->first[b][(xh.ex>>(12*b))&(qJ-1)];t;t=y->qs[b][t]){bx q8=xh.xg^y->v3[t].xg;S z=q8&511 Y(z&3)!=b||z>=N||q8!=xg[z]||lo[z]>k||hi[z]<k Ul fu=-1e30;S sb=0;Z i=xh.ta;i>=0;i=u[i].qs Wt f=u[i].wf+w(u[i].r5,z)Y f>fu)fu=f,sb=i;}fu-=xh.yl*x0[z]*qx*qg;r6&to=y->v3[t];to.yl=xh.yl+qQ[z]Y q>=qT)K td[k][q]={(Xz)z,(Xz)sb};v[q]={z,to.ta,fu};to.ta=q;if(t==by[r-1]F zs=k+1<N?U[Vp:N;X f=fu-zr+w(z,zs)-w(bk,zs)Y f>qi)qi=f,end=k,r7=q;}++q;}}if(!q)Y5 Ud(u,v);Ud(x,y)Y7 end<0)R;V py=U;Yl=end;k>=0;k--){V a=td[k][r7];r7=a.kf;py[k]=a.v Y7 zf(py)&&ds(py)>s.qD()+1e-12 T x5(py)<=qP)s.xx(py),Uv Xs qg<2.5&&Z1<jw)wh(s,jw,ym,qg==1.?1.5:2.5);}}};E wg fe;Zv Flow{Zn wi J[8]={};Xn kf J={},vb J={}I wj=Wn yb=1.,r8=1.,uu=1.,uv=-1.;Zw pz(Yc,X qr F r9=0,jy=0,gu=0 X3 Un=Xi,v=k==Ue?N:U[Vp;Zn&jg=wi[u][v/64],h=1ULL<<(v&63);r9+=v!=kf[u];jy+=!(jg&h);jg|=h;gu+=Q 12,abs(vb[u]-k));vb[u]=k;kf[u]=v Y7++wj==1)R;X z=r9+.03*N;yb+=.2*(X(r9)/N-yb);r8+=.2*(jy/z-r8)B tf=Xr gu/(9.*z)-(1.23-.46*qr),-.55,.55);uu=exp(0.5625*tf)B np=r8;if(uv<0&&qr<jq&&qr>=.18&&np<0.07){uv=qr;jq=qr;}}}vu;Zv ti{S yo=1,nq=12,gv=5;S gw=2048,ui=5;X yp=.35,qy=.28;Zv tj{ll q9;X xg;S w9,jz,gx,q8;};Zv ha{tj a[16]I n,nu;Zw cn(tj q F j=n++;Ve j&&a[j-1].xg<q.xg)a[j]=a[j-1],--j;a[j]=q;}};Zv fv{qv m;S hb=0,q8=Wn zq=0,xg=0;};Xg nv(X amp,M uf,S u,S v){R amp*y6[((uf^M(u*509+v))*0x9e3779b9u)>>16];}Z4 nw(Yc,L qc&w,S h,Vj,X xf,X fx,M uf,fv&py){ha jc[41],zw[41]I wk[2]={};Vg j2=Wa;L Z4 b3=j9+s.G>=1.;Yp f=U[h-1],t=U[h];M xd=qe[f][t]C zo=0;zo<2;zo++F n=zo?N-h:h;V ny=zo?zw:jc;Z vg=0;vg<=Q n-1,nq);vg++F i=zo?h+vg:h-vg;S u=zo?Vi:U[i-1]Y V8(u,h-1+zo)>8||(!vg&&yo==2))K V&q=ny[wk[zo]];q.n=0;q.nu=u Y!vg)q.cn({0,0,h,0,0,0});Ys Z j8=1;j8<=Q n-vg,gv);j8++F c=zo?i+j8:i-j8;qv m;X8=zo?h:c;V5=i;X2=(zo?c:h)-1 Y!qk(Xp)Y5 S q8=w.ji(s,m,w.xe(m),[]Vl{O})Y q8==w.qz)K S p=c?U[c-1]:N,d=c<N?U[c]:N;M vs=qe[p][d]+qe[U[i-1]][Vi];M jb=zo?qe[p][t]+qe[U[i-1]][d]:qe[p][Vi]+qe[f][d]I g=S(jb&Yt-S(vs&Yt,r=S(jb U5-S(vs U5;ll b4=(W[Uf]-W[i])*(Ym[i]-Ym[X8])-(Ym[Uf]-Ym[i])*(W[i]-W[X8]);q.cn({b4,g*j2-r*.000002-b4*qg*qx-q8*qb,c,g,r,q8})Y7 q.n)++wk[zo];}}U1<wk[0];a++)Z b=0;b<wk[1];b++){V&x=jc[a];V&y=zw[b]I u=x.nu,v=y.nu Y(u==f&&v==t)||(yo==3&&u!=f&&v!=t))K M e=qe[Vr I g=S(e&Yt-S(xd&Yt,r=S(e U5-S(xd U5 B tl=g*j2-r*.000002+xf;X tn=nv(fx,uf,u,v)B vh=P 0.,py.xg-tn)-tl-1.e-12;Z6<x.n;Wx{V&l=x.a[i]Y b3&&l.xg+y.a[0].xg<vh)Y5 Z8<y.n;j++){V&z=y.a[j]Y b3&&l.xg+z.xg<vh)Y5 qv m;X8=l.w9;X2=z.w9-1;V5=Yq[u]+1;m.j=X1;m.pe=g+l.jz+z.jz;m.pg=r+l.gx+z.gx;V7=l.q9+z.q9;S q8=l.q8+z.q8;X d=x8(s,m,1,qg)-qb*q8;if(d+xf<=0 Ul q7=d+xf+tn;if(q7>py.xg)py={m,h,q8,d,q7},vh=P 0.,py.xg-tn)-tl-1.e-12;}}}R py.hb!=0;}Xc b5(Z3,qc&w,L fv&py){V&m=py.m;S h=py.hb;V b=U.Zu Y V5<h)rotate(b+X8,b+V5,b+h)Y m.j>h)rotate(b+h,b+m.j,b+Uf);s.zj(X8,X2);Uq);w.jp(s,m,py.q8);}Z4 gy(Z3,qc&w,RNG&r,Va qb F h=1+Vo(Ue)Y xy&&Vo(8)<ui)h=Q Ue,Yq[uh[Vo(xy)]]+1);fv a;M uf=r.Uj Y!nw(s,w,h,Wg,v0[uf&4095]/z2,yp/z2,uf,a))O b5(s,w,a)Y!w.q7)Uv Yf}};Xc jj(Yc){U1<N;++a){yz[a]=-1e9;Z c:ze[a])yz[a]=P yz[a],sv(a,
c)Vb(a,c)-k6*vp[c]);}}Xc n0(Z3,qc&w,M qf){x4=!x4;Ud(qQ,x0);Ud(jk,z9);Ud(kx,kr);reverse(p7.Zu,p7.Uk);Y2 F l=lo[i];lo[i]=Ue-hi[i];hi[i]=Ue-l;yv[i]={S(qQ[i]),S(x0[i]),Xn(lo[i]),Xn(hi[i])};Ud(ph[i],vp[i]);xc[i]=0;Z8<i;j++){Ud(SR[i*N+j],SR[j*N+i]);Ud(vc[Vs,vc[j][i]);Ud(bg[Vs,bg[j][i]);Ud(qo[Vs,qo[j][i]);Ud(fm[Vs,fm[j][i]);}}Z t=0;t<X5;t++F a J Y8(a,N,-1)C Zx{S v=Vu[t]Y v>=0)a[v]=u;}Z Zx Vu[t]=a[u];}qh.vy();V gz=[&](qd&x){reverse(x.p.Zu,x.p.Uk);x.U3;};Ud(zk,zp)Y xt.wz){m9 md{};md.wz=xt.wz Y8(md.zs,N,-1 Vw a++F b=xt.zs[a]Y b>=0)md.zs[b]=a,md.n[b]=xt.n[a];}xt=md Y7 vu.wj F vs J Y8(vs,N,N Vw a++){vs[vu.kf[a]]=a;vu.vb[a]=Ue-vu.vb[a];}Vk(vs,N,vu.kf Vw a++){vu.wi[a][N/64]&=~(1ULL<<(N%64))C b=0;b<a;b++){V&x=vu.wi[a][b/64];V&y=vu.wi[b][a/64]Y((x>>(b%64))^(y>>(a%64)))&1)x^=1ULL<<(b%64),y^=1ULL<<(a%64);}}}gz(s);gz(xs);w.xx(s)X3)w.q5[Vp=w.q5[k]+w.qO[k];Z6<fe.n;Wx reverse(fe.p[i],fe.p[i]+N)I b6 J,b7 J;Z Zx{Yx=lo[u],b=U7 C v:jk[u])a=P a,X1+1)C Uz)b=Q b,X1-1);b6[u]=a;b7[u]=b;}Vg y9=.47,dis=.65,q9=.72;Z Zx Xt)if(qo[Vr>-100. F i=Yq[u],j=X1;V wl=Yo a,S k,S d F zd=k-(d<k)B u7=X((W[k]-W[d])*x0[a]-(Ym[k]-Ym[d])*qQ[a])*qx;S kd=P 0,P b6[a]-zd,zd-b7[a]))U4 q9*Xr u7,-.4*z3,2.*z3)+dis*z3*Q 1.,.24*kd);}B ro=Q wl(u,j,i),wl(v,i+1,j));qo[Vr=sv(u,v)*s.qm-.002*rv(u,v)-.075*bg[Vr-y9*(ro+z3*.55*abs(i-j)/N);}jv(s);zz();ml(qf);zu();s.U3;xs.U3;jj(s);k8(s);}Ux v4=32,wm=5;E Xf X w0=.29,tq=1.3;Wd hc(Z3,qc&w,RNG&r,Va qb Un=Vo(N)Y xy&&Vo(3)==0)u=uh[Vo(xy)]I v=pq[u][Vo(32)]X4;if(Vo(3)==0&&nr[u]){v=u;u=my[v][Vo(Q nr[v],5))];}S b=Yq[u]+1,c=X1 Y b+2>c)O S l=Q b,1+Vo(wm)),q=Q N-c,1+Vo(wm))Y Vo(2))l=zp[u]Y Vo(2))q=zk[v];Yx=b-l,d=c+q;if(a<0||d>N)O S fb=P{b+1,lo[u]-4,U2-5}),fc=Q{c-1,U7+6,Uy+5})Y fc<fb)O ll qH=Wi,qA=W[d]-W[c],qK=Wj,qF=Ym[d]-Ym[c]I X7[d-1],i=a?U[a-1]:N,j=d==N?N:U[d],f=U[b],t=U[c-1];M jy=qe[i][f]+qe[t][j]+qe[Vr;M sub=Vf[i]+Vf[u]+Vf[t]+Vf[y]B uk=tq/z2;X qi=0;ti::fv py;Z h=fb;h<=fc;h++F k=U[h-1],z=U[h];M A=jy+qe[k][x]+qe[y][z],B0=sub+Vf[k];qv m;X8=a;V5=b;m.j=c;X2=d-1;m.pe=S(A&Yt-S(B0&Yt;m.pg=S(A U5-S(B0 U5;V7=(W[h]-W[b])*qK-(Ym[h]-Ym[b])*qH+(Ym[c]-Ym[h])*qA-(W[c]-W[h])*qF;X ki=v0[r.Uj&4095]*uk;X ey=m.pe*Wa-m.pg*2.e-6-V7*qg*qx+ki;if(ey+qb*w.xe(m)<=qi)K qv p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;V no=[]Vl{O}I jc=w.ji(s,p,w.xe(p),no)Y jc==w.qz)K S zw=w.ji(s,p2,w.xe(p2),no)Y zw==w.qz Ul q8=x8(s,m,1,qg)+ki-qb*(jc+zw)Y q8<=qi||!qk(s,p)||!qk(s,p2))K qi=q8;py={m,h,jc+zw,q8,q8}Y7!py.hb)O ti::b5(s,w,py)Y!w.q7)Uv Yf}Zv se{Xz hd[32]J;S at=Wn tr=-1;X pz(Yc,S n,X fy,S js,X vi,X jh F v5=0,xv=at++%n;Y2 Un=Vi,v=Xx(i+1);v5+=hd[xv][u]!=v;hd[xv][u]=v Y7 at<=n)R 1.;X v6=(v5+.05*N)/(js+.05*N)B bk=(N*(1.-exp(-vi*8192*n*.46/N))+.05*N)/(fy+.05*N)B sg=Xr v6/bk,.35,2.5)Y tr<0)tr=sg;tr+=.17*(sg-tr)U4 pow(tr,jh);}}ts;Zv si{X c J,p J,g0 J,bb J;Zw jb(){Vk(ph,N,g0);Vk(vp,N,bb);Vk(ph,N,c);Vk(vp,N,p)Wu tt(){Vk(g0,N,ph);Vk(bb,N,vp)Wu n5(Yc Wt xz=.05;X um=.92;X yq=.1;Z i=1;i<N;i++Un=U[i-1],v=Vi;M q=qe[Vr B n6=(q&Yt*Xl-(q Xq;X err=n6-c[u]-p[v]B d=xz*Xr err,-z3,z3)B r=.5;c[u]+=r*d+yq*xz*(g0[u]-c[u]);p[v]+=(1.-r)*d+yq*xz*(bb[v]-p[v]);}X y=0;Y2){ph[i]=g0[i]+um*(c[i]-g0[i])+y*.5;vp[i]=bb[i]+um*(p[i]-bb[i])+y*.5;}}}vj;Zv he{X vk=-0.9926;Z4 n7(Ya,X ey,X xf,X q4,Va yr,Z4 hf,L qc&w,X qb T ey+xf<yr-1.78*z3)O V xl=Vt T i<0||j==N)R 0.;S x=Vi,y=U[j];M q=qe[x][y]U4(Wk-(q&Yt*Xl+(q Xq)/z3;};Ye=Uf;X d0=xl(a-1,b)
,d1=xl(b-1,c),d2=xl(c-1,a)B h=P{d0,d1,d2}),g=d0+d1+d2-h-Q{d0,d1,d2})B q=(ey+xf)/z3;X xg=(0.37025)*(1.)+(0.1487)*(q4)+(1.2146)*(1./(z2*z3))+(0.09235)*(Q 1.,xf/z3))+(0.4611)*(Q 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xr V7*qg*qx/z3,-1.,1.))+(-0.46725)*(X(q4>=jq));V ww=Vt T i<0||j==N)R 0.;S x=Vi,y=U[j];M q=Vf[x]U4(Wk-(q&Yt*Xl+(q Xq)/z3;}B p0=ww(a-1,a),p1=ww(b-1,b),p2=ww(c-1,c);xg+=(1.4348)*(P{p0,p1,p2}));xg-=(0.273175)+.9926;Z4 tu=xg>=vk;vk=Xr vk+.0022*(tu-(.72*(.45+q4))*hf),-6.,2.)U4 tu;}}fz;Xg w1=.5;Xc n9(Z3,Up,X q6,X yp=Uh,X sj=0.0 Wt iq=w1>0||yp<.5?s.qm:1/kb;if(yp>.5&&N>=50)jo(iq);vj.jb();z4.xx()B vl=.12;Vg g1=0.11,tv=1,tw=0.982,CH=0.059,hg=.058;Yp yo=1,km=4,ui=6;Vg cb=1.82,w2=.35,hh=0.747;ga=2;gb=.6;X qq=1./kb;je=29000/(qq*100+.002);V9){xc[i]=0;Z8<N;++j)vc[Vs=S(je*(qq*sv(i,j)-.002*rv(i,j)));}je*=qx;Vg g2=0.874,ms=1.4,rho=.27,cd=.05;X tr=-1;S uw J;Y2)uw[Vi]=Xx(i+1)I tx=8;Yp g3=256;bl=1.18;v1=1;gh=7;bn=5;if(N>=50)for(X&d:y6 Wt u=(Vn(1048576)+.5)/1048576.;d=-log(-log(u));}y7=.82;mz=.34;m0=.7;z3=.001+38*Q.01,iq);pt=12;ur=1.63;bp=30;m2=5;jq=.039;Vg ce=0.76,g4=1,f0=1.5;Yp me=8;y8=.30;ve=3;Vg g5=2.52;nd=m2;if(nd&&N>=50)zu()B qr=0;Vg hj=g5*1.875,b8=.018;Yp g6=7;uq=4;ps=6;mp=4;mr=rp;Z6<4096;Wx v0[i]=-log((i+.5)/4096.);cz=13;pk=4;mm=2;rp=6;mo=6;c2=1.5;yy=.06;c4=.05;L Z4 ty=N>=20,qw=yp>0.5;if(qw){X5=qh.qj=0 Y8(zk,N,1)Y8(zp,N,1);}X zm=z3;X T0=ty?zm*(qw?0.38:0.135):yp*k9(s,zg,1)B hl=ty?zm*0.055:T0*1e-4;X z2=Uh/T0,hn=0.0;long zs=Wn qy=Z1 Y yp>.5)qy-=w1/(1-w1)*(q6-qy)B cg=Uh/P 1e-9,q6-qy);Uv long z5=0,za=0;qc ja;qd g7;X tz=Yk;S g8=0 Zg L V&jg:z9)g8+=S(jg Y9);L M qf=N<50?0u:(4*g8<N?6:13);Yp fq=15-yo;if(qf)ml(qf),s.U3;U.reserve(N+16);Z4 kj=qw&&qf&&Ur<=qP;if(kj){fill_n(ja.zn,N,4);ja.xx(s);ja.z8=true;Z Zx if(lo[u]||U7!=Ue)ja.z8=Zo}X p3=Uh;S zv=0;Vg wn=(qw&&qf)?jx(s):0.0;X qb=0.0,qg=Uh;V j5=[&](){kj=Zo if(!Wh)R;V p=pd(U)Y zf(p)&&x5(p)<=qP)s.xx(p);Ys s=xs;Wh=0;Uv}I p4=0,ho=0,g9=Wn v7=.625;X wo=.385;Xf X hp=.92,t1=1.1,t2=.28;Xf S f4=15;RNG ch(zg.s^0xd6b88aa9476ULL);E ti f5;RNG t3(zg.s^0xabb195c18ULL)B vt=0 Zg;;za++T(za&255)==0 Wt t=Z1;ne=1+ve+S(za>>10)Y t>q6)Y5 X q4=(t-qy)*cg;qr=q4;if(qw&&q4>=vt T vt>.05&&(vt<.15||(vt>.45&&vt<.55)||vt>.85)){printf("%.1f %ld",vt,za/1000)C z_=1;z_<11;z_++)printf(" %.0f",TS[z_]/1e6)C z_=0;z_<4;z_++)printf(" %ld",TN[z_]/1000);putchar(10);}vt+=.1;}pt=q4<.44?12:12;tx=q4<.42?10:11;mm=3+(q4<.45?-1:1)*1;if(kj&&q4>=wo&&q4<.956&&!(za&16383)){wo+=.25;vl=q4;vj.tt();n0(s,ja,qf);zy.xv();vj.jb();tz=-1e20;V t4=[](V jg F kf J Y8(kf,N,-1);Y2)if(jg[i]>=0)kf[jg[i]]=i;Vk(kf,N,jg);};t4(uw);Yd<Q f4,ts.at);k++)t4(ts.hd[k])Y7 kj&&q4>=vl){vl=q4+.052;if(q4>=.12&&q4<.959)z4.jp(s,q4);Ys z4.zl=0. Y7 kj&&q4>=w0&&!(za&(v4-1)))Z8<P 1,256/v4);j++)z5+=hc(s,ja,zg,z2,Wg)Y kj&&f5.yo&&q4>=f5.qy&&q4<.982&&!(za&(f5.gw-1))&&f5.gy(s,ja,t3,z2,Wg))++z5;if(qw&&qf&&q4>=.08+xt.wz*.15)xt.jp(s)Y qw&&qf&&!(za&16383))vu.pz(s,q4)Y qw&&qf T!fe.n&&q4>=fe.qs){vj.tt();jo(s.qm);jv(s);zz();ml(qf);zu();vj.jb();}fe.d5(s,q4)Y7 qw&&qf&&q4>=v7&&q4<.975&&!xs.p.Xh){v7+=.085;qd b=xs;X f=ke;fe.wh(b,q6,P 0,fe.n-960))Y ke>f+1e-12&&ke-s.qD()+qb*Wh>(qg-1)*(xs.q9-Ur)*qx){s=xs;s.U3 Y kj){Wh=0;ja.xx(s);}}}if(N>=20&&(za&16383)==0 T!za||(za&Xk==0)jj(s);k8(s)Y7 qf T q4>=.03 T!(za&4095))vj.n5(s)Y7(za&8191)==0)kc(s,zg)Y qw&&(za&4095)==0 Wt f=s.qD()-qb*Wh;if(f>tz){g7=s;tz=f Y7(za&(zy.x7?32767:Xk)==0 T zy.x7&&X5==16 T!(p4%8))qh
.qj=12+g9++%4;Xs!(p4%2))qh.qj=6+ho++%6;Ys qh.qj=p4/2%6;}p4++;qh.d5(g7,tz);zy.xv();tz=Yk;}}if((za&511)==0 Un=Uw za>>8)%N);mh(s,u);mh(s,(u+1)%N);un(s,u);un(s,(u+1)%N);mj(u,qf);mj((u+1)%N,qf)Y7 qw)qg=Uh+w2*wn*P 0.0,Uh-q4/hh);Xs sj>0.0)qg=Uh+sj*P 0.0,Uh-1.2*q4)Y7 kj Wt u=q4/tw;if(u>=Uh)j5();Ys{if(za&&!Wh)++zv;if(za&&(za&8191)==0){p3=Xr p3*exp(.10*(CH*.18-zv/32.0)),.04,4.0);zv=0 Y!ja.z8&&(za X4)==0)ja.d8(s);}qb=zm*.075*.25*p3*pow(2.0/.075,u*u);}}if(ty&&za&&(za&8191)==0 Wt hq=(z5-zs)/8192.0;X ea=qf&&qw?hg:0.01;X vi=cb*(qf?1.2:Uh)*(qw?0.019:0.003)*pow(ea,q4*(1+g1*(1-q4))*tv)I p5=0;Y2 F&h=uw[Vi],v=Xx(i+1);p5+=h!=v;h=v;}X fy=N*(1-exp(-ms*vi*8192/N))B v6=p5/(fy+.02)Y qw&&qf){v6*=vu.uu;if(q4>=t2)v6*=t1*ts.pz(s,f4,fy,p5,vi,hp)Y7 tr<0)tr=v6;tr+=(v6-tr)*rho;X xz=Xr-cd*log(.025+g2*tr+(1-g2)*hq/(vi+1e-6)),-.06,.06);hn=Xr hn+xz,-1.8,Uh);zs=z5;}z2=Uh/(T0*pow(hl/T0,q4)*exp(hn));}kg=ur/z2;E X6 qa=Uc;{V z=Uc;TS[10]+=z-qa;qa=z;}qv m;X zr=-1;if(qf&&za%g3==0 T!mw(U9,z2,qg,kj?qb:0,zr))K}Xs qf&&(zg.s>>60)<(M)yo T!((zg.s&7)?gc(U9,km,ui):ri(U9,km,ui)))K}Xs qf&&Uw zg.s>>60))<yo+fq T Vl(zg.s>>48&15)<tx T!fan(U9,z2,Wg*Q 10,Wh),zr))K}Xs!c9(U9))K}Xs!pl(U9,qf)Ul d=x8(s,m,1,qg)Y kj){d+=z4.jy(Xp I vs=ja.xe(m)B xf=zr>=0?zr:v0[Vy&4095]/z2;V t5=[&](X yr T Vz||qr<b8)R;X ux=xf*(g5+qr*qr*hj)Y qr>=jq+.01&&d+ux<=yr&&Uw zg.s>>34)&15)<me T d+ux+f0*z3<=yr&&d+xf+1.78*z3<=yr)R;V xl=[&]Yj{if(a<0||b>=N)R 0.;S X7[b];D e=qe[x][y]U4 Wk-(e&Yt*Xl+(e Xq;}B cp=P{xl(X8-1,V5),xl(X2,X8),xl(V5-1,Uf)});ux=g4*ux+ce*cp Y7 fz.n7(s,m,d,xf,qr,z2,qg,yr,d+ux>yr,ja,qb)&&qk(Xp){zh=qr>=jq?pt:0;X6 q3=Uc;Z4 okc=xm(s,ja,m,d+xf,Wg,zh);TS[9]+=Uc-q3;TN[3]++Y okc){ye.kh(s);++z5 Y!Wh)Uv}}}Y d+xf+qb*vs<=0){t5(0);K}V x9=Yo x){R d+xf<=qb*x;}I q8=ja.ji(s,m,vs,x9)Y q8==qc::qz||x9(q8)T!Vz&&qr>=b8 F z0=U[X8],z1=U[V5]I pay=ja.z8?0:ja.qo[X8]*ja.qt(z0,X8+Uf-V5)+ja.qo[V5]*ja.qt(z1,X8);t5(qb*(pay-vs));}K}if(ye.bq(s,m,d+xf-qb*q8))K if(!(Vz==2?uj(Xp:Vz?x6(Xp:qk(Xp)T!Vz&&S(zg.s>>50&15)<g6&&rq(s,m,ja,xf,Wg,zg)){z5++Y!Wh)Uv}K}if(!Vz){Z4 eb=Zo if(qr>=jq&&qr<=.953&&d<qb*q8){zh=pt;X6 q3=Uc;eb=xm(s,ja,m,qb*q8,Wg,zh);TS[9]+=Uc-q3;TN[3]++Y7!eb)yb(s,ja,m,q8)Wv{zx(Xp;ja.jp(s,m,q8);}ye.kh(s)Wv{if(d<0&&d+(zr>=0?zr:v0[Vy&4095]/z2)<=0)K if(!xr(Xp)K zx(Xp;}z5++Y!Wh&&(d>0||kj||qg!=Uh)&&Ur<=qP)Uv}vj.tt();j5();Uv xy=0;}E uint16_t uy J J;Xd j6=0;Yy X b9 Yj{if(a<0||b<0||a>=N||b>=N||!j6)R 0.0;R Q Uh,X(uy[a][b])/j6);}LX Xc t6(Z3,X q6){Yg>v8(N),uz(N);Z4 j7=true;Ve j7&&Z1<q6){j7=Zo U1<N&&Z1<q6;a++)Z j8=1;j8<=4;j8++)Z hr=0;hr<2;hr++)Z d=1;d<N;d++){qv m;Vz=0;if(hr==0){X8=a;V5=a+j8;X2=V5+d-1 Wv{V5=a;X2=a+j8-1;X8=a-d Y7 X8<0||X2>=N||V5>X2)Y5 xq(Xp Y x8(s,m,1)>1e-12&&xr(Xp){zx(Xp;j7=true;}}if(Z1>=q6)Y5 V9 F fs=N,lp=-1;Z v:z9[Vi])fs=Q fs,X1)C u:jk[Vi])lp=P lp,Yq[u]);v8[i]=fs;uz[i]=lp;}U1+2<N&&Z1<q6;++a F x=U[a],ht=Q{Ue,hi[x],v8[a]-1})C c=a+2;c<=ht;++c F y=U[c]Y lo[y]>a||uz[c]>=a)K qv m{};Vz=1;X8=a;V5=-1;X2=c;vx(Xp Y x8(s,m,1)>1e-12&&ju(Xp){zx(Xp;j7=true;Y5}}}}Uv}Xc ff(qd&xn,Uo&vw){qd xo;xo.xx(vw);Z4 t7=xn.q9>qP?xo.q9<xn.q9:xo.q9<=qP&&xo.qD()>xn.qD()+1e-12;if(t7&&zf(vw)){xn=std::move(xo);qp(xn);}}HX AI VF hu(Us s){VF a[4];Z6<4;Wx a[i]=Z5(s[2*i],s[2*i+1],VI{0,8,1,9,4,12,5,13})+Z5(s[2*i],s[2*i+1],VI{2,10,3,11,6,14,7,15});Z6<2;Wx a[i]=Z5(a[2*i],a[2*i+1],VI{0,1,8,9,4,5,12,13})+Z5(a[2*i],a[2*i+1],VI{2,3,10,11,6,7,14,15})U4 Z5(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Z5(a[0],a[1],VI{4,5,6,7,12,13,
14,15});}AI Zw f6(H*o,X0*t,Yp*ix,S n){Z6<n;i+=8)*Yz(o+i)=(VF)qu(t,*(We*)(ix+i));}AI VF sm(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yn(t+200.5f,VI)-200;VF r=(t-Yn(n,VF))*.693147181f;R(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sn(VF x){VI i=Ww x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;R Yn((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI H hs(VF s){R s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI H hm(VF s){H x=s[0]C i=1;i<8;Wx x=P x,s[i])U4 x;}Zv xw{H CLIP=50;Ux qN=511;Y4)H qS Xv Xv,qG Xv Xv,vm Xv,es Xv,el Xv,fg Xv,qR[512*520];H*al,*be,*g,*xd,*tm;U8 db;S KS=0,qT=0;Y4)S ra Xv,ca Xv B e0 J,hv J,kk=10,ko=1,xp J,so J,qL[506],qF[506],mu=1,hw=0,t0=0;S ec=0,qj J,k0=-1;Yg>in[506],vq[506];Zv hx{Yx,b;U8 f,h;};Zl<hx>pr;U8 sp,msl;S cr[506];Zw t8(Yp*p){qL[0]=0 X3)qL[Vp=qL[k]+qQ[U6];qF[N]=0;Yl=N;k--;)qF[k]=qF[Vp+x0[U6]Wu f7(X b){kk=b;Um(qS,0,Yw qS);X0 c=kk*.01,d=-.002*kk/ko;Y2){Y4)H x Xv;Z8<512;j++)x[j]=-80;Xe)x[j]=c*H(sv(i,j))+d*H(rv(i,j))-b;Z8<N;j+=8)*Yz(qS[i]+j)=sm(*Yz(x+j))C j=N;j<512;j++)qS[Vs=0;qS[i][i]=0;}Z6<512;Wx Z8<512;j++)qG[j][i]=qS[Vs;nh=0 Wu f8(X qm Wt u=100*qm;Xe)e0[j]*=ko/u;ko=u Wu qy(X qm){ko=100*qm;Yd<=Vh)in[k]V2,vq[k]V2;Xe)in[lo[j]].Z0 j),vq[hi[j]+1].Z0 j);Yg>fr;qT=0 X3){Y0:vq[k])fr.Z0 Z2)C j:in[k]T fr.Xh)Z2=qT++;Ys Z2=fr.back(),fr.pop_back();}}qT=(qT+7)/8*8;KS=qT%256?qT:qT+8;Zm z=Zm(KS)*(N+1);db.Xm 5*z+16,0);H*p=db.Vc;p+=(-Ws)p/4)&7;al=p;be=al+z;g=be+z;xd=g+z;tm=xd+z;cr[0]=0;Xe)cr[j+1]=cr[j]+(hi[j]-lo[j]+8)/8*8;sp.Xm cr[N]+8,0);msl=sp;pr.clear(Vw a++)Z b:z9[a])if(hi[a]>=lo[b])pr.Z0{a,b,U8((hi[a]-lo[a]+8)/8*8,1),U8((hi[b]-lo[b]+8)/8*8,1)})Y8(e0,N,0.)Y8(xp,N,1.);k0=-1;}H at(S k,S j)L{R al[k*KS+Wf*be[k*KS+Wf Wu sq(){}Zw jg(S r){f6(qR+r*KS,qG[ra[r]],ca,qT)Wu e4(S c){Y4)H t Xv;f6(t,qS[ca[c]],ra,qT)C Vv++)qR[r*KS+c]=t[r];}X eval(Vg*l,X*gr){++ec;X z=hw;Yp n=qT/8,s0=P k0,0);Z8<N;j+=8){VF x;Z6<8;Wx x[i]=j+i<N?H(kk*(l[j+i]-hv[j+i])):0.f;*Yz(el+j)=sm(x);}Um(es,0,Yw es)Y8(ra,512,qN)Y8(ca,512,qN);Xe)if(lo[j]<=s0&&hi[j]>=s0)es[Wf=el[j],ra[Wf=ca[Wf=j;Z Vv++)jg(r)C k=s0;k<Vh){VF*A=Yz(al+k*KS),*G=Yz(g+k*KS),*b=Yz(xd+k*KS),*e=Yz es,s{}Y k>s0||k0<0 T k>s0)Y0:in[k])es[Wf=el[j];Xj)G[i]=b[i]*e[i]Y7 k==s0){Xj)s+=A[i]=k0<0?G[i]:(Yz vm)[i]Wv{Y0:vq[k])if(ra[Wf==j)ra[Wf=qN,Um(qR+Z2*KS,0,qT*4)C j:in[k])ra[Wf=j,jg(Z2);Us qK=Yz(al+(k-1)*KS)C Vv+=8){VF v[8]={};X0*m=qR+r*KS;Xj,m+=8){VF p=qK[i];v[0]+=*Yz m*p;v[1]+=V3+KS)*p;v[2]+=V3+2*KS)*p;v[3]+=V3+3*KS)*p;v[4]+=V3+4*KS)*p;v[5]+=V3+5*KS)*p;v[6]+=V3+6*KS)*p;v[7]+=V3+7*KS)*p;}s+=A[r/8]=hu(v)*G[r/8];}Y0:vq[k])if(ca[Wf==j)ca[Wf=qN,e4(Z2)C j:in[k])ca[Wf=j,e4(Z2);}H t=hs(s);z+=log(t);t=1/t;Xj)A[i]*=t;}Z c=0;c<qT;c++)be[(Ue)*KS+c]=ra[c]!=qN;Yl=Ue;k>s0;k--){Y0:in[k])if(ca[Wf==j)ca[Wf=qN,e4(Z2)C j:vq[k])ca[Wf=j,e4(Z2);Y4)H buf Xv;VF*A=Yz(be+(k-1)*KS),*x=Yz(be+k*KS),*G=Yz(g+k*KS),*y=Yz buf,s{};Xj)y[i]=x[i]*G[i],A[i]=VF{}C Vv+=8){VF b=y[r/8]Y hs(b)==0)K VF c[8]C q=0;q<8;q++)c[q]=VF{}+b[q];X0*m=qR+r*KS;Xj,m+=8)A[i]+=*Yz m*c[0]+V3+KS)*c[1]+V3+2*KS)*c[2]+V3+3*KS)*c[3]+V3+4*KS)*c[4]+V3+5*KS)*c[5]+V3+6*KS)*c[6]+V3+7*KS)*c[7];}Xj)s+=A[i];H t=1/hs(s);Xj)A[i]*=t;Y0:in[k])if(ra[Wf==j)ra[Wf=qN,Um(qR+Z2*KS,0,qT*4)C j:vq[k])ra[Wf=j,jg(Z2);}Um(fg,0,Yw fg);Xe)gr[j]=xp[j]>1e-3?-xp[j]:0,z-=kk*(xp[j]>1e-3?xp[j]*l[j]:0)C k=s0;k<=Vh T k>s0)Y0:vq[k])gr[j]+=fg[Wf,fg[Wf=0;if(k==N)Y5 VF*A=Yz(al+k*KS),*b=Yz(be+k*KS),*v=Yz fg,s{}
;Xj)s+=A[i]*b[i];H t=1/hs(s);Xj)b[i]*=t;if(k>k0)Xj)v[i]+=A[i]*b[i];}R z/kk;}Ux qI=12;X sH[qI]J,yH[qI]J,rH[qI]I nh=Wn wh(S ed,X tol){R 0 Wu ee(H yq){}Zw cl(X yq){}X dd(S qA,S ed,X tol,H yq){R 0;}};Zv hy{Vm<S WN>Zv St{Zn b[WN];H v,ct,qg;S zs;};E Xf H NO=-1e30f;Y4)H nt Xv,Oc Xv,BT[64][256],LS[513*520]I LK=0;M Wl P8[256][8];X0*LP[513];U8 df;H mb[513];Zl<Zl<M>>uw;U8 cs,xd;Zl<M>ci,ef,hk;U8 sk,p6;Zl<array<H,1>>dum;X occ=.8;H eps=1e-4,wbe=1,eg=1;ll f9=0,eh=0,hz=0,ei=0,e5=Wn qi=-1,dh=0;Yg>dj,jf;X vn=-1;X jw=0,rs=0,rw=1e-9;S xu=80,RR=1,RS=5;X RQ=0;Zl<Wl>bd;X RT=3,kj=.3,yq=.6;U8 ej,e6;Y4)H L1 Xv Xv,L2 Xv Xv;Zw xx(){ftz()C m=0;m<256;m++F n=0;Z6<8;Wx if(m>>i&1)P8[m][n++]=i Zg;n<8;)P8[m][n++]=0;}}Zw v9(L xw&G,S xh){Yp KS=G.KS;ej.Xa(Zm(KS)*(N+2)+8);e6.Xa(ej Y9);E H y[520],z[520];Xe F l=P lo[j],xh-1),h=hi[j]+1;if(l>=h)K H s=0;S n=0;Yl=h;k>l;k--T k<h)s+=G.at(k,j);H q=Q 1.f,P 0.f,s));y[n]=P q,eps);z[n++]=P 1-q,eps);}Z6<n;i+=8){VF a;Zy&a,y+i,32);a=sn(a)*H(occ);Zy y+i,&a,32);Zy&a,z+i,32);a=sn(a)*H(occ);Zy z+i,&a,32);}Xj)ej[(h-i)*KS+G.Wf=y[i],e6[(h-i)*KS+G.Wf=z[i];}}Vm<S WN>OX Zw er(xw&G,S qS){Yp qT=G.qT,n8=qT/8,n32=(n8+3)/4*4;LK=G.KS;X0 cc=G.kk*qx/G.ko*G.mu;uw.Xm N,{})Y qS>9999){for(V*v:{&cs,&sk,&p6})v->reserve(10*qS)Zg V*v:{&ci,&hk})v->reserve(10*qS);}v9(G,0);{X0 c=G.kk*.01,d=-.002*G.kk/G.ko;Y2)Xe)L2[j][i]=L1[Vs=c*H(sv(i,j))+d*H(rv(i,j))-H(G.kk);}E Zl<St<WN>>z7,nx;if(qS>9999)for(V*v:{&z7,&nx})v->reserve(5*qS);z7.Xm 1,St<WN>{});H qg=0;Xe)qg+=x0[j];z7[0].qg=qg;z7[0].zs=qT;Y4)S ag[520],ca[520]Y8(ag,520,xw::qN)Y8(ca,520,xw::qN)B xl=.2,zb=30;H ek=0;Z6<512;Wx L1[xw::qN][i]=L2[xw::qN][i]=0 Y8(LS+qT*LK,qT,0.f)B t0=jw>0?Z1:0,dk=0;ll dm=f9;bd.Xm N+1,0)Y xu)Yl=0,l=N;k+2<Vh)if(RQ>0?(Ue-k<=RQ*l&&l-(Ue-k)>=5)||l-(Ue-k)>=xu:(k+1)%xu==0)bd[k]=1,l=Ue-k;E Zn pm Xv[WN];Zn qI[WN];Z4 pc Xv;Zv MQ{H sc;M id;};Zl<MQ>mq X3){Y0:G.vq[k])if(ag[G.Wf==j)ag[G.Wf=xw::qN;Y0:G.in[k]F r=G.Z2;ag[r]=j;Y4)H t Xv;f6(t,L2[j],ca,qT)C c=0;c<qT;c++)LS[c*LK+r]=t[c];}Y1)qI[w]=0;Y0:G.vq[Vp)qI[G.Z2>>6]|=1ull<<(G.Z2&63);X0 Ts=G.qL[Vp;L Zm n=z7 Y9;H t9=0;{S c=0 V6 q=0;q<n;q+=1+n/64)t9+=z7[q].qg,c++;t9/=c Y7 jw>0&&k>40&&!(k&7)&&f9>dm Wt now=Z1,wx=(now-t0-dk)/(f9-dm),jc=jw-now;Z i=k;i<N;Wx if(bd[i])jc-=rs/rw*(N-i-1);qS=Q 45000.,P 3000.,jc/(N-k)/P wx,1e-9)));}H em=0,ba=0,dl Xv;X0*be=G.be+k*G.KS,*ly=&ej[Wp,*ln=&e6[Wp C Vv++F j=ag[r];pc[r]=Zo if(j==xw::qN){nt[r]=NO;Oc[r]=dl[r]=0;K}H w=ly[r]-eg*H(G.kk*(G.e0[j]+G.so[j]));dl[r]=ln[r]-w;em+=w;Oc[r]=cc*qQ[j];ba=P ba,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(x0[j]*Ts-H(qQ[j])*x0[j]+qQ[j]*t9)U0<WN;w++)pm[r][w]=0;Z p:jk[j])if(hi[p]>=k T lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=true;Ys nt[r]=NO;}}Z g=0;g<n32;g++){H*t=BT[g];t[0]=0;Z m=1;m<256;m++F l=Ui(m);t[m]=t[m&(m-1)]+(g*8+l<qT?dl[g*8+l]:0);}}xd.Xa(n)Y8(mb,qT+1,NO);mq V2;eh+=n V6 q=0;q<n;q++){L St<WN>&s=z7[q];L M Wl*y=(L M Wl*)s.b;H a=0,b=0,c=0,d=0;Z g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];H x=s.v+em+((a+b)+(c+d))-cc*(s.ct-Ts)*s.qg,dp=t9-s.qg;Zn m=0;Y1)m|=qI[w]&~s.b[w]Y __builtin_expect(m!=0,0)F d7=0,r=0;Y1){Zn z=qI[w]&~s.b[w]Y z)d7+=__builtin_popcountll(z),r=w*64+V0(z);}xd[q]=NO;if(d7==1)mq.Z0{x+nt[r]+LS[s.zs*LK+r]+dp*Oc[r],M(q<<9|r)});K}xd[q]=x;x+=P 0.f,dp*ba)Y x>mb[s.zs])mb[s.zs]=x;}H top=NO,mk[513]C c=0;c<=qT;c++T mb[c]<=NO)K VF x=VF{}+NO;Us l=(Us)(LS+c*LK),*nz
=(Us)nt;Z6<n8;Wx{VF y=l[i]+nz[i];x=y>x?y:x;}mk[c]=hm(x);top=P top,mb[c]+mk[c]);}for(V&x:mq)top=P top,x.sc);Vg xp=qS/(1-xl);Zm xz=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,qS/16)));H f4=-1e20f;if(top<=-1e25f){qi=-1;R;}V fa=[&]Ws q,H th,H*os,M*oi)AL{L St<WN>&s=z7[q];X0 bs=xd[q],dp=t9-s.qg,tp=bs+P 0.f,dp*ba);X0*p=LP[s.zs]I o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Us)p+dp*((Us)p)[1];VI sl=((We*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(L VX*)s.b;wd=Z5(bb,ix)Wv Z6<8;Wx wd[i]=((Yp*)s.b)[ix[i]]I m=m7(Ww(sc>th))&~m7(wd<<(31-(sl&31)));VB pb;Zy&pb,P8[m],8);VI pv=Yn(pb,VI);VF a=Z5(sc,pv);VI b=Z5(sl|S(q<<9),pv);Zy os+o,&a,32);Zy oi+o,&b,32);o+=__builtin_popcount(m);}R o;}C att=0;;att++,zb*=2){X0 wp=n*20<xp||att>4?-1e20f:top-zb;df.Xa(Zm(qT+1)*(qT+16)*3+64);H*lp=df.Vc;lp+=(-Ws)lp/4)&7;Z c=0;c<=qT;c++){LP[c]=lp;if(mb[c]>NO){X0 w9=wp-mb[c];Zv E2{H k;S r;}e[520]I m=0;Us l=(Us)(LS+c*LK),*nz=(Us)nt;if(mk[c]>w9)Z6<n8;Wx{VF y=l[i]+nz[i]C z=m7(Ww(y>P w9,-1e25f)));z;z&=z-1 F r=Ui(z);e[m++]={y[r],i*8+r};}}if(m>24)sort(e,e+m,[](L E2&a,L E2&b){R a.k>b.k;});Ys Z a=1;a<m;a++){E2 x=e[a]I b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}U1<m;a+=8,lp+=24)Z6<8;Wx{Z4 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Z6<8;Wx lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 Y7 n*20<xp){zb=60;Y5}p6 V2;E H os[1024];E M oi[1024]V6 q=xz/2;q<n;q+=xz T xd[q]<=NO)K S m=fa(q,wp,os,oi);Z6<m;Wx p6.Z0 os[i]);}for(Zm q=xz/2;q<mq Y9;q+=xz)if(mq[q].sc>wp)p6.Z0 mq[q].sc);Zm rk=xp/xz;if(p6 Y9>rk+1){Xy(p6.Zu,p6.Zu+rk,Vx;f4=p6[rk];zb=P 4.,1.3*(top-f4)+1);Y5}if(wp<=-1e19f){zb=60;Y5}}L Zm h0=2*Zm(xp)+64*(qT+16)+1024;if(cs Y9<h0)cs.Xa(h0),ci.Xa(h0);Zm nc=0;V ys=[&]Ws to){p6.Xm cs.Zu,cs.Zu+nc);Xy(p6.Zu,p6.Zu+to,Vx;f4=p6[to];Zm m=0 V6 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f4;}nc=m;}V6 q=0;q<n;q++T xd[q]>NO)nc+=fa(q,f4,&cs[nc],&ci[nc])Y nc>2*Zm(xp)+256)ys(xp);}for(V&x:mq)if(x.sc>f4){cs[nc]=x.sc;ci[nc++]=x.id;if(nc>2*Zm(xp)+256)ys(xp)Y7 nc>1.25*xp+64)ys(xp);ei+=nc Y!nc){qi=-1;R;}S lg=8;Ve(1u<<lg)<nc*2)lg++;ef.Xm 1u<<lg,0);nx.Xa(nc);hk.Xa(nc);sk.Xa(nc);M m=0;X0 cr=ek;H mx=NO V6 c=0;c<nc;c++){L M id=ci[c],r=id&511;L St<WN>&s=z7[id>>9];Yp j=ag[r]Y pc[r]){Zn z=0;Y1)z|=pm[r][w]&~s.b[w]Y z)K}St<WN>&t=nx[m]U0<WN;w++)t.b[w]=(s.b[w]|(r>>6==M(w)?1ull<<(r&63):0))&~qI[w];E L Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,0xD6E8FEB86659FD93ull,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;Y1)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=0xD6E8FEB86659FD93ull;M x=h>>(64-lg),tg=h&255;X0 v=s.v+LS[s.zs*LK+r]-cc*x0[j]*s.ct-cr;S at=-1 Zg;ef[x];x=(x+1)&((1u<<lg)-1)T(ef[x]&255)!=tg)K M i=(ef[x]>>8)-1;L St<WN>&o=nx[i];Z4 e=o.zs==S(r)U0<WN;w++)e&=o.b[w]==t.b[w]Y e){at=i;Y5}}if(at>=0){hz++Y v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=P mx,v);K}t.v=v;t.ct=s.ct+qQ[j];t.qg=s.qg-x0[j];t.zs=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=P mx,v);ef[x]=++m<<8|tg Y7!m){qi=-1;R;}xl=.7*xl+.3*Q.75,1-X(m)/nc)Y m>1.1*qS+64){p6.Xm sk.Zu,sk.Zu+m);Xy(p6.Zu,p6.Zu+qS,Vx;H c=p6[qS];M o=0 Zg M Zq<m;Wx if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}f9+=m;nx.Xa(m);uw[k].Xm hk.Zu,hk.Zu+m);ek=mx;z7.Ud(nx)C j:G.vq[k])if(ca[G.Wf==j)ca[G.Wf=xw::qN;Y0:G.in[k]F c=G.Z2;ca[c]=j;f6(LS+c*LK,L1[j],ag,qT)Y7 bd[k]Wt a=Z1;bc<WN>(G,k,z7);a=Z1-a;dk+=a;rs+=a;rw+=N-k-1;}}cm<WN>(z7);}Vm<S WN
>Zw bc(xw&G,S k,Zl<St<WN>>&z7){Yp qT=G.qT;X0 cc=G.kk*qx/G.ko*G.mu,Ts=G.qL[Vp;X0*ly=&ej[Wp,*ln=&e6[Wp,*be=G.be+k*G.KS;E H dl Xv I en Xv Y8(en,512,-1);Xe)if(lo[j]<=k&&hi[j]>k)en[G.Wf=j;Z Vv++)dl[r]=en[r]<0?0:ln[r]-ly[r]+eg*H(G.kk*(G.e0[en[r]]+G.so[en[r]]));U8 sc(z7 Y9);H top=NO V6 q=0;q<z7 Y9;q++){V&s=z7[q];H x=s.v-cc*(s.ct-Ts)*s.qg+wbe*log(be[s.zs]+1e-30f)C e=0;e<WN;e++)for(Zn b=s.b[e];b;b&=b-1)x+=dl[e*64+V0(b)];sc[q]=x;top=P top,x);}X e7=0;E H fg Xv;Um(fg,0,Yw fg);Um(G.vm,0,Yw G.vm);G.t0=0 V6 q=0;q<z7 Y9;q++Wt w=kj*(sc[q]-top)Y w<-12)K w=exp(w);V&s=z7[q];e7+=w;G.vm[s.zs]+=w;G.t0+=w*s.ct;Z e=0;e<WN;e++)for(Zn b=s.b[e];b;b&=b-1)fg[e*64+V0(b)]+=w;}Z Vv++)G.vm[r]/=e7;G.t0/=e7 Y8(G.xp,N,1.);Xe)if(hi[j]<=k)G.xp[j]=0;Xs lo[j]<=k)G.xp[j]=P 0.,1-fg[G.Wf/e7);G.k0=k;G.nh=Wn dt=G.t0-G.qL[Vp C m=k+1;m<=N;m++)G.qL[m]+=dt*X(N-m)/(N-k-1.);G.dd(RR,RS,RT,yq);v9(G,k+1);}Vm<S WN>Zw cm(Zl<St<WN>>&z7){Yg>id(z7 Y9)V6 Zq<id Y9;Wx id[i]=i;S kp=min<S>(id Y9,60);Xy(id.Zu,id.Zu+kp-1,id.Uk,[&]Yj{R z7[a].v>z7[b].v;});qi=vn=-1;Z q=0;q<kp;q++){Yg>r(N);M c=id[q]C k=N;k--;){M x=uw[k][c];r[k]=x&511;c=x>>9;}X g=0,e=0,t=0,co=jl X3 T k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x0[r[k]];t+=qQ[r[k]];}X f=(j9+g)/(j9+100.*(Ue))*100*exp(-co*qx-.002*e)Y f>vn)vn=f,jf=r,dh=g;if(co<=qP&&f>qi)qi=f,dj=r;}}Zw go(xw&G,S qS){}};Xg KMX=.3;E xw gd;E hy bm;Wd eo(qd&z7,X jw Wt h2=w1;w1=0;Yg>p(N);Y2)p[i]=i;sort(p.Zu,p.Uk,[](Yx,S b F x=lo[a]+hi[a],y=lo[b]+hi[b]U4 x<y||(x==y&&a<b);});gd.qy(1/(j9+88.*(Ue)))Y gd.qT>(gd.pr.Xh?KMX+.2:KMX)*N)O bm.xx();gd.t8(p.Vc)B top=-1;Z z6=0;z6<6;z6++T z6){gd.t8(bm.jf.Vc);gd.k0=-1 Y8(gd.xp,N,1.);gd.f8(1/(j9+bm.dh));}gd.f7(20);gd.dd(z6?3:6,12,8,.6);bm.jw=z6?jw:0;Z w=z6?30000:100;;w*=10){bm.go(gd,w)Y!bm.jf.Xh||w>3000)Y5}if(bm.jf.Xh)Y5 if(bm.qi>top){top=bm.qi;z7.xx(bm.dj);qp(z7)Y7(z6&&top>0)||Z1>jw)Y5 if(bm.qi<0)gd.mu*=1.5;}bm.uw V2 Y top>0)w1=h2;R top>0;}Xc yt(qd&z7,Up){Zl<ll>wn(N*N),qy(N)C Zx Xt)qy[v]+=wn[u*N+v]=P 0LL,qQ[v]*x0[u]-qQ[u]*x0[v])Zg X qg:{1.,4.,.3,12.,2.,.75,.1,30.,1.5,6.,.5,1000.}){V xl=qy;V p=jt(Yo a,S v){R(a<0?0:cw(a,v)/kb)-qg*xl[v]/qP+.04*zg.h3()/N;},Yo u){Xt)xl[v]-=wn[u*N+v];})Y zf(p)){qd s;s.xx(p)Y Ur<=qP&&(z7.q9>qP||s.qD()>z7.qD()))z7=s;}}}
#undef Z
#undef X
#undef S
#undef R
#undef E
#undef L
#undef K
#undef M
#undef D
#undef H
#undef Y
#undef V
#undef J
#undef U
#undef O
#undef F
#undef W
#undef C
#undef T
#undef Q
#undef I
#undef P
#undef B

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
#define Z for(int
#define X double
#define S int
#define R return
#define E static
#define L const
#define K continue;
#define M unsigned
#define D uint32_t
#define H float
#define Y ;if(
#define V auto
#define J [505]
#define U s.p
#define O R Zo
#define F ){S
#define W s.PO
#define C ;Z
#define T ){if(
#define Q min(
#define I ;S
#define P max(
#define B ;X
LX E Yg>kq;S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Vg TL=atof(envs("ROUTE_TL","4.75"));RNG zg(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);synth();T_START=chrono::steady_clock::now();CPU_START=clock();N Wo;L0=zi();qP=zi();Qv.Xa(N);qQ.Xa(N);x0.Xa(N);dn.Xa(N);j9=0;Y2){Qv[i]=w3();qQ[i]=zi();x0[i]=zi();dn[i]=zi();j9+=Qv[i];jl+=x0[i]*L0+qQ[i]*dn[i];}SR.Xm(Zm)N*N,0)V6 Zq<Ws)N*N;Wx SR[i]=Q vv(),100000u)V6 Zq<Ws)N*N;Wx SR[i]|=Q vv(),1000u)<<17;S qR Wo;z9.Xm N,{});jk.Xm N,{})C e=0;e<qR;e++Un Wo-1,v Wo-1;z9[u].Z0 v);jk[v].Z0 u);}lo.Xa(N);hi.Xa(N);Y2){lo[i]Wo-1;hi[i]Wo-1;}{Yg>xg(N),m8(N);kq.Xa(N);Y2)kq[i]=i;sort(kq.Zu,kq.Uk,[&]Yj{R jm(a)>jm(b);});Y2)xg[kq[i]]=Q hi[kq[i]],P lo[kq[i]],i))*512+i;sort(kq.Zu,kq.Uk,[&]Yj{R xg[a]<xg[b];});Y2)m8[kq[i]]=i;V o=qQ,p=x0;V l=lo,h=hi;V a=z9,b=jk;V q=SR;Y2 Un=kq[i];qQ[i]=o[u];x0[i]=p[u];lo[i]=l[u];hi[i]=h[u];z9[i]=a[u];jk[i]=b[u]C&x:z9[i])x=m8[x]C&x:jk[i])x=m8[x];Xe)SR[Ws)i*N+j]=q[Ws)u*N+kq[j]];}}qB=j9+100.0*(Ue);qx=Uh/(X)qP;ka();Y2)yv[i]={S(qQ[i]),S(x0[i]),Xn(lo[i]),Xn(hi[i])}B wq=0;U1<N;a++Wt m=0;Z b=0;b<N;b++)m=P m,sv(a,b));wq+=m;}kb=P Uh,j9+0.7*wq);cx=.15;u6();jo(Uh/kb);zz();Yg>cu=k4([](S,S v){R jm(v);}
)Y cu.Xh||!zf(cu)){Zl<Wl>d9(N,0);cu V2;fi(d9,0,&cu)Y7!zf(cu))R 1;qd z7;z7.xx(cu);qp(z7)Y N>=2 T N>=12&&!eo(z7,TL*.5)){yt(z7,zg);qp(z7)Zg;z7.q9>qP&&Z1<TL*.9;){qd a=z7;ul(a,zg,Q TL*.96,Z1+TL*.065))Y a.q9<z7.q9)z7=a;}}{S vo=0;V9)vo+=hi[i]-lo[i];zy.x7=vo>.26*N*N&&qR<2*N;X vh=N>=150&&vo>.22*N*N&&qR<3*N?.95:.95;n9(z7,zg,TL*(N<50?.962:vh),.7);z7=xs.p.Xh?z7:xs;if(N>=50&&!xs.p.Xh Wt tm=Z1 Y fe.n)fe.wh(z7,Q TL*.985,tm+TL*0.05));}}qd s=xs.p.Xh?z7:xs;t6(s,TL*0.994)Y!xs.p.Xh&&Z1<TL){s=xs;t6(s,TL);}}Uo&vq=(!xs.p.Xh&&zf(xs.p)&&x5(xs.p)<=qP)?xs.p:z7.p;printf("end %.0f F %.6f\n",1e3*Z1,ke)U4 0;}
