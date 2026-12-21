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
#define F for(int
#define I int
#define X return
#define C static
#define E const
#define Zg vector
#define Zh continue;
#define K uint32_t
#define Zj ;for(
#define Zk push_back(
#define Zl unsigned
#define S ;if(
#define Zn false;
#define Zo elapsed()
#define Zp struct
#define Zq u=0;u<N;u++)
#define Zr (size_t
#define Zs uint64_t
#define T auto
#define U s.p
#define Zv size_t
#define Zw void
#define Zx .begin()
#define Zy v=0;v<N;
#define H [505]
#define Z0 qc&s
#define Z1 .size()
#define A bool
#define Z3 >>19)*.000002
#define Z4 524287)
#define Z5 i=0;i<N;i++)
#define W Zg<I
#define Z7 numeric_limits<V>::infinity()
#define Z8 C inline
#define P ){I
#define Ya E Z0,E q3&m
#define Yb Z0,E q3&m
#define Yc E Z0
#define Yd I a=m.a,b=m.b,c
#define D X Zn
#define Yf F k=0;k
#define Yg F i=0;i
#define Yh constexpr I
#define Q ){if(
#define Yj (I a,I b)
#define Z ;F
#define Yl else
#define Ym a=m.a,b=m.b,c
#define R min(
#define Yo F k
#define Yp [&](I
#define Yq F Zy v++)
#define Yr while(
#define Ys X true;
#define Yt sizeof(I)
#define L max(
#define Y ;I
#define Yw s.PO
#define Yx C Zw
#define Yy I a
#define Yz F a=0;a
#define Y0 break;
#define Y1 IN[IP]>='0'&&IN[IP]<='9')
#define Y2 s.q5
#define Y3 int16_t
#define Y4 s.PP
#define Y5 s.qk
#define Y6 __builtin_ctzll
#define Y7 empty()
#define Y8 U[k]
#define Y9 second
#define Xa front
#define Xb clamp(
#define Xc C I
#define J ;V
#define Xe E V
#define Xf }if(
#define Xg C V
#define Xh Yl if(
#define Xi F j=0;j
#define Xj q2.qq
#define Xk )Zh I
#define Xl s,m)
#define Xm E I
#define Xn m.c+1
#define Xo m.c
#define Xp short
#define Xq U[i
#define Xr hi[v]
#define Xs v];FV[u*qf+v]=float(
#define Xt fill_n
#define Xu RNG&q2
#define Xv s.at
#define Xw q2.qp()
#define O m.a
#define Xy .001+38*R.01,Y5)
#define Xz Zl e=qa[u*qf+Xs(e&Z4
#define X0 Zg<char>
#define X1 .001*Y5
#define X2 Y2[v]
#define X3 U.data()
#define X4 resize
#define X5 copy_n
#define X6 V qg,V
#define X7 ,ql.nv[0],ql.nj[0]
#define X8 ,ql.nv[1],ql.nj[1]
#define X9 ,ql.nv[2],ql.nj[2]
#define Va lo[v]
#define Vb (IN[IP++]-'0')
#define G 1.0
#define Vd qa[(u)*qf+(v)]
#define Ve qj.qm
#define Vf )*qf+
#define Vg swap
#define Vh __builtin_ctz
#define Vi -0.002*rv
#define Vj qn(s);
#define Vk &65535
#define Vl F Zy++v
#define Vm IN[IP]==
#define Vn Z a=0;a
#define Vo >>17)
#define Vp .end()
#define Vq s.qr
#define Vr qf+i]=0.f;zk=Y5;x2=_sl
#define Vs 1e-12
#define Vt F Zq
#define Vu V _sl=X1;Vt Yq{Xz*_sl-(e
#define Vv (I)
#define Vw ){V
#define Vx E{X
#define Vy ;}I
#define Vz k+1]
#define V0 float
#define V1 nth_element
#define V2 first
#define V3 )Zh V
#define V4 assign(N
#define V5 m.x8
#define V6 jw[v]
#define V7 x,I y
#define V8 I v){X
#define V9 Yg<N;++i
#define Ua qj.qp[u]
#define Ub Yw[b]-Yw[a]
#define Uc a,b)
#define Ud Yp i,I j
#define Ue ;Yf<N;k++
#define Uf Y4[b]-Y4[a]
#define Ug Vq+=m.dC;s.Gi+=m.ma
#define Uh Z3);}Yg<=N;i++)FV[i
#define Ui Z8 A
#define Uj ++P
#define Uk ql.nu
#define Ul memcpy
#define Um true
#define Un I v
#define Uo >>32)
#define Up E W>
#define Uq Vu Uh*qf+N]=FV[N*Vr;
#define Ur Ug;s.Ei+=m.mb;s.k9(
#define Us ;memmove(p
#define Ut Yc,E qb&w
#define Uu )if(
#define Uv m.b
#define Uw hi[u]
#define Ux =0;F
#define Uy F u:zr[v]
#define Uz C W
#define U0 sw[v]
#define U1 Z0,qb&w
#define U2 xt.p.Y7
#define U3 v:xs[u]
#define U4 u,v)
#define U5 q2.cl()
#define U6 u][v]
#define U7 p[k]
#define U8 zr[v]
#define U9 v=0;Yr Y1 v=v*10
#define Wa G/L G,k6+s.sy)
#define Wb x=U[p1],y=U[p2
#define Wc C Yh
#define Wd clear()
#define We N-1
#define Wf ;}Yl
#define Wg ;}Zw
#define Wh ,y=U
#define Wi i][j]
#define Wj Zj Zv i=0;i
#define Wk vt[x]+va[y]
#define Wl K k){X I((k*0x9e3779b1u)>>
#define Wm 0;V
#define Wn vo.n
#define Wo =Vv zp()
#define Wp Yq if(wz[v]
#define Wq Yj{X(a<0||b<0)
#define Wr E K M=0x1FFFFu;m.ma=I((n1
#define Ws 131071)
#define Wt (K)
#define Wu Zk v)
#define Wv }template<class
#define Ww )Zh if(
#define Wx 0.001
#define Wy L 0
#define Wz ~0ULL
#define W0 back()
#define W1 m.dC
#define W2 q0&&qe
#define W3 jf.q8
#define W4 lo[u]
#define W5 Z Zy++v
#define W6 N;++k
#define W7 V z5,X6
#define W8 pair<I,I
#define W9 xh[1].k4
#define Qa u==N||v==N
#define Qb P p1=O,p2=Xo
#define Qc Yo=a;k<b;k
#define Qd P Ym=m.j,d=Xn
#define Qe ;X
#define Qf )S
#define Qg x,y)
#define Qh L 0.,mq.zi-wm)-vf-1.e-12
#define Qi e&Z4*x2-(e Z3);}inline V
#define Qj copy
#define Qk I k
#define Ql ){T
#define Qm s,q2
#define Qn r.qq
#define Qo w.qo
#define Qp ;}Z8 V
#define Qq -I((o1 Vo+(o2 Vo+(o3 Vo
#define Qr C A
#define Qs V qh
#define Qt >>16
#define Qu U Zx
#define Qw std::move
#define Qx qg,qd
#define Qy b=0;b
#define Qz I((n1 Vo+(n2 Vo+(n3 Vo
#define Q0 Uv-O,y=Xn-Uv,t H S x
#define Q1 S t>qh)Y0 V qw=(t-qz)
#define Q2 jyd,jox},{hx,hy,jod},Um
#define Q3 xq>=0?xq:wf[Xw&4095]/z5
#define Q4 reverse
#define Q5 size
#define Q6 constexpr V
#define Q7 (V
#define Q8 F v
#define Q9 }CW Yx
#define Ja i+1
#define Jb qb::ze
#define Jc Y5*.001
#define Jd Xq-1]
#define Je ,ql.ov
#define Jf q3 m S!uz(Qm,m)V3 d=kd
#define Jg ,ql.oj
#define Jh U[g-1]
#define Ji h.w9[0]
#define Jj wa,wb,wc}
#define Jk 0x9e3779b97f4a7c15ULL
#define Jl ==0
#define Jm 1ULL<<
#define Jn ;Xf
#define Jo .002*
#define Jp i])
#define Jq >>19)-I
#define Jr p+x,Yt*y)
#define Js s.zv(O,Xo);
#define Jt Ya P Ym=Xo,gq=b-a,gr
#define Ju 0.0
#define Jv __builtin_popcountll
#define Jw begin
#define Jx Z Zq
#define Jy E T
#define Jz ;}V
#define J0 Zg<V
#define J1 Zr)a
#define J2 0;I
#define J3 };Zp
#define J4 U[a
#define J5 ql.ok
#define J6 qg*q4
#define J7 0,sizeof
#define J8 i,j,k
#define J9 Uk[0]X7)
#define Ka Uk[1]X8)
#define Kb Uk[2]X9)
#define Kc xh[0].k4
#define Kd t3+(b-a)
#define Ke kd(s,m,1
#define Kf {u,y,o},
#define Kg w=0;w<su;w++
#define Kh u=0;u<N;++u
#define Ki Wj<q Z1;i++)for(T&e
#define Kj Jp,I(jw[Jp,Y3(lo[Jp
#define Kk i=We;i>=0;i--P u=yw
#define Kl t,Yt*x)Wf{Ul(t,Jr Us
#define Km 56&15)<uw&&na)u=ji[(
#define Kn R 1.,
#define Ko Y2[u]
#define Kp r.qp(
#define Kq (q1&8191)Jl
#define Kr Zg<pair<string,W>>
#define Ks ++kq){V9 Vw qi=-1e6
#define Kt Q x==N||y==N)X 0.
#define Ku Q7)Gi*Wx;sn=Q7)Ei*Wx
#define Kv Wq?Ju:Q7)(SR[J1*N+b
#define Kw m.ma=dg;m.mb=dr;ql=
#define Kx Qx,zs-1)){pl.bl(w9)
#define Ky (q&Z4*sl+(q Z3)*t9;
#define Kz __builtin_popcount
#define K0 {X
#define K1 }X
#define K2 &&Zo
#define K3 e.to
#define K4 q3&m
#define K5 1;if
#define K6 za,v)
#define K7 jz.Zk{
#define K8 Y8])D
#define K9 k-1]
#define Ha (k<64?a:b)
#define Hb Xu,I l,I r,A uu
#define Hc *q4,-0.5*zj,2.0*zj
#define Hd z;xq=xl;t4=w;Kw{Kf
#define He ={I(sw[Kj,Y3(hi[Jp
#define Hf g[q[i]]Uu e.fc>Vs&&
#define Hg p=X3+O,x=Q0<y){Ul
#define Hh [i]-vt[j]:qs[Wi-va
#define Hi ql.ou[0]Je[0]Jg[0]
#define Hj ql.ou[1]Je[1]Jg[1]
#define Hk ql.ou[2]Je[2]Jg[2]
#define Hl s);xc();fy(qe);zz(
#define Hm Wj<Zr)N*N;i++)SR[i
Zp RNG{Zs s;explicit RNG(Zs x):s(x?x:88172645463325252ULL){}Zs qp(){s^=s<<13;s^=s>>7;s^=s<<17;X s Jz cl()K0(qp()>>11)*(G/9007199254740992.0)Vy qq(I n)K0 Vv(((qp()Uo*(Zs)Wt n)Uo;}};C E char*envs(E char*k,E char*d){E char*v=getenv(k)Qe v?v:d;}C X0 IN;C Zv IP=0;Yx nf(){IN.X4(1<<22);Zv xx=0 Zj;;Q xx==IN Z1)IN.X4(IN Z1*2);Zv r=fread(IN.data()+xx,1,IN Z1-xx,stdin)S r==0)Y0 xx+=r;}IN.X4(xx);IN.Zk 0);}Yx w0(){Yr IN[IP]&&(Vm' '||Vm'\n'||Vm'\r'||Vm'\t'||Vm'\v'||Vm'\f'))IP++;}C ll zp(){w0();ll U9+Vb;X v;}C K uc(){w0();K U9+Wt Vb;v*=1000;if(Vm'.'){IP++;K zj=100;Yr Y1{v+=zj*Wt Vb;zj/=10;}K1 v;}Xg fe(){w0()J U9+Vb S Vm'.'){IP++J f=0.1;Yr Y1{v+=Vb*f;f*=0.1;}K1 v;}Wc ys=0,yt=0,E_PIV=0,e8=0,gg=0,e9=0,cm=0,my=0,ng=0,ra=0;Wc nh=16,ni=0,E_PREFR=0,F_ROUND=2;Xg _INV_SCAL=1.;C Q6 gh=.055,E_T0=.38;Wc w1=1,nk=4,L_T1=0,F_MODE=0;C Q6 gi=.075;Zp SixJ{I nu[3],nv[3],ou[3],ov[3];K nj[3],oj[3];A ok=Zn}ql;Xc xm H,xn H;Uz>vq,vr;Xc N,qf=505;C ll L0,B;C J0>Qv;C Zg<ll>sw,jw,tx;C Zg<K>SR;C Zg<W>>xs,zr;Yx ff(){xm[0]=xn[0]=0;Vt{xm[u+1]=xm[u]+Vv xs[u]Z1;xn[u+1]=xn[u]+Vv zr[u]Z1;}vq.X4(xm[N]);vr.X4(xn[N])Jx{Qj(xs[u]Zx,xs[u]Vp,vq Zx+xm[u]);Qj(zr[u]Zx,zr[u]Vp,vr Zx+xn[u]);}}Uz>lo,hi;Xg k6,s3;Z8 K sr Wq?0u:SR[J1*N+b]Qp sv Kv]&0x1FFFFu)*Wx Qp rv Kv]Vo*Wx Qp yu(V sy)K0 s3==0?Ju:log(L k6+sy,Vs));}Xg q4=G;Z8 V ty(V sy,V qk,V dG Q s3==0)X Ju;if(qk>G||k6+sy+dG<G)X yu(sy+dG)-yu(sy)J x=dG*qk;if(x>=0.05||x<=-0.05)X yu(sy+dG)-yu(sy)Qe x*(G-x*(0.5-x*(G/3.0-x*0.25)))Qp w2(V z Vw zc=z>-20.0?z:-20.0;zc=zc<Ju?zc:Ju;int32_t j7=(int32_t)(12102203.0f*(V0)zc+1064986823.0f);V0 r;Ul(&r,&j7,sizeof r)J v=z>-20.0?Q7)r:Ju;X z>=Ju?G:v;}Qr zw;C ll vz;C ll zx(Up&p){ll yv=0,c=vz;F a:p){c+=jw[a]*yv;yv+=sw[a];K1 c;}Yx mz(Up&p,ll&Gi,ll&Ei){Gi=Ei=0;Yf+1<N;k++){K v=SR[Zr)U7*N+p[Vz];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Yx gj(Up&p,V&sy,V&sn){ll Gi,Ei;mz(p,Gi,Ei);sy=Ku;}Xg w3(Up&p Vw sy,sn;gj(p,sy,sn)Qe yu(sy)-Q7)zx(p)/Q7)B-0.002*sn;}Qr qv(Up&p Q(I)p Z1!=N)D W>q5(N,-1)Ue Q U7<0||U7>=N||q5[U7]!=-1)D q5[U7]=k;}Vt{if(q5[u]<W4||q5[u]>Uw)D F U3 Uu q5[u]>=q5[v])D}Ys}Zp Data{I o,p;Y3 e,l,w;};C Data m0 H;Uz>yw;Xc v1=0;C Zg<Zs>v2,vs;Ui fg Yj{X(v2[J1*v1+(b>>6)]>>(b&63))&1ULL;}Ui fh Yj{E Zs*da=&vs[J1*v1],*ab=&v2[Zr)b*v1]Z w=0;w<v1;++w)if(da[w]&ab[w])Ys D}Ui v3 Yj{X a!=b&&!fg(Uc&&L lo[a]+1,lo[b])<=R hi[a]+1,hi[b])&&!fh(Uc;Q9 k7(){W>v4(N,0)Jx F U3)v4[v]++;yw.Wd;W>st;Vt if(!v4[u])st.Zk u);Yr!st.Y7 P u=st.W0;st.pop_back();yw.Zk u)Z U3 Uu--v4[v]Jl)st.Wu Vy su=(N+63)/64;v1=su;Zg<Zs>fi(Zr)N*su,0),rb(Zr)N*su,0)Z Kk[i]Z U3){fi[Zr)u*su+v/64]|=Jm(v%64)Z Kg)fi[Zr)u*su+w]|=fi[Zr)v*su+w];}}F Z5{Un=yw[i]Z u:U8){rb[Zr)v*su+u/64]|=Jm(u%64)Z Kg)rb[Zr)v*su+w]|=rb[Zr)u*su+w];}}v2=rb;vs=fi;T m1=[&](E Zg<Zs>&bs,I u){W>yq;F Kg){Zs x=bs[Zr)u*su+w];Yr x P b=Y6(x);yq.Zk w*64+b);x&=x-1;}K1 yq;}Z round=0;round<4;round++){A kk=Zn F Kk[i];W>d=m1(fi,u)S d.Y7)Zh W>hs;Q8:d)hs.Zk Xr);sort(hs Zx,hs Vp)Y qi=Uw Zj Zv k=0;k<hs Z1;k++)qi=R qi,hs[k]-Vv(k+1)Qf qi<Uw){Uw=qi;kk=Um;}}F Z5{Un=yw[i];W>a=m1(rb,v)S a.Y7)Zh W>ls;F u:a)ls.Zk W4);sort(ls.rbegin(),ls.rend())Y qi=Va Zj Zv k=0;k<ls Z1;k++)qi=L qi,ls[k]+Vv(k+1)Qf qi>Va){Va=qi;kk=Um;}Xf!kk)Y0}}Qr nq(E X0&v5,I qz,W>*yq=nullptr){W>v4(N,0)Jx if(!v5[u])F U3)v4[v]++;Zg<W>>w4(N+1);priority_queue<W8>,Zg<W8>>,greater<W8>>>yx;T m2=Yp v,Qk Q Va<=k)yx.push({Xr,v});Yl w4[Va].Wu;}Jx if(!v5[u]&&v4[u]Jl)m2(u,qz)Z k=qz;k<N;k++){Q8:w4[k])yx.push({Xr,v});w4[
k].Wd S yx.Y7)D T[h,v]=yx.top();yx.pop(Qf h<k)D if(yq)yq->Wu Z w:xs[v]Uu--v4[w]Jl)m2(w,k+1);}Ys Wv fj,class gk>Uz>kl(fj v6,gk gl){W>v7(N),e4(N),xy;X0 v5(N)W5){v7[v]=U8 Z1;++e4[Xr];}Yf<W6 P qm=0,cn=k Zj;cn<N;++cn){qm+=e4[cn]S qm>=cn-k+1)Y0}I qi=-1,za=k?xy.W0:-1;V q6=-Z7 W5 Q v5[v]||v7[v]||Va>k||Xr>cn||Xr<k V3 x=v6(K6 S x>q6){qi=v;q6=x;}Xf qi<0)X{};xy.Zk qi);v5[qi]=1;--e4[hi[qi]]Z v:xs[qi])--v7[v];gl(qi);K1 xy;}Uz>j8(E function<V(I,I)>&v6)K0 kl(v6,[]Vv{});}Uz>x6(Up&nt){W>jg(N)Ue)jg[nt[k]]=k;X j8(Yp,V8-Q7)jg[v];});}Xg ut=G;Z8 V fk Yj{X sv(Uc-0.002*ut*rv(Uc;}Xg zm(V8 U0==0?1e18:Q7)V6/Q7)U0;}Zp co{Zp sn{I to;V fc;I uu;};Zg<Zg<sn>>g;W>d9,it;explicit co(I n):g(n),d9(n),it(n){}Zw yr(Yy,I b,V c){g[a].Zk{b,c,Vv g[b]Z1});g[b].Zk{a,0,Vv g[a]Z1-1});}A bfs(I s,I t){fill(d9 Zx,d9 Vp,-1);d9[s]=0;W>q{s}Ki:Hf d9[K3]<0){d9[K3]=d9[q[i]]+1;q.Zk K3);K1 d9[t]>=0 Jz rc(Un,I t,V f Q v==t)X f;F&i=it[v];i<Vv g[v]Z1;i++){sn&e=g[v][i]S e.fc>Vs&&d9[K3]==d9[v]+1 Vw d=rc(K3,t,R f,e.fc)Qf d>Vs){e.fc-=d;g[K3][e.uu].fc+=d;X d;}}K1 0 Jz uv(I s,I t Vw f=0;Yr bfs(s,t)){fill(it Zx,it Vp,0);Yr V d=rc(s,t,1e300))f+=d;K1 f;}X0 w5(I s){X0 j9(g Z1,0);W>q{s};j9[s]=1 Ki:Hf!j9[K3]){j9[K3]=1;q.Zk K3);K1 j9;}};Uz>vj(E X0&m3){W>zb(N,0)Z Zy v++Uu m3[v])Uy Uu m3[u])zb[v]++;priority_queue<pair<V,I>>pq;Yq if(m3[v]&&!zb[v])pq.push({zm(v),-v});W>yq;Yr!pq.Y7 P v=-pq.top().Y9;pq.pop();yq.Wu Z w:xs[v]Uu m3[w]&&--zb[w]Jl)pq.push({zm(w),-w});K1 yq;}CW Uz>yy(Qs){X0 wz(N,1)Y km=N;W>yq;Yr km>0 K2<qh){W>m4;Wp){A ok=Um;Uy Uu wz[u]){ok=Zn Y0}if(ok)m4.Wu Vy nw=-1;Q8:m4)if(U0==0){nw=v;Y0}if(nw>=0){yq.Zk nw);wz[nw]=0;km--;Zh}I m5=m4[0]Z v:m4)if(zm(v)>zm(m5))m5=v;X0 sq(N,0);sq[m5]=1;V k8=zm(m5),zj=1;Wp)zj+=V6+k8*U0 Z rd=0;rd<40;rd Uj s=N,t=N+1;co d(N+2)J q5=0;Wp Vw w=V6-k8*U0 S w>0){d.yr(s,v,w);q5+=w;}Xh w<0)d.yr(v,t,-w)Z u:U8 Uu wz[u])d.yr(v,u,1e300)Jz f=d.uv(s,t)S q5-f<=1e-9*zj)Y0 X0 q7=d.w5(s),sz(N,0)J sp=0,so=J2 ny=0;Wp&&q7[v]){sz[v]=1;sp+=V6;so+=U0;ny++Jn!ny||so<=0)Y0 V nl=sp/so;if(nl<=k8*(1+Vs))Y0 k8=nl;sq=sz;}W>part=vj(sq)Z v:part){yq.Wu;wz[v]=0;km--;}Xf km>0)Q8:vj(wz))yq.Wu Qe yq;Q9 w6(Kr>&jz,Xu,Qs){Zg<ll>m6(N*N),m7(N)Z Kh)Vl){ll ud=L 0LL,U0*jw[u]-sw[u]*V6);m6[u*N+v]=ud;m7[v]+=ud;}Xe gm[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj V qg:gm Q Zo>qh)Y0 T ka=m7;T q6=Yp za,V8 fk(K6/ut-qg*V(ka[v])/B+0.04*U5/N;};T gn=Yp u){Vl)ka[v]-=m6[u*N+v];};T xy=kl(q6,gn)S qv(xy))K7"joint",Qw(xy)});}}Uz>w7(E J0>&w,I n,V sign){Xe INF=Z7;J0>u(n+1,0),v(n+1,0),w8(n+1);W>p(n+1,0),w9(n+1,0);X0 fl(n+1)Z i=1;i<=n;i++){p[0]=i;I j0=0;fill(w8 Zx,w8 Vp,INF);fill(fl Zx,fl Vp,0);do{fl[j0]=1;I i0=p[j0],j1=Wm zn=INF;Xe*kn=&w[Zr)(i0-1)*n]Z j=1;j<=n;j++Uu!fl[j]Vw ko=sign*kn[j-1]-u[i0]-v[j]S ko<w8[j]){w8[j]=ko;w9[j]=j0;Xf w8[j]<zn){zn=w8[j];j1=j;}}Xi<=n;j++Uu fl[j]){u[p[j]]+=zn;v[j]-=zn Wf w8[j]-=zn;j0=j1;}Yr p[j0]!=0);do{I j1=w9[j0];p[j0]=p[j1];j0=j1;}Yr j0);K1 p;}CW Uz>v9(V&x7 P n=N+1;Xe go=-1e7;J0>w(Zr)n*n,go)Vn<N;a++)F Qy<N;b++Q!v3(Uc)Zh w[J1*n+b]=fk(Uc;}F Zy v++Q Va==0)w[Zr)N*n+v]=0;if(Xr==We)w[Zr)v*n+N]=0;}T p=w7(w,n,-1);W>fm(n)Z j=1;j<=n;j++)fm[p[j]-1]=j-1;x7=0;Yz<n;a++)x7+=w[J1*n+fm[a]];W>gp(n,-1);T cp=[&](){fill(gp Zx,gp Vp,-1)Y c Ux s=0;s<n;s++Uu gp[s]<0 P x=s;Yr gp[x]<0){gp[x]=c;x=fm[x];}c++;K1 c;}Y re=cp();Yr re>1 Vw qi=-Z7 Y ba=-1,bb=-1;Yz<n;a++Vw wa=w[J1*n+fm[a]]Z b=a+1;b<n;b++Uu gp[a]!=gp[b]Vw g=w[J1*n+fm[b]]+w[Zr)b*n+fm[a]]-wa-w
[Zr)b*n+fm[b]]S g>qi){qi=g;ba=a;bb=b;}}}Vg(fm[ba],fm[bb]);re=cp();}W>rf;F x=fm[N];x!=N;x=fm[x])rf.Zk x)Qe rf;}HX Zp qc{W>p,q5;Zg<ll>PO,PP;ll qr=0,Gi=0,Ei=Wm sy=0,sn=0,qk=G;Zw k9(){sy=Ku;qk=(k6+sy>=G)?(G/(k6+sy)):2.0 Wg xz(Up&perm){p=perm;q5.V4,0);PO.V4+1,0);PP.V4+1,0);zv(0,We);qr=zx(p);mz(p,Gi,Ei);k9()Wg zv(Yy,I c){Yo=a;k<=c;k++){q5[U7]=k;PO[Vz=PO[k]+sw[U7];PP[Vz=PP[k]+jw[U7];}}V s8()Vx yu(sy)-Q7)qr*q4-0.002*sn Vy at(Qk)Vx(k<0||k>=N)?-1:U7;}J3 q3{I x8=0,a=0,b=0,c=0,ma=0,mb=0,j=0;ll dC=0;};Z8 Zw x9(Yc,K4 P Ym=Xo;I pa=Xv(a-1),x1=J4],xb=U[b-1],y1=U[b],yc=U[c],nc=Xv(c+1);K o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);J5=Zn Wr&M)+(n2&M)+(n3&M))-I((o1&M)+(o2&M)+(o3&M));m.mb=Qz)Qq);ll OA=Ub,PA=Uf,OB=Yw[c+1]-Yw[b],PB=Y4[c+1]-Y4[b];W1=OB*PA-OA*PB;}Ui qt(Jt=c-b+1;Xm*p=X3,*q5=Y2.data(Qf gq<=gr){Xm*sb=vq.data()Z k=a;k<b;k Uj u=U7,e=xm[u+1]Z pc=xm[u];pc<e;pc Uj q=q5[sb[pc]]S q>=b&&q<=c)D}}}Yl{Xm*pb=vr.data()Z k=b;k<=c;k Uj v=U7,e=xn[v+1]Z pc=xn[v];pc<e;pc Uj q=q5[pb[pc]]S q>=a&&q<b)D}}}Ys}Ui p8(Jt=c-b+1;Qc++Uu k+gr>hi[K8 Yo=b;k<=c;k++Uu k-gq<lo[K8 X qt(Xl;}Z8 Zw mc(Yb P*Hg(t,p,Yt*x)Us,Jr;Ul(p+y,Kl+y,p,Yt*x);Ul(p,t,Yt*y);}Js}Z8 Zw ue(Yc,K4 Qb;I Wb],a=Xv(p1-1),b=U[p1+1],c=U[p2-1],d=Xv(p2+1);K o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wr&M)+(n2&M)+(n3&M)+(n4&M))-I((o1&M)+(o2&M)+(o3&M)+(o4&M));m.mb=Qz+(n4 Vo)Qq+(o4 Vo);ll OM=Yw[p2]-Yw[p1+1],PM=Y4[p2]-Y4[p1+1];W1=(sw[y]-sw[x])*PM+sw[y]*jw[x]+OM*jw[x]-sw[x]*jw[y]-OM*jw[y];}Ui jh(Ya Qb,Wb]Z z:xs[x]P q=Y2[z]S q>p1&&q<=p2)D}F z:zr[y]P q=Y2[z]S q>=p1&&q<p2)D}Ys}Ui kp(Ya Qb,Wb]S hi[x]<p2||lo[y]>p1)D X jh(Xl;}Z8 Zw tz(Yb){Vg(U[O],U[Xo]);Js}Z8 I yz(Xu Q N<=1)X 1;Zs r=Xw;K hi32=Wt(r Uo,lo32=Wt r;I lim=(lo32<3435973837u)?R We,12):(We)Qe 1+Vv(((Zs)hi32*Wt lim)Uo;}C Zg<W>>q9;Uz>t0,uf;Xg vt H,va H,qs H H,j2,md,pd;Xc zs;Xg cq H H,rg;C ll gs H H;Xc gt H,fn H;Yx me(){Vt{I l=0,n=0;ll a H;Yq if(u!=v Q fg(U4||Xr<=W4)++l;Xh!fg(v,u)&&Va<Uw)a[n++]=U0*jw[u]-sw[u]*V6;}sort(a,a+n);ll*p=gs[u];p[l]=0;Yf<n;++k)p[l+Vz=p[l+k]+a[k]Y x=gt[u]=L l,W4),y=fn[u]=R l+n,Uw);ll kb=*min_element(p+x,p+y+1)Z k=x;k<=y;k++)U7-=kb;}Vt F Zy v Uj l=L gt[u],gt[v]-1),r=R fn[u],fn[v]-1)S l>r){cq[U6=1e5;Zh}T f=Yp k)K0 gs[u][k]+gs[v][Vz;};Yr l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yl r=m;}cq[U6=q4*f(l);}}Yx kc(V t){j2=.72;md=.55;pd=.48;zs=e9?e9:4;F Kh)Vl)qs[U6=v3(U4?sv(U4*t-Jo rv(U4-rg*cq[U6:-1e9;F kq=0;kq<zs;Ks,Y9=qi;Xi<N;++j Vw q=kq%2?qs[j]Hh[j]S q>qi)Y9=qi,qi=q;Xh q>Y9)Y9=q;Xf qi<-10)qi=0;if(Y9<-10)Y9=qi;V&x=kq%2?va[i]:vt[i];x=.55*x+.45*(md*Y9+(1-md)*qi);}}}Yx kr(Yc){F kq=0;kq<2;Ks;Xi<N;++j Q Y2[kq%2?i:j]==1+Y2[kq%2?j:i]V3 q=kq%2?qs[j]Hh[j];qi=L q,qi)Jn qi<-10 V3&x=kq%2?va[i]:vt[i];x=(x+qi)*.5;}}}Yx xc(){q9.V4,{})Vn<N;++a Ql&kn=q9[a]Z Qy<N;++b)if(v3(Uc)kn.Zk b)Y qm=R 24,I(kn Z1));partial_sort(kn Zx,kn Zx+qm,kn Vp,Yp V7)K0 qs[a][x]-j2*va[x]>qs[a][y]-j2*va[y];});kn.X4(qm);}t0.assign(Zr)N*24,0);uf.V4,0)Vn<N;++a){uf[a]=Vv q9[a]Z1;Qj(q9[a]Zx,q9[a]Vp,t0 Zx+J1*24);}}Zp y2{Y3 qp H[16];Zl char y3 H[16][16],xo H[16];Zw ug(){F Z5 Xi<qm;j Uj n=0;Yf<qm;k++Uu qp[i][k]>=0&&qp[i][k]!=qp[Wi)y3[Wi[n++]=k;xo[Wi=n;}}I y4(I i,I j,Zl y5 P n=xo[Wi;X n?y3[Wi[(y5*n)>>8]:j Vy qm=0,ja=0;Zw gu(Yc){V9)qp[Xq]][ja]=Xv(Ja);ja=(ja+1)&15;qm=R qm+1,16);ug();}};C y2 qj;Xc z4 H,xp H;Xc y6 H,ji H,na;Xc rh,uw;Xg ri,j3;Yx vb(Yc,Xu Q
N<4)X;Xg ev H,fo H;Yg+1<N;++i P a=Xq],b=Xq+1];ev[i]=sv(Uc*Y5 Vi(Uc Y fp=0;Xi<Ve;j++)fp+=qj.qp[a][j]==b;y6[a]=fp;ev[i]+=ri*(.001+40*Y5)*fp/16.;fo[i]=ev[i];}na=0;y6[U.W0]=0;Xi<N;j++Uu y6[j]<rh)ji[na++]=j;I rj=((We)*58)/100;V1(fo,fo+rj,fo+(We))J thr=fo[rj]Y qz=0;V9 Q Ja==N||ev[i]<thr||i-qz+1>=16||!Xj(16)){Yo=qz;k<=i;++k){z4[Y8]=i-k+1;xp[Y8]=k-qz+1;}qz=Ja;}}}Xc t1 H,jx=0;Xg m8 H;Yx pe(Yc){C pair<V,I>zi H;I n=0;Yf+1<W6 P a=Y8,b=U[Vz J v=sv(Uc*Y5 Vi(Uc;zi[n++]={v-L v,m8[a])-pd*va[b],a};}jx=L 1,R n,N/10));V1(zi,zi+jx-1,zi+n);Yg<jx;++i)t1[i]=zi[i].Y9;}Qr uz(Yc,Xu,K4,Zl qe=0){Zs r0=Xw;K b0=Wt(r0 Uo,b1=Wt r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)P x=Vv(((Zs)b1*Wt N)Uo,y;{Xm xb=Y2[t1[((b1 Qt)*Wt jx)Qt]],msk=-Vv((jx!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Xm px=U[x];E K cs=R qe?qe:24u,Wt uf[px]);Zs r1=Xw Y u0=0;if(qe&&Ve>=4&&(r1 Uo<1073741824u P v=qj.qp[px][Xj(Ve)]S v<0)D y=X2;}Xh!cs||Wt(r1 Uo<687194767u)y=Vv(((Zs)Wt r1*Wt N)Uo;Yl{K k1=1u+Wt(((Zs)Wt r1*cs)Uo Y m9=t0[Zr)px*24+Xj(Vv k1)];y=Y2[m9&0xFFFF];u0=m9 Qt;Xf y==x||y==x+1)D Zs r2=Xw Y glim=(qe||Wt(r2 Uo<2576980378u)?R 6,N):N;I ki=1+Vv(((Zs)Wt r2*Wt glim)Uo;E A lt=x<y;A sd=(r2&1ULL)!=0;if(u0&&((r2>>40)&3ULL))sd=(u0==2)S qe&&((r2>>42)&7ULL)<3ULL P clen=sd?z4[U[y]]:xp[px];ki=clen Vy a1=sd?x+1:Wy,x-ki+1),b1p=sd?y:x+1,c1=sd?R We,y+ki-1):y-1;I b2=sd?R x,y+ki):L y+1,x-ki+1);V5=0;O=lt?a1:y;Uv=lt?b1p:b2;Xo=lt?c1:x;x9(Xl;Ys}if(N>=3&&b1<1073741824u P p1=Xj(N),d=1+yz(q2),p2=p1+d;if(p2>=N)D V5=1;O=p1;Xo=p2;Uv=-1;J5=Zn ue(Xl;Ys}K rl=Wt(Xw Uo Y xx=1+(rl>=2362232013u)+(rl>=3435973837u)S rl>=3951369912u)xx=4+Xj(5)Y d=yz(q2),i=Xj(N);E A fw=(Xw&1ULL)!=0;V5=0;O=fw?i:i-d;Uv=fw?i+xx:i;Xo=fw?i+xx+d-1:i+xx-K5(O<0||Uv<=O||Xo<Uv||Xo>=N)D x9(Xl;Ys}Ui y7(Ya Qd;Qc++)Q8:xs[Y8]Uu X2>=b&&X2<d)D Yo=c;k<d;k++)Q8:zr[Y8]Uu X2>=b&&X2<c)D Ys}Ui fr(Ya Qd;Qc++Uu k+d-b>hi[K8 Yo=c;k<d;k++Uu k+a-c<lo[K8 I u1=d-c-(b-a)S u1)Yo=b;k<c;k++Uu k+u1<lo[Y8]||k+u1>hi[K8 X y7(Xl;}Yx t2(Yb Qd;I t3 H;T p=X3;Qj(p+a,p+b,t3);Qj(p+c,p+d,Kd)Us+a+(d-c),p+b,(c-b)*Yt);Qj(t3,Kd,p+d-(b-a));Qj(Kd,Kd+(d-c),p+a);s.zv(a,d-1);}Ui jb(Ya)K0 V5==2?fr(Xl:V5==0?p8(Xl:kp(Xl;}Z8 Zw z8(Yb Q V5==2)t2(Xl;Xh V5==0)mc(Xl;Yl tz(Xl;Ur)Qp kd(Ya,I ft,V qg=G Q ft==0)X-Q7)W1*q4;Xe v=ty(s.sy,Y5,Q7)m.ma*Wx)-qg*Q7)W1*q4-Q7)m.mb*2e-6;X(Vq+W1>B&&W1>0)?-Z7:v;}Xg pf(Yc,Xu,I ft Vw rk=J2 ny Ux it=0;it<4000&&ny<600;it++){Jf(s,m,ft)S d<0&&isfinite(d)){rk+=-d;ny++;}K1 ny?(rk/ny)/0.9:1e-6;}C qc xt;Xg xu=-Z7;Yx qn(Yc Q Vq>B)X;V f=s.s8(Qf f>xu){xu=f;xt=s;}}Yx y8(Z0,Xu,Qs){qc pg=s;V T0=pf(Qm,0),s6=T0,z5=G/s6,qz=Zo Zj long it=0;Vq>B;it++Q(it&255)Jl Vw t=Zo Q1/L 1e-9,qh-qz);s6=T0*pow(1e-4,qw);z5=G/s6;}Jf(s,m,0)S d<0&&U5>=w2(d*z5)Ww!jb(Xl)Zh z8(Xl S Vq<pg.qr)pg=s;}s=Qw(pg);}Zp qb{Wc zo=1000000;A z6=Zn I q8=0,qo H={},sx H,xd H;alignas(32)Y3 gv[528]{},gw[528]{},qs[528]{};Zw gx(Yc){Yf<W6 P&w=xd[Y8];w=Xb w+(sx[k]?2:-1),4,20);m0[Y8].w=(Y3)w;}xz(s);Yf<W6)qo[Vz=qo[k]+sx[k];q8=qo[N];}Xc ze(Un,Qk)K0 L{0,Va-k,k-Xr})Wg vu(Yc,Qk P v=Y8;gv[k]=Va-k;gw[k]=k-Xr;qs[k]=xd[v];sx[k]=qs[k]*ze(v,k)Wg xz(Yc){Yf<W6)vu(s,k)Vy zu(E K4)Vx q8?qo[Xn]-qo[O]:0;Wv mf>A gy(I x0,I to,I sh,I&zd,mf&xe)E{if(x0>to)Ys if(x0==to P x=gv[x0]-sh,y=gw[x0]+sh,d=Wy,L Qg Qf d>8)D zd+=d*qs[x0]Qe!xe(zd)Jn!wpRunSimd(gv,gw,qs,x0,to,sh,zd))D X!xe(zd);Wv mf>I zn(Ya,I ph,mf xe)E{if(z6)X 0;E Yd=Xo;if(V5==2 P j=m.j,d=c+1,z=-ph S!gy(a,b-1,d-b,z,xe)||
!gy(j,c,a-j,z,xe)||!gy(b,j-1,d-j-b+a,z,xe))X zo;X z;Xf V5 P x=J4]Wh[c],u=ze(x,c),v=ze(y,a)S L U4>8)X zo;X qs[a]*u+qs[c]*v-sx[a]-sx[c]Vy zd=-ph;if(gw[a]+c-b+1>8||gv[b]+b-a>8)X zo S!gy(a,b-1,c-b+1,zd,xe)||!gy(b,c,a-b,zd,xe))X zo;X zd Wg ke(Ya,I zd Q z6)X;Xm gz=q8;q8+=zd;E Yy=O,c=Xo;if(V5==1){vu(s,a);vu(s,c)Wf Yo=a;k<=c;++k)vu(s,k)S q8){Yo=gz?a:0;k<=(gz?c:We);++k)qo[Vz=qo[k]+sx[k]S gz&&zd)Yo=c+2;k<=N;k++)qo[k]+=zd;}}};Xg rm;C Xe y9=0.253,rn=1.29,mg=1.16;C Xe drop=2.4;Yx fu(Yc,I u P i=Ko,qm=Wm r=1./(Xy)J zi[24],zj=0.002+100.0*Y5;I*kn=t0.data()+24*u;Q8:q9[u]P j=X2,p=Xv(j-1)J ro=sv(U4*Y5 Vi(U4,lost=sv(p,v)*Y5 Vi(p,v)Y dv=Jb(v,i+(i<j)),du=Jb(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yw[j]-Yw[Ja],pm=Y4[j]-Y4[Ja];dCv=U0*pm-V6*om;dCu=om*jw[u]-pm*sw[u]Wf{ll om1=Yw[Ja]-Yw[j+1],pm1=Y4[Ja]-Y4[j+1],om2=Yw[i]-Yw[j],pm2=Y4[i]-Y4[j];dCv=om1*V6-pm1*U0;dCu=sw[u]*pm2-jw[u]*om2 Jz rp=zj*R 0.5,0.06*dv)+Xb 0.65*V(dCv)Hc)J rq=zj*R 0.5,0.06*du)+Xb 0.65*V(dCu)Hc)Y m9=((rp<=rq?2:1)<<16)|v;V ta=p<0?0:lost-vt[p]J q6=ro-rm*cq[U6-pd*ta-(1-pd)*va[v]*j2-R rp,rq)-zj*(0.25*abs(i-j)/N)S p>=0)q6-=j3*zj*(y6[p]/16.0)S v==q9[u].Xa())q6+=.35*zj;V z=ro*r,reg=z-(va[v]+vt[u])*r,di=abs(Ja-j),rr=r*cq[U6 J pu=dCu*(r*q4),pv=dCv*(r*q4)J pj=Xb R pu+.1*du,pv+.1*dv),-1.,3.)J jf=.29*R 8.,.2*R du,dv))-.74*Kn.2*du)-.54*Kn.2*dv)J jj=1.9*z+3.02*reg-1.16*L 0.,reg)-1.18*ta*r-1.37*Kn rr);jj+=jf-.4*R 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q9[u].Xa());jj-=rn*(p>=0?y6[p]/16.:0.);jj-=mg*(.39*Xb pu,-1.,3.)+.25*Xb pv,-1.,3.)-.24*Xb R pu,pv),-1.,2.)+.71*pj+.51*Xb pj,0.,2.));q6=(1.-y9)*q6*(r*4.9)+y9*jj-drop*(Ja==j)Y k=qm++;Yr k&&zi[K9<q6){zi[k]=zi[K9;kn[k]=kn[K9;--k;}zi[k]=q6;kn[k]=m9;}}Xg ks(Yc Vw rk=Ju;Vl)rk+=abs(V(U0)*Y4[N]-V(V6)*Yw[N])*q4;X Xb 0.003*N/(rk+0.1),0.45,4.0);}Xc mh H[32],fv[25][32];C K qa[505*505];C V0 FV[505*505];Xg zk=0,x2=0;Yx fx(I u,Zl sh P cs=R sh,(Zl)uf[u]);Yg<32;++i P h=fv[cs][i];mh[u][i]=cs?t0[u*24+h]:u;}}Yx fy(Zl sh){Yg<=N;i++)qa[(i Vf(N)]=qa[(N Vf(i)]=0;Yo=1;k<=24;++k Vw rs=0,g=J2 j Ux i=1;i<=k;++i)g+=G/i;Yg<k;++i){rs+=g/k;g-=G/(Ja);Yr j<32&&(j+.5)<32*rs)fv[k][j++]=i;}}F Kh){fx(u,sh)W5){Vd=(sr(U4&Ws+((sr(U4 Vo<<19);}}}Xc fz=2,GAP=6,f2=3;Zp wd{Wc pk=4096;A jt=false,we=Zn long j9=J2 f3 H;ll cr=0,f4=0,f5=Wm nz=0,u2=0,top=0,uh=Wm p9(Ut)Vx yu(s.sy)-Vq*nz-Jo s.sn-u2*w.q8 Wg rt(Ut){X5(X3,N,f3);cr=Vq;f4=s.Gi;f5=s.Ei;we=!w.q8 Wg ru(Ut,long n Q!jt||n==j9)X;j9=n;V f=p9(s,w)S f>top)rt(s,w),top=f Wg g0(U1);Zw qz(Ut,long n,long t,RNG&r,W7 qd,V qw Q qw<.62||qw>=.958||!(t&pk))X;jt=Um;Qn(N)S jx&&Qn(4)<3)Qn(jx);nz=J6;u2=qd;j9=n;rt(s,w);top=p9(s,w);uh=-log(1.-r.cl())*2.4/z5 Jz mi(long t)Vx jt?1.46-.91*V((t&(pk-1))+128)/pk:1.;}}jk;Ui rw(Yc,Xu,K4){Zs r=Xw Y u=I((Zs(K(r))*N)Uo S I(r>>Km(r Qt Vk)*na)Qt];Xh(r&3)Jl&&jx)u=t1[((r Qt Vk)*jx)Qt]Y id=0,x=Ko,e=mh[u][(r>>35)&31]Y v=e Vk;if(I((r>>47)&7)<fz&&Ve>=4){id=((r>>56)*Ve)>>8;v=Ua[id]S v<0||Xv(x+1)==v){id=qj.y4(u,id,(r>>4)&255);v=Ua[id]S v<0)D}e=v Vy y=X2 S y==x||y==x+1)D A zb=x<y;A q7=((e Qt)&&((r>>40)&3))?A(e Vo:A(r>>42&1)Y ki=1+I(((r>>50 Vk)*GAP)>>14)S I((r>>43)&7)<f2)ki=q7?z4[v]:xp[u];{if(q7?(x+I(zb)<Va-8||x+I(zb)>Xr+8):(y-I(zb)<W4-8||y-I(zb)>Uw+8))D Xf!(e Qt)&&fz>I(r>>47&7)&&Ve>=4 P ct=id;ki=K5(q7){Yr y+ki<N&&qj.qp[U[y+ki-1]][ct]==U[y+ki])++ki Wf{Yr x>=ki&&qj.qp[U[x-ki]][ct]==U[x+1-ki])++ki;}}I z=q7?y+ki:x+1-ki;Yy=O=zb?R x+1,Wy,z)):y;I b=Uv=zb?(q7?y:x+1):
R x,L y+1,z))Y c=zb?L y,R N,z)):x+1;Xo=c-1;I i=a?J4-1]:N,j=U[b-1],k=U[c-1],sq=J4],sx=U[b],sz=c==N?N:U[c];K n1=qa[i*qf+sx],n2=qa[j*qf+sz],n3=qa[k*qf+sq];K o1=qa[i*qf+sq],o2=qa[j*qf+sx],o3=qa[k*qf+sz];ql={{J8},{sx,sz,sq},{J8},{sq,sx,sz},{n1,n2,n3},{o1,o2,o3},Um};K g=n1+n2+n3,h=o1+o2+o3;m.ma=I(g&Z4-I(h&Z4;m.mb=I(g Jq(h>>19);W1=(Yw[c]-Yw[b])*(Uf)-(Y4[c]-Y4[b])*(Ub);Ys}Xg wf[4096];Xc f6,f7;Ui fan(Yc,RNG&r,K4,W7 rx,V&xq){Zs a=Kp),b=Kp)Y u=I((Zs(K(a))*N)Uo S I(a>>Km(a Qt Vk)*na)Qt];Xh!(a&3)&&jx)u=t1[((a Qt Vk)*jx)Qt]Y i=Ko+1,e=mh[u][a>>35&31],v=e Vk;if(I(a>>46&7)<fz&&Ve>=4){v=Ua[(a>>56)*Ve>>8]S v<0)D e=v Vy j=X2 S i==j||i-1==j)D A q7=e Qt&&(a>>40&3)?A(e Vo:A(a>>42&1)S q7?Jb(v,i-(i>j))>8:Jb(u,j-(i<=j))>8)D I x=i==N?N:Xq],y=!j?N:U[j-1];ll q=Yw[j]-Yw[i],p=Y4[j]-Y4[i]J s0=q4*qg*p,s1=q4*qg*q;I ki=I(a>>43&7)<f2?(q7?z4[v]:xp[u]):1+I(((a>>50)*f7)>>14)Y mn=i<j?(q7?j+1:0):j+1,mx=i<j?(q7?N:i-1):i-K5(mn>mx)D Qk=q7?R mx,j+ki):L mn,i-ki);K l=qa[u*qf+v],hx=qa[u*qf+x],hy=qa[y*qf+v],h=hx+hy;Xe zj=Jc;V th=1/z5,qi=J2 t4=-1;A _pr=(a&15)==5;V _lo=-.00032-.00018*(10000*Y5)Z t=0;t<f6;t Uj w=k+(q7?t:-t)S w>mx||w<mn)w=q7?mn+t-1:mx-t+K5(w<mn||w>mx)Y0 I o=w?U[w-1]:N,d=w<N?U[w]:N;K jyd=qa[y*qf+d],jox=qa[o*qf+x],jod=qa[o*qf+d];K ge=l+jyd+jox,ph=h+jod;I dg=I(ge&Z4-I(ph&Z4,dr=I(ge Jq(ph>>19)J xl=wf[b&4095]*th;V z=rx+dg*zj-dr*2e-6-(Yw[w]-Yw[Jp*s0+(Y4[w]-Y4[Jp*s1+xl;if(z>qi){qi=Hd{v,d,x},Kf{x,v,d},{l,Q2};Y0}if(_pr&&z>_lo){_lo=Hd{v,d,x},Kf{x,v,d},{l,Q2};}b>>=12;Xf t4<0)D k=t4;O=R{J8});Xo=L{J8})-1;Uv=i+j+k-O-Xo-1;W1=(Yw[k]-Yw[Jp*p-(Y4[k]-Y4[Jp*q;Ys}Xc wg,u3;Qr lift(Yb,qb&w,V xl,X6 qd,RNG&r P Ym=Xn;A qu=b-a<c-b;if(R b-a,c-b)>4||c-a<3)D Zs ry[8]={};T&kn=qu?vs:v2;T yr=Yp v Ql*p=&kn[v1*v]Z z=0;z<v1;z++)ry[z]|=p[z];}Y l=qu?b:a,h=qu?c:b;Yo=qu?a:b;k<(qu?b:c);k++)yr(Y8)Y p H,t H,n=0,f=0;A f8=u3&&Qn(16)<u3;I kf=-1;F d=0;d<h-l;d Uj k=qu?l+d:h-d-1,x=Y8;A f9=ry[x>>6]>>(x&63)&1 S!f9&&f8&&k==kf){f9=Um;yr(x)Jn f9 Q n>=wg)D t[n++]=x;if(f8&&((qu?z4[x]:xp[x])>1))kf=k+(qu?1:-1)Wf p[a+f++]=x;Xf!n||!f)D if(qu){Qj(Qu+a,Qu+b,p+a+f);Qj(t,t+n,p+c-n)Wf{Q4(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Qj(Qu+b,Qu+c,p+a+n)Vy dg=0,de=0,zn=-w.zu(m),u=Xv(a-1),v=u;ll po=Yw[a],dc Ux i=a;i<=c;i Uj x=i==c?Xv(c):p[i],y=Xv(i);K j=sr(u,x),k=sr(v,y);dg+=I(j&Ws-I(k&Ws;de+=I(j Vo-I(k Vo;u=x;v=y;if(i==c)Y0 I d=Jb(x,i)S d>8)D zn+=d*w.xd[x];dc+=(po-Yw[Y2[x]])*jw[x];po+=sw[x]Jn Vq+dc>B||dg*X1-de*2e-6-qg*dc*q4+xl<=qd*zn)D Qj(p+a,p+c,Qu+a);s.zv(a,c-1);Vq+=dc;s.Gi+=dg;s.Ei+=de;s.k9();w.ke(s,m,zn);Ys}Xg ui[65536],cu,uj;Xc rz,cv;Qr bc(Yc,RNG&r,K4,W7 qd,V&xq P a=(jx&&Qn(4)Jl)?(Y2[t1[Qn(jx)]]+1)%N:Qn(N)Y xx=R N-a,Qn(16)<cv?z4[J4]]:1+Qn(rz))Y b=a+xx,x=J4]Wh[b-1],g1=0,g2=N-xx;F i=a;i<b;i Uj u=Xq];g1=L g1,W4-i+a);g2=R g2,Uw-i+a)Z v:zr[u]Uu X2<a)g1=L g1,X2+1)Z U3 Uu X2>=b)g2=R g2,X2-xx)Jn g1>g2)D I l=Xv(a-1),h=Xv(b);T q6=Ud){K z=sr(i,j)Qe I(z&Ws*Jc-I(z Vo*2.e-6;}J j2=J6*(Uf),cw=J6*(Ub)J c0=q6(l,x)+q6(y,h)-q6(l,h)-j2*Yw[a]+cw*Y4[a];Zl zq=Kp)Vk;V s6=cu/z5,ss=J2 q5=-1;V qi=c0+s6*uj*ui[Kp)Vk]-R 2.e-3,qd*8)Z k=g1;k<=g2+xx;k++Q(k>=a&&k<=b)||(k<a?k:k-xx)<g1||(k<a?k:k-xx)>g2 Xk i=Xv(k-1),j=Xv(k)J z=q6(i,x)+q6(y,j)-q6(i,j)-j2*Yw[k]+cw*Y4[k]J nx=ui[(zq+k)Vk]*s6;if(z+nx>qi)qi=z+nx,q5=k,ss=nx;Xf q5<0)D O=R a,q5);Xo=L b,q5)-1;Uv=q5<a?a:b;x9(Xl;xq=L 0.,ss);Ys}Xc g3,n5 H[12],nr H;Yx zz(){F Zy v Uj n=Wm jg[12]Jx{if(qs[U6<-1e6 V3 x
=qs[U6-j2*vt[u]Y t=R 11,n)S n==12&&x<=jg[11])Zh Yr t&&x>jg[t-1])jg[t]=jg[t-1],n5[v][t]=n5[v][t-1],t--;jg[t]=x;n5[v][t]=u;n=R 12,n+1);}nr[v]=n;}}Xc mj;Xg u4,vc,wh;Xg u5,bd,be,jc;C array<ll,3>bf[24];Xc z9;Xc n6,kt;Xg tb;Zp DeadTab{Wc M=8191;Zp r3{K k;I t;}nd[M+1];C K zi(I V7)K0 K((x<<9)|y)+1u;}Xc h(Wl(32-13))Wg Wd{memset(nd,J7 nd)Vy get(I V7)E{K k=zi(Qg;Jy&s=nd[h(k)]Qe s.k==k?s.t:0 Wg set(I V7,I t){K k=zi(Qg;nd[h(k)]={k,t};}}vv;Xc cx,bg;Z8 Zw n7(U1,E K4,I zd Q w.z6){z8(Xl;X Vy*Hg(t,p,Yt*x)Us,Jr;Ul(p+y,Kl+y,p,Yt*x);Ul(p,t,Yt*y)Vy gz=w.q8;w.q8+=zd;I qz=gz?Qo[O]:0;ll o=Yw[O],r=Y4[O]Z k=O;k<=Xo;k Uj v=Y8;T&z=m0[v];X2=k;Yw[Vz=o+=z.o;Y4[Vz=r+=z.p;I l=w.gv[k]=z.e-k,h=w.gw[k]=k-z.l,b=w.qs[k]=z.w;w.sx[k]=b*Wy,L l,h));Qo[Vz=qz+=w.sx[k]Jn w.q8 Q!gz)fill(Qo+1,Qo+O+1,0)S!gz)fill(Qo+Xo+2,Qo+N+1,qz);Xh zd)Yo=Xo+2;k<=N;k++)Qo[k]+=zd;}Ur);}Zp uk{Y3 z2 H[16]Y ja=0;A ji=Zn Zw jd(){Vt Xt(z2[u],16,-1)Jx F t=0;t<Ve;t Uj v=Ua[t]S v>=0)z2[v][t]=u;}}Zp g4{I J8;}Y r4(Yc,I g,g4*vn,I t5 Q!ji||Ve<4)X 0;Xm u=Jh,v=U[g]Y m=0,l=0,r=0,ph[4],yq[4],t=ja;T g5=Ud,Qk Q i<j?(k<i||k>j):(k>j&&k<i))vn[m++]={J8};}S++ja>=Ve)ja=0;T yr=Ud,I t P a=Jd,b=U[j]Y h=i-1,k=j+1;h=Wy,i-xp[a]),k=R N,j+z4[b]);g5(J8);g5(i,j,h);};Yh n8=2;F z=0;z<Ve;z++){t=(t+1==Ve?0:t+1)Y a=z2[v][t],b=Ua[t]S a==u||b==v Xk i=a==-1?-1:Y2[a]+1,j=b==-1?-1:Y2[b]S i==-1&&j==-1)Zh A p=l<n8&&a!=-1&&i!=g+1,q=r<n8&&b!=-1&&j+1!=g;F x=0;x<l;x++Uu ph[x]==a)p=Zn F x=0;x<r;x++Uu yq[x]==b)q=false S(p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)g5(g,j,i)S p){ph[l++]=a;yr(i,g,t)Jn q){yq[r++]=b;yr(g,j,t)Jn l>=n8&&r>=n8)Y0}X m;}}xa;Zp Tide{I at=2048,n9[32768]Y jd(ll c,ll g,ll e)E{Zs t=c*Jk+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;X t>>49;}A cy(Ya,V ku)Vx at-n9[jd(Vq+W1,s.Gi+m.ma,s.Ei+m.mb)]<=32 Wg vd(Yc){n9[jd(Vq,s.Gi,s.Ei)]=++at;}}t6;Xc cz[24][3],ul[24][3];Zp Relief{V zf=0,bh=0,zt,jl,vk,kb=0;Zw xz(){zf=0;zk=0 Wg ke(Yc,V qw){zt=X1;jl=Xy J ka H;T bj=Yp u,Un){Zl e=Vd;X vt[u]+va[v]-(e&Z4*zt+(e Z3;};Yf<We;k++)ka[k]=bj(Y8,U[Vz)Y x=We-L 1,N/32);V1(ka,ka+x,ka+We)J h=ka[x]+.035*jl S!kb)kb=h;Yl kb+=.22*(h-kb);bh=L.03*jl,kb);zf=.79;zf*=Xb.958-qw,0.,.16)*6.25;vk=.70*jl;Vt Yq{V0 r=V0(zf*Xb bj(U4-bh,0.,vk));Xz*zt-(e Z3)+r;}zk=Y5;x2=zt;Yg<=N;i++)FV[(i Vf(N)]=FV[(N Vf(i)]=0.f;}inline V0 ne(I u,Un)E{if(Qa)X 0.f;I pc=u*qf+v;Zl e=qa[pc]Qe FV[pc]-V0((Qi td(I V7,I z,I sq,I B,I sz)Vx ne(x,B)+ne(y,sz)+ne(z,sq)-ne(x,sq)-ne(y,B)-ne(z,sz);}inline V0 u6(I u,Un,K e)E{if(Qa)X 0.f;X FV[u*qf+v]-V0((Qi yr(Ya)E{if(!zf||V5)X 0.;if(J5)K0(u6(J9+u6(Ka+u6(Kb)-(u6(Hi)+u6(Hj)+u6(Hk));}Yd=Xo;X td(a?J4-1]:N,U[b-1],U[c],J4],U[b],c+1<N?U[c+1]:N);}}zh;Zp c2{Zp Way{Xp a,b;J3 r3{K zi;Way w9[2];};Wc RM=32767;r3 nd[RM+1];C K mk Yj{X K((a<<9)|b)+1u;}Xc pc(Wl(32-15));}Zp te{Xp i,j,x,y;};te vd(Ya,I g P l=O,c=Uv,h=Xn;I zu=g==l?h:g==c?l:c,um=g==l?c:g==c?h:l;Yy=Jh,b=U[g],x=Xv(zu-1),y=Xv(um)Qe{(Xp)a,(Xp)b,(Xp)x,(Xp)y}Wg bl(te u Q zw)Vg(u.i,u.j),Vg(u.x,u.y);K zi=mk(u.i,u.j);T&h=nd[pc(zi)]S h.zi!=zi){h.zi=zi;Ji=h.w9[1]={0,0};}Xp ux=Xp(u.x+2),uy=Xp(u.y+2)S Ji.a!=ux||Ji.b!=uy){h.w9[1]=Ji;Ji={ux,uy};}}I ca(Yc,I g,uk::g4*t5,I tc P a=Jh,b=U[g]S zw)Vg(Uc;K zi=mk(Uc;Jy&h=nd[pc(zi)]S ni||h.zi!=zi)X tc;Q8=0;v<2;v++Ql q=h.w9[v]S!q.a)Y0 I x=q.a-2,y=q.b-2;if(zw)Vg(Qg Y i=x<0?0:Y2[x]+1,j=y<0?N:Y2[y]S i==g||j==g)Zh T yr=Yp p,I q,Qk Q p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)X;if(p<q?
(p<k&&k<q):(k<=q||k>=p))X;if(k==q||k==p)X;t5[tc++]={p,q,k};}S j<N)yr(g,j,i);Xh i>0)yr(i,g,j);K1 tc;}}pl;Zp Memo{Zp Cell{Zl zi;I r5;V0 wi;}r6[65536];Zl p9(Ya){Zl x=U[O]*509+U[Uv]Wh[Xo]*509+U[Uv-1];Zl z=(Xv(O-1)+1)*509+Xv(Xn)+1;X x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}r7;Zp e6{I r H,l H;Zw zv(Yc Vw b H,d H;Xt(b,N,-1e20);Xt(d,N,-1e20);T kj=Yp u,Un Q Qa)X 0.;Zl h=Vd;X(h&Z4*X1-(h Z3-vt[u]-va[v];}Z Z5{I p=i?Jd:N,u=Xq];r[u]=u;if(i==0)l[u]=u;Yo=i+2;k<=R N,i+(gg>=2?10:6));k Uj v=U[K9,q=k==N?N:Y8 J zi=kj(p,q)-.83*kj(p,u)-.83*kj(v,q)-.045*jc*(k-i)S zi>b[u])r[u]=v,b[u]=zi;if(zi>d[v])l[v]=u,d[v]=zi;}}}}pn;Zp r8{V zb H,qu H;V get(I V7 Q zw)Vg(Qg Qe(zb[x]+qu[y])*.38*jc Wg bm(I V7,X6 ml,A did,A n9 Q zw)Vg(Qg J zn=(n9?.17:did?.038:-.16)-Xb((ml+qg)/jc)*.47,-.10,.17)J bn=Xb zn,-.7,.45)-(zb[x]+qu[y]);zb[x]+=.085*bn;qu[y]+=.085*bn;}}r9;Xc vw,g6=0;Wc ha=5;Qr ve(U1,E K4,V wi,X6 qd,I zs Q zs==z9)vw=2,g6=0;Zl jd=r7.p9(Xl;T&bo=r7.r6[jd>>nh];V0 g7=wi;if(bo.r5&&bo.zi==jd&&t6.at-bo.r5<4800&&wi<=bo.wi+.024*jc)D I ph=w.zu(m);bf[zs]={Vq,s.Gi,s.Ei};T no=[]Vv{D}Y v=w.zn(s,m,ph,no)S v==w.zo)D++g6;n7(s,w,m,v);wi-=v*qd;I g8[3]={O,O+Xn-Uv,Xn}Y g=-1;V tf=1e5;T tg=Yp k Q k<=0||k>=N)X;I x=U[K9,y=Y8;K e=qa[(x Vf(y)]J z=(e&Z4*X1-Jo((e>>19)*.001)-vt[x]-va[y]S z<tf)g=k,tf=z;}Z t=0;t<3;t Uj k=g8[t];tg(k);cz[zs][t]=Xv(k-1);ul[zs][t]=Xv(k);}Yo=zs+1;k<=z9;k++)Xi<3;j Uj x=cz[k][j]S x>=0&&Xv(Y2[x]+1)==ul[k][j])tg(Y2[x]+1)Jn g>0 P u=Jh,v=U[g]Y vk=R uf[u],bg)Y n=R g3,nr[v])J qi=zs?-vc:0.,mo=Wm un=zs?-vc-bd*jc:0.;V u7=zs?be*jc:0.;V t7=zs?R u7,-u5*tf):0.;T ti=[&](A cb,A all Q zs>0)r9.bm(u,v,t7,wi,cb,all);};q3 u8,pr;I hb=N,hc=N;E A u9=zs&&vw>Wm Y9=qi,mp=0.;I kv=vk+n;I g9=kv?cx:J2 z0=0,xx=1;I a0=Jh,b0=U[g];K ph=qa[a0*qf+b0];Xe c3=J6,ya=3e-8+300.*fabs(Y5-zk);uk::g4 xo[64]Y tc=xa.r4(s,g,xo,ha);tc=pl.ca(s,g,xo,tc)Z t=-tc;t<g9;t+=t<0?1:2 P z=vk==n?(z0>>1)+((z0&1)?vk:0):z0;I i=g,j=g;if(z<vk)j=Y2[t0[u*24+z]Vk];Yl i=Y2[n5[v][z-vk]]+1;I ki=xx S++z0==kv)z0=0,++xx;if(t<0)i=xo[~t].i,j=xo[~t].j,z0=0,xx=K5(i==j||i==j+1)Zh Yy=R i,j),b=L i,j)Y xi=i==g?a0:Jd,yi=i==g?b0:i==N?N:Xq],xj=j==g?a0:j?U[j-1]:N,yj=j==g?b0:U[j];V0 ea=FV[xi*qf+yj]-FV[a0*qf+b0]-(i==g?FV[xj*qf+yj]:FV[xi*qf+yi]);E V0*hd=FV+xj*qf;E K*he=qa+xj*qf;ll po=Yw[i],pp=Y4[i],O2=Yw[j]-po,P2=Y4[j]-pp;I k0=i>j?L a+1,b-ki):Wy,a-ki),k1=i>j?R b-1,a+ki):R N,b+ki)Z q7=0;q7<(t<0?1:2);q7 Uj k=t<0?xo[~t].k:q7?k1:k0;if(t>=0&&(ki==2||(gg==3&&ki==1))P ja=q7?Y2[pn.r[yj]]+1:Y2[pn.l[xi]]Y xx=q7?ja-j:i-ja;I lmax=gg?40:14;if(xx>1&&xx<=lmax&&(i<j||(j<ja&&ja<i)))k=ja;Xf k==a||k==b)Zh q3 h;I s7=h.a=R a,k),sx=L b,k),sz=h.b=a+b+k-s7-sx;h.c=sx-K5(s7==O&&sx-1==Xo&&sz==g8[1]Ww!w.z6&&(w.gw[s7]+sx-sz>8||w.gv[sz]+sz-s7>8||w.gw[sz-1]+sx-sz>8||w.gv[sx-1]+sz-s7>8))Zh h.dC=(Yw[k]-po)*P2-(Y4[k]-pp)*O2;if(h.dC>0&&Vq+h.dC>B Xk xk=k?U[K9:N,yk=k<N?Y8:N;Xm tj=xk*qf;V wz=wi+V(ea+hd[yk]+FV[tj+yi]-FV[tj+yk])-h.dC*c3;I d=w.zu(h)S wz+qd*d+ya<=un Xk p=w.zn(s,h,d,Yp z)K0 wz+ya<=qd*z+un;}Qf p==w.zo||wz+ya<=qd*p+un)Zh K one=qa[(xi Vf(yj)],two=ph+(i==g?qa[(xj Vf(yj)]:qa[(xi Vf(yi)]);K sq=one+he[yk]+qa[tj+yi],s2=two+qa[tj+yk];h.ma=I(sq&Z4-I(s2&Z4;h.mb=I(sq Jq(s2>>19)J bp=zh.zf?zh.td(xi,xj,xk,yi,yj,yk):0.;V kj=wi+kd(s,h,1,qg)+bp;V ku=kj-qd*p;if(ku<=un)Zh array<ll,3>zi{Vq+h.dC,s.Gi+h.ma,s.Ei+h.mb}Y ix=zs;Yr ix<=z9&&bf[ix]!=zi)ix++S ix<=z9 Ww ku>0 Q t6.cy(s,h,ku)||!qt(s,h))Zh ti(Um,Um);pl.bl(pl.vd(s,h
,g));n7(s,w,h,p);Ys}{T bq=Yp V7 Kt;V q=Wk;K e=qa[(x Vf(y)]Qe q-(e&Z4*X1+Jo((e>>19)*.001);}J wa=bq(xi,yj),wb=bq(xj,yk),wc=bq(xk,yi)J t5=L{Jj)J kw=u5*t5;if(w1 Vw med=wa+wb+wc-t5-R{Jj Qf zh.zf){wa-=zh.ne(xi,yj);wb-=zh.ne(xj,yk);wc-=zh.ne(xk,yi)Jz jy=L{Jj),br=wa+wb+wc-jy-R{Jj)J bt=c3*h.dC;V zr=L_T1?(-.03*t5+.052*med+.586*jy-.175*br-.043*qd*p-.014*bt+.039*bp):(.118*t5+.043*med+.344*jy-.175*br-.009*bt+.019*bp)J wj=zr+0.078*jc;kw=(w1==2)?(0.5*kw+0.5*wj):wj;Xf zs P x=xi,y=yj;if(bq(Qg<t5)x=xj,y=yk;if(bq(Qg<t5)x=xk,y=yi;if(x!=N&&y!=N)kw+=r9.get(Qg;}ku+=R u7,kw)S ku<=(u9?Y9:qi)Xk x=U[s7]Wh[sx-1]S n6-vv.get(Qg<kt)ku-=(w1==1?.18:tb)*jc;if(ku<=(u9?Y9:qi)||!qt(s,h)Ww ku>qi Q u9)pr=u8,Y9=qi,mp=mo;qi=ku;u8=h;mo=kj;hb=x;hc=y;}Xh h.a!=u8.a||h.b!=u8.b||h.c!=u8.c){pr=h;Y9=ku;mp=kj;}un=L un,(u9?Y9:qi)-u7);}}}ti(u8.b,false)S u8.b){c2::te w9=pl.vd(s,u8,g)S ve(s,w,u8,mo,Kx;Ys}vv.set(hb,hc,n6)S pr.b&&vw>0){--vw;c2::te w9=pl.vd(s,pr,g)S ve(s,w,pr,mp,Kx;Ys}}}}q3 cc;cc.a=O;cc.c=Xo;cc.b=g8[1];cc.dC=-W1;cc.ma=-m.ma;cc.mb=-m.mb;n7(s,w,cc,-v);bo={jd,t6.at,g7};D}Zp bv{I j9=0,n H,za H;Zw ke(Yc){++j9 Ue P u=Y8,v=Xv(k+1)S n[u]&&za[u]==v)n[u]++;Yl n[u]=1,za[u]=v;}}V zf Yj Vx n[a]&&za[a]==b?Kn V(n[a])/L j9,1)):0.;}}xr;Zp tk{using fd=Zs;Wc M=3841,s5=8192,s9=12288,s4=4096;Zp Arc{Xp v,kf;J3 c4{I bw,qp;V hf;J3 Set{fd zi;I bx;ll xv;fd sig;J3 Map{Set je[M+1]Y qm=J2 kn[s5]={};Y3 V2[4][s4],qp[4][M+1];Zw xz(){qm=0;memset(kn,J7(kn));memset(V2,J7 V2)Vy ja(fd x){Zl g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yr kn[g]&&je[kn[g]].zi!=x)g=(g+1)&(s5-1)Qe g Vy yr(fd x,fd sig=0 P&i=kn[ja(x)]S!i){i=++qm;je[i]={x,-1,0,sig}Z Qy<4;b++Ql&w=V2[b][(sig>>(b*12))&(s4-1)];qp[b][i]=w;w=i;}K1 i;}}bz[2];c4 hg[2][s9];Arc b3 H[s9];Y3 p[M]H;fd zi[512],j7[M],tag H,vl[M]Y n=J2 Q5=3840;V qz=0.283,qp=qz;tk(){RNG r(93979)Z z=0;z<512;z++){zi[z]=(Kp)&~511ull)|z;if(z<505)tag[z]=Kp)&~(fd(s4-1)<<((z&3)*12));}}Zw gu(Yc,V qw Q qw<qp||n>=Q5||n>=M-1)X;X5(X3,N,p[n++]);qp+=(.985-qz)/Q5 Wg wk(Z0,V kx,I xf=0,V qg=1.){X5(X3,N,p[n])Y r=n+1-xf;Xt(j7,r,0);Xt(vl,r,0);Map*x=bz,*y=bz+1;c4*u=hg[0],*v=hg[1];x->xz();x->je[x->yr(0)].bx=0;u[0]={N,-1,0}J zt=Jc;V qi=Vs;I end=-1,pc=-1;V xq=0;T w=[&]Yj{K h=qa[(a Vf(b)]Qe(h&Z4*zt-(h Z3;}Y by[M]S yt>0)kx=R kx,Zo+yt*Wx)Ue Q!(k&3)K2>kx)Y0 y->xz()Z j=0;j<r;j Uj v=p[j+xf][k];j7[j]^=zi[v];vl[j]^=tag[v];by[j]=y->yr(j7[j],vl[j])Vy q=J2 ct=Y8,j3=k?U[K9:N;xq+=w(j3,ct)-Yw[k]*jw[ct]*q4*qg;F h=1;h<=x->qm;h++){Set&x0=x->je[h]S x0.bx<0)Zh F Qy<4;b++)F t=y->V2[b][(x0.sig>>(12*b))&(s4-1)];t;t=y->qp[b][t]){fd zd=x0.zi^y->je[t].zi;I z=zd&511 S(z&3)!=b||z>=N||zd!=zi[z]||lo[z]>k||hi[z]<k V3 kj=-1e30;I arg Ux i=x0.bx;i>=0;i=u[i].qp Vw f=u[i].hf+w(u[i].bw,z)S f>kj)kj=f,arg=i;}kj-=x0.xv*jw[z]*q4*qg;Set&to=y->je[t];to.xv=x0.xv+sw[z]S q>=s9)Zh b3[k][q]={(Xp)z,(Xp)arg};v[q]={z,to.bx,kj};to.bx=q;if(t==by[r-1]P za=k+1<N?U[Vz:N;V f=kj-xq+w(z,za)-w(ct,za)S f>qi)qi=f,end=k,pc=q;}++q;}Xf!q)Y0 Vg(U4;Vg(Qg;Xf end<0)X;T mq=U;Yo=end;k>=0;k--Ql a=b3[k][pc];pc=a.kf;mq[k]=a.v;Xf qv(mq)&&w3(mq)>s.s8()+Vs Q zx(mq)<=B)s.xz(mq),Vj Xh ys==2||ys==3 Vw np=qg==1.?1.25:qg==1.25?1.5:qg==1.5?2.0:qg==2.0?3.0:0.;if(np K2<kx)wk(s,kx,xf,np);}Xh qg<2.5 K2<kx)wk(s,kx,xf,qg==1.?1.5:2.5);}}};C tk vo;Zw wd::g0(U1 Q!jt)X;jt=Zn if(ng&&we&&Wn<vo.M-1&&Wn<vo.Q5)X5(f3,N,vo.p[Wn++]Qf top<=p9(s,w)+uh)X;X5(f3,N,X3);s.zv(0,We);Vq=cr;s.Gi=f4;s.Ei=f5;s.k9(Qf!w.z6){w.xz(s)Z Z5 Qo[Ja]=Qo[i]+w.sx[i];w.q8=Qo
[N]Jn!w.q8)Vj}Zp Flow{Y3 kf H={},pj H={}Y tl=Wm wl=1.;Zw yb(Yc,V zl P dif=0,hh=0 Ue P u=Y8,v=k==We?N:U[Vz;dif+=v!=kf[u];hh+=R 12,abs(pj[u]-k));pj[u]=k;kf[u]=v;Xf++tl==1)X;V z=dif+.03*N;V b4=Xb hh/(9.*z)-(1.23-.46*zl),-.55,.55);wl=exp(0.5625*b4);}}uv;Zp hj{I t8=1,eb=12,hk=5;I hl=2048,bias=5;V mi=.35,qz=.28;Zp b5{ll qr;V zi;I cn,ku,bj,zd;J3 List{b5 a[16]Y n,ec;Zw put(b5 q P j=n++;Yr j&&a[j-1].zi<q.zi)a[j]=a[j-1],--j;a[j]=q;}J3 ed{q3 m;I mid=0,zd=Wm q6=0,zi=0;};Xg ee(V amp,Zl y5,I u,V8 amp*ui[((y5^Zl(u*509+v))*0x9e3779b9u)Qt];}A ef(Ut,I h,X6 qd,V xl,V cd,Zl y5,ed&mq){List zb[41],qu[41]Y tn[2]={};Xe zt=Jc;E A c5=k6+s.sy>=1.;Xm f=U[h-1],t=U[h];Zl kb=qa[(f Vf(t)]Z q7=0;q7<2;q7 Uj n=q7?N-h:h;T eg=q7?qu:zb;F j4=0;j4<=R n-1,eb);j4 Uj i=q7?h+j4:h-j4;I u=q7?Xq]:Jd S Jb(u,h-1+q7)>8||(!j4&&t8==2))Zh T&q=eg[tn[q7]];q.n=0;q.ec=u S!j4)q.put({0,0,h,0,0,0});Yl F xx=1;xx<=R n-j4,hk);xx Uj c=q7?i+xx:i-xx;q3 m;O=q7?h:c;Uv=i;Xo=(q7?c:h)-1 S!qt(Xl)Y0 I zd=w.zn(s,m,w.zu(m),[]Vv{D}Qf zd==w.zo Xk p=c?U[c-1]:N,d=c<N?U[c]:N;Zl ph=qa[(p Vf(d)]+qa[(Jd Vf(Xq])];Zl jj=q7?qa[(p Vf(t)]+qa[(Jd Vf(d)]:qa[(p Vf(Xq])]+qa[(f Vf(d)]Y g=I(jj&Z4-I(ph&Z4,r=I(jj Jq(ph>>19);ll c6=(Yw[Xn]-Yw[Jp*(Y4[i]-Y4[O])-(Y4[Xn]-Y4[Jp*(Yw[i]-Yw[O]);q.put({c6,g*zt-r*.000002-c6*J6-zd*qd,c,g,r,zd})Jn q.n)++tn[q7];}}Yz<tn[0];a++)F Qy<tn[1];b++Ql&x=zb[a];T&y=qu[b]Y u=x.ec,v=y.ec S(u==f&&v==t)||(t8==3&&u!=f&&v!=t))Zh Zl e=Vd Y g=I(e&Z4-I(kb&Z4,r=I(e Jq(kb>>19)J vf=g*zt-r*.000002+xl;V wm=ee(cd,y5,U4 J ps=Qh;Yg<x.n;i++Ql&l=x.a[i]S c5&&l.zi+y.a[0].zi<ps)Y0 Xi<y.n;j++Ql&z=y.a[j]S c5&&l.zi+z.zi<ps)Y0 q3 m;O=l.cn;Xo=z.cn-1;Uv=Ko+1;m.j=X2;m.ma=g+l.ku+z.ku;m.mb=r+l.bj+z.bj;W1=l.qr+z.qr;I zd=l.zd+z.zd;V d=Ke,qg)-qd*zd;if(d+xl<=0 V3 q8=d+xl+wm;if(q8>mq.zi)mq={m,h,zd,d,q8},ps=Qh;}}K1 mq.mid!=0;}Yx b6(U1,E ed&mq Ql&m=mq.m;I h=mq.mid;T b=Qu S Uv<h)rotate(b+O,b+Uv,b+h)S m.j>h)rotate(b+h,b+m.j,b+Xn);Js Ur);w.ke(s,m,mq.zd);}A hm(U1,RNG&r,W7 qd P h=1+Qn(We)S jx&&Qn(8)<bias)h=R We,Y2[t1[Qn(jx)]]+1);ed a;Zl y5=Kp Qf!ef(s,w,h,Qx,wf[y5&4095]/z5,mi/z5,y5,a))D b6(s,w,a)S!w.q8)Vj Ys}};Yx j5(Yc){Yz<N;++a){m8[a]=-1e9;F c:q9[a])m8[a]=L m8[a],sv(a,c)*Y5 Vi(a,c)-pd*va[c]);}}Yx eh(U1,Zl qe){zw=!zw;vv.Wd;Vg(sw,jw);Vg(zr,xs);Vg(v2,vs);Vg(xm,xn);Vg(vq,vr);Q4(yw Zx,yw Vp)Z Z5{I l=lo[i];lo[i]=We-hi[i];hi[i]=We-l;m0[i]He,Y3(w.xd[Jp};Vg(vt[i],va[i])Z j=0;j<i;j++){Vg(SR[i*N+j],SR[j*N+Jp;Vg(cq[Wi,cq[j][Jp;Vg(qs[Wi,qs[j][Jp;}}F t=0;t<Ve;t Uj a H;Xt(a,N,-1)Jx{Un=Ua[t]S v>=0)a[v]=u;}Vt Ua[t]=a[u];}qj.ug();T hn=[&](qc&x){Q4(x.p Zx,x.p Vp);x.zv(0,We);};Vg(z4,xp)S xr.j9){bv fo{};fo.j9=xr.j9;Xt(fo.za,N,-1)Vn<N;a Uj b=xr.za[a]S b>=0)fo.za[b]=a,fo.n[b]=xr.n[a];}xr=fo;Xf uv.tl P ph H;Xt(ph,N,N)Vn<N;a++){ph[uv.kf[a]]=a;uv.pj[a]=We-uv.pj[a];}X5(ph,N,uv.kf);}hn(s);hn(xt);w.xz(s)Ue)Qo[Vz=Qo[k]+w.sx[k];Yg<Wn;i++)Q4(vo.p[i],vo.p[i]+N)Y c7 H,c8 H;Vt{Yy=W4,b=Uw Z v:zr[u])a=L a,X2+1)Z U3)b=R b,X2-1);c7[u]=a;c8[u]=b;}Xe td=.47,dis=.65,qr=.72;Vt Yq if(qs[U6>-100. P i=Ko,j=X2;T tp=Yp a,Qk,I d P q5=k-(d<k)J u2=V((Yw[k]-Yw[d])*jw[a]-(Y4[k]-Y4[d])*sw[a])*q4;I ki=Wy,L c7[a]-q5,q5-c8[a]))Qe qr*Xb u2,-.4*jc,2.*jc)+dis*jc*Kn.24*ki);}J rr=R tp(u,j,i),tp(v,Ja,j));qs[U6=sv(U4*Y5-Jo rv(U4-.075*cq[U6-td*(rr+jc*.55*abs(i-j)/N);}kr(Hl);j5(s);pe(s);}Zp Drift{Xp lag[32]H;I at=Wm b7=-1;V yb(Yc,I n,V ce,I kk,V pt,V j2 P uo=0,jd=at++%n;F Z5{I u=Xq],v=Xv(Ja);uo+=lag[jd
][u]!=v;lag[jd][u]=v;Xf at<=n)X 1.;V up=(uo+.05*N)/(kk+.05*N)J ct=(N*(1.-exp(-pt*8192*n*.46/N))+.05*N)/(ce+.05*N)J rel=Xb up/ct,.35,2.5)S b7<0)b7=rel;b7+=.17*(rel-b7)Qe pow(b7,j2);}}b8;Zp Purse{V c H,p H,ho H,bb H;Zw jj(){X5(vt,N,ho);X5(va,N,bb);X5(vt,N,c);X5(va,N,p)Wg b9(){X5(ho,N,vt);X5(bb,N,va)Wg ej(Yc Vw u1=.05;V y9=.92;V hp=.1;F i=1;i<N;i Uj u=Jd,v=Xq];Zl q=Vd J ek=(q&Z4*X1-(q Z3;V err=ek-c[u]-p[v]J d=u1*Xb err,-jc,jc)J r=.5;c[u]+=r*d+hp*u1*(ho[u]-c[u]);p[v]+=(1.-r)*d+hp*u1*(bb[v]-p[v])Jz y Ux Z5{vt[i]=ho[i]+y9*(c[i]-ho[Jp+y*.5;va[i]=bb[i]+y9*(p[i]-bb[Jp+y*.5;}}}pw;Zp Filter{V py=-0.9926,suc=.2,ld=.5;Zw bm(A ok,I ny){suc+=Jo(ok-suc);ld+=Jo(R 6,ny)-ld);}A mr(Ya,V hq,V xl,V qw,W7 wn,A paid,E qb&w,V qd Q hq+xl<wn-1.78*jc)D Xe t9=_INV_SCAL,sl=X1;T ka=Ud Q i<0||j==N)X 0.;I x=Xq]Wh[j];Zl q=qa[x*qf+y]Qe(Wk-Ky};T jm=Yp V7,K q Kt;X(Wk-Ky}J d0,d1,d2,p0,p1,p2;if(J5){d0=jm(J9;d1=jm(Ka;d2=jm(Kb;p0=jm(Hi);p1=jm(Hj);p2=jm(Hk)Wf{Yd=Xn;d0=ka(a-1,b);d1=ka(b-1,c);d2=ka(c-1,a);p0=ka(a-1,a);p1=ka(b-1,b);p2=ka(c-1,c)Jz h=L{d0,d1,d2}),g=d0+d1+d2-h-R{d0,d1,d2})J q=(hq+xl)*t9;V zi=(0.37025)*(1.)+(0.1487)*(qw)+(1.2146)*(t9/z5)+(0.09235)*(Kn xl*t9))+(0.4611)*(R 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xb W1*J6*t9,-1.,1.))+(-0.46725)*Q7(qw>=u4));zi+=(1.4348)*(L{p0,p1,p2}));zi-=(0.273175)+.9926;if(nk Vw pz=h;if(zh.zf Q J5)pz=L{d0-zh.u6(J9*t9,d1-zh.u6(Ka*t9,d2-zh.u6(Kb*t9});Yl{Yd=Xn;T bk=Ud)K0(i<0||j>=N)?0.:zh.ne(Xq],U[j])*t9;};pz=L{d0-bk(a-1,b),d1-bk(b-1,c),d2-bk(c-1,a)});}}V tip=zh.yr(Xl*t9;V hr=q-.55*wn*t9-.41*h-.215*g+.295*L{p0,p1,p2})+1.255*pz+.14*W1*J6*t9+.28*tip+.131*(Xn-O<=4)+.071*(Uv-O==1||Xn-Uv==1)-.09*(n6-vv.get(U[O],U[Xo])<kt);zi+=0.33*(hr-.95-zi);}A db=zi>=py;py=Xb py+.0022*(db-(.72*(.45+qw))*Xb.52+1.9*suc-.06*ld,.32,1.25)*paid),-6.,2.)Qe db;}}tq;Yx el(Z0,Xu,Qs,V mi=G,V mu0=Ju Q mi>.5&&N>=50)kc(Wa);pw.jj();zh.xz()J p3=.12;Xe ht=0.11,dd=1,df=0.982,CH=0.059,fade=gi;Xm t8=1;Xe em=1.82,fa=.35,pEnd=0.747;Xe cb=0.874,t4=1.4,rho=.27,k8=.05;V b7=-1;I en H;F Z5 en[Xq]]=Xv(Ja)Y yd=8;Xm hu=256;cu=1.18;uj=1;rz=7;cv=5;if(N>=50)for(V&d:ui Vw u=(Xj(1048576)+.5)/1048576.;d=-log(-log(u));}u5=.82;bd=.34;be=.7;jc=Xy;_INV_SCAL=G/jc;mj=12;wh=1.63;cx=my==1?36:my==2?24:30;bg=my==1?6:my==2?4:5;u4=.039;Xe eo=0.76,hv=1,cf=1.5;Xm fp=8;tb=.30;kt=3;Xe hw=2.52;g3=bg;if(g3&&N>=50)zz()J zl=0;Xe ramp=hw*1.875,c9=.018;Xm hz=7;wg=4;u3=6;f6=4;f7=GAP;Yg<4096;i++)wf[i]=-log((i+.5)/4096.);rh=13;uw=4;fz=2;GAP=6;f2=6;ri=1.5;j3=.06;rm=.05;E A dh=N>=20,q0=mi>0.5;if(q0){Ve=qj.ja=0;Xt(z4,N,1);Xt(xp,N,1)Jz zj=Wx+38.0*R 0.01,Y5)J T0=dh?zj*(q0?E_T0:0.135):mi*pf(Qm,1)J Tend=dh?zj*gh:T0*1e-4;V z5=G/T0,adj=Ju;long za=Wm qz=Zo,ep=G/L 1e-9,qh-qz);Vj long zy=0,q1=0;qb jf;qc h0;V jy=-Z7 Y h1=0 Zj Jy&kn:xs)h1+=I(kn Z1);E Zl qe=N<50?0u:(4*h1<N?(e8?e8:6):13);Xm fq=15-t8;if(qe)fy(qe);A vp=W2&&Vq<=B;if(vp){{Uq}Xt(jf.xd,N,4);jf.xz(s);jf.z6=Um;Vt if(W4||Uw!=We)jf.z6=Zn}V ye=G;I z3=0;Xe m6=(W2)?ks(s):Ju;V qd=Ju,qg=G;T ky=[&](){jk.g0(s,jf);vp=false S!W3)X;T p=x6(U)S qv(p)&&zx(p)<=B)s.xz(p);Yl s=xt;W3=0;Vj}Y yf=0,mid0=0,h2=Wm uq=.625;V tr=ra==1?2.0:.385;Q6 sens=.92,dj=1.1,dk=.28;Yh tau=15;C hj cg;RNG dl(q2.s^0xabb195c18ULL)Zj;;q1++Q jk.jt)jk.ru(s,jf,zy)S(q1&255)Jl Q!(q1&(jk.pk-1)))jk.g0(s,jf)J t=Zo;n6=1+kt+I(q1>>10)Q1*ep;zl=qw;mj=qw<.44?12:12;yd=qw<.42?10:11;fz=3+(qw<.45?-1:1)*K5(vp&&qw>=tr&&qw<.956&&!(q1&16383
)){zk=0;tr+=.25;p3=qw;pw.b9();eh(s,jf,qe);xa.jd();pw.jj();jy=-1e20;T dm=[](T kn P kf H;Xt(kf,N,-1)Z Z5 if(kn[i]>=0)kf[kn[i]]=i;X5(kf,N,kn);};dm(en);Yf<R tau,b8.at);k++)dm(b8.lag[k])Jn vp&&(!zk||fabs(Y5-zk)>0.005*zk)&&qw<.12){Uq Xf vp&&qw>=p3){p3=qw+.052;if(qw>=.12&&qw<.959){zh.ke(s,qw)Wf{zh.zf=0.;Uq}Xf vp&&cg.t8&&qw>=cg.qz&&qw<.982&&!(q1&(cg.hl-1))&&cg.hm(s,jf,dl,z5,Qx))++zy;if(W2&&qw>=.08+xr.j9*.15)xr.ke(s)S W2&&!(q1&16383))uv.yb(s,qw)S W2 Q!Wn&&qw>=vo.qp){pw.b9();kc(Y5);kr(Hl);pw.jj();}vo.gu(s,qw)Jn W2&&qw>=uq&&qw<.975&&!U2){uq+=.085;qc b=xt;V f=xu;I _off=(ys==1||ys==3)?Wy,Wn-1920):ys==4?Wy,Wn-1440):Wy,Wn-960);vo.wk(b,qh,_off)S xu>f+Vs&&xu-s.s8()+qd*W3>(qg-1)*(xt.qr-Vq)*q4){s=xt;if(vp){W3=0;jf.xz(s);}}Xf N>=20&&(q1&16383)Jl Q!q1||(q1&Ws==0)j5(s);pe(s)Jn qe Q qw>=.03 Q!(q1&4095))pw.ej(s)Jn Kq)vb(Qm)S!(q1&4095))pn.zv(s)S q0&&(q1&4095)Jl Vw f=s.s8(Qf f>jy){h0=s;jy=f;Xf(q1&(xa.ji?32767:Ws)Jl Q xa.ji&&Ve==16 Q!(yf%8))qj.ja=12+h2++%4;Xh!(yf%2))qj.ja=6+mid0++%6;Yl qj.ja=yf/2%6;}yf++;qj.gu(h0);xa.jd();jy=-Z7;}Xf(q1&511)Jl P u=I((q1>>8)%N);fu(s,u);fu(s,(u+1)%N);fx(u,qe);fx((u+1)%N,qe)Jn q0)qg=G+fa*m6*L Ju,G-qw/pEnd);Xh mu0>Ju)qg=G+mu0*L Ju,G-1.2*qw)Jn vp Vw u=qw/df;if(u>=G)ky();Yl{if(q1&&!W3)++z3;if(q1&&Kq){ye=Xb ye*exp(.10*(CH*.18-z3/32.0)),.16,4.0);z3=0 S!jf.z6&&(q1 Vk)Jl)jf.gx(s);}qd=zj*.075*.25*ye*pow(2.0/.075,u*u);}Xf dh&&q1&&Kq Vw nz=(zy-za)/8192.0;V h3=qe&&q0?fade:0.01;V pt=em*(qe?1.2:G)*(q0?0.019:0.003)*pow(h3,qw*(1+ht*(1-qw))*dd)Y yg Ux Z5{I&h=en[Xq]],v=Xv(Ja);yg+=h!=v;h=v Jz ce=N*(1-exp(-t4*pt*8192/N))J up=yg/(ce+.02)S W2){up*=uv.wl;if(qw>=dk)up*=dj*b8.yb(s,tau,ce,yg,pt,sens)Jn b7<0)b7=up;b7+=(up-b7)*rho;V u1=Xb-k8*log(.025+cb*b7+(1-cb)*nz/(pt+1e-6)),-.06,.06);adj=Xb adj+u1,-1.8,G);za=zy;}z5=G/(T0*pow(Tend/T0,qw)*exp(adj)Qf vp&&!(q1&(jk.pk-1)))jk.qz(s,jf,zy,q1,q2,z5,Qx,qw);z5/=jk.mi(q1);}vc=wh/z5;q3 m;V xq=-1;J5=Zn if(qe&&q1%hu==0 Q!bc(Qm,m,z5,qg,vp?qd:0,xq))Zh}Xh qe&&I((q2.s>>60))<t8+fq Q Vv(q2.s>>48&15)<yd Q!fan(Qm,m,z5,Qx*R 10,W3),xq))Zh}Xh!rw(Qm,m))Zh}Xh!uz(Qm,m,qe)V3 d=Ke,qg)S vp){d+=zh.yr(Xl Y ph=jf.zu(m)J xl=Q3;T dn=[&]Q7 wn Q V5||zl<c9)X;V wo=xl*(hw+zl*zl*ramp)S zl>=u4+.01&&d+wo<=wn&&I((q2.s>>34)&15)<fp Q d+wo+cf*jc<=wn&&d+xl+1.78*jc<=wn)X;T jm=Yp V7,K e)K0(x==N||y==N)?0.:Wk-(e&Z4*X1+(e Z3;}J t5;if(J5)t5=L{jm(J9,jm(Ka,jm(Kb});Yl{T l=Yp a,I b Q a<0||b>=N)X 0.;I x=J4]Wh[b]Qe jm(x,y,qa[x*qf+y]);};t5=L{l(O-1,Uv),l(Xo,O),l(Uv-1,Xn)});}wo=hv*wo+eo*t5;Xf tq.mr(s,m,d,xl,zl,z5,qg,wn,d+wo>wn,jf,qd)&&qt(Xl){z9=zl>=u4?mj:0;{A _ok=ve(s,jf,m,d+xl,Qx,z9);tq.bm(_ok,g6)S _ok){t6.vd(s);++zy S!W3)Vj}}}}S d+xl+qd*ph<=0){dn(0);Zh}T xe=Yp x)K0 d+xl<=qd*x;}Y zd=jf.zn(s,m,ph,xe)S zd==qb::zo||xe(zd)Q!V5&&zl>=c9 P z0=U[O],z1=U[Uv]Y pay=jf.z6?0:jf.qs[O]*jf.ze(z0,O+Xn-Uv)+jf.qs[Uv]*jf.ze(z1,O);dn(qd*(pay-ph));}Zh}if(t6.cy(s,m,d+xl-qd*zd)Ww!(V5==2?y7(Xl:V5?jh(Xl:qt(Xl)Q!V5&&I(q2.s>>50&15)<hz&&lift(s,m,jf,xl,Qx,q2)){zy++S!W3)Vj}Zh Xf!V5){n7(s,jf,m,zd)Wf{z8(Xl;jf.ke(s,m,zd);}t6.vd(s)Wf{if(d<0&&d+(Q3)<=0 Ww!jb(Xl)Zh z8(Xl;}zy++S!W3&&(d>0||vp||qg!=G)&&Vq<=B)Vj}pw.b9();ky();Vj jx=0;}C uint16_t jo H H;Xc zg=0;Yx ua(Q!Wn){zg=0;X;}V9)memset(jo[i],J7(uint16_t)*N)Z r=0;r<Wn;++r){E Y3*kn=vo.p[r];Yf+1<W6)jo[kn[k]][kn[Vz]++;}zg=Wn Qp jp(Yy,I b Q a<0||b<0||a>=N||b>=N||!zg)X Ju;X R G,V(jo[a][b])/zg);}LX Zp h4{using fd=Zs;Zp vg{fd a,b;vg operator&(vg x)Vx{a&x.a,b&x.b};}vg operator
|(vg x)Vx{a|x.a,b|x.b}Wg p9(Qk){Ha|=Jm(k&63)Wg del(Qk){Ha&=~(Jm(k&63))Vy V2()Vx a?Y6(a):64+Y6(b)Vy pop(Q a P i=Y6(a);a&=a-1;X i Vy i=Y6(b)+64;b&=b-1;X i;}A has(Qk)Vx(Ha>>(k&63))&1 Vy qm()Vx Jv(a)+Jv(b);}operator A()Vx a||b;}};C vg qo(I i)K0{i<64?(Jm i)-1:Wz,i<=64?0ULL:(Jm(i-64))-1};}Wc M=128,s5=1<<16,su=1024,s9=24;Zp Job{I at,to,dq,fb,x0,za,xx,qh;ll o,p;vg zr,er;J3 h5{vg wz,e4;I tm,za;Zl h6;V q6;J3 Ed{V hq,f;Zl h7;I src;Xp vh;J3 Back{Xp es,vh;}Y qy=244,ms=15,kv=112,fc=6;V x3=1.;V rr=0.188,wm=.044,ds=.24,disp=.12;I mt[su*(s9+8)]J ml=.11,h8=126;V dt[4096]J et=.1,mix=1.37,yd=0.81,grip=1;I brk H={}Y h9=5,land=2;V ch=1.04,dw=.6,wide=1.4;W8>mr(Yc,Xu P n=R{N,126,kv/2+Xj(kv)}Qf U5>=yd P qz=Xj(N-n+1)S Xj(5)Jl)qz=Xj(2)?0:N-n;Xt(brk,N,1)Qe{qz,qz+n}Vy qm=R land,(n+10)/11)J jl=Xy,dx H,kj H;I kz H,vf[2]Y zb=N,qu Ux i=1;i<N;i Uj a=Jd,b=Xq]J ev=sv(Uc*Y5-Jo rv(Uc;dx[i]=(ev-grip*(vt[a]+va[b]))/jl+mix*(zg?jp(Uc:xr.zf(Uc);kz[i-1]=i;}dx[0]=.5;V g=1.e6;I V2=Xj(N),Y9=Xj(N)Z r=0;r<h9;r Uj i=1+Xj(We),a=Jd Y e7=R uf[a],14)S!e7 Xk u=q9[a][Xj(e7)]Y j=Ko S!j||abs(j-i)<n/6||abs(j-i)>dw*N V3 b=dx[i]+dx[j]+(vt[a]+va[u]-sv(a,u)*Y5+Jo rv(a,u))/jl;if(b<g)V2=i,Y9=j,g=b;}vf[0]=V2;vf[1]=Y9;V fuzz=et*(.5+U5)J w=wide*R N,L n,I(n*(1+U5))))Z i=1;i<N;++i P d=N;Xi<qm;j++)d=R d,abs(i-vf[j]))J z=(d*qm-.42*n)/w;V near=z;kj[i]=near+ch*dx[i]-fuzz*ui[Xw Vk];brk[i-1]=0;}V1(kz,kz+n-1,kz+We,[&]Yj{X kj[a]<kj[b];});Yf<n-1;k Uj i=kz[k];zb=R i,zb);qu=L i,qu);brk[i-1]=1;}zb=Wy,zb-1);qu=R N,qu+1)S zb<n/6)zb=0;if(N-qu<n/6)qu=N;X{zb,qu}Vy kg=0,nd[s5]={},loc[s5],sa H,jq[M],xg;Zl zi[M]J q6[M][M],dy[M],j3[M],zt,jl;ll po[M],pp[M]Y pi[M];Job vh[M];Ed y3[su*(s9+8)];h5 Xa[su],um[su];Back ga[M][su];h4(){RNG gen(212733)Zj T&x:zi)x=gen.qp()Jz w Yj E{K e=qa[(a Vf(b)]Qe(e&Z4*zt-(e Z3 Wg cj(Yc,Hb){jl=Xy;zt=Jc;I m=0;Xt(sa,N,-1)Z i=l;i<r;P j=Ja;Yr j<r&&!brk[j-1])++j;Job&z=vh[m++];z.at=i;z.to=j;i=j;}xg=m;if(uu)Q4(vh,vh+m);po[0]=pp[0]=pi[0]=0;Yg<m;i++Ql&z=vh[i]Y a=z.at,b=z.to;I tf=0,jy=N;Qc Uj u=Y8;sa[u]=i;tf=L tf,W4-k+a);jy=R jy,Uw-k+a);}z.xx=b-a;z.dq=uu?r-jy-z.xx:tf-l;z.fb=uu?r-tf-z.xx:jy-l;z.o=Ub;z.p=Uf S uu)Vg(z.o,z.p);z.x0=U[uu?b-1:a];z.za=U[uu?a:b-1];po[Ja]=po[i]+z.o;pp[Ja]=pp[i]+z.p;pi[Ja]=pi[i]+z.xx;jq[i]=i;}sort(jq,jq+m,Ud)K0 vh[i].fb<vh[j].fb;});Yg<m;i++)vh[jq[i]].qh=i;I zu=l?U[l-1]:N,qp=r<N?U[r]:N;vh[m].za=uu?qp:zu;vh[m].x0=uu?zu:qp;T eu=[&]Yj{X uu?w(b,a):w(Uc;}Vn<=m;a Uj u=vh[a].za,b=a==m?0:a+1,v=vh[b].x0;V z=eu(U4;j3[b]=z;dy[a]=(Qa)?z*.5:((1-ds)*.5*(z+(uu?va[u]-vt[v]:vt[u]-va[v]))+ds*(uu?va[u]:vt[u]));}Yg<=m;i++){Job&d=vh[i];d.er={};d.zr={}S i<m)Yo=d.at;k<d.to;k Uj v=Y8 Z a:(uu?xs[v]:U8)Uu sa[a]>=0&&sa[a]!=i)d.zr.p9(sa[a])Jz jg[s9]Y nn=0,ind[s9]Y k=i==m?0:Ja;Xi<=m;j++Vw zn=eu(d.za,vh[j].x0)-j3[j]+dy[j?j-1:m]-dy[i];q6[Wi=zn/jl;if(zg&&j!=m&&j!=i&&j!=k Vw ns=uu?jp(vh[j].x0,d.za):jp(d.za,vh[j].x0)S ns>0.01)zn+=0.12*jl*ns;Xf j==m||j==i||j==k V3 z=zn-disp*jl*(.014*abs(pi[k]-pi[j])+.2*R 4,L{0,vh[j].dq-pi[k],pi[k]-vh[j].fb}))Qf nn==ms&&jg[nn-1]>=z Xk t=R nn,ms-1);Yr t&&jg[t-1]<z)jg[t]=jg[t-1],ind[t]=ind[t-1],--t;jg[t]=z;ind[t]=j;nn=R nn+1,ms);}Xi<nn;j++)d.er.p9(ind[j]);}}Zw scan(Z0,Hb,V kx){cj(Qm,l,r,uu)Y m=xg;h5*x=Xa,*y=um;x[0]={qo(m),qo(m),0,m,0,0}Y n=1,qi=-1,ix=Wm jy=1.e-12,tf=-1.;I wp=0,id0=-1;V ev=rr*jl*(.4+1.2*U5),eta=wm*jl*1.7*U5 J cc=x3*q4/jl;ev/=jl;eta/=jl;Yg<4096;i++)dt[i]=eta*ui[Xw Vk];Yf<m&&n;k++Q!(k&3)K2>kx)Y0 I e7
=0;kg++Y yh[256]={}J floor=tf-ml;vg dz={~qo(k+1).a&qo(m).a,~qo(k+1).b&qo(m).b}Z j=0;j<n;j++Ql&t=x[j];vg a=t.wz;I w=jq[t.e4.V2()],yl=vh[w].fb,at=t.tm;if(yl<at Xk v=t.za;vg ul={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y gaps=ul.qm();vg k2=(ul|vh[v].er)&a;I kb=ul.V2(Qf kb+1<m&&a.has(kb+1))k2.p9(kb+1)S yl==at)k2={},k2.p9(w);Yr k2 P i=k2.pop();T&z=vh[i]S z.dq>at||z.fb<at||(i!=w&&yl<at+z.xx)||(z.zr&a)Xk g=gaps+I(i&&a.has(i-1))+I(a.has(Ja))-K5(g>fc)Zh ll sz=0;if(i!=kb){vg b=a&qo(i);Yr b P u=b.V2()Y e;if(u<64){fd j7=(~b.a)&(Wz<<u)S j7){e=Y6(j7);b.a&=(Wz<<e)Wf{e=64;b.a=0;}}Yl{fd j7=(~b.b)&(Wz<<(u-64));e=64+Y6(j7);b.b&=(Wz<<(e-64));}sz+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}V d=t.q6+q6[v][i]-sz*cc;vg bw=a;bw.del(i)S bw.a==dz.a&&bw.b==dz.b Vw qr=d+q6[i][Vz S qr>jy)jy=qr,qi=k,wp=j,id0=i;}Zl h=t.h6^zi[i]Y b=(h+zi[i]*13585u)Qt;V fit=d-ev*g+dt[Xw&4095]S fit<floor&&n>qy/2&&h!=0 Xk e;if(nd[b]==kg&&y3[loc[b]].h7==h&&y3[loc[b]].vh==i){e=loc[b]S d<=y3[e].hq)Zh yh[mt[e]]--Wf nd[b]=kg,loc[b]=e=e7++Y bin=84+I(Xb(fit-tf)*h8,-84.,171.));yh[bin]++;mt[e]=bin;y3[e]={d,fit,h,j,(Xp)i};}}I fc=qy,vi=255;Yr vi>0&&fc>yh[vi])fc-=yh[vi--]S e7>=qy)tf+=(vi-84)/h8;Yl tf=L-2.5,tf-.2);n=0;Yz<e7&&n<qy;a Uj b=mt[a]S b<vi||(b==vi&&--fc<0)Xk j=n++;T&c=y3[a]Y i=c.vh;T&z=vh[i];T&t=y[j];t=x[c.src];ga[k][j]={(Xp)c.src,(Xp)i};t.q6=c.hq;t.wz.del(i);t.e4.del(z.qh);t.tm+=z.xx;t.za=i;t.h6=c.h7;}Vg(Qg;Xf qi>=0 P ids[M];ids[qi]=id0;ix=wp;Yo=qi-1;k>=0;k--Ql z=ga[k][ix];ids[k]=z.vh;ix=z.es;}T p=U;Yy=uu?r-pi[qi+1]:l;Yf<=qi;k++Ql&z=vh[ids[uu?qi-k:k]]Z j=z.at;j<z.to;j++)p[a++]=U[j]Jn!qv(p))X;if(zx(p)>B)x3=R 32.,x3*1.35);Yl{x3=L 1.,x3*.91)S w3(p)>s.s8()+1.e-12)s.xz(p),Vj}}}Zw b6(Z0,Xu,V kx){Yr Zo<kx Ql[l,r]=mr(Qm)Y a=r-l;scan(Qm,l,l+a,Xj(2),kx);}}};Yx d3(Z0,Qs){W>ur(N),wq(N);A k3=Um;Yr k3 K2<qh){k3=Zn Yz<N K2<qh;a++)F xx=1;xx<=4;xx++)F dir=0;dir<2;dir++)F d=1;d<N;d++){q3 m;V5=0;if(dir==0){O=a;Uv=a+xx;Xo=Uv+d-1 Wf{Uv=a;Xo=a+xx-1;O=a-d;Xf O<0||Xo>=N||Uv>Xo)Y0 x9(Xl S Ke)>Vs&&jb(Xl){z8(Xl;k3=Um;}Xf Zo>=qh)Y0 V9 P fs=N,lp=-1;Q8:xs[Xq]])fs=R fs,X2)Z u:zr[Xq]])lp=L lp,Ko);ur[i]=fs;wq[i]=lp;}Yz+2<N K2<qh;++a P x=J4],cMax=R{We,hi[x],ur[a]-1})Z c=a+2;c<=cMax;++c P y=U[c]S lo[y]>a||wq[c]>=a)Zh q3 m{};V5=1;O=a;Uv=-1;Xo=c;ue(Xl S Ke)>Vs&&kp(Xl){z8(Xl;k3=Um;Y0}}}}Vj}Yx xw(qc&x4,Up&xy){qc x5;x5.xz(xy);A d4=x4.qr>B?x5.qr<x4.qr:x5.qr<=B&&x5.s8()>x4.s8()+Vs;if(d4&&qv(xy)){x4=Qw(x5);qn(x4);}Q9 wr(Z0,Xu,I zb,I qu,V kh){Zp gb{W>k4,wu;Zg<ll>xv{0};}xh[2];W>gc(N,-1),jg(N,0)Y q7=0;Xm gy=1+Xj(6)Z k=zb;k<qu;P kx=R qu,k+1+Xj(gy))Zj;k<kx;++k P v=Y8;gb&c=xh[q7];gc[v]=q7;c.k4.Wu;jg[v]=I(c.k4 Z1);c.xv.Zk c.xv.W0+U0);}q7^=1;Xf W9.Y7)X;F d=0;d<2;++d)Q8:xh[d].k4 P ym Ux u:U8 Uu gc[u]==1-d)ym=L ym,jg[u]);xh[d].wu.Zk ym);}Xm n0=Kc Z1,n1=W9 Z1,p4=2*(n1+1);Xe qx=-1e100;J0>dp((n0+1)*p4,qx);Zg<Zl char>z2(dp Z1,0);Xm zu=Xv(zb-1),um=Xv(qu);Xe mu=Wa;T eu=Yp u,V8 mu*sv(U4 Vi(U4;};dp[0]=dp[1]=0;Yg<=n0;++i)Xi<=n1;++j P xf=i*p4+2*j,k=zb+i+j;if(dp[xf]==qx&&dp[xf+1]==qx Xk sc=i?Kc[i-1]:zu,se=j?W9[j-1]:zu;ll yv=L0+Yw[zb]+xh[0].xv[i]+xh[1].xv[j]Z d=0;d<2;++d P h=d?j:i,sf=d?i:j;E gb&c=xh[d]S h==I(c.k4 Z1)||c.wu[h]>sf Xk v=c.k4[h]S k<Va||k>Xr V3 f0=dp[xf]+eu(sc,v),f1=dp[xf+1]+eu(se,v)Y vn=d?xf+3:xf+p4;dp[vn]=L f0,f1)-kh*V(yv*V6)/B;z2[vn]=f1>f0;}}I i=n0,j=n1,off=i*p4+2*j;I d=dp[off+1]+eu(W9.W0,um)>dp[off]+eu(Kc.W0,um);W>p=U;Yo=qu-1;k>=zb;--k P kf=z2[i*p4+2*j+d];U7=d
?W9[--j]:Kc[--i];d=kf;}xw(s,p);Q9 jr(Z0,Xu,I qy,I ew,V kh,Qs){Zp ex{I Jw,end,p5,mv;ll xv,qg;};Zg<ex>xg;W>wp(N)Vn<N;P b=R N,a+1+Xj(ew));ex u{a,b,0,N,Ub,Uf}Z h=a;h<b;++h P v=U[h];wp[v]=xg Z1;u.p5=L u.p5,Va-(h-a));u.mv=R u.mv,Xr-(h-a));}xg.Zk u);a=b;}Xm n=xg Z1;qy=R qy,n);Xm ts=1<<(qy-1),kv=2*qy,je=ts*kv;Xe qx=-1e100;W>d5(n*qy,0)Z Xa=0;Xa<n;++Xa)F t=0;t<qy&&Xa+t<n;++t){E ex&u=xg[Xa+t]Z h=u.Jw;h<u.end;++h)F p:zr[U[h]]P pc=wp[p]S pc>=Xa&&pc!=Xa+t)d5[Xa*qy+t]|=1<<(pc-Xa);}}Xe zt=Wa;J0>sg(n*(4*qy+1))Vn<n;++a)F b=Wy,a-2*qy);b<R n,a+2*qy+1);++b P x=U[xg[a].end-1]Wh[xg[b].Jw];sg[a*(4*qy+1)+2*qy+b-a]=zt*sv(Qg Vi(Qg;}J0>dp(je,qx),qp(je);Zg<Zl Xp>back((n+1)*je);W>qm(ts),yo(1<<qy)Z m=1;m<ts;++m)qm[m]=qm[m>>1]+(m&1)Z m=1;m<(1<<qy);++m)yo[m]=(m&1)?1+yo[m>>1]:0;dp[qy-1]Ux j6=0;j6<n;++j6 Q(j6&7)Jl K2>=qh)X;fill(qp Zx,qp Vp,qx)Z m=0;m<ts;++m P Xa=j6-qm[m]S Xa<0||Xa>=n Xk js=m<<K5(n-Xa<qy&&(js>>(n-Xa))Xk q5=xg[Xa].Jw;ll yv=L0+Yw[q5]Z j7=js;j7;j7&=j7-1){Jy&u=xg[Xa+Vh(j7)];q5+=u.end-u.Jw;yv+=u.xv Vy ju=((1<<R qy,n-Xa))-1)&~js Zj;ju;ju&=ju-1 P t=Vh(ju),b=Xa+t S(d5[Xa*qy+t]&~js)||q5<xg[b].p5||q5>xg[b].mv Xk wv=js|(1<<t),j4=yo[wv],vn=(wv>>(j4+1))*kv+qy+t-j4;V qi=qx;I j3 Ux z=0;z<kv;++z Vw kj=dp[m*kv+z]S kj==qx)Zh Yy=Xa+z-qy;if(a>=0)kj+=sg[a*(4*qy+1)+2*qy+b-a]S kj>qi){qi=kj;j3=m*kv+z;}Xf qi==qx)Zh qi-=kh*V(yv*xg[b].qg)/B;if(qi>qp[vn]){qp[vn]=qi;back[(j6+1)*je+vn]=j3;}}}dp.Vg(qp)Vy z=max_element(dp Zx,dp Zx+kv)-dp Zx S dp[z]==qx)X;W>p(N)Y end=N;F j6=n;j6>0;--j6 P Xa=j6-qm[z/kv],pc=Xa+z%kv-qy;Jy&u=xg[pc];end-=u.end-u.Jw;Qj(Qu+u.Jw,Qu+u.end,p Zx+end);z=back[j6*je+z];}xw(s,p);Q9 ww(Z0 Q N>18||Vq<=B)X;Xm Q5=1<<N;Zg<ll>yv(Q5,L0),qi(Q5,B+1);Zg<Zl char>z2(Q5);W>ym(N,0)W5)F p:U8)ym[v]|=1<<p;qi[0]Ux zq=0;zq<Q5;++zq Q zq)yv[zq]=yv[zq&(zq-1)]+sw[Vh(zq)]S qi[zq]>B Xk q5=Kz(zq)Z zb=(Q5-1)^zq;zb;zb&=zb-1 P v=Vh(zb)S(ym[v]&~zq)||q5<Va||q5>Xr)Zh ll qr=qi[zq]+yv[zq]*V6+U0*tx[v]Y vn=zq|(1<<v)S qr<qi[vn]){qi[vn]=qr;z2[vn]=v;}}Xf qi.W0<=B){W>p(N)Y zq=Q5-1;Yo=We;k>=0;--k){U7=z2[zq];zq^=1<<U7;}s.xz(p);Vj}}CW Qr wx(Z0,Qs){W>xy(N),ym(N)W5)Uy)ym[v]|=1<<u;Zl ey=0;A yp=Zn T rc=[&](T&&sj,Qk,I zq,ll yv,ll qr,V g,V e)->Zw{if((++ey&4095)Jl K2>=qh)yp=Um;if(yp||qr>B)X;if(k==N Vw f=yu(g)-V(qr)/B-0.002*e;if(f>xu){s.xz(xy);Vj}X;}Vl Uu!(zq&(1<<v))&&Xr<k)X;Vl Q(zq&(1<<v))||(ym[v]&~zq)||Va>k Xk za=k?xy[K9:-1;xy[k]=v;sj(sj,k+1,zq|(1<<v),yv+U0,qr+V6*yv+tx[v]*U0,g+sv(K6,e+rv(K6);}};rc(rc,0,0,L0,0,0,0)Qe!yp;Q9 ub(Z0,Qs Q N<=10||Zo>=qh)X;Zg<W>>sz(N+1);Zg<ll>tt(N+1,L0)Y ez=0;Yf<=W6){Vl Q Xr<k)tt[k]+=U0;Xh Va<k&&Xr>=k)sz[k].Wu;}ez=L ez,Vv sz[k]Z1)S ez>20)X;}Zg<W>>p6(N+1,W>(N,-1));Yf<=W6)F Qy<Vv sz[k]Z1;++b)p6[k][sz[k][b]]=b;T wy=[&]Q7 zt,V qg)->W>{Zp St{K zq;Y3 za;V kj;I z2;};Zg<Zg<pair<Y3,Y3>>>vl(N+1);Zg<Zg<St>>lay(2);lay[0].Zk{0u,-1,Ju,-1});Yh d6=1<<20,mw=24000;Zg<Zs>d7(d6,Wz);W>e0(d6,-1),vx;vx.reserve(16384);Yf<W6 Q(k&7)Jl K2>=qh)X{}Y vm=0,jv=-1;W>sk;Vl)if(Va<=k&&Xr>=k){sk.Wu S Xr==k Q p6[k][v]>=0)vm|=1<<p6[k][v];Yl jv=v;}}I szK=Vv sz[k]Z1,tu[22]Z Qy<szK;++b)tu[b]=p6[Vz[sz[k][b]];Zp EI{Un,ob,nb;K ck;};Zg<EI>sm;Q8:sk){A blk=Zn K ck Ux u:U8 Q Uw<k Xk bu=p6[k][u]S bu>=0)ck|=1u<<bu;Yl{blk=Um;Y0}Xf!blk)sm.Zk{v,p6[k][v],p6[Vz[v],ck});}T&curL=lay[k&1];T&k5=lay[!(k&1)];k5.Wd Z q5:vx){d7[q5]=Wz;e0[q5]=-1;}vx.Wd Z si=0;si<Vv curL Z1;++si){E St&st=curL[si];K gd=Wt vm&~st.zq;I gf=Kz(gd)+(jv>=0?1:0)S gf>1)Zh ll yv=tt[
k];K mm=st.zq,proj=0;Yr mm P b=Vh(mm);mm&=mm-1;yv+=sw[sz[k][b]]Y nb=tu[b]S nb>=0)proj|=1u<<nb;}for(Jy&ei:sm P v=ei.v;if(ei.ob>=0&&((st.zq>>ei.ob)&1u)Ww gf==1 Q jv>=0 Q v!=jv)Zh}Xh ei.ob<0||!((gd>>ei.ob)&1u))Zh Xf(ei.ck&~st.zq)!=0)Zh K nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)J lk=st.za>=0?(zt*sv(st.K6 Vi(st.K6):Ju;V nv=st.kj+lk-qg*V(yv*V6+U0*tx[v])*q4;Zs zi=((Zs)nm<<10)|(Zs)(v+1)Y h=I((zi*Jk)>>(64-20));Yr d7[h]!=Wz&&d7[h]!=zi)h=(h+1)&(d6-1)S d7[h]==Wz){d7[h]=zi;e0[h]=Vv k5 Z1;vx.Zk h);k5.Zk{nm,(Y3)v,nv,si})Wf{I ix=e0[h]S nv>k5[ix].kj){k5[ix].kj=nv;k5[ix].z2=si;}}}Xf k5.Y7)X{}S k5 Z1>mw){V1(k5 Zx,k5 Zx+mw,k5 Vp,[](E St&a,E St&b)K0 a.kj>b.kj;});k5.X4(mw);}vl[Vz.reserve(k5 Z1)Zj T&v:k5)vl[Vz.emplace_back(v.za,v.z2);}T&fin=lay[N&1]S fin.Y7)X{}Y bi Ux i=1;i<Vv fin Z1;++i)if(fin[i].kj>fin[bi].kj)bi=i;W>ord(N)Y ci=bi;Yo=N;k>=1;--k){ord[K9=vl[k][ci].V2;ci=vl[k][ci].Y9;K1 ord;}J qg=G;F it=0;it<5 K2<qh;++it Vw zt=G/L G,k6+(U2?s.sy:xt.sy));T p=wy(zt,qg)S p.Y7)Y0 ll c=zx(p)J d8=xu;xw(s,p)S c>B)qg=R 1e6,qg*2.5+0.5);Xh qg>G)qg=L G,0.5*(G+qg));Xh it>=1&&fabs(xu-d8)<Vs)Y0}}I main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xe TL=atof(envs("ROUTE_TL","4.75"));RNG q2(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);nf();N Wo;qf=N+1;L0=zp();B=zp();Qv.X4(N);sw.X4(N);jw.X4(N);tx.X4(N);k6 Ux Z5{Qv[i]=fe();sw[i]=zp();jw[i]=zp();tx[i]=zp();k6+=Qv[i];vz+=jw[i]*L0+sw[i]*tx[i];}SR.assign(Zr)N*N,0)Hm]=R uc(),100000u)Hm]|=R uc(),1000u)<<17;I M Wo;xs.V4,{});zr.V4,{})Z e=0;e<M;e Uj u Wo-1,v Wo-1;xs[u].Wu;U8.Zk u);}lo.X4(N);hi.X4(N)Z Z5{lo[i]Wo-1;hi[i]Wo-1;}s3=k6+100.0*(We);q4=G/Q7)B;k7();ff()Z Z5 m0[i]He,4}J tv=0;Yz<N;a++Vw m Ux Qy<N;b++)m=L m,sv(Uc);tv+=m;}ut=L G,k6+0.7*tv);rg=.15;me();kc(G/ut);xc();Kr>jz;W>e1=j8([](I,V8 zm(v);}Qf e1.Y7||!qv(e1)){X0 none(N,0);e1.Wd;nq(none,0,&e1);}K7"edf",e1}Qf N>1)K7"sidney",x6(yy(R TL*0.14,Zo+0.55)))}Qf N>1)K7"nn",j8([](I za,V8 za<0?1e-9*zm(v):fk(K6;})})J x7=0;if(N>1&&N<=600)K7"cc",x6(v9(x7))}Qf N>10)w6(jz,q2,TL*0.13);qc ko;A e2=Zn V us=-Z7;ll z7=numeric_limits<ll>::L)Zj T&[name,p]:jz Q!qv(p))Zh ll c=zx(p)J f=w3(p);A e3=!e2||(c<=B&&(z7>B||f>us))||(c>B&&z7>B&&c<z7)S e3){ko.xz(p);e2=Um;us=f;z7=c;}Xf!e2 Q!qv(e1))X 1;ko.xz(e1);}qn(ko);A exact=N<=10&&wx(ko,TL*0.8)S N>=2&&!exact){ww(ko);ub(ko,R TL*0.25,Zo+0.45)Qf ko.qr>B){jr(ko,q2,7,1,1e10,TL*0.2)Z kq=0;kq<8&&ko.qr>B K2<TL*0.18;++kq)wr(ko,q2,0,N,1e6)Z tw=0;ko.qr>B K2<TL*0.96;++tw){qc vy=ko;if(tw%3==1){Jy&p=jz[Xj(jz Z1)].Y9;if(qv(p))vy.xz(p);}y8(vy,q2,R TL*0.96,Zo+TL*0.065)Qf vy.qr<ko.qr)ko=Qw(vy)S ko.qr>B)jr(ko,q2,7,1+Xj(5),1e10,TL*0.96);}}qn(ko);{I p7=0;V9)p7+=hi[i]-lo[i];xa.ji=p7>.26*N*N&&M<2*N;V ps=N>=150&&p7>.22*N*N&&M<3*N?.91:(cm?cm*0.01:.82);el(ko,q2,TL*(N<50?.962:ps),.7);ko=U2?ko:xt;if(N>=50&&!U2 Vw tm=Zo S Wn)vo.wk(ko,R TL*.945,tm+TL*0.05));ua()J preBF=xu;C h4 w;w.b6(ko,q2,TL*.98)S Wn&&xu>preBF+Vs K2<TL*.990){ko=xt;vo.wk(ko,R TL*.992,Zo+TL*0.015),Wy,Wn-960));}}}qc s=U2?ko:xt;d3(s,TL*0.994)S!U2 K2<TL){s=xt;d3(s,TL);}}Up&yq=(!U2&&qv(xt.p)&&zx(xt.p)<=B)?xt.p:ko.p;string buf Ue){buf+=to_string(yq[zw?We-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)Qe 0;}
