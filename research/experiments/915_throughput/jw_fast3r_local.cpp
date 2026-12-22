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
using namespace std;using ll=long long;static chrono::steady_clock::time_point T_START;static clock_t CPU_START;static bool CPU_BUDGET=false;typedef int VI __attribute__((vector_size(32)));typedef unsigned VU __attribute__((vector_size(32)));typedef float VF __attribute__((vector_size(32)));typedef short VH __attribute__((vector_size(32)));typedef long long VL __attribute__((vector_size(32)));typedef short VS __attribute__((vector_size(16)));
#define AL __attribute__((always_inline))
#define AI AL static inline
#if defined(__x86_64__)
#if !defined(__clang__)
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#endif
AI VI q1(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI n6(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned lanes(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool gv(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}
#else
AI VI q1(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI n6(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned lanes(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool gv(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}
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
#define Y double
#define F for(int
#define S int
#define U return
#define W static
#define L const
#define C continue;
#define Zh vector
#define Zi ;for(
#define M uint32_t
#define Zk push_back(
#define Zl unsigned
#define X ;if(
#define Zn false;
#define P auto
#define Zp elapsed()
#define Zq uint64_t
#define Zr (size_t
#define Z s.p
#define Zt struct
#define Zu size_t
#define T [505]
#define Zw qc&s
#define Zx i=0;i<N;i++)
#define Zy void
#define Zz begin()
#define O bool
#define Z1 inline
#define Z2 .size()
#define Z3 s.PO
#define Z4 u=0;u<N;u++)
#define Z5 v=0;v<N;
#define K Zh<S
#define Z7 numeric_limits<Y>::infinity()
#define Q ){S
#define D U Zn
#define Ya F k=0;k
#define Yb L Zw,L qx&m
#define Yc Zw,L qx&m
#define Yd L Zw
#define Ye U true;
#define Yf F i=0;i
#define Yg S a=m.a,b=m.b,c
#define Yh else
#define Yi (S a,S b
#define I ){if(
#define Yk F k
#define Yl s.PP
#define Ym F j=0;j
#define H min(
#define Yo s.qy
#define Yp [&](S
#define E ;F
#define R ;S
#define Ys memcpy(
#define Yt while(
#define Yu 524287)
#define Yv S a
#define Yw a=m.a,b=m.b,c
#define Yx L S
#define Yy sizeof(S)
#define Yz F a=0;a
#define Y0 ;}W Z1
#define Y1 W Z1
#define Y2 Yt IN[IP]>='0'&&IN[IP]<='9'
#define Y3 break;
#define Y4 W Zy
#define G ;}if(
#define J max(
#define Y7 int16_t
#define Y8 }if(
#define Y9 second
#define Xa qv.qf
#define Xb constexpr S
#define Xc __builtin_ctzll
#define Xd empty()
#define Xe )C S
#define Xf front
#define V ;Y
#define Xh r.qf
#define Xi Z[k]
#define Xj short
#define Xk W S
#define Xl IN[IP]
#define Xm Yh if(
#define Xn >>19)*.000002
#define Xo s.at
#define Xp .001+38*H.01,s.qo)
#define Xq &65535
#define Xr __builtin_ctz
#define Xs s.qo
#define Xt 131071)
#define Xu clamp(
#define Xv W Y
#define Xw L Y
#define Xx qi.qk
#define Xy F Z5 v++
#define Xz Y zz,Y qg,Y
#define X0 s,m)
#define X1 >>17)
#define X2 hi[v]
#define X3 RNG&qv
#define X4 m.c
#define X5 Z[i
#define X6 Yo[v]
#define X7 qv.ql()
#define X8 Y qg,Y qa
#define X9 qi.ql[u]
#define Va s,m
#define Vb F Z5
#define Vc m.a
#define Vd Zh<char>
#define Ve lo[v]
#define Vf x=Z[a],y=Z
#define Vg Yp i,S j
#define Vh E a=0;a<N;
#define Vi first
#define Vj (IN[IP++]-'0')
#define Vk s.zt
#define Vl 1.0
#define Vm .001*Xs
#define Vn Z3[b]-Z3[a]
#define Vo resize
#define Vp fill_n
#define Vq copy_n
#define Vr Yd,RNG
#define Vs -0.002*rv
#define Vt Yl[b]-Yl[a]
#define Vu qn(s);
#define Vv )C Y
#define Vw k+1]
#define Vx u][v]
#define Vy Yf<N;++i
#define Vz (S)
#define V0 m.b
#define V1 swap
#define V2 m.xu
#define V3 )L{U
#define V4 Yk=a;k
#define V5 1e-12
#define V6 float
#define V7 end()
#define V8 Q u
#define V9 ;}S
#define Ua nth_element
#define Ub >>32)
#define Uc template<class
#define Ud m.dC
#define Ue qb::qw
#define Uf Yi){U
#define Ug jg[v]
#define Uh S v){U
#define Ui i][j]
#define Uj {0,1,2,3,4,5,6
#define Uk 1ULL<<
#define Ul ){Y
#define Um X4+1
#define Un s.qt
#define Uo hi[u]
#define Up Z.data()
#define Uq ;Un+=Ud;s.Gi+=m.yb;s
#define Ur zq(0,N-1)
#define Us Zw,qb&w,RNG&r,Xz qa
#define Ut ;}Yh
#define Uu qg,qa
#define Uv ;k++)
#define Uw a,b)
#define Ux L K>
#define Uy Yo[u]
#define Uz ;U
#define U0 )if(
#define U1 S((
#define U2 =0;F
#define U3 r.ql()
#define U4 F u:zv[v]
#define U5 W K
#define U6 N-1
#define U7 p[k]
#define U8 qR[v]
#define U9 xr.p.Xd
#define Wa v:xq[u]
#define Wb F t=0;t
#define Wc ]X v<0)D
#define Wd mp[v][Xh(H nr[v]
#define We qv.gf()
#define Wf sizeof
#define Wg m.yb
#define Wh m.yd
#define Wi >>19)
#define Wj zv[v]
#define Wk s,qv,m
#define Wl Vl/J Vl,vc+s.qO)
#define Wm x=Z[p1],y=Z[p2
#define Wn W O
#define Wo jh.q7
#define Wp lo[u]
#define Wq u,v)
#define Wr Zi Zu i=0;i
#define Ws Uq.Ei+=Wh;s.pr()
#define Wt ;L M qT=0x1FFFFu;Wg=U1 n1&qT)
#define Wu S k
#define Wv >>16
#define Ww assign(N,
#define Wx =Vz zp()
#define Wy Xy)if(v0[v]
#define Wz v1[x]+vf[y]
#define W0 y==x||y==x+1)D
#define W1 Uu,zy-1)){vq.tl
#define W2 (M)
#define W3 ){P
#define W4 Xs*.001
#define W5 jd(Va,1
#define W6 )X
#define W7 F Z4
#define W8 Y1 O
#define W9 ;P
#define Qa true;
#define Qb Q v
#define Qc Y qh
#define Qd ;memmove
#define Qe ~0ULL
#define Qf back()
#define Qg Zk v)
#define Qh 0;Y
#define Qi q2&&qe
#define Qj E Z5++v
#define Qk N;++k
#define Ql pair<S,S
#define Qm b=0;b
#define Qn xp[1].va
#define Qo Q p1=Vc,p2=X4
#define Qp Q Yw=m.j,d=Um
#define Qq Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qr ;Wh=U1 n1 X1+(n2 X1+(n3 X1
#define Qs Wh+=U1 t X1+(z X1)-U1 l X1
#define Qt ==0
#define Qu (Y
#define Qw ;}Zy
#define Qx )C if(
#define Qy [i])
#define Qz yg[Xh(x0)]
#define Q0 J 0.,yo.z9-wv)-vk-1.e-12
#define Q1 qx&m
#define Q2 X5-1]
#define Q3 v=0;Y2)v=v*10
#define Q4 qx m X!kx(Wk)Vv d=jd(Va
#define Q5 Vg I i<0||j==N)U 0.;S
#define Q6 __builtin_convertvector
#define Q7 T T
#define Q8 -Z3
#define Q9 L VI
#define Ja Vb++v
#define Jb std::move
#define Jc Z.Zz
#define Jd -U1 o1 X1+(o2 X1+(o3 X1
#define Je X t>qh)Y3 Y q6=(t-zb)
#define Jf S(jg Qy,Y7(lo Qy,Y7(hi Qy
#define Jg z2>=0?z2:p7[X7&4095]/zz
#define Jh 4095
#define Ji reverse
#define Jj F v
#define Jk -Yl
#define Jl }CW Y4
#define Jm };Zt
#define Jn .002*rv
#define Jo (VI)
#define Jp w.qr
#define Jq )E Zx
#define Jr Uv if(k
#define Js 1]:N
#define Jt a<0||b
#define Ju Vc=a;V0
#define Jv sort(vy.Zz,vy.V7,[&]Uf
#define Jw 0x9e3779b97f4a7c15ULL
#define Jx i+1
#define Jy ;L O
#define Jz w.q8(m)
#define J0 Yb Q Yw=X4,go=b-a,gp
#define J1 Wg+=U1 t&Xt+(z&Xt)-U1
#define J2 0.0
#define J3 operator
#define J4 copy
#define J5 size
#define J6 __builtin_popcountll
#define J7 begin
#define J8 S u
#define J9 D S
#define Ka Zh<Y
#define Kb Zr)a
#define Kc ;}U
#define Kd 0;if
#define Ke Z[c
#define Kf Yd,X3
#define Kg qg*q5
#define Kh k++V8=Xi
#define Ki xp[0].va
#define Kj wk+(b-a)
#define Kk w=0;w<qP;w++
#define Kl u=0;u<N;++u
#define Km Wr<q Z2;i++)for(P&e
#define Kn 56&15)<yf&&na)u=jo[(
#define Ko &](VI q)AL{VI x=q1(qL
#define Kp Uz(Wz-(q&Yu*Vm+(q Xn
#define Kq &&Zp
#define Kr ++Q
#define Ks X5]
#define Kt H 1.,
#define Ku &&Xx>=4
#define Kv jl[u]
#define Kw ;alignas(32
#define Kx [t-1]
#define Ky (ze&8191)Qt
#define Kz Zh<pair<string,K>>
#define K0 ++jm){Vy Ul qj=-1e6
#define K1 U1 o1&qT)+(o2&qT)+(o3
#define K2 D V2=2;Ju=b;X4=d-1
#define K3 ;J1 l&Xt+(h&Xt);Qs+
#define K4 v;Ys&v,p,Wf v)Uz v;
#define K5 __builtin_popcount
#define K6 S v
#define K7 Q5 x=Ks,y=Z[j];Zl q
#define K8 k++I!(k&3)Kq>vi)Y3
#define K9 J 0
#define Ha e.to
#define Hb 0;S
#define Hc Z[a
#define Hd 1;if
#define He w.q7
#define Hf wr.n
#define Hg zh,v)
#define Hh j9.Zk{
#define Hi );}}
#define Hj (e&Yu
#define Hk s.zq(Vc,X4
#define Hl Zw,qb&w,L
#define Hm (k<64?a:b)
#define Hn *q5,-0.5*zl,2.0*zl
#define Ho Uf(Jt<0)?J2:Qu)(SR
#define Hp i=U6;i>=0;i--V8=y6
#define Hq p5[u][Xh(32)]Xq;if
#define Hr g[q[i]]U0 e.fh>V5&&
#define Hs [i]-v1[j]:qs[Ui-vf
#define Ht ;M l=sr(x,v),h=sr
#define Hu ,z=sr(y,v)K3(h X1)
#define Hv s);xl();f7(qe);z5(
#define Hw Wr<Zr)N*N;i++)SR[i
Zt RNG{Zq s;explicit RNG(Zq x):s(x?x:88172645463325252ULL){}Zq ql(){s^=s<<13;s^=s>>7;s^=s<<17;U s;}Y gf(){U(ql()>>11)*(Vl/9007199254740992.0)V9 qf(S n){U Vz(((ql()Ub*(Zq)W2 n)Ub;}};W L char*envs(L char*k,L char*d){L char*v=getenv(k)Uz v?v:d;}W Vd IN;W Zu IP=0;Y4 ni(){IN.Vo(1<<22);Zu x8=0 Zi;;I x8==IN Z2)IN.Vo(IN Z2*2);Zu r=fread(IN.data()+x8,1,IN Z2-x8,stdin)X r==0)Y3 x8+=r;}IN.Vo(x8);IN.Zk 0);}Y4 w6(){Yt Xl&&(Xl==' '||Xl=='\n'||Xl=='\r'||Xl=='\t'||Xl=='\v'||Xl=='\f'))IP++;}W ll zp(){w6();ll Q3+Vj;U v;}W M uu(){w6();M Q3+W2 Vj;v*=1000;if(Xl=='.'){IP++;M zl=100;Y2){v+=zl*W2 Vj;zl/=10;}}U v;}Xv fj(){w6()V Q3+Vj X Xl=='.'){IP++V f=0.1;Y2){v+=Vj*f;f*=0.1;}}U v;}Xk N;W ll L0,B;W Ka>Qv;W Zh<ll>qR,jg,y4;W Zh<M>SR;W Zh<K>>xq,zv;U5>lo,hi;Xv vc,qB;Y1 M sr Uf(Jt<0)?0u:SR[Kb*N+b]Y0 Y sv Ho[Kb*N+b]&0x1FFFFu)*0.001 Y0 Y rv Ho[Kb*N+b]X1*0.001 Y0 Y w7(Y qO){U qB==0?J2:log(J vc+qO,V5));}Xv q5=Vl;Y1 Y t6(Y qO,Y qo,Y dG I qB==0)U J2;if(qo>Vl||vc+qO+dG<Vl)U w7(qO+dG)-w7(qO)V x=dG*qo;if(x>=0.05||x<=-0.05)U w7(qO+dG)-w7(qO)Uz x*(Vl-x*(0.5-x*(Vl/3.0-x*0.25)))Y0 Y w8(Y z Ul zc=z>-20.0?z:-20.0;zc=zc<J2?zc:J2;int32_t kg=(int32_t)(12102203.0f*(V6)zc+1064986823.0f);V6 r;Ys&r,&kg,Wf r)V v=z>-20.0?Qu)r:J2;U z>=J2?Vl:v;}Wn ji;W ll v8;W ll zx(Ux&p){ll y5=0,c=v8;F a:p){c+=jg[a]*y5;y5+=qR[a]Kc c;}Y4 m3(Ux&p,ll&Gi,ll&Ei){Gi=Ei=0;Ya+1<N Uv{M v=SR[Zr)U7*N+p[Vw];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y4 gg(Ux&p,Y&qO,Y&qH){ll Gi,Ei;m3(p,Gi,Ei);qO=(Qq;}Xv w9(Ux&p Ul qO,qH;gg(p,qO,qH)Uz w7(qO)-Qu)zx(p)/Qu)B-0.002*qH;}Wn q3(Ux&p I(S)p Z2!=N)D K>qy(N,-1);Ya<N;k++I U7<0||U7>=N||qy[U7]!=-1)D qy[U7]=k;}W7{if(qy[u]<Wp||qy[u]>Uo)D F Wa U0 qy[u]>=qy[v])D}Ye}Zt Data{S o,p;Y7 e,l;};W Data m4 T;U5>y6;Xk v9=0;W Zh<Zq>pb,vz;W8 fk Uf(pb[Kb*v9+(b>>6)]>>(b&63))&1ULL Y0 O fl Yi){L Zq*da=&vz[Kb*v9],*ab=&pb[Zr)b*v9]E w=0;w<v9;++w)if(da[w]&ab[w])Ye D}W8 pc Uf a!=b&&!fk(Uw&&J lo[a]+1,lo[b])<=H hi[a]+1,hi[b])&&!fl(Uw;Jl vd(){K>pd(N,0)E Z4 F Wa)pd[v]++;y6.clear();K>st;W7 if(!pd[u])st.Zk u);Yt!st.Xd V8=st.Qf;st.pop_back();y6.Zk u)E Wa U0--pd[v]Qt)st.Qg V9 qP=(N+63)/64;v9=qP;Zh<Zq>fm(Zr)N*qP,0),e9(Zr)N*qP,0)E Hp[i]E Wa){fm[Zr)u*qP+v/64]|=Uk(v%64)E Kk)fm[Zr)u*qP+w]|=fm[Zr)v*qP+w];}}F Zx{K6=y6[i]E u:Wj){e9[Zr)v*qP+u/64]|=Uk(u%64)E Kk)e9[Zr)v*qP+w]|=e9[Zr)u*qP+w];}}pb=e9;vz=fm;P m5=[&](L Zh<Zq>&bs,J8){K>y7;F Kk){Zq x=bs[Zr)u*qP+w];Yt x Q b=Xc(x);y7.Zk w*64+b);x&=x-1;}}U y7;}E round=0;round<4;round++){O kr=Zn F Hp[i];K>d=m5(fm,u)X d.Xd)C K>hs;Jj:d)hs.Zk X2);sort(hs.Zz,hs.V7)R qj=Uo Zi Zu k=0;k<hs Z2 Uv qj=H qj,hs[k]-Vz(k+1)W6 qj<Uo){Uo=qj;kr=Qa}}F Zx{K6=y6[i];K>a=m5(e9,v)X a.Xd)C K>ls;F u:a)ls.Zk Wp);sort(ls.rbegin(),ls.rend())R qj=Ve Zi Zu k=0;k<ls Z2 Uv qj=J qj,ls[k]+Vz(k+1)W6 qj>Ve){Ve=qj;kr=Qa}Y8!kr)Y3}}Wn nj(L Vd&pe,S zb,K>*y7=nullptr){K>pd(N,0)E Z4 if(!pe[u])F Wa)pd[v]++;Zh<K>>ma(N+1);priority_queue<Ql>,Zh<Ql>>,greater<Ql>>>y8;P m6=Yp v,Wu I Ve<=k)y8.push({X2,v});Yh ma[Ve].Qg;}E Z4 if(!pe[u]&&pd[u]Qt)m6(u,zb);Yk=zb;k<N Uv{Jj:ma[k])y8.push({X2,v});ma[k].clear(W6 y8.Xd)D P[h,v]=y8.top();y8.pop(W6 h<k)D if(y7)y7->Qg E w:xq[v]U0--pd[w]Qt)m6(w,k+1);}Ye}Uc fn,class gh>U5>ks(fn pg,gh gi){K>ph(N),e0(N),xz;Vd pe(N)Qj){ph[v]=Wj Z2;++e0[X2];}Ya<Qk Q qk=0,cl=k Zi;cl<N;++cl){qk+=e0[cl]X qk>=cl-k+1)Y3}S qj=-1,zh=k?xz.Qf:-1;Y q9=-Z7 Qj I pe[v]||ph[v]||Ve>k||X2>cl||X2<k Vv x=pg(Hg X x>q9){qj=v;q9=x;}Y8 qj<0)U{};xz.Zk qj);pe[qj]=1;--
e0[hi[qj]]E v:xq[qj])--ph[v];gi(qj)Kc xz;}U5>kh(L function<Y(S,S)>&pg){U ks(pg,[]Vz{});}U5>x9(Ux&nk){K>jj(N);Ya<N Uv jj[nk[k]]=k;U kh(Yp,Uh-Qu)jj[v];});}Xv pk=Vl;Y1 Y fo Uf sv(Uw-0.002*pk*rv(Uw;}Xv zo(Uh U8==0?1e18:Qu)Ug/Qu)U8;}Zt cm{Zt qH{S to;Y fh;S ya;};Zh<Zh<qH>>g;K>nf,it;explicit cm(S n):g(n),nf(n),it(n){}Zy jy Yi,Y c){g[a].Zk{b,c,Vz g[b]Z2});g[b].Zk{a,0,Vz g[a]Z2-1});}O bfs(S s,S t){fill(nf.Zz,nf.V7,-1);nf[s]=0;K>q{s}Km:Hr nf[Ha]<0){nf[Ha]=nf[q[i]]+1;q.Zk Ha)Kc nf[t]>=0;}Y ra(K6,S t,Y f I v==t)U f;F&i=it[v];i<Vz g[v]Z2;i++){qH&e=g[v][i]X e.fh>V5&&nf[Ha]==nf[v]+1 Ul d=ra(Ha,t,H f,e.fh)W6 d>V5){e.fh-=d;g[Ha][e.ya].fh+=d;U d;}}}U 0;}Y vu(S s,S t Ul f=0;Yt bfs(s,t)){fill(it.Zz,it.V7,0);Yt Y d=ra(s,t,1e300))f+=d Kc f;}Vd mb(S s){Vd pl(g Z2,0);K>q{s};pl[s]=1 Km:Hr!pl[Ha]){pl[Ha]=1;q.Zk Ha)Kc pl;}};U5>vp(L Vd&m7){K>zi(N,0)E Z5 v++U0 m7[v])U4 U0 m7[u])zi[v]++;priority_queue<pair<Y,S>>pq;Xy)if(m7[v]&&!zi[v])pq.push({zo(v),-v});K>y7;Yt!pq.Xd Qb=-pq.top().Y9;pq.pop();y7.Qg E w:xq[v]U0 m7[w]&&--zi[w]Qt)pq.push({zo(w),-w})Kc y7;}CW U5>y9(Qc){Vd v0(N,1)R kt=N;K>y7;Yt kt>0 Kq<qh){K>m8;Wy){O ok=Qa U4 U0 v0[u]){ok=Zn Y3 Y8 ok)m8.Qg V9 wb=-1;Jj:m8)if(U8==0){wb=v;Y3 Y8 wb>=0){y7.Zk wb);v0[wb]=0;kt--;C}S m9=m8[0]E v:m8)if(zo(v)>zo(m9))m9=v;Vd A(N,0);A[m9]=1;Y ve=zo(m9),zl=1;Wy)zl+=Ug+ve*U8 E rb=0;rb<40;rb Kr s=N,t=N+1;cm d(N+2)V qy=0;Wy Ul w=Ug-ve*U8 X w>0){d.jy(s,v,w);qy+=w;}Xm w<0)d.jy(v,t,-w)E u:Wj U0 v0[u])d.jy(v,u,1e300);}Y f=d.vu(s,t)X qy-f<=1e-9*zl)Y3 Vd za=d.mb(s),qS(N,0)V sp=0,so=Hb gj=0;Wy&&za[v]){qS[v]=1;sp+=Ug;so+=U8;gj++G!gj||so<=0)Y3 Y nl=sp/so;if(nl<=ve*(1+V5))Y3 ve=nl;A=qS;}K>part=vp(A)E v:part){y7.Qg;v0[v]=0;kt--;}Y8 kt>0)Jj:vp(v0))y7.Qg Uz y7;Jl mc(Kz>&j9,X3,Qc){Zh<ll>ta(N*N),tb(N)E Kl)Ja){ll uv=J 0LL,U8*jg[u]-qR[u]*Ug);ta[u*N+v]=uv;tb[v]+=uv;}Xw gk[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Y qg:gk I Zp>qh)Y3 P j6=tb;P q9=Yp zh,Uh fo(Hg/pk-qg*Y(j6[v])/B+0.04*We/N;}W9 gl=Yp u){Ja)j6[v]-=ta[u*N+v];}W9 xz=ks(q9,gl)X q3(xz))Hh"joint",Jb(xz)}Hi U5>md(L Ka>&w,S n,Y sign){Xw INF=Z7;Ka>u(n+1,0),v(n+1,0),me(n+1);K>p(n+1,0),t7(n+1,0);Vd fp(n+1)E i=1;i<=n;i++){p[0]=i;S j0=0;fill(me.Zz,me.V7,INF);fill(fp.Zz,fp.V7,0);do{fp[j0]=1;S i0=p[j0],j1=Qh zj=INF;Xw*jz=&w[Zr)(i0-1)*n]E j=1;j<=n;j++U0!fp[j]Ul ku=sign*jz[j-1]-u[i0]-v[j]X ku<me[j]){me[j]=ku;t7[j]=j0 G me[j]<zj){zj=me[j];j1=j;}}Ym<=n;j++U0 fp[j]){u[p[j]]+=zj;v[j]-=zj Ut me[j]-=zj;j0=j1;}Yt p[j0]!=0);do{S j1=t7[j0];p[j0]=p[j1];j0=j1;}Yt j0)Kc p;}CW U5>pn(Y&ja Q n=N+1;Xw gm=-1e7;Ka>w(Zr)n*n,gm)Vh a++)F Qm<N;b++I!pc(Uw)C w[Kb*n+b]=fo(Uw;}Xy I Ve==0)w[Zr)N*n+v]=Kd(X2==U6)w[Zr)v*n+N]=0;}P p=md(w,n,-1);K>fr(n)E j=1;j<=n;j++)fr[p[j]-1]=j-1;ja=0;Yz<n;a++)ja+=w[Kb*n+fr[a]];K>gn(n,-1)W9 cn=[&](){fill(gn.Zz,gn.V7,-1)R c U2 s=0;s<n;s++U0 gn[s]<0 Q x=s;Yt gn[x]<0){gn[x]=c;x=fr[x];}c++Kc c;}R rc=cn();Yt rc>1 Ul qj=-Z7 R ba=-1,bb=-1;Yz<n;a++Ul wa=w[Kb*n+fr[a]]E b=a+1;b<n;b++U0 gn[a]!=gn[b]Ul g=w[Kb*n+fr[b]]+w[Zr)b*n+fr[a]]-wa-w[Zr)b*n+fr[b]]X g>qj){qj=g;ba=a;bb=b;}}}V1(fr[ba],fr[bb]);rc=cn();}K>rd;F x=fr[N];x!=N;x=fr[x])rd.Zk x)Uz rd;}HX W M qd Q7;Zt Z32{K6;Z32(ll x=0):v(S(x)){}J3 ll(V3 v;}Jm qc{K>p,qy;Z32 PO[520],PP[520];M zt[512]={};ll qt=0,Gi=0,Ei=Qh qO=0,qH=0,qo=Vl;Zy pr(){qO=(Qq;qo=(vc+qO>=Vl)?(Vl/(vc+qO)):2.0 Qw jb(Ux&perm){p=perm;qy.Ww 0);Ur;qt=zx(p);m3(p,Gi,Ei);pr()Qw zq(Yv,S c){V4<=c Uv{qy[U7]=k;PO[Vw=PO[k]+
qR[U7];PP[Vw=PP[k]+jg[U7];}Yk=J a-1,0);k<=c Uv mf(k)Qw mf(Wu V8=U7;zt[u]=k+1<N?qd[u][p[Vw]:0;}Y qI(V3 w7(qO)-Qu)qt*q5-0.002*qH V9 at(Wu V3(k<0||k>=N)?-1:U7;}Jm qx{S xu=0,a=0,b=0,c=0,yb=0,yd=0,j=0;ll dC=0;};Y1 Zy xh(Yd,Q1 Q Yw=X4;S pa=Xo(a-1),x1=Hc],xb=Z[b-1],y1=Z[b],yc=Ke],nc=Xo(c+1);M o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Wt+(n2&qT)+(n3&qT))-K1&qT))Qr)Jd);ll OA=Vn,PA=Vt,OB=Z3[c+1]Q8[b],PB=Yl[c+1]Jk[b];Ud=OB*PA-OA*PB Y0 O qm(J0=c-b+Hd(go<=gp){V4<b Uv F y:xq[Xi]Q q=Yo[y]X q>=b&&q<=c)D}}Yh{Yk=b;k<=c Uv F x:zv[Xi]Q q=Yo[x]X q>=a&&q<b)D}}Ye}W8 un(J0=c-b+1;V4<b Jr+gp>hi[Xi])D Yk=b;k<=c Jr-go<lo[Xi])D U qm(X0 Y0 Zy mg(Yc Q*p=Up+Vc,x=V0-Vc,y=Um-V0,t T X x<y){Ys t,p,Yy*x)Qd(p,p+x,Yy*y);Ys p+y,t,Yy*x)Ut{Ys t,p+x,Yy*y)Qd(p+y,p,Yy*x);Ys p,t,Yy*y);}Hk)Y0 Zy uw(Yd,Q1 Qo;S Wm],a=Xo(p1-1),b=Z[p1+1],c=Z[p2-1],d=Xo(p2+1);M o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Wt+(n2&qT)+(n3&qT)+(n4&qT))-K1&qT)+(o4&qT))Qr+(n4 X1)Jd+(o4 X1);ll OM=Z3[p2]Q8[p1+1],PM=Yl[p2]Jk[p1+1];Ud=(qR[y]-qR[x])*PM+qR[y]*jg[x]+OM*jg[x]-qR[x]*jg[y]-OM*jg[y]Y0 O jk(Yb Qo,Wm]E z:xq[x]Q q=Yo[z]X q>p1&&q<=p2)D}F z:zv[y]Q q=Yo[z]X q>=p1&&q<p2)D}Ye}W8 kv(Yb Qo,Wm]X hi[x]<p2||lo[y]>p1)D U jk(X0 Y0 Zy t8(Yc){V1(Z[Vc],Z[X4]);Hk)Y0 S wc(X3 I N<=1)U 1;Zq r=X7;M hi32=W2(r Ub,lo32=W2 r;S lim=(lo32<3435973837u)?H U6,12):(U6)Uz 1+Vz(((Zq)hi32*W2 lim)Ub;}W Zh<K>>zf;U5>ye,jl;Xv v1 T,vf T,qs Q7,ka,mh,ps;Xk zy;Xv co Q7,re;W ll gq Q7;Xk gr T,ft T;Y4 mi(){W7{S l=0,n=0;ll a T;Xy)if(u!=v I fk(Wq||X2<=Wp)++l;Xm!fk(v,u)&&Ve<Uo)a[n++]=U8*jg[u]-qR[u]*Ug;}sort(a,a+n);ll*p=gq[u];p[l]=0;Ya<n;++k)p[l+Vw=p[l+k]+a[k]R x=gr[u]=J l,Wp),y=ft[u]=H l+n,Uo);ll ki=*min_element(p+x,p+y+1);Yk=x;k<=y Uv U7-=ki;}W7 Xy Q l=J gr[u],gr[v]-1),r=H ft[u],ft[v]-1)X l>r){co[Vx=1e5;C}P f=Yp k){U gq[u][k]+gq[v][Vw;};Yt l<r Q m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yh r=m;}co[Vx=q5*f(l);}}Y4 kj(Y t){ka=.72;mh=.55;ps=.48;zy=4;F Kl)Ja)qs[Vx=pc(Wq?sv(Wq*t-Jn(Wq-re*co[Vx:-1e9;F jm=0;jm<zy;K0,Y9=qj;Ym<N;++j Ul q=jm%2?qs[j]Hs[j]X q>qj)Y9=qj,qj=q;Xm q>Y9)Y9=q G qj<-10)qj=Kd(Y9<-10)Y9=qj;Y&x=jm%2?vf[i]:v1[i];x=.55*x+.45*(mh*Y9+(1-mh)*qj Hi}Y4 kw(Yd){F jm=0;jm<2;K0;Ym<N;++j I Yo[jm%2?i:j]==1+Yo[jm%2?j:i]Vv q=jm%2?qs[j]Hs[j];qj=J q,qj)G qj<-10 Vv&x=jm%2?vf[i]:v1[i];x=(x+qj)*.5;}}}Y4 xl(){zf.Ww{})Vh++a W3&jz=zf[a]E Qm<N;++b)if(pc(Uw)jz.Zk b)R qk=H 24,S(jz Z2));partial_sort(jz.Zz,jz.Zz+qk,jz.V7,Yp x,S y){U qs[a][x]-ka*vf[x]>qs[a][y]-ka*vf[y];});jz.Vo(qk);}ye.assign(Zr)N*24,0);jl.Ww 0)Vh++a){jl[a]=Vz zf[a]Z2;J4(zf[a].Zz,zf[a].V7,ye.Zz+Kb*24);}}Zt wd{S ql T[16];Zl char we T[16][16],j2 T[16];Zy ux(){F Zx Ym<qk;j Kr n=0;Ya<qk Uv if(ql[i][k]>=0&&ql[i][k]!=ql[Ui)we[Ui[n++]=k;j2[Ui=n;}}S wf(S i,S j,Zl wg Q n=j2[Ui;U n?we[Ui[(wg*n)>>8]:j V9 qk=0,j7=Qh v2[16]{};Zy gs(Yd,Y pt I qk==16 Q cp=0,gt=-1,fu=Hb hit[16]{};Ya<U6;++k W3 jz=ql[Xi];Ym<16;j++)hit[j]+=jz[j]==Z[Vw;}Yf<16;i++I hit[i]>gt)gt=hit[i],cp=i;if(v2[i]<v2[fu])fu=i;}j7=gt*10>=N*9?cp:fu;if(pt<v2[j7])U;}v2[j7]=pt;Vy)ql[Ks][j7]=Xo(Jx);j7=(j7+1)&15;qk=H qk+1,16);ux(Hi;W wd qi;Xk zn T,zr T;Xk wh T,jo T,na;Xk rg,yf;Xv rh,kb;Y4 vg(Kf I N<4)U;Xv ev T,fv T;Yf+1<N;++i Q a=Ks,b=X5+1];ev[i]=sv(Uw*Xs Vs(Uw R fx=0;Ym<Xx;j++)fx+=qi.ql[a][j]==b;wh[a]=fx;ev[i]+=rh*(.001+40*Xs)*fx/16.;fv[i]=ev[i];}na=0;wh[Z.Qf]=0;Ym<N;j++U0 wh[j]<rg)jo[na++]=j;S ri=((U6)*
58)/100;Ua(fv,fv+ri,fv+(U6))V thr=fv[ri]R zb=0;Vy I Jx==N||ev[i]<thr||i-zb+1>=16||!Xa(16)){Yk=zb;k<=i;++k){zn[Xi]=i-k+1;zr[Xi]=k-zb+1;}zb=Jx;}}}Xk yg T,x0=0;Xv td T;Y4 pw(Yd){W pair<Y,S>z9 T;S n=0;Ya+1<Qk Q a=Xi,b=Z[Vw V v=sv(Uw*Xs Vs(Uw;z9[n++]={v-J v,td[a])-ps*vf[b],a};}x0=J 1,H n,N/10));Ua(z9,z9+x0-1,z9+n);Yf<x0;++i)yg[i]=z9[i].Y9;}Wn kx(Kf,Q1,Zl qe=0){Zq r0=X7;M b0=W2(r0 Ub,b1=W2 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)Q x=Vz(((Zq)b1*W2 N)Ub,y;{Yx xb=Yo[yg[((b1 Wv)*W2 x0)Wv]],msk=-Vz((x0!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yx px=Z[x];L M cs=H qe?qe:24u,W2 jl[px]);Zq r1=X7 R yh=Kd(qe Ku&&(r1 Ub<1073741824u Qb=qi.ql[px][Xa(Xx)Wc y=X6;}Xm!cs||W2(r1 Ub<687194767u)y=Vz(((Zq)W2 r1*W2 N)Ub;Yh{M k1=1u+W2(((Zq)W2 r1*cs)Ub R te=ye[Zr)px*24+Xa(Vz k1)];y=Yo[te&0xFFFF];yh=te Wv G W0 Zq r2=X7 R glim=(qe||W2(r2 Ub<2576980378u)?H 6,N):N;S vh=1+Vz(((Zq)W2 r2*W2 glim)Ub Jy lt=x<y;O sd=(r2&1ULL)!=Kd(yh&&((r2>>40)&3ULL))sd=(yh==2)X qe&&((r2>>42)&7ULL)<3ULL Q clen=sd?zn[Z[y]]:zr[px];vh=clen V9 a1=sd?x+1:K9,x-vh+1),b1p=sd?y:x+1,c1=sd?H U6,y+vh-1):y-1;S b2=sd?H x,y+vh):J y+1,x-vh+1);V2=0;Vc=lt?a1:y;V0=lt?b1p:b2;X4=lt?c1:x;xh(X0;Ye}if(N>=3&&b1<1073741824u Q p1=Xa(N),d=1+wc(qv),p2=p1+d;if(p2>=N)D V2=1;Vc=p1;X4=p2;V0=-1;uw(X0;Ye}M rl=W2(X7 Ub R x8=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)x8=4+Xa(5)R d=wc(qv),i=Xa(N)Jy fw=(X7&1ULL)!=0;V2=0;Vc=fw?i:i-d;V0=fw?i+x8:i;X4=fw?i+x8+d-1:i+x8-Hd(Vc<0||V0<=Vc||X4<V0||X4>=N)D xh(X0;Ye}W8 four(Kf,Q1,S qp,S wi){Zq r=X7 R x=Xa(N),y X(r&7)<2&&x0)x=Yo[yg[Xa(x0)]]R u=Z[x]X(r&24)&&Kv)y=Yo[ye[24*u+Xa(1+Xa(H 12,Kv)))]Xq];Xm(r&32)Ku Qb=X9[Xa(Xx)Wc y=X6 Ut y=Xa(N)X W0 Yv=H x+1,y),c=J x+1,y)R p=1+Xa(qp),q=1+Xa(qp)X(r&192)Qt)p=zn[Z[y]],q=zr[u]X((r>>12)&15)<(Zl)wi)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Ut b=a+p,d=c+q;if(Jt>=c||d>N)K2;m.j=c;P cq=Vg Q x=Xo(i-1),y=Xo(j-1),v=Xo(i),w=Xo(j)Ht(y,w),t=sr(x,w)Hu;};cq(a,c);cq(b,d);Ud=(Z3[d]Q8[b])*(Yl[c]Jk[a])-(Yl[d]Jk[b])*(Z3[c]Q8[a]);Ye}W8 wj(Yb Qp;V4<b Uv Jj:xq[Xi]U0 X6>=b&&X6<d)D Yk=c;k<d Uv Jj:zv[Xi]U0 X6>=b&&X6<c)D Ye}W8 fy(Yb Qp;V4<b Jr+d-b>hi[Xi])D Yk=c;k<d Jr+a-c<lo[Xi])J9 vv=d-c-(b-a)X vv)Yk=b;k<c Jr+vv<lo[Xi]||k+vv>hi[Xi])D U wj(X0;}Y4 t9(Yc Qp;S wk T;P p=Up;J4(p+a,p+b,wk);J4(p+c,p+d,Kj)Qd(p+a+(d-c),p+b,(c-b)*Yy);J4(wk,Kj,p+d-(b-a));J4(Kj,Kj+(d-c),p+a);s.zq(a,d-1)Y0 O jc(Yb){U V2==2?fy(X0:V2==0?un(X0:kv(X0 Y0 Zy xd(Yc I V2==2)t9(X0;Xm V2==0)mg(X0;Yh t8(X0 Ws Y0 Y jd(Yb,S fz,Y qg=Vl I fz==0)U-Qu)Ud*q5;Xw v=t6(s.qO,Xs,Qu)Wg*0.001)-qg*Qu)Ud*q5-Qu)Wh*2e-6;U(Un+Ud>B&&Ud>0)?-Z7:v;}Xv py(Kf,S fz Ul uy=Hb gj U2 it=0;it<4000&&gj<600;it++){Q4,fz)X d<0&&isfinite(d)){uy+=-d;gj++;}}U gj?(uy/gj)/0.9:1e-6;}W qc xr;Xv xm=-Z7;Y4 qn(Yd I Un>B)U;Y f=s.qI(W6 f>xm){xm=f;xr=s;}}Y4 wl(Zw,X3,Qc){qc pz=s;Y T0=py(s,qv,0),qM=T0,zz=Vl/qM,zb=Zp Zi long it=0;Un>B;it++I(it&255)Qt Ul t=Zp Je/J 1e-9,qh-zb);qM=T0*pow(1e-4,q6);zz=Vl/qM;}Q4,0)X d<0&&We>=w8(d*zz)Qx!jc(X0)C xd(X0 X Un<pz.qt)pz=s;}s=Jb(pz);}Zt qb{W Xb qz=1000000;O xs=Zn S q7=0,qr T={},qQ[520],zw T Kw)Y7 np[528]{},nq[528]{},qs[528]{};Zy gu(Yd){Ya<Qk Q&w=zw[Xi];w=Xu w+(qQ[k]?2:-1),4,20);}jb(s);Ya<Qk)qr[Vw=qr[k]+qQ[k];q7=qr[N];}Xk qw(K6,Wu){U J{0,Ve-k,k-X2})Qw v3(Yd,Wu Qb=Xi;np[k]=Ve-k;nq[k]=k-X2;qs[k]=zw[v];qQ[k]=qs[k]*qw(v,k)Qw jb(Yd){Ya<Qk)v3(s,k)V9 q8(L Q1 V3 q7?qr[Um]-qr[Vc]:0 V9 mj Yi,S e)L{W L VH id=Uj,7,8,9,10,11,12,13,14,15};VH uy
{},bad{}W9 mk=[](L Y7*p)AL{VH K4}E r=0;r<2;r++){L Xj sh=r?a-b:e-b;Yx to=r?e:b;F i=r?b:a;i<to;i+=16){VH x=mk(np+i)-sh,y=mk(nq+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<Xj(to-i);bad|=d>8;uy+=d*mk(qs+i)G!gv(bad))U qz G gv(uy))U 0;VI t=(Jo uy<<16 Wv)+(Jo uy Wv)Uz t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qG=Xj __attribute__((__vector_size__(16)));Uc ml>O gw(S z4,S to,S sh,S&zd,ml&jp)L{if(z4>to)Ye S i=z4;W L qG id=Uj,7};qG uy{},wb{}W9 mk=[](L Y7*p){qG K4}Zi;i<=to;i+=8){qG x=mk(np+i)-Xj(sh),y=mk(nq+i)+Xj(sh);qG d=x>y?x:y;d=d>wb?d:wb;if(i+7>to)d&=id<=Xj(to-i);qG vi=d>Xj(8)X __builtin_memcmp(&vi,&wb,Wf vi))D uy+=d*mk(qs+i);}zd+=uy[0]+uy[1]+uy[2]+uy[3]+uy[4]+uy[5]+uy[6]+uy[7]Uz!jp(zd);}Uc ml>S zj(Yb,S p3,ml jp)L{if(xs)U 0;L Yg=X4;if(V2==2 Q j=m.j,d=c+1,z=-p3 X!gw(a,b-1,d-b,z,jp)||!gw(j,c,a-j,z,jp)||!gw(b,j-1,d-j-b+a,z,jp))U qz;U z G V2 Q Vf[c],u=qw(x,c),v=qw(y,a)X J Wq>8)U qz;U qs[a]*u+qs[c]*v-qQ[a]-qQ[c]G nq[a]+c-b+1>8||np[b]+b-a>8)U qz;Yx z=mj(a,b,c+1)Uz z==qz?z:z-p3 Qw kk(Yb,S zd I xs)U;Yx cr=q7;q7+=zd;L Yv=Vc,c=X4;if(V2==1){v3(s,a);v3(s,c)Ut V4<=c;++k)v3(s,k)X q7){Yk=cr?a:0;k<=(cr?c:U6);++k)qr[Vw=qr[k]+qQ[k]X cr&&zd)Yk=c+2;k<=N Uv qr[k]+=zd;}}};Xv rj;W Xw wm=0.253,rk=1.29,mo=1.16;W Xw drop=2.4;Y4 f4(Yd,J8 Q i=Uy,qk=Qh r=1./(Xp)V z9[24],zl=0.002+100.0*Xs;S*jz=ye.data()+24*u;Jj:zf[u]Q j=X6,p=Xo(j-1)V mf=sv(Wq*Xs Vs(Wq,lost=sv(p,v)*Xs Vs(p,v)R dv=Ue(v,i+(i<j)),du=Ue(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z3[j]Q8[Jx],pm=Yl[j]Jk[Jx];dCv=U8*pm-Ug*om;dCu=om*jg[u]-pm*qR[u]Ut{ll om1=Z3[Jx]Q8[j+1],pm1=Yl[Jx]Jk[j+1],om2=Z3[i]Q8[j],pm2=Yl[i]Jk[j];dCv=om1*Ug-pm1*U8;dCu=qR[u]*pm2-jg[u]*om2;}Y rn=zl*H 0.5,0.06*dv)+Xu 0.65*Y(dCv)Hn)V ro=zl*H 0.5,0.06*du)+Xu 0.65*Y(dCu)Hn)R te=((rn<=ro?2:1)<<16)|v;Y tf=p<0?0:lost-v1[p]V q9=mf-rj*co[Vx-ps*tf-(1-ps)*vf[v]*ka-H rn,ro)-zl*(0.25*abs(i-j)/N)X p>=0)q9-=kb*zl*(wh[p]/16.0)X v==zf[u].Xf())q9+=.35*zl;Y z=mf*r,reg=z-(vf[v]+v1[u])*r,di=abs(Jx-j),rp=r*co[Vx V pu=dCu*(r*q5),pv=dCv*(r*q5)V p4=Xu H pu+.1*du,pv+.1*dv),-1.,3.)V jh=.29*H 8.,.2*H du,dv))-.74*Kt.2*du)-.54*Kt.2*dv)V jq=1.9*z+3.02*reg-1.16*J 0.,reg)-1.18*tf*r-1.37*Kt rp);jq+=jh-.4*H 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zf[u].Xf());jq-=rk*(p>=0?wh[p]/16.:0.);jq-=mo*(.39*Xu pu,-1.,3.)+.25*Xu pv,-1.,3.)-.24*Xu H pu,pv),-1.,2.)+.71*p4+.51*Xu p4,0.,2.));q9=(1.-wm)*q9*(r*4.9)+wm*jq-drop*(Jx==j)R k=qk++;Yt k&&z9[k-1]<q9){z9[k]=z9[k-1];jz[k]=jz[k-1];--k;}z9[k]=q9;jz[k]=te;}}Xv ky(Yd Ul uy=J2;Ja)uy+=abs(Y(U8)*Yl[N]-Y(Ug)*Z3[N])*q5;U Xu 0.003*N/(uy+0.1),0.45,4.0);}Xk p5 T[32],f5[25][32];Y4 f6(J8,Zl sh Q cs=H sh,(Zl)Kv);Yf<32;++i Q h=f5[cs][i];p5[u][i]=cs?ye[u*24+h]:u;}}Y4 f7(Zl sh){Yf<=N;i++)qd[i][N]=qd[N][i]=0;Yk=1;k<=24;++k Ul rq=0,g=Hb j U2 i=1;i<=k;++i)g+=Vl/i;Yf<k;++i){rq+=g/k;g-=Vl/(Jx);Yt j<32&&(j+.5)<32*rq)f5[k][j++]=i;}}F Kl){f6(u,sh)Qj)qd[Vx=(sr(Wq&Xt+((sr(Wq X1<<19);}}Xk f8=2,GAP=6,f9=3;W8 rs(Kf,Q1){Zq r=X7 R u=U1 Zq(M(r))*N)Ub X S(r>>Kn(r Wv Xq)*na)Wv];Xm(r&3)Qt&&x0)u=yg[((r Wv Xq)*x0)Wv]R id=0,x=Uy,e=p5[u][(r>>35)&31]R v=e Xq;if(U1 r>>47)&7)<f8 Ku){id=((r>>56)*Xx)>>8;v=X9[id]X v<0||Xo(x+1)==v){id=qi.wf(u,id,(r>>4)&255);v=X9[id Wc}e=v V9 y=X6 X W0 O zi=x<y;O za=((e Wv)&&((r>>40)&3))?O(e X1:O(r>>42&1)R vh=1+U1(r>>50 Xq)*GAP)>>14)X U1 r>>43)&7)<f9)vh=za?zn[v]:zr[u];{if(za?(x+S(zi)<Ve-8||x+S(zi)>X2+8):(y-S(zi)<Wp-8||y-S(zi)>Uo+8))D Y8!(e Wv)&&f8>S(r>>47&7)Ku Q ct=id;vh
=Hd(za){Yt y+vh<N&&qi.ql[Z[y+vh-1]][ct]==Z[y+vh])++vh Ut{Yt x>=vh&&qi.ql[Z[x-vh]][ct]==Z[x+1-vh])++vh;}}S z=za?y+vh:x+1-vh;Yv=Vc=zi?H x+1,K9,z)):y;S b=V0=zi?(za?y:x+1):H x,J y+1,z))R c=zi?J y,H N,z)):x+1;X4=c-1;S i=a?Hc-Js,j=Z[b-1],k=Ke-1],A=Hc],qQ=Z[b],qS=c==N?N:Ke];M g=qd[i][qQ]+qd[j][qS]+qd[k][A],h=Vk[i]+Vk[j]+Vk[k];Wg=S(g&Yu-S(h&Yu;Wh=S(g Wi-S(h Wi;Ud=(Z3[c]Q8[b])*(Vt)-(Yl[c]Jk[b])*(Vn);Ye}Xk v4 T[6],xc T,nt;Xv rt,j3;W Y7 kc Q7;Y1 S p6(Yd,Yv,S c V8=Hc-1],v=Ke-1],Vf[c]Uz kc[u][y]+kc[v][x]-kc[u][x]-kc[v][y];}Y4 wn(Yd,J8 Q a=Uy+1,n=0,k[6]X a<N)F z=0;z<Kv;z Kr b=Yo[ye[24*u+z]Xq]R d=abs(b-a)X!b||d<2 Xe v=Z[b-1],Vf[b]R A=Ue(x,b)+Ue(y,a)R B=Ue(u,b-1)+Ue(v,a-1)R g=p6(s,Uw-S(rt*28000*Qu(d)/N+.16*H 9,H A,B)))W6 n>=6&&g<=k[5]Xe t=H n,5);Yt t&&k Kx<g)k[t]=k Kx,v4[u][t]=v4[u]Kx,--t;k[t]=g;v4[u][t]=y;n=H 6,n+1);}xc[u]=n Y0 O ru(Vr&r,Q1,S qp,S wi V8=Xh(N),x=Uy+1 X!xc[u]||x>=N)J9 y=Yo[v4[u][Xh(1+Xh(xc[u]))]]X x>y)V1(x,y)X!x||x+1>=y)D Yv=0,b=0,c=0,d=Qh qj=-1e99;Ym<nt;j++){Zq w=U3 R i=1+U1(w Ub*qp)Ub R k=(w&15)<(Zl)wi?i:1+U1(w>>8 Xq)*qp)Wv)R A=x-(w&16?i:0),qS=y-(w&16?k:0),B=A+i,qQ=qS+k X!A||A<0||B>=qS||qQ>=N Xe f=w&16?p6(s,A,qS):p6(s,B,qQ);ll qt=(Z3[qQ]Q8[B])*(Yl[qS]Jk[A])-(Yl[qQ]Jk[B])*(Z3[qS]Q8[A])V q=f-qt*j3;if(q>qj)qj=q,a=A,b=B,c=qS,d=qQ,Ud=qt G!a)K2;m.j=c;P jy=Vg Q x=Q2,y=Z[j-1],v=Ks,w=Z[j]Ht(y,w),t=sr(x,w)Hu;};jy(a,c);jy(b,d);Ye}Xv p7[4096];Xk bc,bd;W8 fan(Vr&r,Q1,Xz rw,Y&z2){Zq a=U3,b=U3 R u=U1 Zq(M(a))*N)Ub X S(a>>Kn(a Wv Xq)*na)Wv];Xm!(a&3)&&x0)u=yg[((a Wv Xq)*x0)Wv]R i=Uy+1,e=p5[u][a>>35&31],v=e Xq;if(S(a>>46&7)<f8 Ku){v=X9[(a>>56)*Xx>>8 Wc e=v V9 j=X6 X i==j||i-1==j)D O za=e Wv&&(a>>40&3)?O(e X1:O(a>>42&1)X za?Ue(v,i-(i>j))>8:Ue(u,j-(i<=j))>8)J9 x=i==N?N:Ks,y=!j?N:Z[j-1];ll q=Z3[j]Q8[i],p=Yl[j]Jk[i]V qL=q5*qg*p,qE=q5*qg*q;S vh=S(a>>43&7)<f9?(za?zn[v]:zr[u]):1+U1(a>>50)*bd)>>14)R mn=i<j?(za?j+1:0):j+1,mx=i<j?(za?N:i-1):i-Hd(mn>mx)D Wu=za?H mx,j+vh):J mn,i-vh);M l=qd[Vx,h=Vk[u]+Vk[y];Xw zl=W4;Y th=1/zz,qj=Hb be=-1;Wb<bc;t Kr w=k+(za?t:-t)X w>mx||w<mn)w=za?mn+t-1:mx-t+Hd(w<mn||w>mx)Y3 S o=w?Z[w-Js,d=w<N?Z[w]:N;M ge=l+qd[y][d]+qd[o][x],p3=h+Vk[o]R dg=S(ge&Yu-S(p3&Yu,dr=S(ge Wi-S(p3 Wi V xv=p7[b&Jh]*th;Y z=rw+dg*zl-dr*2e-6-(Z3[w]Q8 Qy*qL+(Yl[w]Jk Qy*qE+xv;if(z>qj){qj=z;z2=xv;be=w;Wg=dg;Wh=dr;Y3}b>>=12 G be<0)D k=be;Vc=H{i,j,k});X4=J{i,j,k})-1;V0=i+j+k-Vc-X4-1;Ud=(Z3[k]Q8 Qy*p-(Yl[k]Jk Qy*q;Ye}Xk wo,yl;Wn lift(Yc,qb&w,Y xv,X8,RNG&r Q Yw=Um;O q0=b-a<c-b;if(H b-a,c-b)>4||c-a<3)D Zq fa[8]={}W9&jz=q0?vz:pb;P jy=Yp v W3*p=&jz[v9*v]E z=0;z<v9;z++)fa[z]|=p[z];}R l=q0?b:a,h=q0?c:b;Yk=q0?a:b;k<(q0?b:c)Uv jy(Xi)R p T,t T,n=0,f=0;O bg=yl&&Xh(16)<yl;S kl=-1;F d=0;d<h-l;d Kr k=q0?l+d:h-d-1,x=Xi;O bh=fa[x>>6]>>(x&63)&1 X!bh&&bg&&k==kl){bh=Qa jy(x)G bh I n>=wo)D t[n++]=x;if(bg&&((q0?zn[x]:zr[x])>1))kl=k+(q0?1:-1)Ut p[a+f++]=x G!n||!f)D if(q0){J4(Jc+a,Jc+b,p+a+f);J4(t,t+n,p+c-n)Ut{Ji(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);J4(Jc+b,Jc+c,p+a+n)V9 dg=0,de=0,zj=-Jz,u=Xo(a-1),v=u;ll po=Z3[a],dc U2 i=a;i<=c;i Kr x=i==c?Xo(c):p[i],y=Xo(i);M j=sr(u,x),k=sr(v,y);dg+=S(j&Xt-S(k&Xt;de+=S(j X1-S(k X1;u=x;v=y;if(i==c)Y3 S d=Ue(x,i)X d>8)D zj+=d*w.zw[x];dc+=(po-Z3[Yo[x]])*jg[x];po+=qR[x]G Un+dc>B||dg*Vm-de*2e-6-qg*dc*q5+xv<=qa*zj)D J4(p+a,p+c,Jc+a);s.zq(a,c-1);Un+=dc;s.Gi+=dg;s.Ei+=de;s.pr();w.kk(Va,zj);Ye}Xv uz[65536],cu,u0;Xk rx,cv;Wn bj(Vr&r,Q1,Xz qa
,Y&z2 Q a=(x0&&Xh(4)Qt)?(Yo[Qz]+1)%N:Xh(N)R x8=H N-a,Xh(16)<cv?zn[Hc]]:1+Xh(rx))R b=a+x8,Vf[b-1],ng=0,nh=N-x8;F i=a;i<b;i++V8=Ks;ng=J ng,Wp-i+a);nh=H nh,Uo-i+a)E v:zv[u]U0 X6<a)ng=J ng,X6+1)E Wa U0 X6>=b)nh=H nh,X6-x8)G ng>nh)J9 l=Xo(a-1),h=Xo(b)W9 q9=Vg){M z=sr(i,j)Uz S(z&Xt*W4-S(z X1*2.e-6;}V ka=Kg*(Vt),cw=Kg*(Vn)V c0=q9(l,x)+q9(y,h)-q9(l,h)-ka*Z3[a]+cw*Yl[a];Zl zs=U3 Xq;Y qM=cu/zz,ss=Hb qy=-1;Y qj=c0+qM*u0*uz[U3 Xq]-H 2.e-3,qa*8);Yk=ng;k<=nh+x8;k++I(k>=a&&k<=b)||(k<a?k:k-x8)<ng||(k<a?k:k-x8)>nh Xe i=Xo(k-1),j=Xo(k)V z=q9(i,x)+q9(y,j)-q9(i,j)-ka*Z3[k]+cw*Yl[k]V nx=uz[(zs+k)Xq]*qM;if(z+nx>qj)qj=z+nx,qy=k,ss=nx G qy<0)D Vc=H a,qy);X4=J b,qy)-1;V0=qy<a?a:b;xh(X0;z2=J 0.,ss);Ye}Xk gx,mp T[12],nr T;Y4 z5(){Xy Q n=Qh jj[12]E Z4{if(qs[Vx<-1e6 Vv x=qs[Vx-ka*v1[u]R t=H 11,n)X n==12&&x<=jj[11])C Yt t&&x>jj Kx)jj[t]=jj Kx,mp[v][t]=mp[v]Kx,t--;jj[t]=x;mp[v][t]=u;n=H 12,n+1);}nr[v]=n;}}Xk p8;Xv km,xe,p9;Xv tg,bk,bl,xn;W array<ll,3>bm[24];Xk zg;Xk gy,ua;Xv ti;Xk nu Q7;Xk cx,bn;Uc qM,class qG>AL Y1 Zy swing(qM*A,S x,S y,S Vi,S Y9){qM t[528];Yx n=x+y,qP=32/Wf(qM)W9 z2=[](qM*to,L qM*z4,S n,qM jy)AL{S i=0;qG v Zi;i+qP<=n;i+=qP){Ys&v,z4+i,32);v+=jy;Ys to+i,&v,32)G i<n I n>=qP){Ys&v,z4+n-qP,32);v+=jy;Ys to+n-qP,&v,32)Ut for(;i<n;i++)to[i]=z4[i]+jy;}};z2(t,A,n,0);z2(A,t+x,y,Vi);z2(A+y,t,x,Y9)Y0 Zy wp(Hl Q1,S zd I w.xs){xd(X0;U;}L Yv=Vc,x=V0-a,y=Um-V0,n=x+y,e=a+n,q=H x,y)R*p=Up X q<=4){W Q9 id=Uj,7};W L VS is=Uj,7}Jy up=x<=y;Yx l=n-q,z4=up?q:-q,Vi=up?0:q,e4=a+(up?l:0),take=up?a:V0;Yx dO=up?S(Z3[a]Q8[V0]):S(Z3[e]Q8[V0]),dP=up?S(Yl[a]Jk[V0]):S(Yl[e]Jk[V0])R fb[4];Ya<q Uv fb[k]=p[take+k]R*L TO=(S*)Z3+1,*L TP=(S*)Yl+1;P vv=Yp o)AL{Yx k=a+Vi+o;Q9 in=id<l-o;L VS is2=is<Xj(l-o)W9 bo=Yp*A,S jy)AL{VI v,w;Ys&v,A+k+z4,32);Ys&w,A+k,32);v=in?v+jy:w;Ys A+k,&v,32);}W9 gz=[&](Y7*A,S jy)AL{VS v,w;Ys&v,A+k+z4,16);Ys&w,A+k,16);v=is2?v+Xj(jy):w;Ys A+k,&v,16)Uz v;};bo(p,0);bo(TO,dO);bo(TP,dP);gz(w.np,z4);gz(w.nq,-z4);gz(w.qs,0);}X up)F o=0;o<l;o+=8)vv(o);Yh F o=(l-1)&~7;o>=0;o-=8)vv(o)R uo=TO[e4-1],up2=TP[e4-1];Ya<q Uv{Yx v=fb[k],z=e4+k;L P&f=m4[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.np[z]=f.e-z;w.nq[z]=z-f.l;w.qs[z]=w.zw[v];}V4<e Uv Yo[U7]=k Ut{S*z=p+a,t T X x<y){Ys t,z,Yy*x)Qd(z,z+x,Yy*y);Ys z+y,t,Yy*x)Ut{Ys t,z+x,Yy*y)Qd(z+y,z,Yy*x);Ys z,t,Yy*y);}ll o=Z3[a],r=Yl[a];V4<e;k++Qb=U7;P&z=m4[v];X6=k;Z3[Vw=o+=z.o;Yl[Vw=r+=z.p;w.np[k]=z.e-k;w.nq[k]=k-z.l;w.qs[k]=w.zw[v];}}S cr=He;He+=zd;if(cr||He Q zb=cr?Jp[a]:0;V4<e;k+=8){VS u,v,c;Ys&u,w.np+k,16);Ys&v,w.nq+k,16);Ys&c,w.qs+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Q6(u,VI);Ys w.qQ+k,&d,32);}V4<e Uv Jp[Vw=zb+=w.qQ[k]X He I!cr)fill(Jp+1,Jp+a+1,0)X!cr)fill(Jp+e+1,Jp+N+1,zb);Xm zd)Yk=e+1;k<=N Uv Jp[k]+=zd;}Y8 Vc)s.mf(Vc-1);s.mf(Vc+y-1);s.mf(X4)Ws;}Zt u1{S z6 T[16],j7=0;O jo=Zn Zy je(){W7 Vp(z6[u],16,-1)E Z4 Wb<Xx;t++Qb=X9[t]X v>=0)z6[v][t]=u;}}Zt g0{S i,j,k;}R ry(Yd,S g,g0*vw,S e5 I!jo||Xx<4)U 0;Yx u=Z[g-1],v=Z[g]R m=0,l=0,r=0,p3[4],y7[4],t=j7;P g1=Vg,Wu I i<j?(k<i||k>j):(k>j&&k<i))vw[m++]={i,j,k};}X++j7>=Xx)j7=0;P jy=Vg,S t Q a=Q2,b=Z[j]R h=i-1,k=j+1;h=K9,i-zr[a]),k=H N,j+zn[b]);g1(i,j,k);g1(i,j,h);};Xb nw=2;F z=0;z<Xx;z++){t=(t+1==Xx?0:t+1)R a=z6[v][t],b=X9[t]X a==u||b==v Xe i=a==-1?-1:Yo[a]+1,j=b==-1?-1:Yo[b]X i==-1&&j==-1)C O p=l<nw&&a!=-1&&i!=g+1,q=r<nw&&b!=-1&&j+1!=g;F x=0;x<l;x++U0 p3[x]==a)p=Zn F x=0;x<r;x++U0 y7[x]==b)q=false X(p||
q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)g1(g,j,i)X p){p3[l++]=a;jy(i,g,t)G q){y7[r++]=b;jy(g,j,t)G l>=nw&&r>=nw)Y3}U m;}}xf;Zt Tide{S at=2048,rz[32768]R je(ll c,ll g,ll e)L{Zq t=c*Jw+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}O bp(Yb,Y kz V3 at-rz[je(Un+Ud,s.Gi+Wg,s.Ei+Wh)]<=32 Qw jr(Yd){rz[je(Un,s.Gi,s.Ei)]=++at;}}uq;Xk ub[24][3],u2[24][3];Zt Relief{Y zm=0,mq=0,zu,js,k2,ki=0,rr[506],bb[506];V6 rf[506],bf[506];Zy jb(){zm=0 Qw kk(Yd,Y q6){zu=Vm;js=Xp V j6 T;Vq(v1,N,rr);Vq(vf,N,bb);rr[N]=bb[N]=-1e9;Ya<U6;Kh,v=Z[Vw;Zl e=Vk[u];j6[k]=v1[u]+vf[v]-Hj*zu+(e Xn V9 x=U6-J 1,N/32);Ua(j6,j6+x,j6+U6)V h=j6[x]+.035*js X!ki)ki=h;Yh ki+=.22*(h-ki);mq=J.03*js,ki);zm=.855;zm*=Xu.958-q6,0.,.16)*6.25;k2=.70*js;F u=0;u<=N;u++)rf[u]=V6(rr[u]-mq),bf[u]=V6(bb[u]);}Z1 V6 e6(J8,K6,M e)L{Y z=rr[u]+bb[v]-Hj*zu+(e Xn;U V6(zm*Xu z-mq,0.,k2));}Z1 Y tj(S x,S y,S z,S A,S B,S qS,M e,M f,M g,M h,M i,M j V3 e6(x,B,e)+e6(y,qS,f)+e6(z,A,g)-e6(x,A,h)-e6(y,B,i)-e6(z,qS,j);}Z1 Y jy(Yb)L{if(!zm||V2)U 0.;Yg=X4;S x=a?Hc-Js,y=Z[b-1],z=Ke],A=Hc],B=Z[b],qS=c+1<N?Ke+Js;U tj(x,y,z,A,B,qS,qd[x][B],qd[y][qS],qd[z][A],Vk[x],Vk[y],Vk[z]Hi z7;Zt cy{Zt Way{Xj a,b;S ny;Jm Ring{Way t7[2];};Ring mem Q7;Zt tk{Xj i,j,x,y;};tk jr(Yb,S g Q l=Vc,c=V0,h=Um;S q8=g==l?h:g==c?l:c,u3=g==l?c:g==c?h:l;Yv=Z[g-1],b=Z[g],x=Xo(q8-1),y=Xo(u3)Uz{(Xj)a,(Xj)b,(Xj)x,(Xj)y}Qw tl(tk u I ji)V1(u.i,u.j),V1(u.x,u.y)W9&h=mem[u.i][u.j]R n=2;Wu=0;Yt k<n-1&&(h.t7[k].a!=u.x||h.t7[k].b!=u.y))k++Zi;k;k--)h.t7[k]=h.t7[k-1];h.t7[0]={u.x,u.y,uq.at}V9 nz(Yd,S g,u1::g0*e5,S tc Q a=Z[g-1],b=Z[g]W9&h=ji?mem[b][a]:mem[a][b]R n=2;Jj=0;v<n;v++W3 q=h.t7[v]X!q.ny)Y3 S x=q.a,y=q.b;if(ji)V1(x,y)R i=x<0?0:Yo[x]+1,j=y<0?N:Yo[y]X i==g||j==g)C P jy=Yp p,S q,Wu I p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;if(k==q||k==p)U;e5[tc++]={p,q,k};}X j<N)jy(g,j,i);Xm i>0)jy(i,g,j)Kc tc;}}vq;Zt Memo{Zt Cell{Zl z9;S ny;V6 k3;}r3[65536];Zl ur(Yb){Zl x=Z[Vc]*509+Z[V0],y=Z[X4]*509+Z[V0-1];Zl z=(Xo(Vc-1)+1)*509+Xo(Um)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}r4;Xk kn;Wn v5;W Xb r5=5;Wn xg(Hl Q1,Y k3,X8,S zy I zy==zg)v5=false,kn=8;Zl je=r4.ur(X0;P&bq=r4.r3[je Wv];V6 g2=k3;if(bq.ny&&bq.z9==je&&uq.at-bq.ny<1024&&k3<=bq.k3+.024*xn)J9 p3=Jz;bm[zy]={Un,s.Gi,s.Ei}W9 no=[]Vz{D}R v=w.zj(Va,p3,no)X v==w.qz)D wp(s,w,m,v);k3-=v*qa;S g3[3]={Vc,Vc+Um-V0,Um}R g=-1;Y w5=1e5;P tn=Yp k I k<=0||k>=N)U;S x=Z[k-1],y=Xi;M e=Vk[x]V z=Hj*Vm-.002*((e Wi*.001)-v1[x]-vf[y]X z<w5)g=k,w5=z;}E t=0;t<3;t Kr k=g3[t];tn(k);ub[zy][t]=Xo(k-1);u2[zy][t]=Xo(k);}Yk=zy+1;k<=zg Uv Ym<3;j Kr x=ub[k][j]X x>=0&&Xo(Yo[x]+1)==u2[k][j])tn(Yo[x]+1)G g>0 V8=Z[g-1],v=Z[g]R k2=H Kv,bn)R n=H gx,nr[v])V qj=zy?-xe:0.,mr=Qh k4=zy?-xe-bk*xn:0.;Y tp=zy?bl*xn:0.;qx wq,uc;S r6=N,r7=N Jy ym=zy&&!v5;Y Y9=qj,vj=0.;S x4=k2+n;S br=x4?cx:0;u1::g0 j2[64]R tc=xf.ry(s,g,j2,r5);tc=vq.nz(s,g,j2,tc)Kw)Xk ci[136],cj[136],ck[136]R ns=0;Yx*qL=Up,*qE=Yo.data();L Z32*TO=Z3,*TP=Yl;F t=tc;t--;W3&o=j2[t]X o.i==o.j||o.i==o.j+1)C ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k G br Q pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]E z0=0;z0<x4;z0 Kr z=k2==n?(z0>>1)+((z0&1)?k2:0):z0,i=g,j=g;if(z<k2)j=qE[ye[u*24+z]Xq];Yh i=qE[mp[v][z-k2]]+1 Jy in=i>j;L Yv=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U1 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}F t=0,z=0,vh=1;t<br;t
+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=J l0[z],k0[z]-vh);ck[ns+1]=H h1[z],k1[z]+vh);ns+=use[z]X++z==x4)z=0,++vh;}}F t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Q9 qT=Jo{}+524287;L V6 sf=Vm,cf=Kg,pf=qa,sc=.72*xn,sl=z7.zu,li=z7.k2,st=z7.zm,rm=k3;Yx*lk=(Yx*)Vk,*jn=(Yx*)qd;P n5=[](VI x)AL{U Q6(x,VF);}W9 bt=[Ko,q-(q>0?Jo{}+1:Jo{}))Uz q==0?Jo{}+N:x;}W9 ms=[Ko,q+(q==N))Uz q==N?Jo{}+N:x;}W9 fc=[&](VI x,VI y,VI e)AL{VF z=(VF)q1(z7.rf,x)+(VF)q1(z7.bf,y)-n5(e&qT)*sl+n5(Jo((VU)e Wi)*2e-6f;z=z>0?z:(VF){}Uz z<li?z:(VF){}+li;}Kw)W V6 tq[136];W Zl char jm[17];{L V6 w5=V6(k4)-1e-6f;Wb<ns;t+=8){Q9 qF=*(VI*)(ci+t),qK=*(VI*)(cj+t),qN=*(VI*)(ck+t),lo2=qF<qK?qF:qK,hi2=qF+qK-lo2,qJ=lo2<qN?lo2:qN,qQ=hi2>qN?hi2:qN,qS=qF+qK+qN-qJ-qQ;VI ok=(qN!=lo2)&(qN!=hi2)&~((qJ==Vc)&(qQ==Um)&(qS==g3[1])W6!w.xs)ok&=(n6(w.nq,qJ)+qQ-qS<=8)&(n6(w.np,qS)+qS-qJ<=8);Q9 x1=bt(qF),y1=ms(qF),x2=bt(qK),y2=ms(qK),x3=bt(qN),y3=ms(qN);Q9 f1=q1(jn,x1*505+y2),f2=q1(jn,x2*505+y3),f3=q1(jn,x3*505+y1);Q9 l1=q1(lk,x1),l2=q1(lk,x2),l3=q1(lk,x3);L VU A=(VU)(f1+f2+f3),qD=(VU)(l1+l2+l3);Q9 po=q1(TO,qF),pp=q1(TP,qF);VF v0=rm+n5(Jo(A&(VU)qT)-Jo(qD&(VU)qT))*sf-n5(Jo(A Wi-Jo(qD Wi)*2e-6f-(n5(q1(TO,qN)-po)*n5(q1(TP,qK)-pp)-n5(q1(TP,qN)-pp)*n5(q1(TO,qK)-po))*cf;if(He)v0+=pf*n5(q1(Jp,qQ)-q1(Jp,qJ)W6 st){ok&=v0+sc>w5;v0+=st*(fc(x1,y2,f1)+fc(x2,y3,f2)+fc(x3,y1,f3)-fc(x1,y1,l1)-fc(x2,y2,l2)-fc(x3,y3,l3));}*(VF*)(tq+t)=v0;jm[t>>3]=lanes(ok&(v0>w5)Hi Wb<ns;t+=8){for(Zl f=jm[t>>3];f;f&=f-1 I tq[t+Xr(f)]<=V6(k4)-1e-6f)C Yx q=t+Xr(f),i=ci[q],j=cj[q],k=ck[q],a=H i,j),b=J i,j),qJ=H a,k),qQ=J b,k),qS=a+b+k-qJ-qQ;Yx xi=i?qL[i-Js,yi=i<N?qL[i]:N,xj=j?qL[j-Js,yj=qL[j],xk=k?qL[k-Js,yk=k<N?qL[k]:N;L ll po=TO[i],pp=TP[i];qx h;h.a=qJ;h.b=qS;h.c=qQ-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);M e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qD=Vk[xi]+Vk[xj]+Vk[xk];h.yb=S(A&Yu-S(qD&Yu;h.yd=S(A Wi-S(qD Wi V v0=k3+h.yb*Vm-.000002*h.yd-h.dC*Kg;S d=w.q8(h)V cz=Kd(z7.zm I v0+qa*d+.72*xn<=k4)C v0+=cz=z7.tj(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vk[xi],Vk[xj],Vk[xk])G v0+qa*d<=k4 Xe p=w.zj(s,h,d,Yp z){U v0<=qa*z+k4;}W6 p==w.qz||v0<=qa*p+k4 Vv vr=k3+jd(s,h,1,qg)+cz;Y kz=vr-qa*p;if(kz<=k4)C array<ll,3>z9{Un+h.dC,s.Gi+h.yb,s.Ei+h.yd}R ix=zy;Yt ix<=zg&&bm[ix]!=z9)ix++X ix<=zg Qx kz>0 I uq.bp(s,h,kz)||!qm(s,h))C P c2=vq.jr(s,h,g)X zy&&kn){--kn;if(xg(s,w,h,p*qa,W1(c2);Ye}}vq.tl(c2);wp(s,w,h,p);Ye}{P g4=Yp x,S y,M e I x==N||y==N)U 0.;Y q=Wz Uz q-Hj*Vm+.002*((e Wi*.001);}V e5=J{g4(xi,yj,e1),g4(xj,yk,e2),g4(xk,yi,e3)});kz+=H tp,tg*e5)X kz<=(ym?Y9:qj)Xe x=qL[qJ],y=qL[qQ-1]X gy-nu[x][y]<ua)kz-=ti*xn;if(kz<=(ym?Y9:qj)||!qm(s,h)Qx kz>qj I ym)uc=wq,Y9=qj,vj=mr;qj=kz;wq=h;mr=vr;r6=x;r7=y;}Xm h.a!=wq.a||h.b!=wq.b||h.c!=wq.c){uc=h;Y9=kz;vj=vr;}k4=J k4,(ym?Y9:qj)-tp);}}Y8 wq.b){cy::tk t7=vq.jr(s,wq,g)X xg(s,w,wq,mr,W1(t7);Ye}nu[r6][r7]=gy;if(uc.b&&!v5){v5=Qa cy::tk t7=vq.jr(s,uc,g)X xg(s,w,uc,vj,W1(t7);Ye}}}}qx fd;fd.a=Vc;fd.c=X4;fd.b=g3[1];fd.dC=-Ud;fd.yb=-Wg;fd.yd=-Wh;wp(s,w,fd,-v);bq={je,uq.at,g2};D}Zt bv{S pl=0,n T,zh T;Zy kk(Yd){++pl;Ya<N;Kh,v=Xo(k+1)X n[u]&&zh[u]==v)n[u]++;Yh n[u]=1,zh[u]=v;}}Y zm Yi V3 n[a]&&zh[a]==b?Kt Y(n[a])/J pl,1)):0.;}}xt;Zt tr{using fi=Zq;W Xb qT=3841,qC=8192,qN=12288,qK=4096;Zt Arc{Xj v,kl;Jm c3{S bw,ql;Y tq;Jm Set{fi z9;S bx;ll xw;fi sig;Jm Map{Set jf[qT+1]R qk=Hb jz[qC]={};Y7 Vi[4][qK],ql[4][qT+1];Zy jb(){qk=0;memset(jz,0,Wf(jz));memset(Vi,0,Wf Vi)V9 j7(fi x){Zl g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yt jz[g]&&jf[jz[g]].z9!=x)g=(g
+1)&(qC-1)Uz g V9 jy(fi x,fi sig=0 Q&i=jz[j7(x)]X!i){i=++qk;jf[i]={x,-1,0,sig}E Qm<4;b++W3&w=Vi[b][(sig>>(b*12))&(qK-1)];ql[b][i]=w;w=i;}}U i;}}bz[2];c3 r8[2][qN];Arc b3 T[qN];Y7 p[qT]T;fi z9[512],kg[qT],tag T,vs[qT]R n=Hb J5=3840;Y zb=0.283,ql=zb;tr(){RNG r(93979)E z=0;z<512;z++){z9[z]=(U3&~511ull)|z;if(z<505)tag[z]=U3&~(fi(qK-1)<<((z&3)*12)Hi Zy gs(Yd,Y q6 I q6<ql||n>=J5||n>=qT-1)U;Vq(Up,N,p[n++]);ql+=(.985-zb)/J5 Qw ts(Zw,Y vi,S xx=0,Y qg=1.){Vq(Up,N,p[n])R r=n+1-xx;Vp(kg,r,0);Vp(vs,r,0);Map*x=bz,*y=bz+1;c3*u=r8[0],*v=r8[1];x->jb();x->jf[x->jy(0)].bx=0;u[0]={N,-1,0}V zu=W4;Y qj=V5;S end=-1,n7=-1;Y z2=0;P w=[&]Yi){M h=qd[a][b]Uz(h&Yu*zu-(h Xn;}R by[qT];Ya<N;K8 y->jb();Ym<r;j++Qb=p[j+xx][k];kg[j]^=z9[v];vs[j]^=tag[v];by[j]=y->jy(kg[j],vs[j])V9 q=Hb ct=Xi,kb=k?Z[k-Js;z2+=w(kb,ct)Q8[k]*jg[ct]*q5*qg;F h=1;h<=x->qk;h++){Set&z4=x->jf[h]X z4.bx<0)C F Qm<4;b++)F t=y->Vi[b][(z4.sig>>(12*b))&(qK-1)];t;t=y->ql[b][t]){fi zd=z4.z9^y->jf[t].z9;S z=zd&511 X(z&3)!=b||z>=N||zd!=z9[z]||lo[z]>k||hi[z]<k Vv vr=-1e30;S arg U2 i=z4.bx;i>=0;i=u[i].ql Ul f=u[i].tq+w(u[i].bw,z)X f>vr)vr=f,arg=i;}vr-=z4.xw*jg[z]*q5*qg;Set&to=y->jf[t];to.xw=z4.xw+qR[z]X q>=qN)C b3[k][q]={(Xj)z,(Xj)arg};v[q]={z,to.bx,vr};to.bx=q;if(t==by[r-1]Q zh=k+1<N?Z[Vw:N;Y f=vr-z2+w(z,zh)-w(ct,zh)X f>qj)qj=f,end=k,n7=q;}++q;}Y8!q)Y3 V1(Wq;V1(x,y)G end<0)U;P yo=Z;Yk=end;k>=0;k--W3 a=b3[k][n7];n7=a.kl;yo[k]=a.v G q3(yo)&&w9(yo)>s.qI()+V5 I zx(yo)<=B)s.jb(yo),Vu Xm qg<2.5 Kq<vi)ts(s,vi,xx,qg==1.?1.5:2.5 Hi};W tr wr;Zt Flow{Zq tt T[8]={};Y7 kl T={},p4 T={}R tu=Qh wp=1.,nov=1.,wt=1.,wu=-1.;Zy yp(Yd,Y qu Q dif=0,jy=0,r9=0;Ya<N;Kh,v=k==U6?N:Z[Vw;Zq&jz=tt[u][v/64],h=Uk(v&63);dif+=v!=kl[u];jy+=!(jz&h);jz|=h;r9+=H 12,abs(p4[u]-k));p4[u]=k;kl[u]=v G++tu==1)U;Y z=dif+.03*N;wp+=.2*Qu(dif)/N-wp);nov+=.2*(jy/z-nov)V b4=Xu r9/(9.*z)-(1.23-.46*qu),-.55,.55);wt=exp(0.5625*b4)V g5=nov;if(wu<0&&qu<km&&qu>=.18&&g5<0.07){wu=qu;km=qu;}}}vu;Zt b5{S mt=1,g6=12,ha=5;S hb=2048,wi=5;Y b6=.35,zb=.28;Zt b7{ll qt;Y z9;S cl,kz,hc,zd;Jm List{b7 a[16]R n,g7;Zy e4(b7 q Q j=n++;Yt j&&a[j-1].z9<q.z9)a[j]=a[j-1],--j;a[j]=q;}Jm n8{qx m;S mid=0,zd=Qh q9=0,z9=0;};Xv g8(Y amp,Zl wg,J8,Uh amp*uz[((wg^Zl(u*509+v))*0x9e3779b9u)Wv];}O g9(Yd,L qb&w,S h,X8,Y xv,Y n9,Zl wg,n8&yo){List zi[41],q0[41]R tv[2]={};Xw zu=W4 Jy c4=vc+s.qO>=1.;Yx f=Z[h-1],t=Z[h];Zl ki=qd[f][t]E za=0;za<2;za Kr n=za?N-h:h;P ea=za?q0:zi;F kd=0;kd<=H n-1,g6);kd Kr i=za?h+kd:h-kd;J8=za?Ks:Q2 X Ue(u,h-1+za)>8||(!kd&&mt==2))C P&q=ea[tv[za]];q.n=0;q.g7=u X!kd)q.e4({0,0,h,0,0,0});Yh F x8=1;x8<=H n-kd,ha);x8 Kr c=za?i+x8:i-x8;qx m;Vc=za?h:c;V0=i;X4=(za?c:h)-1 X!qm(X0)Y3 S zd=w.zj(Va,Jz,[]Vz{D}W6 zd==w.qz Xe p=c?Ke-Js,d=c<N?Ke]:N;Zl p3=qd[p][d]+qd[Q2][Ks];Zl jq=za?qd[p][t]+qd[Q2][d]:qd[p][Ks]+qd[f][d]R g=S(jq&Yu-S(p3&Yu,r=S(jq Wi-S(p3 Wi;ll c5=(Z3[Um]Q8 Qy*(Yl[i]Jk[Vc])-(Yl[Um]Jk Qy*(Z3[i]Q8[Vc]);q.e4({c5,g*zu-r*.000002-c5*Kg-zd*qa,c,g,r,zd})G q.n)++tv[za];}}Yz<tv[0];a++)F Qm<tv[1];b++W3&x=zi[a]W9&y=q0[b]R u=x.g7,v=y.g7 X(u==f&&v==t)||(mt==3&&u!=f&&v!=t))C Zl e=qd[Vx R g=S Hj-S(ki&Yu,r=S(e Wi-S(ki Wi V vk=g*zu-r*.000002+xv;Y wv=g8(n9,wg,Wq V ud=Q0;Yf<x.n;i++W3&l=x.a[i]X c4&&l.z9+y.a[0].z9<ud)Y3 Ym<y.n;j++W3&z=y.a[j]X c4&&l.z9+z.z9<ud)Y3 qx m;Vc=l.cl;X4=z.cl-1;V0=Uy+1;m.j=X6;Wg=g+l.kz+z.kz;Wh=r+l.hc+z.hc;Ud=l.qt+z.qt;S zd=l.zd+z.zd;Y d=W5,qg)-qa*zd;if(d+xv<=0 Vv q7=d+xv+wv;if(q7>yo.
z9)yo={m,h,zd,d,q7},ud=Q0;}}}U yo.mid!=0;}Y4 tw(Hl n8&yo W3&m=yo.m;S h=yo.mid;P b=Jc X V0<h)rotate(b+Vc,b+V0,b+h)X m.j>h)rotate(b+h,b+m.j,b+Um);Hk)Ws;w.kk(Va,yo.zd);}O hd(Us Q h=1+Xh(U6)X x0&&Xh(8)<wi)h=H U6,Yo[Qz]+1);n8 a;Zl wg=U3 X!g9(s,w,h,Uu,p7[wg&Jh]/zz,b6/zz,wg,a))D tw(s,w,a)X!He)Vu Ye}};Y4 ke(Yd){Yz<N;++a){td[a]=-1e9;F c:zf[a])td[a]=J td[a],sv(a,c)*Xs Vs(a,c)-ps*vf[c]Hi Y4 eb(Zw,qb&w,Zl qe){ji=!ji;V1(qR,jg);V1(zv,xq);V1(pb,vz);Ji(y6.Zz,y6.V7 Jq{S l=lo[i];lo[i]=U6-hi[i];hi[i]=U6-l;m4[i]={S(qR Qy,Jf};V1(v1[i],vf Qy;xc[i]=0;Ym<i;j++){V1(SR[i*N+j],SR[j*N+i]);V1(kc[Ui,kc[j]Qy;V1(co[Ui,co[j]Qy;V1(qs[Ui,qs[j]Qy;V1(nu[Ui,nu[j]Qy;}}Wb<Xx;t Kr a T;Vp(a,N,-1)E Z4{K6=X9[t]X v>=0)a[v]=u;}W7 X9[t]=a[u];}qi.ux()W9 he=[&](qc&x){Ji(x.p.Zz,x.p.V7);x.Ur;};V1(zn,zr)X xt.pl){bv fv{};fv.pl=xt.pl;Vp(fv.zh,N,-1)Vh a Kr b=xt.zh[a]X b>=0)fv.zh[b]=a,fv.n[b]=xt.n[a];}xt=fv G vu.tu Q p3 T;Vp(p3,N,N)Vh a++){p3[vu.kl[a]]=a;vu.p4[a]=U6-vu.p4[a];}Vq(p3,N,vu.kl)Vh a++){vu.tt[a][N/64]&=~(Uk(N%64))E Qm<a;b++W3&x=vu.tt[a][b/64]W9&y=vu.tt[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Uk(b%64),y^=Uk(a%64 Hi}he(s);he(xr);w.jb(s);Ya<N Uv Jp[Vw=Jp[k]+w.qQ[k];Yf<Hf;i++)Ji(wr.p[i],wr.p[i]+N)R c6 T,c7 T;W7{Yv=Wp,b=Uo E v:zv[u])a=J a,X6+1)E Wa)b=H b,X6-1);c6[u]=a;c7[u]=b;}Xw tj=.47,dis=.65,qt=.72;W7 Xy)if(qs[Vx>-100. Q i=Uy,j=X6;P tx=Yp a,Wu,S d Q qy=k-(d<k)V mj=Y((Z3[k]Q8[d])*jg[a]-(Yl[k]Jk[d])*qR[a])*q5;S vh=K9,J c6[a]-qy,qy-c7[a]))Uz qt*Xu mj,-.4*xn,2.*xn)+dis*xn*Kt.24*vh);}V rp=H tx(u,j,i),tx(v,Jx,j));qs[Vx=sv(Wq*Xs-Jn(Wq-.075*co[Vx-tj*(rp+xn*.55*abs(i-j)/N);}kw(Hv);s.Ur;xr.Ur;ke(s);pw(s);}W Xb u4=32,ty=5;W constexpr Y fe=.29,b8=1.3;Wn arch(Us V8=Xh(N)X x0&&Xh(3)Qt)u=Qz R v=Hq(Xh(3)Qt&&nr[u]){v=u;u=Wd,5))]V9 b=Uy+1,c=X6 X b+2>c)J9 l=H b,1+Xh(ty)),q=H N-c,1+Xh(ty)W6 Xh(2))l=zr[u]X Xh(2))q=zn[v]R a=b-l,d=c+q;if(a<0||d>N)J9 ng=J{b+1,Wp-4,Ve-5}),nh=H{c-1,Uo+6,X2+5}W6 nh<ng)D ll qJ=Vn,qA=Z3[d]Q8[c],qL=Vt,qE=Yl[d]Jk[c]R Vf[d-1],i=a?Hc-Js,j=d==N?N:Z[d],f=Z[b],t=Ke-1];Zl jy=qd[i][f]+qd[t][j]+qd[Vx;Zl sub=Vk[i]+Vk[u]+Vk[t]+Vk[y]V wk=b8/zz;Y qj=0;b5::n8 yo;F h=ng;h<=nh;h Kr k=Z[h-1],z=Z[h];Zl A=jy+qd[k][x]+qd[y][z],B0=sub+Vk[k];qx m;Ju=b;m.j=c;X4=d-1;Wg=S(A&Yu-S(B0&Yu;Wh=S(A Wi-S(B0 Wi;Ud=(Z3[h]Q8[b])*qL-(Yl[h]Jk[b])*qJ+(Yl[c]Jk[h])*qA-(Z3[c]Q8[h])*qE;Y vj=p7[U3&Jh]*wk;Y ec=Wg*W4-Wh*2.e-6-Ud*Kg+vj;if(ec+qa*Jz<=qj)C qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;P no=[]Vz{D}R zi=w.zj(s,p,w.q8(p),no)X zi==w.qz Xe q0=w.zj(s,p2,w.q8(p2),no)X q0==w.qz Vv zd=W5,qg)+vj-qa*(zi+q0)X zd<=qj||!qm(s,p)||!qm(s,p2))C qj=zd;yo={m,h,zi+q0,zd,zd}G!yo.mid)D b5::tw(s,w,yo)X!He)Vu Ye}Zt Drift{Xj lag[32]T;S at=Qh b9=-1;Y yp(Yd,S n,Y ca,S kr,Y ue,Y ka Q u5=0,je=at++%n;F Zx{J8=Ks,v=Xo(Jx);u5+=lag[je][u]!=v;lag[je][u]=v G at<=n)U 1.;Y u6=(u5+.05*N)/(kr+.05*N)V ct=(N*(1.-exp(-ue*8192*n*.46/N))+.05*N)/(ca+.05*N)V rel=Xu u6/ct,.35,2.5)X b9<0)b9=rel;b9+=.17*(rel-b9)Uz pow(b9,ka);}}db;Zt Purse{Y c T,p T,hf T,bb T;Zy jq(){Vq(v1,N,hf);Vq(vf,N,bb);Vq(v1,N,c);Vq(vf,N,p)Qw dd(){Vq(hf,N,v1);Vq(bb,N,vf)Qw ed(Yd Ul vv=.05;Y wm=.92;Y hg=.1;F i=1;i<N;i++V8=Q2,v=Ks;Zl q=qd[Vx V ee=(q&Yu*Vm-(q Xn;Y err=ee-c[u]-p[v]V d=vv*Xu err,-xn,xn)V r=.5;c[u]+=r*d+hg*vv*(hf[u]-c[u]);p[v]+=(1.-r)*d+hg*vv*(bb[v]-p[v]);}Y y U2 Zx{v1[i]=hf[i]+wm*(c[i]-hf Qy+y*.5;vf[i]=bb[i]+wm*(p[i]-bb Qy+y*.5;}}}uf;Zt Filter{Y ug=-0.9926;O mu(Yb,Y ec,Y xv,Y q6,Xz mv,O paid
,L qb&w,Y qa I ec+xv<mv-1.78*xn)D P j6=K7=qd[x][y]Kp)/xn;};Yg=Um;Y d0=j6(a-1,b),d1=j6(b-1,c),d2=j6(c-1,a)V h=J{d0,d1,d2}),g=d0+d1+d2-h-H{d0,d1,d2})V q=(ec+xv)/xn;Y z9=(0.37025)*(1.)+(0.1487)*(q6)+(1.2146)*(1./(zz*xn))+(0.09235)*(Kt xv/xn))+(0.4611)*(H 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xu Ud*Kg/xn,-1.,1.))+(-0.46725)*Qu(q6>=km))W9 fb=K7=Vk[x]Kp)/xn;}V p0=fb(a-1,a),p1=fb(b-1,b),p2=fb(c-1,c);z9+=(1.4348)*(J{p0,p1,p2}));z9-=(0.273175)+.9926;O df=z9>=ug;ug=Xu ug+.0022*(df-(.72*(.45+q6))*paid),-6.,2.)Uz df;}}cb;Zt Circuit{W Xb j8=8;S at T,uh=0,n=0,ub T;qc fa;qb e7;Zy ko(J8 I u>=0&&at[u]!=uh)at[u]=uh,ub[n++]=u Qw ef(Vr&r){++uh;n=0;ko(x0&&!(j8&32)?Qz:Xh(N))R x4=H N,j8&1?8:j8&2?55:20)X j8&4 Q l=Xu Yo[ub[0]]-Xh(x4),0,N-x4)E j=l;j<l+x4;j++)ko(Z[j])Uz;}F t=0;n<x4&&t<n;t++V8=ub[t],a=Uy,v=Xo(a+1)X j8&8){ko(v);ko(Xo(a-1));}Ym<3;j++I Kv Q y=ye[24*u+Xh(H 6,Kv))]Xq;ko(Xo(Yo[y]-1))G v>=0&&nr[v])ko(Wd,6))])G Xx Q y=X9[Xh(Xx)]X y>=0)ko(Xo(Yo[y]-1)Hi}O kx(Vr&r,Q1 V8=ub[Xh(n)],i=Uy+1,j;if(i<N&&nr[Ks]&&Xh(2)Qb=Ks;j=i;i=Yo[Wd,7))]]+1 Ut{K6=Hq(Xx&&Xh(6)Qt)v=X9[Xh(Xx)Wc j=X6 G i==j||i==j+1)D O za=Xh(2)R x8=Xh(2)?1:Xh(2)?1+Xh(5):za?zn[Z[j]]:zr[Q2]X i<j){Vc=za?i:K9,i-x8);V0=za?j:i;X4=(za?H j+x8,N):j)-1 Ut{Vc=j;V0=za?H i-1,j+x8):J j+1,i-x8);X4=i-1 G V0==Vc||V0>X4)D xh(X0;Ye}S gw(Us,Qc){ef(s,r)R dh=j8&16?256:j8&64?4096:1024;S tz=0,yq=0;fa=s;e7=w;P kc=[&](){U s.qI()-qa*He-(qg-1.)*Un*q5;}V top=kc()V p3=xe;Ya<dh;++k I!(k&255)Kq>qh)Y3 Y t=(j8&128?.95:j8&256?2.85:1.78)/zz;t*=J.12,1.-Y(k)/dh);qx m X!kx(s,r,m)Xe q8=Jz V zj=W5,qg)V k3=zj+p7[U3&Jh]*t X!(j8&512))k3+=z7.jy(X0 X k3+q8*qa<=-(j8&1024?.6:.28)*xn||!qm(X0 Xe d=w.zj(Va,q8,[]Vz{D}W6 d==w.qz Qx k3>d*qa I uq.bp(Va,k3-qa*d))C wp(s,w,m,d)Ut{xe=t*p9;zg=p8 X!xg(s,w,m,k3,Uu,zg))C}++tz;uq.jr(s)X!He)qn(s)V q=kc(W6 q>top){fa=s;e7=w;yq=tz;top=q;}Y8!(j8&2048)||!tz){s=fa;w=e7 Ut yq=tz;xe=p3;if(yq){uq.jr(s)Kc!!yq;}}k5;Y4 eg(Zw,X3,Qc,Y b6=Vl,Y mu0=J2 I b6>.5&&N>=50)kj(Wl);uf.jq();z7.jb()V ui=.12;Xw hh=0.11,dj=1,dk=0.982,CH=0.059,fade=.058;Yx mt=1,qp=4,wi=6;Xw eh=1.82,ff=.35,pEnd=0.747;nt=2;rt=.6;Y qq=1./pk;j3=29000/(qq*100+.002);Vy){xc[i]=0;Ym<N;++j)kc[Ui=S(j3*(qq*sv(i,j)-Jn(i,j)));}j3*=q5;Xw hj=0.874,be=1.4,rho=.27,ve=.05;Y b9=-1;S ej T;F Zx ej[Ks]=Xo(Jx)R yr=8;Yx hk=256;cu=1.18;u0=1;rx=7;cv=5;if(N>=50)for(Y&d:uz Ul u=(Xa(1048576)+.5)/1048576.;d=-log(-log(u));}tg=.82;bk=.34;bl=.7;xn=Xp;p8=12;p9=1.63;cx=30;bn=5;km=.039;Xw ek=0.76,hl=1,cc=1.5;Yx fx=8;ti=.30;ua=3;Xw hm=2.52;gx=bn;if(gx&&N>=50)z5()V qu=0;Xw ramp=hm*1.875,c8=.018;Yx hn=7;wo=4;yl=6;bc=4;bd=GAP;Yf<4096;i++)p7[i]=-log((i+.5)/4096.);rg=13;yf=4;f8=2;GAP=6;f9=6;rh=1.5;kb=.06;rj=.05 Jy dl=N>=20,q2=b6>0.5;if(q2){Xx=qi.j7=0;Vp(zn,N,1);Vp(zr,N,1);}Y zl=0.001+38.0*H 0.01,Xs)V T0=dl?zl*(q2?0.38:0.135):b6*py(s,qv,1)V Tend=dl?zl*0.055:T0*1e-4;Y zz=Vl/T0,adj=J2;long zh=Qh zb=Zp,el=Vl/J 1e-9,qh-zb);Vu long z3=0,ze=0;qb jh;qc ho;Y vl=-Z7 R hp=0 Zi L P&jz:xq)hp+=S(jz Z2);L Zl qe=N<50?0u:(4*hp<N?6:13);Yx fq=15-mt;if(qe)f7(qe),s.Ur;Z.reserve(N+16);O vx=Qi&&Un<=B;if(vx){Vp(jh.zw,N,4);jh.jb(s);jh.xs=Qa W7 if(Wp||Uo!=U6)jh.xs=Zn}Y ys=Vl;S z8=0;Xw ta=(Qi)?ky(s):J2;Y qa=J2,qg=Vl;P k6=[&](){vx=false X!Wo)U;P p=x9(Z)X q3(p)&&zx(p)<=B)s.jb(p);Yh s=xr;Wo=0;Vu}R yt=0,mid0=0,hq=Qh u7=.625;Y t0=.385;constexpr Y sens=.92,dm=1.1,dn=.28;Xb tau=15;RNG mw(qv.s^0xd6b88aa9476ULL);W b5 cd;RNG dq(
qv.s^0xabb195c18ULL)V ur=0 Zi;;ze++I(ze&255)Qt Ul t=Zp;gy=1+ua+S(ze>>10)Je*el;qu=q6;if(q2&&q6>=ur){printf("%.2f %.1f %ld %.3f;",ur,1e3*t,ze,s.qI());ur+=.1;}p8=q6<.44?12:12;yr=q6<.42?10:11;f8=3+(q6<.45?-1:1)*Hd(vx&&q6>=t0&&q6<.956&&!(ze&16383)){t0+=.25;ui=q6;uf.dd();eb(s,jh,qe);xf.je();uf.jq();vl=-1e20;P ds=[](P jz Q kl T;Vp(kl,N,-1 Jq if(jz[i]>=0)kl[jz[i]]=i;Vq(kl,N,jz);};ds(ej);Ya<H tau,db.at)Uv ds(db.lag[k])G vx&&q6>=ui){ui=q6+.052;if(q6>=.12&&q6<.959)z7.kk(s,q6);Yh z7.zm=0. G vx&&k5.j8&&q6>(k5.j8&4096?.58:.12)&&q6<.958&&!(ze&(k5.j8&8192?Jh:k5.j8&16384?32767:16383))){z3+=k5.gw(s,jh,mw,zz,Uu,qh)G vx&&q6>=fe&&!(ze&(u4-1)))Ym<J 1,256/u4);j++)z3+=arch(s,jh,qv,zz,Uu)X vx&&cd.mt&&q6>=cd.zb&&q6<.982&&!(ze&(cd.hb-1))&&cd.hd(s,jh,dq,zz,Uu))++z3;if(Qi&&q6>=.08+xt.pl*.15)xt.kk(s)X Qi&&!(ze&16383))vu.yp(s,q6)X Qi I!Hf&&q6>=wr.ql){uf.dd();kj(Xs);kw(Hv);uf.jq();}wr.gs(s,q6)G Qi&&q6>=u7&&q6<.975&&!U9){u7+=.085;qc b=xr;Y f=xm;wr.ts(b,qh,K9,Hf-960)W6 xm>f+V5&&xm-s.qI()+qa*Wo>(qg-1)*(xr.qt-Un)*q5){s=xr;s.Ur X vx){Wo=0;jh.jb(s);}}Y8 N>=20&&(ze&16383)Qt I!ze||(ze&Xt==0)ke(s);pw(s)G qe I q6>=.03 I!(ze&Jh))uf.ed(s)G Ky)vg(s,qv)X q2&&(ze&Jh)Qt Ul f=s.qI()-qa*Wo;if(f>vl){ho=s;vl=f G(ze&(xf.jo?32767:Xt)Qt I xf.jo&&Xx==16 I!(yt%8))qi.j7=12+hq++%4;Xm!(yt%2))qi.j7=6+mid0++%6;Yh qi.j7=yt/2%6;}yt++;qi.gs(ho,vl);xf.je();vl=-Z7;}Y8(ze&511)Qt V8=U1 ze>>8)%N);f4(s,u);f4(s,(u+1)%N);wn(s,u);wn(s,(u+1)%N);f6(u,qe);f6((u+1)%N,qe)G q2)qg=Vl+ff*ta*J J2,Vl-q6/pEnd);Xm mu0>J2)qg=Vl+mu0*J J2,Vl-1.2*q6)G vx Ul u=q6/dk;if(u>=Vl)k6();Yh{if(ze&&!Wo)++z8;if(ze&&Ky){ys=Xu ys*exp(.10*(CH*.18-z8/32.0)),.04,4.0);z8=0 X!jh.xs&&(ze Xq)Qt)jh.gu(s);}qa=zl*.075*.25*ys*pow(2.0/.075,u*u);}Y8 dl&&ze&&Ky Ul rate=(z3-zh)/8192.0;Y hr=qe&&q2?fade:0.01;Y ue=eh*(qe?1.2:Vl)*(q2?0.019:0.003)*pow(hr,q6*(1+hh*(1-q6))*dj)R yu U2 Zx{S&h=ej[Ks],v=Xo(Jx);yu+=h!=v;h=v;}Y ca=N*(1-exp(-be*ue*8192/N))V u6=yu/(ca+.02)X Qi){u6*=vu.wt;if(q6>=dn)u6*=dm*db.yp(s,tau,ca,yu,ue,sens)G b9<0)b9=u6;b9+=(u6-b9)*rho;Y vv=Xu-ve*log(.025+hj*b9+(1-hj)*rate/(ue+1e-6)),-.06,.06);adj=Xu adj+vv,-1.8,Vl);zh=z3;}zz=Vl/(T0*pow(Tend/T0,q6)*exp(adj));}xe=p9/zz;qx m;Y z2=-Hd(qe&&ze%hk==0 I!bj(Wk,zz,qg,vx?qa:0,z2))C}Xm qe&&(qv.s>>60)<(Zl)mt I!((qv.s&7)?ru(Wk,qp,wi):four(Wk,qp,wi)))C}Xm qe&&U1 qv.s>>60))<mt+fq I Vz(qv.s>>48&15)<yr I!fan(Wk,zz,Uu*H 10,Wo),z2))C}Xm!rs(Wk))C}Xm!kx(Wk,qe)Vv d=W5,qg)X vx){d+=z7.jy(X0 R p3=jh.q8(m)V xv=Jg;P dt=[&]Qu mv I V2||qu<c8)U;Y ww=xv*(hm+qu*qu*ramp)X qu>=km+.01&&d+ww<=mv&&U1 qv.s>>34)&15)<fx I d+ww+cc*xn<=mv&&d+xv+1.78*xn<=mv)U;P j6=[&]Yi I Jt>=N)U 0.;S Vf[b];M e=qd[x][y]Uz Wz-Hj*Vm+(e Xn;}V e5=J{j6(Vc-1,V0),j6(X4,Vc),j6(V0-1,Um)});ww=hl*ww+ek*e5 G cb.mu(Va,d,xv,qu,zz,qg,mv,d+ww>mv,jh,qa)&&qm(X0){zg=qu>=km?p8:Kd(xg(s,jh,m,d+xv,Uu,zg)){uq.jr(s);++z3 X!Wo)Vu}}}X d+xv+qa*p3<=0){dt(0);C}P jp=Yp x){U d+xv<=qa*x;}R zd=jh.zj(Va,p3,jp)X zd==qb::qz||jp(zd)I!V2&&qu>=c8 Q z0=Z[Vc],z1=Z[V0]R pay=jh.xs?0:jh.qs[Vc]*jh.qw(z0,Vc+Um-V0)+jh.qs[V0]*jh.qw(z1,Vc);dt(qa*(pay-p3));}C}if(uq.bp(Va,d+xv-qa*zd)Qx!(V2==2?wj(X0:V2?jk(X0:qm(X0)I!V2&&S(qv.s>>50&15)<hn&&lift(Va,jh,xv,Uu,qv)){z3++X!Wo)Vu}C Y8!V2){O done=Zn if(qu>=km&&qu<=.953&&d<qa*zd){zg=p8;done=xg(s,jh,m,qa*zd,Uu,zg)G!done)wp(s,jh,m,zd)Ut{xd(X0;jh.kk(Va,zd);}uq.jr(s)Ut{if(d<0&&d+(Jg)<=0 Qx!jc(X0)C xd(X0;}z3++X!Wo&&(d>0||vx||qg!=Vl)&&Un<=B)Vu}uf.dd();k6();Vu x0=0;}W uint16_t jt Q7;Xk zk
=0;Y4 us(I!Hf){zk=0;U;}Vy)memset(jt[i],0,Wf(uint16_t)*N)E r=0;r<Hf;++r){L Y7*jz=wr.p[r];Ya+1<Qk)jt[jz[k]][jz[Vw]++;}zk=Hf Y0 Y ju Yi I Jt<0||a>=N||b>=N||!zk)U J2;U H Vl,Y(jt[a][b])/zk);}LX Zt Band{using fi=Zq;Zt vm{fi a,b;vm J3&(vm x V3{a&x.a,b&x.b};}vm J3|(vm x V3{a|x.a,b|x.b}Qw ur(Wu){Hm|=Uk(k&63)Qw del(Wu){Hm&=~(Uk(k&63))V9 Vi(V3 a?Xc(a):64+Xc(b)V9 pop(I a Q i=Xc(a);a&=a-1;U i V9 i=Xc(b)+64;b&=b-1;U i;}O has(Wu V3(Hm>>(k&63))&1 V9 qk(V3 J6(a)+J6(b);}J3 O(V3 a||b;}};W vm qr(S i){U{i<64?(Uk i)-1:Qe,i<=64?0ULL:(Uk(i-64))-1};}W Xb qT=128,qC=1<<16,qP=1024,qN=24;Zt Job{S at,to,dw,fg,z4,zh,x8,qh;ll o,p;vm zv,em;Jm Line{vm v0,e0;S tm,zh;Zl hash;Y q9;Jm Ed{Y ec,f;Zl code;S src;Xj vn;Jm Back{Xj en,vn;}R qp=244,my=15,x4=112,fh=6;Y x5=1.;Y rp=0.188,wv=.044,dx=.24,disp=.12;S mz[qP*(qN+8)]V eo=.11,bins=126;Y dy[4096]V ep=.1,mix=1.37,yr=0.81,grip=1;S brk T={}R tries=5,land=2;Y ce=1.04,dz=.6,bo=1.4;Ql>mu(Kf Q n=H{N,126,x4/2+Xa(x4)}W6 We>=yr Q zb=Xa(N-n+1)X Xa(5)Qt)zb=Xa(2)?0:N-n;Vp(brk,N,1)Uz{zb,zb+n}V9 qk=H land,(n+10)/11)V js=Xp,d3 T,vr T;S k7 T,vk[2]R zi=N,q0 U2 i=1;i<N;i Kr a=Q2,b=X5]V ev=sv(Uw*Xs-Jn(Uw;d3[i]=(ev-grip*(v1[a]+vf[b]))/js+mix*(zk?ju(Uw:xt.zm(Uw);k7[i-1]=i;}d3[0]=.5;Y g=1.e6;S Vi=Xa(N),Y9=Xa(N)E r=0;r<tries;r Kr i=1+Xa(U6),a=Q2 R e8=H jl[a],14)X!e8 Xe u=zf[a][Xa(e8)]R j=Uy X!j||abs(j-i)<n/6||abs(j-i)>dz*N Vv b=d3[i]+d3[j]+(v1[a]+vf[u]-sv(a,u)*Xs+Jn(a,u))/js;if(b<g)Vi=i,Y9=j,g=b;}vk[0]=Vi;vk[1]=Y9;Y fuzz=ep*(.5+We)V w=bo*H N,J n,S(n*(1+We))))E i=1;i<N;++i Q d=N;Ym<qk;j++)d=H d,abs(i-vk[j]))V z=(d*qk-.42*n)/w;Y near=z;vr[i]=near+ce*d3[i]-fuzz*uz[X7 Xq];brk[i-1]=0;}Ua(k7,k7+n-1,k7+U6,[&]Uf vr[a]<vr[b];});Ya<n-1;k Kr i=k7[k];zi=H i,zi);q0=J i,q0);brk[i-1]=1;}zi=K9,zi-1);q0=H N,q0+1)X zi<n/6)zi=Kd(N-q0<n/6)q0=N;U{zi,q0}V9 kp=0,e7[qC]={},loc[qC],own T,jv[qT],xo;Zl z9[qT]V q9[qT][qT],d4[qT],kb[qT],zu,js;ll po[qT],pp[qT]R pi[qT];Job vn[qT];Ed we[qP*(qN+8)];Line Xf[qP],u3[qP];Back c9[qT][qP];Band(){RNG gen(212733)Zi P&x:z9)x=gen.ql();}Y w Yi)L{M e=qd[a][b]Uz Hj*zu-(e Xn Qw cg(Kf,S l,S r,O ya){js=Xp;zu=W4;S m=0;Vp(own,N,-1)E i=l;i<r;Q j=Jx;Yt j<r&&!brk[j-1])++j;Job&z=vn[m++];z.at=i;z.to=j;i=j;}xo=m;if(ya)Ji(vn,vn+m);po[0]=pp[0]=pi[0]=0;Yf<m;i++W3&z=vn[i]R a=z.at,b=z.to;S w5=0,vl=N;V4<b;Kh;own[u]=i;w5=J w5,Wp-k+a);vl=H vl,Uo-k+a);}z.x8=b-a;z.dw=ya?r-vl-z.x8:w5-l;z.fg=ya?r-w5-z.x8:vl-l;z.o=Vn;z.p=Vt X ya)V1(z.o,z.p);z.z4=Z[ya?b-1:a];z.zh=Z[ya?a:b-1];po[Jx]=po[i]+z.o;pp[Jx]=pp[i]+z.p;pi[Jx]=pi[i]+z.x8;jv[i]=i;}sort(jv,jv+m,Vg){U vn[i].fg<vn[j].fg;});Yf<m;i++)vn[jv[i]].qh=i;S q8=l?Z[l-Js,ql=r<N?Z[r]:N;vn[m].zh=ya?ql:q8;vn[m].z4=ya?q8:ql;P er=[&]Uf ya?w(b,a):w(Uw;}E a=0;a<=m;a++V8=vn[a].zh,b=a==m?0:a+1,v=vn[b].z4;Y z=er(Wq;kb[b]=z;d4[a]=(u==N||v==N)?z*.5:((1-dx)*.5*(z+(ya?vf[u]-v1[v]:v1[u]-vf[v]))+dx*(ya?vf[u]:v1[u]));}Yf<=m;i++){Job&d=vn[i];d.em={};d.zv={}X i<m)Yk=d.at;k<d.to;k++Qb=Xi E a:(ya?xq[v]:Wj)U0 own[a]>=0&&own[a]!=i)d.zv.ur(own[a]);}Y jj[qN]R nn=0,ind[qN]R k=i==m?0:Jx;Ym<=m;j++Ul zj=er(d.zh,vn[j].z4)-kb[j]+d4[j?j-1:m]-d4[i];q9[Ui=zj/js;if(zk&&j!=m&&j!=i&&j!=k Ul ns=ya?ju(vn[j].z4,d.zh):ju(d.zh,vn[j].z4)X ns>0.01)zj+=0.12*js*ns G j==m||j==i||j==k Vv z=zj-disp*js*(.014*abs(pi[k]-pi[j])+.2*H 4,J{0,vn[j].dw-pi[k],pi[k]-vn[j].fg}))W6 nn==my&&jj[nn-1]>=z Xe t=H nn,my-1);Yt t&&jj Kx<z)jj[t]=jj Kx,ind[t]=ind Kx,--t;jj[t]=z;ind[t]=j;nn=H nn+1,my);}Ym<nn;j++)d.em.ur(ind
[j]Hi Zy nt(Zw,X3,S l,S r,O ya,Y vi){cg(s,qv,l,r,ya)R m=xo;Line*x=Xf,*y=u3;x[0]={qr(m),qr(m),0,m,0,0}R n=1,qj=-1,ix=Qh vl=1.e-12,w5=-1.;S wx=0,id0=-1;Y ev=rp*js*(.4+1.2*We),eta=wv*js*1.7*We V fd=x5*q5/js;ev/=js;eta/=js;Yf<4096;i++)dy[i]=eta*uz[X7 Xq];Ya<m&&n;K8 S e8=0;kp++R yv[256]={}V floor=w5-eo;vm d5={~qr(k+1).a&qr(m).a,~qr(k+1).b&qr(m).b};Ym<n;j++W3&t=x[j];vm a=t.v0;S w=jv[t.e0.Vi()],yw=vn[w].fg,at=t.tm;if(yw<at Xe v=t.zh;vm u2={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u2.qk();vm k8=(u2|vn[v].em)&a;S ki=u2.Vi(W6 ki+1<m&&a.has(ki+1))k8.ur(ki+1)X yw==at)k8={},k8.ur(w);Yt k8 Q i=k8.pop()W9&z=vn[i]X z.dw>at||z.fg<at||(i!=w&&yw<at+z.x8)||(z.zv&a)Xe g=gaps+S(i&&a.has(i-1))+S(a.has(Jx))-Hd(g>fh)C ll qS=Kd(i!=ki){vm b=a&qr(i);Yt b V8=b.Vi()R e;if(u<64){fi kg=(~b.a)&(Qe<<u)X kg){e=Xc(kg);b.a&=(Qe<<e)Ut{e=64;b.a=0;}}Yh{fi kg=(~b.b)&(Qe<<(u-64));e=64+Xc(kg);b.b&=(Qe<<(e-64));}qS+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.q9+q9[v][i]-qS*fd;vm bw=a;bw.del(i)X bw.a==d5.a&&bw.b==d5.b Ul qt=d+q9[i][Vw X qt>vl)vl=qt,qj=k,wx=j,id0=i;}Zl h=t.hash^z9[i]R b=(h+z9[i]*13585u)Wv;Y fit=d-ev*g+dy[X7&Jh]X fit<floor&&n>qp/2&&h!=0 Xe e;if(e7[b]==kp&&we[loc[b]].code==h&&we[loc[b]].vn==i){e=loc[b]X d<=we[e].ec)C yv[mz[e]]--Ut e7[b]=kp,loc[b]=e=e8++R bin=84+S(Xu(fit-w5)*bins,-84.,171.));yv[bin]++;mz[e]=bin;we[e]={d,fit,h,j,(Xj)i};}}S fh=qp,vo=255;Yt vo>0&&fh>yv[vo])fh-=yv[vo--]X e8>=qp)w5+=(vo-84)/bins;Yh w5=J-2.5,w5-.2);n=0;Yz<e8&&n<qp;a Kr b=mz[a]X b<vo||(b==vo&&--fh<0)Xe j=n++W9&c=we[a]R i=c.vn;P&z=vn[i]W9&t=y[j];t=x[c.src];c9[k][j]={(Xj)c.src,(Xj)i};t.q9=c.ec;t.v0.del(i);t.e0.del(z.qh);t.tm+=z.x8;t.zh=i;t.hash=c.code;}V1(x,y)G qj>=0 Q ids[qT];ids[qj]=id0;ix=wx;Yk=qj-1;k>=0;k--W3 z=c9[k][ix];ids[k]=z.vn;ix=z.en;}P p=Z;Yv=ya?r-pi[qj+1]:l;Ya<=qj Uv{P&z=vn[ids[ya?qj-k:k]]E j=z.at;j<z.to;j++)p[a++]=Z[j]G!q3(p))U;if(zx(p)>B)x5=H 32.,x5*1.35);Yh{x5=J 1.,x5*.91)X w9(p)>s.qI()+1.e-12)s.jb(p),Vu}}}Zy tw(Zw,X3,Y vi){Yt Zp<vi W3[l,r]=mu(s,qv)R a=r-l;nt(s,qv,l,l+a,Xa(2),vi Hi};Y4 d6(Zw,Qc){K>u8(N),wy(N);O k9=Qa Yt k9 Kq<qh){k9=Zn Yz<N Kq<qh;a++)F x8=1;x8<=4;x8++)F dir=0;dir<2;dir++)F d=1;d<N;d++){qx m;V2=Kd(dir==0){Ju=a+x8;X4=V0+d-1 Ut{V0=a;X4=a+x8-1;Vc=a-d G Vc<0||X4>=N||V0>X4)Y3 xh(X0 X W5)>V5&&jc(X0){xd(X0;k9=Qa}Y8 Zp>=qh)Y3 Vy Q fs=N,lp=-1;Jj:xq[Ks])fs=H fs,X6)E u:zv[Ks])lp=J lp,Uy);u8[i]=fs;wy[i]=lp;}Yz+2<N Kq<qh;++a Q x=Hc],cMax=H{U6,hi[x],u8[a]-1})E c=a+2;c<=cMax;++c Q y=Ke]X lo[y]>a||wy[c]>=a)C qx m{};V2=1;Ju=-1;X4=c;uw(X0 X W5)>V5&&kv(X0){xd(X0;k9=Qa Y3}}}}Vu}Y4 xy(qc&x6,Ux&xz){qc x7;x7.jb(xz);O d7=x6.qt>B?x7.qt<x6.qt:x7.qt<=B&&x7.qI()>x6.qI()+V5;if(d7&&q3(xz)){x6=Jb(x7);qn(x6);}Jl wz(Zw,X3,S zi,S q0,Y kq){Zt ga{K>va,w0;Zh<ll>xw{0};}xp[2];K>gb(N,-1),jj(N,0)R za=0;Yx gw=1+Xa(6);Yk=zi;k<q0;Q vi=H q0,k+1+Xa(gw))Zi;k<vi;++k Qb=Xi;ga&c=xp[za];gb[v]=za;c.va.Qg;jj[v]=S(c.va Z2);c.xw.Zk c.xw.Qf+U8);}za^=1 G Qn.Xd)U;F d=0;d<2;++d)Jj:xp[d].va Q yx U2 u:Wj U0 gb[u]==1-d)yx=J yx,jj[u]);xp[d].w0.Zk yx);}Yx n0=Ki Z2,n1=Qn Z2,uj=2*(n1+1);Xw q4=-1e100;Ka>dp((n0+1)*uj,q4);Zh<Zl char>z6(dp Z2,0);Yx q8=Xo(zi-1),u3=Xo(q0);Xw m0=Wl;P er=Yp u,Uh m0*sv(Wq Vs(Wq;};dp[0]=dp[1]=0;Yf<=n0;++i)Ym<=n1;++j Q xx=i*uj+2*j,k=zi+i+j;if(dp[xx]==q4&&dp[xx+1]==q4 Xe prev0=i?Ki[i-1]:q8,prev1=j?Qn[j-1]:q8;ll y5=L0+Z3[zi]+xp[0].xw[i]+xp[1].xw[j]E d=0;d<2;++d Q h=d?j:i,other=d?i:j;L ga&c=xp[d]X h==S(c.va Z2)||c.w0[h
]>other Xe v=c.va[h]X k<Ve||k>X2 Vv f0=dp[xx]+er(prev0,v),f1=dp[xx+1]+er(prev1,v)R vw=d?xx+3:xx+uj;dp[vw]=J f0,f1)-kq*Y(y5*Ug)/B;z6[vw]=f1>f0;}}S i=n0,j=n1,off=i*uj+2*j;S d=dp[off+1]+er(Qn.Qf,u3)>dp[off]+er(Ki.Qf,u3);K>p=Z;Yk=q0-1;k>=zi;--k Q kl=z6[i*uj+2*j+d];U7=d?Qn[--j]:Ki[--i];d=kl;}xy(s,p);Jl jw(Zw,X3,S qp,S es,Y kq,Qc){Zt et{S J7,end,uk,m1;ll xw,qg;};Zh<et>xo;K>wx(N)Vh Q b=H N,a+1+Xa(es));et u{a,b,0,N,Vn,Vt}E h=a;h<b;++h Qb=Z[h];wx[v]=xo Z2;u.uk=J u.uk,Ve-(h-a));u.m1=H u.m1,X2-(h-a));}xo.Zk u);a=b;}Yx n=xo Z2;qp=H qp,n);Yx t1=1<<(qp-1),x4=2*qp,jf=t1*x4;Xw q4=-1e100;K>d8(n*qp,0)E Xf=0;Xf<n;++Xf)Wb<qp&&Xf+t<n;++t){L et&u=xo[Xf+t]E h=u.J7;h<u.end;++h)F p:zv[Z[h]]Q n7=wx[p]X n7>=Xf&&n7!=Xf+t)d8[Xf*qp+t]|=1<<(n7-Xf);}}Xw zu=Wl;Ka>zt(n*(4*qp+1))E a=0;a<n;++a)F b=K9,a-2*qp);b<H n,a+2*qp+1);++b Q x=Z[xo[a].end-1],y=Z[xo[b].J7];zt[a*(4*qp+1)+2*qp+b-a]=zu*sv(x,y)Vs(x,y);}Ka>dp(jf,q4),ql(jf);Zh<Zl Xj>back((n+1)*jf);K>qk(t1),yy(1<<qp)E m=1;m<t1;++m)qk[m]=qk[m>>1]+(m&1)E m=1;m<(1<<qp);++m)yy[m]=(m&1)?1+yy[m>>1]:0;dp[qp-1]U2 kf=0;kf<n;++kf I(kf&7)Qt Kq>=qh)U;fill(ql.Zz,ql.V7,q4)E m=0;m<t1;++m Q Xf=kf-qk[m]X Xf<0||Xf>=n Xe jx=m<<Hd(n-Xf<qp&&(jx>>(n-Xf))Xe qy=xo[Xf].J7;ll y5=L0+Z3[qy]E kg=jx;kg;kg&=kg-1){L P&u=xo[Xf+Xr(kg)];qy+=u.end-u.J7;y5+=u.xw V9 j4=((1<<H qp,n-Xf))-1)&~jx Zi;j4;j4&=j4-1 Q t=Xr(j4),b=Xf+t X(d8[Xf*qp+t]&~jx)||qy<xo[b].uk||qy>xo[b].m1 Xe w1=jx|(1<<t),kd=yy[w1],vw=(w1>>(kd+1))*x4+qp+t-kd;Y qj=q4;S kb U2 z=0;z<x4;++z Ul vr=dp[m*x4+z]X vr==q4)C Yv=Xf+z-qp;if(a>=0)vr+=zt[a*(4*qp+1)+2*qp+b-a]X vr>qj){qj=vr;kb=m*x4+z;}Y8 qj==q4)C qj-=kq*Y(y5*xo[b].qg)/B;if(qj>ql[vw]){ql[vw]=qj;back[(kf+1)*jf+vw]=kb;}}}dp.V1(ql)V9 z=max_element(dp.Zz,dp.Zz+x4)-dp.Zz X dp[z]==q4)U;K>p(N)R end=N;F kf=n;kf>0;--kf Q Xf=kf-qk[z/x4],n7=Xf+z%x4-qp;L P&u=xo[n7];end-=u.end-u.J7;J4(Jc+u.J7,Jc+u.end,p.Zz+end);z=back[kf*jf+z];}xy(s,p);Jl w2(Zw I N>18||Un<=B)U;Yx J5=1<<N;Zh<ll>y5(J5,L0),qj(J5,B+1);Zh<Zl char>z6(J5);K>yx(N,0)Qj)F p:Wj)yx[v]|=1<<p;qj[0]U2 zs=0;zs<J5;++zs I zs)y5[zs]=y5[zs&(zs-1)]+qR[Xr(zs)]X qj[zs]>B Xe qy=K5(zs)E zi=(J5-1)^zs;zi;zi&=zi-1 Qb=Xr(zi)X(yx[v]&~zs)||qy<Ve||qy>X2)C ll qt=qj[zs]+y5[zs]*Ug+U8*y4[v]R vw=zs|(1<<v)X qt<qj[vw]){qj[vw]=qt;z6[vw]=v;}}Y8 qj.Qf<=B){K>p(N)R zs=J5-1;Yk=U6;k>=0;--k){U7=z6[zs];zs^=1<<U7;}s.jb(p);Vu}}CW Wn w3(Zw,Qc){K>xz(N),yx(N)Qj)U4)yx[v]|=1<<u;Zl uh=0;O yz=Zn P ra=[&](P&&self,Wu,S zs,ll y5,ll qt,Y g,Y e)->Zy{if((++uh&Jh)Qt Kq>=qh)yz=Qa if(yz||qt>B)U;if(k==N Ul f=w7(g)-Y(qt)/B-0.002*e;if(f>xm){s.jb(xz);Vu}U;}Ja U0!(zs&(1<<v))&&X2<k)U;Ja I(zs&(1<<v))||(yx[v]&~zs)||Ve>k Xe zh=k?xz[k-1]:-1;xz[k]=v;self(self,k+1,zs|(1<<v),y5+U8,qt+Ug*y5+y4[v]*U8,g+sv(Hg,e+rv(Hg Hi;ra(ra,0,0,L0,0,0,0)Uz!yz;Jl ut(Zw,Qc I N<=10||Zp>=qh)U;Zh<K>>qS(N+1);Zh<ll>t2(N+1,L0)R eu=0;Ya<=Qk){Ja I X2<k)t2[k]+=U8;Xm Ve<k&&X2>=k)qS[k].Qg;}eu=J eu,Vz qS[k]Z2)X eu>20)U;}Zh<K>>ul(N+1,K>(N,-1));Ya<=Qk)F Qm<Vz qS[k]Z2;++b)ul[k][qS[k][b]]=b;P w4=[&]Qu zu,Y qg)->K>{Zt St{M zs;Y7 zh;Y vr;S z6;};Zh<Zh<pair<Y7,Y7>>>vs(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,J2,-1});Xb d9=1<<20,m2=24000;Zh<Zq>nd(d9,Qe);K>ew(d9,-1),v6;v6.reserve(16384);Ya<Qk I(k&7)Qt Kq>=qh)U{}R vt=0,j5=-1;K>elig;Ja)if(Ve<=k&&X2>=k){elig.Qg X X2==k I ul[k][v]>=0)vt|=1<<ul[k][v];Yh j5=v;}}S szK=Vz qS[k]Z2,t3[22]E Qm<szK;++b)t3[b]=ul[Vw[qS[k][b]];Zt EI{K6,ob,nb;M ch;};Zh<EI>einf;Jj:elig){O blk=Zn M
ch U2 u:Wj I Uo<k Xe bu=ul[k][u]X bu>=0)ch|=1u<<bu;Yh{blk=Qa Y3}Y8!blk)einf.Zk{v,ul[k][v],ul[Vw[v],ch});}P&curL=lay[k&1]W9&vb=lay[!(k&1)];vb.clear()E qy:v6){nd[qy]=Qe;ew[qy]=-1;}v6.clear()E si=0;si<Vz curL Z2;++si){L St&st=curL[si];M gc=W2 vt&~st.zs;S gd=K5(gc)+(j5>=0?1:0)X gd>1)C ll y5=t2[k];M mm=st.zs,proj=0;Yt mm Q b=Xr(mm);mm&=mm-1;y5+=qR[qS[k][b]]R nb=t3[b]X nb>=0)proj|=1u<<nb;}for(L P&ei:einf Qb=ei.v;if(ei.ob>=0&&((st.zs>>ei.ob)&1u)Qx gd==1 I j5>=0 I v!=j5)C}Xm ei.ob<0||!((gc>>ei.ob)&1u))C Y8(ei.ch&~st.zs)!=0)C M nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)V lk=st.zh>=0?(zu*sv(st.Hg Vs(st.Hg):J2;Y nv=st.vr+lk-qg*Y(y5*Ug+U8*y4[v])*q5;Zq z9=((Zq)nm<<10)|(Zq)(v+1)R h=U1 z9*Jw)>>(64-20));Yt nd[h]!=Qe&&nd[h]!=z9)h=(h+1)&(d9-1)X nd[h]==Qe){nd[h]=z9;ew[h]=Vz vb Z2;v6.Zk h);vb.Zk{nm,(Y7)v,nv,si})Ut{S ix=ew[h]X nv>vb[ix].vr){vb[ix].vr=nv;vb[ix].z6=si;}}}Y8 vb.Xd)U{}X vb Z2>m2){Ua(vb.Zz,vb.Zz+m2,vb.V7,[](L St&a,L St&b){U a.vr>b.vr;});vb.Vo(m2);}vs[Vw.reserve(vb Z2)Zi P&v:vb)vs[Vw.emplace_back(v.zh,v.z6);}P&fin=lay[N&1]X fin.Xd)U{}R bi U2 i=1;i<Vz fin Z2;++i)if(fin[i].vr>fin[bi].vr)bi=i;K>ord(N)R ci=bi;Yk=N;k>=1;--k){ord[k-1]=vs[k][ci].Vi;ci=vs[k][ci].Y9 Kc ord;}V qg=Vl;F it=0;it<5 Kq<qh;++it Ul zu=Vl/J Vl,vc+(U9?s.qO:xr.qO))W9 p=w4(zu,qg)X p.Xd)Y3 ll c=zx(p)V ne=xm;xy(s,p)X c>B)qg=H 1e6,qg*2.5+0.5);Xm qg>Vl)qg=J Vl,0.5*(Vl+qg));Xm it>=1&&fabs(xm-ne)<V5)Y3}}
#undef Y
#undef F
#undef S
#undef U
#undef W
#undef L
#undef C
#undef M
#undef X
#undef P
#undef Z
#undef T
#undef O
#undef K
#undef Q
#undef D
#undef I
#undef H
#undef E
#undef R
#undef G
#undef J
#undef V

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
#define Y double
#define F for(int
#define S int
#define U return
#define W static
#define L const
#define C continue;
#define M uint32_t
#define X ;if(
#define P auto
#define Z s.p
#define T [505]
#define O bool
#define K Zh<S
#define Q ){S
#define D U Zn
#define I ){if(
#define H min(
#define E ;F
#define R ;S
#define G ;}if(
#define J max(
#define V ;Y
U5>vy;S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xw TL=atof(envs("ROUTE_TL","4.75"));RNG qv(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);synth();T_START=chrono::steady_clock::now();CPU_START=clock();N Wx;L0=zp();B=zp();Qv.Vo(N);qR.Vo(N);jg.Vo(N);y4.Vo(N);vc U2 Zx{Qv[i]=fj();qR[i]=zp();jg[i]=zp();y4[i]=zp();vc+=Qv[i];v8+=jg[i]*L0+qR[i]*y4[i];}SR.assign(Zr)N*N,0)Hw]=H uu(),100000u)Hw]|=H uu(),1000u)<<17;S qT Wx;xq.Ww{});zv.Ww{})E e=0;e<qT;e++V8 Wx-1,v Wx-1;xq[u].Qg;Wj.Zk u);}lo.Vo(N);hi.Vo(N Jq{lo[i]Wx-1;hi[i]Wx-1;}{K>z9(N),fd(N);vy.Vo(N Jq vy[i]=i;Jv(Y)qR[a]*jg[b]<Qu)qR[b]*jg[a];}Jq z9[vy[i]]=H hi[vy[i]],J lo[vy[i]],i))*512+i;Jv z9[a]<z9[b];}Jq fd[vy[i]]=i;P o=qR,p=jg,t=y4;P l=lo,h=hi;P a=xq,b=zv;P q=SR;F Zx{J8=vy[i];qR[i]=o[u];jg[i]=p[u];y4[i]=t[u];lo[i]=l[u];hi[i]=h[u];xq[i]=a[u];zv[i]=b[u]E&x:xq[i])x=fd[x]E&x:zv[i])x=fd[x];Ym<N;j++)SR[Zr)i*N+j]=q[Zr)u*N+vy[j]];}}qB=vc+100.0*(U6);q5=Vl/Qu)B;vd(Jq m4[i]={S(qR Qy,Jf}V t4=0;Yz<N;a++Ul m U2 Qm<N;b++)m=J m,sv(Uw);t4+=m;}pk=J Vl,vc+0.7*t4);re=.15;mi();kj(Vl/pk);xl();Kz>j9;K>ex=kh([](S,Uh zo(v);}W6 ex.Xd||!q3(ex)){Vd gv(N,0);ex.clear();nj(gv,0,&ex);}Hh"edf",ex}W6 N>1)Hh"sidney",x9(y9(H TL*0.14,Zp+0.55)))}W6 N>1)Hh"nn",kh([](S zh,Uh zh<0?1e-9*zo(v):fo(Hg;})})V ja=Kd(N>1&&N<=600)Hh"cc",x9(pn(ja))}W6 N>10)mc(j9,qv,TL*0.13);qc ku;O ey=Zn Y u9=-Z7;ll xa=numeric_limits<ll>::J)Zi P&[name,p]:j9 I!q3(p))C ll c=zx(p)V f=w9(p);O ez=!ey||(c<=B&&(xa>B||f>u9))||(c>B&&xa>B&&c<xa)X ez){ku.jb(p);ey=Qa u9=f;xa=c;}Y8!ey I!q3(ex))U 1;ku.jb(ex);}qn(ku);O exact=N<=10&&w3(ku,TL*0.8)X N>=2&&!exact){w2(ku);ut(ku,H TL*0.25,Zp+0.45)W6 ku.qt>B){jw(ku,qv,7,1,1e10,TL*0.2)E jm=0;jm<8&&ku.qt>B Kq<TL*0.18;++jm)wz(ku,qv,0,N,1e6)E t5=0;ku.qt>B Kq<TL*0.96;++t5){qc v7=ku;if(t5%3==1){L P&p=j9[Xa(j9 Z2)].Y9;if(q3(p))v7.jb(p);}wl(v7,qv,H TL*0.96,Zp+TL*0.065)W6 v7.qt<ku.qt)ku=Jb(v7)X ku.qt>B)jw(ku,qv,7,1+Xa(5),1e10,TL*0.96);}}qn(ku);{S um=0;Vy)um+=hi[i]-lo[i];xf.jo=um>.26*N*N&&qT<2*N;Y ud=N>=150&&um
>.22*N*N&&qT<3*N?.91:.82;eg(ku,qv,TL*(N<50?.962:ud),.7);ku=U9?ku:xr;if(N>=50&&!U9 Ul tm=Zp X Hf)wr.ts(ku,H TL*.945,tm+TL*0.05));us()V preBF=xm;W Band w;w.tw(ku,qv,TL*.98)X Hf&&xm>preBF+V5 Kq<TL*.990){ku=xr;wr.ts(ku,H TL*.992,Zp+TL*0.015),K9,Hf-960)Hi}qc s=U9?ku:xr;d6(s,TL*0.994)X!U9 Kq<TL){s=xr;d6(s,TL);}}Ux&y7=(!U9&&q3(xr.p)&&zx(xr.p)<=B)?xr.p:ku.p;printf("end %.0f F %.6f\n",1e3*Zp,xm)Uz 0;}
