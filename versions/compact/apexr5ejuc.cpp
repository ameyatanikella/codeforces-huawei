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
#else
#define HX
#define LX
#define CW
#endif
using namespace std;using ll=long long;static chrono::steady_clock::time_point T_START;static clock_t CPU_START;static bool CPU_BUDGET=false;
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
#if defined(__x86_64__)
#include <immintrin.h>
#endif
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize("O3")
#endif
#if defined(__x86_64__) && defined(__GNUC__) && !defined(__clang__)
static inline bool wpHasAVX2(){static bool ok=__builtin_cpu_supports("avx2");return ok;}__attribute__((target("avx2")))static int wpRunAVX2(const int16_t*LOK,const int16_t*HIK,const int16_t*wt,int i,int to,int sh,int&diff){const __m256i vsh=_mm256_set1_epi16((short)sh),v0=_mm256_setzero_si256(),v8=_mm256_set1_epi16(8);__m256i sum=v0;for(;i+15<=to;i+=16){__m256i x=_mm256_sub_epi16(_mm256_loadu_si256((const __m256i*)(LOK+i)),vsh);__m256i y=_mm256_add_epi16(_mm256_loadu_si256((const __m256i*)(HIK+i)),vsh);__m256i d=_mm256_max_epi16(_mm256_max_epi16(x,y),v0);if(_mm256_movemask_epi8(_mm256_cmpgt_epi16(d,v8)))return-1;sum=_mm256_add_epi16(sum,_mm256_mullo_epi16(d,_mm256_loadu_si256((const __m256i*)(wt+i))));}__m256i s32=_mm256_madd_epi16(sum,_mm256_set1_epi16(1));__m128i lo=_mm_add_epi32(_mm256_castsi256_si128(s32),_mm256_extracti128_si256(s32,1));lo=_mm_add_epi32(lo,_mm_shuffle_epi32(lo,0x4E));lo=_mm_add_epi32(lo,_mm_shuffle_epi32(lo,0xB1));diff+=_mm_cvtsi128_si32(lo);return i;}
#endif
static inline bool wpRunSimd(const int16_t*LOK,const int16_t*HIK,const int16_t*wt,int from,int to,int sh,int&diff){int i=from;
#if defined(__x86_64__)
#if defined(__GNUC__) && !defined(__clang__)
if(to-from>=15&&wpHasAVX2()){i=wpRunAVX2(LOK,HIK,wt,i,to,sh,diff);if(i<0)return false;if(i>to)return true;}
#endif
const __m128i vsh=_mm_set1_epi16((short)sh),v0=_mm_setzero_si128(),v8=_mm_set1_epi16(8);__m128i sum=v0;for(;i+7<=to;i+=8){__m128i x=_mm_sub_epi16(_mm_loadu_si128((const __m128i*)(LOK+i)),vsh);__m128i y=_mm_add_epi16(_mm_loadu_si128((const __m128i*)(HIK+i)),vsh);__m128i d=_mm_max_epi16(_mm_max_epi16(x,y),v0);if(_mm_movemask_epi8(_mm_cmpgt_epi16(d,v8)))return false;sum=_mm_add_epi16(sum,_mm_mullo_epi16(d,_mm_loadu_si128((const __m128i*)(wt+i))));}if(i<=to){static const int16_t id0[8]={0,1,2,3,4,5,6,7};__m128i x=_mm_sub_epi16(_mm_loadu_si128((const __m128i*)(LOK+i)),vsh);__m128i y=_mm_add_epi16(_mm_loadu_si128((const __m128i*)(HIK+i)),vsh);__m128i d=_mm_max_epi16(_mm_max_epi16(x,y),v0);d=_mm_and_si128(d,_mm_cmpgt_epi16(_mm_set1_epi16((short)(to-i+1)),_mm_loadu_si128((const __m128i*)id0)));if(_mm_movemask_epi8(_mm_cmpgt_epi16(d,v8)))return false;sum=_mm_add_epi16(sum,_mm_mullo_epi16(d,_mm_loadu_si128((const __m128i*)(wt+i))));}__m128i s32=_mm_madd_epi16(sum,_mm_set1_epi16(1));s32=_mm_add_epi32(s32,_mm_shuffle_epi32(s32,0x4E));s32=_mm_add_epi32(s32,_mm_shuffle_epi32(s32,0xB1));diff+=_mm_cvtsi128_si32(s32);
#else
for(;i<=to;i++){int x=LOK[i]-sh,y=HIK[i]+sh,d=x>y?x:y;if(d<0)d=0;if(d>8)return false;diff+=d*wt[i];}
#endif
return true;}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif
#define V double
#define L for(int
#define I int
#define X return
#define Ze static
#define E const
#define Zg vector
#define C continue;
#define K uint32_t
#define Zj ;for(
#define Zk push_back(
#define Zl unsigned
#define S ;if(
#define Zn false;
#define Zo struct
#define Zp elapsed()
#define Zq u=0;u<N;u++)
#define Zr (size_t
#define Zs uint64_t
#define T auto
#define U s.p
#define Zv size_t
#define Zw void
#define Zx .begin()
#define Zy v=0;v<N;
#define J [505]
#define Z0 qb&s
#define Z1 .size()
#define A bool
#define Z3 >>19)*.000002
#define Z4 524287)
#define Z5 i=0;i<N;i++)
#define W Zg<I
#define Z7 numeric_limits<V>::infinity()
#define Z8 Ze inline
#define P ){I
#define Ya E Z0,E q2&m
#define Yb Z0,E q2&m
#define Yc E Z0
#define D X Zn
#define Ye L k=0;k
#define Yf L i=0;i
#define Yg I a=m.a,b=m.b,c
#define Q ){if(
#define Yi (I a,I b)
#define Z ;L
#define Yk L k
#define Yl else
#define R min(
#define Yn [&](I
#define Yo L Zy v++)
#define Yp while(
#define Yq X true;
#define Yr a=m.a,b=m.b,c
#define Ys sizeof(I)
#define Yt s.PO
#define Y ;I
#define Yv Ze Zw
#define Yw constexpr I
#define Yx L a=0;a
#define Yy break;
#define Yz IN[IP]>='0'&&IN[IP]<='9')
#define Y0 I a
#define Y1 s.q3
#define Y2 int16_t
#define F max(
#define Y4 s.PP
#define Y5 s.qj
#define Y6 __builtin_ctzll
#define Y7 empty()
#define Y8 U[k]
#define Y9 second
#define Xa front
#define Xb clamp(
#define Xc Ze I
#define Xd zm[u*qe+v]
#define Xe E V
#define Xf }if(
#define Xg Ze V
#define H ;V
#define Xi L j=0;j
#define Xj Yl if(
#define Xk q1.qp
#define Xl )C I
#define Xm s,m)
#define Xn zm[(u)*qe+(v)].j
#define Xo short
#define Xp E I
#define Xq hi[v]
#define Xr fill_n
#define Xs RNG&q1
#define Xt m.c
#define Xu s.at
#define Xv U[i
#define Xw q1.qn()
#define Xx Zg<char>
#define Xy Zl e=Xd.j;Xd.fv=float(
#define Xz .001+38*R.01,Y5)
#define X0 .001*Y5
#define X1 Y1[v]
#define X2 U.data()
#define X3 resize
#define G m.a
#define X5 V qf,V
#define O 1.0
#define X7 lo[v]
#define X8 (IN[IP++]-'0')
#define X9 float
#define Va qi.qk
#define Vb swap
#define Vc copy_n
#define Vd __builtin_ctz
#define Ve -0.002*rv
#define Vf ql(s);
#define Vg &65535
#define Vh L Zy++v
#define Vi IN[IP]==
#define Vj Z a=0;a
#define Vk >>17)
#define Vl .end()
#define Vm Yf<=N;i++)zm[
#define Vn s.qq
#define Vo i].fv=0.f;zg=Y5;x0=_sl
#define Vp 1e-12
#define Vq L Zq
#define Vr (I)
#define Vs E{X
#define Vt ;}I
#define Vu _sl=X0;Vq Yo{Xy(e&Z4*_sl
#define Vv k+1]
#define Vw nth_element
#define Vx first
#define Vy ){V
#define Vz )C V
#define V0 assign(N
#define V1 m.x7
#define V2 jv[v]
#define V3 x,I y
#define V4 I v){X
#define V5 Yf<N;++i
#define V6 qi.qn[u]
#define V7 Yt[b]-Yt[a]
#define V8 e Z3);}Vm i*qe+N].fv
#define V9 a,b)
#define Ua ;Ye<N;k++
#define Ub Y4[b]-Y4[a]
#define Uc Vn+=m.dC;s.Gi+=m.wz
#define Ud Z8 A
#define Ue ++P
#define Uf memcpy
#define Ug true
#define Uh I v
#define Ui >>32)
#define Uj E W>
#define Uk Xt+1
#define Ul ;memmove(p
#define Um ,qo.nv
#define Un ,qo.nj
#define Uo Yc,E qa&w
#define Up )if(
#define Uq Uc;s.Ei+=m.w0;s.k4(
#define Ur qo.nu[0]Um[0]Un[0]
#define Us qo.nu[1]Um[1]Un[1]
#define Ut qo.nu[2]Um[2]Un[2]
#define Uu hi[u]
#define Uv =0;L
#define Uw Vu-(V8=zm[N*qe+Vo;
#define Ux Ze W
#define Uy sn[v]
#define Uz Z0,qa&w
#define U0 xr.p.Y7
#define U1 m.b
#define U2 u,v)
#define U3 )*qe+
#define U4 q1.np()
#define U5 u][v]
#define U6 p[k]
#define U7 Yn i,I j
#define U8 v=0;Yp Yz v=v*10
#define U9 O/F O,kz+s.su)
#define Wa x=U[p1],y=U[p2
#define Wb clear()
#define Wc N-1
#define Wd ;}Zw
#define We ,y=U
#define Wf i][j]
#define Wg v:xq[u]
#define Wh Zj Zv i=0;i
#define Wi vp[x]+k5[y]
#define Wj K k){X I((k*0x9e3779b1u)>>
#define Wk L v
#define Wl 0;V
#define Wm =Vr zn()
#define Wn Yo if(wn[v]
#define Wo Yi{X(a<0||b<0)
#define Wp E K M=0x1FFFFu;m.wz=I((n1
#define Wq 131071)
#define Wr (K)
#define Ws Zk v)
#define Wt ;}Yl
#define Wu }template<class
#define Wv )C if(
#define Ww u:zu[v]
#define Wx ~0ULL
#define Wy back()
#define Wz qz&&qd
#define W0 je.q7
#define W1 lo[u]
#define W2 Z Zy++v
#define W3 N;++k
#define W4 V z4,X5
#define W5 pair<I,I
#define W6 xf[1].kx
#define W7 u==N||v==N
#define W8 P p1=G,p2=Xt
#define W9 Yk=a;k<b;k
#define Qa P Yr=m.j,d=Uk
#define Qb V)Gi*0.001;s9=(V)Ei*0.001
#define Qc x,y)
#define Qd F 0.,mc.zi-wd)-vb-1.e-12
#define Qe e&Z4*x0-(e Z3);}inline V
#define Qf copy
#define Qg I k
#define Qh m.dC
#define Qi ){T
#define Qj s,q1
#define Qk r.qp
#define Ql w.qm
#define Qm ;}Z8 V
#define Qn -I((o1 Vk+(o2 Vk+(o3 Vk
#define Qo Ze A
#define Qp V qg
#define Qq >>16
#define Qr U Zx
#define Qs std::move
#define Qt qf,qc
#define Qu b=0;b
#define Qw I((n1 Vk+(n2 Vk+(n3 Vk
#define Qx U1-G,y=Uk-U1,t J S x
#define Qy S t>qg)Yy V qv=(t-qy)
#define Qz jyd,jox},{hx,hy,jod},Ug
#define Q0 xo>=0?xo:y5[Xw&4095]/z4
#define Q1 reverse
#define Q2 )S
#define Q3 F 0
#define Q4 }CW Yv
#define Q5 i+1
#define Q6 qa::zd
#define Q7 Y5*.001
#define Q8 Xv-1]
#define Q9 ,qo.ov
#define Ja ,qo.oj
#define Jb kb(s,m
#define Jc r.qn()
#define Jd U[g-1]
#define Je h.wy[0]
#define Jf q2 m S!ut(Qj,m)Vz d=Jb
#define Jg 0x9e3779b97f4a7c15ULL
#define Jh ==0
#define Ji 1ULL<<
#define Jj ;Xf
#define Jk .002*
#define Jl i])
#define Jm >>19)-I
#define Jn p+x,Ys*y)
#define Jo s.zt(G,Xt);
#define Jp Ya P Yr=Xt,cz=b-a,c2
#define Jq dn[pz(zi)]S h.zi!=zi
#define Jr 0.0
#define Js size
#define Jt __builtin_popcountll
#define Ju begin
#define Jv Z Zq
#define Jw Ze Yw
#define Jx E T
#define Jy Zg<V
#define Jz Zr)a
#define J0 0;I
#define J1 };Zo
#define J2 U[a
#define J3 0,sizeof
#define J4 i,j,k
#define J5 zm[xi*qe
#define J6 xf[0].kx
#define J7 ts+(b-a)
#define J8 {u,y,o},
#define J9 w=0;w<sm;w++
#define Ka u=0;u<N;++u
#define Kb Wh<q Z1;i++)for(T&e
#define Kc Jl,I(jv[Jl,Y2(lo[Jl
#define Kd i=Wc;i>=0;i--P u=yp
#define Ke t,Ys*x)Wt{Uf(t,Jn Ul
#define Kf 56&15)<us&&na)u=jh[(
#define Kg wz=dg;m.w0=dr;qo={J8
#define Kh X(Wi-(q&Z4*sl+(q Z3
#define Ki R 1.,
#define Kj Y1[u]
#define Kk (q0&8191)Jh
#define Kl Zg<pair<string,W>>
#define Km ++kn){V5 Vy qh=-1e6
#define Kn Q x==N||y==N)X 0.
#define Ko K e=zm[(x U3(y)].j
#define Kp Qt,zq-1)){pf.f6(wy)
#define Kq __builtin_popcount
#define Kr ;X
#define Ks }X
#define Kt (V
#define Ku ;}V
#define Kv e.to
#define Kw q2&m
#define Kx 1;if
#define Ky wb.n
#define Kz Zp>=qg
#define K0 q9,v)
#define K1 jx.Zk{
#define K2 Y8])D
#define K3 k-1]
#define K4 (k<64?a:b)
#define K5 Xs,I l,I r,A uq
#define K6 *q6,-0.5*zf,2.0*zf
#define K7 Wo?Jr:Kt)(SR[Jz*N+b
#define K8 (i==g?zm[xj*qe+yj]
#define K9 Q!(k&3)&&Zp>p5)Yy
#define Ha ={I(sn[Kc,Y2(hi[Jl
#define Hb g[q[i]]Up e.t0>Vp&&
#define Hc p=X2+G,x=Qx<y){Uf
#define Hd [i]-vp[j]:qr[Wf-k5
#define He qo.ou[0]Q9[0]Ja[0]
#define Hf qo.ou[1]Q9[1]Ja[1]
#define Hg qo.ou[2]Q9[2]Ja[2]
#define Hh s);xa();fj(qd);zy(
#define Hi Wh<Zr)N*N;i++)SR[i
Zo RNG{Zs s;explicit RNG(Zs x):s(x?x:88172645463325252ULL){}Zs qn(){s^=s<<13;s^=s>>7;s^=s<<17;X s Ku np(){X(qn()>>11)*(O/9007199254740992.0)Vt qp(I n){X Vr(((qn()Ui*(Zs)Wr n)Ui;}};Ze E char*envs(E char*k,E char*d){E char*v=getenv(k)Kr v?v:d;}Ze Xx IN;Ze Zv IP=0;Yv ds(){IN.X3(1<<22);Zv xw=0 Zj;;Q xw==IN Z1)IN.X3(IN Z1*2);Zv r=fread(IN.data()+xw,1,IN Z1-xw,stdin)S r==0)Yy xw+=r;}IN.X3(xw);IN.Zk 0);}Yv wo(){Yp IN[IP]&&(Vi' '||Vi'\n'||Vi'\r'||Vi'\t'||Vi'\v'||Vi'\f'))IP++;}Ze ll zn(){wo();ll U8+X8;X v;}Ze K p8(){wo();K U8+Wr X8;v*=1000;if(Vi'.'){IP++;K zf=100;Yp Yz{v+=zf*Wr X8;zf/=10;}Ks v;}Xg t2(){wo()H U8+X8 S Vi'.'){IP++H f=0.1;Yp Yz{v+=X8*f;f*=0.1;}Ks v;}Xg _INV_SCAL=O;Zo SixJ{I nu[3],nv[3],ou[3],ov[3];K nj[3],oj[3];A ok=Zn}qo;Xc xh J,xl J;Ux>vm,vn;Xc N,qe=505;Ze ll L0,B;Ze Jy>Qv;Ze Zg<ll>sn,jv,tk;Ze Zg<K>SR;Ze Zg<W>>xq,zu;Yv t3(){xh[0]=xl[0]=0;Vq{xh[u+1]=xh[u]+Vr xq[u]Z1;xl[u+1]=xl[u]+Vr zu[u]Z1;}vm.X3(xh[N]);vn.X3(xl[N])Jv{Qf(xq[u]Zx,xq[u]Vl,vm Zx+xh[u]);Qf(zu[u]Zx,zu[u]Vl,vn Zx+xl[u]);}}Ux>lo,hi;Xg kz,s2;Z8 K sr Wo?0u:SR[Jz*N+b]Qm sv K7]&0x1FFFFu)*0.001 Qm rv K7]Vk*0.001 Qm ym(V su){X s2==0?Jr:log(F kz+su,Vp));}Xg q6=O;Z8 V tl(V su,V qj,V dG Q s2==0)X Jr;if(qj>O||kz+su+dG<O)X ym(su+dG)-ym(su)H x=dG*qj;if(x>=0.05||x<=-0.05)X ym(su+dG)-ym(su)Kr x*(O-x*(0.5-x*(O/3.0-x*0.25)))Qm wp(V z Vy zc=z>-20.0?z:-20.0;zc=zc<Jr?zc:Jr;int32_t j5=(int32_t)(12102203.0f*(X9)zc+1064986823.0f);X9 r;Uf(&r,&j5,sizeof r)H v=z>-20.0?Kt)r:Jr;X z>=Jr?O:v;}Qo zv;Ze ll vu;Ze ll zw(Uj&p){ll yo=0,c=vu;L a:p){c+=jv[a]*yo;yo+=sn[a];Ks c;}Yv ml(Uj&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N;k++){K v=SR[Zr)U6*N+p[Vv];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yv cr(Uj&p,V&su,V&s9){ll Gi,Ei;ml(p,Gi,Ei);su=(Qb;}Xg wq(Uj&p Vy su,s9;cr(p,su,s9)Kr ym(su)-Kt)zw(p)/Kt)B-0.002*s9;}Qo qu(Uj&p Q(I)p Z1!=N)D W>q3(N,-1)Ua Q U6<0||U6>=N||q3[U6]!=-1)D q3[U6]=k;}Vq{if(q3[u]<W1||q3[u]>Uu)D L Wg Up q3[u]>=q3[v])D}Yq}Zo h9{I o,p;Y2 e,l,w;};Ze h9 mo J;Ux>yp;Xc vv=0;Ze Zg<Zs>vw,vo;Ud t4 Yi{X(vw[Jz*vv+(b>>6)]>>(b&63))&1ULL;}Ud t5 Yi{E Zs*da=&vo[Jz*vv],*ab=&vw[Zr)b*vv]Z w=0;w<vv;++w)if(da[w]&ab[w])Yq D}Ud vx Yi{X a!=b&&!t4(V9&&F lo[a]+1,lo[b])<=R hi[a]+1,hi[b])&&!t5(V9;Q4 k2(){W>vy(N,0)Jv L Wg)vy[v]++;yp.Wb;W>st;Vq if(!vy[u])st.Zk u);Yp!st.Y7 P u=st.Wy;st.pop_back();yp.Zk u)Z Wg Up--vy[v]Jh)st.Ws Vt sm=(N+63)/64;vv=sm;Zg<Zs>t6(Zr)N*sm,0),em(Zr)N*sm,0)Z Kd[i]Z Wg){t6[Zr)u*sm+v/64]|=Ji(v%64)Z J9)t6[Zr)u*sm+w]|=t6[Zr)v*sm+w];}}L Z5{Uh=yp[i]Z Ww){em[Zr)v*sm+u/64]|=Ji(u%64)Z J9)em[Zr)v*sm+w]|=em[Zr)u*sm+w];}}vw=em;vo=t6;T mp=[&](E Zg<Zs>&bs,I u){W>yl;L J9){Zs x=bs[Zr)u*sm+w];Yp x P b=Y6(x);yl.Zk w*64+b);x&=x-1;}Ks yl;}Z round=0;round<4;round++){A kh=Zn L Kd[i];W>d=mp(t6,u)S d.Y7)C W>hs;Wk:d)hs.Zk Xq);sort(hs Zx,hs Vl)Y qh=Uu Zj Zv k=0;k<hs Z1;k++)qh=R qh,hs[k]-Vr(k+1)Q2 qh<Uu){Uu=qh;kh=Ug;}}L Z5{Uh=yp[i];W>a=mp(em,v)S a.Y7)C W>ls;L u:a)ls.Zk W1);sort(ls.rbegin(),ls.rend())Y qh=X7 Zj Zv k=0;k<ls Z1;k++)qh=F qh,ls[k]+Vr(k+1)Q2 qh>X7){X7=qh;kh=Ug;}Xf!kh)Yy}}Qo dt(E Xx&vz,I qy,W>*yl=nullptr){W>vy(N,0)Jv if(!vz[u])L Wg)vy[v]++;Zg<W>>wr(N+1);priority_queue<W5>,Zg<W5>>,greater<W5>>>yq;T mq=Yn v,Qg Q X7<=k)yq.push({Xq,v});Yl wr[X7].Ws;}Jv if(!vz[u]&&vy[u]Jh)mq(u,qy)Z k=qy;k<N;k++){Wk:wr[k])yq.push({Xq,v});wr[k].Wb S yq.Y7)D T[h,v]=yq.top();yq.pop(Q2 h<k)D if(yl)yl->Ws Z w:xq[v]Up--vy[w]Jh)mq(w,k+1);}Yq Wu t7,class ct>Ux>ki(t7 v1,ct cu){W>v2(N),ee(N),xx
;Xx vz(N)W2){v2[v]=zu[v]Z1;++ee[Xq];}Ye<W3 P qk=0,nq=k Zj;nq<N;++nq){qk+=ee[nq]S qk>=nq-k+1)Yy}I qh=-1,q9=k?xx.Wy:-1;V q4=-Z7 W2 Q vz[v]||v2[v]||X7>k||Xq>nq||Xq<k Vz x=v1(K0 S x>q4){qh=v;q4=x;}Xf qh<0)X{};xx.Zk qh);vz[qh]=1;--ee[hi[qh]]Z v:xq[qh])--v2[v];cu(qh);Ks xx;}Ux>j6(E function<V(I,I)>&v1){X ki(v1,[]Vr{});}Ux>x5(Uj&dw){W>jf(N)Ua)jf[dw[k]]=k;X j6(Yn,V4-Kt)jf[v];});}Xg up=O;Z8 V t8 Yi{X sv(V9-0.002*up*rv(V9;}Xg zj(V4 Uy==0?1e18:Kt)V2/Kt)Uy;}Zo nt{Zo s9{I to;V t0;I uq;};Zg<Zg<s9>>g;W>dm,it;explicit nt(I n):g(n),dm(n),it(n){}Zw yr(Y0,I b,V c){g[a].Zk{b,c,Vr g[b]Z1});g[b].Zk{a,0,Vr g[a]Z1-1});}A bfs(I s,I t){fill(dm Zx,dm Vl,-1);dm[s]=0;W>q{s}Kb:Hb dm[Kv]<0){dm[Kv]=dm[q[i]]+1;q.Zk Kv);Ks dm[t]>=0 Ku en(Uh,I t,V f Q v==t)X f;L&i=it[v];i<Vr g[v]Z1;i++){s9&e=g[v][i]S e.t0>Vp&&dm[Kv]==dm[v]+1 Vy d=en(Kv,t,R f,e.t0)Q2 d>Vp){e.t0-=d;g[Kv][e.uq].t0+=d;X d;}}Ks 0 Ku ur(I s,I t Vy f=0;Yp bfs(s,t)){fill(it Zx,it Vl,0);Yp V d=en(s,t,1e300))f+=d;Ks f;}Xx wu(I s){Xx j7(g Z1,0);W>q{s};j7[s]=1 Kb:Hb!j7[Kv]){j7[Kv]=1;q.Zk Kv);Ks j7;}};Ux>vf(E Xx&mr){W>za(N,0)Z Zy v++Up mr[v])L Ww Up mr[u])za[v]++;priority_queue<pair<V,I>>pq;Yo if(mr[v]&&!za[v])pq.push({zj(v),-v});W>yl;Yp!pq.Y7 P v=-pq.top().Y9;pq.pop();yl.Ws Z w:xq[v]Up mr[w]&&--za[w]Jh)pq.push({zj(w),-w});Ks yl;}CW Ux>ys(Qp){Xx wn(N,1)Y kj=N;W>yl;Yp kj>0&&Zp<qg){W>ms;Wn){A ok=Ug;L Ww Up wn[u]){ok=Zn Yy}if(ok)ms.Ws Vt dx=-1;Wk:ms)if(Uy==0){dx=v;Yy}if(dx>=0){yl.Zk dx);wn[dx]=0;kj--;C}I mt=ms[0]Z v:ms)if(zj(v)>zj(mt))mt=v;Xx sk(N,0);sk[mt]=1;V k3=zj(mt),zf=1;Wn)zf+=V2+k3*Uy Z eo=0;eo<40;eo Ue s=N,t=N+1;nt d(N+2)H q3=0;Wn Vy w=V2-k3*Uy S w>0){d.yr(s,v,w);q3+=w;}Xj w<0)d.yr(v,t,-w)Z Ww Up wn[u])d.yr(v,u,1e300)Ku f=d.ur(s,t)S q3-f<=1e-9*zf)Yy Xx q5=d.wu(s),sw(N,0)H sp=0,so=J0 dy=0;Wn&&q5[v]){sw[v]=1;sp+=V2;so+=Uy;dy++Jj!dy||so<=0)Yy V nl=sp/so;if(nl<=k3*(1+Vp))Yy k3=nl;sk=sw;}W>sa=vf(sk)Z v:sa){yl.Ws;wn[v]=0;kj--;}Xf kj>0)Wk:vf(wn))yl.Ws;X yl;Q4 wv(Kl>&jx,Xs,Qp){Zg<ll>mu(N*N),mv(N)Z Ka)Vh){ll p9=F 0LL,Uy*jv[u]-sn[u]*V2);mu[u*N+v]=p9;mv[v]+=p9;}Xe cv[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj V qf:cv Q Zp>qg)Yy T j8=mv;T q4=Yn q9,V4 t8(K0/up-qf*V(j8[v])/B+0.04*U4/N;};T cw=Yn u){Vh)j8[v]-=mu[u*N+v];};T xx=ki(q4,cw)S qu(xx))K1"joint",Qs(xx)});}}Ux>ww(E Jy>&w,I n,V sign){Xe INF=Z7;Jy>u(n+1,0),v(n+1,0),wx(n+1);W>p(n+1,0),wy(n+1,0);Xx t9(n+1)Z i=1;i<=n;i++){p[0]=i;I j0=0;fill(wx Zx,wx Vl,INF);fill(t9 Zx,t9 Vl,0);do{t9[j0]=1;I i0=p[j0],j1=Wl zk=INF;Xe*kk=&w[Zr)(i0-1)*n]Z j=1;j<=n;j++Up!t9[j]Vy kl=sign*kk[j-1]-u[i0]-v[j]S kl<wx[j]){wx[j]=kl;wy[j]=j0;Xf wx[j]<zk){zk=wx[j];j1=j;}}Xi<=n;j++Up t9[j]){u[p[j]]+=zk;v[j]-=zk Wt wx[j]-=zk;j0=j1;}Yp p[j0]!=0);do{I j1=wy[j0];p[j0]=p[j1];j0=j1;}Yp j0);Ks p;}CW Ux>v3(V&x6 P n=N+1;Xe cx=-1e7;Jy>w(Zr)n*n,cx)Vj<N;a++)L Qu<N;b++Q!vx(V9)C w[Jz*n+b]=t8(V9;}L Zy v++Q X7==0)w[Zr)N*n+v]=0;if(Xq==Wc)w[Zr)v*n+N]=0;}T p=ww(w,n,-1);W>fa(n)Z j=1;j<=n;j++)fa[p[j]-1]=j-1;x6=0;Yx<n;a++)x6+=w[Jz*n+fa[a]];W>cy(n,-1);T nw=[&](){fill(cy Zx,cy Vl,-1)Y c Uv s=0;s<n;s++Up cy[s]<0 P x=s;Yp cy[x]<0){cy[x]=c;x=fa[x];}c++;Ks c;}Y ep=nw();Yp ep>1 Vy qh=-Z7 Y ba=-1,bb=-1;Yx<n;a++Vy wa=w[Jz*n+fa[a]]Z b=a+1;b<n;b++Up cy[a]!=cy[b]Vy g=w[Jz*n+fa[b]]+w[Zr)b*n+fa[a]]-wa-w[Zr)b*n+fa[b]]S g>qh){qh=g;ba=a;bb=b;}}}Vb(fa[ba],fa[bb]);ep=nw();}W>er;L x=fa[N];x!=N;x=fa[x])er.Zk x)Kr er;}HX Zo qb{W>p,q3;Zg<ll>PO,PP;ll qq=
0,Gi=0,Ei=Wl su=0,s9=0,qj=O;Zw k4(){su=(Qb;qj=(kz+su>=O)?(O/(kz+su)):2.0 Wd xy(Uj&sc){p=sc;q3.V0,0);PO.V0+1,0);PP.V0+1,0);zt(0,Wc);qq=zw(p);ml(p,Gi,Ei);k4()Wd zt(Y0,I c){Yk=a;k<=c;k++){q3[U6]=k;PO[Vv=PO[k]+sn[U6];PP[Vv=PP[k]+jv[U6];}}V s7()Vs ym(su)-Kt)qq*q6-0.002*s9 Vt at(Qg)Vs(k<0||k>=N)?-1:U6;}J1 q2{I x7=0,a=0,b=0,c=0,wz=0,w0=0,j=0;ll dC=0;};Z8 Zw x8(Yc,Kw P Yr=Xt;I pa=Xu(a-1),x1=J2],xb=U[b-1],y1=U[b],yc=U[c],nc=Xu(c+1);K o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);qo.ok=Zn Wp&M)+(n2&M)+(n3&M))-I((o1&M)+(o2&M)+(o3&M));m.w0=Qw)Qn);ll OA=V7,PA=Ub,OB=Yt[c+1]-Yt[b],PB=Y4[c+1]-Y4[b];Qh=OB*PA-OA*PB;}Ud qs(Jp=c-b+1;Xp*p=X2,*q3=Y1.data(Q2 cz<=c2){Xp*sb=vm.data()Z k=a;k<b;k Ue u=U6,e=xh[u+1]Z pz=xh[u];pz<e;pz Ue q=q3[sb[pz]]S q>=b&&q<=c)D}}}Yl{Xp*pb=vn.data()Z k=b;k<=c;k Ue v=U6,e=xl[v+1]Z pz=xl[v];pz<e;pz Ue q=q3[pb[pz]]S q>=a&&q<b)D}}}Yq}Ud p3(Jp=c-b+1;W9++Up k+c2>hi[K2 Yk=b;k<=c;k++Up k-cz<lo[K2 X qs(Xm;}Z8 Zw w1(Yb P*Hc(t,p,Ys*x)Ul,Jn;Uf(p+y,Ke+y,p,Ys*x);Uf(p,t,Ys*y);}Jo}Z8 Zw ua(Yc,Kw W8;I Wa],a=Xu(p1-1),b=U[p1+1],c=U[p2-1],d=Xu(p2+1);K o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wp&M)+(n2&M)+(n3&M)+(n4&M))-I((o1&M)+(o2&M)+(o3&M)+(o4&M));m.w0=Qw+(n4 Vk)Qn+(o4 Vk);ll OM=Yt[p2]-Yt[p1+1],PM=Y4[p2]-Y4[p1+1];Qh=(sn[y]-sn[x])*PM+sn[y]*jv[x]+OM*jv[x]-sn[x]*jv[y]-OM*jv[y];}Ud jg(Ya W8,Wa]Z z:xq[x]P q=Y1[z]S q>p1&&q<=p2)D}L z:zu[y]P q=Y1[z]S q>=p1&&q<p2)D}Yq}Ud km(Ya W8,Wa]S hi[x]<p2||lo[y]>p1)D X jg(Xm;}Z8 Zw tn(Yb){Vb(U[G],U[Xt]);Jo}Z8 I yt(Xs Q N<=1)X 1;Zs r=Xw;K se=Wr(r Ui,sf=Wr r;I lim=(sf<3435973837u)?R Wc,12):(Wc)Kr 1+Vr(((Zs)se*Wr lim)Ui;}Ze Zg<W>>q8;Ux>tp,ub;Xg vp J,k5 J,qr J J,jy,w2,v4;Xc zq;Xg ny J J,es;Ze ll c3 J J;Xc c4 J,fb J;Yv w3(){Vq{I l=0,n=0;ll a J;Yo if(u!=v Q t4(U2||Xq<=W1)++l;Xj!t4(v,u)&&X7<Uu)a[n++]=Uy*jv[u]-sn[u]*V2;}sort(a,a+n);ll*p=c3[u];p[l]=0;Ye<n;++k)p[l+Vv=p[l+k]+a[k]Y x=c4[u]=F l,W1),y=fb[u]=R l+n,Uu);ll j9=*min_element(p+x,p+y+1)Z k=x;k<=y;k++)U6-=j9;}Vq L Zy v Ue l=F c4[u],c4[v]-1),r=R fb[u],fb[v]-1)S l>r){ny[U5=1e5;C}T f=Yn k){X c3[u][k]+c3[v][Vv;};Yp l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yl r=m;}ny[U5=q6*f(l);}}Yv ka(V t){jy=.72;w2=.55;v4=.48;zq=4;L Ka)Vh)qr[U5=vx(U2?sv(U2*t-Jk rv(U2-es*ny[U5:-1e9;L kn=0;kn<zq;Km,Y9=qh;Xi<N;++j Vy q=kn%2?qr[j]Hd[j]S q>qh)Y9=qh,qh=q;Xj q>Y9)Y9=q;Xf qh<-10)qh=0;if(Y9<-10)Y9=qh;V&x=kn%2?k5[i]:vp[i];x=.55*x+.45*(w2*Y9+(1-w2)*qh);}}}Yv ko(Yc){L kn=0;kn<2;Km;Xi<N;++j Q Y1[kn%2?i:j]==1+Y1[kn%2?j:i]Vz q=kn%2?qr[j]Hd[j];qh=F q,qh)Jj qh<-10 Vz&x=kn%2?k5[i]:vp[i];x=(x+qh)*.5;}}}Yv xa(){q8.V0,{})Vj<N;++a Qi&kk=q8[a]Z Qu<N;++b)if(vx(V9)kk.Zk b)Y qk=R 24,I(kk Z1));partial_sort(kk Zx,kk Zx+qk,kk Vl,Yn V3){X qr[a][x]-jy*k5[x]>qr[a][y]-jy*k5[y];});kk.X3(qk);}tp.assign(Zr)N*24,0);ub.V0,0)Vj<N;++a){ub[a]=Vr q8[a]Z1;Qf(q8[a]Zx,q8[a]Vl,tp Zx+Jz*24);}}Zo yu{Y2 qn J[16];Zl char yv J[16][16],xm J[16];Zw uc(){L Z5 Xi<qk;j Ue n=0;Ye<qk;k++Up qn[i][k]>=0&&qn[i][k]!=qn[Wf)yv[Wf[n++]=k;xm[Wf=n;}}I yw(I i,I j,Zl yx P n=xm[Wf;X n?yv[Wf[(yx*n)>>8]:j Vt qk=0,x9=0;Zw c5(Yc){V5)qn[Xv]][x9]=Xu(Q5);x9=(x9+1)&15;qk=R qk+1,16);uc();}};Ze yu qi;Xc z3 J,xn J;Xc yy J,jh J,na;Xc et,us;Xg eu,jz;Yv k6(Yc,Xs Q N<4)X;Xg ev J,fc J;Yf+1<N;++i P a=Xv],b=Xv+1];ev[i]=sv(V9*Y5 Ve(V9 Y fd=0;Xi<Va;j++)fd+=qi.qn[a][j]==b;yy[a]=fd;ev[i]+=eu*(.001+40*Y5)*fd/16.;fc[i]=ev[i
];}na=0;yy[U.Wy]=0;Xi<N;j++Up yy[j]<et)jh[na++]=j;I ew=((Wc)*58)/100;Vw(fc,fc+ew,fc+(Wc))H thr=fc[ew]Y qy=0;V5 Q Q5==N||ev[i]<thr||i-qy+1>=16||!Xk(16)){Yk=qy;k<=i;++k){z3[Y8]=i-k+1;xn[Y8]=k-qy+1;}qy=Q5;}}}Xc tq J,jw=0;Xg mw J;Yv v5(Yc){Ze pair<V,I>zi J;I n=0;Ye+1<W3 P a=Y8,b=U[Vv H v=sv(V9*Y5 Ve(V9;zi[n++]={v-F v,mw[a])-v4*k5[b],a};}jw=F 1,R n,N/10));Vw(zi,zi+jw-1,zi+n);Yf<jw;++i)tq[i]=zi[i].Y9;}Qo ut(Yc,Xs,Kw,Zl qd=0){Zs r0=Xw;K b0=Wr(r0 Ui,b1=Wr r0;if(N>=5&&b0<(qd?3650722201u:2018634629u)P x=Vr(((Zs)b1*Wr N)Ui,y;{Xp xb=Y1[tq[((b1 Qq)*Wr jw)Qq]],msk=-Vr((jw!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Xp px=U[x];E K cs=R qd?qd:24u,Wr ub[px]);Zs r1=Xw Y uu=0;if(qd&&Va>=4&&(r1 Ui<1073741824u P v=qi.qn[px][Xk(Va)]S v<0)D y=X1;}Xj!cs||Wr(r1 Ui<687194767u)y=Vr(((Zs)Wr r1*Wr N)Ui;Yl{K k1=1u+Wr(((Zs)Wr r1*cs)Ui Y my=tp[Zr)px*24+Xk(Vr k1)];y=Y1[my&0xFFFF];uu=my Qq;Xf y==x||y==x+1)D Zs r2=Xw Y sg=(qd||Wr(r2 Ui<2576980378u)?R 6,N):N;I kp=1+Vr(((Zs)Wr r2*Wr sg)Ui;E A lt=x<y;A sd=(r2&1ULL)!=0;if(uu&&((r2>>40)&3ULL))sd=(uu==2)S qd&&((r2>>42)&7ULL)<3ULL P sj=sd?z3[U[y]]:xn[px];kp=sj Vt a1=sd?x+1:Q3,x-kp+1),b1p=sd?y:x+1,c1=sd?R Wc,y+kp-1):y-1;I b2=sd?R x,y+kp):F y+1,x-kp+1);V1=0;G=lt?a1:y;U1=lt?b1p:b2;Xt=lt?c1:x;x8(Xm;Yq}if(N>=3&&b1<1073741824u P p1=Xk(N),d=1+yt(q1),p2=p1+d;if(p2>=N)D V1=1;G=p1;Xt=p2;U1=-1;qo.ok=Zn ua(Xm;Yq}K rl=Wr(Xw Ui Y xw=1+(rl>=2362232013u)+(rl>=3435973837u)S rl>=3951369912u)xw=4+Xk(5)Y d=yt(q1),i=Xk(N);E A fw=(Xw&1ULL)!=0;V1=0;G=fw?i:i-d;U1=fw?i+xw:i;Xt=fw?i+xw+d-1:i+xw-Kx(G<0||U1<=G||Xt<U1||Xt>=N)D x8(Xm;Yq}Ud yz(Ya Qa;W9++)Wk:xq[Y8]Up X1>=b&&X1<d)D Yk=c;k<d;k++)Wk:zu[Y8]Up X1>=b&&X1<c)D Yq}Ud fe(Ya Qa;W9++Up k+d-b>hi[K2 Yk=c;k<d;k++Up k+a-c<lo[K2 I uv=d-c-(b-a)S uv)Yk=b;k<c;k++Up k+uv<lo[Y8]||k+uv>hi[K2 X yz(Xm;}Yv tr(Yb Qa;I ts J;T p=X2;Qf(p+a,p+b,ts);Qf(p+c,p+d,J7)Ul+a+(d-c),p+b,(c-b)*Ys);Qf(ts,J7,p+d-(b-a));Qf(J7,J7+(d-c),p+a);s.zt(a,d-1);}Ud ja(Ya){X V1==2?fe(Xm:V1==0?p3(Xm:km(Xm;}Z8 Zw z7(Yb Q V1==2)tr(Xm;Xj V1==0)w1(Xm;Yl tn(Xm;Uq)Qm kb(Ya,I ff,V qf=O Q ff==0)X-Kt)Qh*q6;Xe v=tl(s.su,Y5,Kt)m.wz*0.001)-qf*Kt)Qh*q6-Kt)m.w0*2e-6;X(Vn+Qh>B&&Qh>0)?-Z7:v;}Xg v6(Yc,Xs,I ff Vy ex=J0 dy Uv it=0;it<4000&&dy<600;it++){Jf,ff)S d<0&&isfinite(d)){ex+=-d;dy++;}Ks dy?(ex/dy)/0.9:1e-6;}Ze qb xr;Xg xs=-Z7;Yv ql(Yc Q Vn>B)X;V f=s.s7(Q2 f>xs){xs=f;xr=s;}}Yv y2(Z0,Xs,Qp){qb v7=s;V T0=v6(Qj,0),s5=T0,z4=O/s5,qy=Zp Zj long it=0;Vn>B;it++Q(it&255)Jh Vy t=Zp Qy/F 1e-9,qg-qy);s5=T0*pow(1e-4,qv);z4=O/s5;}Jf,0)S d<0&&U4>=wp(d*z4)Wv!ja(Xm)C z7(Xm S Vn<v7.qq)v7=s;}s=Qs(v7);}Zo qa{Jw zl=1000000;A z5=Zn I q7=0,qm J={},sq J,xc J;alignas(32)Y2 c6[528]{},c7[528]{},qr[528]{};Zw c8(Yc){Ye<W3 P&w=xc[Y8];w=Xb w+(sq[k]?2:-1),4,20);mo[Y8].w=(Y2)w;}xy(s);Ye<W3)qm[Vv=qm[k]+sq[k];q7=qm[N];}Xc zd(Uh,Qg){X F{0,X7-k,k-Xq})Wd vq(Yc,Qg P v=Y8;c6[k]=X7-k;c7[k]=k-Xq;qr[k]=xc[v];sq[k]=qr[k]*zd(v,k)Wd xy(Yc){Ye<W3)vq(s,k)Vt zs(E Kw)Vs q7?qm[Uk]-qm[G]:0;Wu w4>A c9(I xz,I to,I sh,I&zb,w4&xd)E{if(xz>to)Yq if(xz==to P x=c6[xz]-sh,y=c7[xz]+sh,d=Q3,F Qc)S d>8)D zb+=d*qr[xz]Kr!xd(zb)Jj!wpRunSimd(c6,c7,qr,xz,to,sh,zb))D X!xd(zb);Wu w4>I zk(Ya,I v9,w4 xd)E{if(z5)X 0;E Yg=Xt;if(V1==2 P j=m.j,d=c+1,z=-v9 S!c9(a,b-1,d-b,z,xd)||!c9(j,c,a-j,z,xd)||!c9(b,j-1,d-j-b+a,z,xd))X zl;X z;Xf V1 P x=J2]We[c],u=zd(x,c),v=zd(y,a)S F U2>8)X zl;X qr[a]*u+qr[c]*v-sq[a]-sq[c]Vt zb=-v9;if(c7[a]+c-b+1>8||
c6[b]+b-a>8)X zl S!c9(a,b-1,c-b+1,zb,xd)||!c9(b,c,a-b,zb,xd))X zl;X zb Wd kc(Ya,I zb Q z5)X;Xp ga=q7;q7+=zb;E Y0=G,c=Xt;if(V1==1){vq(s,a);vq(s,c)Wt Yk=a;k<=c;++k)vq(s,k)S q7){Yk=ga?a:0;k<=(ga?c:Wc);++k)qm[Vv=qm[k]+sq[k]S ga&&zb)Yk=c+2;k<=N;k++)qm[k]+=zb;}}};Xg ey;Ze Xe y3=0.253,ez=1.29,w5=1.16;Ze Xe drop=2.4;Yv fg(Yc,I u P i=Kj,qk=Wl r=1./(Xz)H zi[24],zf=0.002+100.0*Y5;I*kk=tp.data()+24*u;Wk:q8[u]P j=X1,p=Xu(j-1)H e0=sv(U2*Y5 Ve(U2,lost=sv(p,v)*Y5 Ve(p,v)Y dv=Q6(v,i+(i<j)),du=Q6(u,j-(i<j));ll h0,h1;if(i<j){ll om=Yt[j]-Yt[Q5],pm=Y4[j]-Y4[Q5];h0=Uy*pm-V2*om;h1=om*jv[u]-pm*sn[u]Wt{ll om1=Yt[Q5]-Yt[j+1],pm1=Y4[Q5]-Y4[j+1],om2=Yt[i]-Yt[j],pm2=Y4[i]-Y4[j];h0=om1*V2-pm1*Uy;h1=sn[u]*pm2-jv[u]*om2 Ku e1=zf*R 0.5,0.06*dv)+Xb 0.65*V(h0)K6)H e2=zf*R 0.5,0.06*du)+Xb 0.65*V(h1)K6)Y my=((e1<=e2?2:1)<<16)|v;V mz=p<0?0:lost-vp[p]H q4=e0-ey*ny[U5-v4*mz-(1-v4)*k5[v]*jy-R e1,e2)-zf*(0.25*abs(i-j)/N)S p>=0)q4-=jz*zf*(yy[p]/16.0)S v==q8[u].Xa())q4+=.35*zf;V z=e0*r,reg=z-(k5[v]+vp[u])*r,di=abs(Q5-j),e3=r*ny[U5 H pu=h1*(r*q6),pv=h0*(r*q6)H pc=Xb R pu+.1*du,pv+.1*dv),-1.,3.)H je=.29*R 8.,.2*R du,dv))-.74*Ki.2*du)-.54*Ki.2*dv)H ji=1.9*z+3.02*reg-1.16*F 0.,reg)-1.18*mz*r-1.37*Ki e3);ji+=je-.4*R 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q8[u].Xa());ji-=ez*(p>=0?yy[p]/16.:0.);ji-=w5*(.39*Xb pu,-1.,3.)+.25*Xb pv,-1.,3.)-.24*Xb R pu,pv),-1.,2.)+.71*pc+.51*Xb pc,0.,2.));q4=(1.-y3)*q4*(r*4.9)+y3*ji-drop*(Q5==j)Y k=qk++;Yp k&&zi[K3<q4){zi[k]=zi[K3;kk[k]=kk[K3;--k;}zi[k]=q4;kk[k]=my;}}Xg kq(Yc Vy ex=Jr;Vh)ex+=abs(V(Uy)*Y4[N]-V(V2)*Yt[N])*q6;X Xb 0.003*N/(ex+0.1),0.45,4.0);}Xc w6 J[32],fh[25][32];Zo EJ{K j;X9 fv;};Ze EJ zm[505*505];Xg zg=0,x0=0;Yv fi(I u,Zl sh P cs=R sh,(Zl)ub[u]);Yf<32;++i P h=fh[cs][i];w6[u][i]=cs?tp[u*24+h]:u;}}Yv fj(Zl sh){Vm(i U3(N)].j=zm[(N U3(i)].j=0;Yk=1;k<=24;++k Vy e4=0,g=J0 j Uv i=1;i<=k;++i)g+=O/i;Yf<k;++i){e4+=g/k;g-=O/(Q5);Yp j<32&&(j+.5)<32*e4)fh[k][j++]=i;}}L Ka){fi(u,sh)W2){Xn=(sr(U2&Wq+((sr(U2 Vk<<19);}}}Xc fk=2,GAP=6,fl=3;Zo y4{Jw pd=4096;A js=false,fm=Zn long j7=J0 nz J;ll n5=0,fn=0,fo=Wl dz=0,uw=0,top=0,ud=Wl p4(Uo)Vs ym(s.su)-Vn*dz-Jk s.s9-uw*w.q7 Wd e5(Uo){Vc(X2,N,nz);n5=Vn;fn=s.Gi;fo=s.Ei;fm=!w.q7 Wd e6(Uo,long n Q!js||n==j7)X;j7=n;V f=p4(s,w)S f>top)e5(s,w),top=f Wd gb(Uz);Zw qy(Uo,long n,long t,RNG&r,W4 qc,V qv Q qv<.62||qv>=.958||!(t&pd))X;js=Ug;Qk(N)S jw&&Qk(4)<3)Qk(jw);dz=qf*q6;uw=qc;j7=n;e5(s,w);top=p4(s,w);ud=-log(1.-r.np())*2.4/z4 Ku w7(long t)Vs js?1.46-.91*V((t&(pd-1))+128)/pd:1.;}}jj;Ud e7(Yc,Xs,Kw){Zs r=Xw Y u=I((Zs(K(r))*N)Ui S I(r>>Kf(r Qq Vg)*na)Qq];Xj(r&3)Jh&&jw)u=tq[((r Qq Vg)*jw)Qq]Y id=0,x=Kj,e=w6[u][(r>>35)&31]Y v=e Vg;if(I((r>>47)&7)<fk&&Va>=4){id=((r>>56)*Va)>>8;v=V6[id]S v<0||Xu(x+1)==v){id=qi.yw(u,id,(r>>4)&255);v=V6[id]S v<0)D}e=v Vt y=X1 S y==x||y==x+1)D A za=x<y;A q5=((e Qq)&&((r>>40)&3))?A(e Vk:A(r>>42&1)Y kp=1+I(((r>>50 Vg)*GAP)>>14)S I((r>>43)&7)<fl)kp=q5?z3[v]:xn[u];{if(q5?(x+I(za)<X7-8||x+I(za)>Xq+8):(y-I(za)<W1-8||y-I(za)>Uu+8))D Xf!(e Qq)&&fk>I(r>>47&7)&&Va>=4 P n6=id;kp=Kx(q5){Yp y+kp<N&&qi.qn[U[y+kp-1]][n6]==U[y+kp])++kp Wt{Yp x>=kp&&qi.qn[U[x-kp]][n6]==U[x+1-kp])++kp;}}I z=q5?y+kp:x+1-kp;Y0=G=za?R x+1,Q3,z)):y;I b=U1=za?(q5?y:x+1):R x,F y+1,z))Y c=za?F y,R N,z)):x+1;Xt=c-1;I i=a?J2-1]:N,j=U[b-1],k=U[c-1],sk=J2],sq=U[b],sw=c==N?N:U[c];K n1=zm[i*qe+sq].j,n2=zm[j*qe+sw].j,n3=zm[k*qe+sk].j;K o1=zm[i*qe+sk]
.j,o2=zm[j*qe+sq].j,o3=zm[k*qe+sw].j;qo={{J4},{sq,sw,sk},{J4},{sk,sq,sw},{n1,n2,n3},{o1,o2,o3},Ug};K g=n1+n2+n3,h=o1+o2+o3;m.wz=I(g&Z4-I(h&Z4;m.w0=I(g Jm(h>>19);Qh=(Yt[c]-Yt[b])*(Ub)-(Y4[c]-Y4[b])*(V7);Yq}Xg y5[4096];Xc fp,fr;Ud fan(Yc,RNG&r,Kw,W4 e8,V&xo){Zs a=Jc,b=Jc Y u=I((Zs(K(a))*N)Ui S I(a>>Kf(a Qq Vg)*na)Qq];Xj!(a&3)&&jw)u=tq[((a Qq Vg)*jw)Qq]Y i=Kj+1,e=w6[u][a>>35&31],v=e Vg;if(I(a>>46&7)<fk&&Va>=4){v=V6[(a>>56)*Va>>8]S v<0)D e=v Vt j=X1 S i==j||i-1==j)D A q5=e Qq&&(a>>40&3)?A(e Vk:A(a>>42&1)S q5?Q6(v,i-(i>j))>8:Q6(u,j-(i<=j))>8)D I x=i==N?N:Xv],y=!j?N:U[j-1];ll q=Yt[j]-Yt[i],p=Y4[j]-Y4[i]H hz=q6*qf*p,s0=q6*qf*q;I kp=I(a>>43&7)<fl?(q5?z3[v]:xn[u]):1+I(((a>>50)*fr)>>14)Y mn=i<j?(q5?j+1:0):j+1,mx=i<j?(q5?N:i-1):i-Kx(mn>mx)D Qg=q5?R mx,j+kp):F mn,i-kp);K l=Xd.j,hx=zm[u*qe+x].j,hy=zm[y*qe+v].j,h=hx+hy;Xe zf=Q7;V th=1/z4,qh=J0 tt=-1;A _pr=(a&15)==5;V _lo=-.00032-.00018*(10000*Y5)Z t=0;t<fp;t Ue w=k+(q5?t:-t)S w>mx||w<mn)w=q5?mn+t-1:mx-t+Kx(w<mn||w>mx)Yy I o=w?U[w-1]:N,d=w<N?U[w]:N;K jyd=zm[y*qe+d].j,jox=zm[o*qe+x].j,jod=zm[o*qe+d].j;K ge=l+jyd+jox,v9=h+jod;I dg=I(ge&Z4-I(v9&Z4,dr=I(ge Jm(v9>>19)H xg=y5[b&4095]*th;V z=e8+dg*zf-dr*2e-6-(Yt[w]-Yt[Jl*hz+(Y4[w]-Y4[Jl*s0+xg;if(z>qh){qh=z;xo=xg;tt=w;m.Kg{v,d,x},J8{x,v,d},{l,Qz};Yy}if(_pr&&z>_lo){_lo=z;xo=xg;tt=w;m.Kg{v,d,x},J8{x,v,d},{l,Qz};}b>>=12;Xf tt<0)D k=tt;G=R{J4});Xt=F{J4})-1;U1=i+j+k-G-Xt-1;Qh=(Yt[k]-Yt[Jl*p-(Y4[k]-Y4[Jl*q;Yq}Xc y6,uz;Qo lift(Yb,qa&w,V xg,X5 qc,RNG&r P Yr=Uk;A qt=b-a<c-b;if(R b-a,c-b)>4||c-a<3)D Zs e9[8]={};T&kk=qt?vo:vw;T yr=Yn v Qi*p=&kk[vv*v]Z z=0;z<vv;z++)e9[z]|=p[z];}Y l=qt?b:a,h=qt?c:b;Yk=qt?a:b;k<(qt?b:c);k++)yr(Y8)Y p J,t J,n=0,f=0;A ft=uz&&Qk(16)<uz;I kd=-1;L d=0;d<h-l;d Ue k=qt?l+d:h-d-1,x=Y8;A fu=e9[x>>6]>>(x&63)&1 S!fu&&ft&&k==kd){fu=Ug;yr(x)Jj fu Q n>=y6)D t[n++]=x;if(ft&&((qt?z3[x]:xn[x])>1))kd=k+(qt?1:-1)Wt p[a+f++]=x;Xf!n||!f)D if(qt){Qf(Qr+a,Qr+b,p+a+f);Qf(t,t+n,p+c-n)Wt{Q1(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Qf(Qr+b,Qr+c,p+a+n)Vt dg=0,de=0,zk=-w.zs(m),u=Xu(a-1),v=u;ll po=Yt[a],dc Uv i=a;i<=c;i Ue x=i==c?Xu(c):p[i],y=Xu(i);K j=sr(u,x),k=sr(v,y);dg+=I(j&Wq-I(k&Wq;de+=I(j Vk-I(k Vk;u=x;v=y;if(i==c)Yy I d=Q6(x,i)S d>8)D zk+=d*w.xc[x];dc+=(po-Yt[Y1[x]])*jv[x];po+=sn[x]Jj Vn+dc>B||dg*X0-de*2e-6-qf*dc*q6+xg<=qc*zk)D Qf(p+a,p+c,Qr+a);s.zt(a,c-1);Vn+=dc;s.Gi+=dg;s.Ei+=de;s.k4();w.kc(s,m,zk);Yq}Xg ue[65536],n7,uf;Xc ra,n8;Qo fx(Yc,RNG&r,Kw,W4 qc,V&xo P a=(jw&&Qk(4)Jh)?(Y1[tq[Qk(jw)]]+1)%N:Qk(N)Y xw=R N-a,Qk(16)<n8?z3[J2]]:1+Qk(ra))Y b=a+xw,x=J2]We[b-1],gc=0,gd=N-xw;L i=a;i<b;i Ue u=Xv];gc=F gc,W1-i+a);gd=R gd,Uu-i+a)Z v:zu[u]Up X1<a)gc=F gc,X1+1)Z Wg Up X1>=b)gd=R gd,X1-xw)Jj gc>gd)D I l=Xu(a-1),h=Xu(b);T q4=U7){K z=sr(i,j)Kr I(z&Wq*Q7-I(z Vk*2.e-6;}H jy=qf*q6*(Ub),n9=qf*q6*(V7)H c0=q4(l,x)+q4(y,h)-q4(l,h)-jy*Yt[a]+n9*Y4[a];Zl zo=Jc Vg;V s5=n7/z4,ss=J0 q3=-1;V qh=c0+s5*uf*ue[Jc Vg]-R 2.e-3,qc*8)Z k=gc;k<=gd+xw;k++Q(k>=a&&k<=b)||(k<a?k:k-xw)<gc||(k<a?k:k-xw)>gd Xl i=Xu(k-1),j=Xu(k)H z=q4(i,x)+q4(y,j)-q4(i,j)-jy*Yt[k]+n9*Y4[k]H nx=ue[(zo+k)Vg]*s5;if(z+nx>qh)qh=z+nx,q3=k,ss=nx;Xf q3<0)D G=R a,q3);Xt=F b,q3)-1;U1=q3<a?a:b;x8(Xm;xo=F 0.,ss);Yq}Xc gf,d3 J[12],nr J;Yv zy(){L Zy v Ue n=Wl jf[12]Jv{if(qr[U5<-1e6 Vz x=qr[U5-jy*vp[u]Y t=R 11,n)S n==12&&x<=jf[11])C Yp t&&x>jf[t-1])jf[t]=jf[t-1],d3[v][t]=d3[v][t-1],t--;jf[t]=x;d3[v][t]=u;n=R
12,n+1);}nr[v]=n;}}Xc w8;Xg u0,k7,y7;Xg u1,fy,fz,jd;Ze array<ll,3>f2[24];Xc z8;Xc gg,pe;Xg m0;Zo h2{Jw M=4095;Zo rb{K k;I t;}dn[M+1];Ze K zi(I V3){X K((x<<9)|y)+1u;}Xc h(Wj(32-12))Wd Wb{memset(dn,J3 dn)Vt get(I V3)E{K k=zi(Qc;Jx&s=dn[h(k)]Kr s.k==k?s.t:0 Wd set(I V3,I t){K k=zi(Qc;dn[h(k)]={k,t};}}u2;Xc ca,f3;Z8 Zw d4(Uz,E Kw,I zb Q w.z5){z7(Xm;X Vt*Hc(t,p,Ys*x)Ul,Jn;Uf(p+y,Ke+y,p,Ys*x);Uf(p,t,Ys*y)Vt ga=w.q7;w.q7+=zb;I qy=ga?Ql[G]:0;ll o=Yt[G],r=Y4[G]Z k=G;k<=Xt;k Ue v=Y8;T&z=mo[v];X1=k;Yt[Vv=o+=z.o;Y4[Vv=r+=z.p;I l=w.c6[k]=z.e-k,h=w.c7[k]=k-z.l,b=w.qr[k]=z.w;w.sq[k]=b*Q3,F l,h));Ql[Vv=qy+=w.sq[k]Jj w.q7 Q!ga)fill(Ql+1,Ql+G+1,0)S!ga)fill(Ql+Xt+2,Ql+N+1,qy);Xj zb)Yk=Xt+2;k<=N;k++)Ql[k]+=zb;}Uq);}Zo ug{Y2 zz J[16]Y x9=0;A jh=Zn Zw jb(){Vq Xr(zz[u],16,-1)Jv L t=0;t<Va;t Ue v=V6[t]S v>=0)zz[v][t]=u;}}Zo gh{I J4;}Y rc(Yc,I g,gh*vj,I dq Q!jh||Va<4)X 0;Xp u=Jd,v=U[g]Y m=0,l=0,r=0,v9[4],yl[4],t=x9;T gi=U7,Qg Q i<j?(k<i||k>j):(k>j&&k<i))vj[m++]={J4};}S++x9>=Va)x9=0;T yr=U7,I t P a=Q8,b=U[j]Y h=i-1,k=j+1;h=Q3,i-xn[a]),k=R N,j+z3[b]);gi(J4);gi(i,j,h);};Yw d5=2;L z=0;z<Va;z++){t=(t+1==Va?0:t+1)Y a=zz[v][t],b=V6[t]S a==u||b==v Xl i=a==-1?-1:Y1[a]+1,j=b==-1?-1:Y1[b]S i==-1&&j==-1)C A p=l<d5&&a!=-1&&i!=g+1,q=r<d5&&b!=-1&&j+1!=g;L x=0;x<l;x++Up v9[x]==a)p=Zn L x=0;x<r;x++Up yl[x]==b)q=false S(p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gi(g,j,i)S p){v9[l++]=a;yr(i,g,t)Jj q){yl[r++]=b;yr(g,j,t)Jj l>=d5&&r>=d5)Yy}X m;}}z9;Zo Tide{I at=2048,d6[16384]Y jb(ll c,ll g,ll e)E{Zs t=c*Jg+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;X t>>50;}A cb(Ya,V kr)Vs at-d6[jb(Vn+Qh,s.Gi+m.wz,s.Ei+m.w0)]<=32 Wd k8(Yc){d6[jb(Vn,s.Gi,s.Ei)]=++at;}}tu;Xc cc[24][3],uh[24][3];Zo Relief{V zp=0,f4=0,zr,jk,vg,j9=0;Zw xy(){zp=0;zg=0 Wd kc(Yc,V qv){zr=X0;jk=Xz H j8 J;T f5=Yn u,Uh){Zl e=Xn;X vp[u]+k5[v]-(e&Z4*zr+(e Z3;};Ye<Wc;k++)j8[k]=f5(Y8,U[Vv)Y x=Wc-F 1,N/32);Vw(j8,j8+x,j8+Wc)H h=j8[x]+.035*jk S!j9)j9=h;Yl j9+=.22*(h-j9);f4=F.03*jk,j9);zp=.79;zp*=Xb.958-qv,0.,.16)*6.25;vg=.70*jk;Vq Yo{X9 r=X9(zp*Xb f5(U2-f4,0.,vg));Xy(e&Z4*zr-(e Z3)+r;}zg=Y5;x0=zr;Vm(i U3(N)].fv=zm[(N U3(i)].fv=0.f;}inline X9 eg(I u,Uh)E{if(W7)X 0.f;I pz=u*qe+v;T ej=zm[pz];Zl e=ej.j;X ej.fv-X9((Qe m1(I V3,I z,I sk,I B,I sw)Vs eg(x,B)+eg(y,sw)+eg(z,sk)-eg(x,sk)-eg(y,B)-eg(z,sw);}inline X9 tv(I u,Uh,K e)E{if(W7)X 0.f;X Xd.fv-X9((Qe yr(Ya)E{if(!zp||V1)X 0.;if(qo.ok){X(tv(Ur)+tv(Us)+tv(Ut))-(tv(He)+tv(Hf)+tv(Hg));}Yg=Xt;X m1(a?J2-1]:N,U[b-1],U[c],J2],U[b],c+1<N?U[c+1]:N);}}k9;Zo cd{Zo Way{Xo a,b;J1 rb{K zi;Way wy[2];};Jw RM=16383;rb dn[RM+1];Ze K mk Yi{X K((a<<9)|b)+1u;}Xc pz(Wj(32-14));}Zo m2{Xo i,j,x,y;};m2 k8(Ya,I g P l=G,c=U1,h=Uk;I zs=g==l?h:g==c?l:c,ui=g==l?c:g==c?h:l;Y0=Jd,b=U[g],x=Xu(zs-1),y=Xu(ui)Kr{(Xo)a,(Xo)b,(Xo)x,(Xo)y}Wd f6(m2 u Q zv)Vb(u.i,u.j),Vb(u.x,u.y);K zi=mk(u.i,u.j);T&h=Jq){h.zi=zi;Je=h.wy[1]={0,0};}Xo ux=Xo(u.x+2),uy=Xo(u.y+2)S Je.a!=ux||Je.b!=uy){h.wy[1]=Je;Je={ux,uy};}}I d7(Yc,I g,ug::gh*dq,I tc P a=Jd,b=U[g]S zv)Vb(V9;K zi=mk(V9;Jx&h=Jq)X tc;Wk=0;v<2;v++Qi q=h.wy[v]S!q.a)Yy I x=q.a-2,y=q.b-2;if(zv)Vb(Qc Y i=x<0?0:Y1[x]+1,j=y<0?N:Y1[y]S i==g||j==g)C T yr=Yn p,I q,Qg Q p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)X;if(p<q?(p<k&&k<q):(k<=q||k>=p))X;if(k==q||k==p)X;dq[tc++]={p,q,k};}S j<N)yr(g,j,i);Xj i>0)yr(i,g,j);Ks tc;}}pf;Zo Memo{Zo Cell{Zl zi;I rd;X9 y8;}re[32768];Zl p4(Ya){
Zl x=U[G]*509+U[U1]We[Xt]*509+U[U1-1];Zl z=(Xu(G-1)+1)*509+Xu(Uk)+1;X x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}rf;Zo eh{I r J,l J;Zw zt(Yc Vy b J,d J;Xr(b,N,-1e20);Xr(d,N,-1e20);T kg=Yn u,Uh Q W7)X 0.;Zl h=Xn;X(h&Z4*X0-(h Z3-vp[u]-k5[v];}Z Z5{I p=i?Q8:N,u=Xv];r[u]=u;if(i==0)l[u]=u;Yk=i+2;k<=R N,i+6);k Ue v=U[K3,q=k==N?N:Y8 H zi=kg(p,q)-.83*kg(p,u)-.83*kg(v,q)-.045*jd*(k-i)S zi>b[u])r[u]=v,b[u]=zi;if(zi>d[v])l[v]=u,d[v]=zi;}}}}pg;Zo rg{V za J,qt J;V get(I V3 Q zv)Vb(Qc;X(za[x]+qt[y])*.38*jd Wd f7(I V3,X5 w9,A did,A d6 Q zv)Vb(Qc H zk=(d6?.17:did?.038:-.16)-Xb((w9+qf)/jd)*.47,-.10,.17)H f8=Xb zk,-.7,.45)-(za[x]+qt[y]);za[x]+=.085*f8;qt[y]+=.085*f8;}}rh;Xc vr,gj=0;Jw ri=5;Qo va(Uz,E Kw,V y8,X5 qc,I zq Q zq==z8)vr=2,gj=0;Zl jb=rf.p4(Xm;T&f9=rf.re[jb>>17];X9 gk=y8;if(f9.rd&&f9.zi==jb&&tu.at-f9.rd<4800&&y8<=f9.y8+.024*jd)D I v9=w.zs(m);f2[zq]={Vn,s.Gi,s.Ei};T no=[]Vr{D}Y v=w.zk(s,m,v9,no)S v==w.zl)D++gj;d4(s,w,m,v);y8-=v*qc;I gl[3]={G,G+Uk-U1,Uk}Y g=-1;V m3=1e5;T m4=Yn k Q k<=0||k>=N)X;I x=U[K3,y=Y8;Ko;V z=(e&Z4*X0-Jk((e>>19)*.001)-vp[x]-k5[y]S z<m3)g=k,m3=z;}Z t=0;t<3;t Ue k=gl[t];m4(k);cc[zq][t]=Xu(k-1);uh[zq][t]=Xu(k);}Yk=zq+1;k<=z8;k++)Xi<3;j Ue x=cc[k][j]S x>=0&&Xu(Y1[x]+1)==uh[k][j])m4(Y1[x]+1)Jj g>0 P u=Jd,v=U[g]Y vg=R ub[u],f3)Y n=R gf,nr[v])H qh=zq?-k7:0.,ma=Wl uj=zq?-k7-fy*jd:0.;V u3=zq?fz*jd:0.;V tw=zq?R u3,-u1*m3):0.;T m5=[&](A d8,A all Q zq>0)rh.f7(u,v,tw,y8,d8,all);};q2 u4,ph;I rj=N,rk=N;E A u5=zq&&vr>Wl Y9=qh,mb=0.;I ks=vg+n;I gm=ks?ca:J0 z0=0,xw=1;I a0=Jd,b0=U[g];K v9=zm[a0*qe+b0].j;Xe rm=qf*q6,u6=3e-8+300.*fabs(Y5-zg);ug::gh xm[64]Y tc=z9.rc(s,g,xm,ri);tc=pf.d7(s,g,xm,tc)Z t=-tc;t<gm;t+=t<0?1:2 P z=vg==n?(z0>>1)+((z0&1)?vg:0):z0;I i=g,j=g;if(z<vg)j=Y1[tp[u*24+z]Vg];Yl i=Y1[d3[v][z-vg]]+1;I kp=xw S++z0==ks)z0=0,++xw;if(t<0)i=xm[~t].i,j=xm[~t].j,z0=0,xw=Kx(i==j||i==j+1)C Y0=R i,j),b=F i,j)Y xi=i==g?a0:Q8,yi=i==g?b0:i==N?N:Xv],xj=j==g?a0:j?U[j-1]:N,yj=j==g?b0:U[j];X9 gn=J5+yj].fv-zm[a0*qe+b0].fv-K8.fv:J5+yi].fv);E EJ*rn=zm+xj*qe;ll po=Yt[i],pp=Y4[i],O2=Yt[j]-po,P2=Y4[j]-pp;I k0=i>j?F a+1,b-kp):Q3,a-kp),k1=i>j?R b-1,a+kp):R N,b+kp)Z q5=0;q5<(t<0?1:2);q5 Ue k=t<0?xm[~t].k:q5?k1:k0;if(t>=0&&kp==2 P x9=q5?Y1[pg.r[yj]]+1:Y1[pg.l[xi]]Y xw=q5?x9-j:i-x9;I lmax=14;if(xw>1&&xw<=lmax&&(i<j||(j<x9&&x9<i)))k=x9;Xf k==a||k==b)C q2 h;I s6=h.a=R a,k),sq=F b,k),sw=h.b=a+b+k-s6-sq;h.c=sq-Kx(s6==G&&sq-1==Xt&&sw==gl[1]Wv!w.z5&&(w.c7[s6]+sq-sw>8||w.c6[sw]+sw-s6>8||w.c7[sw-1]+sq-sw>8||w.c6[sq-1]+sw-s6>8))C h.dC=(Yt[k]-po)*P2-(Y4[k]-pp)*O2;if(h.dC>0&&Vn+h.dC>B Xl xk=k?U[K3:N,yk=k<N?Y8:N;E EJ*ce=zm+xk*qe;E EJ exy=rn[yk],exi=ce[yi],exk=ce[yk]H wn=y8+V(gn+exy.fv+exi.fv-exk.fv)-h.dC*rm;I d=w.zs(h)S wn+qc*d+u6<=uj Xl p=w.zk(s,h,d,Yn z){X wn+u6<=qc*z+uj;}Q2 p==w.zl||wn+u6<=qc*p+uj)C K one=J5+yj].j,two=v9+K8.j:J5+yi].j);K sk=one+exy.j+exi.j,s1=two+exk.j;h.wz=I(sk&Z4-I(s1&Z4;h.w0=I(sk Jm(s1>>19)H ro=k9.zp?k9.m1(xi,xj,xk,yi,yj,yk):0.;V kg=y8+kb(s,h,1,qf)+ro;V kr=kg-qc*p;if(kr<=uj)C array<ll,3>zi{Vn+h.dC,s.Gi+h.wz,s.Ei+h.w0}Y ix=zq;Yp ix<=z8&&f2[ix]!=zi)ix++S ix<=z8 Wv kr>0 Q tu.cb(s,h,kr)||!qs(s,h))C m5(Ug,Ug);pf.f6(pf.k8(s,h,g));d4(s,w,h,p);Yq}{T bc=Yn V3 Kn;V q=Wi;Ko;X q-(e&Z4*X0+Jk((e>>19)*.001);}H dq=F{bc(xi,yj),bc(xj,yk),bc(xk,yi)})H y9=u1*dq;if(zq P x=xi,y=yj;if(bc(Qc<dq)x=xj,y=yk;if(bc(Qc<dq)x=xk,y=yi;if(x!=N&&y!=N)y9+=rh.get(Qc;}kr+=R u3,y9)S
kr<=(u5?Y9:qh)Xl x=U[s6]We[sq-1]S gg-u2.get(Qc<pe)kr-=m0*jd;if(kr<=(u5?Y9:qh)||!qs(s,h)Wv kr>qh Q u5)ph=u4,Y9=qh,mb=ma;qh=kr;u4=h;ma=kg;rj=x;rk=y;}Xj h.a!=u4.a||h.b!=u4.b||h.c!=u4.c){ph=h;Y9=kr;mb=kg;}uj=F uj,(u5?Y9:qh)-u3);}}}m5(u4.b,false)S u4.b){cd::m2 wy=pf.k8(s,u4,g)S va(s,w,u4,ma,Kp;Yq}u2.set(rj,rk,gg)S ph.b&&vr>0){--vr;cd::m2 wy=pf.k8(s,ph,g)S va(s,w,ph,mb,Kp;Yq}}}}q2 d9;d9.a=G;d9.c=Xt;d9.b=gl[1];d9.dC=-Qh;d9.wz=-m.wz;d9.w0=-m.w0;d4(s,w,d9,-v);f9={jb,tu.at,gk};D}Zo bd{I j7=0,n J,q9 J;Zw kc(Yc){++j7 Ua P u=Y8,v=Xu(k+1)S n[u]&&q9[u]==v)n[u]++;Yl n[u]=1,q9[u]=v;}}V zp Yi Vs n[a]&&q9[a]==b?Ki V(n[a])/F j7,1)):0.;}}xp;Zo m6{using t1=Zs;Jw M=3841,s4=8192,s8=12288,s3=4096;Zo Arc{Xo v,kd;J1 cf{I be,qn;V rp;J1 Set{t1 zi;I bf;ll xt;t1 h3;J1 Map{Set jc[M+1]Y qk=J0 kk[s4]={};Y2 Vx[4][s3],qn[4][M+1];Zw xy(){qk=0;memset(kk,J3(kk));memset(Vx,J3 Vx)Vt x9(t1 x){Zl g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yp kk[g]&&jc[kk[g]].zi!=x)g=(g+1)&(s4-1)Kr g Vt yr(t1 x,t1 h3=0 P&i=kk[x9(x)]S!i){i=++qk;jc[i]={x,-1,0,h3}Z Qu<4;b++Qi&w=Vx[b][(h3>>(b*12))&(s3-1)];qn[b][i]=w;w=i;}Ks i;}}bg[2];cf rq[2][s8];Arc bh J[s8];Y2 p[M]J;t1 zi[512],j5[M],tag J,vh[M]Y n=J0 Js=3840;V qy=0.283,qn=qy;m6(){RNG r(93979)Z z=0;z<512;z++){zi[z]=(Jc&~511ull)|z;if(z<505)tag[z]=Jc&~(t1(s3-1)<<((z&3)*12));}}Zw c5(Yc,V qv Q qv<qn||n>=Js||n>=M-1)X;Vc(X2,N,p[n++]);qn+=(.985-qy)/Js Wd m7(Z0,V p5,I xu=0,V qf=1.){Vc(X2,N,p[n])Y r=n+1-xu;Xr(j5,r,0);Xr(vh,r,0);Map*x=bg,*y=bg+1;cf*u=rq[0],*v=rq[1];x->xy();x->jc[x->yr(0)].bf=0;u[0]={N,-1,0}H zr=Q7;V qh=Vp;I end=-1,pz=-1;V xo=0;T w=[&]Yi{K h=zm[(a U3(b)].j;X(h&Z4*zr-(h Z3;}Y by[M]Ua K9 y->xy()Z j=0;j<r;j Ue v=p[j+xu][k];j5[j]^=zi[v];vh[j]^=tag[v];by[j]=y->yr(j5[j],vh[j])Vt q=J0 n6=Y8,jz=k?U[K3:N;xo+=w(jz,n6)-Yt[k]*jv[n6]*q6*qf;L h=1;h<=x->qk;h++){Set&xz=x->jc[h]S xz.bf<0)C L Qu<4;b++)L t=y->Vx[b][(xz.h3>>(12*b))&(s3-1)];t;t=y->qn[b][t]){t1 zb=xz.zi^y->jc[t].zi;I z=zb&511 S(z&3)!=b||z>=N||zb!=zi[z]||lo[z]>k||hi[z]<k Vz kg=-1e30;I arg Uv i=xz.bf;i>=0;i=u[i].qn Vy f=u[i].rp+w(u[i].be,z)S f>kg)kg=f,arg=i;}kg-=xz.xt*jv[z]*q6*qf;Set&to=y->jc[t];to.xt=xz.xt+sn[z]S q>=s8)C bh[k][q]={(Xo)z,(Xo)arg};v[q]={z,to.bf,kg};to.bf=q;if(t==by[r-1]P q9=k+1<N?U[Vv:N;V f=kg-xo+w(z,q9)-w(n6,q9)S f>qh)qh=f,end=k,pz=q;}++q;}Xf!q)Yy Vb(U2;Vb(Qc;Xf end<0)X;T mc=U;Yk=end;k>=0;k--Qi a=bh[k][pz];pz=a.kd;mc[k]=a.v;Xf qu(mc)&&wq(mc)>s.s7()+Vp Q zw(mc)<=B)s.xy(mc),Vf Xj qf<2.5&&Zp<p5)m7(s,p5,xu,qf==1.?1.5:2.5);}}};Ze m6 wb;Zw y4::gb(Uz Q!js)X;js=Zn if(top<=p4(s,w)+ud)X;Vc(nz,N,X2);s.zt(0,Wc);Vn=n5;s.Gi=fn;s.Ei=fo;s.k4(Q2!w.z5){w.xy(s)Z Z5 Ql[Q5]=Ql[i]+w.sq[i];w.q7=Ql[N]Jj!w.q7)Vf}Zo Flow{Y2 kd J={},pc J={}Y m8=Wl wc=1.;Zw u7(Yc,V zh P dif=0,rr=0 Ua P u=Y8,v=k==Wc?N:U[Vv;dif+=v!=kd[u];rr+=R 12,abs(pc[u]-k));pc[u]=k;kd[u]=v;Xf++m8==1)X;V z=dif+.03*N;V bj=Xb rr/(9.*z)-(1.23-.46*zh),-.55,.55);wc=exp(0.5625*bj);}}ur;Zo rs{I tx=1,go=12,rt=5;I ru=2048,bias=5;V w7=.35,qy=.28;Zo bk{ll qq;V zi;I nq,kr,f5,zb;J1 List{bk a[16]Y n,gp;Zw put(bk q P j=n++;Yp j&&a[j-1].zi<q.zi)a[j]=a[j-1],--j;a[j]=q;}J1 gq{q2 m;I mid=0,zb=Wl q4=0,zi=0;};Xg gr(V amp,Zl yx,I u,V4 amp*ue[((yx^Zl(u*509+v))*0x9e3779b9u)Qq];}A gs(Uo,I h,X5 qc,V xg,V nd,Zl yx,gq&mc){List za[41],qt[41]Y m9[2]={};Xe zr=Q7;E A cg=kz+s.su>=1.;Xp f=U[h-1],t=U[h];Zl j9=zm[(f U3(t)].j;L q5=0;q5<2;q5 Ue n=q5?N-h:h;T gt=q5?qt:za;L j2=0;j2<=R n-1,go);j2 Ue i=q5?h+j2
:h-j2;I u=q5?Xv]:Q8 S Q6(u,h-1+q5)>8||(!j2&&tx==2))C T&q=gt[m9[q5]];q.n=0;q.gp=u S!j2)q.put({0,0,h,0,0,0});Yl L xw=1;xw<=R n-j2,rt);xw Ue c=q5?i+xw:i-xw;q2 m;G=q5?h:c;U1=i;Xt=(q5?c:h)-1 S!qs(Xm)Yy I zb=w.zk(s,m,w.zs(m),[]Vr{D}Q2 zb==w.zl Xl p=c?U[c-1]:N,d=c<N?U[c]:N;Zl v9=zm[(p U3(d)].j+zm[(Q8 U3(Xv])].j;Zl ji=q5?zm[(p U3(t)].j+zm[(Q8 U3(d)].j:zm[(p U3(Xv])].j+zm[(f U3(d)].j;I g=I(ji&Z4-I(v9&Z4,r=I(ji Jm(v9>>19);ll ch=(Yt[Uk]-Yt[Jl*(Y4[i]-Y4[G])-(Y4[Uk]-Y4[Jl*(Yt[i]-Yt[G]);q.put({ch,g*zr-r*.000002-ch*qf*q6-zb*qc,c,g,r,zb})Jj q.n)++m9[q5];}}Yx<m9[0];a++)L Qu<m9[1];b++Qi&x=za[a];T&y=qt[b]Y u=x.gp,v=y.gp S(u==f&&v==t)||(tx==3&&u!=f&&v!=t))C Zl e=Xn;I g=I(e&Z4-I(j9&Z4,r=I(e Jm(j9>>19)H vb=g*zr-r*.000002+xg;V wd=gr(nd,yx,U2 H pj=Qd;Yf<x.n;i++Qi&l=x.a[i]S cg&&l.zi+y.a[0].zi<pj)Yy Xi<y.n;j++Qi&z=y.a[j]S cg&&l.zi+z.zi<pj)Yy q2 m;G=l.nq;Xt=z.nq-1;U1=Kj+1;m.j=X1;m.wz=g+l.kr+z.kr;m.w0=r+l.f5+z.f5;Qh=l.qq+z.qq;I zb=l.zb+z.zb;V d=Jb,1,qf)-qc*zb;if(d+xg<=0 Vz q7=d+xg+wd;if(q7>mc.zi)mc={m,h,zb,d,q7},pj=Qd;}}Ks mc.mid!=0;}Yv bl(Uz,E gq&mc Qi&m=mc.m;I h=mc.mid;T b=Qr S U1<h)rotate(b+G,b+U1,b+h)S m.j>h)rotate(b+h,b+m.j,b+Uk);Jo Uq);w.kc(s,m,mc.zb);}A rw(Uz,RNG&r,W4 qc P h=1+Qk(Wc)S jw&&Qk(8)<bias)h=R Wc,Y1[tq[Qk(jw)]]+1);gq a;Zl yx=r.qn(Q2!gs(s,w,h,Qt,y5[yx&4095]/z4,w7/z4,yx,a))D bl(s,w,a)S!w.q7)Vf Yq}};Yv j3(Yc){Yx<N;++a){mw[a]=-1e9;L c:q8[a])mw[a]=F mw[a],sv(a,c)*Y5 Ve(a,c)-v4*k5[c]);}}Yv gu(Uz,Zl qd){zv=!zv;u2.Wb;Vb(sn,jv);Vb(zu,xq);Vb(vw,vo);Vb(xh,xl);Vb(vm,vn);Q1(yp Zx,yp Vl)Z Z5{I l=lo[i];lo[i]=Wc-hi[i];hi[i]=Wc-l;mo[i]Ha,Y2(w.xc[Jl};Vb(vp[i],k5[i])Z j=0;j<i;j++){Vb(SR[i*N+j],SR[j*N+Jl;Vb(ny[Wf,ny[j][Jl;Vb(qr[Wf,qr[j][Jl;}}L t=0;t<Va;t Ue a J;Xr(a,N,-1)Jv{Uh=V6[t]S v>=0)a[v]=u;}Vq V6[t]=a[u];}qi.uc();T rx=[&](qb&x){Q1(x.p Zx,x.p Vl);x.zt(0,Wc);};Vb(z3,xn)S xp.j7){bd fc{};fc.j7=xp.j7;Xr(fc.q9,N,-1)Vj<N;a Ue b=xp.q9[a]S b>=0)fc.q9[b]=a,fc.n[b]=xp.n[a];}xp=fc;Xf ur.m8 P v9 J;Xr(v9,N,N)Vj<N;a++){v9[ur.kd[a]]=a;ur.pc[a]=Wc-ur.pc[a];}Vc(v9,N,ur.kd);}rx(s);rx(xr);w.xy(s)Ua)Ql[Vv=Ql[k]+w.sq[k];Yf<Ky;i++)Q1(wb.p[i],wb.p[i]+N)Y cj J,ck J;Vq{Y0=W1,b=Uu Z v:zu[u])a=F a,X1+1)Z Wg)b=R b,X1-1);cj[u]=a;ck[u]=b;}Xe m1=.47,dis=.65,qq=.72;Vq Yo if(qr[U5>-100. P i=Kj,j=X1;T ta=Yn a,Qg,I d P q3=k-(d<k)H uw=V((Yt[k]-Yt[d])*jv[a]-(Y4[k]-Y4[d])*sn[a])*q6;I kp=Q3,F cj[a]-q3,q3-ck[a]))Kr qq*Xb uw,-.4*jd,2.*jd)+dis*jd*Ki.24*kp);}H e3=R ta(u,j,i),ta(v,Q5,j));qr[U5=sv(U2*Y5-Jk rv(U2-.075*ny[U5-m1*(e3+jd*.55*abs(i-j)/N);}ko(Hh);j3(s);v5(s);}Zo Drift{Xo lag[32]J;I at=Wl bm=-1;V u7(Yc,I n,V ne,I kh,V pk,V jy P uk=0,jb=at++%n;L Z5{I u=Xv],v=Xu(Q5);uk+=lag[jb][u]!=v;lag[jb][u]=v;Xf at<=n)X 1.;V ul=(uk+.05*N)/(kh+.05*N)H n6=(N*(1.-exp(-pk*8192*n*.46/N))+.05*N)/(ne+.05*N)H rel=Xb ul/n6,.35,2.5)S bm<0)bm=rel;bm+=.17*(rel-bm)Kr pow(bm,jy);}}bn;Zo Purse{V c J,p J,ry J,bb J;Zw ji(){Vc(vp,N,ry);Vc(k5,N,bb);Vc(vp,N,c);Vc(k5,N,p)Wd bo(){Vc(ry,N,vp);Vc(bb,N,k5)Wd gv(Yc Vy uv=.05;V y3=.92;V rz=.1;L i=1;i<N;i Ue u=Q8,v=Xv];Zl q=Xn;V gw=(q&Z4*X0-(q Z3;V err=gw-c[u]-p[v]H d=uv*Xb err,-jd,jd)H r=.5;c[u]+=r*d+rz*uv*(ry[u]-c[u]);p[v]+=(1.-r)*d+rz*uv*(bb[v]-p[v])Ku y Uv Z5{vp[i]=ry[i]+y3*(c[i]-ry[Jl+y*.5;k5[i]=bb[i]+y3*(p[i]-bb[Jl+y*.5;}}}pl;Zo Filter{V pn=-0.9926,suc=.2,ld=.5;Zw f7(A ok,I dy){suc+=Jk(ok-suc);ld+=Jk(R 6,dy)-ld);}A md(Ya,V r3,V xg,V qv,W4 me,A paid,E qa&w,V qc Q r3+xg<me-1.78
*jd)D Xe ek=_INV_SCAL,sl=X0;T j8=U7 Q i<0||j==N)X 0.;I x=Xv]We[j];Zl q=zm[x*qe+y].j;Kh)*ek;};T jl=Yn V3,K q Kn;Kh)*ek;}H d0,d1,d2,p0,p1,p2;if(qo.ok){d0=jl(Ur);d1=jl(Us);d2=jl(Ut);p0=jl(He);p1=jl(Hf);p2=jl(Hg)Wt{Yg=Uk;d0=j8(a-1,b);d1=j8(b-1,c);d2=j8(c-1,a);p0=j8(a-1,a);p1=j8(b-1,b);p2=j8(c-1,c)Ku h=F{d0,d1,d2}),g=d0+d1+d2-h-R{d0,d1,d2})H q=(r3+xg)*ek;V zi=(0.37025)*(1.)+(0.1487)*(qv)+(1.2146)*(ek/z4)+(0.09235)*(Ki xg*ek))+(0.4611)*(R 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xb Qh*qf*q6*ek,-1.,1.))+(-0.46725)*Kt(qv>=u0));zi+=(1.4348)*(F{p0,p1,p2}));zi-=(0.273175)+.9926;A bp=zi>=pn;pn=Xb pn+.0022*(bp-(.72*(.45+qv))*Xb.52+1.9*suc-.06*ld,.32,1.25)*paid),-6.,2.)Kr bp;}}tb;Yv gx(Z0,Xs,Qp,V w7=O,V mu0=Jr Q w7>.5&&N>=50)ka(U9);pl.ji();k9.xy()H pr=.12;Xe r4=0.11,bq=1,br=0.982,CH=0.059,fade=0.075;Xp tx=1;Xe gy=1.82,ty=.35,pEnd=0.747;Xe d8=0.874,tt=1.4,rho=.27,k3=.05;V bm=-1;I gz J;L Z5 gz[Xv]]=Xu(Q5)Y u8=8;Xp r5=256;n7=1.18;uf=1;ra=7;n8=5;if(N>=50)for(V&d:ue Vy u=(Xk(1048576)+.5)/1048576.;d=-log(-log(u));}u1=.82;fy=.34;fz=.7;jd=Xz;_INV_SCAL=O/jd;w8=12;y7=1.63;ca=30;f3=5;u0=.039;Xe g0=0.76,r6=1,nf=1.5;Xp fd=8;m0=.30;pe=3;Xe r7=2.52;gf=f3;if(gf&&N>=50)zy()H zh=0;Xe ramp=r7*1.875,cl=.018;Xp r8=7;y6=4;uz=6;fp=4;fr=GAP;Yf<4096;i++)y5[i]=-log((i+.5)/4096.);et=13;us=4;fk=2;GAP=6;fl=6;eu=1.5;jz=.06;ey=.05;E A bt=N>=20,qz=w7>0.5;if(qz){Va=qi.x9=0;Xr(z3,N,1);Xr(xn,N,1)Ku zf=0.001+38.0*R 0.01,Y5)H T0=bt?zf*(qz?0.38:0.135):w7*v6(Qj,1)H Tend=bt?zf*0.055:T0*1e-4;V z4=O/T0,adj=Jr;long q9=Wl qy=Zp,g1=O/F 1e-9,qg-qy);Vf long zx=0,q0=0;qa je;qb r9;V vk=-Z7 Y ha=0 Zj Jx&kk:xq)ha+=I(kk Z1);E Zl qd=N<50?0u:(4*ha<N?6:13);Xp fq=15-tx;if(qd)fj(qd);A vl=Wz&&Vn<=B;if(vl){{V Uw}Xr(je.xc,N,4);je.xy(s);je.z5=Ug;Vq if(W1||Uu!=Wc)je.z5=Zn}V u9=O;I z2=0;Xe mu=(Wz)?kq(s):Jr;V qc=Jr,qf=O;T kt=[&](){jj.gb(s,je);vl=false S!W0)X;T p=x5(U)S qu(p)&&zw(p)<=B)s.xy(p);Yl s=xr;W0=0;Vf}Y ya=0,mid0=0,hb=Wl um=.625;V td=.385;constexpr V sens=.92,bv=1.1,bw=.28;Yw tau=15;Ze rs ng;RNG bx(q1.s^0xabb195c18ULL)Zj;;q0++Q jj.js)jj.e6(s,je,zx)S(q0&255)Jh Q!(q0&(jj.pd-1)))jj.gb(s,je)H t=Zp;gg=1+pe+I(q0>>10)Qy*g1;zh=qv;w8=qv<.44?12:12;u8=qv<.42?10:11;fk=3+(qv<.45?-1:1)*Kx(vl&&qv>=td&&qv<.956&&!(q0&16383)){zg=0;td+=.25;pr=qv;pl.bo();gu(s,je,qd);z9.jb();pl.ji();vk=-1e20;T bz=[](T kk P kd J;Xr(kd,N,-1)Z Z5 if(kk[i]>=0)kd[kk[i]]=i;Vc(kd,N,kk);};bz(gz);Ye<R tau,bn.at);k++)bz(bn.lag[k])Jj vl&&(!zg||fabs(Y5-zg)>0.005*zg)&&qv<.12 Vy Uw Xf vl&&qv>=pr){pr=qv+.052;if(qv>=.12&&qv<.959)k9.kc(s,qv);Yl{k9.zp=0.;V Uw}Xf vl&&ng.tx&&qv>=ng.qy&&qv<.982&&!(q0&(ng.ru-1))&&ng.rw(s,je,bx,z4,Qt))++zx;if(Wz&&qv>=.08+xp.j7*.15)xp.kc(s)S Wz&&!(q0&16383))ur.u7(s,qv)S Wz Q!Ky&&qv>=wb.qn){pl.bo();ka(Y5);ko(Hh);pl.ji();}wb.c5(s,qv)Jj Wz&&qv>=um&&qv<.975&&!U0){um+=.085;qb b=xr;V f=xs;I _off=Q3,Ky-960);wb.m7(b,qg,_off)S xs>f+Vp&&xs-s.s7()+qc*W0>(qf-1)*(xr.qq-Vn)*q6){s=xr;if(vl){W0=0;je.xy(s);}}Xf N>=20&&(q0&16383)Jh Q!q0||(q0&Wq==0)j3(s);v5(s)Jj qd Q qv>=.03 Q!(q0&4095))pl.gv(s)Jj Kk)k6(Qj)S!(q0&4095))pg.zt(s)S qz&&(q0&4095)Jh Vy f=s.s7(Q2 f>vk){r9=s;vk=f;Xf(q0&(z9.jh?32767:Wq)Jh Q z9.jh&&Va==16 Q!(ya%8))qi.x9=12+hb++%4;Xj!(ya%2))qi.x9=6+mid0++%6;Yl qi.x9=ya/2%6;}ya++;qi.c5(r9);z9.jb();vk=-Z7;}Xf(q0&511)Jh P u=I((q0>>8)%N);fg(s,u);fg(s,(u+1)%N);fi(u,qd);fi((u+1)%N,qd)Jj qz)qf=O+ty*mu*F Jr,O-qv/pEnd);Xj mu0>Jr)qf=O+mu0*F Jr,O-1.2*qv)Jj vl Vy u=qv/br;
if(u>=O)kt();Yl{if(q0&&!W0)++z2;if(q0&&Kk){u9=Xb u9*exp(.10*(CH*.18-z2/32.0)),.16,4.0);z2=0 S!je.z5&&(q0 Vg)Jh)je.c8(s);}qc=zf*.075*.25*u9*pow(2.0/.075,u*u);}Xf bt&&q0&&Kk Vy dz=(zx-q9)/8192.0;V hc=qd&&qz?fade:0.01;V pk=gy*(qd?1.2:O)*(qz?0.019:0.003)*pow(hc,qv*(1+r4*(1-qv))*bq)Y yb Uv Z5{I&h=gz[Xv]],v=Xu(Q5);yb+=h!=v;h=v Ku ne=N*(1-exp(-tt*pk*8192/N))H ul=yb/(ne+.02)S Wz){ul*=ur.wc;if(qv>=bw)ul*=bv*bn.u7(s,tau,ne,yb,pk,sens)Jj bm<0)bm=ul;bm+=(ul-bm)*rho;V uv=Xb-k3*log(.025+d8*bm+(1-d8)*dz/(pk+1e-6)),-.06,.06);adj=Xb adj+uv,-1.8,O);q9=zx;}z4=O/(T0*pow(Tend/T0,qv)*exp(adj)Q2 vl&&!(q0&(jj.pd-1)))jj.qy(s,je,zx,q0,q1,z4,Qt,qv);z4/=jj.w7(q0);}k7=y7/z4;q2 m;V xo=-1;qo.ok=Zn if(qd&&q0%r5==0 Q!fx(Qj,m,z4,qf,vl?qc:0,xo))C}Xj qd&&I((q1.s>>60))<tx+fq Q Vr(q1.s>>48&15)<u8 Q!fan(Qj,m,z4,Qt*R 10,W0),xo))C}Xj!e7(Qj,m))C}Xj!ut(Qj,m,qd)Vz d=Jb,1,qf)S vl){d+=k9.yr(Xm Y v9=je.zs(m)H xg=Q0;T b3=[&]Kt me Q V1||zh<cl)X;V we=xg*(r7+zh*zh*ramp)S zh>=u0+.01&&d+we<=me&&I((q1.s>>34)&15)<fd Q d+we+nf*jd<=me&&d+xg+1.78*jd<=me)X;T jl=Yn V3,K e){X(x==N||y==N)?0.:Wi-(e&Z4*X0+(e Z3;}H dq;if(qo.ok)dq=F{jl(Ur),jl(Us),jl(Ut)});Yl{T l=Yn a,I b Q a<0||b>=N)X 0.;I x=J2]We[b]Kr jl(x,y,zm[x*qe+y].j);};dq=F{l(G-1,U1),l(Xt,G),l(U1-1,Uk)});}we=r6*we+g0*dq;Xf tb.md(s,m,d,xg,zh,z4,qf,me,d+we>me,je,qc)&&qs(Xm){z8=zh>=u0?w8:0;{A _ok=va(s,je,m,d+xg,Qt,z8);tb.f7(_ok,gj)S _ok){tu.k8(s);++zx S!W0)Vf}}}}S d+xg+qc*v9<=0){b3(0);C}T xd=Yn x){X d+xg<=qc*x;}Y zb=je.zk(s,m,v9,xd)S zb==qa::zl||xd(zb)Q!V1&&zh>=cl P z0=U[G],z1=U[U1]Y pay=je.z5?0:je.qr[G]*je.zd(z0,G+Uk-U1)+je.qr[U1]*je.zd(z1,G);b3(qc*(pay-v9));}C}if(tu.cb(s,m,d+xg-qc*zb)Wv!(V1==2?yz(Xm:V1?jg(Xm:qs(Xm)Q!V1&&I(q1.s>>50&15)<r8&&lift(s,m,je,xg,Qt,q1)){zx++S!W0)Vf}C Xf!V1){d4(s,je,m,zb)Wt{z7(Xm;je.kc(s,m,zb);}tu.k8(s)Wt{if(d<0&&d+(Q0)<=0 Wv!ja(Xm)C z7(Xm;}zx++S!W0&&(d>0||vl||qf!=O)&&Vn<=B)Vf}pl.bo();kt();Vf jw=0;}Ze uint16_t jm J J;Xc ze=0;Yv p6(Q!Ky){ze=0;X;}V5)memset(jm[i],J3(uint16_t)*N)Z r=0;r<Ky;++r){E Y2*kk=wb.p[r];Ye+1<W3)jm[kk[k]][kk[Vv]++;}ze=Ky Qm jo(Y0,I b Q a<0||b<0||a>=N||b>=N||!ze)X Jr;X R O,V(jm[a][b])/ze);}LX Zo hd{using t1=Zs;Zo vc{t1 a,b;vc operator&(vc x)Vs{a&x.a,b&x.b};}vc operator|(vc x)Vs{a|x.a,b|x.b}Wd p4(Qg){K4|=Ji(k&63)Wd del(Qg){K4&=~(Ji(k&63))Vt Vx()Vs a?Y6(a):64+Y6(b)Vt pop(Q a P i=Y6(a);a&=a-1;X i Vt i=Y6(b)+64;b&=b-1;X i;}A has(Qg)Vs(K4>>(k&63))&1 Vt qk()Vs Jt(a)+Jt(b);}operator A()Vs a||b;}};Ze vc qm(I i){X{i<64?(Ji i)-1:Wx,i<=64?0ULL:(Ji(i-64))-1};}Jw M=128,s4=1<<16,sm=1024,s8=24;Zo Job{I at,to,b4,tz,xz,q9,xw,qg;ll o,p;vc zu,g2;J1 he{vc wn,ee;I tm,q9;Zl hf;V q4;J1 Ed{V r3,f;Zl hg;I src;Xo vd;J1 Back{Xo g3,vd;}Y qx=244,mf=15,ks=112,t0=6;V x2=1.;V e3=0.188,wd=.044,b5=.24,disp=.12;I mg[sm*(s8+8)]H w9=.11,hh=126;V b6[4096]H g4=.1,mix=1.37,u8=0.81,grip=1;I h4 J={}Y hj=5,land=2;V nh=1.04,b7=.6,wide=1.4;W5>md(Yc,Xs P n=R{N,126,ks/2+Xk(ks)}Q2 U4>=u8 P qy=Xk(N-n+1)S Xk(5)Jh)qy=Xk(2)?0:N-n;Xr(h4,N,1)Kr{qy,qy+n}Vt qk=R land,(n+10)/11)H jk=Xz,b8 J,kg J;I ku J,vb[2]Y za=N,qt Uv i=1;i<N;i Ue a=Q8,b=Xv]H ev=sv(V9*Y5-Jk rv(V9;b8[i]=(ev-grip*(vp[a]+k5[b]))/jk+mix*(ze?jo(V9:xp.zp(V9);ku[i-1]=i;}b8[0]=.5;V g=1.e6;I Vx=Xk(N),Y9=Xk(N)Z r=0;r<hj;r Ue i=1+Xk(Wc),a=Q8 Y el=R ub[a],14)S!el Xl u=q8[a][Xk(el)]Y j=Kj S!j||abs(j-i)<n/6||abs(j-i)>b7*N Vz b=b8[i]+b8[j]+(vp[a]+k5[u]-sv(a,u)*Y5+Jk rv(a,u))/jk;if(b<g)Vx=i,Y9
=j,g=b;}vb[0]=Vx;vb[1]=Y9;V fuzz=g4*(.5+U4)H w=wide*R N,F n,I(n*(1+U4))))Z i=1;i<N;++i P d=N;Xi<qk;j++)d=R d,abs(i-vb[j]))H z=(d*qk-.42*n)/w;V near=z;kg[i]=near+nh*b8[i]-fuzz*ue[Xw Vg];h4[i-1]=0;}Vw(ku,ku+n-1,ku+Wc,[&]Yi{X kg[a]<kg[b];});Ye<n-1;k Ue i=ku[k];za=R i,za);qt=F i,qt);h4[i-1]=1;}za=Q3,za-1);qt=R N,qt+1)S za<n/6)za=0;if(N-qt<n/6)qt=N;X{za,qt}Vt ke=0,dn[s4]={},h5[s4],hk J,jp[M],xe;Zl zi[M]H q4[M][M],b9[M],jz[M],zr,jk;ll po[M],pp[M]Y pi[M];Job vd[M];Ed yv[sm*(s8+8)];he Xa[sm],ui[sm];Back cm[M][sm];hd(){RNG gen(212733)Zj T&x:zi)x=gen.qn()Ku w Yi E{K e=zm[(a U3(b)].j;X(e&Z4*zr-(e Z3 Wd ni(Yc,K5){jk=Xz;zr=Q7;I m=0;Xr(hk,N,-1)Z i=l;i<r;P j=Q5;Yp j<r&&!h4[j-1])++j;Job&z=vd[m++];z.at=i;z.to=j;i=j;}xe=m;if(uq)Q1(vd,vd+m);po[0]=pp[0]=pi[0]=0;Yf<m;i++Qi&z=vd[i]Y a=z.at,b=z.to;I m3=0,vk=N;W9 Ue u=Y8;hk[u]=i;m3=F m3,W1-k+a);vk=R vk,Uu-k+a);}z.xw=b-a;z.b4=uq?r-vk-z.xw:m3-l;z.tz=uq?r-m3-z.xw:vk-l;z.o=V7;z.p=Ub S uq)Vb(z.o,z.p);z.xz=U[uq?b-1:a];z.q9=U[uq?a:b-1];po[Q5]=po[i]+z.o;pp[Q5]=pp[i]+z.p;pi[Q5]=pi[i]+z.xw;jp[i]=i;}sort(jp,jp+m,U7){X vd[i].tz<vd[j].tz;});Yf<m;i++)vd[jp[i]].qg=i;I zs=l?U[l-1]:N,qn=r<N?U[r]:N;vd[m].q9=uq?qn:zs;vd[m].xz=uq?zs:qn;T g5=[&]Yi{X uq?w(b,a):w(V9;}Vj<=m;a Ue u=vd[a].q9,b=a==m?0:a+1,v=vd[b].xz;V z=g5(U2;jz[b]=z;b9[a]=(W7)?z*.5:((1-b5)*.5*(z+(uq?k5[u]-vp[v]:vp[u]-k5[v]))+b5*(uq?k5[u]:vp[u]));}Yf<=m;i++){Job&d=vd[i];d.g2={};d.zu={}S i<m)Yk=d.at;k<d.to;k Ue v=Y8 Z a:(uq?xq[v]:zu[v])Up hk[a]>=0&&hk[a]!=i)d.zu.p4(hk[a])Ku jf[s8]Y nn=0,h6[s8]Y k=i==m?0:Q5;Xi<=m;j++Vy zk=g5(d.q9,vd[j].xz)-jz[j]+b9[j?j-1:m]-b9[i];q4[Wf=zk/jk;if(ze&&j!=m&&j!=i&&j!=k Vy ns=uq?jo(vd[j].xz,d.q9):jo(d.q9,vd[j].xz)S ns>0.01)zk+=0.12*jk*ns;Xf j==m||j==i||j==k Vz z=zk-disp*jk*(.014*abs(pi[k]-pi[j])+.2*R 4,F{0,vd[j].b4-pi[k],pi[k]-vd[j].tz}))Q2 nn==mf&&jf[nn-1]>=z Xl t=R nn,mf-1);Yp t&&jf[t-1]<z)jf[t]=jf[t-1],h6[t]=h6[t-1],--t;jf[t]=z;h6[t]=j;nn=R nn+1,mf);}Xi<nn;j++)d.g2.p4(h6[j]);}}Zw scan(Z0,K5,V p5){ni(Qj,l,r,uq)Y m=xe;he*x=Xa,*y=ui;x[0]={qm(m),qm(m),0,m,0,0}Y n=1,qh=-1,ix=Wl vk=1.e-12,m3=-1.;I wf=0,id0=-1;V ev=e3*jk*(.4+1.2*U4),eta=wd*jk*1.7*U4 H d9=x2*q6/jk;ev/=jk;eta/=jk;Yf<4096;i++)b6[i]=eta*ue[Xw Vg];Ye<m&&n;k++K9 I el=0;ke++Y yd[256]={}H floor=m3-w9;vc db={~qm(k+1).a&qm(m).a,~qm(k+1).b&qm(m).b}Z j=0;j<n;j++Qi&t=x[j];vc a=t.wn;I w=jp[t.ee.Vx()],ye=vd[w].tz,at=t.tm;if(ye<at Xl v=t.q9;vc uh={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y gaps=uh.qk();vc kv=(uh|vd[v].g2)&a;I j9=uh.Vx(Q2 j9+1<m&&a.has(j9+1))kv.p4(j9+1)S ye==at)kv={},kv.p4(w);Yp kv P i=kv.pop();T&z=vd[i]S z.b4>at||z.tz<at||(i!=w&&ye<at+z.xw)||(z.zu&a)Xl g=gaps+I(i&&a.has(i-1))+I(a.has(Q5))-Kx(g>t0)C ll sw=0;if(i!=j9){vc b=a&qm(i);Yp b P u=b.Vx()Y e;if(u<64){t1 j5=(~b.a)&(Wx<<u)S j5){e=Y6(j5);b.a&=(Wx<<e)Wt{e=64;b.a=0;}}Yl{t1 j5=(~b.b)&(Wx<<(u-64));e=64+Y6(j5);b.b&=(Wx<<(e-64));}sw+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}V d=t.q4+q4[v][i]-sw*d9;vc be=a;be.del(i)S be.a==db.a&&be.b==db.b Vy qq=d+q4[i][Vv S qq>vk)vk=qq,qh=k,wf=j,id0=i;}Zl h=t.hf^zi[i]Y b=(h+zi[i]*13585u)Qq;V fit=d-ev*g+b6[Xw&4095]S fit<floor&&n>qx/2&&h!=0 Xl e;if(dn[b]==ke&&yv[h5[b]].hg==h&&yv[h5[b]].vd==i){e=h5[b]S d<=yv[e].r3)C yd[mg[e]]--Wt dn[b]=ke,h5[b]=e=el++Y bin=84+I(Xb(fit-m3)*hh,-84.,171.));yd[bin]++;mg[e]=bin;yv[e]={d,fit,h,j,(Xo)i};}}I t0=qx,ve=255;Yp ve>0&&t0>yd[ve])t0-=yd[ve--]S el>=qx)m3+=(ve-84)/hh;Yl m3=F-2.5,m3-.2);n=0;Yx<el&&n<qx;a Ue
b=mg[a]S b<ve||(b==ve&&--t0<0)Xl j=n++;T&c=yv[a]Y i=c.vd;T&z=vd[i];T&t=y[j];t=x[c.src];cm[k][j]={(Xo)c.src,(Xo)i};t.q4=c.r3;t.wn.del(i);t.ee.del(z.qg);t.tm+=z.xw;t.q9=i;t.hf=c.hg;}Vb(Qc;Xf qh>=0 P ids[M];ids[qh]=id0;ix=wf;Yk=qh-1;k>=0;k--Qi z=cm[k][ix];ids[k]=z.vd;ix=z.g3;}T p=U;Y0=uq?r-pi[qh+1]:l;Ye<=qh;k++Qi&z=vd[ids[uq?qh-k:k]]Z j=z.at;j<z.to;j++)p[a++]=U[j]Jj!qu(p))X;if(zw(p)>B)x2=R 32.,x2*1.35);Yl{x2=F 1.,x2*.91)S wq(p)>s.s7()+1.e-12)s.xy(p),Vf}}}Zw bl(Z0,Xs,V p5){Yp Zp<p5 Qi[l,r]=md(Qj)Y a=r-l;scan(Qj,l,l+a,Xk(2),p5);}}};Yv dd(Z0,Qp){W>un(N),wg(N);A kw=Ug;Yp kw&&Zp<qg){kw=Zn Yx<N&&Zp<qg;a++)L xw=1;xw<=4;xw++)L dir=0;dir<2;dir++)L d=1;d<N;d++){q2 m;V1=0;if(dir==0){G=a;U1=a+xw;Xt=U1+d-1 Wt{U1=a;Xt=a+xw-1;G=a-d;Xf G<0||Xt>=N||U1>Xt)Yy x8(Xm S Jb,1)>Vp&&ja(Xm){z7(Xm;kw=Ug;}Xf Kz)Yy V5 P fs=N,lp=-1;Wk:xq[Xv]])fs=R fs,X1)Z u:zu[Xv]])lp=F lp,Kj);un[i]=fs;wg[i]=lp;}Yx+2<N&&Zp<qg;++a P x=J2],cMax=R{Wc,hi[x],un[a]-1})Z c=a+2;c<=cMax;++c P y=U[c]S lo[y]>a||wg[c]>=a)C q2 m{};V1=1;G=a;U1=-1;Xt=c;ua(Xm S Jb,1)>Vp&&km(Xm){z7(Xm;kw=Ug;Yy}}}}Vf}Yv xv(qb&x3,Uj&xx){qb x4;x4.xy(xx);A df=x3.qq>B?x4.qq<x3.qq:x4.qq<=B&&x4.s7()>x3.s7()+Vp;if(df&&qu(xx)){x3=Qs(x4);ql(x3);}Q4 wh(Z0,Xs,I za,I qt,V kf){Zo cn{W>kx,wi;Zg<ll>xt{0};}xf[2];W>co(N,-1),jf(N,0)Y q5=0;Xp c9=1+Xk(6)Z k=za;k<qt;P p5=R qt,k+1+Xk(c9))Zj;k<p5;++k P v=Y8;cn&c=xf[q5];co[v]=q5;c.kx.Ws;jf[v]=I(c.kx Z1);c.xt.Zk c.xt.Wy+Uy);}q5^=1;Xf W6.Y7)X;L d=0;d<2;++d)Wk:xf[d].kx P yf Uv Ww Up co[u]==1-d)yf=F yf,jf[u]);xf[d].wi.Zk yf);}Xp n0=J6 Z1,n1=W6 Z1,ps=2*(n1+1);Xe qw=-1e100;Jy>dp((n0+1)*ps,qw);Zg<Zl char>zz(dp Z1,0);Xp zs=Xu(za-1),ui=Xu(qt);Xe mh=U9;T g5=Yn u,V4 mh*sv(U2 Ve(U2;};dp[0]=dp[1]=0;Yf<=n0;++i)Xi<=n1;++j P xu=i*ps+2*j,k=za+i+j;if(dp[xu]==qw&&dp[xu+1]==qw Xl hl=i?J6[i-1]:zs,hm=j?W6[j-1]:zs;ll yo=L0+Yt[za]+xf[0].xt[i]+xf[1].xt[j]Z d=0;d<2;++d P h=d?j:i,hn=d?i:j;E cn&c=xf[d]S h==I(c.kx Z1)||c.wi[h]>hn Xl v=c.kx[h]S k<X7||k>Xq Vz f0=dp[xu]+g5(hl,v),f1=dp[xu+1]+g5(hm,v)Y vj=d?xu+3:xu+ps;dp[vj]=F f0,f1)-kf*V(yo*V2)/B;zz[vj]=f1>f0;}}I i=n0,j=n1,off=i*ps+2*j;I d=dp[off+1]+g5(W6.Wy,ui)>dp[off]+g5(J6.Wy,ui);W>p=U;Yk=qt-1;k>=za;--k P kd=zz[i*ps+2*j+d];U6=d?W6[--j]:J6[--i];d=kd;}xv(s,p);Q4 jq(Z0,Xs,I qx,I g6,V kf,Qp){Zo g7{I Ju,end,pt,mi;ll xt,qf;};Zg<g7>xe;W>wf(N)Vj<N;P b=R N,a+1+Xk(g6));g7 u{a,b,0,N,V7,Ub}Z h=a;h<b;++h P v=U[h];wf[v]=xe Z1;u.pt=F u.pt,X7-(h-a));u.mi=R u.mi,Xq-(h-a));}xe.Zk u);a=b;}Xp n=xe Z1;qx=R qx,n);Xp te=1<<(qx-1),ks=2*qx,jc=te*ks;Xe qw=-1e100;W>dh(n*qx,0)Z Xa=0;Xa<n;++Xa)L t=0;t<qx&&Xa+t<n;++t){E g7&u=xe[Xa+t]Z h=u.Ju;h<u.end;++h)L p:zu[U[h]]P pz=wf[p]S pz>=Xa&&pz!=Xa+t)dh[Xa*qx+t]|=1<<(pz-Xa);}}Xe zr=U9;Jy>ho(n*(4*qx+1))Vj<n;++a)L b=Q3,a-2*qx);b<R n,a+2*qx+1);++b P x=U[xe[a].end-1]We[xe[b].Ju];ho[a*(4*qx+1)+2*qx+b-a]=zr*sv(Qc Ve(Qc;}Jy>dp(jc,qw),qn(jc);Zg<Zl Xo>back((n+1)*jc);W>qk(te),yg(1<<qx)Z m=1;m<te;++m)qk[m]=qk[m>>1]+(m&1)Z m=1;m<(1<<qx);++m)yg[m]=(m&1)?1+yg[m>>1]:0;dp[qx-1]Uv j4=0;j4<n;++j4 Q(j4&7)Jh&&Kz)X;fill(qn Zx,qn Vl,qw)Z m=0;m<te;++m P Xa=j4-qk[m]S Xa<0||Xa>=n Xl jr=m<<Kx(n-Xa<qx&&(jr>>(n-Xa))Xl q3=xe[Xa].Ju;ll yo=L0+Yt[q3]Z j5=jr;j5;j5&=j5-1){Jx&u=xe[Xa+Vd(j5)];q3+=u.end-u.Ju;yo+=u.xt Vt jt=((1<<R qx,n-Xa))-1)&~jr Zj;jt;jt&=jt-1 P t=Vd(jt),b=Xa+t S(dh[Xa*qx+t]&~jr)||q3<xe[b].pt||q3>xe[b].mi Xl wj=jr|(1<<t),j2=yg[wj],vj=(wj>>(j2+1))*ks+qx+t-j2;V qh=qw;I jz Uv z=
0;z<ks;++z Vy kg=dp[m*ks+z]S kg==qw)C Y0=Xa+z-qx;if(a>=0)kg+=ho[a*(4*qx+1)+2*qx+b-a]S kg>qh){qh=kg;jz=m*ks+z;}Xf qh==qw)C qh-=kf*V(yo*xe[b].qf)/B;if(qh>qn[vj]){qn[vj]=qh;back[(j4+1)*jc+vj]=jz;}}}dp.Vb(qn)Vt z=max_element(dp Zx,dp Zx+ks)-dp Zx S dp[z]==qw)X;W>p(N)Y end=N;L j4=n;j4>0;--j4 P Xa=j4-qk[z/ks],pz=Xa+z%ks-qx;Jx&u=xe[pz];end-=u.end-u.Ju;Qf(Qr+u.Ju,Qr+u.end,p Zx+end);z=back[j4*jc+z];}xv(s,p);Q4 wk(Z0 Q N>18||Vn<=B)X;Xp Js=1<<N;Zg<ll>yo(Js,L0),qh(Js,B+1);Zg<Zl char>zz(Js);W>yf(N,0)W2)L p:zu[v])yf[v]|=1<<p;qh[0]Uv zo=0;zo<Js;++zo Q zo)yo[zo]=yo[zo&(zo-1)]+sn[Vd(zo)]S qh[zo]>B Xl q3=Kq(zo)Z za=(Js-1)^zo;za;za&=za-1 P v=Vd(za)S(yf[v]&~zo)||q3<X7||q3>Xq)C ll qq=qh[zo]+yo[zo]*V2+Uy*tk[v]Y vj=zo|(1<<v)S qq<qh[vj]){qh[vj]=qq;zz[vj]=v;}}Xf qh.Wy<=B){W>p(N)Y zo=Js-1;Yk=Wc;k>=0;--k){U6=zz[zo];zo^=1<<U6;}s.xy(p);Vf}}CW Qo wl(Z0,Qp){W>xx(N),yf(N)W2)L Ww)yf[v]|=1<<u;Zl g8=0;A yh=Zn T en=[&](T&&hp,Qg,I zo,ll yo,ll qq,V g,V e)->Zw{if((++g8&4095)Jh&&Kz)yh=Ug;if(yh||qq>B)X;if(k==N Vy f=ym(g)-V(qq)/B-0.002*e;if(f>xs){s.xy(xx);Vf}X;}Vh Up!(zo&(1<<v))&&Xq<k)X;Vh Q(zo&(1<<v))||(yf[v]&~zo)||X7>k Xl q9=k?xx[K3:-1;xx[k]=v;hp(hp,k+1,zo|(1<<v),yo+Uy,qq+V2*yo+tk[v]*Uy,g+sv(K0,e+rv(K0);}};en(en,0,0,L0,0,0,0)Kr!yh;Q4 p7(Z0,Qp Q N<=10||Kz)X;Zg<W>>sw(N+1);Zg<ll>tf(N+1,L0)Y g9=0;Ye<=W3){Vh Q Xq<k)tf[k]+=Uy;Xj X7<k&&Xq>=k)sw[k].Ws;}g9=F g9,Vr sw[k]Z1)S g9>20)X;}Zg<W>>pw(N+1,W>(N,-1));Ye<=W3)L Qu<Vr sw[k]Z1;++b)pw[k][sw[k][b]]=b;T wm=[&]Kt zr,V qf)->W>{Zo St{K zo;Y2 q9;V kg;I zz;};Zg<Zg<pair<Y2,Y2>>>vh(N+1);Zg<Zg<St>>h7(2);h7[0].Zk{0u,-1,Jr,-1});Yw dj=1<<20,mj=24000;Zg<Zs>dk(dj,Wx);W>ea(dj,-1),vs;vs.reserve(16384);Ye<W3 Q(k&7)Jh&&Kz)X{}Y vi=0,ju=-1;W>hq;Vh)if(X7<=k&&Xq>=k){hq.Ws S Xq==k Q pw[k][v]>=0)vi|=1<<pw[k][v];Yl ju=v;}}I szK=Vr sw[k]Z1,tg[22]Z Qu<szK;++b)tg[b]=pw[Vv[sw[k][b]];Zo EI{Uh,ob,nb;K nk;};Zg<EI>hr;Wk:hq){A blk=Zn K nk Uv Ww Q Uu<k Xl bu=pw[k][u]S bu>=0)nk|=1u<<bu;Yl{blk=Ug;Yy}Xf!blk)hr.Zk{v,pw[k][v],pw[Vv[v],nk});}T&ht=h7[k&1];T&ky=h7[!(k&1)];ky.Wb Z q3:vs){dk[q3]=Wx;ea[q3]=-1;}vs.Wb Z si=0;si<Vr ht Z1;++si){E St&st=ht[si];K cp=Wr vi&~st.zo;I cq=Kq(cp)+(ju>=0?1:0)S cq>1)C ll yo=tf[k];K mm=st.zo,hu=0;Yp mm P b=Vd(mm);mm&=mm-1;yo+=sn[sw[k][b]]Y nb=tg[b]S nb>=0)hu|=1u<<nb;}for(Jx&ei:hr P v=ei.v;if(ei.ob>=0&&((st.zo>>ei.ob)&1u)Wv cq==1 Q ju>=0 Q v!=ju)C}Xj ei.ob<0||!((cp>>ei.ob)&1u))C Xf(ei.nk&~st.zo)!=0)C K nm=hu|(ei.nb>=0?(1u<<ei.nb):0u)H lk=st.q9>=0?(zr*sv(st.K0 Ve(st.K0):Jr;V nv=st.kg+lk-qf*V(yo*V2+Uy*tk[v])*q6;Zs zi=((Zs)nm<<10)|(Zs)(v+1)Y h=I((zi*Jg)>>(64-20));Yp dk[h]!=Wx&&dk[h]!=zi)h=(h+1)&(dj-1)S dk[h]==Wx){dk[h]=zi;ea[h]=Vr ky Z1;vs.Zk h);ky.Zk{nm,(Y2)v,nv,si})Wt{I ix=ea[h]S nv>ky[ix].kg){ky[ix].kg=nv;ky[ix].zz=si;}}}Xf ky.Y7)X{}S ky Z1>mj){Vw(ky Zx,ky Zx+mj,ky Vl,[](E St&a,E St&b){X a.kg>b.kg;});ky.X3(mj);}vh[Vv.reserve(ky Z1)Zj T&v:ky)vh[Vv.emplace_back(v.q9,v.zz);}T&h8=h7[N&1]S h8.Y7)X{}Y bi Uv i=1;i<Vr h8 Z1;++i)if(h8[i].kg>h8[bi].kg)bi=i;W>ord(N)Y ci=bi;Yk=N;k>=1;--k){ord[K3=vh[k][ci].Vx;ci=vh[k][ci].Y9;Ks ord;}H qf=O;L it=0;it<5&&Zp<qg;++it Vy zr=O/F O,kz+(U0?s.su:xr.su));T p=wm(zr,qf)S p.Y7)Yy ll c=zw(p)H dl=xs;xv(s,p)S c>B)qf=R 1e6,qf*2.5+0.5);Xj qf>O)qf=F O,0.5*(O+qf));Xj it>=1&&fabs(xs-dl)<Vp)Yy}}I main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xe TL=atof(envs("ROUTE_TL","4.75"
));RNG q1(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);ds();N Wm;qe=N+1;L0=zn();B=zn();Qv.X3(N);sn.X3(N);jv.X3(N);tk.X3(N);kz Uv Z5{Qv[i]=t2();sn[i]=zn();jv[i]=zn();tk[i]=zn();kz+=Qv[i];vu+=jv[i]*L0+sn[i]*tk[i];}SR.assign(Zr)N*N,0)Hi]=R p8(),100000u)Hi]|=R p8(),1000u)<<17;I M Wm;xq.V0,{});zu.V0,{})Z e=0;e<M;e Ue u Wm-1,v Wm-1;xq[u].Ws;zu[v].Zk u);}lo.X3(N);hi.X3(N)Z Z5{lo[i]Wm-1;hi[i]Wm-1;}s2=kz+100.0*(Wc);q6=O/Kt)B;k2();t3()Z Z5 mo[i]Ha,4}H ti=0;Yx<N;a++Vy m Uv Qu<N;b++)m=F m,sv(V9);ti+=m;}up=F O,kz+0.7*ti);es=.15;w3();ka(O/up);xa();Kl>jx;W>eb=j6([](I,V4 zj(v);}Q2 eb.Y7||!qu(eb)){Xx none(N,0);eb.Wb;dt(none,0,&eb);}K1"edf",eb}Q2 N>1)K1"sidney",x5(ys(R TL*0.14,Zp+0.55)))}Q2 N>1)K1"nn",j6([](I q9,V4 q9<0?1e-9*zj(v):t8(K0;})})H x6=0;if(N>1&&N<=600)K1"cc",x5(v3(x6))}Q2 N>10)wv(jx,q1,TL*0.13);qb kl;A ec=Zn V uo=-Z7;ll z6=numeric_limits<ll>::F)Zj T&[name,p]:jx Q!qu(p))C ll c=zw(p)H f=wq(p);A ed=!ec||(c<=B&&(z6>B||f>uo))||(c>B&&z6>B&&c<z6)S ed){kl.xy(p);ec=Ug;uo=f;z6=c;}Xf!ec Q!qu(eb))X 1;kl.xy(eb);}ql(kl);A hv=N<=10&&wl(kl,TL*0.8)S N>=2&&!hv){wk(kl);p7(kl,R TL*0.25,Zp+0.45)Q2 kl.qq>B){jq(kl,q1,7,1,1e10,TL*0.2)Z kn=0;kn<8&&kl.qq>B&&Zp<TL*0.18;++kn)wh(kl,q1,0,N,1e6)Z tj=0;kl.qq>B&&Zp<TL*0.96;++tj){qb vt=kl;if(tj%3==1){Jx&p=jx[Xk(jx Z1)].Y9;if(qu(p))vt.xy(p);}y2(vt,q1,R TL*0.96,Zp+TL*0.065)Q2 vt.qq<kl.qq)kl=Qs(vt)S kl.qq>B)jq(kl,q1,7,1+Xk(5),1e10,TL*0.96);}}ql(kl);{I py=0;V5)py+=hi[i]-lo[i];z9.jh=py>.26*N*N&&M<2*N;V pj=N>=150&&py>.22*N*N&&M<3*N?.91:.82;gx(kl,q1,TL*(N<50?.962:pj),.7);kl=U0?kl:xr;if(N>=50&&!U0 Vy tm=Zp S Ky)wb.m7(kl,R TL*.945,tm+TL*0.05));p6()H hw=xs;Ze hd w;w.bl(kl,q1,TL*.98)S Ky&&xs>hw+Vp&&Zp<TL*.990){kl=xr;wb.m7(kl,R TL*.992,Zp+TL*0.015),Q3,Ky-960));}}}qb s=U0?kl:xr;dd(s,TL*0.994)S!U0&&Zp<TL){s=xr;dd(s,TL);}}Uj&yl=(!U0&&qu(xr.p)&&zw(xr.p)<=B)?xr.p:kl.p;string buf Ua){buf+=to_string(yl[zv?Wc-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)Kr 0;}
