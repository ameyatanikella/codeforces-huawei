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
#define L for(int
#define S int
#define H return
#define G static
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
#define Z5 else
#define K Zh<S
#define Z7 L i=0;i
#define Z8 numeric_limits<Y>::infinity()
#define Z ){S
#define W H Zn
#define Yb L k=0;k
#define Yc E Zw,E qx&m
#define Yd Zw,E qx&m
#define Ye E Zw
#define Yf H true;
#define Yg S a=m.a,b=m.b,c
#define Yh L k
#define Yi s.PP
#define F ){if(
#define Yk s.qy
#define U min(
#define R ;S
#define Yn L j=0;j
#define V ;L
#define Yp [&](S
#define Yq (S a,S b
#define Yr memcpy(
#define Ys while(
#define Yt 524287)
#define Yu S a
#define Yv a=m.a,b=m.b,c
#define Yw E S
#define Yx sizeof(S)
#define Yy L a=0;a
#define Yz ;}G Zz
#define Y0 G Zz
#define Y1 break;
#define Y2 Ys IN[IP]>='0'&&IN[IP]<='9'
#define Y3 G Zx
#define O ;}if(
#define Y5 int16_t
#define Y6 second
#define J max(
#define Y8 qv.qf
#define Y9 }if(
#define Xa constexpr S
#define Xb __builtin_ctzll
#define Xc empty()
#define Xd )C S
#define Xe front
#define Xf r.qf
#define Xg Q[k]
#define Xh short
#define I ;Y
#define Xj G S
#define Xk IN[IP]
#define Xl Z5 if(
#define Xm >>19)*.000002
#define Xn s.at
#define Xo &65535
#define Xp __builtin_ctz
#define Xq 131071)
#define Xr clamp(
#define Xs s.qo
#define Xt G Y
#define Xu E Y
#define Xv qi.qk
#define Xw Z7<N;i++
#define Xx L Z4 v++
#define Xy Y zy,Y qg,Y
#define Xz s,m)
#define X0 >>17)
#define X1 hi[v]
#define X2 RNG&qv
#define X3 m.c
#define X4 Q[i
#define X5 Yk[v]
#define X6 qv.ql()
#define X7 Y qg,Y qa
#define X8 qi.ql[u]
#define X9 s,m
#define Va m.a
#define Vb Zh<char>
#define Vc lo[v]
#define Vd x=Q[a],y=Q
#define Ve Yp i,S j
#define Vf V a=0;a<N;
#define Vg first
#define Vh (IN[IP++]-'0')
#define Vi .001
#define Vj s.zt
#define Vk Z2[b]-Z2[a]
#define Vl resize
#define Vm fill_n
#define Vn copy_n
#define Vo Ye,RNG
#define Vp -0.002*rv
#define Vq Yi[b]-Yi[a]
#define Vr 1.0
#define Vs )C Y
#define Vt qn(s);
#define Vu k+1]
#define Vv L Z4++v
#define Vw u][v]
#define Vx Z7<N;++i
#define Vy (S)
#define Vz m.b
#define V0 swap
#define V1 Z u
#define V2 m.xs
#define V3 )E{H
#define V4 Yh=a;k
#define V5 1e-12
#define V6 float
#define V7 Vi+38*U.01,Xs)
#define V8 ;}S
#define V9 nth_element
#define Ua >>32)
#define Ub ){Y
#define Uc template<class
#define Ud m.dC
#define Ue qb::qw
#define Uf j6[v]
#define Ug S v){H
#define Uh i][j]
#define Ui {0,1,2,3,4,5,6
#define Uj 1ULL<<
#define Uk ;k++)
#define Ul X3+1
#define Um s.qt
#define Un hi[u]
#define Uo Q.data()
#define Up zq(0,N-1)
#define Uq ;Um+=Ud;s.Gi+=m.u9;s
#define Ur Zw,qb&w,RNG&r,Xy qa
#define Us end()
#define Ut ;}Z5
#define Uu qg,qa
#define Uv a,b)
#define Uw E K>
#define Ux Yk[u]
#define Uy ;H
#define Uz S((
#define U0 r.ql()
#define U1 L u:z8[v]
#define U2 p[k]
#define U3 qO[v]
#define U4 Yt*Vi*Xs
#define U5 xp.p.Xc
#define U6 v:x9[u]
#define U7 L t=0;t
#define U8 ]X v<0)W
#define U9 mk[v][Xf(U nr[v]
#define Wa qv.gd()
#define Wb sizeof
#define Wc Z v
#define Wd m.u9
#define We m.ya
#define Wf >>19)
#define Wg s,qv,m
#define Wh x=Q[p1],y=Q[p2
#define Wi Yq){H(a<0||b<0)
#define Wj G K
#define Wk G D
#define Wl jh.q6
#define Wm lo[u]
#define Wn u,v)
#define Wo Zj Zu i=0;i
#define Wp Uq.Ei+=We;s.pn()
#define Wq ;E M qT=0x1FFFFu;Wd=Uz n1&qT)
#define Wr S k
#define Ws >>16
#define Wt Yb<N
#define Wu assign(N,
#define Wv =Vy zp()
#define Ww Xx)if(v0[v]
#define Wx v1[x]+vf[y]
#define Wy y==x||y==x+1)W
#define Wz Uu,zx-1)){vq.ti
#define W0 ;T
#define W1 (M)
#define W2 N-1
#define W3 ){T
#define W4 je(X9,1
#define W5 )X
#define W6 L Z3
#define W7 Y0 D
#define W8 true;
#define W9 Y qh
#define Qa ;memmove
#define Qb ~0ULL
#define Qc back()
#define Qd Zk v)
#define Qe 0;Y
#define Qf q8&&qe
#define Qg V Z4++v
#define Qh pair<S,S
#define Qi b=0;b
#define Qj xn[1].va
#define Qk Z p1=Va,p2=X3
#define Ql Z Yv=m.j,d=Ul
#define Qm Y)Gi*0.001;qI=(Y)Ei*0.001
#define Qn ;We=Uz n1 X0+(n2 X0+(n3 X0
#define Qo We+=Uz t X0+(z X0)-Uz l X0
#define Qp ==0
#define Qq ;}Zx
#define Qr )C if(
#define Qs [i])
#define Qt ye[Xf(x0)]
#define Qu J 0.,yl.xo-wr)-vk-1.e-12
#define Qw (Y
#define Qx qx&m
#define Qy X4-1]
#define Qz v=0;Y2)v=v*10
#define Q0 qx m X!kx(Wg)Vs d=je(X9
#define Q1 Ve F i<0||j==N)H 0.;S
#define Q2 __builtin_convertvector
#define Q3 P P
#define Q4 -Z2
#define Q5 E VI
#define Q6 std::move
#define Q7 Q.Z1
#define Q8 =0;L
#define Q9 Yp a,S b
#define Ja -Uz o1 X0+(o2 X0+(o3 X0
#define Jb X t>qh)Y1 Y q5=(t-zb)
#define Jc zz>=0?zz:p6[X6&4095]/zy
#define Jd 4095
#define Je reverse
#define Jf S(j6 Qs,Y5(lo Qs,Y5(hi Qs
#define Jg L v
#define Jh -Yi
#define Ji }CW Y3
#define Jj };Zt
#define Jk .002*rv
#define Jl (VI)
#define Jm w.qr
#define Jn Uk if(k
#define Jo 1]:N
#define Jp Va=a;Vz
#define Jq 0x9e3779b97f4a7c15ULL
#define Jr ){H
#define Js )if(
#define Jt i+1
#define Ju ;E D
#define Jv w.q7(m)
#define Jw Yc Z Yv=X3,gn=b-a,go
#define Jx Wd+=Uz t&Xq+(z&Xq)-Uz
#define Jy 0.0
#define Jz operator
#define J0 copy
#define J1 size
#define J2 __builtin_popcountll
#define J3 begin
#define J4 W S
#define J5 Zh<Y
#define J6 Zr)a
#define J7 ;}H
#define J8 0;if
#define J9 Q[c
#define Ka Ye,X2
#define Kb qg*q4
#define Kc J Vr,vu
#define Kd k++V1=Xg
#define Ke xn[0].va
#define Kf wh+(b-a)
#define Kg w=0;w<qQ;w++
#define Kh u=0;u<N;++u
#define Ki Wo<q Z0;i++)for(T&e
#define Kj 56&15)<yd&&na)u=jo[(
#define Kk &](VI q)AL{VI x=q1(qL
#define Kl &&Zq
#define Km ++Z
#define Kn X4]
#define Ko U 1.,
#define Kp &&Xv>=4
#define Kq jl[u]
#define Kr ;alignas(32
#define Ks [t-1]
#define Kt (zi&8191)Qp
#define Ku Zh<pair<string,K>>
#define Kv ++jm){Vx Ub qj=-1e6
#define Kw Wi?Jy:Qw)(SR[J6*N+b
#define Kx Uz o1&qT)+(o2&qT)+(o3
#define Ky W V2=2;Jp=b;X3=d-1
#define Kz ;Jx l&Xq+(h&Xq);Qo+
#define K0 v;Yr&v,p,Wb v)Uy v;
#define K1 Wx-(q&U4+(q Xm)/z9;
#define K2 __builtin_popcount
#define K3 ++k
#define K4 J 0
#define K5 e.to
#define K6 0;S
#define K7 Q1 x=Kn,y=Q[j];Zl q
#define K8 k++F!(k&3)Kl>vi)Y1
#define K9 Q[a
#define Ha 1;if
#define Hb w.q6
#define Hc wo.n
#define Hd zg,v)
#define He jj.Zk{
#define Hf );}}
#define Hg s.zq(Va,X3
#define Hh Zw,qb&w,E
#define Hi (k<64?a:b)
#define Hj *q4,-0.5*zl,2.0*zl
#define Hk i=W2;i>=0;i--V1=y4
#define Hl p4[u][Xf(32)]Xo;if
#define Hm g[q[i]]Js e.fg>V5&&
#define Hn [i]-v1[j]:qs[Uh-vf
#define Ho ;M l=sr(x,v),h=sr
#define Hp ,z=sr(y,v)Kz(h X0)
#define Hq K3)qr[Vu=qr[k]+qR[k
#define Hr s);xl();f6(qe);z4(
#define Hs Wo<Zr)N*N;i++)SR[i
Zt RNG{Zo s;explicit RNG(Zo x):s(x?x:88172645463325252ULL){}Zo ql(){s^=s<<13;s^=s>>7;s^=s<<17;H s;}Y gd(Jr(ql()>>11)*(Vr/9007199254740992.0)V8 qf(S n Jr Vy(((ql()Ua*(Zo)W1 n)Ua;}};G E char*envs(E char*k,E char*d){E char*v=getenv(k)Uy v?v:d;}G Vb IN;G Zu IP=0;Y3 ng(){IN.Vl(1<<22);Zu x8=0 Zj;;F x8==IN Z0)IN.Vl(IN Z0*2);Zu r=fread(IN.data()+x8,1,IN Z0-x8,stdin)X r==0)Y1 x8+=r;}IN.Vl(x8);IN.Zk 0);}Y3 w3(){Ys Xk&&(Xk==' '||Xk=='\n'||Xk=='\r'||Xk=='\t'||Xk=='\v'||Xk=='\f'))IP++;}G ll zp(){w3();ll Qz+Vh;H v;}G M us(){w3();M Qz+W1 Vh;v*=1000;if(Xk=='.'){IP++;M zl=100;Y2){v+=zl*W1 Vh;zl/=10;}}H v;}Xt fi(){w3()I Qz+Vh X Xk=='.'){IP++I f=0.1;Y2){v+=Vh*f;f*=0.1;}}H v;}Xj N;G ll L0,B;G J5>Qv;G Zh<ll>qO,j6,t3;G Zh<M>SR;G Zh<K>>x9,z8;Wj>lo,hi;Xt vu,qB;Y0 M sr Wi?0u:SR[J6*N+b]Yz Y sv Kw]&0x1FFFFu)*0.001 Yz Y rv Kw]X0*0.001 Yz Y w4(Y qP Jr qB==0?Jy:log(J vu+qP,V5));}Xt q4=Vr;Y0 Y t4(Y qP,Y qo,Y dG F qB==0)H Jy;if(qo>Vr||vu+qP+dG<Vr)H w4(qP+dG)-w4(qP)I x=dG*qo;if(x>=0.05||x<=-0.05)H w4(qP+dG)-w4(qP)Uy x*(Vr-x*(0.5-x*(Vr/3.0-x*0.25)))Yz Y w5(Y z Ub zc=z>-20.0?z:-20.0;zc=zc<Jy?zc:Jy;int32_t kg=(int32_t)(12102203.0f*(V6)zc+1064986823.0f);V6 r;Yr&r,&kg,Wb r)I v=z>-20.0?Qw)r:Jy;H z>=Jy?Vr:v;}Wk xy;G ll v8;G ll zw(Uw&p){ll yz=0,c=v8;L a:p){c+=j6[a]*yz;yz+=qO[a]J7 c;}Y3 m0(Uw&p,ll&Gi,ll&Ei){Gi=Ei=0;Yb+1<N Uk{M v=SR[Zr)U2*N+p[Vu];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y3 gf(Uw&p,Y&qP,Y&qI){ll Gi,Ei;m0(p,Gi,Ei);qP=(Qm;}Xt w6(Uw&p Ub qP,qI;gf(p,qP,qI)Uy w4(qP)-Qw)zw(p)/Qw)B-0.002*qI;}Wk q2(Uw&p F(S)p Z0!=N)W K>qy(N,-1);Wt;k++F U2<0||U2>=N||qy[U2]!=-1)W qy[U2]=k;}W6{if(qy[u]<Wm||qy[u]>Un)W L U6)if(qy[u]>=qy[v])W}Yf}Zt Data{S o,p;Y5 e,l;};G Data m1 P;Wj>y4;Xj v9=0;G Zh<Zo>pb,vz;W7 fj Yq Jr(pb[J6*v9+(b>>6)]>>(b&63))&1ULL Yz D fk Yq){E Zo*da=&vz[J6*v9],*ab=&pb[Zr)b*v9]V w=0;w<v9;++w)if(da[w]&ab[w])Yf W}W7 pc Yq Jr a!=b&&!fj(Uv&&J lo[a]+1,lo[b])<=U hi[a]+1,hi[b])&&!fk(Uv;Ji vc(){K>pd(N,0)V Z3 L U6)pd[v]++;y4.clear();K>st;W6 if(!pd[u])st.Zk u);Ys!st.Xc V1=st.Qc;st.pop_back();y4.Zk u)V U6 Js--pd[v]Qp)st.Qd V8 qQ=(N+63)/64;v9=qQ;Zh<Zo>fl(Zr)N*qQ,0),e8(Zr)N*qQ,0)V Hk[i]V U6){fl[Zr)u*qQ+v/64]|=Uj(v%64)V Kg)fl[Zr)u*qQ+w]|=fl[Zr)v*qQ+w];}}Xw Wc=y4[i]V u:z8[v]){e8[Zr)v*qQ+u/64]|=Uj(u%64)V Kg)e8[Zr)v*qQ+w]|=e8[Zr)u*qQ+w];}}pb=e8;vz=fl;T m2=[&](E Zh<Zo>&bs,S u){K>yy;L Kg){Zo x=bs[Zr)u*qQ+w];Ys x Z b=Xb(x);yy.Zk w*64+b);x&=x-1;}}H yy;}V round=0;round<4;round++){D kr=Zn L Hk[i];K>d=m2(fl,u)X d.Xc)C K>hs;Jg:d)hs.Zk X1);sort(hs.Z1,hs.Us)R qj=Un Zj Zu k=0;k<hs Z0 Uk qj=U qj,hs[k]-Vy(k+1)W5 qj<Un){Un=qj;kr=W8}}Xw Wc=y4[i];K>a=m2(e8,v)X a.Xc)C K>ls;L u:a)ls.Zk Wm);sort(ls.rbegin(),ls.rend())R qj=Vc Zj Zu k=0;k<ls Z0 Uk qj=J qj,ls[k]+Vy(k+1)W5 qj>Vc){Vc=qj;kr=W8}Y9!kr)Y1}}Wk nh(E Vb&pe,S zb,K>*yy=nullptr){K>pd(N,0)V Z3 if(!pe[u])L U6)pd[v]++;Zh<K>>w7(N+1);priority_queue<Qh>,Zh<Qh>>,greater<Qh>>>y5;T m3=Yp v,Wr F Vc<=k)y5.push({X1,v});Z5 w7[Vc].Qd;}V Z3 if(!pe[u]&&pd[u]Qp)m3(u,zb);Yh=zb;k<N Uk{Jg:w7[k])y5.push({X1,v});w7[k].clear(W5 y5.Xc)W T[h,v]=y5.top();y5.pop(W5 h<k)W if(yy)yy->Qd V w:x9[v]Js--pd[w]Qp)m3(w,k+1);}Yf}Uc fm,class gg>Wj>ks(fm pg,gg gh){K>ph(N),ez(N),xz;Vb pe(N)Qg){ph[v]=z8[v]Z0;++ez[X1];}Wt;K3 Z qk=0,ch=k Zj;ch<N;++ch){qk+=ez[ch]X qk>=ch-k+1)Y1}S qj=-1,zg=k?xz.Qc:-1;Y q9=-Z8 Qg F pe[v]||ph[v]||Vc>k||X1>ch||X1<k Vs x=pg(Hd X x>q9){qj=v;q9=x;}Y9 qj<0)H{};xz.Zk qj);pe[qj]=1;--ez[hi[qj]]V v:x9[
qj])--ph[v];gh(qj)J7 xz;}Wj>kh(E function<Y(S,S)>&pg Jr ks(pg,[]Vy{});}Wj>ja(Uw&ni){K>ji(N);Wt Uk ji[ni[k]]=k;H kh(Yp,Ug-Qw)ji[v];});}Xt vd=Vr;Y0 Y fn Yq Jr sv(Uv-0.002*vd*rv(Uv;}Xt zo(Ug U3==0?1e18:Qw)Uf/Qw)U3;}Zt cl{Zt qI{S to;Y fg;S u8;};Zh<Zh<qI>>g;K>nd,it;explicit cl(S n):g(n),nd(n),it(n){}Zx jy Yq,Y c){g[a].Zk{b,c,Vy g[b]Z0});g[b].Zk{a,0,Vy g[a]Z0-1});}D bfs(S s,S t){fill(nd.Z1,nd.Us,-1);nd[s]=0;K>q{s}Ki:Hm nd[K5]<0){nd[K5]=nd[q[i]]+1;q.Zk K5)J7 nd[t]>=0;}Y e9(S v,S t,Y f F v==t)H f;L&i=it[v];i<Vy g[v]Z0;i++){qI&e=g[v][i]X e.fg>V5&&nd[K5]==nd[v]+1 Ub d=e9(K5,t,U f,e.fg)W5 d>V5){e.fg-=d;g[K5][e.u8].fg+=d;H d;}}}H 0;}Y vv(S s,S t Ub f=0;Ys bfs(s,t)){fill(it.Z1,it.Us,0);Ys Y d=e9(s,t,1e300))f+=d J7 f;}Vb w8(S s){Vb pk(g Z0,0);K>q{s};pk[s]=1 Ki:Hm!pk[K5]){pk[K5]=1;q.Zk K5)J7 pk;}};Wj>vp(E Vb&m4){K>zh(N,0)V Z4 v++Js m4[v])U1)if(m4[u])zh[v]++;priority_queue<pair<Y,S>>pq;Xx)if(m4[v]&&!zh[v])pq.push({zo(v),-v});K>yy;Ys!pq.Xc Wc=-pq.top().Y6;pq.pop();yy.Qd V w:x9[v]Js m4[w]&&--zh[w]Qp)pq.push({zo(w),-w})J7 yy;}CW Wj>y6(W9){Vb v0(N,1)R kt=N;K>yy;Ys kt>0 Kl<qh){K>m5;Ww){D ok=W8 U1)if(v0[u]){ok=Zn Y1}if(ok)m5.Qd V8 y7=-1;Jg:m5)if(U3==0){y7=v;Y1}if(y7>=0){yy.Zk y7);v0[y7]=0;kt--;C}S m6=m5[0]V v:m5)if(zo(v)>zo(m6))m6=v;Vb A(N,0);A[m6]=1;Y ve=zo(m6),zl=1;Ww)zl+=Uf+ve*U3 V ra=0;ra<40;ra Km s=N,t=N+1;cl d(N+2)I qy=0;Ww Ub w=Uf-ve*U3 X w>0){d.jy(s,v,w);qy+=w;}Xl w<0)d.jy(v,t,-w)V u:z8[v]Js v0[u])d.jy(v,u,1e300);}Y f=d.vv(s,t)X qy-f<=1e-9*zl)Y1 Vb za=d.w8(s),qS(N,0)I sp=0,so=K6 gi=0;Ww&&za[v]){qS[v]=1;sp+=Uf;so+=U3;gi++O!gi||so<=0)Y1 Y nl=sp/so;if(nl<=ve*(1+V5))Y1 ve=nl;A=qS;}K>part=vp(A)V v:part){yy.Qd;v0[v]=0;kt--;}Y9 kt>0)Jg:vp(v0))yy.Qd Uy yy;Ji w9(Ku>&jj,X2,W9){Zh<ll>m7(N*N),m8(N)V Kh)Vv){ll ut=J 0LL,U3*j6[u]-qO[u]*Uf);m7[u*N+v]=ut;m8[v]+=ut;}Xu gj[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zj Y qg:gj F Zq>qh)Y1 T j7=m8;T q9=Yp zg,Ug fn(Hd/vd-qg*Y(j7[v])/B+0.04*Wa/N;}W0 gk=Yp u){Vv)j7[v]-=m7[u*N+v];}W0 xz=ks(q9,gk)X q2(xz))He"joint",Q6(xz)}Hf Wj>ma(E J5>&w,S n,Y sign){Xu INF=Z8;J5>u(n+1,0),v(n+1,0),mb(n+1);K>p(n+1,0),t5(n+1,0);Vb fo(n+1)V i=1;i<=n;i++){p[0]=i;S j0=0;fill(mb.Z1,mb.Us,INF);fill(fo.Z1,fo.Us,0);do{fo[j0]=1;S i0=p[j0],j1=Qe zj=INF;Xu*jz=&w[Zr)(i0-1)*n]V j=1;j<=n;j++Js!fo[j]Ub ku=sign*jz[j-1]-u[i0]-v[j]X ku<mb[j]){mb[j]=ku;t5[j]=j0 O mb[j]<zj){zj=mb[j];j1=j;}}Yn<=n;j++Js fo[j]){u[p[j]]+=zj;v[j]-=zj Ut mb[j]-=zj;j0=j1;}Ys p[j0]!=0);do{S j1=t5[j0];p[j0]=p[j1];j0=j1;}Ys j0)J7 p;}CW Wj>pl(Y&jb Z n=N+1;Xu gl=-1e7;J5>w(Zr)n*n,gl)Vf a++)L Qi<N;b++F!pc(Uv)C w[J6*n+b]=fn(Uv;}Xx F Vc==0)w[Zr)N*n+v]=J8(X1==W2)w[Zr)v*n+N]=0;}T p=ma(w,n,-1);K>fp(n)V j=1;j<=n;j++)fp[p[j]-1]=j-1;jb=0;Yy<n;a++)jb+=w[J6*n+fp[a]];K>gm(n,-1)W0 cm=[&](){fill(gm.Z1,gm.Us,-1)R c Q8 s=0;s<n;s++Js gm[s]<0 Z x=s;Ys gm[x]<0){gm[x]=c;x=fp[x];}c++J7 c;}R rb=cm();Ys rb>1 Ub qj=-Z8 R ba=-1,bb=-1;Yy<n;a++Ub wa=w[J6*n+fp[a]]V b=a+1;b<n;b++Js gm[a]!=gm[b]Ub g=w[J6*n+fp[b]]+w[Zr)b*n+fp[a]]-wa-w[Zr)b*n+fp[b]]X g>qj){qj=g;ba=a;bb=b;}}}V0(fp[ba],fp[bb]);rb=cm();}K>rc;L x=fp[N];x!=N;x=fp[x])rc.Zk x)Uy rc;}HX G M qd Q3;Zt Z32{S v;Z32(ll x=0):v(S(x)){}Jz ll(V3 v;}Jj qc{K>p,qy;Z32 PO[520],PP[520];M zt[512]={};ll qt=0,Gi=0,Ei=Qe qP=0,qI=0,qo=Vr;Zx pn(){qP=(Qm;qo=(vu+qP>=Vr)?(Vr/(vu+qP)):2.0 Qq jc(Uw&perm){p=perm;qy.Wu 0);Up;qt=zw(p);m0(p,Gi,Ei);pn()Qq zq(Yu,S c){V4<=c Uk{qy[U2]=k;PO[Vu=PO[k]+qO[U2];PP[Vu=
PP[k]+j6[U2];}Yh=J a-1,0);k<=c Uk mc(k)Qq mc(Wr V1=U2;zt[u]=k+1<N?qd[u][p[Vu]:0;}Y qF(V3 w4(qP)-Qw)qt*q4-0.002*qI V8 at(Wr V3(k<0||k>=N)?-1:U2;}Jj qx{S xs=0,a=0,b=0,c=0,u9=0,ya=0,j=0;ll dC=0;};Y0 Zx xh(Ye,Qx Z Yv=X3;S pa=Xn(a-1),x1=K9],xb=Q[b-1],y1=Q[b],yc=J9],nc=Xn(c+1);M o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Wq+(n2&qT)+(n3&qT))-Kx&qT))Qn)Ja);ll OA=Vk,PA=Vq,OB=Z2[c+1]Q4[b],PB=Yi[c+1]Jh[b];Ud=OB*PA-OA*PB Yz D qm(Jw=c-b+Ha(gn<=go){V4<b Uk L y:x9[Xg]Z q=Yk[y]X q>=b&&q<=c)W}}Z5{Yh=b;k<=c Uk L x:z8[Xg]Z q=Yk[x]X q>=a&&q<b)W}}Yf}W7 um(Jw=c-b+1;V4<b Jn+go>hi[Xg])W Yh=b;k<=c Jn-gn<lo[Xg])W H qm(Xz Yz Zx md(Yd Z*p=Uo+Va,x=Vz-Va,y=Ul-Vz,t P X x<y){Yr t,p,Yx*x)Qa(p,p+x,Yx*y);Yr p+y,t,Yx*x)Ut{Yr t,p+x,Yx*y)Qa(p+y,p,Yx*x);Yr p,t,Yx*y);}Hg)Yz Zx uu(Ye,Qx Qk;S Wh],a=Xn(p1-1),b=Q[p1+1],c=Q[p2-1],d=Xn(p2+1);M o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Wq+(n2&qT)+(n3&qT)+(n4&qT))-Kx&qT)+(o4&qT))Qn+(n4 X0)Ja+(o4 X0);ll OM=Z2[p2]Q4[p1+1],PM=Yi[p2]Jh[p1+1];Ud=(qO[y]-qO[x])*PM+qO[y]*j6[x]+OM*j6[x]-qO[x]*j6[y]-OM*j6[y]Yz D jk(Yc Qk,Wh]V z:x9[x]Z q=Yk[z]X q>p1&&q<=p2)W}L z:z8[y]Z q=Yk[z]X q>=p1&&q<p2)W}Yf}W7 kv(Yc Qk,Wh]X hi[x]<p2||lo[y]>p1)W H jk(Xz Yz Zx t6(Yd){V0(Q[Va],Q[X3]);Hg)Yz S y8(X2 F N<=1)H 1;Zo r=X6;M hi32=W1(r Ua,lo32=W1 r;S lim=(lo32<3435973837u)?U W2,12):(W2)Uy 1+Vy(((Zo)hi32*W1 lim)Ua;}G Zh<K>>ze;Wj>yb,jl;Xt v1 P,vf P,qs Q3,ka,me,pr;Xj zx;Xt cn Q3,rd;G ll gp Q3;Xj gq P,fr P;Y3 mf(){W6{S l=0,n=0;ll a P;Xx)if(u!=v F fj(Wn||X1<=Wm)++l;Xl!fj(v,u)&&Vc<Un)a[n++]=U3*j6[u]-qO[u]*Uf;}sort(a,a+n);ll*p=gp[u];p[l]=0;Yb<n;K3)p[l+Vu=p[l+k]+a[k]R x=gq[u]=J l,Wm),y=fr[u]=U l+n,Un);ll ki=*min_element(p+x,p+y+1);Yh=x;k<=y Uk U2-=ki;}W6 Xx Z l=J gq[u],gq[v]-1),r=U fr[u],fr[v]-1)X l>r){cn[Vw=1e5;C}T f=Yp k Jr gp[u][k]+gp[v][Vu;};Ys l<r Z m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Z5 r=m;}cn[Vw=q4*f(l);}}Y3 kj(Y t){ka=.72;me=.55;pr=.48;zx=4;L Kh)Vv)qs[Vw=pc(Wn?sv(Wn*t-Jk(Wn-rd*cn[Vw:-1e9;L jm=0;jm<zx;Kv,Y6=qj;Yn<N;++j Ub q=jm%2?qs[j]Hn[j]X q>qj)Y6=qj,qj=q;Xl q>Y6)Y6=q O qj<-10)qj=J8(Y6<-10)Y6=qj;Y&x=jm%2?vf[i]:v1[i];x=.55*x+.45*(me*Y6+(1-me)*qj Hf}Y3 kw(Ye){L jm=0;jm<2;Kv;Yn<N;++j F Yk[jm%2?i:j]==1+Yk[jm%2?j:i]Vs q=jm%2?qs[j]Hn[j];qj=J q,qj)O qj<-10 Vs&x=jm%2?vf[i]:v1[i];x=(x+qj)*.5;}}}Y3 xl(){ze.Wu{})Vf++a W3&jz=ze[a]V Qi<N;++b)if(pc(Uv)jz.Zk b)R qk=U 24,S(jz Z0));partial_sort(jz.Z1,jz.Z1+qk,jz.Us,Yp x,S y Jr qs[a][x]-ka*vf[x]>qs[a][y]-ka*vf[y];});jz.Vl(qk);}yb.assign(Zr)N*24,0);jl.Wu 0)Vf++a){jl[a]=Vy ze[a]Z0;J0(ze[a].Z1,ze[a].Us,yb.Z1+J6*24);}}Zt y9{S ql P[16];Zl char wb P[16][16],j2 P[16];Zx uv(){Xw)Yn<qk;j Km n=0;Yb<qk Uk if(ql[i][k]>=0&&ql[i][k]!=ql[Uh)wb[Uh[n++]=k;j2[Uh=n;}}S wc(S i,S j,Zl wd Z n=j2[Uh;H n?wb[Uh[(wd*n)>>8]:j V8 qk=0,j8=Qe v2[16]{};Zx gr(Ye,Y ps F qk==16 Z co=0,gs=-1,ft=K6 hit[16]{};Wt-1;K3 W3 jz=ql[Xg];Yn<16;j++)hit[j]+=jz[j]==Q[Vu;}Z7<16;i++F hit[i]>gs)gs=hit[i],co=i;if(v2[i]<v2[ft])ft=i;}j8=gs*10>=N*9?co:ft;if(ps<v2[j8])H;}v2[j8]=ps;Vx)ql[Kn][j8]=Xn(Jt);j8=(j8+1)&15;qk=U qk+1,16);uv(Hf;G y9 qi;Xj zn P,zr P;Xj we P,jo P,na;Xj re,yd;Xt rg,kb;Y3 vg(Ka F N<4)H;Xt ev P,fu P;Z7+1<N;++i Z a=Kn,b=X4+1];ev[i]=sv(Uv*Xs Vp(Uv R fv=0;Yn<Xv;j++)fv+=qi.ql[a][j]==b;we[a]=fv;ev[i]+=rg*(Vi+40*Xs)*fv/16.;fu[i]=ev[i];}na=0;we[Q.Qc]=0;Yn<N;j++Js we[j]<re)jo[na++]=j;S rh=((W2)*58)/100;V9(fu,fu+rh,fu
+(W2))I thr=fu[rh]R zb=0;Vx F Jt==N||ev[i]<thr||i-zb+1>=16||!Y8(16)){Yh=zb;k<=i;K3){zn[Xg]=i-k+1;zr[Xg]=k-zb+1;}zb=Jt;}}}Xj ye P,x0=0;Xt m9 P;Y3 pt(Ye){G pair<Y,S>xo P;S n=0;Yb+1<N;K3 Z a=Xg,b=Q[Vu I v=sv(Uv*Xs Vp(Uv;xo[n++]={v-J v,m9[a])-pr*vf[b],a};}x0=J 1,U n,N/10));V9(xo,xo+x0-1,xo+n);Z7<x0;++i)ye[i]=xo[i].Y6;}Wk kx(Ka,Qx,Zl qe=0){Zo r0=X6;M b0=W1(r0 Ua,b1=W1 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)Z x=Vy(((Zo)b1*W1 N)Ua,y;{Yw xb=Yk[ye[((b1 Ws)*W1 x0)Ws]],msk=-Vy((x0!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yw px=Q[x];E M cs=U qe?qe:24u,W1 jl[px]);Zo r1=X6 R yf=J8(qe Kp&&(r1 Ua<1073741824u Wc=qi.ql[px][Y8(Xv)U8 y=X5;}Xl!cs||W1(r1 Ua<687194767u)y=Vy(((Zo)W1 r1*W1 N)Ua;Z5{M k1=1u+W1(((Zo)W1 r1*cs)Ua R ta=yb[Zr)px*24+Y8(Vy k1)];y=Yk[ta&0xFFFF];yf=ta Ws O Wy Zo r2=X6 R glim=(qe||W1(r2 Ua<2576980378u)?U 6,N):N;S vh=1+Vy(((Zo)W1 r2*W1 glim)Ua Ju lt=x<y;D sd=(r2&1ULL)!=J8(yf&&((r2>>40)&3ULL))sd=(yf==2)X qe&&((r2>>42)&7ULL)<3ULL Z clen=sd?zn[Q[y]]:zr[px];vh=clen V8 a1=sd?x+1:K4,x-vh+1),b1p=sd?y:x+1,c1=sd?U W2,y+vh-1):y-1;S b2=sd?U x,y+vh):J y+1,x-vh+1);V2=0;Va=lt?a1:y;Vz=lt?b1p:b2;X3=lt?c1:x;xh(Xz;Yf}if(N>=3&&b1<1073741824u Z p1=Y8(N),d=1+y8(qv),p2=p1+d;if(p2>=N)W V2=1;Va=p1;X3=p2;Vz=-1;uu(Xz;Yf}M rl=W1(X6 Ua R x8=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)x8=4+Y8(5)R d=y8(qv),i=Y8(N)Ju fw=(X6&1ULL)!=0;V2=0;Va=fw?i:i-d;Vz=fw?i+x8:i;X3=fw?i+x8+d-1:i+x8-Ha(Va<0||Vz<=Va||X3<Vz||X3>=N)W xh(Xz;Yf}W7 four(Ka,Qx,S qp,S wf){Zo r=X6 R x=Y8(N),y X(r&7)<2&&x0)x=Yk[ye[Y8(x0)]]R u=Q[x]X(r&24)&&Kq)y=Yk[yb[24*u+Y8(1+Y8(U 12,Kq)))]Xo];Xl(r&32)Kp Wc=X8[Y8(Xv)U8 y=X5 Ut y=Y8(N)X Wy Yu=U x+1,y),c=J x+1,y)R p=1+Y8(qp),q=1+Y8(qp)X(r&192)Qp)p=zn[Q[y]],q=zr[u]X((r>>12)&15)<(Zl)wf)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Ut b=a+p,d=c+q;if(a<0||b>=c||d>N)Ky;m.j=c;T cp=Ve Z x=Xn(i-1),y=Xn(j-1),v=Xn(i),w=Xn(j)Ho(y,w),t=sr(x,w)Hp;};cp(a,c);cp(b,d);Ud=(Z2[d]Q4[b])*(Yi[c]Jh[a])-(Yi[d]Jh[b])*(Z2[c]Q4[a]);Yf}W7 wg(Yc Ql;V4<b Uk Jg:x9[Xg]Js X5>=b&&X5<d)W Yh=c;k<d Uk Jg:z8[Xg]Js X5>=b&&X5<c)W Yf}W7 fx(Yc Ql;V4<b Jn+d-b>hi[Xg])W Yh=c;k<d Jn+a-c<lo[Xg])J4 vw=d-c-(b-a)X vw)Yh=b;k<c Jn+vw<lo[Xg]||k+vw>hi[Xg])W H wg(Xz;}Y3 t7(Yd Ql;S wh P;T p=Uo;J0(p+a,p+b,wh);J0(p+c,p+d,Kf)Qa(p+a+(d-c),p+b,(c-b)*Yx);J0(wh,Kf,p+d-(b-a));J0(Kf,Kf+(d-c),p+a);s.zq(a,d-1)Yz D jd(Yc Jr V2==2?fx(Xz:V2==0?um(Xz:kv(Xz Yz Zx xd(Yd F V2==2)t7(Xz;Xl V2==0)md(Xz;Z5 t6(Xz Wp Yz Y je(Yc,S fy,Y qg=Vr F fy==0)H-Qw)Ud*q4;Xu v=t4(s.qP,Xs,Qw)Wd*0.001)-qg*Qw)Ud*q4-Qw)We*2e-6;H(Um+Ud>B&&Ud>0)?-Z8:v;}Xt pw(Ka,S fy Ub uw=K6 gi Q8 it=0;it<4000&&gi<600;it++){Q0,fy)X d<0&&isfinite(d)){uw+=-d;gi++;}}H gi?(uw/gi)/0.9:1e-6;}G qc xp;Xt xt=-Z8;Y3 qn(Ye F Um>B)H;Y f=s.qF(W5 f>xt){xt=f;xp=s;}}Y3 wi(Zw,X2,W9){qc py=s;Y T0=pw(s,qv,0),qM=T0,zy=Vr/qM,zb=Zq Zj long it=0;Um>B;it++F(it&255)Qp Ub t=Zq Jb/J 1e-9,qh-zb);qM=T0*pow(1e-4,q5);zy=Vr/qM;}Q0,0)X d<0&&Wa>=w5(d*zy)Qr!jd(Xz)C xd(Xz X Um<py.qt)py=s;}s=Q6(py);}Zt qb{G Xa qz=1000000;D xq=Zn S q6=0,qr P={},qR[520],zv P Kr)Y5 nj[528]{},nk[528]{},qs[528]{};Zx gt(Ye){Wt;K3 Z&w=zv[Xg];w=Xr w+(qR[k]?2:-1),4,20);}jc(s);Wt;Hq];q6=qr[N];}Xj qw(S v,Wr Jr J{0,Vc-k,k-X1})Qq v3(Ye,Wr Wc=Xg;nj[k]=Vc-k;nk[k]=k-X1;qs[k]=zv[v];qR[k]=qs[k]*qw(v,k)Qq jc(Ye){Wt;K3)v3(s,k)V8 q7(E Qx V3 q6?qr[Ul]-qr[Va]:0 V8 mg Yq,S e)E{G E VH id=Ui,7,8,9,10,11,12,13,14,15};VH uw{},bad{}W0 mh=[](E Y5*p)AL{VH K0
}V r=0;r<2;r++){E Xh sh=r?a-b:e-b;Yw to=r?e:b;L i=r?b:a;i<to;i+=16){VH x=mh(nj+i)-sh,y=mh(nk+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<Xh(to-i);bad|=d>8;uw+=d*mh(qs+i)O!gu(bad))H qz O gu(uw))H 0;VI t=(Jl uw<<16 Ws)+(Jl uw Ws)Uy t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qH=Xh __attribute__((__vector_size__(16)));Uc mi>D gv(S z3,S to,S sh,S&zd,mi&jp)E{if(z3>to)Yf S i=z3;G E qH id=Ui,7};qH uw{},y7{}W0 mh=[](E Y5*p){qH K0}Zj;i<=to;i+=8){qH x=mh(nj+i)-Xh(sh),y=mh(nk+i)+Xh(sh);qH d=x>y?x:y;d=d>y7?d:y7;if(i+7>to)d&=id<=Xh(to-i);qH vi=d>Xh(8)X __builtin_memcmp(&vi,&y7,Wb vi))W uw+=d*mh(qs+i);}zd+=uw[0]+uw[1]+uw[2]+uw[3]+uw[4]+uw[5]+uw[6]+uw[7]Uy!jp(zd);}Uc mi>S zj(Yc,S pz,mi jp)E{if(xq)H 0;E Yg=X3;if(V2==2 Z j=m.j,d=c+1,z=-pz X!gv(a,b-1,d-b,z,jp)||!gv(j,c,a-j,z,jp)||!gv(b,j-1,d-j-b+a,z,jp))H qz;H z O V2 Z Vd[c],u=qw(x,c),v=qw(y,a)X J Wn>8)H qz;H qs[a]*u+qs[c]*v-qR[a]-qR[c]O nk[a]+c-b+1>8||nj[b]+b-a>8)H qz;Yw z=mg(a,b,c+1)Uy z==qz?z:z-pz Qq kk(Yc,S zd F xq)H;Yw cq=q6;q6+=zd;E Yu=Va,c=X3;if(V2==1){v3(s,a);v3(s,c)Ut V4<=c;K3)v3(s,k)X q6){Yh=cq?a:0;k<=(cq?c:W2);Hq]X cq&&zd)Yh=c+2;k<=N Uk qr[k]+=zd;}}};Xt ri;G Xu wj=0.253,rj=1.29,mj=1.16;G Xu drop=2.4;Y3 fz(Ye,S u Z i=Ux,qk=Qe r=1./(V7)I xo[24],zl=0.002+100.0*Xs;S*jz=yb.data()+24*u;Jg:ze[u]Z j=X5,p=Xn(j-1)I mc=sv(Wn*Xs Vp(Wn,lost=sv(p,v)*Xs Vp(p,v)R dv=Ue(v,i+(i<j)),du=Ue(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z2[j]Q4[Jt],pm=Yi[j]Jh[Jt];dCv=U3*pm-Uf*om;dCu=om*j6[u]-pm*qO[u]Ut{ll om1=Z2[Jt]Q4[j+1],pm1=Yi[Jt]Jh[j+1],om2=Z2[i]Q4[j],pm2=Yi[i]Jh[j];dCv=om1*Uf-pm1*U3;dCu=qO[u]*pm2-j6[u]*om2;}Y rk=zl*U 0.5,0.06*dv)+Xr 0.65*Y(dCv)Hj)I rn=zl*U 0.5,0.06*du)+Xr 0.65*Y(dCu)Hj)R ta=((rk<=rn?2:1)<<16)|v;Y tb=p<0?0:lost-v1[p]I q9=mc-ri*cn[Vw-pr*tb-(1-pr)*vf[v]*ka-U rk,rn)-zl*(0.25*abs(i-j)/N)X p>=0)q9-=kb*zl*(we[p]/16.0)X v==ze[u].Xe())q9+=.35*zl;Y z=mc*r,reg=z-(vf[v]+v1[u])*r,di=abs(Jt-j),ro=r*cn[Vw I pu=dCu*(r*q4),pv=dCv*(r*q4)I p3=Xr U pu+.1*du,pv+.1*dv),-1.,3.)I jh=.29*U 8.,.2*U du,dv))-.74*Ko.2*du)-.54*Ko.2*dv)I jq=1.9*z+3.02*reg-1.16*J 0.,reg)-1.18*tb*r-1.37*Ko ro);jq+=jh-.4*U 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==ze[u].Xe());jq-=rj*(p>=0?we[p]/16.:0.);jq-=mj*(.39*Xr pu,-1.,3.)+.25*Xr pv,-1.,3.)-.24*Xr U pu,pv),-1.,2.)+.71*p3+.51*Xr p3,0.,2.));q9=(1.-wj)*q9*(r*4.9)+wj*jq-drop*(Jt==j)R k=qk++;Ys k&&xo[k-1]<q9){xo[k]=xo[k-1];jz[k]=jz[k-1];--k;}xo[k]=q9;jz[k]=ta;}}Xt ky(Ye Ub uw=Jy;Vv)uw+=abs(Y(U3)*Yi[N]-Y(Uf)*Z2[N])*q4;H Xr 0.003*N/(uw+0.1),0.45,4.0);}Xj p4 P[32],f4[25][32];Y3 f5(S u,Zl sh Z cs=U sh,(Zl)Kq);Z7<32;++i Z h=f4[cs][i];p4[u][i]=cs?yb[u*24+h]:u;}}Y3 f6(Zl sh){Z7<=N;i++)qd[i][N]=qd[N][i]=0;Yh=1;k<=24;K3 Ub rp=0,g=K6 j Q8 i=1;i<=k;++i)g+=Vr/i;Z7<k;++i){rp+=g/k;g-=Vr/(Jt);Ys j<32&&(j+.5)<32*rp)f4[k][j++]=i;}}L Kh){f5(u,sh)Qg)qd[Vw=(sr(Wn&Xq+((sr(Wn X0<<19);}}Xj f7=2,GAP=6,f8=3;W7 rq(Ka,Qx){Zo r=X6 R u=Uz Zo(M(r))*N)Ua X S(r>>Kj(r Ws Xo)*na)Ws];Xl(r&3)Qp&&x0)u=ye[((r Ws Xo)*x0)Ws]R id=0,x=Ux,e=p4[u][(r>>35)&31]R v=e Xo;if(Uz r>>47)&7)<f7 Kp){id=((r>>56)*Xv)>>8;v=X8[id]X v<0||Xn(x+1)==v){id=qi.wc(u,id,(r>>4)&255);v=X8[id U8}e=v V8 y=X5 X Wy D zh=x<y;D za=((e Ws)&&((r>>40)&3))?D(e X0:D(r>>42&1)R vh=1+Uz(r>>50 Xo)*GAP)>>14)X Uz r>>43)&7)<f8)vh=za?zn[v]:zr[u];{if(za?(x+S(zh)<Vc-8||x+S(zh)>X1+8):(y-S(zh)<Wm-8||y-S(zh)>Un+8))W Y9!(e Ws)&&f7>S(r>>47&7)Kp Z cr=id;vh=Ha(za){Ys y+vh<N&&qi.ql[Q[y+vh-1]][cr]==Q[y+vh
])++vh Ut{Ys x>=vh&&qi.ql[Q[x-vh]][cr]==Q[x+1-vh])++vh;}}S z=za?y+vh:x+1-vh;Yu=Va=zh?U x+1,K4,z)):y;S b=Vz=zh?(za?y:x+1):U x,J y+1,z))R c=zh?J y,U N,z)):x+1;X3=c-1;S i=a?K9-Jo,j=Q[b-1],k=J9-1],A=K9],qR=Q[b],qS=c==N?N:J9];M g=qd[i][qR]+qd[j][qS]+qd[k][A],h=Vj[i]+Vj[j]+Vj[k];Wd=S(g&Yt-S(h&Yt;We=S(g Wf-S(h Wf;Ud=(Z2[c]Q4[b])*(Vq)-(Yi[c]Jh[b])*(Vk);Yf}Xj v4 P[6],xc P,np;Xt rs,j3;G Y5 kc Q3;Y0 S p5(Ye,Yu,S c V1=K9-1],v=J9-1],Vd[c]Uy kc[u][y]+kc[v][x]-kc[u][x]-kc[v][y];}Y3 wk(Ye,S u Z a=Ux+1,n=0,k[6]X a<N)L z=0;z<Kq;z Km b=Yk[yb[24*u+z]Xo]R d=abs(b-a)X!b||d<2 Xd v=Q[b-1],Vd[b]R A=Ue(x,b)+Ue(y,a)R B=Ue(u,b-1)+Ue(v,a-1)R g=p5(s,Uv-S(rs*28000*Qw(d)/N+.16*U 9,U A,B)))W5 n>=6&&g<=k[5]Xd t=U n,5);Ys t&&k Ks<g)k[t]=k Ks,v4[u][t]=v4[u]Ks,--t;k[t]=g;v4[u][t]=y;n=U 6,n+1);}xc[u]=n Yz D rt(Vo&r,Qx,S qp,S wf V1=Xf(N),x=Ux+1 X!xc[u]||x>=N)J4 y=Yk[v4[u][Xf(1+Xf(xc[u]))]]X x>y)V0(x,y)X!x||x+1>=y)W Yu=0,b=0,c=0,d=Qe qj=-1e99;Yn<np;j++){Zo w=U0 R i=1+Uz(w Ua*qp)Ua R k=(w&15)<(Zl)wf?i:1+Uz(w>>8 Xo)*qp)Ws)R A=x-(w&16?i:0),qS=y-(w&16?k:0),B=A+i,qR=qS+k X!A||A<0||B>=qS||qR>=N Xd f=w&16?p5(s,A,qS):p5(s,B,qR);ll qt=(Z2[qR]Q4[B])*(Yi[qS]Jh[A])-(Yi[qR]Jh[B])*(Z2[qS]Q4[A])I q=f-qt*j3;if(q>qj)qj=q,a=A,b=B,c=qS,d=qR,Ud=qt O!a)Ky;m.j=c;T jy=Ve Z x=Qy,y=Q[j-1],v=Kn,w=Q[j]Ho(y,w),t=sr(x,w)Hp;};jy(a,c);jy(b,d);Yf}Xt p6[4096];Xj f9,bc;W7 fan(Vo&r,Qx,Xy ru,Y&zz){Zo a=U0,b=U0 R u=Uz Zo(M(a))*N)Ua X S(a>>Kj(a Ws Xo)*na)Ws];Xl!(a&3)&&x0)u=ye[((a Ws Xo)*x0)Ws]R i=Ux+1,e=p4[u][a>>35&31],v=e Xo;if(S(a>>46&7)<f7 Kp){v=X8[(a>>56)*Xv>>8 U8 e=v V8 j=X5 X i==j||i-1==j)W D za=e Ws&&(a>>40&3)?D(e X0:D(a>>42&1)X za?Ue(v,i-(i>j))>8:Ue(u,j-(i<=j))>8)J4 x=i==N?N:Kn,y=!j?N:Q[j-1];ll q=Z2[j]Q4[i],p=Yi[j]Jh[i]I qL=q4*qg*p,qE=q4*qg*q;S vh=S(a>>43&7)<f8?(za?zn[v]:zr[u]):1+Uz(a>>50)*bc)>>14)R mn=i<j?(za?j+1:0):j+1,mx=i<j?(za?N:i-1):i-Ha(mn>mx)W Wr=za?U mx,j+vh):J mn,i-vh);M l=qd[Vw,h=Vj[u]+Vj[y];Xu zl=Xs*Vi;Y th=1/zy,qj=K6 bd=-1;U7<f9;t Km w=k+(za?t:-t)X w>mx||w<mn)w=za?mn+t-1:mx-t+Ha(w<mn||w>mx)Y1 S o=w?Q[w-Jo,d=w<N?Q[w]:N;M ge=l+qd[y][d]+qd[o][x],pz=h+Vj[o]R dg=S(ge&Yt-S(pz&Yt,dr=S(ge Wf-S(pz Wf I xu=p6[b&Jd]*th;Y z=ru+dg*zl-dr*2e-6-(Z2[w]Q4 Qs*qL+(Yi[w]Jh Qs*qE+xu;if(z>qj){qj=z;zz=xu;bd=w;Wd=dg;We=dr;Y1}b>>=12 O bd<0)W k=bd;Va=U{i,j,k});X3=J{i,j,k})-1;Vz=i+j+k-Va-X3-1;Ud=(Z2[k]Q4 Qs*p-(Yi[k]Jh Qs*q;Yf}Xj wl,yg;Wk lift(Yd,qb&w,Y xu,X7,RNG&r Z Yv=Ul;D q0=b-a<c-b;if(U b-a,c-b)>4||c-a<3)W Zo t8[8]={}W0&jz=q0?vz:pb;T jy=Yp v W3*p=&jz[v9*v]V z=0;z<v9;z++)t8[z]|=p[z];}R l=q0?b:a,h=q0?c:b;Yh=q0?a:b;k<(q0?b:c)Uk jy(Xg)R p P,t P,n=0,f=0;D be=yg&&Xf(16)<yg;S kl=-1;L d=0;d<h-l;d Km k=q0?l+d:h-d-1,x=Xg;D bg=t8[x>>6]>>(x&63)&1 X!bg&&be&&k==kl){bg=W8 jy(x)O bg F n>=wl)W t[n++]=x;if(be&&((q0?zn[x]:zr[x])>1))kl=k+(q0?1:-1)Ut p[a+f++]=x O!n||!f)W if(q0){J0(Q7+a,Q7+b,p+a+f);J0(t,t+n,p+c-n)Ut{Je(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);J0(Q7+b,Q7+c,p+a+n)V8 dg=0,de=0,zj=-Jv,u=Xn(a-1),v=u;ll po=Z2[a],dc Q8 i=a;i<=c;i Km x=i==c?Xn(c):p[i],y=Xn(i);M j=sr(u,x),k=sr(v,y);dg+=S(j&Xq-S(k&Xq;de+=S(j X0-S(k X0;u=x;v=y;if(i==c)Y1 S d=Ue(x,i)X d>8)W zj+=d*w.zv[x];dc+=(po-Z2[Yk[x]])*j6[x];po+=qO[x]O Um+dc>B||dg*Vi*Xs-de*2e-6-qg*dc*q4+xu<=qa*zj)W J0(p+a,p+c,Q7+a);s.zq(a,c-1);Um+=dc;s.Gi+=dg;s.Ei+=de;s.pn();w.kk(X9,zj);Yf}Xt ux[65536],ct,uy;Xj rw,cu;Wk bh(Vo&r,Qx,Xy qa,Y&zz Z a=(x0&&Xf(4)Qp)?(Yk[Qt]+1)%N:Xf
(N)R x8=U N-a,Xf(16)<cu?zn[K9]]:1+Xf(rw))R b=a+x8,Vd[b-1],ne=0,nf=N-x8;L i=a;i<b;i++V1=Kn;ne=J ne,Wm-i+a);nf=U nf,Un-i+a)V v:z8[u]Js X5<a)ne=J ne,X5+1)V U6)if(X5>=b)nf=U nf,X5-x8)O ne>nf)J4 l=Xn(a-1),h=Xn(b)W0 q9=Ve){M z=sr(i,j)Uy S(z&Xq*Xs*Vi-S(z X0*2.e-6;}I ka=Kb*(Vq),cv=Kb*(Vk)I c0=q9(l,x)+q9(y,h)-q9(l,h)-ka*Z2[a]+cv*Yi[a];Zl zs=U0 Xo;Y qM=ct/zy,ss=K6 qy=-1;Y qj=c0+qM*uy*ux[U0 Xo]-U 2.e-3,qa*8);Yh=ne;k<=nf+x8;k++F(k>=a&&k<=b)||(k<a?k:k-x8)<ne||(k<a?k:k-x8)>nf Xd i=Xn(k-1),j=Xn(k)I z=q9(i,x)+q9(y,j)-q9(i,j)-ka*Z2[k]+cv*Yi[k]I nx=ux[(zs+k)Xo]*qM;if(z+nx>qj)qj=z+nx,qy=k,ss=nx O qy<0)W Va=U a,qy);X3=J b,qy)-1;Vz=qy<a?a:b;xh(Xz;zz=J 0.,ss);Yf}Xj gw,mk P[12],nr P;Y3 z4(){Xx Z n=Qe ji[12]V Z3{if(qs[Vw<-1e6 Vs x=qs[Vw-ka*v1[u]R t=U 11,n)X n==12&&x<=ji[11])C Ys t&&x>ji Ks)ji[t]=ji Ks,mk[v][t]=mk[v]Ks,t--;ji[t]=x;mk[v][t]=u;n=U 12,n+1);}nr[v]=n;}}Xj p7;Xt km,xe,p8;Xt td,bj,bk,z9;G array<ll,3>bl[24];Xj zf;Xj gx,p9;Xt te;Xj nq Q3;Xj cw,bm;Uc qM,class qH>AL Y0 Zx swing(qM*A,S x,S y,S Vg,S Y6){qM t[528];Yw n=x+y,qQ=32/Wb(qM)W0 zz=[](qM*to,E qM*z3,S n,qM jy)AL{S i=0;qH v Zj;i+qQ<=n;i+=qQ){Yr&v,z3+i,32);v+=jy;Yr to+i,&v,32)O i<n F n>=qQ){Yr&v,z3+n-qQ,32);v+=jy;Yr to+n-qQ,&v,32)Ut for(;i<n;i++)to[i]=z3[i]+jy;}};zz(t,A,n,0);zz(A,t+x,y,Vg);zz(A+y,t,x,Y6)Yz Zx wm(Hh Qx,S zd F w.xq){xd(Xz;H;}E Yu=Va,x=Vz-a,y=Ul-Vz,n=x+y,e=a+n,q=U x,y)R*p=Uo X q<=4){G Q5 id=Ui,7};G E VS is=Ui,7}Ju up=x<=y;Yw l=n-q,z3=up?q:-q,Vg=up?0:q,e0=a+(up?l:0),take=up?a:Vz;Yw dO=up?S(Z2[a]Q4[Vz]):S(Z2[e]Q4[Vz]),dP=up?S(Yi[a]Jh[Vz]):S(Yi[e]Jh[Vz])R t9[4];Yb<q Uk t9[k]=p[take+k]R*E TO=(S*)Z2+1,*E TP=(S*)Yi+1;T vw=Yp o)AL{Yw k=a+Vg+o;Q5 in=id<l-o;E VS is2=is<Xh(l-o)W0 bn=Yp*A,S jy)AL{VI v,w;Yr&v,A+k+z3,32);Yr&w,A+k,32);v=in?v+jy:w;Yr A+k,&v,32);}W0 gy=[&](Y5*A,S jy)AL{VS v,w;Yr&v,A+k+z3,16);Yr&w,A+k,16);v=is2?v+Xh(jy):w;Yr A+k,&v,16)Uy v;};bn(p,0);bn(TO,dO);bn(TP,dP);gy(w.nj,z3);gy(w.nk,-z3);gy(w.qs,0);}X up)L o=0;o<l;o+=8)vw(o);Z5 L o=(l-1)&~7;o>=0;o-=8)vw(o)R uo=TO[e0-1],up2=TP[e0-1];Yb<q Uk{Yw v=t9[k],z=e0+k;E T&f=m1[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.nj[z]=f.e-z;w.nk[z]=z-f.l;w.qs[z]=w.zv[v];}V4<e Uk Yk[U2]=k Ut{S*z=p+a,t P X x<y){Yr t,z,Yx*x)Qa(z,z+x,Yx*y);Yr z+y,t,Yx*x)Ut{Yr t,z+x,Yx*y)Qa(z+y,z,Yx*x);Yr z,t,Yx*y);}ll o=Z2[a],r=Yi[a];V4<e;k++Wc=U2;T&z=m1[v];X5=k;Z2[Vu=o+=z.o;Yi[Vu=r+=z.p;w.nj[k]=z.e-k;w.nk[k]=k-z.l;w.qs[k]=w.zv[v];}}S cq=Hb;Hb+=zd;if(cq||Hb Z zb=cq?Jm[a]:0;V4<e;k+=8){VS u,v,c;Yr&u,w.nj+k,16);Yr&v,w.nk+k,16);Yr&c,w.qs+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Q2(u,VI);Yr w.qR+k,&d,32);}V4<e Uk Jm[Vu=zb+=w.qR[k]X Hb F!cq)fill(Jm+1,Jm+a+1,0)X!cq)fill(Jm+e+1,Jm+N+1,zb);Xl zd)Yh=e+1;k<=N Uk Jm[k]+=zd;}Y9 Va)s.mc(Va-1);s.mc(Va+y-1);s.mc(X3)Wp;}Zt uz{S z5 P[16],j8=0;D jo=Zn Zx jf(){W6 Vm(z5[u],16,-1)V Z3 U7<Xv;t++Wc=X8[t]X v>=0)z5[v][t]=u;}}Zt gz{S i,j,k;}R rx(Ye,S g,gz*vx,S e4 F!jo||Xv<4)H 0;Yw u=Q[g-1],v=Q[g]R m=0,l=0,r=0,pz[4],yy[4],t=j8;T g0=Ve,Wr F i<j?(k<i||k>j):(k>j&&k<i))vx[m++]={i,j,k};}X++j8>=Xv)j8=0;T jy=Ve,S t Z a=Qy,b=Q[j]R h=i-1,k=j+1;h=K4,i-zr[a]),k=U N,j+zn[b]);g0(i,j,k);g0(i,j,h);};Xa nt=2;L z=0;z<Xv;z++){t=(t+1==Xv?0:t+1)R a=z5[v][t],b=X8[t]X a==u||b==v Xd i=a==-1?-1:Yk[a]+1,j=b==-1?-1:Yk[b]X i==-1&&j==-1)C D p=l<nt&&a!=-1&&i!=g+1,q=r<nt&&b!=-1&&j+1!=g;L x=0;x<l;x++Js pz[x]==a)p=Zn L x=0;x<r;x++Js yy[x]==b)q=false X(p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)g0(g,
j,i)X p){pz[l++]=a;jy(i,g,t)O q){yy[r++]=b;jy(g,j,t)O l>=nt&&r>=nt)Y1}H m;}}xf;Zt Tide{S at=2048,ry[32768]R jf(ll c,ll g,ll e)E{Zo t=c*Jq+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;H t>>49;}D bo(Yc,Y kz V3 at-ry[jf(Um+Ud,s.Gi+Wd,s.Ei+We)]<=32 Qq jr(Ye){ry[jf(Um,s.Gi,s.Ei)]=++at;}}un;Xj ua[24][3],u0[24][3];Zt Relief{Y zm=0,ml=0,zu,js,k2,ki=0,rr[506],bb[506];V6 rf[506],bf[506];Zx jc(){zm=0 Qq kk(Ye,Y q5){zu=Vi*Xs;js=V7 I j7 P;Vn(v1,N,rr);Vn(vf,N,bb);rr[N]=bb[N]=-1e9;Wt-1;Kd,v=Q[Vu;Zl e=Vj[u];j7[k]=v1[u]+vf[v]-(e&Yt*zu+(e Xm V8 x=W2-J 1,N/32);V9(j7,j7+x,j7+W2)I h=j7[x]+.035*js X!ki)ki=h;Z5 ki+=.22*(h-ki);ml=J.03*js,ki);zm=.855;zm*=Xr.958-q5,0.,.16)*6.25;k2=.70*js;L u=0;u<=N;u++)rf[u]=V6(rr[u]-ml),bf[u]=V6(bb[u]);}Zz V6 e5(S u,S v,M e)E{Y z=rr[u]+bb[v]-(e&Yt*zu+(e Xm;H V6(zm*Xr z-ml,0.,k2));}Zz Y tf(S x,S y,S z,S A,S B,S qS,M e,M f,M g,M h,M i,M j V3 e5(x,B,e)+e5(y,qS,f)+e5(z,A,g)-e5(x,A,h)-e5(y,B,i)-e5(z,qS,j);}Zz Y jy(Yc)E{if(!zm||V2)H 0.;Yg=X3;S x=a?K9-Jo,y=Q[b-1],z=J9],A=K9],B=Q[b],qS=c+1<N?J9+Jo;H tf(x,y,z,A,B,qS,qd[x][B],qd[y][qS],qd[z][A],Vj[x],Vj[y],Vj[z]Hf z6;Zt cx{Zt Way{Xh a,b;S nu;Jj Ring{Way t5[2];};Ring mem Q3;Zt tg{Xh i,j,x,y;};tg jr(Yc,S g Z l=Va,c=Vz,h=Ul;S q7=g==l?h:g==c?l:c,u1=g==l?c:g==c?h:l;Yu=Q[g-1],b=Q[g],x=Xn(q7-1),y=Xn(u1)Uy{(Xh)a,(Xh)b,(Xh)x,(Xh)y}Qq ti(tg u F xy)V0(u.i,u.j),V0(u.x,u.y)W0&h=mem[u.i][u.j]R n=2;Wr=0;Ys k<n-1&&(h.t5[k].a!=u.x||h.t5[k].b!=u.y))k++Zj;k;k--)h.t5[k]=h.t5[k-1];h.t5[0]={u.x,u.y,un.at}V8 nw(Ye,S g,uz::gz*e4,S tc Z a=Q[g-1],b=Q[g]W0&h=xy?mem[b][a]:mem[a][b]R n=2;Jg=0;v<n;v++W3 q=h.t5[v]X!q.nu)Y1 S x=q.a,y=q.b;if(xy)V0(x,y)R i=x<0?0:Yk[x]+1,j=y<0?N:Yk[y]X i==g||j==g)C T jy=Yp p,S q,Wr F p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)H;if(p<q?(p<k&&k<q):(k<=q||k>=p))H;if(k==q||k==p)H;e4[tc++]={p,q,k};}X j<N)jy(g,j,i);Xl i>0)jy(i,g,j)J7 tc;}}vq;Zt Memo{Zt Cell{Zl xo;S nu;V6 k3;}rz[65536];Zl fa(Yc){Zl x=Q[Va]*509+Q[Vz],y=Q[X3]*509+Q[Vz-1];Zl z=(Xn(Va-1)+1)*509+Xn(Ul)+1;H x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}r3;Xj kn;Wk v5;G Xa r4=5;Wk xg(Hh Qx,Y k3,X7,S zx F zx==zf)v5=false,kn=8;Zl jf=r3.fa(Xz;T&bp=r3.rz[jf Ws];V6 g1=k3;if(bp.nu&&bp.xo==jf&&un.at-bp.nu<1024&&k3<=bp.k3+.024*z9)J4 pz=Jv;bl[zx]={Um,s.Gi,s.Ei}W0 no=[]Vy{W}R v=w.zj(X9,pz,no)X v==w.qz)W wm(s,w,m,v);k3-=v*qa;S g2[3]={Va,Va+Ul-Vz,Ul}R g=-1;Y w2=1e5;T tj=Yp k F k<=0||k>=N)H;S x=Q[k-1],y=Xg;M e=Vj[x]I z=(e&U4-.002*((e Wf*Vi)-v1[x]-vf[y]X z<w2)g=k,w2=z;}V t=0;t<3;t Km k=g2[t];tj(k);ua[zx][t]=Xn(k-1);u0[zx][t]=Xn(k);}Yh=zx+1;k<=zf Uk Yn<3;j Km x=ua[k][j]X x>=0&&Xn(Yk[x]+1)==u0[k][j])tj(Yk[x]+1)O g>0 V1=Q[g-1],v=Q[g]R k2=U Kq,bm)R n=U gw,nr[v])I qj=zx?-xe:0.,mo=Qe k4=zx?-xe-bj*z9:0.;Y tk=zx?bk*z9:0.;qx wn,ub;S r5=N,r6=N Ju yh=zx&&!v5;Y Y6=qj,vj=0.;S x4=k2+n;S bq=x4?cw:0;uz::gz j2[64]R tc=xf.rx(s,g,j2,r4);tc=vq.nw(s,g,j2,tc)Kr)Xj ci[136],cj[136],ck[136]R ns=0;Yw*qL=Uo,*qE=Yk.data();E Z32*TO=Z2,*TP=Yi;L t=tc;t--;W3&o=j2[t]X o.i==o.j||o.i==o.j+1)C ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k O bq Z pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]V z0=0;z0<x4;z0 Km z=k2==n?(z0>>1)+((z0&1)?k2:0):z0,i=g,j=g;if(z<k2)j=qE[yb[u*24+z]Xo];Z5 i=qE[mk[v][z-k2]]+1 Ju in=i>j;E Yu=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*Uz i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}L t=0,z=0,vh=1;t<bq;t+=2){ci[ns]=ci[ns+1]=pi[z];cj
[ns]=cj[ns+1]=pj[z];ck[ns]=J l0[z],k0[z]-vh);ck[ns+1]=U h1[z],k1[z]+vh);ns+=use[z]X++z==x4)z=0,++vh;}}L t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Q5 qT=Jl{}+524287;E V6 sf=Vi*Xs,cf=Kb,pf=qa,sc=.72*z9,sl=z6.zu,li=z6.k2,st=z6.zm,rm=k3;Yw*lk=(Yw*)Vj,*jn=(Yw*)qd;T ny=[](VI x)AL{H Q2(x,VF);}W0 br=[Kk,q-(q>0?Jl{}+1:Jl{}))Uy q==0?Jl{}+N:x;}W0 mp=[Kk,q+(q==N))Uy q==N?Jl{}+N:x;}W0 fb=[&](VI x,VI y,VI e)AL{VF z=(VF)q1(z6.rf,x)+(VF)q1(z6.bf,y)-ny(e&qT)*sl+ny(Jl((VU)e Wf)*2e-6f;z=z>0?z:(VF){}Uy z<li?z:(VF){}+li;}Kr)G V6 tl[136];G Zl char jm[17];{E V6 w2=V6(k4)-1e-6f;U7<ns;t+=8){Q5 qG=*(VI*)(ci+t),qK=*(VI*)(cj+t),qN=*(VI*)(ck+t),lo2=qG<qK?qG:qK,hi2=qG+qK-lo2,qJ=lo2<qN?lo2:qN,qR=hi2>qN?hi2:qN,qS=qG+qK+qN-qJ-qR;VI ok=(qN!=lo2)&(qN!=hi2)&~((qJ==Va)&(qR==Ul)&(qS==g2[1])W5!w.xq)ok&=(nz(w.nk,qJ)+qR-qS<=8)&(nz(w.nj,qS)+qS-qJ<=8);Q5 x1=br(qG),y1=mp(qG),x2=br(qK),y2=mp(qK),x3=br(qN),y3=mp(qN);Q5 f1=q1(jn,x1*505+y2),f2=q1(jn,x2*505+y3),f3=q1(jn,x3*505+y1);Q5 l1=q1(lk,x1),l2=q1(lk,x2),l3=q1(lk,x3);E VU A=(VU)(f1+f2+f3),qD=(VU)(l1+l2+l3);Q5 po=q1(TO,qG),pp=q1(TP,qG);VF v0=rm+ny(Jl(A&(VU)qT)-Jl(qD&(VU)qT))*sf-ny(Jl(A Wf-Jl(qD Wf)*2e-6f-(ny(q1(TO,qN)-po)*ny(q1(TP,qK)-pp)-ny(q1(TP,qN)-pp)*ny(q1(TO,qK)-po))*cf;if(Hb)v0+=pf*ny(q1(Jm,qR)-q1(Jm,qJ)W5 st){ok&=v0+sc>w2;v0+=st*(fb(x1,y2,f1)+fb(x2,y3,f2)+fb(x3,y1,f3)-fb(x1,y1,l1)-fb(x2,y2,l2)-fb(x3,y3,l3));}*(VF*)(tl+t)=v0;jm[t>>3]=lanes(ok&(v0>w2)Hf U7<ns;t+=8){for(Zl f=jm[t>>3];f;f&=f-1 F tl[t+Xp(f)]<=V6(k4)-1e-6f)C Yw q=t+Xp(f),i=ci[q],j=cj[q],k=ck[q],a=U i,j),b=J i,j),qJ=U a,k),qR=J b,k),qS=a+b+k-qJ-qR;Yw xi=i?qL[i-Jo,yi=i<N?qL[i]:N,xj=j?qL[j-Jo,yj=qL[j],xk=k?qL[k-Jo,yk=k<N?qL[k]:N;E ll po=TO[i],pp=TP[i];qx h;h.a=qJ;h.b=qS;h.c=qR-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);M e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qD=Vj[xi]+Vj[xj]+Vj[xk];h.u9=S(A&Yt-S(qD&Yt;h.ya=S(A Wf-S(qD Wf I v0=k3+h.u9*Vi*Xs-.000002*h.ya-h.dC*Kb;S d=w.q7(h)I cy=J8(z6.zm F v0+qa*d+.72*z9<=k4)C v0+=cy=z6.tf(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vj[xi],Vj[xj],Vj[xk])O v0+qa*d<=k4 Xd p=w.zj(s,h,d,Yp z Jr v0<=qa*z+k4;}W5 p==w.qz||v0<=qa*p+k4 Vs vr=k3+je(s,h,1,qg)+cy;Y kz=vr-qa*p;if(kz<=k4)C array<ll,3>xo{Um+h.dC,s.Gi+h.u9,s.Ei+h.ya}R ix=zx;Ys ix<=zf&&bl[ix]!=xo)ix++X ix<=zf Qr kz>0 F un.bo(s,h,kz)||!qm(s,h))C T cz=vq.jr(s,h,g)X zx&&kn){--kn;if(xg(s,w,h,p*qa,Wz(cz);Yf}}vq.ti(cz);wm(s,w,h,p);Yf}{T g3=Yp x,S y,M e F x==N||y==N)H 0.;Y q=Wx Uy q-(e&U4+.002*((e Wf*Vi);}I e4=J{g3(xi,yj,e1),g3(xj,yk,e2),g3(xk,yi,e3)});kz+=U tk,td*e4)X kz<=(yh?Y6:qj)Xd x=qL[qJ],y=qL[qR-1]X gx-nq[x][y]<p9)kz-=te*z9;if(kz<=(yh?Y6:qj)||!qm(s,h)Qr kz>qj F yh)ub=wn,Y6=qj,vj=mo;qj=kz;wn=h;mo=vr;r5=x;r6=y;}Xl h.a!=wn.a||h.b!=wn.b||h.c!=wn.c){ub=h;Y6=kz;vj=vr;}k4=J k4,(yh?Y6:qj)-tk);}}Y9 wn.b){cx::tg t5=vq.jr(s,wn,g)X xg(s,w,wn,mo,Wz(t5);Yf}nq[r5][r6]=gx;if(ub.b&&!v5){v5=W8 cx::tg t5=vq.jr(s,ub,g)X xg(s,w,ub,vj,Wz(t5);Yf}}}}qx n5;n5.a=Va;n5.c=X3;n5.b=g2[1];n5.dC=-Ud;n5.u9=-Wd;n5.ya=-We;wm(s,w,n5,-v);bp={jf,un.at,g1};W}Zt bt{S pk=0,n P,zg P;Zx kk(Ye){++pk;Wt;Kd,v=Xn(k+1)X n[u]&&zg[u]==v)n[u]++;Z5 n[u]=1,zg[u]=v;}}Y zm Yq V3 n[a]&&zg[a]==b?Ko Y(n[a])/J pk,1)):0.;}}xr;Zt tn{using fh=Zo;G Xa qT=3841,qC=8192,qN=12288,qK=4096;Zt Arc{Xh v,kl;Jj c2{S bv,ql;Y tl;Jj Set{fh xo;S bw;ll xv;fh sig;Jj Map{Set jg[qT+1]R qk=K6 jz[qC]={};Y5 Vg[4][qK],ql[4][qT+1];Zx jc(){qk=0;memset(jz,0,Wb(jz));memset(Vg,0,Wb Vg)V8 j8(fh x){Zl g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Ys jz[g]&&jg[jz[g]].xo!=x)g=(g+1)&(qC-1)Uy g V8 jy(fh x,fh sig
=0 Z&i=jz[j8(x)]X!i){i=++qk;jg[i]={x,-1,0,sig}V Qi<4;b++W3&w=Vg[b][(sig>>(b*12))&(qK-1)];ql[b][i]=w;w=i;}}H i;}}bx[2];c2 r7[2][qN];Arc bz P[qN];Y5 p[qT]P;fh xo[512],kg[qT],tag P,vs[qT]R n=K6 J1=3840;Y zb=0.283,ql=zb;tn(){RNG r(93979)V z=0;z<512;z++){xo[z]=(U0&~511ull)|z;if(z<505)tag[z]=U0&~(fh(qK-1)<<((z&3)*12)Hf Zx gr(Ye,Y q5 F q5<ql||n>=J1||n>=qT-1)H;Vn(Uo,N,p[n++]);ql+=(.985-zb)/J1 Qq tp(Zw,Y vi,S xw=0,Y qg=1.){Vn(Uo,N,p[n])R r=n+1-xw;Vm(kg,r,0);Vm(vs,r,0);Map*x=bx,*y=bx+1;c2*u=r7[0],*v=r7[1];x->jc();x->jg[x->jy(0)].bw=0;u[0]={N,-1,0}I zu=Xs*Vi;Y qj=V5;S end=-1,n6=-1;Y zz=0;T w=Q9){M h=qd[a][b]Uy(h&Yt*zu-(h Xm;}R by[qT];Wt;K8 y->jc();Yn<r;j++Wc=p[j+xw][k];kg[j]^=xo[v];vs[j]^=tag[v];by[j]=y->jy(kg[j],vs[j])V8 q=K6 cr=Xg,kb=k?Q[k-Jo;zz+=w(kb,cr)Q4[k]*j6[cr]*q4*qg;L h=1;h<=x->qk;h++){Set&z3=x->jg[h]X z3.bw<0)C L Qi<4;b++)L t=y->Vg[b][(z3.sig>>(12*b))&(qK-1)];t;t=y->ql[b][t]){fh zd=z3.xo^y->jg[t].xo;S z=zd&511 X(z&3)!=b||z>=N||zd!=xo[z]||lo[z]>k||hi[z]<k Vs vr=-1e30;S arg Q8 i=z3.bw;i>=0;i=u[i].ql Ub f=u[i].tl+w(u[i].bv,z)X f>vr)vr=f,arg=i;}vr-=z3.xv*j6[z]*q4*qg;Set&to=y->jg[t];to.xv=z3.xv+qO[z]X q>=qN)C bz[k][q]={(Xh)z,(Xh)arg};v[q]={z,to.bw,vr};to.bw=q;if(t==by[r-1]Z zg=k+1<N?Q[Vu:N;Y f=vr-zz+w(z,zg)-w(cr,zg)X f>qj)qj=f,end=k,n6=q;}++q;}Y9!q)Y1 V0(Wn;V0(x,y)O end<0)H;T yl=Q;Yh=end;k>=0;k--W3 a=bz[k][n6];n6=a.kl;yl[k]=a.v O q2(yl)&&w6(yl)>s.qF()+V5 F zw(yl)<=B)s.jc(yl),Vt Xl qg<2.5 Kl<vi)tp(s,vi,xw,qg==1.?1.5:2.5 Hf};G tn wo;Zt Flow{Zo tq P[8]={};Y5 kl P={},p3 P={}R tr=Qe wm=1.,nov=1.,wp=1.,wq=-1.;Zx ym(Ye,Y qu Z dif=0,jy=0,r8=0;Wt;Kd,v=k==W2?N:Q[Vu;Zo&jz=tq[u][v/64],h=Uj(v&63);dif+=v!=kl[u];jy+=!(jz&h);jz|=h;r8+=U 12,abs(p3[u]-k));p3[u]=k;kl[u]=v O++tr==1)H;Y z=dif+.03*N;wm+=.2*Qw(dif)/N-wm);nov+=.2*(jy/z-nov)I b3=Xr r8/(9.*z)-(1.23-.46*qu),-.55,.55);wp=exp(0.5625*b3)I g4=nov;if(wq<0&&qu<km&&qu>=.18&&g4<0.07){wq=qu;km=qu;}}}vv;Zt b4{S mq=1,g5=12,r9=5;S ha=2048,wf=5;Y fc=.35,zb=.28;Zt b5{ll qt;Y xo;S ch,kz,hb,zd;Jj List{b5 a[16]R n,g6;Zx e0(b5 q Z j=n++;Ys j&&a[j-1].xo<q.xo)a[j]=a[j-1],--j;a[j]=q;}Jj n7{qx m;S mid=0,zd=Qe q9=0,xo=0;};Xt g7(Y amp,Zl wd,S u,Ug amp*ux[((wd^Zl(u*509+v))*0x9e3779b9u)Ws];}D g8(Ye,E qb&w,S h,X7,Y xu,Y n8,Zl wd,n7&yl){List zh[41],q0[41]R ts[2]={};Xu zu=Xs*Vi Ju c3=vu+s.qP>=1.;Yw f=Q[h-1],t=Q[h];Zl ki=qd[f][t]V za=0;za<2;za Km n=za?N-h:h;T g9=za?q0:zh;L kd=0;kd<=U n-1,g5);kd Km i=za?h+kd:h-kd;S u=za?Kn:Qy X Ue(u,h-1+za)>8||(!kd&&mq==2))C T&q=g9[ts[za]];q.n=0;q.g6=u X!kd)q.e0({0,0,h,0,0,0});Z5 L x8=1;x8<=U n-kd,r9);x8 Km c=za?i+x8:i-x8;qx m;Va=za?h:c;Vz=i;X3=(za?c:h)-1 X!qm(Xz)Y1 S zd=w.zj(X9,Jv,[]Vy{W}W5 zd==w.qz Xd p=c?J9-Jo,d=c<N?J9]:N;Zl pz=qd[p][d]+qd[Qy][Kn];Zl jq=za?qd[p][t]+qd[Qy][d]:qd[p][Kn]+qd[f][d]R g=S(jq&Yt-S(pz&Yt,r=S(jq Wf-S(pz Wf;ll c4=(Z2[Ul]Q4 Qs*(Yi[i]Jh[Va])-(Yi[Ul]Jh Qs*(Z2[i]Q4[Va]);q.e0({c4,g*zu-r*.000002-c4*Kb-zd*qa,c,g,r,zd})O q.n)++ts[za];}}Yy<ts[0];a++)L Qi<ts[1];b++W3&x=zh[a]W0&y=q0[b]R u=x.g6,v=y.g6 X(u==f&&v==t)||(mq==3&&u!=f&&v!=t))C Zl e=qd[Vw R g=S(e&Yt-S(ki&Yt,r=S(e Wf-S(ki Wf I vk=g*zu-r*.000002+xu;Y wr=g7(n8,wd,Wn I uc=Qu;Z7<x.n;i++W3&l=x.a[i]X c3&&l.xo+y.a[0].xo<uc)Y1 Yn<y.n;j++W3&z=y.a[j]X c3&&l.xo+z.xo<uc)Y1 qx m;Va=l.ch;X3=z.ch-1;Vz=Ux+1;m.j=X5;Wd=g+l.kz+z.kz;We=r+l.hb+z.hb;Ud=l.qt+z.qt;S zd=l.zd+z.zd;Y d=W4,qg)-qa*zd;if(d+xu<=0 Vs q6=d+xu+wr;if(q6>yl.xo)yl={m,h,zd,d,q6},uc=Qu;
}}}H yl.mid!=0;}Y3 tt(Hh n7&yl W3&m=yl.m;S h=yl.mid;T b=Q7 X Vz<h)rotate(b+Va,b+Vz,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ul);Hg)Wp;w.kk(X9,yl.zd);}D hc(Ur Z h=1+Xf(W2)X x0&&Xf(8)<wf)h=U W2,Yk[Qt]+1);n7 a;Zl wd=U0 X!g8(s,w,h,Uu,p6[wd&Jd]/zy,fc/zy,wd,a))W tt(s,w,a)X!Hb)Vt Yf}};Y3 ke(Ye){Yy<N;++a){m9[a]=-1e9;L c:ze[a])m9[a]=J m9[a],sv(a,c)*Xs Vp(a,c)-pr*vf[c]Hf Y3 ea(Zw,qb&w,Zl qe){xy=!xy;V0(qO,j6);V0(z8,x9);V0(pb,vz);Je(y4.Z1,y4.Us);Xw Z l=lo[i];lo[i]=W2-hi[i];hi[i]=W2-l;m1[i]={S(qO Qs,Jf};V0(v1[i],vf Qs;xc[i]=0;Yn<i;j++){V0(SR[i*N+j],SR[j*N+i]);V0(kc[Uh,kc[j]Qs;V0(cn[Uh,cn[j]Qs;V0(qs[Uh,qs[j]Qs;V0(nq[Uh,nq[j]Qs;}}U7<Xv;t Km a P;Vm(a,N,-1)V Z3{S v=X8[t]X v>=0)a[v]=u;}W6 X8[t]=a[u];}qi.uv()W0 hd=[&](qc&x){Je(x.p.Z1,x.p.Us);x.Up;};V0(zn,zr)X xr.pk){bt fu{};fu.pk=xr.pk;Vm(fu.zg,N,-1)Vf a Km b=xr.zg[a]X b>=0)fu.zg[b]=a,fu.n[b]=xr.n[a];}xr=fu O vv.tr Z pz P;Vm(pz,N,N)Vf a++){pz[vv.kl[a]]=a;vv.p3[a]=W2-vv.p3[a];}Vn(pz,N,vv.kl)Vf a++){vv.tq[a][N/64]&=~(Uj(N%64))V Qi<a;b++W3&x=vv.tq[a][b/64]W0&y=vv.tq[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Uj(b%64),y^=Uj(a%64 Hf}hd(s);hd(xp);w.jc(s);Wt Uk Jm[Vu=Jm[k]+w.qR[k];Z7<Hc;i++)Je(wo.p[i],wo.p[i]+N)R c5 P,c6 P;W6{Yu=Wm,b=Un V v:z8[u])a=J a,X5+1)V U6)b=U b,X5-1);c5[u]=a;c6[u]=b;}Xu tf=.47,dis=.65,qt=.72;W6 Xx)if(qs[Vw>-100. Z i=Ux,j=X5;T tu=Yp a,Wr,S d Z qy=k-(d<k)I mg=Y((Z2[k]Q4[d])*j6[a]-(Yi[k]Jh[d])*qO[a])*q4;S vh=K4,J c5[a]-qy,qy-c6[a]))Uy qt*Xr mg,-.4*z9,2.*z9)+dis*z9*Ko.24*vh);}I ro=U tu(u,j,i),tu(v,Jt,j));qs[Vw=sv(Wn*Xs-Jk(Wn-.075*cn[Vw-tf*(ro+z9*.55*abs(i-j)/N);}kw(Hr);s.Up;xp.Up;ke(s);pt(s);}G Xa u2=32,tv=5;G constexpr Y fd=.29,b6=1.3;Wk arch(Ur V1=Xf(N)X x0&&Xf(3)Qp)u=Qt R v=Hl(Xf(3)Qp&&nr[u]){v=u;u=U9,5))]V8 b=Ux+1,c=X5 X b+2>c)J4 l=U b,1+Xf(tv)),q=U N-c,1+Xf(tv)W5 Xf(2))l=zr[u]X Xf(2))q=zn[v]R a=b-l,d=c+q;if(a<0||d>N)J4 ne=J{b+1,Wm-4,Vc-5}),nf=U{c-1,Un+6,X1+5}W5 nf<ne)W ll qJ=Vk,qA=Z2[d]Q4[c],qL=Vq,qE=Yi[d]Jh[c]R Vd[d-1],i=a?K9-Jo,j=d==N?N:Q[d],f=Q[b],t=J9-1];Zl jy=qd[i][f]+qd[t][j]+qd[Vw;Zl sub=Vj[i]+Vj[u]+Vj[t]+Vj[y]I wh=b6/zy;Y qj=0;b4::n7 yl;L h=ne;h<=nf;h Km k=Q[h-1],z=Q[h];Zl A=jy+qd[k][x]+qd[y][z],B0=sub+Vj[k];qx m;Jp=b;m.j=c;X3=d-1;Wd=S(A&Yt-S(B0&Yt;We=S(A Wf-S(B0 Wf;Ud=(Z2[h]Q4[b])*qL-(Yi[h]Jh[b])*qJ+(Yi[c]Jh[h])*qA-(Z2[c]Q4[h])*qE;Y vj=p6[U0&Jd]*wh;Y eb=Wd*Xs*Vi-We*2.e-6-Ud*Kb+vj;if(eb+qa*Jv<=qj)C qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;T no=[]Vy{W}R zh=w.zj(s,p,w.q7(p),no)X zh==w.qz Xd q0=w.zj(s,p2,w.q7(p2),no)X q0==w.qz Vs zd=W4,qg)+vj-qa*(zh+q0)X zd<=qj||!qm(s,p)||!qm(s,p2))C qj=zd;yl={m,h,zh+q0,zd,zd}O!yl.mid)W b4::tt(s,w,yl)X!Hb)Vt Yf}Zt Drift{Xh lag[32]P;S at=Qe b7=-1;Y ym(Ye,S n,Y n9,S kr,Y ud,Y ka Z u3=0,jf=at++%n;Xw V1=Kn,v=Xn(Jt);u3+=lag[jf][u]!=v;lag[jf][u]=v O at<=n)H 1.;Y u4=(u3+.05*N)/(kr+.05*N)I cr=(N*(1.-exp(-ud*8192*n*.46/N))+.05*N)/(n9+.05*N)I rel=Xr u4/cr,.35,2.5)X b7<0)b7=rel;b7+=.17*(rel-b7)Uy pow(b7,ka);}}b8;Zt Purse{Y c P,p P,he P,bb P;Zx jq(){Vn(v1,N,he);Vn(vf,N,bb);Vn(v1,N,c);Vn(vf,N,p)Qq b9(){Vn(he,N,v1);Vn(bb,N,vf)Qq ec(Ye Ub vw=.05;Y wj=.92;Y hf=.1;L i=1;i<N;i++V1=Qy,v=Kn;Zl q=qd[Vw I ed=(q&U4-(q Xm;Y err=ed-c[u]-p[v]I d=vw*Xr err,-z9,z9)I r=.5;c[u]+=r*d+hf*vw*(he[u]-c[u]);p[v]+=(1.-r)*d+hf*vw*(bb[v]-p[v]);}Y y=0;Xw){v1[i]=he[i]+wj*(c[i]-he Qs+y*.5;vf[i]=bb[i]+wj*(p[i]-bb Qs+y*.5;}}}ue;Zt Filter{Y uf=-0.9926;D mr(Yc,Y eb,Y xu,Y q5,Xy ms,D paid,E qb&w,Y qa F eb+xu<ms-1.78
*z9)W T j7=K7=qd[x][y]Uy(K1};Yg=Ul;Y d0=j7(a-1,b),d1=j7(b-1,c),d2=j7(c-1,a)I h=J{d0,d1,d2}),g=d0+d1+d2-h-U{d0,d1,d2})I q=(eb+xu)/z9;Y xo=(0.37025)*(1.)+(0.1487)*(q5)+(1.2146)*(1./(zy*z9))+(0.09235)*(Ko xu/z9))+(0.4611)*(U 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xr Ud*Kb/z9,-1.,1.))+(-0.46725)*Qw(q5>=km))W0 t9=K7=Vj[x]Uy(K1}I p0=t9(a-1,a),p1=t9(b-1,b),p2=t9(c-1,c);xo+=(1.4348)*(J{p0,p1,p2}));xo-=(0.273175)+.9926;D db=xo>=uf;uf=Xr uf+.0022*(db-(.72*(.45+q5))*paid),-6.,2.)Uy db;}}ca;Zt Circuit{G Xa j9=8;S at P,ug=0,n=0,ua P;qc t8;qb e6;Zx ko(S u F u>=0&&at[u]!=ug)at[u]=ug,ua[n++]=u Qq ee(Vo&r){++ug;n=0;ko(x0&&!(j9&32)?Qt:Xf(N))R x4=U N,j9&1?8:j9&2?55:20)X j9&4 Z l=Xr Yk[ua[0]]-Xf(x4),0,N-x4)V j=l;j<l+x4;j++)ko(Q[j])Uy;}L t=0;n<x4&&t<n;t++V1=ua[t],a=Ux,v=Xn(a+1)X j9&8){ko(v);ko(Xn(a-1));}Yn<3;j++F Kq Z y=yb[24*u+Xf(U 6,Kq))]Xo;ko(Xn(Yk[y]-1))O v>=0&&nr[v])ko(U9,6))])O Xv Z y=X8[Xf(Xv)]X y>=0)ko(Xn(Yk[y]-1)Hf}D kx(Vo&r,Qx V1=ua[Xf(n)],i=Ux+1,j;if(i<N&&nr[Kn]&&Xf(2)Wc=Kn;j=i;i=Yk[U9,7))]]+1 Ut{S v=Hl(Xv&&Xf(6)Qp)v=X8[Xf(Xv)U8 j=X5 O i==j||i==j+1)W D za=Xf(2)R x8=Xf(2)?1:Xf(2)?1+Xf(5):za?zn[Q[j]]:zr[Qy]X i<j){Va=za?i:K4,i-x8);Vz=za?j:i;X3=(za?U j+x8,N):j)-1 Ut{Va=j;Vz=za?U i-1,j+x8):J j+1,i-x8);X3=i-1 O Vz==Va||Vz>X3)W xh(Xz;Yf}S gv(Ur,W9){ee(s,r)R dd=j9&16?256:j9&64?4096:1024;S tw=0,yo=0;t8=s;e6=w;T kc=[&](Jr s.qF()-qa*Hb-(qg-1.)*Um*q4;}I top=kc()I pz=xe;Yb<dd;K3 F!(k&255)Kl>qh)Y1 Y t=(j9&128?.95:j9&256?2.85:1.78)/zy;t*=J.12,1.-Y(k)/dd);qx m X!kx(s,r,m)Xd q7=Jv I zj=W4,qg)I k3=zj+p6[U0&Jd]*t X!(j9&512))k3+=z6.jy(Xz X k3+q7*qa<=-(j9&1024?.6:.28)*z9||!qm(Xz Xd d=w.zj(X9,q7,[]Vy{W}W5 d==w.qz Qr k3>d*qa F un.bo(X9,k3-qa*d))C wm(s,w,m,d)Ut{xe=t*p8;zf=p7 X!xg(s,w,m,k3,Uu,zf))C}++tw;un.jr(s)X!Hb)qn(s)I q=kc(W5 q>top){t8=s;e6=w;yo=tw;top=q;}Y9!(j9&2048)||!tw){s=t8;w=e6 Ut yo=tw;xe=pz;if(yo){un.jr(s)J7!!yo;}}k5;Y3 ef(Zw,X2,W9,Y fc=Vr,Y mu0=Jy Ub iq=fc<.5?Xs:1/vd;if(fc>.5&&N>=50)kj(iq);ue.jq();z6.jc()I uh=.12;Xu hg=0.11,df=1,dh=0.982,CH=0.059,fade=.058;Yw mq=1,qp=4,wf=6;Xu eg=1.82,fe=.35,pEnd=0.747;np=2;rs=.6;Y qq=1./vd;j3=29000/(qq*100+.002);Vx){xc[i]=0;Yn<N;++j)kc[Uh=S(j3*(qq*sv(i,j)-Jk(i,j)));}j3*=q4;Xu hh=0.874,bd=1.4,rho=.27,ve=.05;Y b7=-1;S eh P;Xw)eh[Kn]=Xn(Jt)R yp=8;Yw hj=256;ct=1.18;uy=1;rw=7;cu=5;if(N>=50)for(Y&d:ux Ub u=(Y8(1048576)+.5)/1048576.;d=-log(-log(u));}td=.82;bj=.34;bk=.7;z9=Vi+38*U.01,iq);p7=12;p8=1.63;cw=30;bm=5;km=.039;Xu ej=0.76,hk=1,cb=1.5;Yw fv=8;te=.30;p9=3;Xu hl=2.52;gw=bm;if(gw&&N>=50)z4()I qu=0;Xu ramp=hl*1.875,c7=.018;Yw hm=7;wl=4;yg=6;f9=4;bc=GAP;Z7<4096;i++)p6[i]=-log((i+.5)/4096.);re=13;yd=4;f7=2;GAP=6;f8=6;rg=1.5;kb=.06;ri=.05 Ju dj=N>=20,q8=fc>0.5;if(q8){Xv=qi.j8=0;Vm(zn,N,1);Vm(zr,N,1);}Y zl=z9;Y T0=dj?zl*(q8?0.38:0.135):fc*pw(s,qv,1)I Tend=dj?zl*0.055:T0*1e-4;Y zy=Vr/T0,adj=Jy;long zg=Qe zb=Zq,ek=Vr/J 1e-9,qh-zb);Vt long z2=0,zi=0;qb jh;qc hn;Y vl=-Z8 R ho=0 Zj E T&jz:x9)ho+=S(jz Z0);E Zl qe=N<50?0u:(4*ho<N?6:13);Yw fq=15-mq;if(qe)f6(qe),s.Up;Q.reserve(N+16);D vy=Qf&&Um<=B;if(vy){Vm(jh.zv,N,4);jh.jc(s);jh.xq=W8 W6 if(Wm||Un!=W2)jh.xq=Zn}Y yq=Vr;S z7=0;Xu m7=(Qf)?ky(s):Jy;Y qa=Jy,qg=Vr;T k6=[&](){vy=false X!Wl)H;T p=ja(Q)X q2(p)&&zw(p)<=B)s.jc(p);Z5 s=xp;Wl=0;Vt}R yr=0,mid0=0,hp=Qe u5=.625;Y tx=.385;constexpr Y sens=.92,dk=1.1,dl=.28;Xa tau=15;RNG mt(qv.s^0xd6b88aa9476ULL);G b4 cc;RNG dm(qv.s^0xabb195c18ULL)Zj;
;zi++F(zi&255)Qp Ub t=Zq;gx=1+p9+S(zi>>10)Jb*ek;qu=q5;p7=q5<.44?12:12;yp=q5<.42?10:11;f7=3+(q5<.45?-1:1)*Ha(vy&&q5>=tx&&q5<.956&&!(zi&16383)){tx+=.25;uh=q5;ue.b9();ea(s,jh,qe);xf.jf();ue.jq();vl=-1e20;T dn=[](T jz Z kl P;Vm(kl,N,-1);Xw)if(jz[i]>=0)kl[jz[i]]=i;Vn(kl,N,jz);};dn(eh);Yb<U tau,b8.at)Uk dn(b8.lag[k])O vy&&q5>=uh){uh=q5+.052;if(q5>=.12&&q5<.959)z6.kk(s,q5);Z5 z6.zm=0. O vy&&k5.j9&&q5>(k5.j9&4096?.58:.12)&&q5<.958&&!(zi&(k5.j9&8192?Jd:k5.j9&16384?32767:16383))){z2+=k5.gv(s,jh,mt,zy,Uu,qh)O vy&&q5>=fd&&!(zi&(u2-1)))Yn<J 1,256/u2);j++)z2+=arch(s,jh,qv,zy,Uu)X vy&&cc.mq&&q5>=cc.zb&&q5<.982&&!(zi&(cc.ha-1))&&cc.hc(s,jh,dm,zy,Uu))++z2;if(Qf&&q5>=.08+xr.pk*.15)xr.kk(s)X Qf&&!(zi&16383))vv.ym(s,q5)X Qf F!Hc&&q5>=wo.ql){ue.b9();kj(Xs);kw(Hr);ue.jq();}wo.gr(s,q5)O Qf&&q5>=u5&&q5<.975&&!U5){u5+=.085;qc b=xp;Y f=xt;wo.tp(b,qh,K4,Hc-960)W5 xt>f+V5&&xt-s.qF()+qa*Wl>(qg-1)*(xp.qt-Um)*q4){s=xp;s.Up X vy){Wl=0;jh.jc(s);}}Y9 N>=20&&(zi&16383)Qp F!zi||(zi&Xq==0)ke(s);pt(s)O qe F q5>=.03 F!(zi&Jd))ue.ec(s)O Kt)vg(s,qv)X q8&&(zi&Jd)Qp Ub f=s.qF()-qa*Wl;if(f>vl){hn=s;vl=f O(zi&(xf.jo?32767:Xq)Qp F xf.jo&&Xv==16 F!(yr%8))qi.j8=12+hp++%4;Xl!(yr%2))qi.j8=6+mid0++%6;Z5 qi.j8=yr/2%6;}yr++;qi.gr(hn,vl);xf.jf();vl=-Z8;}Y9(zi&511)Qp V1=Uz zi>>8)%N);fz(s,u);fz(s,(u+1)%N);wk(s,u);wk(s,(u+1)%N);f5(u,qe);f5((u+1)%N,qe)O q8)qg=Vr+fe*m7*J Jy,Vr-q5/pEnd);Xl mu0>Jy)qg=Vr+mu0*J Jy,Vr-1.2*q5)O vy Ub u=q5/dh;if(u>=Vr)k6();Z5{if(zi&&!Wl)++z7;if(zi&&Kt){yq=Xr yq*exp(.10*(CH*.18-z7/32.0)),.04,4.0);z7=0 X!jh.xq&&(zi Xo)Qp)jh.gt(s);}qa=zl*.075*.25*yq*pow(2.0/.075,u*u);}Y9 dj&&zi&&Kt Ub rate=(z2-zg)/8192.0;Y hq=qe&&q8?fade:0.01;Y ud=eg*(qe?1.2:Vr)*(q8?0.019:0.003)*pow(hq,q5*(1+hg*(1-q5))*df)R ys=0;Xw Z&h=eh[Kn],v=Xn(Jt);ys+=h!=v;h=v;}Y n9=N*(1-exp(-bd*ud*8192/N))I u4=ys/(n9+.02)X Qf){u4*=vv.wp;if(q5>=dl)u4*=dk*b8.ym(s,tau,n9,ys,ud,sens)O b7<0)b7=u4;b7+=(u4-b7)*rho;Y vw=Xr-ve*log(.025+hh*b7+(1-hh)*rate/(ud+1e-6)),-.06,.06);adj=Xr adj+vw,-1.8,Vr);zg=z2;}zy=Vr/(T0*pow(Tend/T0,q5)*exp(adj));}xe=p8/zy;qx m;Y zz=-Ha(qe&&zi%hj==0 F!bh(Wg,zy,qg,vy?qa:0,zz))C}Xl qe&&(qv.s>>60)<(Zl)mq F!((qv.s&7)?rt(Wg,qp,wf):four(Wg,qp,wf)))C}Xl qe&&Uz qv.s>>60))<mq+fq F Vy(qv.s>>48&15)<yp F!fan(Wg,zy,Uu*U 10,Wl),zz))C}Xl!rq(Wg))C}Xl!kx(Wg,qe)Vs d=W4,qg)X vy){d+=z6.jy(Xz R pz=jh.q7(m)I xu=Jc;T dq=[&]Qw ms F V2||qu<c7)H;Y wt=xu*(hl+qu*qu*ramp)X qu>=km+.01&&d+wt<=ms&&Uz qv.s>>34)&15)<fv F d+wt+cb*z9<=ms&&d+xu+1.78*z9<=ms)H;T j7=Q9 F a<0||b>=N)H 0.;S Vd[b];M e=qd[x][y]Uy Wx-(e&U4+(e Xm;}I e4=J{j7(Va-1,Vz),j7(X3,Va),j7(Vz-1,Ul)});wt=hk*wt+ej*e4 O ca.mr(X9,d,xu,qu,zy,qg,ms,d+wt>ms,jh,qa)&&qm(Xz){zf=qu>=km?p7:J8(xg(s,jh,m,d+xu,Uu,zf)){un.jr(s);++z2 X!Wl)Vt}}}X d+xu+qa*pz<=0){dq(0);C}T jp=Yp x Jr d+xu<=qa*x;}R zd=jh.zj(X9,pz,jp)X zd==qb::qz||jp(zd)F!V2&&qu>=c7 Z z0=Q[Va],z1=Q[Vz]R pay=jh.xq?0:jh.qs[Va]*jh.qw(z0,Va+Ul-Vz)+jh.qs[Vz]*jh.qw(z1,Va);dq(qa*(pay-pz));}C}if(un.bo(X9,d+xu-qa*zd)Qr!(V2==2?wg(Xz:V2?jk(Xz:qm(Xz)F!V2&&S(qv.s>>50&15)<hm&&lift(X9,jh,xu,Uu,qv)){z2++X!Wl)Vt}C Y9!V2){D hr=Zn if(qu>=km&&qu<=.953&&d<qa*zd){zf=p7;hr=xg(s,jh,m,qa*zd,Uu,zf)O!hr)wm(s,jh,m,zd)Ut{xd(Xz;jh.kk(X9,zd);}un.jr(s)Ut{if(d<0&&d+(Jc)<=0 Qr!jd(Xz)C xd(Xz;}z2++X!Wl&&(d>0||vy||qg!=Vr)&&Um<=B)Vt}ue.b9();k6();Vt x0=0;}G uint16_t jt Q3;Xj zk=0;Y3 uq(F!Hc){zk=0;H;}Vx)memset(jt[i],0,Wb(uint16_t)*N)V r=0;r<Hc;++r){E Y5*jz=wo.p[r];Yb+1<N;K3)jt[jz
[k]][jz[Vu]++;}zk=Hc Yz Y ju Yq F a<0||b<0||a>=N||b>=N||!zk)H Jy;H U Vr,Y(jt[a][b])/zk);}LX Zt Band{using fh=Zo;Zt vm{fh a,b;vm Jz&(vm x V3{a&x.a,b&x.b};}vm Jz|(vm x V3{a|x.a,b|x.b}Qq fa(Wr){Hi|=Uj(k&63)Qq del(Wr){Hi&=~(Uj(k&63))V8 Vg(V3 a?Xb(a):64+Xb(b)V8 pop(F a Z i=Xb(a);a&=a-1;H i V8 i=Xb(b)+64;b&=b-1;H i;}D has(Wr V3(Hi>>(k&63))&1 V8 qk(V3 J2(a)+J2(b);}Jz D(V3 a||b;}};G vm qr(S i Jr{i<64?(Uj i)-1:Qb,i<=64?0ULL:(Uj(i-64))-1};}G Xa qT=128,qC=1<<16,qQ=1024,qN=24;Zt Job{S at,to,ds,ff,z3,zg,x8,qh;ll o,p;vm z8,el;Jj Line{vm v0,ez;S tm,zg;Zl hash;Y q9;Jj Ed{Y eb,f;Zl code;S src;Xh vn;Jj Back{Xh em,vn;}R qp=244,mu=15,x4=112,fg=6;Y x5=1.;Y ro=0.188,wr=.044,dt=.24,disp=.12;S mv[qQ*(qN+8)]I en=.11,bins=126;Y dw[4096]I eo=.1,mix=1.37,yp=0.81,grip=1;S brk P={}R tries=5,land=2;Y cd=1.04,dx=.6,bn=1.4;Qh>mr(Ka Z n=U{N,126,x4/2+Y8(x4)}W5 Wa>=yp Z zb=Y8(N-n+1)X Y8(5)Qp)zb=Y8(2)?0:N-n;Vm(brk,N,1)Uy{zb,zb+n}V8 qk=U land,(n+10)/11)I js=V7,dy P,vr P;S k7 P,vk[2]R zh=N,q0 Q8 i=1;i<N;i Km a=Qy,b=X4]I ev=sv(Uv*Xs-Jk(Uv;dy[i]=(ev-grip*(v1[a]+vf[b]))/js+mix*(zk?ju(Uv:xr.zm(Uv);k7[i-1]=i;}dy[0]=.5;Y g=1.e6;S Vg=Y8(N),Y6=Y8(N)V r=0;r<tries;r Km i=1+Y8(W2),a=Qy R e7=U jl[a],14)X!e7 Xd u=ze[a][Y8(e7)]R j=Ux X!j||abs(j-i)<n/6||abs(j-i)>dx*N Vs b=dy[i]+dy[j]+(v1[a]+vf[u]-sv(a,u)*Xs+Jk(a,u))/js;if(b<g)Vg=i,Y6=j,g=b;}vk[0]=Vg;vk[1]=Y6;Y fuzz=eo*(.5+Wa)I w=bn*U N,J n,S(n*(1+Wa))))V i=1;i<N;++i Z d=N;Yn<qk;j++)d=U d,abs(i-vk[j]))I z=(d*qk-.42*n)/w;Y near=z;vr[i]=near+cd*dy[i]-fuzz*ux[X6 Xo];brk[i-1]=0;}V9(k7,k7+n-1,k7+W2,Q9 Jr vr[a]<vr[b];});Yb<n-1;k Km i=k7[k];zh=U i,zh);q0=J i,q0);brk[i-1]=1;}zh=K4,zh-1);q0=U N,q0+1)X zh<n/6)zh=J8(N-q0<n/6)q0=N;H{zh,q0}V8 kp=0,e6[qC]={},loc[qC],own P,jv[qT],xm;Zl xo[qT]I q9[qT][qT],dz[qT],kb[qT],zu,js;ll po[qT],pp[qT]R pi[qT];Job vn[qT];Ed wb[qQ*(qN+8)];Line Xe[qQ],u1[qQ];Back c8[qT][qQ];Band(){RNG gen(212733)Zj T&x:xo)x=gen.ql();}Y w Yq)E{M e=qd[a][b]Uy(e&Yt*zu-(e Xm Qq ce(Ka,S l,S r,D u8){js=V7;zu=Xs*Vi;S m=0;Vm(own,N,-1)V i=l;i<r;Z j=Jt;Ys j<r&&!brk[j-1])++j;Job&z=vn[m++];z.at=i;z.to=j;i=j;}xm=m;if(u8)Je(vn,vn+m);po[0]=pp[0]=pi[0]=0;Z7<m;i++W3&z=vn[i]R a=z.at,b=z.to;S w2=0,vl=N;V4<b;Kd;own[u]=i;w2=J w2,Wm-k+a);vl=U vl,Un-k+a);}z.x8=b-a;z.ds=u8?r-vl-z.x8:w2-l;z.ff=u8?r-w2-z.x8:vl-l;z.o=Vk;z.p=Vq X u8)V0(z.o,z.p);z.z3=Q[u8?b-1:a];z.zg=Q[u8?a:b-1];po[Jt]=po[i]+z.o;pp[Jt]=pp[i]+z.p;pi[Jt]=pi[i]+z.x8;jv[i]=i;}sort(jv,jv+m,Ve Jr vn[i].ff<vn[j].ff;});Z7<m;i++)vn[jv[i]].qh=i;S q7=l?Q[l-Jo,ql=r<N?Q[r]:N;vn[m].zg=u8?ql:q7;vn[m].z3=u8?q7:ql;T ep=Q9 Jr u8?w(b,a):w(Uv;}V a=0;a<=m;a++V1=vn[a].zg,b=a==m?0:a+1,v=vn[b].z3;Y z=ep(Wn;kb[b]=z;dz[a]=(u==N||v==N)?z*.5:((1-dt)*.5*(z+(u8?vf[u]-v1[v]:v1[u]-vf[v]))+dt*(u8?vf[u]:v1[u]));}Z7<=m;i++){Job&d=vn[i];d.el={};d.z8={}X i<m)Yh=d.at;k<d.to;k++Wc=Xg V a:(u8?x9[v]:z8[v])Js own[a]>=0&&own[a]!=i)d.z8.fa(own[a]);}Y ji[qN]R nn=0,ind[qN]R k=i==m?0:Jt;Yn<=m;j++Ub zj=ep(d.zg,vn[j].z3)-kb[j]+dz[j?j-1:m]-dz[i];q9[Uh=zj/js;if(zk&&j!=m&&j!=i&&j!=k Ub ns=u8?ju(vn[j].z3,d.zg):ju(d.zg,vn[j].z3)X ns>0.01)zj+=0.12*js*ns O j==m||j==i||j==k Vs z=zj-disp*js*(.014*abs(pi[k]-pi[j])+.2*U 4,J{0,vn[j].ds-pi[k],pi[k]-vn[j].ff}))W5 nn==mu&&ji[nn-1]>=z Xd t=U nn,mu-1);Ys t&&ji Ks<z)ji[t]=ji Ks,ind[t]=ind Ks,--t;ji[t]=z;ind[t]=j;nn=U nn+1,mu);}Yn<nn;j++)d.el.fa(ind[j]Hf Zx np(Zw,X2,S l,S r,D u8,Y vi){ce(s,qv,l,r,u8)R m=xm;Line*x=Xe,*y=u1;x[0]={qr(m),qr
(m),0,m,0,0}R n=1,qj=-1,ix=Qe vl=1.e-12,w2=-1.;S wu=0,id0=-1;Y ev=ro*js*(.4+1.2*Wa),eta=wr*js*1.7*Wa I n5=x5*q4/js;ev/=js;eta/=js;Z7<4096;i++)dw[i]=eta*ux[X6 Xo];Yb<m&&n;K8 S e7=0;kp++R yt[256]={}I floor=w2-en;vm d3={~qr(k+1).a&qr(m).a,~qr(k+1).b&qr(m).b};Yn<n;j++W3&t=x[j];vm a=t.v0;S w=jv[t.ez.Vg()],yu=vn[w].ff,at=t.tm;if(yu<at Xd v=t.zg;vm u0={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u0.qk();vm k8=(u0|vn[v].el)&a;S ki=u0.Vg(W5 ki+1<m&&a.has(ki+1))k8.fa(ki+1)X yu==at)k8={},k8.fa(w);Ys k8 Z i=k8.pop()W0&z=vn[i]X z.ds>at||z.ff<at||(i!=w&&yu<at+z.x8)||(z.z8&a)Xd g=gaps+S(i&&a.has(i-1))+S(a.has(Jt))-Ha(g>fg)C ll qS=J8(i!=ki){vm b=a&qr(i);Ys b V1=b.Vg()R e;if(u<64){fh kg=(~b.a)&(Qb<<u)X kg){e=Xb(kg);b.a&=(Qb<<e)Ut{e=64;b.a=0;}}Z5{fh kg=(~b.b)&(Qb<<(u-64));e=64+Xb(kg);b.b&=(Qb<<(e-64));}qS+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.q9+q9[v][i]-qS*n5;vm bv=a;bv.del(i)X bv.a==d3.a&&bv.b==d3.b Ub qt=d+q9[i][Vu X qt>vl)vl=qt,qj=k,wu=j,id0=i;}Zl h=t.hash^xo[i]R b=(h+xo[i]*13585u)Ws;Y fit=d-ev*g+dw[X6&Jd]X fit<floor&&n>qp/2&&h!=0 Xd e;if(e6[b]==kp&&wb[loc[b]].code==h&&wb[loc[b]].vn==i){e=loc[b]X d<=wb[e].eb)C yt[mv[e]]--Ut e6[b]=kp,loc[b]=e=e7++R bin=84+S(Xr(fit-w2)*bins,-84.,171.));yt[bin]++;mv[e]=bin;wb[e]={d,fit,h,j,(Xh)i};}}S fg=qp,vo=255;Ys vo>0&&fg>yt[vo])fg-=yt[vo--]X e7>=qp)w2+=(vo-84)/bins;Z5 w2=J-2.5,w2-.2);n=0;Yy<e7&&n<qp;a Km b=mv[a]X b<vo||(b==vo&&--fg<0)Xd j=n++W0&c=wb[a]R i=c.vn;T&z=vn[i]W0&t=y[j];t=x[c.src];c8[k][j]={(Xh)c.src,(Xh)i};t.q9=c.eb;t.v0.del(i);t.ez.del(z.qh);t.tm+=z.x8;t.zg=i;t.hash=c.code;}V0(x,y)O qj>=0 Z ids[qT];ids[qj]=id0;ix=wu;Yh=qj-1;k>=0;k--W3 z=c8[k][ix];ids[k]=z.vn;ix=z.em;}T p=Q;Yu=u8?r-pi[qj+1]:l;Yb<=qj Uk{T&z=vn[ids[u8?qj-k:k]]V j=z.at;j<z.to;j++)p[a++]=Q[j]O!q2(p))H;if(zw(p)>B)x5=U 32.,x5*1.35);Z5{x5=J 1.,x5*.91)X w6(p)>s.qF()+1.e-12)s.jc(p),Vt}}}Zx tt(Zw,X2,Y vi){Ys Zq<vi W3[l,r]=mr(s,qv)R a=r-l;np(s,qv,l,l+a,Y8(2),vi Hf};Y3 d4(Zw,W9){K>u6(N),wv(N);D k9=W8 Ys k9 Kl<qh){k9=Zn Yy<N Kl<qh;a++)L x8=1;x8<=4;x8++)L dir=0;dir<2;dir++)L d=1;d<N;d++){qx m;V2=J8(dir==0){Jp=a+x8;X3=Vz+d-1 Ut{Vz=a;X3=a+x8-1;Va=a-d O Va<0||X3>=N||Vz>X3)Y1 xh(Xz X W4)>V5&&jd(Xz){xd(Xz;k9=W8}Y9 Zq>=qh)Y1 Vx Z fs=N,lp=-1;Jg:x9[Kn])fs=U fs,X5)V u:z8[Kn])lp=J lp,Ux);u6[i]=fs;wv[i]=lp;}Yy+2<N Kl<qh;++a Z x=K9],cMax=U{W2,hi[x],u6[a]-1})V c=a+2;c<=cMax;++c Z y=J9]X lo[y]>a||wv[c]>=a)C qx m{};V2=1;Jp=-1;X3=c;uu(Xz X W4)>V5&&kv(Xz){xd(Xz;k9=W8 Y1}}}}Vt}Y3 xx(qc&x6,Uw&xz){qc x7;x7.jc(xz);D d5=x6.qt>B?x7.qt<x6.qt:x7.qt<=B&&x7.qF()>x6.qF()+V5;if(d5&&q2(xz)){x6=Q6(x7);qn(x6);}Ji ww(Zw,X2,S zh,S q0,Y kq){Zt c9{K>va,wx;Zh<ll>xv{0};}xn[2];K>ga(N,-1),ji(N,0)R za=0;Yw gv=1+Y8(6);Yh=zh;k<q0;Z vi=U q0,k+1+Y8(gv))Zj;k<vi;K3 Wc=Xg;c9&c=xn[za];ga[v]=za;c.va.Qd;ji[v]=S(c.va Z0);c.xv.Zk c.xv.Qc+U3);}za^=1 O Qj.Xc)H;L d=0;d<2;++d)Jg:xn[d].va Z yv=0;U1)if(ga[u]==1-d)yv=J yv,ji[u]);xn[d].wx.Zk yv);}Yw n0=Ke Z0,n1=Qj Z0,ui=2*(n1+1);Xu q3=-1e100;J5>dp((n0+1)*ui,q3);Zh<Zl char>z5(dp Z0,0);Yw q7=Xn(zh-1),u1=Xn(q0);Xu mw=Vr/Kc+s.qP)W0 ep=Yp u,Ug mw*sv(Wn Vp(Wn;};dp[0]=dp[1]=0;Z7<=n0;++i)Yn<=n1;++j Z xw=i*ui+2*j,k=zh+i+j;if(dp[xw]==q3&&dp[xw+1]==q3 Xd prev0=i?Ke[i-1]:q7,prev1=j?Qj[j-1]:q7;ll yz=L0+Z2[zh]+xn[0].xv[i]+xn[1].xv[j]V d=0;d<2;++d Z h=d?j:i,other=d?i:j;E c9&c=xn[d]X h==S(c.va Z0)||c.wx[h]>other Xd v=c.va[h]X k<Vc||k>X1 Vs f0=dp[xw]+ep(prev0,v),f1=dp[xw+1]+ep(prev1,v)R vx=d?xw
+3:xw+ui;dp[vx]=J f0,f1)-kq*Y(yz*Uf)/B;z5[vx]=f1>f0;}}S i=n0,j=n1,off=i*ui+2*j;S d=dp[off+1]+ep(Qj.Qc,u1)>dp[off]+ep(Ke.Qc,u1);K>p=Q;Yh=q0-1;k>=zh;--k Z kl=z5[i*ui+2*j+d];U2=d?Qj[--j]:Ke[--i];d=kl;}xx(s,p);Ji jw(Zw,X2,S qp,S er,Y kq,W9){Zt es{S J3,end,uj,my;ll xv,qg;};Zh<es>xm;K>wu(N)Vf Z b=U N,a+1+Y8(er));es u{a,b,0,N,Vk,Vq}V h=a;h<b;++h Wc=Q[h];wu[v]=xm Z0;u.uj=J u.uj,Vc-(h-a));u.my=U u.my,X1-(h-a));}xm.Zk u);a=b;}Yw n=xm Z0;qp=U qp,n);Yw ty=1<<(qp-1),x4=2*qp,jg=ty*x4;Xu q3=-1e100;K>d6(n*qp,0)V Xe=0;Xe<n;++Xe)U7<qp&&Xe+t<n;++t){E es&u=xm[Xe+t]V h=u.J3;h<u.end;++h)L p:z8[Q[h]]Z n6=wu[p]X n6>=Xe&&n6!=Xe+t)d6[Xe*qp+t]|=1<<(n6-Xe);}}Xu zu=Vr/Kc+s.qP);J5>zt(n*(4*qp+1))V a=0;a<n;++a)L b=K4,a-2*qp);b<U n,a+2*qp+1);++b Z x=Q[xm[a].end-1],y=Q[xm[b].J3];zt[a*(4*qp+1)+2*qp+b-a]=zu*sv(x,y)Vp(x,y);}J5>dp(jg,q3),ql(jg);Zh<Zl Xh>back((n+1)*jg);K>qk(ty),yw(1<<qp)V m=1;m<ty;++m)qk[m]=qk[m>>1]+(m&1)V m=1;m<(1<<qp);++m)yw[m]=(m&1)?1+yw[m>>1]:0;dp[qp-1]Q8 kf=0;kf<n;++kf F(kf&7)Qp Kl>=qh)H;fill(ql.Z1,ql.Us,q3)V m=0;m<ty;++m Z Xe=kf-qk[m]X Xe<0||Xe>=n Xd jx=m<<Ha(n-Xe<qp&&(jx>>(n-Xe))Xd qy=xm[Xe].J3;ll yz=L0+Z2[qy]V kg=jx;kg;kg&=kg-1){E T&u=xm[Xe+Xp(kg)];qy+=u.end-u.J3;yz+=u.xv V8 j4=((1<<U qp,n-Xe))-1)&~jx Zj;j4;j4&=j4-1 Z t=Xp(j4),b=Xe+t X(d6[Xe*qp+t]&~jx)||qy<xm[b].uj||qy>xm[b].my Xd wy=jx|(1<<t),kd=yw[wy],vx=(wy>>(kd+1))*x4+qp+t-kd;Y qj=q3;S kb Q8 z=0;z<x4;++z Ub vr=dp[m*x4+z]X vr==q3)C Yu=Xe+z-qp;if(a>=0)vr+=zt[a*(4*qp+1)+2*qp+b-a]X vr>qj){qj=vr;kb=m*x4+z;}Y9 qj==q3)C qj-=kq*Y(yz*xm[b].qg)/B;if(qj>ql[vx]){ql[vx]=qj;back[(kf+1)*jg+vx]=kb;}}}dp.V0(ql)V8 z=max_element(dp.Z1,dp.Z1+x4)-dp.Z1 X dp[z]==q3)H;K>p(N)R end=N;L kf=n;kf>0;--kf Z Xe=kf-qk[z/x4],n6=Xe+z%x4-qp;E T&u=xm[n6];end-=u.end-u.J3;J0(Q7+u.J3,Q7+u.end,p.Z1+end);z=back[kf*jg+z];}xx(s,p);Ji wz(Zw F N>18||Um<=B)H;Yw J1=1<<N;Zh<ll>yz(J1,L0),qj(J1,B+1);Zh<Zl char>z5(J1);K>yv(N,0)Qg)L p:z8[v])yv[v]|=1<<p;qj[0]Q8 zs=0;zs<J1;++zs F zs)yz[zs]=yz[zs&(zs-1)]+qO[Xp(zs)]X qj[zs]>B Xd qy=K2(zs)V zh=(J1-1)^zs;zh;zh&=zh-1 Wc=Xp(zh)X(yv[v]&~zs)||qy<Vc||qy>X1)C ll qt=qj[zs]+yz[zs]*Uf+U3*t3[v]R vx=zs|(1<<v)X qt<qj[vx]){qj[vx]=qt;z5[vx]=v;}}Y9 qj.Qc<=B){K>p(N)R zs=J1-1;Yh=W2;k>=0;--k){U2=z5[zs];zs^=1<<U2;}s.jc(p);Vt}}CW Wk w0(Zw,W9){K>xz(N),yv(N)Qg)U1)yv[v]|=1<<u;Zl ug=0;D yx=Zn T e9=[&](T&&self,Wr,S zs,ll yz,ll qt,Y g,Y e)->Zx{if((++ug&Jd)Qp Kl>=qh)yx=W8 if(yx||qt>B)H;if(k==N Ub f=w4(g)-Y(qt)/B-0.002*e;if(f>xt){s.jc(xz);Vt}H;}Vv Js!(zs&(1<<v))&&X1<k)H;Vv F(zs&(1<<v))||(yv[v]&~zs)||Vc>k Xd zg=k?xz[k-1]:-1;xz[k]=v;self(self,k+1,zs|(1<<v),yz+U3,qt+Uf*yz+t3[v]*U3,g+sv(Hd,e+rv(Hd Hf;e9(e9,0,0,L0,0,0,0)Uy!yx;Ji ur(Zw,W9 F N<=10||Zq>=qh)H;Zh<K>>qS(N+1);Zh<ll>tz(N+1,L0)R et=0;Yb<=N;K3){Vv F X1<k)tz[k]+=U3;Xl Vc<k&&X1>=k)qS[k].Qd;}et=J et,Vy qS[k]Z0)X et>20)H;}Zh<K>>uk(N+1,K>(N,-1));Yb<=N;K3)L Qi<Vy qS[k]Z0;++b)uk[k][qS[k][b]]=b;T w1=[&]Qw zu,Y qg)->K>{Zt St{M zs;Y5 zg;Y vr;S z5;};Zh<Zh<pair<Y5,Y5>>>vs(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,Jy,-1});Xa d7=1<<20,mz=24000;Zh<Zo>d8(d7,Qb);K>eu(d7,-1),v6;v6.reserve(16384);Wt;K3 F(k&7)Qp Kl>=qh)H{}R vt=0,j5=-1;K>elig;Vv)if(Vc<=k&&X1>=k){elig.Qd X X1==k F uk[k][v]>=0)vt|=1<<uk[k][v];Z5 j5=v;}}S szK=Vy qS[k]Z0,t0[22]V Qi<szK;++b)t0[b]=uk[Vu[qS[k][b]];Zt EI{S v,ob,nb;M cg;};Zh<EI>einf;Jg:elig){D blk=Zn M cg=0;U1 F Un<k Xd bu=uk[k][u]X bu>=0)cg|=1u<<bu;Z5{blk=W8 Y1}Y9!blk)einf
.Zk{v,uk[k][v],uk[Vu[v],cg});}T&curL=lay[k&1]W0&vb=lay[!(k&1)];vb.clear()V qy:v6){d8[qy]=Qb;eu[qy]=-1;}v6.clear()V si=0;si<Vy curL Z0;++si){E St&st=curL[si];M gb=W1 vt&~st.zs;S gc=K2(gb)+(j5>=0?1:0)X gc>1)C ll yz=tz[k];M mm=st.zs,proj=0;Ys mm Z b=Xp(mm);mm&=mm-1;yz+=qO[qS[k][b]]R nb=t0[b]X nb>=0)proj|=1u<<nb;}for(E T&ei:einf Wc=ei.v;if(ei.ob>=0&&((st.zs>>ei.ob)&1u)Qr gc==1 F j5>=0 F v!=j5)C}Xl ei.ob<0||!((gb>>ei.ob)&1u))C Y9(ei.cg&~st.zs)!=0)C M nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)I lk=st.zg>=0?(zu*sv(st.Hd Vp(st.Hd):Jy;Y nv=st.vr+lk-qg*Y(yz*Uf+U3*t3[v])*q4;Zo xo=((Zo)nm<<10)|(Zo)(v+1)R h=Uz xo*Jq)>>(64-20));Ys d8[h]!=Qb&&d8[h]!=xo)h=(h+1)&(d7-1)X d8[h]==Qb){d8[h]=xo;eu[h]=Vy vb Z0;v6.Zk h);vb.Zk{nm,(Y5)v,nv,si})Ut{S ix=eu[h]X nv>vb[ix].vr){vb[ix].vr=nv;vb[ix].z5=si;}}}Y9 vb.Xc)H{}X vb Z0>mz){V9(vb.Z1,vb.Z1+mz,vb.Us,[](E St&a,E St&b Jr a.vr>b.vr;});vb.Vl(mz);}vs[Vu.reserve(vb Z0)Zj T&v:vb)vs[Vu.emplace_back(v.zg,v.z5);}T&fin=lay[N&1]X fin.Xc)H{}R bi Q8 i=1;i<Vy fin Z0;++i)if(fin[i].vr>fin[bi].vr)bi=i;K>ord(N)R ci=bi;Yh=N;k>=1;--k){ord[k-1]=vs[k][ci].Vg;ci=vs[k][ci].Y6 J7 ord;}I qg=Vr;L it=0;it<5 Kl<qh;++it Ub zu=Vr/Kc+(U5?s.qP:xp.qP))W0 p=w1(zu,qg)X p.Xc)Y1 ll c=zw(p)I d9=xt;xx(s,p)X c>B)qg=U 1e6,qg*2.5+0.5);Xl qg>Vr)qg=J Vr,0.5*(Vr+qg));Xl it>=1&&fabs(xt-d9)<V5)Y1}}S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xu TL=atof(envs("ROUTE_TL","4.75"));RNG qv(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);ng();N Wv;L0=zp();B=zp();Qv.Vl(N);qO.Vl(N);j6.Vl(N);t3.Vl(N);vu=0;Xw){Qv[i]=fi();qO[i]=zp();j6[i]=zp();t3[i]=zp();vu+=Qv[i];v8+=j6[i]*L0+qO[i]*t3[i];}SR.assign(Zr)N*N,0)Hs]=U us(),100000u)Hs]|=U us(),1000u)<<17;S qT Wv;x9.Wu{});z8.Wu{})V e=0;e<qT;e++V1 Wv-1,v Wv-1;x9[u].Qd;z8[v].Zk u);}lo.Vl(N);hi.Vl(N);Xw){lo[i]Wv-1;hi[i]Wv-1;}qB=vu+100.0*(W2);q4=Vr/Qw)B;vc();Xw)m1[i]={S(qO Qs,Jf}I t1=0;Yy<N;a++Ub m Q8 Qi<N;b++)m=J m,sv(Uv);t1+=m;}vd=Kc+0.7*t1);rd=.15;mf();kj(Vr/vd);xl();Ku>jj;K>ew=kh([](S,Ug zo(v);}W5 ew.Xc||!q2(ew)){Vb gu(N,0);ew.clear();nh(gu,0,&ew);}He"edf",ew}W5 N>1)He"sidney",ja(y6(U TL*0.14,Zq+0.55)))}W5 N>1)He"nn",kh([](S zg,Ug zg<0?1e-9*zo(v):fn(Hd;})})I jb=J8(N>1&&N<=600)He"cc",ja(pl(jb))}W5 N>10)w9(jj,qv,TL*0.13);qc ku;D ex=Zn Y u7=-Z8;ll xa=numeric_limits<ll>::J);jj.Vl(1)Zj T&[name,p]:jj F!q2(p))C ll c=zw(p)I f=w6(p);D ey=!ex||(c<=B&&(xa>B||f>u7))||(c>B&&xa>B&&c<xa)X ey){ku.jc(p);ex=W8 u7=f;xa=c;}Y9!ex F!q2(ew))H 1;ku.jc(ew);}qn(ku);D exact=N<=10&&w0(ku,TL*0.8)X N>=2&&!exact){wz(ku);ur(ku,U TL*0.25,Zq+0.45)W5 ku.qt>B){jw(ku,qv,7,1,1e10,TL*0.2)V jm=0;jm<8&&ku.qt>B Kl<TL*0.18;++jm)ww(ku,qv,0,N,1e6)V t2=0;ku.qt>B Kl<TL*0.96;++t2){qc v7=ku;if(t2%3==1){E T&p=jj[Y8(jj Z0)].Y6;if(q2(p))v7.jc(p);}wi(v7,qv,U TL*0.96,Zq+TL*0.065)W5 v7.qt<ku.qt)ku=Q6(v7)X ku.qt>B)jw(ku,qv,7,1+Y8(5),1e10,TL*0.96);}}qn(ku);{S ul=0;Vx)ul+=hi[i]-lo[i];xf.jo=ul>.26*N*N&&qT<2*N;Y uc=N>=150&&ul>.22*N*N&&qT<3*N?.91:.82;ef(ku,qv,TL*(N<50?.962:uc),.7);ku=U5?ku:xp;if(N>=50&&!U5 Ub tm=Zq X Hc)wo.tp(ku,U TL*.945,tm+TL*0.05));uq()I preBF=xt;G Band w;w.tt(ku,qv,TL*.98)X Hc&&xt>preBF+V5 Kl<TL*.990){ku=xp;wo.tp(ku,U TL*.992,Zq+TL*0.015),K4,Hc-960)Hf}qc s=U5?ku:xp;d4(s,TL*0.994)X!U5 Kl<TL){s=xp;d4(s,TL);}}Uw&yy=(!U5&&q2(xp.p)&&zw(xp.p)<=B)?xp.p:ku.p;string buf;Wt Uk{buf+=to_string(yy[xy?W2-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str()
,stdout)Uy 0;}
