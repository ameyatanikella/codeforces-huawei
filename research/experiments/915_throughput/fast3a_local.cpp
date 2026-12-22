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
AI VI q1(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI nz(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned lanes(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool gu(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}
#else
AI VI q1(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI nz(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned lanes(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool gu(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}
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
#define J for(int
#define S int
#define H return
#define O static
#define E const
#define C continue;
#define Zh vector
#define M uint32_t
#define Zj ;for(
#define Zk push_back(
#define Zl unsigned
#define X ;if(
#define Zn false;
#define Zo uint64_t
#define T auto
#define Zq elapsed()
#define Zr (size_t
#define Q s.p
#define Zt struct
#define Zu size_t
#define P [505]
#define Zw qc&s
#define Zx void
#define D bool
#define Zz inline
#define Z0 .size()
#define Z1 begin()
#define Z2 s.PO
#define Z3 u=0;u<N;u++)
#define Z4 v=0;v<N;
#define F ){if(
#define K Zh<S
#define Z7 J i=0;i
#define Z8 numeric_limits<Y>::infinity()
#define Z ){S
#define W H Zn
#define Yb J k=0;k
#define Yc E Zw,E qx&m
#define Yd Zw,E qx&m
#define Ye E Zw
#define Yf H true;
#define Yg S a=m.a,b=m.b,c
#define Yh else
#define Yi J k
#define Yj s.PP
#define U min(
#define Yl s.qy
#define R ;S
#define Yn J j=0;j
#define V ;J
#define Yp [&](S
#define Yq (S a,S b
#define Yr memcpy(
#define Ys while(
#define Yt 524287)
#define Yu S a
#define Yv a=m.a,b=m.b,c
#define Yw E S
#define Yx sizeof(S)
#define Yy J a=0;a
#define Yz ;}O Zz
#define Y0 O Zz
#define Y1 break;
#define Y2 Ys IN[IP]>='0'&&IN[IP]<='9'
#define Y3 O Zx
#define G ;}if(
#define Y5 int16_t
#define L max(
#define Y7 second
#define Y8 qv.qf
#define Y9 }if(
#define Xa constexpr S
#define Xb __builtin_ctzll
#define Xc empty()
#define Xd )C S
#define Xe front
#define Xf r.qf
#define Xg Q[k]
#define I ;Y
#define Xi short
#define Xj O S
#define Xk IN[IP]
#define Xl Yh if(
#define Xm >>19)*.000002
#define Xn s.at
#define Xo .001+38*U.01,s.qo)
#define Xp &65535
#define Xq __builtin_ctz
#define Xr s.qo
#define Xs 131071)
#define Xt clamp(
#define Xu O Y
#define Xv E Y
#define Xw qi.qk
#define Xx Z7<N;i++
#define Xy J Z4 v++
#define Xz Y zy,Y qg,Y
#define X0 s,m)
#define X1 >>17)
#define X2 hi[v]
#define X3 RNG&qv
#define X4 m.c
#define X5 Q[i
#define X6 Yl[v]
#define X7 qv.ql()
#define X8 Y qg,Y qa
#define X9 qi.ql[u]
#define Va s,m
#define Vb J Z4
#define Vc m.a
#define Vd Zh<char>
#define Ve lo[v]
#define Vf x=Q[a],y=Q
#define Vg Yp i,S j
#define Vh V a=0;a<N;
#define Vi first
#define Vj (IN[IP++]-'0')
#define Vk s.zt
#define Vl 1.0
#define Vm .001*Xr
#define Vn Z2[b]-Z2[a]
#define Vo fill_n
#define Vp copy_n
#define Vq Ye,RNG
#define Vr -0.002*rv
#define Vs Yj[b]-Yj[a]
#define Vt )C Y
#define Vu qn(s);
#define Vv k+1]
#define Vw u][v]
#define Vx Z7<N;++i
#define Vy (S)
#define Vz m.b
#define V0 resize
#define V1 swap
#define V2 Z u
#define V3 m.xs
#define V4 )E{H
#define V5 Yi=a;k
#define V6 1e-12
#define V7 float
#define V8 ;}S
#define V9 nth_element
#define Ua >>32)
#define Ub template<class
#define Uc m.dC
#define Ud qb::qw
#define Ue j5[v]
#define Uf S v){H
#define Ug i][j]
#define Uh {0,1,2,3,4,5,6
#define Ui 1ULL<<
#define Uj ){Y
#define Uk ;k++)
#define Ul X4+1
#define Um s.qt
#define Un hi[u]
#define Uo Q.data()
#define Up zq(0,N-1)
#define Uq ;Um+=Uc;s.Gi+=m.u9;s
#define Ur Zw,qb&w,RNG&r,Xz qa
#define Us end()
#define Ut ;}Yh
#define Uu qg,qa
#define Uv a,b)
#define Uw E K>
#define Ux Yl[u]
#define Uy ;H
#define Uz S((
#define U0 r.ql()
#define U1 J u:z8[v]
#define U2 p[k]
#define U3 hz[v]
#define U4 xp.p.Xc
#define U5 v:x9[u]
#define U6 J t=0;t
#define U7 ]X v<0)W
#define U8 mk[v][Xf(U nr[v]
#define U9 qv.gd()
#define Wa sizeof
#define Wb Z v
#define Wc m.u9
#define Wd m.ya
#define We >>19)
#define Wf s,qv,m
#define Wg Vl/L Vl,vc+s.hy)
#define Wh x=Q[p1],y=Q[p2
#define Wi Yq){H(a<0||b<0)
#define Wj O K
#define Wk O D
#define Wl jh.q6
#define Wm lo[u]
#define Wn u,v)
#define Wo Zj Zu i=0;i
#define Wp Uq.Ei+=Wd;s.pn()
#define Wq ;E M s3=0x1FFFFu;Wc=Uz n1&s3)
#define Wr S k
#define Ws >>16
#define Wt Yb<N
#define Wu assign(N,
#define Wv =Vy zp()
#define Ww Xy)if(vz[v]
#define Wx v0[x]+vf[y]
#define Wy y==x||y==x+1)W
#define Wz Uu,zx-1)){vq.ti
#define W0 (M)
#define W1 N-1
#define W2 ){T
#define W3 Xr*.001
#define W4 je(Va,1
#define W5 )X
#define W6 J Z3
#define W7 Y0 D
#define W8 ;T
#define W9 true;
#define Qa Y qh
#define Qb ;memmove
#define Qc ~0ULL
#define Qd back()
#define Qe Zk v)
#define Qf 0;Y
#define Qg q8&&qe
#define Qh V Z4++v
#define Qi pair<S,S
#define Qj b=0;b
#define Qk xn[1].va
#define Ql Z p1=Vc,p2=X4
#define Qm Z Yv=m.j,d=Ul
#define Qn Y)Gi*0.001;h9=(Y)Ei*0.001
#define Qo ;Wd=Uz n1 X1+(n2 X1+(n3 X1
#define Qp Wd+=Uz t X1+(z X1)-Uz l X1
#define Qq ==0
#define Qr ;}Zx
#define Qs )C if(
#define Qt [i])
#define Qu ye[Xf(x0)]
#define Qw L 0.,yl.xo-wr)-vk-1.e-12
#define Qx (Y
#define Qy qx&m
#define Qz X5-1]
#define Q0 v=0;Y2)v=v*10
#define Q1 qx m X!kx(Wf)Vt d=je(Va
#define Q2 Vg F i<0||j==N)H 0.;S
#define Q3 __builtin_convertvector
#define Q4 P P
#define Q5 -Z2
#define Q6 E VI
#define Q7 Vb++v
#define Q8 std::move
#define Q9 Q.Z1
#define Ja =0;J
#define Jb Yp a,S b
#define Jc -Uz o1 X1+(o2 X1+(o3 X1
#define Jd X t>qh)Y1 Y q5=(t-zb)
#define Je zz>=0?zz:p6[X7&4095]/zy
#define Jf S(j5 Qt,Y5(lo Qt,Y5(hi Qt
#define Jg reverse
#define Jh J v
#define Ji -Yj
#define Jj }CW Y3
#define Jk };Zt
#define Jl .002*rv
#define Jm (VI)
#define Jn w.qr
#define Jo Uk if(k
#define Jp 1]:N
#define Jq Vc=a;Vz
#define Jr 0x9e3779b97f4a7c15ULL
#define Js ){H
#define Jt )if(
#define Ju i+1
#define Jv ;E D
#define Jw w.q7(m)
#define Jx Yc Z Yv=X4,gn=b-a,go
#define Jy Wc+=Uz t&Xs+(z&Xs)-Uz
#define Jz 0.0
#define J0 operator
#define J1 copy
#define J2 size
#define J3 __builtin_popcountll
#define J4 begin
#define J5 W S
#define J6 Zh<Y
#define J7 Zr)a
#define J8 ;}H
#define J9 0;if
#define Ka Q[c
#define Kb Ye,X3
#define Kc qg*q4
#define Kd k++V2=Xg
#define Ke xn[0].va
#define Kf wh+(b-a)
#define Kg w=0;w<s0;w++
#define Kh u=0;u<N;++u
#define Ki Wo<q Z0;i++)for(T&e
#define Kj 56&15)<yd&&na)u=jm[(
#define Kk &](VI q)AL{VI x=q1(hv
#define Kl Uy(Wx-(q&Yt*Vm+(q Xm
#define Km &&Zq
#define Kn ++Z
#define Ko X5]
#define Kp U 1.,
#define Kq &&Xw>=4
#define Kr jk[u]
#define Ks ;alignas(32
#define Kt [t-1]
#define Ku (zi&8191)Qq
#define Kv Zh<pair<string,K>>
#define Kw ++jl){Vx Uj qj=-1e6
#define Kx Wi?Jz:Qx)(SR[J7*N+b
#define Ky Uz o1&s3)+(o2&s3)+(o3
#define Kz W V3=2;Jq=b;X4=d-1
#define K0 ;Jy l&Xs+(h&Xs);Qp+
#define K1 v;Yr&v,p,Wa v)Uy v;
#define K2 4095
#define K3 __builtin_popcount
#define K4 ++k
#define K5 L 0
#define K6 e.to
#define K7 Q2 x=Ko,y=Q[j];Zl q
#define K8 k++F!(k&3)Km>vi)Y1
#define K9 0;S
#define Ha Q[a
#define Hb 1;if
#define Hc w.q6
#define Hd wo.n
#define He zg,v)
#define Hf j9.Zk{
#define Hg );}}
#define Hh (e&Yt
#define Hi s.zq(Vc,X4
#define Hj Zw,qb&w,E
#define Hk (k<64?a:b)
#define Hl *q4,-0.5*zl,2.0*zl
#define Hm i=W1;i>=0;i--V2=y4
#define Hn p4[u][Xf(32)]Xp;if
#define Ho g[q[i]]Jt e.ff>V6&&
#define Hp [i]-v0[j]:qs[Ug-vf
#define Hq ;M l=sr(x,v),h=sr
#define Hr ,z=sr(y,v)K0(h X1)
#define Hs K4)qr[Vv=qr[k]+s1[k
#define Ht s);xh();f5(qe);z4(
#define Hu Wo<Zr)N*N;i++)SR[i
Zt RNG{Zo s;explicit RNG(Zo x):s(x?x:88172645463325252ULL){}Zo ql(){s^=s<<13;s^=s>>7;s^=s<<17;H s;}Y gd(Js(ql()>>11)*(Vl/9007199254740992.0)V8 qf(S n Js Vy(((ql()Ua*(Zo)W0 n)Ua;}};O E char*envs(E char*k,E char*d){E char*v=getenv(k)Uy v?v:d;}O Vd IN;O Zu IP=0;Y3 ng(){IN.V0(1<<22);Zu x8=0 Zj;;F x8==IN Z0)IN.V0(IN Z0*2);Zu r=fread(IN.data()+x8,1,IN Z0-x8,stdin)X r==0)Y1 x8+=r;}IN.V0(x8);IN.Zk 0);}Y3 w3(){Ys Xk&&(Xk==' '||Xk=='\n'||Xk=='\r'||Xk=='\t'||Xk=='\v'||Xk=='\f'))IP++;}O ll zp(){w3();ll Q0+Vj;H v;}O M us(){w3();M Q0+W0 Vj;v*=1000;if(Xk=='.'){IP++;M zl=100;Y2){v+=zl*W0 Vj;zl/=10;}}H v;}Xu fh(){w3()I Q0+Vj X Xk=='.'){IP++I f=0.1;Y2){v+=Vj*f;f*=0.1;}}H v;}Xj N;O ll L0,B;O J6>Qv;O Zh<ll>hz,j5,t3;O Zh<M>SR;O Zh<K>>x9,z8;Wj>lo,hi;Xu vc,h2;Y0 M sr Wi?0u:SR[J7*N+b]Yz Y sv Kx]&0x1FFFFu)*0.001 Yz Y rv Kx]X1*0.001 Yz Y w4(Y hy Js h2==0?Jz:log(L vc+hy,V6));}Xu q4=Vl;Y0 Y t4(Y hy,Y qo,Y dG F h2==0)H Jz;if(qo>Vl||vc+hy+dG<Vl)H w4(hy+dG)-w4(hy)I x=dG*qo;if(x>=0.05||x<=-0.05)H w4(hy+dG)-w4(hy)Uy x*(Vl-x*(0.5-x*(Vl/3.0-x*0.25)))Yz Y w5(Y z Uj zc=z>-20.0?z:-20.0;zc=zc<Jz?zc:Jz;int32_t kg=(int32_t)(12102203.0f*(V7)zc+1064986823.0f);V7 r;Yr&r,&kg,Wa r)I v=z>-20.0?Qx)r:Jz;H z>=Jz?Vl:v;}Wk xy;O ll v7;O ll zw(Uw&p){ll yz=0,c=v7;J a:p){c+=j5[a]*yz;yz+=hz[a]J8 c;}Y3 m0(Uw&p,ll&Gi,ll&Ei){Gi=Ei=0;Yb+1<N Uk{M v=SR[Zr)U2*N+p[Vv];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y3 gf(Uw&p,Y&hy,Y&h9){ll Gi,Ei;m0(p,Gi,Ei);hy=(Qn;}Xu w6(Uw&p Uj hy,h9;gf(p,hy,h9)Uy w4(hy)-Qx)zw(p)/Qx)B-0.002*h9;}Wk q2(Uw&p F(S)p Z0!=N)W K>qy(N,-1);Wt;k++F U2<0||U2>=N||qy[U2]!=-1)W qy[U2]=k;}W6{if(qy[u]<Wm||qy[u]>Un)W J U5)if(qy[u]>=qy[v])W}Yf}Zt Data{S o,p;Y5 e,l;};O Data m1 P;Wj>y4;Xj v8=0;O Zh<Zo>v9,vy;W7 fi Yq Js(v9[J7*v8+(b>>6)]>>(b&63))&1ULL Yz D fj Yq){E Zo*da=&vy[J7*v8],*ab=&v9[Zr)b*v8]V w=0;w<v8;++w)if(da[w]&ab[w])Yf W}W7 pb Yq Js a!=b&&!fi(Uv&&L lo[a]+1,lo[b])<=U hi[a]+1,hi[b])&&!fj(Uv;Jj vd(){K>pc(N,0)V Z3 J U5)pc[v]++;y4.clear();K>st;W6 if(!pc[u])st.Zk u);Ys!st.Xc V2=st.Qd;st.pop_back();y4.Zk u)V U5 Jt--pc[v]Qq)st.Qe V8 s0=(N+63)/64;v8=s0;Zh<Zo>fk(Zr)N*s0,0),e8(Zr)N*s0,0)V Hm[i]V U5){fk[Zr)u*s0+v/64]|=Ui(v%64)V Kg)fk[Zr)u*s0+w]|=fk[Zr)v*s0+w];}}Xx Wb=y4[i]V u:z8[v]){e8[Zr)v*s0+u/64]|=Ui(u%64)V Kg)e8[Zr)v*s0+w]|=e8[Zr)u*s0+w];}}v9=e8;vy=fk;T m2=[&](E Zh<Zo>&bs,S u){K>yy;J Kg){Zo x=bs[Zr)u*s0+w];Ys x Z b=Xb(x);yy.Zk w*64+b);x&=x-1;}}H yy;}V round=0;round<4;round++){D kr=Zn J Hm[i];K>d=m2(fk,u)X d.Xc)C K>hs;Jh:d)hs.Zk X2);sort(hs.Z1,hs.Us)R qj=Un Zj Zu k=0;k<hs Z0 Uk qj=U qj,hs[k]-Vy(k+1)W5 qj<Un){Un=qj;kr=W9}}Xx Wb=y4[i];K>a=m2(e8,v)X a.Xc)C K>ls;J u:a)ls.Zk Wm);sort(ls.rbegin(),ls.rend())R qj=Ve Zj Zu k=0;k<ls Z0 Uk qj=L qj,ls[k]+Vy(k+1)W5 qj>Ve){Ve=qj;kr=W9}Y9!kr)Y1}}Wk nh(E Vd&pd,S zb,K>*yy=nullptr){K>pc(N,0)V Z3 if(!pd[u])J U5)pc[v]++;Zh<K>>w7(N+1);priority_queue<Qi>,Zh<Qi>>,greater<Qi>>>y5;T m3=Yp v,Wr F Ve<=k)y5.push({X2,v});Yh w7[Ve].Qe;}V Z3 if(!pd[u]&&pc[u]Qq)m3(u,zb);Yi=zb;k<N Uk{Jh:w7[k])y5.push({X2,v});w7[k].clear(W5 y5.Xc)W T[h,v]=y5.top();y5.pop(W5 h<k)W if(yy)yy->Qe V w:x9[v]Jt--pc[w]Qq)m3(w,k+1);}Yf}Ub fl,class gg>Wj>ks(fl pe,gg gh){K>pg(N),ez(N),xz;Vd pd(N)Qh){pg[v]=z8[v]Z0;++ez[X2];}Wt;K4 Z qk=0,ch=k Zj;ch<N;++ch){qk+=ez[ch]X qk>=ch-k+1)Y1}S qj=-1,zg=k?xz.Qd:-1;Y q9=-Z8 Qh F pd[v]||pg[v]||Ve>k||X2>ch||X2<k Vt x=pe(He X x>q9){qj=v;q9=x;}Y9 qj<0)H{};xz.Zk qj);pd[qj]=1;--ez[hi[qj]]V v:x9[
qj])--pg[v];gh(qj)J8 xz;}Wj>kh(E function<Y(S,S)>&pe Js ks(pe,[]Vy{});}Wj>ja(Uw&ni){K>ji(N);Wt Uk ji[ni[k]]=k;H kh(Yp,Uf-Qx)ji[v];});}Xu ph=Vl;Y0 Y fm Yq Js sv(Uv-0.002*ph*rv(Uv;}Xu zo(Uf U3==0?1e18:Qx)Ue/Qx)U3;}Zt cl{Zt h9{S to;Y ff;S u8;};Zh<Zh<h9>>g;K>nd,it;explicit cl(S n):g(n),nd(n),it(n){}Zx jx Yq,Y c){g[a].Zk{b,c,Vy g[b]Z0});g[b].Zk{a,0,Vy g[a]Z0-1});}D bfs(S s,S t){fill(nd.Z1,nd.Us,-1);nd[s]=0;K>q{s}Ki:Ho nd[K6]<0){nd[K6]=nd[q[i]]+1;q.Zk K6)J8 nd[t]>=0;}Y e9(S v,S t,Y f F v==t)H f;J&i=it[v];i<Vy g[v]Z0;i++){h9&e=g[v][i]X e.ff>V6&&nd[K6]==nd[v]+1 Uj d=e9(K6,t,U f,e.ff)W5 d>V6){e.ff-=d;g[K6][e.u8].ff+=d;H d;}}}H 0;}Y vu(S s,S t Uj f=0;Ys bfs(s,t)){fill(it.Z1,it.Us,0);Ys Y d=e9(s,t,1e300))f+=d J8 f;}Vd w8(S s){Vd pk(g Z0,0);K>q{s};pk[s]=1 Ki:Ho!pk[K6]){pk[K6]=1;q.Zk K6)J8 pk;}};Wj>vp(E Vd&m4){K>zh(N,0)V Z4 v++Jt m4[v])U1)if(m4[u])zh[v]++;priority_queue<pair<Y,S>>pq;Xy)if(m4[v]&&!zh[v])pq.push({zo(v),-v});K>yy;Ys!pq.Xc Wb=-pq.top().Y7;pq.pop();yy.Qe V w:x9[v]Jt m4[w]&&--zh[w]Qq)pq.push({zo(w),-w})J8 yy;}CW Wj>y6(Qa){Vd vz(N,1)R kt=N;K>yy;Ys kt>0 Km<qh){K>m5;Ww){D ok=W9 U1)if(vz[u]){ok=Zn Y1}if(ok)m5.Qe V8 y7=-1;Jh:m5)if(U3==0){y7=v;Y1}if(y7>=0){yy.Zk y7);vz[y7]=0;kt--;C}S m6=m5[0]V v:m5)if(zo(v)>zo(m6))m6=v;Vd A(N,0);A[m6]=1;Y ve=zo(m6),zl=1;Ww)zl+=Ue+ve*U3 V ra=0;ra<40;ra Kn s=N,t=N+1;cl d(N+2)I qy=0;Ww Uj w=Ue-ve*U3 X w>0){d.jx(s,v,w);qy+=w;}Xl w<0)d.jx(v,t,-w)V u:z8[v]Jt vz[u])d.jx(v,u,1e300);}Y f=d.vu(s,t)X qy-f<=1e-9*zl)Y1 Vd za=d.w8(s),s2(N,0)I sp=0,so=K9 gi=0;Ww&&za[v]){s2[v]=1;sp+=Ue;so+=U3;gi++G!gi||so<=0)Y1 Y nl=sp/so;if(nl<=ve*(1+V6))Y1 ve=nl;A=s2;}K>part=vp(A)V v:part){yy.Qe;vz[v]=0;kt--;}Y9 kt>0)Jh:vp(vz))yy.Qe Uy yy;Jj w9(Kv>&j9,X3,Qa){Zh<ll>m7(N*N),m8(N)V Kh)Q7){ll ut=L 0LL,U3*j5[u]-hz[u]*Ue);m7[u*N+v]=ut;m8[v]+=ut;}Xv gj[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Y qg:gj F Zq>qh)Y1 T j6=m8;T q9=Yp zg,Uf fm(He/ph-qg*Y(j6[v])/B+0.04*U9/N;}W8 gk=Yp u){Q7)j6[v]-=m7[u*N+v];}W8 xz=ks(q9,gk)X q2(xz))Hf"joint",Q8(xz)}Hg Wj>ma(E J6>&w,S n,Y sign){Xv INF=Z8;J6>u(n+1,0),v(n+1,0),mb(n+1);K>p(n+1,0),t5(n+1,0);Vd fn(n+1)V i=1;i<=n;i++){p[0]=i;S j0=0;fill(mb.Z1,mb.Us,INF);fill(fn.Z1,fn.Us,0);do{fn[j0]=1;S i0=p[j0],j1=Qf zj=INF;Xv*jy=&w[Zr)(i0-1)*n]V j=1;j<=n;j++Jt!fn[j]Uj ku=sign*jy[j-1]-u[i0]-v[j]X ku<mb[j]){mb[j]=ku;t5[j]=j0 G mb[j]<zj){zj=mb[j];j1=j;}}Yn<=n;j++Jt fn[j]){u[p[j]]+=zj;v[j]-=zj Ut mb[j]-=zj;j0=j1;}Ys p[j0]!=0);do{S j1=t5[j0];p[j0]=p[j1];j0=j1;}Ys j0)J8 p;}CW Wj>pl(Y&jb Z n=N+1;Xv gl=-1e7;J6>w(Zr)n*n,gl)Vh a++)J Qj<N;b++F!pb(Uv)C w[J7*n+b]=fm(Uv;}Xy F Ve==0)w[Zr)N*n+v]=J9(X2==W1)w[Zr)v*n+N]=0;}T p=ma(w,n,-1);K>fo(n)V j=1;j<=n;j++)fo[p[j]-1]=j-1;jb=0;Yy<n;a++)jb+=w[J7*n+fo[a]];K>gm(n,-1)W8 cm=[&](){fill(gm.Z1,gm.Us,-1)R c Ja s=0;s<n;s++Jt gm[s]<0 Z x=s;Ys gm[x]<0){gm[x]=c;x=fo[x];}c++J8 c;}R rb=cm();Ys rb>1 Uj qj=-Z8 R ba=-1,bb=-1;Yy<n;a++Uj wa=w[J7*n+fo[a]]V b=a+1;b<n;b++Jt gm[a]!=gm[b]Uj g=w[J7*n+fo[b]]+w[Zr)b*n+fo[a]]-wa-w[Zr)b*n+fo[b]]X g>qj){qj=g;ba=a;bb=b;}}}V1(fo[ba],fo[bb]);rb=cm();}K>rc;J x=fo[N];x!=N;x=fo[x])rc.Zk x)Uy rc;}HX O M qd Q4;Zt Z32{S v;Z32(ll x=0):v(S(x)){}J0 ll(V4 v;}Jk qc{K>p,qy;Z32 PO[520],PP[520];M zt[512]={};ll qt=0,Gi=0,Ei=Qf hy=0,h9=0,qo=Vl;Zx pn(){hy=(Qn;qo=(vc+hy>=Vl)?(Vl/(vc+hy)):2.0 Qr jc(Uw&perm){p=perm;qy.Wu 0);Up;qt=zw(p);m0(p,Gi,Ei);pn()Qr zq(Yu,S c){V5<=c Uk{qy[U2]=k;PO[Vv=PO[k]+hz[U2];PP[Vv=
PP[k]+j5[U2];}Yi=L a-1,0);k<=c Uk mc(k)Qr mc(Wr V2=U2;zt[u]=k+1<N?qd[u][p[Vv]:0;}Y h6(V4 w4(hy)-Qx)qt*q4-0.002*h9 V8 at(Wr V4(k<0||k>=N)?-1:U2;}Jk qx{S xs=0,a=0,b=0,c=0,u9=0,ya=0,j=0;ll dC=0;};Y0 Zx xg(Ye,Qy Z Yv=X4;S pa=Xn(a-1),x1=Ha],xb=Q[b-1],y1=Q[b],yc=Ka],nc=Xn(c+1);M o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Wq+(n2&s3)+(n3&s3))-Ky&s3))Qo)Jc);ll OA=Vn,PA=Vs,OB=Z2[c+1]Q5[b],PB=Yj[c+1]Ji[b];Uc=OB*PA-OA*PB Yz D qm(Jx=c-b+Hb(gn<=go){V5<b Uk J y:x9[Xg]Z q=Yl[y]X q>=b&&q<=c)W}}Yh{Yi=b;k<=c Uk J x:z8[Xg]Z q=Yl[x]X q>=a&&q<b)W}}Yf}W7 um(Jx=c-b+1;V5<b Jo+go>hi[Xg])W Yi=b;k<=c Jo-gn<lo[Xg])W H qm(X0 Yz Zx md(Yd Z*p=Uo+Vc,x=Vz-Vc,y=Ul-Vz,t P X x<y){Yr t,p,Yx*x)Qb(p,p+x,Yx*y);Yr p+y,t,Yx*x)Ut{Yr t,p+x,Yx*y)Qb(p+y,p,Yx*x);Yr p,t,Yx*y);}Hi)Yz Zx uu(Ye,Qy Ql;S Wh],a=Xn(p1-1),b=Q[p1+1],c=Q[p2-1],d=Xn(p2+1);M o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Wq+(n2&s3)+(n3&s3)+(n4&s3))-Ky&s3)+(o4&s3))Qo+(n4 X1)Jc+(o4 X1);ll OM=Z2[p2]Q5[p1+1],PM=Yj[p2]Ji[p1+1];Uc=(hz[y]-hz[x])*PM+hz[y]*j5[x]+OM*j5[x]-hz[x]*j5[y]-OM*j5[y]Yz D jj(Yc Ql,Wh]V z:x9[x]Z q=Yl[z]X q>p1&&q<=p2)W}J z:z8[y]Z q=Yl[z]X q>=p1&&q<p2)W}Yf}W7 kv(Yc Ql,Wh]X hi[x]<p2||lo[y]>p1)W H jj(X0 Yz Zx t6(Yd){V1(Q[Vc],Q[X4]);Hi)Yz S y8(X3 F N<=1)H 1;Zo r=X7;M hi32=W0(r Ua,lo32=W0 r;S lim=(lo32<3435973837u)?U W1,12):(W1)Uy 1+Vy(((Zo)hi32*W0 lim)Ua;}O Zh<K>>ze;Wj>yb,jk;Xu v0 P,vf P,qs Q4,ka,me,pr;Xj zx;Xu cn Q4,rd;O ll gp Q4;Xj gq P,fp P;Y3 mf(){W6{S l=0,n=0;ll a P;Xy)if(u!=v F fi(Wn||X2<=Wm)++l;Xl!fi(v,u)&&Ve<Un)a[n++]=U3*j5[u]-hz[u]*Ue;}sort(a,a+n);ll*p=gp[u];p[l]=0;Yb<n;K4)p[l+Vv=p[l+k]+a[k]R x=gq[u]=L l,Wm),y=fp[u]=U l+n,Un);ll ki=*min_element(p+x,p+y+1);Yi=x;k<=y Uk U2-=ki;}W6 Xy Z l=L gq[u],gq[v]-1),r=U fp[u],fp[v]-1)X l>r){cn[Vw=1e5;C}T f=Yp k Js gp[u][k]+gp[v][Vv;};Ys l<r Z m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yh r=m;}cn[Vw=q4*f(l);}}Y3 kj(Y t){ka=.72;me=.55;pr=.48;zx=4;J Kh)Q7)qs[Vw=pb(Wn?sv(Wn*t-Jl(Wn-rd*cn[Vw:-1e9;J jl=0;jl<zx;Kw,Y7=qj;Yn<N;++j Uj q=jl%2?qs[j]Hp[j]X q>qj)Y7=qj,qj=q;Xl q>Y7)Y7=q G qj<-10)qj=J9(Y7<-10)Y7=qj;Y&x=jl%2?vf[i]:v0[i];x=.55*x+.45*(me*Y7+(1-me)*qj Hg}Y3 kw(Ye){J jl=0;jl<2;Kw;Yn<N;++j F Yl[jl%2?i:j]==1+Yl[jl%2?j:i]Vt q=jl%2?qs[j]Hp[j];qj=L q,qj)G qj<-10 Vt&x=jl%2?vf[i]:v0[i];x=(x+qj)*.5;}}}Y3 xh(){ze.Wu{})Vh++a W2&jy=ze[a]V Qj<N;++b)if(pb(Uv)jy.Zk b)R qk=U 24,S(jy Z0));partial_sort(jy.Z1,jy.Z1+qk,jy.Us,Yp x,S y Js qs[a][x]-ka*vf[x]>qs[a][y]-ka*vf[y];});jy.V0(qk);}yb.assign(Zr)N*24,0);jk.Wu 0)Vh++a){jk[a]=Vy ze[a]Z0;J1(ze[a].Z1,ze[a].Us,yb.Z1+J7*24);}}Zt y9{S ql P[16];Zl char wb P[16][16],jz P[16];Zx uv(){Xx)Yn<qk;j Kn n=0;Yb<qk Uk if(ql[i][k]>=0&&ql[i][k]!=ql[Ug)wb[Ug[n++]=k;jz[Ug=n;}}S wc(S i,S j,Zl wd Z n=jz[Ug;H n?wb[Ug[(wd*n)>>8]:j V8 qk=0,j7=Qf v1[16]{};Zx gr(Ye,Y ps F qk==16 Z co=0,gs=-1,fr=K9 hit[16]{};Wt-1;K4 W2 jy=ql[Xg];Yn<16;j++)hit[j]+=jy[j]==Q[Vv;}Z7<16;i++F hit[i]>gs)gs=hit[i],co=i;if(v1[i]<v1[fr])fr=i;}j7=gs*10>=N*9?co:fr;if(ps<v1[j7])H;}v1[j7]=ps;Vx)ql[Ko][j7]=Xn(Ju);j7=(j7+1)&15;qk=U qk+1,16);uv(Hg;O y9 qi;Xj zn P,zr P;Xj we P,jm P,na;Xj re,yd;Xu rg,kb;Y3 vg(Kb F N<4)H;Xu ev P,ft P;Z7+1<N;++i Z a=Ko,b=X5+1];ev[i]=sv(Uv*Xr Vr(Uv R fu=0;Yn<Xw;j++)fu+=qi.ql[a][j]==b;we[a]=fu;ev[i]+=rg*(.001+40*Xr)*fu/16.;ft[i]=ev[i];}na=0;we[Q.Qd]=0;Yn<N;j++Jt we[j]<re)jm[na++]=j;S rh=((W1)*58)/100;V9(ft,ft+rh,
ft+(W1))I thr=ft[rh]R zb=0;Vx F Ju==N||ev[i]<thr||i-zb+1>=16||!Y8(16)){Yi=zb;k<=i;K4){zn[Xg]=i-k+1;zr[Xg]=k-zb+1;}zb=Ju;}}}Xj ye P,x0=0;Xu m9 P;Y3 pt(Ye){O pair<Y,S>xo P;S n=0;Yb+1<N;K4 Z a=Xg,b=Q[Vv I v=sv(Uv*Xr Vr(Uv;xo[n++]={v-L v,m9[a])-pr*vf[b],a};}x0=L 1,U n,N/10));V9(xo,xo+x0-1,xo+n);Z7<x0;++i)ye[i]=xo[i].Y7;}Wk kx(Kb,Qy,Zl qe=0){Zo r0=X7;M b0=W0(r0 Ua,b1=W0 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)Z x=Vy(((Zo)b1*W0 N)Ua,y;{Yw xb=Yl[ye[((b1 Ws)*W0 x0)Ws]],msk=-Vy((x0!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yw px=Q[x];E M cs=U qe?qe:24u,W0 jk[px]);Zo r1=X7 R yf=J9(qe Kq&&(r1 Ua<1073741824u Wb=qi.ql[px][Y8(Xw)U7 y=X6;}Xl!cs||W0(r1 Ua<687194767u)y=Vy(((Zo)W0 r1*W0 N)Ua;Yh{M k1=1u+W0(((Zo)W0 r1*cs)Ua R ta=yb[Zr)px*24+Y8(Vy k1)];y=Yl[ta&0xFFFF];yf=ta Ws G Wy Zo r2=X7 R glim=(qe||W0(r2 Ua<2576980378u)?U 6,N):N;S vh=1+Vy(((Zo)W0 r2*W0 glim)Ua Jv lt=x<y;D sd=(r2&1ULL)!=J9(yf&&((r2>>40)&3ULL))sd=(yf==2)X qe&&((r2>>42)&7ULL)<3ULL Z clen=sd?zn[Q[y]]:zr[px];vh=clen V8 a1=sd?x+1:K5,x-vh+1),b1p=sd?y:x+1,c1=sd?U W1,y+vh-1):y-1;S b2=sd?U x,y+vh):L y+1,x-vh+1);V3=0;Vc=lt?a1:y;Vz=lt?b1p:b2;X4=lt?c1:x;xg(X0;Yf}if(N>=3&&b1<1073741824u Z p1=Y8(N),d=1+y8(qv),p2=p1+d;if(p2>=N)W V3=1;Vc=p1;X4=p2;Vz=-1;uu(X0;Yf}M rl=W0(X7 Ua R x8=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)x8=4+Y8(5)R d=y8(qv),i=Y8(N)Jv fw=(X7&1ULL)!=0;V3=0;Vc=fw?i:i-d;Vz=fw?i+x8:i;X4=fw?i+x8+d-1:i+x8-Hb(Vc<0||Vz<=Vc||X4<Vz||X4>=N)W xg(X0;Yf}W7 four(Kb,Qy,S qp,S wf){Zo r=X7 R x=Y8(N),y X(r&7)<2&&x0)x=Yl[ye[Y8(x0)]]R u=Q[x]X(r&24)&&Kr)y=Yl[yb[24*u+Y8(1+Y8(U 12,Kr)))]Xp];Xl(r&32)Kq Wb=X9[Y8(Xw)U7 y=X6 Ut y=Y8(N)X Wy Yu=U x+1,y),c=L x+1,y)R p=1+Y8(qp),q=1+Y8(qp)X(r&192)Qq)p=zn[Q[y]],q=zr[u]X((r>>12)&15)<(Zl)wf)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Ut b=a+p,d=c+q;if(a<0||b>=c||d>N)Kz;m.j=c;T cp=Vg Z x=Xn(i-1),y=Xn(j-1),v=Xn(i),w=Xn(j)Hq(y,w),t=sr(x,w)Hr;};cp(a,c);cp(b,d);Uc=(Z2[d]Q5[b])*(Yj[c]Ji[a])-(Yj[d]Ji[b])*(Z2[c]Q5[a]);Yf}W7 wg(Yc Qm;V5<b Uk Jh:x9[Xg]Jt X6>=b&&X6<d)W Yi=c;k<d Uk Jh:z8[Xg]Jt X6>=b&&X6<c)W Yf}W7 fv(Yc Qm;V5<b Jo+d-b>hi[Xg])W Yi=c;k<d Jo+a-c<lo[Xg])J5 vv=d-c-(b-a)X vv)Yi=b;k<c Jo+vv<lo[Xg]||k+vv>hi[Xg])W H wg(X0;}Y3 t7(Yd Qm;S wh P;T p=Uo;J1(p+a,p+b,wh);J1(p+c,p+d,Kf)Qb(p+a+(d-c),p+b,(c-b)*Yx);J1(wh,Kf,p+d-(b-a));J1(Kf,Kf+(d-c),p+a);s.zq(a,d-1)Yz D jd(Yc Js V3==2?fv(X0:V3==0?um(X0:kv(X0 Yz Zx xa(Yd F V3==2)t7(X0;Xl V3==0)md(X0;Yh t6(X0 Wp Yz Y je(Yc,S fx,Y qg=Vl F fx==0)H-Qx)Uc*q4;Xv v=t4(s.hy,Xr,Qx)Wc*0.001)-qg*Qx)Uc*q4-Qx)Wd*2e-6;H(Um+Uc>B&&Uc>0)?-Z8:v;}Xu pw(Kb,S fx Uj uw=K9 gi Ja it=0;it<4000&&gi<600;it++){Q1,fx)X d<0&&isfinite(d)){uw+=-d;gi++;}}H gi?(uw/gi)/0.9:1e-6;}O qc xp;Xu xt=-Z8;Y3 qn(Ye F Um>B)H;Y f=s.h6(W5 f>xt){xt=f;xp=s;}}Y3 wi(Zw,X3,Qa){qc py=s;Y T0=pw(s,qv,0),hw=T0,zy=Vl/hw,zb=Zq Zj long it=0;Um>B;it++F(it&255)Qq Uj t=Zq Jd/L 1e-9,qh-zb);hw=T0*pow(1e-4,q5);zy=Vl/hw;}Q1,0)X d<0&&U9>=w5(d*zy)Qs!jd(X0)C xa(X0 X Um<py.qt)py=s;}s=Q8(py);}Zt qb{O Xa qz=1000000;D xq=Zn S q6=0,qr P={},s1[520],zv P Ks)Y5 nj[528]{},nk[528]{},qs[528]{};Zx gt(Ye){Wt;K4 Z&w=zv[Xg];w=Xt w+(s1[k]?2:-1),4,20);}jc(s);Wt;Hs];q6=qr[N];}Xj qw(S v,Wr Js L{0,Ve-k,k-X2})Qr v2(Ye,Wr Wb=Xg;nj[k]=Ve-k;nk[k]=k-X2;qs[k]=zv[v];s1[k]=qs[k]*qw(v,k)Qr jc(Ye){Wt;K4)v2(s,k)V8 q7(E Qy V4 q6?qr[Ul]-qr[Vc]:0 V8 mg Yq,S e)E{O E VH id=Uh,7,8,9,10,11,12,13,14,15};VH uw{},bad{}W8 mh=[](E Y5*p)AL{VH K1
}V r=0;r<2;r++){E Xi sh=r?a-b:e-b;Yw to=r?e:b;J i=r?b:a;i<to;i+=16){VH x=mh(nj+i)-sh,y=mh(nk+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<Xi(to-i);bad|=d>8;uw+=d*mh(qs+i)G!gu(bad))H qz G gu(uw))H 0;VI t=(Jm uw<<16 Ws)+(Jm uw Ws)Uy t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using h8=Xi __attribute__((__vector_size__(16)));Ub mi>D gv(S z3,S to,S sh,S&zd,mi&jo)E{if(z3>to)Yf S i=z3;O E h8 id=Uh,7};h8 uw{},y7{}W8 mh=[](E Y5*p){h8 K1}Zj;i<=to;i+=8){h8 x=mh(nj+i)-Xi(sh),y=mh(nk+i)+Xi(sh);h8 d=x>y?x:y;d=d>y7?d:y7;if(i+7>to)d&=id<=Xi(to-i);h8 vi=d>Xi(8)X __builtin_memcmp(&vi,&y7,Wa vi))W uw+=d*mh(qs+i);}zd+=uw[0]+uw[1]+uw[2]+uw[3]+uw[4]+uw[5]+uw[6]+uw[7]Uy!jo(zd);}Ub mi>S zj(Yc,S pz,mi jo)E{if(xq)H 0;E Yg=X4;if(V3==2 Z j=m.j,d=c+1,z=-pz X!gv(a,b-1,d-b,z,jo)||!gv(j,c,a-j,z,jo)||!gv(b,j-1,d-j-b+a,z,jo))H qz;H z G V3 Z Vf[c],u=qw(x,c),v=qw(y,a)X L Wn>8)H qz;H qs[a]*u+qs[c]*v-s1[a]-s1[c]G nk[a]+c-b+1>8||nj[b]+b-a>8)H qz;Yw z=mg(a,b,c+1)Uy z==qz?z:z-pz Qr kk(Yc,S zd F xq)H;Yw cq=q6;q6+=zd;E Yu=Vc,c=X4;if(V3==1){v2(s,a);v2(s,c)Ut V5<=c;K4)v2(s,k)X q6){Yi=cq?a:0;k<=(cq?c:W1);Hs]X cq&&zd)Yi=c+2;k<=N Uk qr[k]+=zd;}}};Xu ri;O Xv wj=0.253,rj=1.29,mj=1.16;O Xv drop=2.4;Y3 fy(Ye,S u Z i=Ux,qk=Qf r=1./(Xo)I xo[24],zl=0.002+100.0*Xr;S*jy=yb.data()+24*u;Jh:ze[u]Z j=X6,p=Xn(j-1)I mc=sv(Wn*Xr Vr(Wn,lost=sv(p,v)*Xr Vr(p,v)R dv=Ud(v,i+(i<j)),du=Ud(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z2[j]Q5[Ju],pm=Yj[j]Ji[Ju];dCv=U3*pm-Ue*om;dCu=om*j5[u]-pm*hz[u]Ut{ll om1=Z2[Ju]Q5[j+1],pm1=Yj[Ju]Ji[j+1],om2=Z2[i]Q5[j],pm2=Yj[i]Ji[j];dCv=om1*Ue-pm1*U3;dCu=hz[u]*pm2-j5[u]*om2;}Y rk=zl*U 0.5,0.06*dv)+Xt 0.65*Y(dCv)Hl)I rn=zl*U 0.5,0.06*du)+Xt 0.65*Y(dCu)Hl)R ta=((rk<=rn?2:1)<<16)|v;Y tb=p<0?0:lost-v0[p]I q9=mc-ri*cn[Vw-pr*tb-(1-pr)*vf[v]*ka-U rk,rn)-zl*(0.25*abs(i-j)/N)X p>=0)q9-=kb*zl*(we[p]/16.0)X v==ze[u].Xe())q9+=.35*zl;Y z=mc*r,reg=z-(vf[v]+v0[u])*r,di=abs(Ju-j),ro=r*cn[Vw I pu=dCu*(r*q4),pv=dCv*(r*q4)I p3=Xt U pu+.1*du,pv+.1*dv),-1.,3.)I jh=.29*U 8.,.2*U du,dv))-.74*Kp.2*du)-.54*Kp.2*dv)I jp=1.9*z+3.02*reg-1.16*L 0.,reg)-1.18*tb*r-1.37*Kp ro);jp+=jh-.4*U 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==ze[u].Xe());jp-=rj*(p>=0?we[p]/16.:0.);jp-=mj*(.39*Xt pu,-1.,3.)+.25*Xt pv,-1.,3.)-.24*Xt U pu,pv),-1.,2.)+.71*p3+.51*Xt p3,0.,2.));q9=(1.-wj)*q9*(r*4.9)+wj*jp-drop*(Ju==j)R k=qk++;Ys k&&xo[k-1]<q9){xo[k]=xo[k-1];jy[k]=jy[k-1];--k;}xo[k]=q9;jy[k]=ta;}}Xu ky(Ye Uj uw=Jz;Q7)uw+=abs(Y(U3)*Yj[N]-Y(Ue)*Z2[N])*q4;H Xt 0.003*N/(uw+0.1),0.45,4.0);}Xj p4 P[32],fz[25][32];Y3 f4(S u,Zl sh Z cs=U sh,(Zl)Kr);Z7<32;++i Z h=fz[cs][i];p4[u][i]=cs?yb[u*24+h]:u;}}Y3 f5(Zl sh){Z7<=N;i++)qd[i][N]=qd[N][i]=0;Yi=1;k<=24;K4 Uj rp=0,g=K9 j Ja i=1;i<=k;++i)g+=Vl/i;Z7<k;++i){rp+=g/k;g-=Vl/(Ju);Ys j<32&&(j+.5)<32*rp)fz[k][j++]=i;}}J Kh){f4(u,sh)Qh)qd[Vw=(sr(Wn&Xs+((sr(Wn X1<<19);}}Xj f6=2,GAP=6,f7=3;W7 rq(Kb,Qy){Zo r=X7 R u=Uz Zo(M(r))*N)Ua X S(r>>Kj(r Ws Xp)*na)Ws];Xl(r&3)Qq&&x0)u=ye[((r Ws Xp)*x0)Ws]R id=0,x=Ux,e=p4[u][(r>>35)&31]R v=e Xp;if(Uz r>>47)&7)<f6 Kq){id=((r>>56)*Xw)>>8;v=X9[id]X v<0||Xn(x+1)==v){id=qi.wc(u,id,(r>>4)&255);v=X9[id U7}e=v V8 y=X6 X Wy D zh=x<y;D za=((e Ws)&&((r>>40)&3))?D(e X1:D(r>>42&1)R vh=1+Uz(r>>50 Xp)*GAP)>>14)X Uz r>>43)&7)<f7)vh=za?zn[v]:zr[u];{if(za?(x+S(zh)<Ve-8||x+S(zh)>X2+8):(y-S(zh)<Wm-8||y-S(zh)>Un+8))W Y9!(e Ws)&&f6>S(r>>47&7)Kq Z cr=id;vh=Hb(za){Ys y+vh<N&&qi.ql[Q[y+vh-1]][cr]==Q[y+vh
])++vh Ut{Ys x>=vh&&qi.ql[Q[x-vh]][cr]==Q[x+1-vh])++vh;}}S z=za?y+vh:x+1-vh;Yu=Vc=zh?U x+1,K5,z)):y;S b=Vz=zh?(za?y:x+1):U x,L y+1,z))R c=zh?L y,U N,z)):x+1;X4=c-1;S i=a?Ha-Jp,j=Q[b-1],k=Ka-1],A=Ha],s1=Q[b],s2=c==N?N:Ka];M g=qd[i][s1]+qd[j][s2]+qd[k][A],h=Vk[i]+Vk[j]+Vk[k];Wc=S(g&Yt-S(h&Yt;Wd=S(g We-S(h We;Uc=(Z2[c]Q5[b])*(Vs)-(Yj[c]Ji[b])*(Vn);Yf}Xj v3 P[6],xc P,np;Xu rs,j2;O Y5 kc Q4;Y0 S p5(Ye,Yu,S c V2=Ha-1],v=Ka-1],Vf[c]Uy kc[u][y]+kc[v][x]-kc[u][x]-kc[v][y];}Y3 wk(Ye,S u Z a=Ux+1,n=0,k[6]X a<N)J z=0;z<Kr;z Kn b=Yl[yb[24*u+z]Xp]R d=abs(b-a)X!b||d<2 Xd v=Q[b-1],Vf[b]R A=Ud(x,b)+Ud(y,a)R B=Ud(u,b-1)+Ud(v,a-1)R g=p5(s,Uv-S(rs*28000*Qx(d)/N+.16*U 9,U A,B)))W5 n>=6&&g<=k[5]Xd t=U n,5);Ys t&&k Kt<g)k[t]=k Kt,v3[u][t]=v3[u]Kt,--t;k[t]=g;v3[u][t]=y;n=U 6,n+1);}xc[u]=n Yz D rt(Vq&r,Qy,S qp,S wf V2=Xf(N),x=Ux+1 X!xc[u]||x>=N)J5 y=Yl[v3[u][Xf(1+Xf(xc[u]))]]X x>y)V1(x,y)X!x||x+1>=y)W Yu=0,b=0,c=0,d=Qf qj=-1e99;Yn<np;j++){Zo w=U0 R i=1+Uz(w Ua*qp)Ua R k=(w&15)<(Zl)wf?i:1+Uz(w>>8 Xp)*qp)Ws)R A=x-(w&16?i:0),s2=y-(w&16?k:0),B=A+i,s1=s2+k X!A||A<0||B>=s2||s1>=N Xd f=w&16?p5(s,A,s2):p5(s,B,s1);ll qt=(Z2[s1]Q5[B])*(Yj[s2]Ji[A])-(Yj[s1]Ji[B])*(Z2[s2]Q5[A])I q=f-qt*j2;if(q>qj)qj=q,a=A,b=B,c=s2,d=s1,Uc=qt G!a)Kz;m.j=c;T jx=Vg Z x=Qz,y=Q[j-1],v=Ko,w=Q[j]Hq(y,w),t=sr(x,w)Hr;};jx(a,c);jx(b,d);Yf}Xu p6[4096];Xj f8,f9;W7 fan(Vq&r,Qy,Xz ru,Y&zz){Zo a=U0,b=U0 R u=Uz Zo(M(a))*N)Ua X S(a>>Kj(a Ws Xp)*na)Ws];Xl!(a&3)&&x0)u=ye[((a Ws Xp)*x0)Ws]R i=Ux+1,e=p4[u][a>>35&31],v=e Xp;if(S(a>>46&7)<f6 Kq){v=X9[(a>>56)*Xw>>8 U7 e=v V8 j=X6 X i==j||i-1==j)W D za=e Ws&&(a>>40&3)?D(e X1:D(a>>42&1)X za?Ud(v,i-(i>j))>8:Ud(u,j-(i<=j))>8)J5 x=i==N?N:Ko,y=!j?N:Q[j-1];ll q=Z2[j]Q5[i],p=Yj[j]Ji[i]I hv=q4*qg*p,h5=q4*qg*q;S vh=S(a>>43&7)<f7?(za?zn[v]:zr[u]):1+Uz(a>>50)*f9)>>14)R mn=i<j?(za?j+1:0):j+1,mx=i<j?(za?N:i-1):i-Hb(mn>mx)W Wr=za?U mx,j+vh):L mn,i-vh);M l=qd[Vw,h=Vk[u]+Vk[y];Xv zl=W3;Y th=1/zy,qj=K9 bc=-1;U6<f8;t Kn w=k+(za?t:-t)X w>mx||w<mn)w=za?mn+t-1:mx-t+Hb(w<mn||w>mx)Y1 S o=w?Q[w-Jp,d=w<N?Q[w]:N;M ge=l+qd[y][d]+qd[o][x],pz=h+Vk[o]R dg=S(ge&Yt-S(pz&Yt,dr=S(ge We-S(pz We I xu=p6[b&K2]*th;Y z=ru+dg*zl-dr*2e-6-(Z2[w]Q5 Qt*hv+(Yj[w]Ji Qt*h5+xu;if(z>qj){qj=z;zz=xu;bc=w;Wc=dg;Wd=dr;Y1}b>>=12 G bc<0)W k=bc;Vc=U{i,j,k});X4=L{i,j,k})-1;Vz=i+j+k-Vc-X4-1;Uc=(Z2[k]Q5 Qt*p-(Yj[k]Ji Qt*q;Yf}Xj wl,yg;Wk lift(Yd,qb&w,Y xu,X8,RNG&r Z Yv=Ul;D q0=b-a<c-b;if(U b-a,c-b)>4||c-a<3)W Zo t8[8]={}W8&jy=q0?vy:v9;T jx=Yp v W2*p=&jy[v8*v]V z=0;z<v8;z++)t8[z]|=p[z];}R l=q0?b:a,h=q0?c:b;Yi=q0?a:b;k<(q0?b:c)Uk jx(Xg)R p P,t P,n=0,f=0;D bd=yg&&Xf(16)<yg;S kl=-1;J d=0;d<h-l;d Kn k=q0?l+d:h-d-1,x=Xg;D be=t8[x>>6]>>(x&63)&1 X!be&&bd&&k==kl){be=W9 jx(x)G be F n>=wl)W t[n++]=x;if(bd&&((q0?zn[x]:zr[x])>1))kl=k+(q0?1:-1)Ut p[a+f++]=x G!n||!f)W if(q0){J1(Q9+a,Q9+b,p+a+f);J1(t,t+n,p+c-n)Ut{Jg(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);J1(Q9+b,Q9+c,p+a+n)V8 dg=0,de=0,zj=-Jw,u=Xn(a-1),v=u;ll po=Z2[a],dc Ja i=a;i<=c;i Kn x=i==c?Xn(c):p[i],y=Xn(i);M j=sr(u,x),k=sr(v,y);dg+=S(j&Xs-S(k&Xs;de+=S(j X1-S(k X1;u=x;v=y;if(i==c)Y1 S d=Ud(x,i)X d>8)W zj+=d*w.zv[x];dc+=(po-Z2[Yl[x]])*j5[x];po+=hz[x]G Um+dc>B||dg*Vm-de*2e-6-qg*dc*q4+xu<=qa*zj)W J1(p+a,p+c,Q9+a);s.zq(a,c-1);Um+=dc;s.Gi+=dg;s.Ei+=de;s.pn();w.kk(Va,zj);Yf}Xu ux[65536],ct,uy;Xj rw,cu;Wk bg(Vq&r,Qy,Xz qa,Y&zz Z a=(x0&&Xf(4)Qq)?(Yl[Qu]+1)%N:Xf(N)R
x8=U N-a,Xf(16)<cu?zn[Ha]]:1+Xf(rw))R b=a+x8,Vf[b-1],ne=0,nf=N-x8;J i=a;i<b;i++V2=Ko;ne=L ne,Wm-i+a);nf=U nf,Un-i+a)V v:z8[u]Jt X6<a)ne=L ne,X6+1)V U5)if(X6>=b)nf=U nf,X6-x8)G ne>nf)J5 l=Xn(a-1),h=Xn(b)W8 q9=Vg){M z=sr(i,j)Uy S(z&Xs*W3-S(z X1*2.e-6;}I ka=Kc*(Vs),cv=Kc*(Vn)I c0=q9(l,x)+q9(y,h)-q9(l,h)-ka*Z2[a]+cv*Yj[a];Zl zs=U0 Xp;Y hw=ct/zy,ss=K9 qy=-1;Y qj=c0+hw*uy*ux[U0 Xp]-U 2.e-3,qa*8);Yi=ne;k<=nf+x8;k++F(k>=a&&k<=b)||(k<a?k:k-x8)<ne||(k<a?k:k-x8)>nf Xd i=Xn(k-1),j=Xn(k)I z=q9(i,x)+q9(y,j)-q9(i,j)-ka*Z2[k]+cv*Yj[k]I nx=ux[(zs+k)Xp]*hw;if(z+nx>qj)qj=z+nx,qy=k,ss=nx G qy<0)W Vc=U a,qy);X4=L b,qy)-1;Vz=qy<a?a:b;xg(X0;zz=L 0.,ss);Yf}Xj gw,mk P[12],nr P;Y3 z4(){Xy Z n=Qf ji[12]V Z3{if(qs[Vw<-1e6 Vt x=qs[Vw-ka*v0[u]R t=U 11,n)X n==12&&x<=ji[11])C Ys t&&x>ji Kt)ji[t]=ji Kt,mk[v][t]=mk[v]Kt,t--;ji[t]=x;mk[v][t]=u;n=U 12,n+1);}nr[v]=n;}}Xj p7;Xu km,xd,p8;Xu td,bh,bj,xl;O array<ll,3>bk[24];Xj zf;Xj gx,p9;Xu te;Xj nq Q4;Xj cw,bl;Ub hw,class h8>AL Y0 Zx swing(hw*A,S x,S y,S Vi,S Y7){hw t[528];Yw n=x+y,s0=32/Wa(hw)W8 zz=[](hw*to,E hw*z3,S n,hw jx)AL{S i=0;h8 v Zj;i+s0<=n;i+=s0){Yr&v,z3+i,32);v+=jx;Yr to+i,&v,32)G i<n F n>=s0){Yr&v,z3+n-s0,32);v+=jx;Yr to+n-s0,&v,32)Ut for(;i<n;i++)to[i]=z3[i]+jx;}};zz(t,A,n,0);zz(A,t+x,y,Vi);zz(A+y,t,x,Y7)Yz Zx wm(Hj Qy,S zd F w.xq){xa(X0;H;}E Yu=Vc,x=Vz-a,y=Ul-Vz,n=x+y,e=a+n,q=U x,y)R*p=Uo X q<=4){O Q6 id=Uh,7};O E VS is=Uh,7}Jv up=x<=y;Yw l=n-q,z3=up?q:-q,Vi=up?0:q,e0=a+(up?l:0),take=up?a:Vz;Yw dO=up?S(Z2[a]Q5[Vz]):S(Z2[e]Q5[Vz]),dP=up?S(Yj[a]Ji[Vz]):S(Yj[e]Ji[Vz])R t9[4];Yb<q Uk t9[k]=p[take+k]R*E TO=(S*)Z2+1,*E TP=(S*)Yj+1;T vv=Yp o)AL{Yw k=a+Vi+o;Q6 in=id<l-o;E VS is2=is<Xi(l-o)W8 bm=Yp*A,S jx)AL{VI v,w;Yr&v,A+k+z3,32);Yr&w,A+k,32);v=in?v+jx:w;Yr A+k,&v,32);}W8 gy=[&](Y5*A,S jx)AL{VS v,w;Yr&v,A+k+z3,16);Yr&w,A+k,16);v=is2?v+Xi(jx):w;Yr A+k,&v,16)Uy v;};bm(p,0);bm(TO,dO);bm(TP,dP);gy(w.nj,z3);gy(w.nk,-z3);gy(w.qs,0);}X up)J o=0;o<l;o+=8)vv(o);Yh J o=(l-1)&~7;o>=0;o-=8)vv(o)R uo=TO[e0-1],up2=TP[e0-1];Yb<q Uk{Yw v=t9[k],z=e0+k;E T&f=m1[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.nj[z]=f.e-z;w.nk[z]=z-f.l;w.qs[z]=w.zv[v];}V5<e Uk Yl[U2]=k Ut{S*z=p+a,t P X x<y){Yr t,z,Yx*x)Qb(z,z+x,Yx*y);Yr z+y,t,Yx*x)Ut{Yr t,z+x,Yx*y)Qb(z+y,z,Yx*x);Yr z,t,Yx*y);}ll o=Z2[a],r=Yj[a];V5<e;k++Wb=U2;T&z=m1[v];X6=k;Z2[Vv=o+=z.o;Yj[Vv=r+=z.p;w.nj[k]=z.e-k;w.nk[k]=k-z.l;w.qs[k]=w.zv[v];}}S cq=Hc;Hc+=zd;if(cq||Hc Z zb=cq?Jn[a]:0;V5<e;k+=8){VS u,v,c;Yr&u,w.nj+k,16);Yr&v,w.nk+k,16);Yr&c,w.qs+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Q3(u,VI);Yr w.s1+k,&d,32);}V5<e Uk Jn[Vv=zb+=w.s1[k]X Hc F!cq)fill(Jn+1,Jn+a+1,0)X!cq)fill(Jn+e+1,Jn+N+1,zb);Xl zd)Yi=e+1;k<=N Uk Jn[k]+=zd;}Y9 Vc)s.mc(Vc-1);s.mc(Vc+y-1);s.mc(X4)Wp;}Zt uz{S z5 P[16],j7=0;D jm=Zn Zx jf(){W6 Vo(z5[u],16,-1)V Z3 U6<Xw;t++Wb=X9[t]X v>=0)z5[v][t]=u;}}Zt gz{S i,j,k;}R rx(Ye,S g,gz*vw,S e4 F!jm||Xw<4)H 0;Yw u=Q[g-1],v=Q[g]R m=0,l=0,r=0,pz[4],yy[4],t=j7;T g0=Vg,Wr F i<j?(k<i||k>j):(k>j&&k<i))vw[m++]={i,j,k};}X++j7>=Xw)j7=0;T jx=Vg,S t Z a=Qz,b=Q[j]R h=i-1,k=j+1;h=K5,i-zr[a]),k=U N,j+zn[b]);g0(i,j,k);g0(i,j,h);};Xa nt=2;J z=0;z<Xw;z++){t=(t+1==Xw?0:t+1)R a=z5[v][t],b=X9[t]X a==u||b==v Xd i=a==-1?-1:Yl[a]+1,j=b==-1?-1:Yl[b]X i==-1&&j==-1)C D p=l<nt&&a!=-1&&i!=g+1,q=r<nt&&b!=-1&&j+1!=g;J x=0;x<l;x++Jt pz[x]==a)p=Zn J x=0;x<r;x++Jt yy[x]==b)q=false X(p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)g0(g,j,i)X p)
{pz[l++]=a;jx(i,g,t)G q){yy[r++]=b;jx(g,j,t)G l>=nt&&r>=nt)Y1}H m;}}xe;Zt Tide{S at=2048,ry[32768]R jf(ll c,ll g,ll e)E{Zo t=c*Jr+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;H t>>49;}D bn(Yc,Y kz V4 at-ry[jf(Um+Uc,s.Gi+Wc,s.Ei+Wd)]<=32 Qr jq(Ye){ry[jf(Um,s.Gi,s.Ei)]=++at;}}un;Xj ua[24][3],u0[24][3];Zt Relief{Y zm=0,ml=0,zu,jr,k2,ki=0,rr[506],bb[506];V7 rf[506],bf[506];Zx jc(){zm=0 Qr kk(Ye,Y q5){zu=Vm;jr=Xo I j6 P;Vp(v0,N,rr);Vp(vf,N,bb);rr[N]=bb[N]=-1e9;Wt-1;Kd,v=Q[Vv;Zl e=Vk[u];j6[k]=v0[u]+vf[v]-Hh*zu+(e Xm V8 x=W1-L 1,N/32);V9(j6,j6+x,j6+W1)I h=j6[x]+.035*jr X!ki)ki=h;Yh ki+=.22*(h-ki);ml=L.03*jr,ki);zm=.855;zm*=Xt.958-q5,0.,.16)*6.25;k2=.70*jr;J u=0;u<=N;u++)rf[u]=V7(rr[u]-ml),bf[u]=V7(bb[u]);}Zz V7 e5(S u,S v,M e)E{Y z=rr[u]+bb[v]-Hh*zu+(e Xm;H V7(zm*Xt z-ml,0.,k2));}Zz Y tf(S x,S y,S z,S A,S B,S s2,M e,M f,M g,M h,M i,M j V4 e5(x,B,e)+e5(y,s2,f)+e5(z,A,g)-e5(x,A,h)-e5(y,B,i)-e5(z,s2,j);}Zz Y jx(Yc)E{if(!zm||V3)H 0.;Yg=X4;S x=a?Ha-Jp,y=Q[b-1],z=Ka],A=Ha],B=Q[b],s2=c+1<N?Ka+Jp;H tf(x,y,z,A,B,s2,qd[x][B],qd[y][s2],qd[z][A],Vk[x],Vk[y],Vk[z]Hg z6;Zt cx{Zt Way{Xi a,b;S nu;Jk Ring{Way t5[2];};Ring mem Q4;Zt tg{Xi i,j,x,y;};tg jq(Yc,S g Z l=Vc,c=Vz,h=Ul;S q7=g==l?h:g==c?l:c,u1=g==l?c:g==c?h:l;Yu=Q[g-1],b=Q[g],x=Xn(q7-1),y=Xn(u1)Uy{(Xi)a,(Xi)b,(Xi)x,(Xi)y}Qr ti(tg u F xy)V1(u.i,u.j),V1(u.x,u.y)W8&h=mem[u.i][u.j]R n=2;Wr=0;Ys k<n-1&&(h.t5[k].a!=u.x||h.t5[k].b!=u.y))k++Zj;k;k--)h.t5[k]=h.t5[k-1];h.t5[0]={u.x,u.y,un.at}V8 nw(Ye,S g,uz::gz*e4,S tc Z a=Q[g-1],b=Q[g]W8&h=xy?mem[b][a]:mem[a][b]R n=2;Jh=0;v<n;v++W2 q=h.t5[v]X!q.nu)Y1 S x=q.a,y=q.b;if(xy)V1(x,y)R i=x<0?0:Yl[x]+1,j=y<0?N:Yl[y]X i==g||j==g)C T jx=Yp p,S q,Wr F p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)H;if(p<q?(p<k&&k<q):(k<=q||k>=p))H;if(k==q||k==p)H;e4[tc++]={p,q,k};}X j<N)jx(g,j,i);Xl i>0)jx(i,g,j)J8 tc;}}vq;Zt Memo{Zt Cell{Zl xo;S nu;V7 k3;}rz[65536];Zl fa(Yc){Zl x=Q[Vc]*509+Q[Vz],y=Q[X4]*509+Q[Vz-1];Zl z=(Xn(Vc-1)+1)*509+Xn(Ul)+1;H x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}r3;Xj kn;Wk v4;O Xa r4=5;Wk xf(Hj Qy,Y k3,X8,S zx F zx==zf)v4=false,kn=8;Zl jf=r3.fa(X0;T&bo=r3.rz[jf Ws];V7 g1=k3;if(bo.nu&&bo.xo==jf&&un.at-bo.nu<1024&&k3<=bo.k3+.024*xl)J5 pz=Jw;bk[zx]={Um,s.Gi,s.Ei}W8 no=[]Vy{W}R v=w.zj(Va,pz,no)X v==w.qz)W wm(s,w,m,v);k3-=v*qa;S g2[3]={Vc,Vc+Ul-Vz,Ul}R g=-1;Y w2=1e5;T tj=Yp k F k<=0||k>=N)H;S x=Q[k-1],y=Xg;M e=Vk[x]I z=Hh*Vm-.002*((e We*.001)-v0[x]-vf[y]X z<w2)g=k,w2=z;}V t=0;t<3;t Kn k=g2[t];tj(k);ua[zx][t]=Xn(k-1);u0[zx][t]=Xn(k);}Yi=zx+1;k<=zf Uk Yn<3;j Kn x=ua[k][j]X x>=0&&Xn(Yl[x]+1)==u0[k][j])tj(Yl[x]+1)G g>0 V2=Q[g-1],v=Q[g]R k2=U Kr,bl)R n=U gw,nr[v])I qj=zx?-xd:0.,mo=Qf k4=zx?-xd-bh*xl:0.;Y tk=zx?bj*xl:0.;qx wn,ub;S r5=N,r6=N Jv yh=zx&&!v4;Y Y7=qj,vj=0.;S x4=k2+n;S bp=x4?cw:0;uz::gz jz[64]R tc=xe.rx(s,g,jz,r4);tc=vq.nw(s,g,jz,tc)Ks)Xj ci[136],cj[136],ck[136]R ns=0;Yw*hv=Uo,*h5=Yl.data();E Z32*TO=Z2,*TP=Yj;J t=tc;t--;W2&o=jz[t]X o.i==o.j||o.i==o.j+1)C ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k G bp Z pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]V z0=0;z0<x4;z0 Kn z=k2==n?(z0>>1)+((z0&1)?k2:0):z0,i=g,j=g;if(z<k2)j=h5[yb[u*24+z]Xp];Yh i=h5[mk[v][z-k2]]+1 Jv in=i>j;E Yu=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*Uz i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}J t=0,z=0,vh=1;t<bp;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj
[z];ck[ns]=L l0[z],k0[z]-vh);ck[ns+1]=U h1[z],k1[z]+vh);ns+=use[z]X++z==x4)z=0,++vh;}}J t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Q6 s3=Jm{}+524287;E V7 sf=Vm,cf=Kc,pf=qa,sc=.72*xl,sl=z6.zu,li=z6.k2,st=z6.zm,rm=k3;Yw*lk=(Yw*)Vk,*jn=(Yw*)qd;T ny=[](VI x)AL{H Q3(x,VF);}W8 bq=[Kk,q-(q>0?Jm{}+1:Jm{}))Uy q==0?Jm{}+N:x;}W8 mp=[Kk,q+(q==N))Uy q==N?Jm{}+N:x;}W8 fb=[&](VI x,VI y,VI e)AL{VF z=(VF)q1(z6.rf,x)+(VF)q1(z6.bf,y)-ny(e&s3)*sl+ny(Jm((VU)e We)*2e-6f;z=z>0?z:(VF){}Uy z<li?z:(VF){}+li;}Ks)O V7 tl[136];O Zl char jl[17];{E V7 w2=V7(k4)-1e-6f;U6<ns;t+=8){Q6 h7=*(VI*)(ci+t),hu=*(VI*)(cj+t),hx=*(VI*)(ck+t),lo2=h7<hu?h7:hu,hi2=h7+hu-lo2,ht=lo2<hx?lo2:hx,s1=hi2>hx?hi2:hx,s2=h7+hu+hx-ht-s1;VI ok=(hx!=lo2)&(hx!=hi2)&~((ht==Vc)&(s1==Ul)&(s2==g2[1])W5!w.xq)ok&=(nz(w.nk,ht)+s1-s2<=8)&(nz(w.nj,s2)+s2-ht<=8);Q6 x1=bq(h7),y1=mp(h7),x2=bq(hu),y2=mp(hu),x3=bq(hx),y3=mp(hx);Q6 f1=q1(jn,x1*505+y2),f2=q1(jn,x2*505+y3),f3=q1(jn,x3*505+y1);Q6 l1=q1(lk,x1),l2=q1(lk,x2),l3=q1(lk,x3);E VU A=(VU)(f1+f2+f3),h4=(VU)(l1+l2+l3);Q6 po=q1(TO,h7),pp=q1(TP,h7);VF vz=rm+ny(Jm(A&(VU)s3)-Jm(h4&(VU)s3))*sf-ny(Jm(A We-Jm(h4 We)*2e-6f-(ny(q1(TO,hx)-po)*ny(q1(TP,hu)-pp)-ny(q1(TP,hx)-pp)*ny(q1(TO,hu)-po))*cf;if(Hc)vz+=pf*ny(q1(Jn,s1)-q1(Jn,ht)W5 st){ok&=vz+sc>w2;vz+=st*(fb(x1,y2,f1)+fb(x2,y3,f2)+fb(x3,y1,f3)-fb(x1,y1,l1)-fb(x2,y2,l2)-fb(x3,y3,l3));}*(VF*)(tl+t)=vz;jl[t>>3]=lanes(ok&(vz>w2)Hg U6<ns;t+=8){for(Zl f=jl[t>>3];f;f&=f-1 F tl[t+Xq(f)]<=V7(k4)-1e-6f)C Yw q=t+Xq(f),i=ci[q],j=cj[q],k=ck[q],a=U i,j),b=L i,j),ht=U a,k),s1=L b,k),s2=a+b+k-ht-s1;Yw xi=i?hv[i-Jp,yi=i<N?hv[i]:N,xj=j?hv[j-Jp,yj=hv[j],xk=k?hv[k-Jp,yk=k<N?hv[k]:N;E ll po=TO[i],pp=TP[i];qx h;h.a=ht;h.b=s2;h.c=s1-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);M e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,h4=Vk[xi]+Vk[xj]+Vk[xk];h.u9=S(A&Yt-S(h4&Yt;h.ya=S(A We-S(h4 We I vz=k3+h.u9*Vm-.000002*h.ya-h.dC*Kc;S d=w.q7(h)I cy=J9(z6.zm F vz+qa*d+.72*xl<=k4)C vz+=cy=z6.tf(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vk[xi],Vk[xj],Vk[xk])G vz+qa*d<=k4 Xd p=w.zj(s,h,d,Yp z Js vz<=qa*z+k4;}W5 p==w.qz||vz<=qa*p+k4 Vt vr=k3+je(s,h,1,qg)+cy;Y kz=vr-qa*p;if(kz<=k4)C array<ll,3>xo{Um+h.dC,s.Gi+h.u9,s.Ei+h.ya}R ix=zx;Ys ix<=zf&&bk[ix]!=xo)ix++X ix<=zf Qs kz>0 F un.bn(s,h,kz)||!qm(s,h))C T cz=vq.jq(s,h,g)X zx&&kn){--kn;if(xf(s,w,h,p*qa,Wz(cz);Yf}}vq.ti(cz);wm(s,w,h,p);Yf}{T g3=Yp x,S y,M e F x==N||y==N)H 0.;Y q=Wx Uy q-Hh*Vm+.002*((e We*.001);}I e4=L{g3(xi,yj,e1),g3(xj,yk,e2),g3(xk,yi,e3)});kz+=U tk,td*e4)X kz<=(yh?Y7:qj)Xd x=hv[ht],y=hv[s1-1]X gx-nq[x][y]<p9)kz-=te*xl;if(kz<=(yh?Y7:qj)||!qm(s,h)Qs kz>qj F yh)ub=wn,Y7=qj,vj=mo;qj=kz;wn=h;mo=vr;r5=x;r6=y;}Xl h.a!=wn.a||h.b!=wn.b||h.c!=wn.c){ub=h;Y7=kz;vj=vr;}k4=L k4,(yh?Y7:qj)-tk);}}Y9 wn.b){cx::tg t5=vq.jq(s,wn,g)X xf(s,w,wn,mo,Wz(t5);Yf}nq[r5][r6]=gx;if(ub.b&&!v4){v4=W9 cx::tg t5=vq.jq(s,ub,g)X xf(s,w,ub,vj,Wz(t5);Yf}}}}qx n5;n5.a=Vc;n5.c=X4;n5.b=g2[1];n5.dC=-Uc;n5.u9=-Wc;n5.ya=-Wd;wm(s,w,n5,-v);bo={jf,un.at,g1};W}Zt br{S pk=0,n P,zg P;Zx kk(Ye){++pk;Wt;Kd,v=Xn(k+1)X n[u]&&zg[u]==v)n[u]++;Yh n[u]=1,zg[u]=v;}}Y zm Yq V4 n[a]&&zg[a]==b?Kp Y(n[a])/L pk,1)):0.;}}xr;Zt tn{using fg=Zo;O Xa s3=3841,h3=8192,hx=12288,hu=4096;Zt Arc{Xi v,kl;Jk c2{S bt,ql;Y tl;Jk Set{fg xo;S bv;ll xv;fg sig;Jk Map{Set jg[s3+1]R qk=K9 jy[h3]={};Y5 Vi[4][hu],ql[4][s3+1];Zx jc(){qk=0;memset(jy,0,Wa(jy));memset(Vi,0,Wa Vi)V8 j7(fg x){Zl g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Ys jy[g]&&jg[jy[g]].xo!=x)g=(g+1)&(h3-1)Uy g V8 jx(fg x,fg sig=0 Z&i=jy[j7(x)]
X!i){i=++qk;jg[i]={x,-1,0,sig}V Qj<4;b++W2&w=Vi[b][(sig>>(b*12))&(hu-1)];ql[b][i]=w;w=i;}}H i;}}bw[2];c2 r7[2][hx];Arc bx P[hx];Y5 p[s3]P;fg xo[512],kg[s3],tag P,vs[s3]R n=K9 J2=3840;Y zb=0.283,ql=zb;tn(){RNG r(93979)V z=0;z<512;z++){xo[z]=(U0&~511ull)|z;if(z<505)tag[z]=U0&~(fg(hu-1)<<((z&3)*12)Hg Zx gr(Ye,Y q5 F q5<ql||n>=J2||n>=s3-1)H;Vp(Uo,N,p[n++]);ql+=(.985-zb)/J2 Qr tp(Zw,Y vi,S xw=0,Y qg=1.){Vp(Uo,N,p[n])R r=n+1-xw;Vo(kg,r,0);Vo(vs,r,0);Map*x=bw,*y=bw+1;c2*u=r7[0],*v=r7[1];x->jc();x->jg[x->jx(0)].bv=0;u[0]={N,-1,0}I zu=W3;Y qj=V6;S end=-1,n6=-1;Y zz=0;T w=Jb){M h=qd[a][b]Uy(h&Yt*zu-(h Xm;}R by[s3];Wt;K8 y->jc();Yn<r;j++Wb=p[j+xw][k];kg[j]^=xo[v];vs[j]^=tag[v];by[j]=y->jx(kg[j],vs[j])V8 q=K9 cr=Xg,kb=k?Q[k-Jp;zz+=w(kb,cr)Q5[k]*j5[cr]*q4*qg;J h=1;h<=x->qk;h++){Set&z3=x->jg[h]X z3.bv<0)C J Qj<4;b++)J t=y->Vi[b][(z3.sig>>(12*b))&(hu-1)];t;t=y->ql[b][t]){fg zd=z3.xo^y->jg[t].xo;S z=zd&511 X(z&3)!=b||z>=N||zd!=xo[z]||lo[z]>k||hi[z]<k Vt vr=-1e30;S arg Ja i=z3.bv;i>=0;i=u[i].ql Uj f=u[i].tl+w(u[i].bt,z)X f>vr)vr=f,arg=i;}vr-=z3.xv*j5[z]*q4*qg;Set&to=y->jg[t];to.xv=z3.xv+hz[z]X q>=hx)C bx[k][q]={(Xi)z,(Xi)arg};v[q]={z,to.bv,vr};to.bv=q;if(t==by[r-1]Z zg=k+1<N?Q[Vv:N;Y f=vr-zz+w(z,zg)-w(cr,zg)X f>qj)qj=f,end=k,n6=q;}++q;}Y9!q)Y1 V1(Wn;V1(x,y)G end<0)H;T yl=Q;Yi=end;k>=0;k--W2 a=bx[k][n6];n6=a.kl;yl[k]=a.v G q2(yl)&&w6(yl)>s.h6()+V6 F zw(yl)<=B)s.jc(yl),Vu Xl qg<2.5 Km<vi)tp(s,vi,xw,qg==1.?1.5:2.5 Hg};O tn wo;Zt Flow{Zo tq P[8]={};Y5 kl P={},p3 P={}R tr=Qf wm=1.,nov=1.,wp=1.,wq=-1.;Zx ym(Ye,Y qu Z dif=0,jx=0,r8=0;Wt;Kd,v=k==W1?N:Q[Vv;Zo&jy=tq[u][v/64],h=Ui(v&63);dif+=v!=kl[u];jx+=!(jy&h);jy|=h;r8+=U 12,abs(p3[u]-k));p3[u]=k;kl[u]=v G++tr==1)H;Y z=dif+.03*N;wm+=.2*Qx(dif)/N-wm);nov+=.2*(jx/z-nov)I bz=Xt r8/(9.*z)-(1.23-.46*qu),-.55,.55);wp=exp(0.5625*bz)I g4=nov;if(wq<0&&qu<km&&qu>=.18&&g4<0.07){wq=qu;km=qu;}}}vu;Zt b3{S mq=1,g5=12,r9=5;S ha=2048,wf=5;Y b4=.35,zb=.28;Zt b5{ll qt;Y xo;S ch,kz,hb,zd;Jk List{b5 a[16]R n,g6;Zx e0(b5 q Z j=n++;Ys j&&a[j-1].xo<q.xo)a[j]=a[j-1],--j;a[j]=q;}Jk n7{qx m;S mid=0,zd=Qf q9=0,xo=0;};Xu g7(Y amp,Zl wd,S u,Uf amp*ux[((wd^Zl(u*509+v))*0x9e3779b9u)Ws];}D g8(Ye,E qb&w,S h,X8,Y xu,Y n8,Zl wd,n7&yl){List zh[41],q0[41]R ts[2]={};Xv zu=W3 Jv c3=vc+s.hy>=1.;Yw f=Q[h-1],t=Q[h];Zl ki=qd[f][t]V za=0;za<2;za Kn n=za?N-h:h;T g9=za?q0:zh;J kd=0;kd<=U n-1,g5);kd Kn i=za?h+kd:h-kd;S u=za?Ko:Qz X Ud(u,h-1+za)>8||(!kd&&mq==2))C T&q=g9[ts[za]];q.n=0;q.g6=u X!kd)q.e0({0,0,h,0,0,0});Yh J x8=1;x8<=U n-kd,r9);x8 Kn c=za?i+x8:i-x8;qx m;Vc=za?h:c;Vz=i;X4=(za?c:h)-1 X!qm(X0)Y1 S zd=w.zj(Va,Jw,[]Vy{W}W5 zd==w.qz Xd p=c?Ka-Jp,d=c<N?Ka]:N;Zl pz=qd[p][d]+qd[Qz][Ko];Zl jp=za?qd[p][t]+qd[Qz][d]:qd[p][Ko]+qd[f][d]R g=S(jp&Yt-S(pz&Yt,r=S(jp We-S(pz We;ll c4=(Z2[Ul]Q5 Qt*(Yj[i]Ji[Vc])-(Yj[Ul]Ji Qt*(Z2[i]Q5[Vc]);q.e0({c4,g*zu-r*.000002-c4*Kc-zd*qa,c,g,r,zd})G q.n)++ts[za];}}Yy<ts[0];a++)J Qj<ts[1];b++W2&x=zh[a]W8&y=q0[b]R u=x.g6,v=y.g6 X(u==f&&v==t)||(mq==3&&u!=f&&v!=t))C Zl e=qd[Vw R g=S Hh-S(ki&Yt,r=S(e We-S(ki We I vk=g*zu-r*.000002+xu;Y wr=g7(n8,wd,Wn I uc=Qw;Z7<x.n;i++W2&l=x.a[i]X c3&&l.xo+y.a[0].xo<uc)Y1 Yn<y.n;j++W2&z=y.a[j]X c3&&l.xo+z.xo<uc)Y1 qx m;Vc=l.ch;X4=z.ch-1;Vz=Ux+1;m.j=X6;Wc=g+l.kz+z.kz;Wd=r+l.hb+z.hb;Uc=l.qt+z.qt;S zd=l.zd+z.zd;Y d=W4,qg)-qa*zd;if(d+xu<=0 Vt q6=d+xu+wr;if(q6>yl.xo)yl={m,h,zd,d,q6},uc=Qw;}}}H yl.mid!=0;}Y3 tt(Hj
n7&yl W2&m=yl.m;S h=yl.mid;T b=Q9 X Vz<h)rotate(b+Vc,b+Vz,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ul);Hi)Wp;w.kk(Va,yl.zd);}D hc(Ur Z h=1+Xf(W1)X x0&&Xf(8)<wf)h=U W1,Yl[Qu]+1);n7 a;Zl wd=U0 X!g8(s,w,h,Uu,p6[wd&K2]/zy,b4/zy,wd,a))W tt(s,w,a)X!Hc)Vu Yf}};Y3 ke(Ye){Yy<N;++a){m9[a]=-1e9;J c:ze[a])m9[a]=L m9[a],sv(a,c)*Xr Vr(a,c)-pr*vf[c]Hg Y3 ea(Zw,qb&w,Zl qe){xy=!xy;V1(hz,j5);V1(z8,x9);V1(v9,vy);Jg(y4.Z1,y4.Us);Xx Z l=lo[i];lo[i]=W1-hi[i];hi[i]=W1-l;m1[i]={S(hz Qt,Jf};V1(v0[i],vf Qt;xc[i]=0;Yn<i;j++){V1(SR[i*N+j],SR[j*N+i]);V1(kc[Ug,kc[j]Qt;V1(cn[Ug,cn[j]Qt;V1(qs[Ug,qs[j]Qt;V1(nq[Ug,nq[j]Qt;}}U6<Xw;t Kn a P;Vo(a,N,-1)V Z3{S v=X9[t]X v>=0)a[v]=u;}W6 X9[t]=a[u];}qi.uv()W8 hd=[&](qc&x){Jg(x.p.Z1,x.p.Us);x.Up;};V1(zn,zr)X xr.pk){br ft{};ft.pk=xr.pk;Vo(ft.zg,N,-1)Vh a Kn b=xr.zg[a]X b>=0)ft.zg[b]=a,ft.n[b]=xr.n[a];}xr=ft G vu.tr Z pz P;Vo(pz,N,N)Vh a++){pz[vu.kl[a]]=a;vu.p3[a]=W1-vu.p3[a];}Vp(pz,N,vu.kl)Vh a++){vu.tq[a][N/64]&=~(Ui(N%64))V Qj<a;b++W2&x=vu.tq[a][b/64]W8&y=vu.tq[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Ui(b%64),y^=Ui(a%64 Hg}hd(s);hd(xp);w.jc(s);Wt Uk Jn[Vv=Jn[k]+w.s1[k];Z7<Hd;i++)Jg(wo.p[i],wo.p[i]+N)R c5 P,c6 P;W6{Yu=Wm,b=Un V v:z8[u])a=L a,X6+1)V U5)b=U b,X6-1);c5[u]=a;c6[u]=b;}Xv tf=.47,dis=.65,qt=.72;W6 Xy)if(qs[Vw>-100. Z i=Ux,j=X6;T tu=Yp a,Wr,S d Z qy=k-(d<k)I mg=Y((Z2[k]Q5[d])*j5[a]-(Yj[k]Ji[d])*hz[a])*q4;S vh=K5,L c5[a]-qy,qy-c6[a]))Uy qt*Xt mg,-.4*xl,2.*xl)+dis*xl*Kp.24*vh);}I ro=U tu(u,j,i),tu(v,Ju,j));qs[Vw=sv(Wn*Xr-Jl(Wn-.075*cn[Vw-tf*(ro+xl*.55*abs(i-j)/N);}kw(Ht);s.Up;xp.Up;ke(s);pt(s);}O Xa u2=32,tv=5;O constexpr Y fc=.29,b6=1.3;Wk arch(Ur V2=Xf(N)X x0&&Xf(3)Qq)u=Qu R v=Hn(Xf(3)Qq&&nr[u]){v=u;u=U8,5))]V8 b=Ux+1,c=X6 X b+2>c)J5 l=U b,1+Xf(tv)),q=U N-c,1+Xf(tv)W5 Xf(2))l=zr[u]X Xf(2))q=zn[v]R a=b-l,d=c+q;if(a<0||d>N)J5 ne=L{b+1,Wm-4,Ve-5}),nf=U{c-1,Un+6,X2+5}W5 nf<ne)W ll ht=Vn,h0=Z2[d]Q5[c],hv=Vs,h5=Yj[d]Ji[c]R Vf[d-1],i=a?Ha-Jp,j=d==N?N:Q[d],f=Q[b],t=Ka-1];Zl jx=qd[i][f]+qd[t][j]+qd[Vw;Zl sub=Vk[i]+Vk[u]+Vk[t]+Vk[y]I wh=b6/zy;Y qj=0;b3::n7 yl;J h=ne;h<=nf;h Kn k=Q[h-1],z=Q[h];Zl A=jx+qd[k][x]+qd[y][z],B0=sub+Vk[k];qx m;Jq=b;m.j=c;X4=d-1;Wc=S(A&Yt-S(B0&Yt;Wd=S(A We-S(B0 We;Uc=(Z2[h]Q5[b])*hv-(Yj[h]Ji[b])*ht+(Yj[c]Ji[h])*h0-(Z2[c]Q5[h])*h5;Y vj=p6[U0&K2]*wh;Y eb=Wc*W3-Wd*2.e-6-Uc*Kc+vj;if(eb+qa*Jw<=qj)C qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;T no=[]Vy{W}R zh=w.zj(s,p,w.q7(p),no)X zh==w.qz Xd q0=w.zj(s,p2,w.q7(p2),no)X q0==w.qz Vt zd=W4,qg)+vj-qa*(zh+q0)X zd<=qj||!qm(s,p)||!qm(s,p2))C qj=zd;yl={m,h,zh+q0,zd,zd}G!yl.mid)W b3::tt(s,w,yl)X!Hc)Vu Yf}Zt Drift{Xi lag[32]P;S at=Qf b7=-1;Y ym(Ye,S n,Y n9,S kr,Y ud,Y ka Z u3=0,jf=at++%n;Xx V2=Ko,v=Xn(Ju);u3+=lag[jf][u]!=v;lag[jf][u]=v G at<=n)H 1.;Y u4=(u3+.05*N)/(kr+.05*N)I cr=(N*(1.-exp(-ud*8192*n*.46/N))+.05*N)/(n9+.05*N)I rel=Xt u4/cr,.35,2.5)X b7<0)b7=rel;b7+=.17*(rel-b7)Uy pow(b7,ka);}}b8;Zt Purse{Y c P,p P,he P,bb P;Zx jp(){Vp(v0,N,he);Vp(vf,N,bb);Vp(v0,N,c);Vp(vf,N,p)Qr b9(){Vp(he,N,v0);Vp(bb,N,vf)Qr ec(Ye Uj vv=.05;Y wj=.92;Y hf=.1;J i=1;i<N;i++V2=Qz,v=Ko;Zl q=qd[Vw I ed=(q&Yt*Vm-(q Xm;Y err=ed-c[u]-p[v]I d=vv*Xt err,-xl,xl)I r=.5;c[u]+=r*d+hf*vv*(he[u]-c[u]);p[v]+=(1.-r)*d+hf*vv*(bb[v]-p[v]);}Y y=0;Xx){v0[i]=he[i]+wj*(c[i]-he Qt+y*.5;vf[i]=bb[i]+wj*(p[i]-bb Qt+y*.5;}}}ue;Zt Filter{Y uf=-0.9926;D mr(Yc,Y eb,Y xu,Y q5,Xz ms,D paid,E qb&w,Y qa F eb+xu<ms-1.78*xl)W T j6=K7=qd[x][y
]Kl)/xl;};Yg=Ul;Y d0=j6(a-1,b),d1=j6(b-1,c),d2=j6(c-1,a)I h=L{d0,d1,d2}),g=d0+d1+d2-h-U{d0,d1,d2})I q=(eb+xu)/xl;Y xo=(0.37025)*(1.)+(0.1487)*(q5)+(1.2146)*(1./(zy*xl))+(0.09235)*(Kp xu/xl))+(0.4611)*(U 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xt Uc*Kc/xl,-1.,1.))+(-0.46725)*Qx(q5>=km))W8 t9=K7=Vk[x]Kl)/xl;}I p0=t9(a-1,a),p1=t9(b-1,b),p2=t9(c-1,c);xo+=(1.4348)*(L{p0,p1,p2}));xo-=(0.273175)+.9926;D db=xo>=uf;uf=Xt uf+.0022*(db-(.72*(.45+q5))*paid),-6.,2.)Uy db;}}ca;Zt Circuit{O Xa j8=8;S at P,ug=0,n=0,ua P;qc t8;qb e6;Zx ko(S u F u>=0&&at[u]!=ug)at[u]=ug,ua[n++]=u Qr ee(Vq&r){++ug;n=0;ko(x0&&!(j8&32)?Qu:Xf(N))R x4=U N,j8&1?8:j8&2?55:20)X j8&4 Z l=Xt Yl[ua[0]]-Xf(x4),0,N-x4)V j=l;j<l+x4;j++)ko(Q[j])Uy;}J t=0;n<x4&&t<n;t++V2=ua[t],a=Ux,v=Xn(a+1)X j8&8){ko(v);ko(Xn(a-1));}Yn<3;j++F Kr Z y=yb[24*u+Xf(U 6,Kr))]Xp;ko(Xn(Yl[y]-1))G v>=0&&nr[v])ko(U8,6))])G Xw Z y=X9[Xf(Xw)]X y>=0)ko(Xn(Yl[y]-1)Hg}D kx(Vq&r,Qy V2=ua[Xf(n)],i=Ux+1,j;if(i<N&&nr[Ko]&&Xf(2)Wb=Ko;j=i;i=Yl[U8,7))]]+1 Ut{S v=Hn(Xw&&Xf(6)Qq)v=X9[Xf(Xw)U7 j=X6 G i==j||i==j+1)W D za=Xf(2)R x8=Xf(2)?1:Xf(2)?1+Xf(5):za?zn[Q[j]]:zr[Qz]X i<j){Vc=za?i:K5,i-x8);Vz=za?j:i;X4=(za?U j+x8,N):j)-1 Ut{Vc=j;Vz=za?U i-1,j+x8):L j+1,i-x8);X4=i-1 G Vz==Vc||Vz>X4)W xg(X0;Yf}S gv(Ur,Qa){ee(s,r)R dd=j8&16?256:j8&64?4096:1024;S tw=0,yo=0;t8=s;e6=w;T kc=[&](Js s.h6()-qa*Hc-(qg-1.)*Um*q4;}I top=kc()I pz=xd;Yb<dd;K4 F!(k&255)Km>qh)Y1 Y t=(j8&128?.95:j8&256?2.85:1.78)/zy;t*=L.12,1.-Y(k)/dd);qx m X!kx(s,r,m)Xd q7=Jw I zj=W4,qg)I k3=zj+p6[U0&K2]*t X!(j8&512))k3+=z6.jx(X0 X k3+q7*qa<=-(j8&1024?.6:.28)*xl||!qm(X0 Xd d=w.zj(Va,q7,[]Vy{W}W5 d==w.qz Qs k3>d*qa F un.bn(Va,k3-qa*d))C wm(s,w,m,d)Ut{xd=t*p8;zf=p7 X!xf(s,w,m,k3,Uu,zf))C}++tw;un.jq(s)X!Hc)qn(s)I q=kc(W5 q>top){t8=s;e6=w;yo=tw;top=q;}Y9!(j8&2048)||!tw){s=t8;w=e6 Ut yo=tw;xd=pz;if(yo){un.jq(s)J8!!yo;}}k5;Y3 ef(Zw,X3,Qa,Y b4=Vl,Y mu0=Jz F b4>.5&&N>=50)kj(Wg);ue.jp();z6.jc()I uh=.12;Xv hg=0.11,df=1,dh=0.982,CH=0.059,fade=.058;Yw mq=1,qp=4,wf=6;Xv eg=1.82,fd=.35,pEnd=0.747;np=2;rs=.6;Y qq=1./ph;j2=29000/(qq*100+.002);Vx){xc[i]=0;Yn<N;++j)kc[Ug=S(j2*(qq*sv(i,j)-Jl(i,j)));}j2*=q4;Xv hh=0.874,bc=1.4,rho=.27,ve=.05;Y b7=-1;S eh P;Xx)eh[Ko]=Xn(Ju)R yp=8;Yw hj=256;ct=1.18;uy=1;rw=7;cu=5;if(N>=50)for(Y&d:ux Uj u=(Y8(1048576)+.5)/1048576.;d=-log(-log(u));}td=.82;bh=.34;bj=.7;xl=Xo;p7=12;p8=1.63;cw=30;bl=5;km=.039;Xv ej=0.76,hk=1,cb=1.5;Yw fu=8;te=.30;p9=3;Xv hl=2.52;gw=bl;if(gw&&N>=50)z4()I qu=0;Xv ramp=hl*1.875,c7=.018;Yw hm=7;wl=4;yg=6;f8=4;f9=GAP;Z7<4096;i++)p6[i]=-log((i+.5)/4096.);re=13;yd=4;f6=2;GAP=6;f7=6;rg=1.5;kb=.06;ri=.05 Jv dj=N>=20,q8=b4>0.5;if(q8){Xw=qi.j7=0;Vo(zn,N,1);Vo(zr,N,1);}Y zl=0.001+38.0*U 0.01,Xr)I T0=dj?zl*(q8?0.38:0.135):b4*pw(s,qv,1)I Tend=dj?zl*0.055:T0*1e-4;Y zy=Vl/T0,adj=Jz;long zg=Qf zb=Zq,ek=Vl/L 1e-9,qh-zb);Vu long z2=0,zi=0;qb jh;qc hn;Y vl=-Z8 R ho=0 Zj E T&jy:x9)ho+=S(jy Z0);E Zl qe=N<50?0u:(4*ho<N?6:13);Yw fq=15-mq;if(qe)f5(qe),s.Up;Q.reserve(N+16);D vx=Qg&&Um<=B;if(vx){Vo(jh.zv,N,4);jh.jc(s);jh.xq=W9 W6 if(Wm||Un!=W1)jh.xq=Zn}Y yq=Vl;S z7=0;Xv m7=(Qg)?ky(s):Jz;Y qa=Jz,qg=Vl;T k6=[&](){vx=false X!Wl)H;T p=ja(Q)X q2(p)&&zw(p)<=B)s.jc(p);Yh s=xp;Wl=0;Vu}R yr=0,mid0=0,hp=Qf u5=.625;Y tx=.385;constexpr Y sens=.92,dk=1.1,dl=.28;Xa tau=15;RNG mt(qv.s^0xd6b88aa9476ULL);O b3 cc;RNG dm(qv.s^0xabb195c18ULL)Zj;;zi++F(zi&255)Qq Uj t=Zq;gx=1+p9
+S(zi>>10)Jd*ek;qu=q5;p7=q5<.44?12:12;yp=q5<.42?10:11;f6=3+(q5<.45?-1:1)*Hb(vx&&q5>=tx&&q5<.956&&!(zi&16383)){tx+=.25;uh=q5;ue.b9();ea(s,jh,qe);xe.jf();ue.jp();vl=-1e20;T dn=[](T jy Z kl P;Vo(kl,N,-1);Xx)if(jy[i]>=0)kl[jy[i]]=i;Vp(kl,N,jy);};dn(eh);Yb<U tau,b8.at)Uk dn(b8.lag[k])G vx&&q5>=uh){uh=q5+.052;if(q5>=.12&&q5<.959)z6.kk(s,q5);Yh z6.zm=0. G vx&&k5.j8&&q5>(k5.j8&4096?.58:.12)&&q5<.958&&!(zi&(k5.j8&8192?K2:k5.j8&16384?32767:16383))){z2+=k5.gv(s,jh,mt,zy,Uu,qh)G vx&&q5>=fc&&!(zi&(u2-1)))Yn<L 1,256/u2);j++)z2+=arch(s,jh,qv,zy,Uu)X vx&&cc.mq&&q5>=cc.zb&&q5<.982&&!(zi&(cc.ha-1))&&cc.hc(s,jh,dm,zy,Uu))++z2;if(Qg&&q5>=.08+xr.pk*.15)xr.kk(s)X Qg&&!(zi&16383))vu.ym(s,q5)X Qg F!Hd&&q5>=wo.ql){ue.b9();kj(Xr);kw(Ht);ue.jp();}wo.gr(s,q5)G Qg&&q5>=u5&&q5<.975&&!U4){u5+=.085;qc b=xp;Y f=xt;wo.tp(b,qh,K5,Hd-960)W5 xt>f+V6&&xt-s.h6()+qa*Wl>(qg-1)*(xp.qt-Um)*q4){s=xp;s.Up X vx){Wl=0;jh.jc(s);}}Y9 N>=20&&(zi&16383)Qq F!zi||(zi&Xs==0)ke(s);pt(s)G qe F q5>=.03 F!(zi&K2))ue.ec(s)G Ku)vg(s,qv)X q8&&(zi&K2)Qq Uj f=s.h6()-qa*Wl;if(f>vl){hn=s;vl=f G(zi&(xe.jm?32767:Xs)Qq F xe.jm&&Xw==16 F!(yr%8))qi.j7=12+hp++%4;Xl!(yr%2))qi.j7=6+mid0++%6;Yh qi.j7=yr/2%6;}yr++;qi.gr(hn,vl);xe.jf();vl=-Z8;}Y9(zi&511)Qq V2=Uz zi>>8)%N);fy(s,u);fy(s,(u+1)%N);wk(s,u);wk(s,(u+1)%N);f4(u,qe);f4((u+1)%N,qe)G q8)qg=Vl+fd*m7*L Jz,Vl-q5/pEnd);Xl mu0>Jz)qg=Vl+mu0*L Jz,Vl-1.2*q5)G vx Uj u=q5/dh;if(u>=Vl)k6();Yh{if(zi&&!Wl)++z7;if(zi&&Ku){yq=Xt yq*exp(.10*(CH*.18-z7/32.0)),.04,4.0);z7=0 X!jh.xq&&(zi Xp)Qq)jh.gt(s);}qa=zl*.075*.25*yq*pow(2.0/.075,u*u);}Y9 dj&&zi&&Ku Uj rate=(z2-zg)/8192.0;Y hq=qe&&q8?fade:0.01;Y ud=eg*(qe?1.2:Vl)*(q8?0.019:0.003)*pow(hq,q5*(1+hg*(1-q5))*df)R ys=0;Xx Z&h=eh[Ko],v=Xn(Ju);ys+=h!=v;h=v;}Y n9=N*(1-exp(-bc*ud*8192/N))I u4=ys/(n9+.02)X Qg){u4*=vu.wp;if(q5>=dl)u4*=dk*b8.ym(s,tau,n9,ys,ud,sens)G b7<0)b7=u4;b7+=(u4-b7)*rho;Y vv=Xt-ve*log(.025+hh*b7+(1-hh)*rate/(ud+1e-6)),-.06,.06);adj=Xt adj+vv,-1.8,Vl);zg=z2;}zy=Vl/(T0*pow(Tend/T0,q5)*exp(adj));}xd=p8/zy;qx m;Y zz=-Hb(qe&&zi%hj==0 F!bg(Wf,zy,qg,vx?qa:0,zz))C}Xl qe&&(qv.s>>60)<(Zl)mq F!((qv.s&7)?rt(Wf,qp,wf):four(Wf,qp,wf)))C}Xl qe&&Uz qv.s>>60))<mq+fq F Vy(qv.s>>48&15)<yp F!fan(Wf,zy,Uu*U 10,Wl),zz))C}Xl!rq(Wf))C}Xl!kx(Wf,qe)Vt d=W4,qg)X vx){d+=z6.jx(X0 R pz=jh.q7(m)I xu=Je;T dq=[&]Qx ms F V3||qu<c7)H;Y wt=xu*(hl+qu*qu*ramp)X qu>=km+.01&&d+wt<=ms&&Uz qv.s>>34)&15)<fu F d+wt+cb*xl<=ms&&d+xu+1.78*xl<=ms)H;T j6=Jb F a<0||b>=N)H 0.;S Vf[b];M e=qd[x][y]Uy Wx-Hh*Vm+(e Xm;}I e4=L{j6(Vc-1,Vz),j6(X4,Vc),j6(Vz-1,Ul)});wt=hk*wt+ej*e4 G ca.mr(Va,d,xu,qu,zy,qg,ms,d+wt>ms,jh,qa)&&qm(X0){zf=qu>=km?p7:J9(xf(s,jh,m,d+xu,Uu,zf)){un.jq(s);++z2 X!Wl)Vu}}}X d+xu+qa*pz<=0){dq(0);C}T jo=Yp x Js d+xu<=qa*x;}R zd=jh.zj(Va,pz,jo)X zd==qb::qz||jo(zd)F!V3&&qu>=c7 Z z0=Q[Vc],z1=Q[Vz]R pay=jh.xq?0:jh.qs[Vc]*jh.qw(z0,Vc+Ul-Vz)+jh.qs[Vz]*jh.qw(z1,Vc);dq(qa*(pay-pz));}C}if(un.bn(Va,d+xu-qa*zd)Qs!(V3==2?wg(X0:V3?jj(X0:qm(X0)F!V3&&S(qv.s>>50&15)<hm&&lift(Va,jh,xu,Uu,qv)){z2++X!Wl)Vu}C Y9!V3){D hr=Zn if(qu>=km&&qu<=.953&&d<qa*zd){zf=p7;hr=xf(s,jh,m,qa*zd,Uu,zf)G!hr)wm(s,jh,m,zd)Ut{xa(X0;jh.kk(Va,zd);}un.jq(s)Ut{if(d<0&&d+(Je)<=0 Qs!jd(X0)C xa(X0;}z2++X!Wl&&(d>0||vx||qg!=Vl)&&Um<=B)Vu}ue.b9();k6();Vu x0=0;}O uint16_t js Q4;Xj zk=0;Y3 uq(F!Hd){zk=0;H;}Vx)memset(js[i],0,Wa(uint16_t)*N)V r=0;r<Hd;++r){E Y5*jy=wo.p[r];Yb+1<N;K4)js[jy[k]][jy[Vv]++;}zk=Hd Yz Y jt Yq F
a<0||b<0||a>=N||b>=N||!zk)H Jz;H U Vl,Y(js[a][b])/zk);}LX Zt Band{using fg=Zo;Zt vm{fg a,b;vm J0&(vm x V4{a&x.a,b&x.b};}vm J0|(vm x V4{a|x.a,b|x.b}Qr fa(Wr){Hk|=Ui(k&63)Qr del(Wr){Hk&=~(Ui(k&63))V8 Vi(V4 a?Xb(a):64+Xb(b)V8 pop(F a Z i=Xb(a);a&=a-1;H i V8 i=Xb(b)+64;b&=b-1;H i;}D has(Wr V4(Hk>>(k&63))&1 V8 qk(V4 J3(a)+J3(b);}J0 D(V4 a||b;}};O vm qr(S i Js{i<64?(Ui i)-1:Qc,i<=64?0ULL:(Ui(i-64))-1};}O Xa s3=128,h3=1<<16,s0=1024,hx=24;Zt Job{S at,to,ds,fe,z3,zg,x8,qh;ll o,p;vm z8,el;Jk Line{vm vz,ez;S tm,zg;Zl hash;Y q9;Jk Ed{Y eb,f;Zl code;S src;Xi vn;Jk Back{Xi em,vn;}R qp=244,mu=15,x4=112,ff=6;Y x5=1.;Y ro=0.188,wr=.044,dt=.24,disp=.12;S mv[s0*(hx+8)]I en=.11,bins=126;Y dw[4096]I eo=.1,mix=1.37,yp=0.81,grip=1;S brk P={}R tries=5,land=2;Y cd=1.04,dx=.6,bm=1.4;Qi>mr(Kb Z n=U{N,126,x4/2+Y8(x4)}W5 U9>=yp Z zb=Y8(N-n+1)X Y8(5)Qq)zb=Y8(2)?0:N-n;Vo(brk,N,1)Uy{zb,zb+n}V8 qk=U land,(n+10)/11)I jr=Xo,dy P,vr P;S k7 P,vk[2]R zh=N,q0 Ja i=1;i<N;i Kn a=Qz,b=X5]I ev=sv(Uv*Xr-Jl(Uv;dy[i]=(ev-grip*(v0[a]+vf[b]))/jr+mix*(zk?jt(Uv:xr.zm(Uv);k7[i-1]=i;}dy[0]=.5;Y g=1.e6;S Vi=Y8(N),Y7=Y8(N)V r=0;r<tries;r Kn i=1+Y8(W1),a=Qz R e7=U jk[a],14)X!e7 Xd u=ze[a][Y8(e7)]R j=Ux X!j||abs(j-i)<n/6||abs(j-i)>dx*N Vt b=dy[i]+dy[j]+(v0[a]+vf[u]-sv(a,u)*Xr+Jl(a,u))/jr;if(b<g)Vi=i,Y7=j,g=b;}vk[0]=Vi;vk[1]=Y7;Y fuzz=eo*(.5+U9)I w=bm*U N,L n,S(n*(1+U9))))V i=1;i<N;++i Z d=N;Yn<qk;j++)d=U d,abs(i-vk[j]))I z=(d*qk-.42*n)/w;Y near=z;vr[i]=near+cd*dy[i]-fuzz*ux[X7 Xp];brk[i-1]=0;}V9(k7,k7+n-1,k7+W1,Jb Js vr[a]<vr[b];});Yb<n-1;k Kn i=k7[k];zh=U i,zh);q0=L i,q0);brk[i-1]=1;}zh=K5,zh-1);q0=U N,q0+1)X zh<n/6)zh=J9(N-q0<n/6)q0=N;H{zh,q0}V8 kp=0,e6[h3]={},loc[h3],own P,ju[s3],xm;Zl xo[s3]I q9[s3][s3],dz[s3],kb[s3],zu,jr;ll po[s3],pp[s3]R pi[s3];Job vn[s3];Ed wb[s0*(hx+8)];Line Xe[s0],u1[s0];Back c8[s3][s0];Band(){RNG gen(212733)Zj T&x:xo)x=gen.ql();}Y w Yq)E{M e=qd[a][b]Uy Hh*zu-(e Xm Qr ce(Kb,S l,S r,D u8){jr=Xo;zu=W3;S m=0;Vo(own,N,-1)V i=l;i<r;Z j=Ju;Ys j<r&&!brk[j-1])++j;Job&z=vn[m++];z.at=i;z.to=j;i=j;}xm=m;if(u8)Jg(vn,vn+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++W2&z=vn[i]R a=z.at,b=z.to;S w2=0,vl=N;V5<b;Kd;own[u]=i;w2=L w2,Wm-k+a);vl=U vl,Un-k+a);}z.x8=b-a;z.ds=u8?r-vl-z.x8:w2-l;z.fe=u8?r-w2-z.x8:vl-l;z.o=Vn;z.p=Vs X u8)V1(z.o,z.p);z.z3=Q[u8?b-1:a];z.zg=Q[u8?a:b-1];po[Ju]=po[i]+z.o;pp[Ju]=pp[i]+z.p;pi[Ju]=pi[i]+z.x8;ju[i]=i;}sort(ju,ju+m,Vg Js vn[i].fe<vn[j].fe;});Z7<m;i++)vn[ju[i]].qh=i;S q7=l?Q[l-Jp,ql=r<N?Q[r]:N;vn[m].zg=u8?ql:q7;vn[m].z3=u8?q7:ql;T ep=Jb Js u8?w(b,a):w(Uv;}V a=0;a<=m;a++V2=vn[a].zg,b=a==m?0:a+1,v=vn[b].z3;Y z=ep(Wn;kb[b]=z;dz[a]=(u==N||v==N)?z*.5:((1-dt)*.5*(z+(u8?vf[u]-v0[v]:v0[u]-vf[v]))+dt*(u8?vf[u]:v0[u]));}Z7<=m;i++){Job&d=vn[i];d.el={};d.z8={}X i<m)Yi=d.at;k<d.to;k++Wb=Xg V a:(u8?x9[v]:z8[v])Jt own[a]>=0&&own[a]!=i)d.z8.fa(own[a]);}Y ji[hx]R nn=0,ind[hx]R k=i==m?0:Ju;Yn<=m;j++Uj zj=ep(d.zg,vn[j].z3)-kb[j]+dz[j?j-1:m]-dz[i];q9[Ug=zj/jr;if(zk&&j!=m&&j!=i&&j!=k Uj ns=u8?jt(vn[j].z3,d.zg):jt(d.zg,vn[j].z3)X ns>0.01)zj+=0.12*jr*ns G j==m||j==i||j==k Vt z=zj-disp*jr*(.014*abs(pi[k]-pi[j])+.2*U 4,L{0,vn[j].ds-pi[k],pi[k]-vn[j].fe}))W5 nn==mu&&ji[nn-1]>=z Xd t=U nn,mu-1);Ys t&&ji Kt<z)ji[t]=ji Kt,ind[t]=ind Kt,--t;ji[t]=z;ind[t]=j;nn=U nn+1,mu);}Yn<nn;j++)d.el.fa(ind[j]Hg Zx np(Zw,X3,S l,S r,D u8,Y vi){ce(s,qv,l,r,u8)R m=xm;Line*x=Xe,*y=u1;x[0]={qr(m),qr(m),0,m,0,0}R n=1,qj=-1,ix=Qf vl=1.e-12,
w2=-1.;S wu=0,id0=-1;Y ev=ro*jr*(.4+1.2*U9),eta=wr*jr*1.7*U9 I n5=x5*q4/jr;ev/=jr;eta/=jr;Z7<4096;i++)dw[i]=eta*ux[X7 Xp];Yb<m&&n;K8 S e7=0;kp++R yt[256]={}I floor=w2-en;vm d3={~qr(k+1).a&qr(m).a,~qr(k+1).b&qr(m).b};Yn<n;j++W2&t=x[j];vm a=t.vz;S w=ju[t.ez.Vi()],yu=vn[w].fe,at=t.tm;if(yu<at Xd v=t.zg;vm u0={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u0.qk();vm k8=(u0|vn[v].el)&a;S ki=u0.Vi(W5 ki+1<m&&a.has(ki+1))k8.fa(ki+1)X yu==at)k8={},k8.fa(w);Ys k8 Z i=k8.pop()W8&z=vn[i]X z.ds>at||z.fe<at||(i!=w&&yu<at+z.x8)||(z.z8&a)Xd g=gaps+S(i&&a.has(i-1))+S(a.has(Ju))-Hb(g>ff)C ll s2=J9(i!=ki){vm b=a&qr(i);Ys b V2=b.Vi()R e;if(u<64){fg kg=(~b.a)&(Qc<<u)X kg){e=Xb(kg);b.a&=(Qc<<e)Ut{e=64;b.a=0;}}Yh{fg kg=(~b.b)&(Qc<<(u-64));e=64+Xb(kg);b.b&=(Qc<<(e-64));}s2+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.q9+q9[v][i]-s2*n5;vm bt=a;bt.del(i)X bt.a==d3.a&&bt.b==d3.b Uj qt=d+q9[i][Vv X qt>vl)vl=qt,qj=k,wu=j,id0=i;}Zl h=t.hash^xo[i]R b=(h+xo[i]*13585u)Ws;Y fit=d-ev*g+dw[X7&K2]X fit<floor&&n>qp/2&&h!=0 Xd e;if(e6[b]==kp&&wb[loc[b]].code==h&&wb[loc[b]].vn==i){e=loc[b]X d<=wb[e].eb)C yt[mv[e]]--Ut e6[b]=kp,loc[b]=e=e7++R bin=84+S(Xt(fit-w2)*bins,-84.,171.));yt[bin]++;mv[e]=bin;wb[e]={d,fit,h,j,(Xi)i};}}S ff=qp,vo=255;Ys vo>0&&ff>yt[vo])ff-=yt[vo--]X e7>=qp)w2+=(vo-84)/bins;Yh w2=L-2.5,w2-.2);n=0;Yy<e7&&n<qp;a Kn b=mv[a]X b<vo||(b==vo&&--ff<0)Xd j=n++W8&c=wb[a]R i=c.vn;T&z=vn[i]W8&t=y[j];t=x[c.src];c8[k][j]={(Xi)c.src,(Xi)i};t.q9=c.eb;t.vz.del(i);t.ez.del(z.qh);t.tm+=z.x8;t.zg=i;t.hash=c.code;}V1(x,y)G qj>=0 Z ids[s3];ids[qj]=id0;ix=wu;Yi=qj-1;k>=0;k--W2 z=c8[k][ix];ids[k]=z.vn;ix=z.em;}T p=Q;Yu=u8?r-pi[qj+1]:l;Yb<=qj Uk{T&z=vn[ids[u8?qj-k:k]]V j=z.at;j<z.to;j++)p[a++]=Q[j]G!q2(p))H;if(zw(p)>B)x5=U 32.,x5*1.35);Yh{x5=L 1.,x5*.91)X w6(p)>s.h6()+1.e-12)s.jc(p),Vu}}}Zx tt(Zw,X3,Y vi){Ys Zq<vi W2[l,r]=mr(s,qv)R a=r-l;np(s,qv,l,l+a,Y8(2),vi Hg};Y3 d4(Zw,Qa){K>u6(N),wv(N);D k9=W9 Ys k9 Km<qh){k9=Zn Yy<N Km<qh;a++)J x8=1;x8<=4;x8++)J dir=0;dir<2;dir++)J d=1;d<N;d++){qx m;V3=J9(dir==0){Jq=a+x8;X4=Vz+d-1 Ut{Vz=a;X4=a+x8-1;Vc=a-d G Vc<0||X4>=N||Vz>X4)Y1 xg(X0 X W4)>V6&&jd(X0){xa(X0;k9=W9}Y9 Zq>=qh)Y1 Vx Z fs=N,lp=-1;Jh:x9[Ko])fs=U fs,X6)V u:z8[Ko])lp=L lp,Ux);u6[i]=fs;wv[i]=lp;}Yy+2<N Km<qh;++a Z x=Ha],cMax=U{W1,hi[x],u6[a]-1})V c=a+2;c<=cMax;++c Z y=Ka]X lo[y]>a||wv[c]>=a)C qx m{};V3=1;Jq=-1;X4=c;uu(X0 X W4)>V6&&kv(X0){xa(X0;k9=W9 Y1}}}}Vu}Y3 xx(qc&x6,Uw&xz){qc x7;x7.jc(xz);D d5=x6.qt>B?x7.qt<x6.qt:x7.qt<=B&&x7.h6()>x6.h6()+V6;if(d5&&q2(xz)){x6=Q8(x7);qn(x6);}Jj ww(Zw,X3,S zh,S q0,Y kq){Zt c9{K>va,wx;Zh<ll>xv{0};}xn[2];K>ga(N,-1),ji(N,0)R za=0;Yw gv=1+Y8(6);Yi=zh;k<q0;Z vi=U q0,k+1+Y8(gv))Zj;k<vi;K4 Wb=Xg;c9&c=xn[za];ga[v]=za;c.va.Qe;ji[v]=S(c.va Z0);c.xv.Zk c.xv.Qd+U3);}za^=1 G Qk.Xc)H;J d=0;d<2;++d)Jh:xn[d].va Z yv=0;U1)if(ga[u]==1-d)yv=L yv,ji[u]);xn[d].wx.Zk yv);}Yw n0=Ke Z0,n1=Qk Z0,ui=2*(n1+1);Xv q3=-1e100;J6>dp((n0+1)*ui,q3);Zh<Zl char>z5(dp Z0,0);Yw q7=Xn(zh-1),u1=Xn(q0);Xv mw=Wg;T ep=Yp u,Uf mw*sv(Wn Vr(Wn;};dp[0]=dp[1]=0;Z7<=n0;++i)Yn<=n1;++j Z xw=i*ui+2*j,k=zh+i+j;if(dp[xw]==q3&&dp[xw+1]==q3 Xd prev0=i?Ke[i-1]:q7,prev1=j?Qk[j-1]:q7;ll yz=L0+Z2[zh]+xn[0].xv[i]+xn[1].xv[j]V d=0;d<2;++d Z h=d?j:i,other=d?i:j;E c9&c=xn[d]X h==S(c.va Z0)||c.wx[h]>other Xd v=c.va[h]X k<Ve||k>X2 Vt f0=dp[xw]+ep(prev0,v),f1=dp[xw+1]+ep(prev1,v)R vw=d?xw+3:xw+ui;dp[vw]=L f0,f1)-kq*Y(yz*Ue)/B;z5[vw]
=f1>f0;}}S i=n0,j=n1,off=i*ui+2*j;S d=dp[off+1]+ep(Qk.Qd,u1)>dp[off]+ep(Ke.Qd,u1);K>p=Q;Yi=q0-1;k>=zh;--k Z kl=z5[i*ui+2*j+d];U2=d?Qk[--j]:Ke[--i];d=kl;}xx(s,p);Jj jv(Zw,X3,S qp,S er,Y kq,Qa){Zt es{S J4,end,uj,my;ll xv,qg;};Zh<es>xm;K>wu(N)Vh Z b=U N,a+1+Y8(er));es u{a,b,0,N,Vn,Vs}V h=a;h<b;++h Wb=Q[h];wu[v]=xm Z0;u.uj=L u.uj,Ve-(h-a));u.my=U u.my,X2-(h-a));}xm.Zk u);a=b;}Yw n=xm Z0;qp=U qp,n);Yw ty=1<<(qp-1),x4=2*qp,jg=ty*x4;Xv q3=-1e100;K>d6(n*qp,0)V Xe=0;Xe<n;++Xe)U6<qp&&Xe+t<n;++t){E es&u=xm[Xe+t]V h=u.J4;h<u.end;++h)J p:z8[Q[h]]Z n6=wu[p]X n6>=Xe&&n6!=Xe+t)d6[Xe*qp+t]|=1<<(n6-Xe);}}Xv zu=Wg;J6>zt(n*(4*qp+1))V a=0;a<n;++a)J b=K5,a-2*qp);b<U n,a+2*qp+1);++b Z x=Q[xm[a].end-1],y=Q[xm[b].J4];zt[a*(4*qp+1)+2*qp+b-a]=zu*sv(x,y)Vr(x,y);}J6>dp(jg,q3),ql(jg);Zh<Zl Xi>back((n+1)*jg);K>qk(ty),yw(1<<qp)V m=1;m<ty;++m)qk[m]=qk[m>>1]+(m&1)V m=1;m<(1<<qp);++m)yw[m]=(m&1)?1+yw[m>>1]:0;dp[qp-1]Ja kf=0;kf<n;++kf F(kf&7)Qq Km>=qh)H;fill(ql.Z1,ql.Us,q3)V m=0;m<ty;++m Z Xe=kf-qk[m]X Xe<0||Xe>=n Xd jw=m<<Hb(n-Xe<qp&&(jw>>(n-Xe))Xd qy=xm[Xe].J4;ll yz=L0+Z2[qy]V kg=jw;kg;kg&=kg-1){E T&u=xm[Xe+Xq(kg)];qy+=u.end-u.J4;yz+=u.xv V8 j3=((1<<U qp,n-Xe))-1)&~jw Zj;j3;j3&=j3-1 Z t=Xq(j3),b=Xe+t X(d6[Xe*qp+t]&~jw)||qy<xm[b].uj||qy>xm[b].my Xd wy=jw|(1<<t),kd=yw[wy],vw=(wy>>(kd+1))*x4+qp+t-kd;Y qj=q3;S kb Ja z=0;z<x4;++z Uj vr=dp[m*x4+z]X vr==q3)C Yu=Xe+z-qp;if(a>=0)vr+=zt[a*(4*qp+1)+2*qp+b-a]X vr>qj){qj=vr;kb=m*x4+z;}Y9 qj==q3)C qj-=kq*Y(yz*xm[b].qg)/B;if(qj>ql[vw]){ql[vw]=qj;back[(kf+1)*jg+vw]=kb;}}}dp.V1(ql)V8 z=max_element(dp.Z1,dp.Z1+x4)-dp.Z1 X dp[z]==q3)H;K>p(N)R end=N;J kf=n;kf>0;--kf Z Xe=kf-qk[z/x4],n6=Xe+z%x4-qp;E T&u=xm[n6];end-=u.end-u.J4;J1(Q9+u.J4,Q9+u.end,p.Z1+end);z=back[kf*jg+z];}xx(s,p);Jj wz(Zw F N>18||Um<=B)H;Yw J2=1<<N;Zh<ll>yz(J2,L0),qj(J2,B+1);Zh<Zl char>z5(J2);K>yv(N,0)Qh)J p:z8[v])yv[v]|=1<<p;qj[0]Ja zs=0;zs<J2;++zs F zs)yz[zs]=yz[zs&(zs-1)]+hz[Xq(zs)]X qj[zs]>B Xd qy=K3(zs)V zh=(J2-1)^zs;zh;zh&=zh-1 Wb=Xq(zh)X(yv[v]&~zs)||qy<Ve||qy>X2)C ll qt=qj[zs]+yz[zs]*Ue+U3*t3[v]R vw=zs|(1<<v)X qt<qj[vw]){qj[vw]=qt;z5[vw]=v;}}Y9 qj.Qd<=B){K>p(N)R zs=J2-1;Yi=W1;k>=0;--k){U2=z5[zs];zs^=1<<U2;}s.jc(p);Vu}}CW Wk w0(Zw,Qa){K>xz(N),yv(N)Qh)U1)yv[v]|=1<<u;Zl ug=0;D yx=Zn T e9=[&](T&&self,Wr,S zs,ll yz,ll qt,Y g,Y e)->Zx{if((++ug&K2)Qq Km>=qh)yx=W9 if(yx||qt>B)H;if(k==N Uj f=w4(g)-Y(qt)/B-0.002*e;if(f>xt){s.jc(xz);Vu}H;}Q7 Jt!(zs&(1<<v))&&X2<k)H;Q7 F(zs&(1<<v))||(yv[v]&~zs)||Ve>k Xd zg=k?xz[k-1]:-1;xz[k]=v;self(self,k+1,zs|(1<<v),yz+U3,qt+Ue*yz+t3[v]*U3,g+sv(He,e+rv(He Hg;e9(e9,0,0,L0,0,0,0)Uy!yx;Jj ur(Zw,Qa F N<=10||Zq>=qh)H;Zh<K>>s2(N+1);Zh<ll>tz(N+1,L0)R et=0;Yb<=N;K4){Q7 F X2<k)tz[k]+=U3;Xl Ve<k&&X2>=k)s2[k].Qe;}et=L et,Vy s2[k]Z0)X et>20)H;}Zh<K>>uk(N+1,K>(N,-1));Yb<=N;K4)J Qj<Vy s2[k]Z0;++b)uk[k][s2[k][b]]=b;T w1=[&]Qx zu,Y qg)->K>{Zt St{M zs;Y5 zg;Y vr;S z5;};Zh<Zh<pair<Y5,Y5>>>vs(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,Jz,-1});Xa d7=1<<20,mz=24000;Zh<Zo>d8(d7,Qc);K>eu(d7,-1),v5;v5.reserve(16384);Wt;K4 F(k&7)Qq Km>=qh)H{}R vt=0,j4=-1;K>elig;Q7)if(Ve<=k&&X2>=k){elig.Qe X X2==k F uk[k][v]>=0)vt|=1<<uk[k][v];Yh j4=v;}}S szK=Vy s2[k]Z0,t0[22]V Qj<szK;++b)t0[b]=uk[Vv[s2[k][b]];Zt EI{S v,ob,nb;M cg;};Zh<EI>einf;Jh:elig){D blk=Zn M cg=0;U1 F Un<k Xd bu=uk[k][u]X bu>=0)cg|=1u<<bu;Yh{blk=W9 Y1}Y9!blk)einf.Zk{v,uk[k][v],uk[Vv[v],cg});}T&curL=lay[k&1]W8&vb=lay
[!(k&1)];vb.clear()V qy:v5){d8[qy]=Qc;eu[qy]=-1;}v5.clear()V si=0;si<Vy curL Z0;++si){E St&st=curL[si];M gb=W0 vt&~st.zs;S gc=K3(gb)+(j4>=0?1:0)X gc>1)C ll yz=tz[k];M mm=st.zs,proj=0;Ys mm Z b=Xq(mm);mm&=mm-1;yz+=hz[s2[k][b]]R nb=t0[b]X nb>=0)proj|=1u<<nb;}for(E T&ei:einf Wb=ei.v;if(ei.ob>=0&&((st.zs>>ei.ob)&1u)Qs gc==1 F j4>=0 F v!=j4)C}Xl ei.ob<0||!((gb>>ei.ob)&1u))C Y9(ei.cg&~st.zs)!=0)C M nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)I lk=st.zg>=0?(zu*sv(st.He Vr(st.He):Jz;Y nv=st.vr+lk-qg*Y(yz*Ue+U3*t3[v])*q4;Zo xo=((Zo)nm<<10)|(Zo)(v+1)R h=Uz xo*Jr)>>(64-20));Ys d8[h]!=Qc&&d8[h]!=xo)h=(h+1)&(d7-1)X d8[h]==Qc){d8[h]=xo;eu[h]=Vy vb Z0;v5.Zk h);vb.Zk{nm,(Y5)v,nv,si})Ut{S ix=eu[h]X nv>vb[ix].vr){vb[ix].vr=nv;vb[ix].z5=si;}}}Y9 vb.Xc)H{}X vb Z0>mz){V9(vb.Z1,vb.Z1+mz,vb.Us,[](E St&a,E St&b Js a.vr>b.vr;});vb.V0(mz);}vs[Vv.reserve(vb Z0)Zj T&v:vb)vs[Vv.emplace_back(v.zg,v.z5);}T&fin=lay[N&1]X fin.Xc)H{}R bi Ja i=1;i<Vy fin Z0;++i)if(fin[i].vr>fin[bi].vr)bi=i;K>ord(N)R ci=bi;Yi=N;k>=1;--k){ord[k-1]=vs[k][ci].Vi;ci=vs[k][ci].Y7 J8 ord;}I qg=Vl;J it=0;it<5 Km<qh;++it Uj zu=Vl/L Vl,vc+(U4?s.hy:xp.hy))W8 p=w1(zu,qg)X p.Xc)Y1 ll c=zw(p)I d9=xt;xx(s,p)X c>B)qg=U 1e6,qg*2.5+0.5);Xl qg>Vl)qg=L Vl,0.5*(Vl+qg));Xl it>=1&&fabs(xt-d9)<V6)Y1}}S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xv TL=atof(envs("ROUTE_TL","4.75"));RNG qv(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);ng();N Wv;L0=zp();B=zp();Qv.V0(N);hz.V0(N);j5.V0(N);t3.V0(N);vc=0;Xx){Qv[i]=fh();hz[i]=zp();j5[i]=zp();t3[i]=zp();vc+=Qv[i];v7+=j5[i]*L0+hz[i]*t3[i];}SR.assign(Zr)N*N,0)Hu]=U us(),100000u)Hu]|=U us(),1000u)<<17;S s3 Wv;x9.Wu{});z8.Wu{})V e=0;e<s3;e++V2 Wv-1,v Wv-1;x9[u].Qe;z8[v].Zk u);}lo.V0(N);hi.V0(N);Xx){lo[i]Wv-1;hi[i]Wv-1;}h2=vc+100.0*(W1);q4=Vl/Qx)B;vd();Xx)m1[i]={S(hz Qt,Jf}I t1=0;Yy<N;a++Uj m Ja Qj<N;b++)m=L m,sv(Uv);t1+=m;}ph=L Vl,vc+0.7*t1);rd=.15;mf();kj(Vl/ph);xh();Kv>j9;K>ew=kh([](S,Uf zo(v);}W5 ew.Xc||!q2(ew)){Vd gu(N,0);ew.clear();nh(gu,0,&ew);}Hf"edf",ew}W5 N>1)Hf"sidney",ja(y6(U TL*0.14,Zq+0.55)))}W5 N>1)Hf"nn",kh([](S zg,Uf zg<0?1e-9*zo(v):fm(He;})})I jb=J9(N>1&&N<=600)Hf"cc",ja(pl(jb))}W5 N>10)w9(j9,qv,TL*0.13);qc ku;D ex=Zn Y u7=-Z8;ll z9=numeric_limits<ll>::L)Zj T&[name,p]:j9 F!q2(p))C ll c=zw(p)I f=w6(p);D ey=!ex||(c<=B&&(z9>B||f>u7))||(c>B&&z9>B&&c<z9)X ey){ku.jc(p);ex=W9 u7=f;z9=c;}Y9!ex F!q2(ew))H 1;ku.jc(ew);}qn(ku);D exact=N<=10&&w0(ku,TL*0.8)X N>=2&&!exact){wz(ku);ur(ku,U TL*0.25,Zq+0.45)W5 ku.qt>B){jv(ku,qv,7,1,1e10,TL*0.2)V jl=0;jl<8&&ku.qt>B Km<TL*0.18;++jl)ww(ku,qv,0,N,1e6)V t2=0;ku.qt>B Km<TL*0.96;++t2){qc v6=ku;if(t2%3==1){E T&p=j9[Y8(j9 Z0)].Y7;if(q2(p))v6.jc(p);}wi(v6,qv,U TL*0.96,Zq+TL*0.065)W5 v6.qt<ku.qt)ku=Q8(v6)X ku.qt>B)jv(ku,qv,7,1+Y8(5),1e10,TL*0.96);}}qn(ku);{S ul=0;Vx)ul+=hi[i]-lo[i];xe.jm=ul>.26*N*N&&s3<2*N;Y uc=N>=150&&ul>.22*N*N&&s3<3*N?.91:.82;ef(ku,qv,TL*(N<50?.962:uc),.7);ku=U4?ku:xp;if(N>=50&&!U4 Uj tm=Zq X Hd)wo.tp(ku,U TL*.945,tm+TL*0.05));uq()I preBF=xt;O Band w;w.tt(ku,qv,TL*.98)X Hd&&xt>preBF+V6 Km<TL*.990){ku=xp;wo.tp(ku,U TL*.992,Zq+TL*0.015),K5,Hd-960)Hg}qc s=U4?ku:xp;d4(s,TL*0.994)X!U4 Km<TL){s=xp;d4(s,TL);}}Uw&yy=(!U4&&q2(xp.p)&&zw(xp.p)<=B)?xp.p:ku.p;string buf;Wt Uk{buf+=to_string(yy[xy?W1-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)Uy 0;}
