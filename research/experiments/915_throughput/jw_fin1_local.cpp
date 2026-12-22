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
using namespace std;using ll=long long;static chrono::steady_clock::time_point T_START;static clock_t CPU_START;static bool CPU_BUDGET=false;typedef int VI __attribute__((vector_size(32)));typedef unsigned VU __attribute__((vector_size(32)));typedef float VF __attribute__((vector_size(32)));typedef short VH __attribute__((vector_size(32)));typedef long long VL __attribute__((vector_size(32)));typedef char VC __attribute__((vector_size(32)));typedef short VS __attribute__((vector_size(16)));typedef unsigned char VB __attribute__((vector_size(8)));typedef int VX __attribute__((vector_size(32),aligned(4)));
#define AL __attribute__((always_inline))
#define AI AL static inline
#if defined(__x86_64__)
#if !defined(__clang__)
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#endif
AI VI qw(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fi(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned yx(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool d3(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned halves(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int peak16(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
#else
AI VI qw(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI fi(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned yx(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool d3(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}AI unsigned halves(VH x_){unsigned r_=0;for(int l_=0;l_<16;l_++)r_|=(x_[l_]?3u:0u)<<2*l_;return r_;}AI int peak16(VH x_){int r_=x_[0];for(int l_=1;l_<16;l_++)r_=x_[l_]>r_?x_[l_]:r_;return r_;}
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
#define V for(int
#define Y double
#define S int
#define U return
#define I const
#define B static
#define Zg ;for(
#define W continue;
#define Zi uint32_t
#define F float
#define T unsigned
#define Zl vector
#define Zm size_t
#define Zn uint64_t
#define Zo false;
#define X ;if(
#define Zq i=0;i
#define J [505]
#define Zs struct
#define Z s.p
#define Zu void
#define E auto
#define Zw u=0;u<N;u++)
#define Zx inline
#define Zy begin()
#define Zz push_back(
#define Z0 qc&s
#define Z1 memcpy(
#define Z2 qj[j]
#define Z3 __builtin_shuffle
#define Z4 elapsed()
#define Z5 bool
#define Z6 V j=0;j
#define Z7 )U Zo
#define Z8 V Zq
#define P ){S
#define Ya I Z0,I qs&m
#define Yb Z0,I qs&m
#define Yc I Z0
#define Yd V k=0;k
#define Ye U true;
#define Yf S a=m.a,b=m.b,c
#define Yg V k
#define Yh s.PO
#define Yi I S
#define Yj -numeric_limits<Y>::infinity()
#define D ;V
#define Yl s.PP
#define Ym s.q4
#define H ){if(
#define Yo __builtin_convertvector
#define Yp 524287)
#define Yq Zl<S
#define Yr else
#define Ys while(IN[IP]>='0'&&IN[IP]<=
#define Yt a=m.a,b=m.b,c
#define Yu (S a,S b)
#define Yv V j
#define Yw alignas(32
#define Yx sizeof(S)
#define Yy (VF*)
#define Yz ;}B Zx
#define Y0 B Zx
#define R ;S
#define Y2 constexpr
#define L min(
#define Y4 break;
#define M ;}if(
#define Y6 Z8<N;i++
#define Y7 fill_n
#define Y8 .size()
#define Q max(
#define Xa [&](S
#define Xb }if(
#define Xc Z6<N;j++
#define Xd resize
#define Xe B Zu
#define Xf r.qh
#define Xg >>19)
#define Xh w=0;w<WN;w++
#define Xi B S
#define Xj I F
#define Xk B Y
#define Xl empty()
#define Xm Z[k]
#define Xn Z8<n;i++
#define Xo 131071)
#define Xp s.at
#define Xq qg.qk
#define Xr &65535
#define Xs [512]
#define C ;Y
#define Xu assign(
#define Xv Y zm,Y qf,Y
#define Xw clamp(
#define Xx u][v]
#define Xy int16_t
#define Xz m.c
#define X0 s,m)
#define X1 nth_element
#define X2 s.qm
#define X3 qg.qp[u]
#define X4 Ym[v]
#define X5 Yr if(
#define X6 ;Yd<N;k++
#define X7 short
#define O m.a
#define X9 x=Z[a],y=Z
#define Va s,m
#define Vb v=0;v<N;
#define Vc I Y
#define Vd Xg*.000002
#define Ve data()
#define Vf (IN[IP++]-'0')
#define Vg Z[i
#define Vh N;k++
#define Vi __builtin_ctz
#define Vj copy_n
#define Vk s.zt
#define Vl while(
#define Vm ;k++)
#define Vn uint16_t
#define Vo zh.qh
#define Vp k+1]
#define Vq IN[IP]==
#define Vr i][j]
#define Vs Xa i,S j
#define Vt r=0;r<K;r
#define Vu )D a=0;a<N;
#define Vv ph.end(),greater<F>())
#define Vw zh.qp()
#define Vx m.b
#define Vy Yg=a;k
#define Vz *X2-0.002*rv
#define V0 __builtin_ctzll
#define V1 .clear()
#define V2 *Yy(m
#define V3 m.z9
#define V4 >>32)
#define V5 template
#define V6 second
#define V7 Zg Zm
#define V8 m.dC
#define V9 Yc,RNG
#define Ua B Y2 S
#define Ub qb::qu
#define Uc 0,sizeof
#define Ud qp()
#define Ue .001*X2
#define Uf swap
#define Ug .001
#define Uh P u
#define Ui )W Y
#define Uj Xz+1
#define Uk zd(0,N-1)
#define Ul Z0,qb&w,RNG&r,Xv qa
#define Um Gi+=m.pk;s.Ei+=m.pl
#define Un N-1
#define Uo qf,qa
#define Up memset
#define Uq s.q9+=V8;s.Um;s.kn(
#define Ur s.q9
#define Us I VF*
#define Ut 1.0
#define Uu (I VH*)
#define Uv qt(s);
#define Uw =(S)zb()
#define Ux >>17)
#define Uy S((
#define Uz hi[v]
#define U0 v:xt[u]
#define U1 Z8<N;++i
#define U2 ]X v<0 Z7
#define U3 uw[v][Xf(L nr[v]
#define U4 >>16
#define U5 ;}Zu
#define U6 ;}Yr
#define U7 lo[v]
#define U8 0;V
#define U9 )W S
#define Wa Zl<F>
#define Wb s,zh,m
#define Wc v=0;Ys'9')v=v*10
#define Wd x=Z[p1],y=Z[p2
#define We B Z5
#define Wf Z7 S
#define Wg I VI
#define Wh Z2]
#define Wi xs.qz
#define Wj p[k]
#define Wk hi[u]
#define Wl Ym[u]
#define Wm Yh[b]-Yh[a]
#define Wn Yl[b]-Yl[a]
#define Wo 0;Y
#define Wp i++)
#define Wq V Vb v++
#define Wr (k+1)*G.KS]
#define Ws Uo,q2-1)){jc.yu
#define Wt Yu{U(a<0||b<0)
#define Wu I Zi qQ=524287u;m.pk=Uy n1&qQ
#define Wv -Yh
#define Ww S a,S
#define Wx [i])
#define Wy KS)*p;v
#define Wz xh(Va,1,qf)
#define W0 Ug+38*L.01,X2)
#define W1 first
#define W2 V Zw
#define W3 Y0 Z5
#define W4 -Yl
#define W5 ;memmove
#define W6 ;}S
#define W7 (Zi)
#define W8 I Yq>
#define W9 St<WN
#define Qa lo[u]
#define Qb u,v)
#define Qc (q3&16383)
#define Qd k*KS),
#define Qe V7 q=0;q
#define Qf P p1=O,p2=Xz
#define Qg X1(ph.Zy,ph.Zy
#define Qh P Yt=m.j,d=Uj
#define Qi Y)Gi*0.001;qL=(Y)Ei*0.001
#define Qj Xg)-Uy o1 Xg+(o2 Xg+(o3 Xg
#define Qk pl+=Uy t Ux+(z Ux)-Uy l Ux
#define Ql {0,1,2,3,4,5,6
#define Qm S(je Wx,Xy(lo Wx,Xy(hi Wx
#define Qn (Zm
#define Qo ){Y
#define Qp ve[k]
#define Qq v0[Xf(xa)]
#define Qr t=0;t<ns;t+=8)
#define Qs Q 0.,v8.z7-m9)-m8-1.e-12
#define Qt ;U
#define Qu qs&m
#define Qw m.pl
#define Qx qs m X!jr(Wb)Ui d=xh(Va
#define Qy Vs H i<0||j==N)U 0.;S
#define Qz top
#define Q0 B Zl
#define Q1 (Y
#define Q2 I{U
#define Q3 (S)(((Zn
#define Q4 2*i+1],VI
#define Q5 X t>qx)Y4 Y qy=(t-q1)
#define Q6 sr(Qb&Xo+((sr(Qb Ux<<19
#define Q7 zn>=0?zn:kx[Vw&4095]/zm
#define Q8 char
#define Q9 1ULL<<
#define Ja S k
#define Jb w.q0
#define Jc Vm if(k
#define Jd in[k]
#define Je *(VI*)
#define Jf );Qw=Uy n1 Xg+(n2 Xg+(n3
#define Jg jh.p.Xl
#define Jh Z8<8;Wp
#define Ji y==x||y==x+1
#define Jj vy[x]+vd[y]-
#define Jk w]&~s.b[w]X
#define Jl 0xD6E8FEB86659FD93ull
#define Jm ==0
#define Jn true;
#define Jo w.zf(m)
#define Jp W if(!xg(X0)W xd(X0
#define Jq Ya P Yt=Xz,df=b-a,dh
#define Jr pk+=Uy t&Xo+(z&Xo)-Uy
#define Js G.Wh=xq::qL;Yv:G.Jd P
#define Jt nc>2*Zm(xe)+256)ya(xe
#define Ju V7 Zq<Qn)N*N;Wp SR[i]
#define Jv D Zw
#define Jw J J
#define Jx ++P
#define Jy ){U
#define Jz end()
#define J0 qd[Xx
#define J1 ){E
#define J2 0;S
#define J3 r.Ud
#define J4 Yw)F
#define J5 ra[Wh
#define J6 ca[Wh
#define J7 1]:N
#define J8 KS)*c
#define J9 V5<S WN
#define Ka )v->reserve
#define Kb J6==j)J6=qL,e4(Z2)D j
#define Kc Y qf,Y qa
#define Kd Yd<N;++k
#define Ke V a=0;a
#define Kf p7+(b-a)
#define Kg I W9>&s=xo
#define Kh SR[Qn)a*N+b
#define Ki w=0;w<qS;w++
#define Kj a=0,b=0,c=0
#define Kk Z7 V3=2;O=a;Vx=b;Xz
#define Kl 56&15)<vz&&na)u=xv[(
#define Km &](VI q)AL{VI x=qw(qJ
#define Kn Qt(Jj(q&Yp*Ue+(q Vd)
#define Ko 32);a=vlg(a)*F(occ)
#define Kp Xj cc=G.j5*qv/G.j8*G
#define Kq ly=&en[Wr,*ln=&e6[Wr
#define Kr L 1.,
#define Ks a,b)
#define Kt [n++]
#define Ku &&Xq>=4
#define Kv x9[u]
#define Kw Vg-1]
#define Kx i,j)
#define Ky (q3&8191)Jm
#define Kz ++z2){U1 Qo ql=-1e6
#define K0 0;r<2;r++){I X7 sh
#define K1 0;e<WN;e++)for(Zn b
#define K2 Uy o1&qQ)+(o2&qQ)+(o3
#define K3 Jr l&Xo+(h&Xo);m.Qk
#define K4 Qy x=Vg],y=Z[j];T
#define K5 Us l=(Us)(LS+c*LK),
#define K6 .002
Zs RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Ud{s^=s<<13;s^=s>>7;s^=s<<17;U s;}Y uni(Jy(Ud>>11)*(Ut/9007199254740992.0)W6 qh(S n Jy(S)(((Ud V4*(Zn)W7 n)V4;}};Q0<Q8>IN;B Zm IP=0;Xe t7(){IN.Xd(1<<22);Zm x8=0 Zg;;H x8==IN Y8)IN.Xd(IN Y8*2);Zm r=fread(IN.Ve+x8,1,IN Y8-x8,stdin)X r==0)Y4 x8+=r;}IN.Xd(x8);IN.Zz 0);}Xe uj(){Vl IN[IP]&&(Vq' '||Vq'\n'||Vq'\r'||Vq'\t'||Vq'\v'||Vq'\f'))IP++;}B ll zb(){uj();ll Wc+Vf;U v;}B Zi vh(){uj();Zi Wc+W7 Vf;v*=1000;if(Vq'.'){IP++;Zi zi=100;Ys'9'){v+=zi*W7 Vf;zi/=10;}}U v;}Xk wp(){uj()C Wc+Vf X Vq'.'){IP++C f=0.1;Ys'9'){v+=Vf*f;f*=0.1;}}U v;}Xi N;B ll L0,qP;Q0<Y>Qv;Q0<ll>qR,je,b7;Q0<Zi>SR;Q0<Yq>>xt,kf;B Yq>lo,hi;Xk jm,qC;Y0 Zi sr Wt?0u:Kh]Yz Y sv Wt?0.0:Q1)(Kh]&0x1FFFFu)*0.001 Yz Y rv Wt?0.0:Q1)(Kh]Ux*0.001 Yz Y wc(Y G Jy qC==0?0.0:log(Q jm+G,1e-12));}Xk qv=Ut;Y0 Y we(Y G,Y qm,Y dG H qC==0)U 0.0;if(qm>Ut||jm+G+dG<Ut)U wc(G+dG)-wc(G)C x=dG*qm;if(x>=0.05||x<=-0.05)U wc(G+dG)-wc(G)Qt x*(Ut-x*(0.5-x*(Ut/3.0-x*0.25)))Yz Y uk(Y z Qo zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t wq=(int32_t)(12102203.0f*(F)zc+1064986823.0f);F r;Z1&r,&wq,sizeof r)C v=z>-20.0?Q1)r:0.0;U z>=0.0?Ut:v;}We z8;B ll jf;B ll jo(W8&p){ll h3=0,c=jf;V a:p){c+=je[a]*h3;h3+=qR[a];}U c;}Xe yb(W8&p,ll&Gi,ll&Ei){Gi=Ei=0;Yd+1<Vh){Zi v=SR[Qn)Wj*N+p[Vp];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xe b8(W8&p,Y&G,Y&qL){ll Gi,Ei;yb(p,Gi,Ei);G=(Qi;}Xk b9(W8&p Qo G,qL;b8(p,G,qL)Qt wc(G)-Q1)jo(p)/Q1)qP-0.002*qL;}We xf(W8&p H(S)p Y8!=N Z7 Yq>q4(N,-1)X6 H Wj<0||Wj>=N||q4[Wj]!=-1 Z7 q4[Wj]=k;}W2{if(q4[u]<Qa||q4[u]>Wk Z7 V U0)if(q4[u]>=q4[v]Z7}Ye}Zs e8{S o,p;Xy e,l;};B e8 yd J;B Yq>pn;Xi kg=0;Q0<Zn>kh,ka;W3 wr Yu{U(kh[Qn)a*kg+(b>>6)]>>(b&63))&1ULL Yz Z5 wt Yu{I Zn*da=&ka[Qn)a*kg],*ab=&kh[Qn)b*kg]D w=0;w<kg;++w)if(da[w]&ab[w])Ye U Zo}W3 pq Yu{U a!=b&&!wr(Ks&&Q lo[a]+1,lo[b])<=L hi[a]+1,hi[b])&&!wt(Ks;}CW Xe jx(){Yq>ki(N,0)Jv V U0)ki[v]++;pn V1;Yq>st;W2 if(!ki[u])st.Zz u);Vl!st.Xl Uh=st.back();st.pop_back();pn.Zz u)D U0)if(--ki[v]Jm)st.Zz v)W6 qS=(N+63)/64;kg=qS;Zl<Zn>wu(Qn)N*qS,0),cu(Qn)N*qS,0)D i=Un;i>=0;i--Uh=pn[i]D U0){wu[Qn)u*qS+v/64]|=Q9(v%64)D Ki)wu[Qn)u*qS+w]|=wu[Qn)v*qS+w];}}Y6 P v=pn[i]D u:kf[v]){cu[Qn)v*qS+u/64]|=Q9(u%64)D Ki)cu[Qn)v*qS+w]|=cu[Qn)u*qS+w];}}kh=cu;ka=wu;E ye=[&](I Zl<Zn>&bs,S u){Yq>ve;V Ki){Zn x=bs[Qn)u*qS+w];Vl x P b=V0(x);ve.Zz w*64+b);x&=x-1;}}U ve;}D round=0;round<4;round++){Z5 jp=Zo V i=Un;i>=0;i--Uh=pn[i];Yq>d=ye(wu,u)X d.Xl)W Yq>hs;V v:d)hs.Zz Uz);sort(hs.Zy,hs.Jz)R ql=Wk V7 k=0;k<hs Y8 Vm ql=L ql,hs[k]-(S)(k+1))X ql<Wk){Wk=ql;jp=Jn}}Y6 P v=pn[i];Yq>a=ye(cu,v)X a.Xl)W Yq>ls;V u:a)ls.Zz Qa);sort(ls.rbegin(),ls.rend())R ql=U7 V7 k=0;k<ls Y8 Vm ql=Q ql,ls[k]+(S)(k+1))X ql>U7){U7=ql;jp=Jn}Xb!jp)Y4}}We t8(I Zl<Q8>&kj,S q1,Yq>*ve=nullptr){Yq>ki(N,0)Jv if(!kj[u])V U0)ki[v]++;Zl<Yq>>ul(N+1);priority_queue<pair<S,S>,Zl<pair<S,S>>,greater<pair<S,S>>>ps;E yf=Xa v,Ja H U7<=k)ps.push({Uz,v});Yr ul[U7].Zz v);}Jv if(!kj[u]&&ki[u]Jm)yf(u,q1);Yg=q1;k<Vh){V v:ul[k])ps.push({Uz,v});ul[k]V1 X ps.Xl Z7 E[h,v]=ps.Qz();ps.pop()X h<k Z7 if(ve)ve->Zz v)D w:xt[v])if(--ki[w]Jm)yf(w,k+1);}Ye}V5<class wv,class db>B Yq>vt(wv kk,db dd){Yq>kl(N),f4(N),ww;Zl<Q8>kj(N)D Vb++v){kl[v]=kf[v]Y8;++f4[Uz];}Kd P qk=0,wx=k Zg;wx<N;++wx){qk+=f4[wx]X qk>=wx-k+1)Y4}S ql=-1,zp=k?ww.back():-1;Y zl=Yj D Vb++v H kj[v]||kl[v]||U7>k||Uz>wx||Uz<k Ui x=kk(zp,v)X x>zl){ql=v;zl=x;}Xb ql<0)U{};ww.Zz
ql);kj[ql]=1;--f4[hi[ql]]D v:xt[ql])--kl[v];dd(ql);}U ww;}B Yq>km(I function<Y(S,S)>&kk Jy vt(kk,[](S){});}B Yq>vu(W8&t9){Yq>pt(N)X6)pt[t9[k]]=k;U km(Xa,S v Jy-Q1)pt[v];});}Xk vv=Ut;Y0 Y h4 Yu{U sv(Ks-0.002*vv*rv(Ks;}Xk um(S v Jy qR[v]Jm?1e18:Q1)je[v]/Q1)qR[v];}HX B Zi qd Jw;Yw)Xi fa J Xs;B F yg;Zs e9{S v;e9(ll x=0):v(S(x)){}operator ll()Q2 v;}};Zs qc{Yq>p,q4;e9 PO[520],PP[520];Zi zt Xs={}R lw Xs={};ll q9=0,Gi=0,Ei=Wo G=0,qL=0,qm=Ut;Zu kn(){G=(Qi;qm=(jm+G>=Ut)?(Ut/(jm+G)):2.0 U5 x6(W8&rb){p=rb;q4.Xu N,0);Uk;q9=jo(p);yb(p,Gi,Ei);kn()U5 zd(Ww c){Vy<=c Vm{q4[Wj]=k;PO[Vp=PO[k]+qR[Wj];PP[Vp=PP[k]+je[Wj];}Yg=Q a-1,0);k<=c Vm un(k)U5 un(Ja Uh=Wj R v=k+1<N?p[Vp:N;zt[u]=v<N?J0:0;lw[u]=Xy(fa[Xx);}Y qE()Q2 wc(G)-Q1)q9*qv-0.002*qL W6 at(Ja)Q2(k<0||k>=N)?-1:Wj;}};Zs qs{S z9=0,Kj,pk=0,pl=0,j=0;ll dC=0;};Y0 Zi uq Yu{U a<0||b<0?0u:qd[a][b]Yz Zu zx(Yc,Qu P Yt=Xz;S pa=Xp(a-1),x1=Z[a],xb=Z[b-1],y1=Z[b],yc=Z[c],nc=Xp(c+1);Zi o1=uq(pa,x1),o2=uq(xb,y1),o3=uq(yc,nc),n1=uq(pa,y1),n2=uq(yc,x1),n3=uq(xb,nc);Wu)+(n2&qQ)+(n3&qQ))-K2&qQ)Jf Qj);ll OA=Wm,PA=Wn,OB=Yh[c+1]Wv[b],PB=Yl[c+1]W4[b];V8=OB*PA-OA*PB Yz Z5 qi(Jq=c-b+1;if(df<=dh){Vy<b Vm V y:xt[Xm]P q=Ym[y]X q>=b&&q<=c Z7}}Yr{Yg=b;k<=c Vm V x:kf[Xm]P q=Ym[x]X q>=a&&q<b Z7}}Ye}W3 vf(Jq=c-b+1;Vy<b Jc+dh>hi[Xm]Z7 Yg=b;k<=c Jc-df<lo[Xm]Z7 U qi(X0 Yz Zu ur(Yb P*p=Z.Ve+O,x=Vx-O,y=Uj-Vx,t J X x<y){Z1 t,p,Yx*x)W5(p,p+x,Yx*y);Z1 p+y,t,Yx*x)U6{Z1 t,p+x,Yx*y)W5(p+y,p,Yx*x);Z1 p,t,Yx*y);}s.zd(O,Xz)Yz Zu wf(Yc,Qu Qf;S Wd],a=Xp(p1-1),b=Z[p1+1],c=Z[p2-1],d=Xp(p2+1);Zi o1=uq(a,x),o2=uq(x,b),o3=uq(c,y),o4=uq(y,d),n1=uq(a,y),n2=uq(y,b),n3=uq(c,x),n4=uq(x,d);Wu)+(n2&qQ)+(n3&qQ)+(n4&qQ))-K2&qQ)+(o4&qQ)Jf Xg+(n4 Qj+(o4 Xg);ll OM=Yh[p2]Wv[p1+1],PM=Yl[p2]W4[p1+1];V8=(qR[y]-qR[x])*PM+qR[y]*je[x]+OM*je[x]-qR[x]*je[y]-OM*je[y]Yz Z5 xu(Ya Qf,Wd]D z:xt[x]P q=Ym[z]X q>p1&&q<=p2 Z7}V z:kf[y]P q=Ym[z]X q>=p1&&q<p2 Z7}Ye}W3 vw(Ya Qf,Wd]X hi[x]<p2||lo[y]>p1 Z7 U xu(X0 Yz Zu wg(Yb){Uf(Z[O],Z[Xz]);s.zd(O,Xz)Yz S pw(RNG&zh H N<=1)U 1;Zn r=Vw;Zi rc=W7(r V4,rd=W7 r;S lim=(rd<3435973837u)?L Un,12):(Un)Qt 1+Q3)rc*W7 lim)V4;}Q0<Yq>>q6;B Yq>vx,x9;Xk vy J,vd J,qn Jw,ja,us,ko;Xi q2;Xk f5 Jw,cv;B ll dj Jw;Xi dk J,wy J;Xe ut(){W2{S l=0,n=0;ll a J;Wq)if(u!=v H wr(Qb||Uz<=Qa)++l;X5!wr(v,u)&&U7<Wk)a Kt=qR[v]*je[u]-qR[u]*je[v];}sort(a,a+n);ll*p=dj[u];p[l]=0;Yd<n;++k)p[l+Vp=p[l+k]+a[k]R x=dk[u]=Q l,Qa),y=wy[u]=L l+n,Wk);ll z4=*min_element(p+x,p+y+1);Yg=x;k<=y Vm Wj-=z4;}W2 Wq P l=Q dk[u],dk[v]-1),r=L wy[u],wy[v]-1)X l>r){f5[Xx=1e5;W}E f=Xa k Jy dj[u][k]+dj[v][Vp;};Vl l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yr r=m;}f5[Xx=qv*f(l);}}Xe jg(Y t){ja=.72;us=.55;ko=.48;q2=4;V u=0;u<N;++u)V Vb++v)qn[Xx=pq(Qb?sv(Qb*t-K6*rv(Qb-cv*f5[Xx:-1e9;V z2=0;z2<q2;Kz,V6=ql;Z6<N;++j Qo q=z2%2?qn[j][i]-vy[j]:qn[Vr-vd[j]X q>ql)V6=ql,ql=q;X5 q>V6)V6=q M ql<-10)ql=0;if(V6<-10)V6=ql;Y&x=z2%2?vd[i]:vy[i];x=.55*x+.45*(us*V6+(1-us)*ql);}}}Xe jq(Yc){V z2=0;z2<2;Kz;Z6<N;++j H Ym[z2%2?i:j]==1+Ym[z2%2?j:i]Ui q=z2%2?qn[j][i]-vy[j]:qn[Vr-vd[j];ql=Q q,ql)M ql<-10 Ui&x=z2%2?vd[i]:vy[i];x=(x+ql)*.5;}}}Xe zy(){q6.Xu N,{}Vu++a J1&x7=q6[a]D b=0;b<N;++b)if(pq(Ks)x7.Zz b)R qk=L 24,S(x7 Y8));partial_sort(x7.Zy,x7.Zy+qk,x7.Jz,Xa x,S y Jy qn[a][x]-ja*vd[x]>qn[a][y]-ja*vd[y];});x7.Xd(qk);}vx.Xu(Zm)N*24,0);x9.Xu N,0 Vu++a){x9[a]=(S)q6[a]Y8;copy(q6[a].Zy,q6[a].Jz,vx.Zy+Qn)a*24);}}Zs py{S qp J[16];T Q8 cx J[16][16],x0 J[16];Zu vi(){Y6
)Z6<qk;j Jx n=0;Yd<qk Vm if(qp[i][k]>=0&&qp[i][k]!=qp[Vr)cx[Vr Kt=k;x0[Vr=n;}}S pz(S i,S j,T p3 P n=x0[Vr;U n?cx[Vr[(p3*n)>>8]:j W6 qk=0,qj=Wo kb[16]{};Zu dm(Yc,Y kq H qk==16 P f6=0,dn=-1,wz=J2 re[16]{};Yd<Un;++k J1 x7=qp[Xm];Z6<16;j++)re[j]+=x7[j]==Z[Vp;}Z8<16;i++H re[i]>dn)dn=re[i],f6=i;if(kb[i]<kb[wz])wz=i;}qj=dn*10>=N*9?f6:wz;if(kq<kb[qj])U;}kb[qj]=kq;U1)qp[Vg]][qj]=Xp(i+1);qj=(qj+1)&15;qk=L qk+1,16);vi();}};B py qg;Xi za J,ze J;Xi p4 J,xv J,na;Xi cy,vz;Xk cz,yh;Xe jy(V9&zh H N<4)U;Xk ev J,w0 J;Z8+1<N;++i P a=Vg],b=Vg+1];ev[i]=sv(Ks Vz(Ks R w1=0;Z6<Xq;j++)w1+=qg.qp[a][j]==b;p4[a]=w1;ev[i]+=cz*(Ug+40*X2)*w1/16.;w0[i]=ev[i];}na=0;p4[Z.back()]=0;Xc)if(p4[j]<cy)xv[na++]=j;S c2=((Un)*58)/100;X1(w0,w0+c2,w0+(Un))C thr=w0[c2]R q1=0;U1 H i+1==N||ev[i]<thr||i-q1+1>=16||!Vo(16)){Yg=q1;k<=i;++k){za[Xm]=i-k+1;ze[Xm]=k-q1+1;}q1=i+1;}}}Xi v0 J,xa=0;Xk yl J;Xe kr(Yc){B pair<Y,S>z7 J;S n=0;Yd+1<N;++k P a=Xm,b=Z[Vp C v=sv(Ks Vz(Ks;z7 Kt={v-Q v,yl[a])-ko*vd[b],a};}xa=Q 1,L n,N/10));X1(z7,z7+xa-1,z7+n);Z8<xa;++i)v0[i]=z7[i].V6;}We jr(V9&zh,Qu,T qe=0){Zn r0=Vw;Zi b0=W7(r0 V4,b1=W7 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)P x=Q3)b1*W7 N)V4,y;{Yi xb=Ym[v0[((b1 U4)*W7 xa)U4]],h5=-(S)((xa!=0)&((b1&0xFFFFu)<16384u));x=(xb&h5)|(x&~h5);}Yi px=Z[x];I Zi cs=L qe?qe:24u,W7 x9[px]);Zn r1=Vw R v1=0;if(qe Ku&&(r1 V4<1073741824u P v=qg.qp[px][Vo(Xq)U2 y=X4;}X5!cs||W7(r1 V4<687194767u)y=Q3)W7 r1*W7 N)V4;Yr{Zi k1=1u+W7(((Zn)W7 r1*cs)V4 R ym=vx[Qn)px*24+Vo((S)k1)];y=Ym[ym&0xFFFF];v1=ym U4 M Ji Z7 Zn r2=Vw R rg=(qe||W7(r2 V4<2576980378u)?L 6,N):N;S jz=1+Q3)W7 r2*W7 rg)V4;I Z5 lt=x<y;Z5 sd=(r2&1ULL)!=0;if(v1&&((r2>>40)&3ULL))sd=(v1==2)X qe&&((r2>>42)&7ULL)<3ULL P rh=sd?za[Z[y]]:ze[px];jz=rh W6 a1=sd?x+1:Q 0,x-jz+1),b1p=sd?y:x+1,c1=sd?L Un,y+jz-1):y-1;S b2=sd?L x,y+jz):Q y+1,x-jz+1);V3=0;O=lt?a1:y;Vx=lt?b1p:b2;Xz=lt?c1:x;zx(X0;Ye}if(N>=3&&b1<1073741824u P p1=Vo(N),d=1+pw(zh),p2=p1+d;if(p2>=N Z7 V3=1;O=p1;Xz=p2;Vx=-1;wf(X0;Ye}Zi rl=W7(Vw V4 R x8=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)x8=4+Vo(5)R d=pw(zh),i=Vo(N);I Z5 fw=(Vw&1ULL)!=0;V3=0;O=fw?i:i-d;Vx=fw?i+x8:i;Xz=fw?i+x8+d-1:i+x8-1;if(O<0||Vx<=O||Xz<Vx||Xz>=N Z7 zx(X0;Ye}W3 ri(V9&zh,Qu,S j6,S p5){Zn r=Vw R x=Vo(N),y X(r&7)<2&&xa)x=Ym[v0[Vo(xa)]]R u=Z[x]X(r&24)&&Kv)y=Ym[vx[24*u+Vo(1+Vo(L 12,Kv)))]Xr];X5(r&32)Ku P v=X3[Vo(Xq)U2 y=X4 U6 y=Vo(N)X Ji Wf a=L x+1,y),c=Q x+1,y)R p=1+Vo(j6),q=1+Vo(j6)X(r&192)Jm)p=za[Z[y]],q=ze[u]X((r>>12)&15)<(T)p5)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U6 b=a+p,d=c+q;if(a<0||b>=c||d>N Kk=d-1;m.j=c;E f7=Vs P x=Xp(i-1),y=Xp(j-1),v=Xp(i),w=Xp(j);Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.K3+(h Ux);};f7(a,c);f7(b,d);V8=(Yh[d]Wv[b])*(Yl[c]W4[a])-(Yl[d]W4[b])*(Yh[c]Wv[a]);Ye}W3 p6(Ya Qh;Vy<b Vm V v:xt[Xm])if(X4>=b&&X4<d Z7 Yg=c;k<d Vm V v:kf[Xm])if(X4>=b&&X4<c Z7 Ye}W3 w2(Ya Qh;Vy<b Jc+d-b>hi[Xm]Z7 Yg=c;k<d Jc+a-c<lo[Xm]Wf xr=d-c-(b-a)X xr)Yg=b;k<c Jc+xr<lo[Xm]||k+xr>hi[Xm]Z7 U p6(X0;}Xe wh(Yb Qh;S p7 J;E p=Z.Ve;copy(p+a,p+b,p7);copy(p+c,p+d,Kf)W5(p+a+(d-c),p+b,(c-b)*Yx);copy(p7,Kf,p+d-(b-a));copy(Kf,Kf+(d-c),p+a);s.zd(a,d-1)Yz Z5 xg(Ya Jy V3==2?w2(X0:V3==0?vf(X0:vw(X0 Yz Zu xd(Yb H V3==2)wh(X0;X5 V3==0)ur(X0;Yr wg(X0;Uq)Yz Y xh(Ya,S w3,Y qf=Ut H w3==0)U-Q1)V8*qv;Vc v=we(s.G,X2,Q1)m.pk*0.001)-qf*Q1)V8*qv-Q1)Qw*2e-6;U(Ur+V8>qP&&V8>0)?Yj:v;}Xk uu(V9&zh,S w3 Qo fb=J2 dq=U8 it=0;it<
4000&&dq<600;it++){Qx,w3)X d<0&&isfinite(d)){fb+=-d;dq++;}}U dq?(fb/dq)/0.9:1e-6;}B qc jh;Xk j2=Yj;Xe qt(Yc H Ur>qP)U;Y f=s.qE()X f>j2){j2=f;jh=s;}}Xe p8(Z0,RNG&zh,Y qx){qc ks=s;Y T0=uu(s,zh,0),qN=T0,zm=Ut/qN,q1=Z4 Zg long it=0;Ur>qP;it++H(it&255)Jm Qo t=Z4 Q5/Q 1e-9,qx-q1);qN=T0*pow(1e-4,qy);zm=Ut/qN;}Qx,0)X d<0&&zh.uni()>=uk(d*zm))Jp X Ur<ks.q9)ks=s;}s=std::move(ks);}Zs qb{Ua qo=1000000;Z5 zu=Zo S qz=0,q0 J={},qO[520],zj J;Yw)Xy w4[528]{},w5[528]{},qn[528]{},ds[32],dw[32];Zu dx(Ww e){V g=a>>4;g<=(e-1)>>4;g++)ds[g]=peak16(*Uu(w4+16*g)),dw[g]=peak16(*Uu(w5+16*g))U5 dz(Yc){Kd P&w=zj[Xm];w=Xw w+(qO[k]?2:-1),4,20);}x6(s);Kd)q0[Vp=q0[k]+qO[k];qz=q0[N];}Xi qu(S v,Ja Jy Q{0,U7-k,k-Uz})U5 kc(Yc,Ja P v=Xm;w4[k]=U7-k;w5[k]=k-Uz;qn[k]=zj[v];qO[k]=qn[k]*qu(v,k)U5 x6(Yc){Kd)kc(s,k);Yg=N;k<528 Vm w4[k]=w5[k]=-9999;V g=0;g<32;g++)ds[g]=dw[g]=-9999;dx(0,N)W6 zf(I Qu)Q2 qz?q0[Uj]-q0[O]:0 W6 fc(Ww e,S sh)I{S z=0;Vy<e Vm{Yi d=Q{0,w4[k]-sh,w5[k]+sh})X d>8)U qo;z+=d*qn[k];}U z W6 v2(Ww b,S e)I{B I VH id=Ql,7,8,9,10,11,12,13,14,15};T wi[2][2]={}D r=K0=r?a-b:e-b,z3=r?b:a,to=r?e:b,g0=z3>>4,g1=(to-1)>>4,i0=(z3+15)>>4,i1=to>>4;V h=g0>>4;h<=g1>>4;h++){VH x=(Uu ds)[h]-sh,y=(Uu dw)[h]+sh;x=x>y?x:y;I VH q=id+X7(h*16)X!d3((x>8)&(q>=i0)&(q<i1)))U qo;wi[r][h]=halves((x>0)&(q>=g0)&(q<=g1));}Xb!(wi[0][0]|wi[0][1]|wi[1][0]|wi[1][1]))U 0;VH fb{},h6{}D r=K0=r?a-b:e-b,z3=r?b:a,to=r?e:b;V h=0;h<2;h++)for(T f=wi[r][h];f;f&=f-1,f&=f-1){Yi g=h*16+(Vi(f)>>1);I VH k=id+X7(g*16);VH u=(Uu w4)[g]-sh,v=(Uu w5)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=z3)&(k<to)?u:(VH){};h6|=u>8;fb+=u*(Uu qn)[g];}Xb!d3(h6))U qo;VI t=((VI)fb<<16 U4)+((VI)fb U4)Qt t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}V5<class d4>S xp(Ya,S kt,d4)I{if(zu)U 0;I Yf=Xz,j=m.j,d=c+1;S z;if(V3==2){z=0;Yi t[3][3]={{a,b,d-b},{j,d,a-j},{b,j,d-j-b+a}}Zg E&q:t){Yi x=fc(q[0],q[1],q[2])X x==qo)U x;z+=x;}U z-kt M V3 P X9[c],u=qu(x,c),v=qu(y,a)X Q Qb>8)U qo;U qn[a]*u+qn[c]*v-qO[a]-qO[c]M w5[a]+c-b+1>8||w4[b]+b-a>8)U qo;z=v2(a,b,d)Qt z==qo?z:z-kt U5 ji(Ya,S q5 H zu)U;Yi f8=qz;qz+=q5;Yi a=O,c=Xz;if(V3==1){kc(s,a);kc(s,c)U6 Vy<=c;++k)kc(s,k);dx(a,c+1)X qz){Yg=f8?a:0;k<=(f8?c:Un);++k)q0[Vp=q0[k]+qO[k]X f8&&q5)Yg=c+2;k<=Vh)q0[k]+=q5;}}};Xk c3;B Vc p9=0.253,c4=1.29,uv=1.16;B Vc rn=2.4;Xe w6(Yc,S u P i=Wl,qk=Wo r=1./(W0)C z7[24],zi=0.002+100.0*X2;S*x7=vx.Ve+24*u;V v:q6[u]P j=X4,p=Xp(j-1)C un=sv(Qb Vz(Qb,ro=sv(p,v)Vz(p,v)R dv=Ub(v,i+(i<j)),du=Ub(u,j-(i<j));ll ex,ey;if(i<j){ll om=Yh[j]Wv[i+1],pm=Yl[j]W4[i+1];ex=qR[v]*pm-je[v]*om;ey=om*je[u]-pm*qR[u]U6{ll om1=Yh[i+1]Wv[j+1],pm1=Yl[i+1]W4[j+1],om2=Yh[i]Wv[j],pm2=Yl[i]W4[j];ex=om1*je[v]-pm1*qR[v];ey=qR[u]*pm2-je[u]*om2;}Y c5=zi*L 0.5,0.06*dv)+Xw 0.65*Y(ex)*qv,-0.5*zi,2.0*zi)C c6=zi*L 0.5,0.06*du)+Xw 0.65*Y(ey)*qv,-0.5*zi,2.0*zi)R ym=((c5<=c6?2:1)<<16)|v;Y yo=p<0?0:ro-vy[p]C zl=un-c3*f5[Xx-ko*yo-(1-ko)*vd[v]*ja-L c5,c6)-zi*(0.25*abs(i-j)/N)X p>=0)zl-=yh*zi*(p4[p]/16.0)X v==q6[u].front())zl+=.35*zi;Y z=un*r,h7=z-(vd[v]+vy[u])*r,di=abs(i+1-j),rp=r*f5[Xx C pu=ey*(r*qv),pv=ex*(r*qv)C ku=Xw L pu+.1*du,pv+.1*dv),-1.,3.)C xs=.29*L 8.,.2*L du,dv))-.74*Kr.2*du)-.54*Kr.2*dv)C xw=1.9*z+3.02*h7-1.16*Q 0.,h7)-1.18*yo*r-1.37*Kr rp);xw+=xs-.4*L 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q6[u].front());xw-=c4*(p>=0?p4[p]/16.:0.);xw-=uv*(.39*Xw pu,-1.,3.)+.25*Xw pv,-1.,3.)-.24*Xw L pu,pv),-1.,2.)+.71*ku+.51*Xw ku,0.,2.));zl=(1.-p9)*zl*(r*4.9)+p9*xw-rn*(i+1==j
)R k=qk++;Vl k&&z7[k-1]<zl){z7[k]=z7[k-1];x7[k]=x7[k-1];--k;}z7[k]=zl;x7[k]=ym;}}Xk js(Yc Qo fb=0.0;V Vb++v)fb+=abs(Y(qR[v])*Yl[N]-Y(je[v])*Yh[N])*qv;U Xw 0.003*N/(fb+0.1),0.45,4.0);}Xi kv J[32],w7[25][32];Xe w8(S u,T sh P cs=L sh,(T)Kv);Z8<32;++i P h=w7[cs][i];kv[u][i]=cs?vx[u*24+h]:u;}}Xe w9(T sh){Z8<=N;Wp qd[i][N]=qd[N][i]=0;Yg=1;k<=24;++k Qo c7=0,g=J2 j=U8 i=1;i<=k;++i)g+=Ut/i;Z8<k;++i){c7+=g/k;g-=Ut/(i+1);Vl j<32&&(j+.5)<32*c7)w7[k][j++]=i;}}V u=0;u<N;++u){w8(u,sh)D Vb++v)J0=(Q6);}}Xi ma=2,rq=6,mc=3;W3 c8(V9&zh,Qu){Zn r=Vw R u=Uy Zn(Zi(r))*N)V4 X S(r>>Kl(r U4 Xr)*na)U4];X5(r&3)Jm&&xa)u=v0[((r U4 Xr)*xa)U4]R id=0,x=Wl,e=kv[u][(r>>35)&31]R v=e Xr;if(Uy r>>47)&7)<ma Ku){id=((r>>56)*Xq)>>8;v=X3[id]X v<0||Xp(x+1)==v){id=qg.pz(u,id,(r>>4)&255);v=X3[id U2}e=v W6 y=X4 X Ji Z7 Z5 xl=x<y;Z5 q8=((e U4)&&((r>>40)&3))?Z5(e Ux:Z5(r>>42&1)R jz=1+Uy(r>>50 Xr)*rq)>>14)X Uy r>>43)&7)<mc)jz=q8?za[v]:ze[u];{if(q8?(x+S(xl)<U7-8||x+S(xl)>Uz+8):(y-S(xl)<Qa-8||y-S(xl)>Wk+8)Z7 Xb!(e U4)&&ma>S(r>>47&7)Ku P f9=id;jz=1;if(q8){Vl y+jz<N&&qg.qp[Z[y+jz-1]][f9]==Z[y+jz])++jz U6{Vl x>=jz&&qg.qp[Z[x-jz]][f9]==Z[x+1-jz])++jz;}}S z=q8?y+jz:x+1-jz;S a=O=xl?L x+1,Q 0,z)):y;S b=Vx=xl?(q8?y:x+1):L x,Q y+1,z))R c=xl?Q y,L N,z)):x+1;Xz=c-1;S i=a?Z[a-J7,j=Z[b-1],k=Z[c-1],A=Z[a],qO=Z[b],qM=c==N?N:Z[c];Zi g=qd[i][qO]+qd[j][qM]+qd[k][A],h=Vk[i]+Vk[j]+Vk[k];m.pk=S(g&Yp-S(h&Yp;Qw=S(g Xg-S(h Xg;V8=(Yh[c]Wv[b])*(Wn)-(Yl[c]W4[b])*(Wm);Ye}Xi kd J[6],xc J,fc;Xk c9,x4;B Xy jb Jw;Y0 S kw(Yc,Ww c Uh=Z[a-1],v=Z[c-1],X9[c]Qt jb[u][y]+jb[v][x]-jb[u][x]-jb[v][y];}Xe ua(Yc,S u P a=Wl+1,n=0,k[6]X a<N)V z=0;z<Kv;z Jx b=Ym[vx[24*u+z]Xr]R d=abs(b-a)X!b||d<2 U9 v=Z[b-1],X9[b]R A=Ub(x,b)+Ub(y,a)R qP=Ub(u,b-1)+Ub(v,a-1)R g=kw(s,Ks-S(c9*28000*Q1(d)/N+.16*L 9,L A,qP))))X n>=6&&g<=k[5]U9 t=L n,5);Vl t&&k[t-1]<g)k[t]=k[t-1],kd[u][t]=kd[u][t-1],--t;k[t]=g;kd[u][t]=y;n=L 6,n+1);}xc[u]=n Yz Z5 ga(V9&r,Qu,S j6,S p5 Uh=Xf(N),x=Wl+1 X!xc[u]||x>=N Wf y=Ym[kd[u][Xf(1+Xf(xc[u]))]]X x>y)Uf(x,y)X!x||x+1>=y Wf Kj,d=Wo ql=-1e99;Z6<fc;j++){Zn w=J3 R i=1+Uy(w V4*j6)V4 R k=(w&15)<(T)p5?i:1+Uy(w>>8 Xr)*j6)U4)R A=x-(w&16?i:0),qM=y-(w&16?k:0),qP=A+i,qO=qM+k X!A||A<0||qP>=qM||qO>=N U9 f=w&16?kw(s,A,qM):kw(s,qP,qO);ll q9=(Yh[qO]Wv[qP])*(Yl[qM]W4[A])-(Yl[qO]W4[qP])*(Yh[qM]Wv[A])C q=f-q9*x4;if(q>ql)ql=q,a=A,b=qP,c=qM,d=qO,V8=q9 M!a Kk=d-1;m.j=c;E jl=Vs P x=Kw,y=Z[j-1],v=Vg],w=Z[j];Zi l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);m.K3+(h Ux);};jl(a,c);jl(b,d);Ye}Xk kx[4096];Xi md,me;W3 fan(V9&r,Qu,Xv gb,Y&zn){Zn a=J3,b=J3 R u=Uy Zn(Zi(a))*N)V4 X S(a>>Kl(a U4 Xr)*na)U4];X5!(a&3)&&xa)u=v0[((a U4 Xr)*xa)U4]R i=Wl+1,e=kv[u][a>>35&31],v=e Xr;if(S(a>>46&7)<ma Ku){v=X3[(a>>56)*Xq>>8 U2 e=v W6 j=X4 X i==j||i-1==j Z7 Z5 q8=e U4&&(a>>40&3)?Z5(e Ux:Z5(a>>42&1)X q8?Ub(v,i-(i>j))>8:Ub(u,j-(i<=j))>8 Wf x=i==N?N:Vg],y=!j?N:Z[j-1];ll q=Yh[j]Wv[i],p=Yl[j]W4[i]C qJ=qv*qf*p,qG=qv*qf*q;S jz=S(a>>43&7)<mc?(q8?za[v]:ze[u]):1+Uy(a>>50)*me)>>14)R mn=i<j?(q8?j+1:0):j+1,mx=i<j?(q8?N:i-1):i-1;if(mn>mx Wf k=q8?L mx,j+jz):Q mn,i-jz);Zi l=J0,h=Vk[u]+Vk[y];Vc zi=X2*Ug;Y th=1/zm,ql=J2 mf=-1;V t=0;t<md;t Jx w=k+(q8?t:-t)X w>mx||w<mn)w=q8?mn+t-1:mx-t+1;if(w<mn||w>mx)Y4 S o=w?Z[w-J7,d=w<N?Z[w]:N;Zi ge=l+qd[y][d]+qd[o][x],kt=h+Vk[o]R dg=S(ge&Yp-S(kt&Yp,dr=S(ge Xg-S(kt Xg C z5=kx[b&4095]*th;Y z=gb+dg*zi-dr*2e-6-(Yh[w]Wv Wx*qJ+(Yl[w]W4 Wx*qG+z5;if(z>ql){ql=z;zn=z5;mf=w;m.pk=dg;Qw=dr
;Y4}b>>=12 M mf<0 Z7 k=mf;O=L{i,j,k});Xz=Q{i,j,k})-1;Vx=i+j+k-O-Xz-1;V8=(Yh[k]Wv Wx*p-(Yl[k]W4 Wx*q;Ye}Xi ub,v3;We rt(Yb,qb&w,Y z5,Kc,RNG&r P Yt=Uj;Z5 zs=b-a<c-b;if(L b-a,c-b)>4||c-a<3 Z7 Zn wj[8]={};E&x7=zs?ka:kh;E jl=Xa v J1*p=&x7[kg*v]D z=0;z<kg;z++)wj[z]|=p[z];}R l=zs?b:a,h=zs?c:b;Yg=zs?a:b;k<(zs?b:c)Vm jl(Xm)R p J,t J,n=0,f=0;Z5 mg=v3&&Xf(16)<v3;S j3=-1;V d=0;d<h-l;d Jx k=zs?l+d:h-d-1,x=Xm;Z5 mh=wj[x>>6]>>(x&63)&1 X!mh&&mg&&k==j3){mh=Jn jl(x)M mh H n>=ub Z7 t Kt=x;if(mg&&((zs?za[x]:ze[x])>1))j3=k+(zs?1:-1)U6 p[a+f++]=x M!n||!f Z7 if(zs){copy(Z.Zy+a,Z.Zy+b,p+a+f);copy(t,t+n,p+c-n)U6{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);copy(Z.Zy+b,Z.Zy+c,p+a+n)W6 dg=0,de=0,xp=-Jo,u=Xp(a-1),v=u;ll po=Yh[a],dc=U8 i=a;i<=c;i Jx x=i==c?Xp(c):p[i],y=Xp(i);Zi j=sr(u,x),k=sr(v,y);dg+=S(j&Xo-S(k&Xo;de+=S(j Ux-S(k Ux;u=x;v=y;if(i==c)Y4 S d=Ub(x,i)X d>8 Z7 xp+=d*w.zj[x];dc+=(po-Yh[Ym[x]])*je[x];po+=qR[x]M Ur+dc>qP||dg*Ue-de*2e-6-qf*dc*qv+z5<=qa*xp Z7 copy(p+a,p+c,Z.Zy+a);s.zd(a,c-1);Ur+=dc;s.Gi+=dg;s.Ei+=de;s.kn();w.ji(Va,xp);Ye}Xk yp[65536],ba,vj;Xi gc,bc;We mi(V9&r,Qu,Xv qa,Y&zn P a=(xa&&Xf(4)Jm)?(Ym[Qq]+1)%N:Xf(N)R x8=L N-a,Xf(16)<bc?za[Z[a]]:1+Xf(gc))R b=a+x8,X9[b-1],t2=0,t3=N-x8;V i=a;i<b;i++Uh=Vg];t2=Q t2,Qa-i+a);t3=L t3,Wk-i+a)D v:kf[u])if(X4<a)t2=Q t2,X4+1)D U0)if(X4>=b)t3=L t3,X4-x8)M t2>t3 Wf l=Xp(a-1),h=Xp(b);E zl=Vs){Zi z=uq(Kx Qt S(z&Yp*X2*Ug-S(z Xg*2.e-6;}C ja=qf*qv*(Wn),bd=qf*qv*(Wm)C c0=zl(l,x)+zl(y,h)-zl(l,h)-ja*Yh[a]+bd*Yl[a];T ru=J3 Xr;Y qN=ba/zm,ss=J2 q4=-1;Y ql=c0+qN*vj*yp[J3 Xr]-L 2.e-3,qa*8);Yg=t2;k<=t3+x8;k++H(k>=a&&k<=b)||(k<a?k:k-x8)<t2||(k<a?k:k-x8)>t3 U9 i=Xp(k-1),j=Xp(k)C z=zl(i,x)+zl(y,j)-zl(Kx-ja*Yh[k]+bd*Yl[k]C nx=yp[(ru+k)Xr]*qN;if(z+nx>ql)ql=z+nx,q4=k,ss=nx M q4<0 Z7 O=L a,q4);Xz=Q b,q4)-1;Vx=q4<a?a:b;zx(X0;zn=Q 0.,ss);Ye}Xi d5,uw J[12],nr J;Xe zq(){Wq P n=Wo pt[12]Jv{if(qn[Xx<-1e6 Ui x=qn[Xx-ja*vy[u]R t=L 11,n)X n==12&&x<=pt[11])W Vl t&&x>pt[t-1])pt[t]=pt[t-1],uw[v][t]=uw[v][t-1],t--;pt[t]=x;uw[v][t]=u;n=L 12,n+1);}nr[v]=n;}}Xi ky;Xk jj,zk,kz;Xk yq,mj,ml,z6;B array<ll,3>mm[24];Xi q7;Xi d6,k2;Xk yr;B Vn fd Jw;Xi bg,mo;V5<class qN,class qD>AL Y0 Zu h8(qN*A,S x,S y,S W1,S V6){qN t[528];Yi n=x+y,qS=32/sizeof(qN);E zn=[](qN*to,I qN*z3,S n,qN jl)AL{S i=0;qD v Zg;i+qS<=n;i+=qS){Z1&v,z3+i,32);v+=jl;Z1 to+i,&v,32)M i<n H n>=qS){Z1&v,z3+n-qS,32);v+=jl;Z1 to+n-qS,&v,32)U6 for(;i<n;Wp to[i]=z3[i]+jl;}};zn(t,A,n,0);zn(A,t+x,y,W1);zn(A+y,t,x,V6)Yz Zu uc(Z0,qb&w,I Qu,S q5 H w.zu){xd(X0;U;}Yi a=O,x=Vx-a,y=Uj-Vx,n=x+y,e=a+n,q=L x,y)R*p=Z.Ve X q<=4){B Wg id=Ql,7};B I VS is=Ql,7};I Z5 up=x<=y;Yi l=n-q,z3=up?q:-q,W1=up?0:q,cl=a+(up?l:0),rx=up?a:Vx;Yi dO=up?S(Yh[a]Wv[Vx]):S(Yh[e]Wv[Vx]),dP=up?S(Yl[a]W4[Vx]):S(Yl[e]W4[Vx])R wk[4];Yd<q Vm wk[k]=p[rx+k]R*I TO=(S*)Yh+1,*I TP=(S*)Yl+1;E xr=Xa o)AL{Yi k=a+W1+o;Wg in=id<l-o;I VS is2=is<X7(l-o);E d7=Xa*A,S jl)AL{VI v,w;Z1&v,A+k+z3,32);Z1&w,A+k,32);v=in?v+jl:w;Z1 A+k,&v,32);};E d8=[&](Xy*A,S jl)AL{VS v,w;Z1&v,A+k+z3,16);Z1&w,A+k,16);v=is2?v+X7(jl):w;Z1 A+k,&v,16)Qt v;};d7(p,0);d7(TO,dO);d7(TP,dP);d8(w.w4,z3);d8(w.w5,-z3);d8(w.qn,0);}X up)V o=0;o<l;o+=8)xr(o);Yr V o=(l-1)&~7;o>=0;o-=8)xr(o)R uo=TO[cl-1],up2=TP[cl-1];Yd<q Vm{Yi v=wk[k],z=cl+k;I E&f=yd[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.w4[z]=f.e-z;w.w5[z]=z-f.l;w.qn[z]=w.zj[v];}Vy<e Vm Ym[Wj]=k U6{S*z=p+a,t J X x<y){Z1
t,z,Yx*x)W5(z,z+x,Yx*y);Z1 z+y,t,Yx*x)U6{Z1 t,z+x,Yx*y)W5(z+y,z,Yx*x);Z1 z,t,Yx*y);}ll o=Yh[a],r=Yl[a];Vy<e;k Jx v=Wj;E&z=yd[v];X4=k;Yh[Vp=o+=z.o;Yl[Vp=r+=z.p;w.w4[k]=z.e-k;w.w5[k]=k-z.l;w.qn[k]=w.zj[v];}}w.dx(a,e)R f8=w.qz;w.qz+=q5;if(f8||w.qz P q1=f8?Jb[a]:0;Vy<e;k+=8){VS u,v,c;Z1&u,w.w4+k,16);Z1&v,w.w5+k,16);Z1&c,w.qn+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yo(u,VI);Z1 w.qO+k,&d,32);}Vy<e Vm Jb[Vp=q1+=w.qO[k]X w.qz H!f8)fill(Jb+1,Jb+a+1,0)X!f8)fill(Jb+e+1,Jb+N+1,q1);X5 q5)Yg=e+1;k<=Vh)Jb[k]+=q5;}Xb O)s.un(O-1);s.un(O+y-1);s.un(Xz);Uq);}Zs vk{S ux J[16],qj=0;Z5 xv=Zo Zu xx(){W2 Y7(ux[u],16,-1)Jv V t=0;t<Xq;t Jx v=X3[t]X v>=0)ux[v][t]=u;}}Zs d9{S i,j,k;}R gf(Yc,S g,d9*ry,S ez H!xv||Xq<4)U 0;Yi u=Z[g-1],v=Z[g]R m=0,l=0,r=0,kt[4],ve[4],t=qj;E nb=Vs,Ja H i<j?(k<i||k>j):(k>j&&k<i))ry[m++]={i,j,k};}X++qj>=Xq)qj=0;E jl=Vs,S t P a=Kw,b=Z[j]R h=i-1,k=j+1;h=Q 0,i-ze[a]),k=L N,j+za[b]);nb(i,j,k);nb(i,j,h);};Y2 S wl=2;V z=0;z<Xq;z++){t=(t+1==Xq?0:t+1)R a=ux[v][t],b=X3[t]X a==u||b==v U9 i=a==-1?-1:Ym[a]+1,j=b==-1?-1:Ym[b]X i==-1&&j==-1)W Z5 p=l<wl&&a!=-1&&i!=g+1,q=r<wl&&b!=-1&&j+1!=g;V x=0;x<l;x++)if(kt[x]==a)p=Zo V x=0;x<r;x++)if(ve[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nb(g,j,i)X p){kt[l++]=a;jl(i,g,t)M q){ve[r++]=b;jl(g,j,t)M l>=wl&&r>=wl)Y4}U m;}}zv;Zs Tide{S at=2048;Vn gg[32768]R xx(ll c,ll g,ll e)I{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Z5 mp(Ya,Y wm)Q2 Vn(at-gg[xx(Ur+V8,s.Gi+m.pk,s.Ei+Qw)])<=32 U5 xy(Yc){gg[xx(Ur,s.Gi,s.Ei)]=++at;}}v4;Xi vl[24][3],bh[24][3];Zs rz{Y zg=0,uy=0,j7,j8,jt,z4=0,rr[506],bb[506];F rf[506],bf[506];Zu x6(){zg=0 U5 ji(Yc,Y qy){j7=Ue;j8=W0 C xz J;Vj(vy,N,rr);Vj(vd,N,bb);rr[N]=bb[N]=-1e9;Yd<Un;k++Uh=Xm,v=Z[Vp;T e=Vk[u];xz[k]=vy[u]+vd[v]-(e&Yp*j7+(e Vd W6 x=Un-Q 1,N/32);X1(xz,xz+x,xz+Un)C h=xz[x]+.035*j8 X!z4)z4=h;Yr z4+=.22*(h-z4);uy=Q.03*j8,z4);zg=.855;zg*=Xw.958-qy,0.,.16)*6.25;jt=.70*j8;V u=0;u<=N;u++)rf[u]=F(rr[u]-uy),bf[u]=F(bb[u]);}Zx F cm(S u,S v,Zi e)I{Y z=rr[u]+bb[v]-(e&Yp*j7+(e Vd;U F(zg*Xw z-uy,0.,jt));}Zx Y ys(S x,S y,S z,S A,S qP,S qM,Zi e,Zi f,Zi g,Zi h,Zi i,Zi j)Q2 cm(x,qP,e)+cm(y,qM,f)+cm(z,A,g)-cm(x,A,h)-cm(y,qP,i)-cm(z,qM,j);}Zx Y jl(Ya)I{if(!zg||V3)U 0.;Yf=Xz;S x=a?Z[a-J7,y=Z[b-1],z=Z[c],A=Z[a],qP=Z[b],qM=c+1<N?Z[c+J7;U ys(x,y,z,A,qP,qM,qd[x][qP],qd[y][qM],qd[z][A],Vk[x],Vk[y],Vk[z]);}}zz;Xe ud(Z0){Vc es=29000/(X2*100+K6);yg=1/es;Xj sf=Ue*es,rf=2e-6*es,st=zz.zg,li=zz.jt*es;Y6){Xj a=st?zz.rf[i]*es:0;F b Xs;Xc)b[j]=st?a+zz.bf[j]*F(es):0;I Zi*q=qd[i]R*o=fa[i];Xj rs=vy[i]*es;Xc){F v=S(q[j]&Yp*sf-S(q[j]Xg*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;F k=L 32000.f,Q 0.f,rs+F(vd[j])*F(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xr)|S(k)<<16;}o[N]=0;}Y7(fa[N],512,0);s.Uk;}Zs bi{Zs Way{T X7 a,b;};Zs r3{Way t4[2];};r3 gh Jw;Zs yt{X7 i,j,x,y;};yt xy(Ya,S g P l=O,c=Vx,h=Uj;S zf=g==l?h:g==c?l:c,gi=g==l?c:g==c?h:l;S a=Z[g-1],b=Z[g],x=Xp(zf-1),y=Xp(gi)Qt{(X7)a,(X7)b,(X7)x,(X7)y}U5 yu(yt u H z8)Uf(u.i,u.j),Uf(u.x,u.y);E&h=gh[u.i][u.j]R n=2;Ja=0;Vl k<n-1&&(h.t4[k].a!=u.x+2||h.t4[k].b!=u.y+2))k++Zg;k;k--)h.t4[k]=h.t4[k-1];h.t4[0]={(T X7)(u.x+2),(T X7)(u.y+2)}W6 fe(Yc,S g,vk::d9*ez,S tc P a=Z[g-1],b=Z[g];E&h=z8?gh[b][a]:gh[a][b]R n=2;V v=0;v<n;v++J1 q=h.t4[v]X!q.a)Y4 S x=q.a-2,y=q.b-2;if(z8)Uf(x,y)R i=x<0?0:Ym[x]+1,j=y<0?N:Ym[y]X i==g||j==g)W E jl=Xa p,S q,Ja H p==
q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;if(k==q||k==p)U;ez[tc++]={p,q,k};}X j<N)jl(g,j,i);X5 i>0)jl(i,g,j);}U tc;}}jc;Ua h9=65536;Zs Memo{Zs Cell{Vn z7,r4;F ju;}gj[h9];T mr(Ya){T x=Z[O]*509+Z[Vx],y=Z[Xz]*509+Z[Vx-1];T z=(Xp(O-1)+1)*509+Xp(Uj)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gk;B Y2 F ms=1e-5f;Xi jk;We ke;Ua gl=5;We zw(Z0,qb&w,I Qu,Y ju,Kc,S q2 H q2==q7)ke=false,jk=8;T xx=gk.mr(X0;E&ff=gk.gj[xx/(65536/h9)U4];I Vn gm=xx;F nd=ju;if(ff.z7==gm&&Vn(v4.at-ff.r4)<1024&&ju<=ff.ju+.024*z6 Wf kt=Jo;mm[q2]={Ur,s.Gi,s.Ei}R v=w.xp(Va,kt,0)X v==w.qo Z7 uc(s,w,m,v);ju-=v*qa;S ne[3]={O,O+Uj-Vx,Uj}R g=-1;Y gn=1e5;E yv=Xa k H k<=0||k>=N)U;S x=Z[k-1],y=Xm;Zi e=Vk[x]C z=(e&Yp*Ue-K6*((e Xg*Ug)-vy[x]-vd[y]X z<gn)g=k,gn=z;}D t=0;t<3;t Jx k=ne[t];yv(k);vl[q2][t]=Xp(k-1);bh[q2][t]=Xp(k);}Yg=q2+1;k<=q7 Vm Z6<3;j Jx x=vl[k][j]X x>=0&&Xp(Ym[x]+1)==bh[k][j])yv(Ym[x]+1)M g>0 Uh=Z[g-1],v=Z[g]R jt=L Kv,mo)R n=L d5,nr[v])C ql=q2?-zk:0.,mt=Wo gp=q2?-zk-mj*z6:0.;Y fg=q2?ml*z6:0.;qs v5,v6;S gq=N,gs=N;I Z5 nf=q2&&!ke;Y k3=0.;S mv=jt+n;S mw=mv?bg:0;__builtin_prefetch(z8?&jc.gh[v][u]:&jc.gh[Xx);vk::d9 x0[64]R tc=zv.gf(s,g,x0,gl);tc=jc.fe(s,g,x0,tc);Yw)Xi ci[136],cj[136],ck[136]R ns=0;Yi*qJ=Z.Ve,*qG=Ym.Ve;I e9*TO=Yh,*TP=Yl;V t=tc;t--;J1&o=x0[t]X o.i==o.j||o.i==o.j+1)W ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k M mw P pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],sa[12]D z0=0;z0<mv;z0 Jx z=jt==n?(z0>>1)+((z0&1)?jt:0):z0,i=g,j=g;if(z<jt)j=qG[vx[u*24+z]Xr];Yr i=qG[uw[v][z-jt]]+1;I Z5 in=i>j;Yi a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;sa[z0]=2*Uy i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}V t=0,z=0,jz=1;t<mw;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=Q l0[z],k0[z]-jz);ck[ns+1]=L h1[z],k1[z]+jz);ns+=sa[z]X++z==mv)z=0,++jz;}}V t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Xj sf=yg,cf=qf*qv,pf=qa,rm=ju;Yi*lk=s.lw,*jn=fa[0];Xj cw=q2?yq*sf:0,cc=fg;E ng=[](VI x)AL{U Yo(x,VF);};E my=[Km,q-(q>0?(VI){}+1:(VI){}))Qt q==0?(VI){}+N:x;};E uz=[Km,q+(q==N))Qt q==N?(VI){}+N:x;};Yw)B F yw[136],gt[136];B T Q8 z2[17];Xj gn=F(gp)-ms;{S u0=U8 Qr{Wg qI=Je(ci+t),qK=Je(cj+t),K=Je(ck+t),fh=qI<qK?qI:qK,cn=qI+qK-fh,qF=fh<K?fh:K,qO=cn>K?cn:K,qM=qI+qK+K-qF-qO;VI ok=(K!=fh)&(K!=cn)&~((qF==O)&(qO==Uj)&(qM==ne[1]))X!w.zu)ok&=(fi(w.w5,qF)+qO-qM<=8)&(fi(w.w4,qM)+qM-qF<=8)Zg T f=yx(ok);f;f&=f-1){Yi q=t+Vi(f);Yi x=ci[q],y=cj[q],z=ck[q];ci[u0]=x;cj[u0]=y;ck[u0++]=z;}}ns=u0;V t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;}V Qr{Wg qI=Je(ci+t),qK=Je(cj+t),K=Je(ck+t),fh=qI<qK?qI:qK,cn=qI+qK-fh,qF=fh<K?fh:K,qO=cn>K?cn:K,ok=K!=fh;Wg x1=my(qI),y1=uz(qI),x2=my(qK),y2=uz(qK),x3=my(K),y3=uz(K);Wg f1=qw(jn,(x1<<9)+y2),f2=qw(jn,(x2<<9)+y3),f3=qw(jn,(x3<<9)+y1);Wg f=(f1<<16 U4)+(f2<<16 U4)+(f3<<16 U4)-qw(lk,x1)-qw(lk,x2)-qw(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=ng(o U4)*cw;*Yy(gt+t)=cr<cc?cr:(VF){}+cc;Wg po=qw(TO,qI),pp=qw(TP,qI);VF r5=rm+ng(f)*sf-(ng(qw(TO,K)-po)*ng(qw(TP,qK)-pp)-ng(qw(TP,K)-pp)*ng(qw(TO,qK)-po))*cf;if(w.qz)r5+=pf*ng(qw(Jb,qO)-qw(Jb,qF));*Yy(yw+t)=r5;z2[t>>3]=yx(ok&(r5>gn));}Zs r6{F z7;S q,p;}u1[136]R nl=0;E mz=Xa q,qs&h)AL{Yi i=ci[q],j=cj[q],k=ck[q],a=L Kx,b=Q Kx;h.a=L a,k);h.c=Q b,k);h.b=a+b+k-h.a-h.c;h.c--;};E bj=Xa q,qs&h,Zi*e,Y&k4)AL{Yi i=ci[q],j=cj[q],k=ck[q],xi=i?qJ[i-J7,yi=i<N?qJ[i]:N,xj=j?qJ[j-J7,yj=qJ[j],xk=k?qJ[k-J7,yk=k<N?qJ[k]:N;I ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po
);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zi A=e[0]+e[1]+e[2],qA=Vk[xi]+Vk[xj]+Vk[xk];h.pk=S(A&Yp-S(qA&Yp;h.pl=S(A Xg-S(qA Xg;k4=zz.zg?zz.ys(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vk[xi],Vk[xj],Vk[xk]):0.;};E v7=[&](I qs&h){array<ll,3>z7{Ur+h.dC,s.Gi+h.pk,s.Ei+h.pl}D x=q2;x<=q7;x++)if(mm[x]==z7)Ye U Zo}D Qr for(T f=z2[t>>3];f;f&=f-1){Yi q=t+Vi(f);qs h;mz(q,h);Yi p=w.zu?0:w.v2(h.a,h.b,h.c+1)X p==w.qo)W Xj v=yw[q]-pf*p;if(v<=gn)W Yi d=p-w.zf(h)X v>-ms){Zi e[3]C k4;bj(q,h,e,k4)C wm=ju+xh(s,h,1,qf)+k4-qa*d;if(wm>0 H v7(h)||v4.mp(s,h,wm)||!qi(s,h))W E bk=jc.xy(s,h,g)X q2&&jk){--jk;if(zw(s,w,h,d*qa,Ws(bk);Ye}}jc.yu(bk);uc(s,w,h,d);Ye}Xb q2)u1[nl++]={v+gt[q],q,0};}V xl=nf?2:1;nl;P x=U8 i=1;i<nl;Wp if(u1[i].z7>u1[x].z7)x=i;I r6 l=u1[x];u1[x]=u1[--nl]X l.z7<=F(-zk))Y4 qs h;mz(l.q,h)R u=qJ[h.a],y=qJ[h.c]X!l.p&&Vn(d6-fd[u][y])<k2){u1[nl++]={l.z7-F(yr*z6),l.q,1};W Xb!qi(s,h))W Zi e[3]C k4;bj(l.q,h,e,k4)X v7(h)||(v5.b&&h.a==v5.a&&h.b==v5.b&&h.c==v5.c)Ui fj=ju+xh(s,h,1,qf)+k4;if(fj<-1e9)W if(!v5.b)v5=h,mt=fj,gq=u,gs=y;Yr v6=h,k3=fj X!--xl)Y4 Xb v5.b){bi::yt t4=jc.xy(s,v5,g)X zw(s,w,v5,mt,Ws(t4);Ye}fd[gq][gs]=d6;if(v6.b&&!ke){ke=Jn bi::yt t4=jc.xy(s,v6,g)X zw(s,w,v6,k3,Ws(t4);Ye}}}}qs ni;ni.a=O;ni.c=Xz;ni.b=ne[1];ni.dC=-V8;ni.pk=-m.pk;ni.pl=-Qw;uc(s,w,ni,-v);ff={gm,Vn(v4.at),nd}Qt Zo}Zs m0{S v7=0,n J,zp J;Zu ji(Yc){++v7 X6 Uh=Xm,v=Xp(k+1)X n[u]&&zp[u]==v)n[u]++;Yr n[u]=1,zp[u]=v;}}Y zg Yu Q2 n[a]&&zp[a]==b?Kr Y(n[a])/Q v7,1)):0.;}}xm;Zs yy{using bl=Zn;Ua qQ=3841,qH=8192,K=12288,qK=4096;Zs Arc{X7 v,j3;};Zs bn{S r7,qp;Y yw;};Zs r8{bl z7;S m1;ll u2;bl e0;};Zs Map{r8 vm[qQ+1]R qk=J2 x7[qH]={};Xy W1[4][qK],qp[4][qQ+1];Zu x6(){qk=0;Up(x7,Uc(x7));Up(W1,Uc W1)W6 qj(bl x){T g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vl x7[g]&&vm[x7[g]].z7!=x)g=(g+1)&(qH-1)Qt g W6 jl(bl x,bl e0=0 P&i=x7[qj(x)]X!i){i=++qk;vm[i]={x,-1,0,e0}D b=0;b<4;b++J1&w=W1[b][(e0>>(b*12))&(qK-1)];qp[b][i]=w;w=i;}}U i;}}m2[2];bn gu[2][K];Arc m3 J[K];Xy p[qQ]J;bl z7 Xs,wq[qQ],gm J,m4[qQ]R n=J2 size=3840;Y q1=0.283,qp=q1;yy(){RNG r(93979)D z=0;z<512;z++){z7[z]=(J3&~511ull)|z;if(z<505)gm[z]=J3&~(bl(qK-1)<<((z&3)*12));}}Zu dm(Yc,Y qy H qy<qp||n>=size||n>=qQ-1)U;Vj(Z.Ve,N,p Kt);qp+=(.985-q1)/size U5 yz(Z0,Y j9,S u3=0,Y qf=1.){Vj(Z.Ve,N,p[n])R r=n+1-u3;Y7(wq,r,0);Y7(m4,r,0);Map*x=m2,*y=m2+1;bn*u=gu[0],*v=gu[1];x->x6();x->vm[x->jl(0)].m1=0;u[0]={N,-1,0}C j7=X2*Ug;Y ql=1e-12;S end=-1,r9=-1;Y zn=0;E w=[&]Yu{Zi h=qd[a][b]Qt(h&Yp*j7-(h Vd;}R by[qQ]X6 H!(k&3)&&Z4>j9)Y4 y->x6();Z6<r;j Jx v=p[j+u3][k];wq[j]^=z7[v];m4[j]^=gm[v];by[j]=y->jl(wq[j],m4[j])W6 q=J2 f9=Xm,yh=k?Z[k-J7;zn+=w(yh,f9)Wv[k]*je[f9]*qv*qf;V h=1;h<=x->qk;h++){r8&z3=x->vm[h]X z3.m1<0)W V b=0;b<4;b++)V t=y->W1[b][(z3.e0>>(12*b))&(qK-1)];t;t=y->qp[b][t]){bl q5=z3.z7^y->vm[t].z7;S z=q5&511 X(z&3)!=b||z>=N||q5!=z7[z]||lo[z]>k||hi[z]<k Ui fj=-1e30;S sb=U8 i=z3.m1;i>=0;i=u[i].qp Qo f=u[i].yw+w(u[i].r7,z)X f>fj)fj=f,sb=i;}fj-=z3.u2*je[z]*qv*qf;r8&to=y->vm[t];to.u2=z3.u2+qR[z]X q>=K)W m3[k][q]={(X7)z,(X7)sb};v[q]={z,to.m1,fj};to.m1=q;if(t==by[r-1]P zp=k+1<N?Z[Vp:N;Y f=fj-zn+w(z,zp)-w(f9,zp)X f>ql)ql=f,end=k,r9=q;}++q;}Xb!q)Y4 Uf(Qb;Uf(x,y)M end<0)U;E v8=Z;Yg=end;k>=0;k--J1 a=m3[k][r9];r9=a.j3;v8[k]=a.v M xf(v8)&&b9(v8)>s.qE()+1e-12 H jo(v8)<=qP)s.x6(v8),Uv X5 qf<2.5&&Z4<j9)yz(s,j9,u3,qf==1.?1.5:2.5);}}};B yy t5;Zs Flow{Zn y4 J[8]={};Xy j3 J={},ku J={}R y5=Wo uc=1.,ha=1.,ue=1.,uf=
-1.;Zu v9(Yc,Y qr P hb=0,jl=0,gv=0 X6 Uh=Xm,v=k==Un?N:Z[Vp;Zn&x7=y4[u][v/64],h=Q9(v&63);hb+=v!=j3[u];jl+=!(x7&h);x7|=h;gv+=L 12,abs(ku[u]-k));ku[u]=k;j3[u]=v M++y5==1)U;Y z=hb+.03*N;uc+=.2*Q1(hb)/N-uc);ha+=.2*(jl/z-ha)C m5=Xw gv/(9.*z)-(1.23-.46*qr),-.55,.55);ue=exp(0.5625*m5)C nj=ha;if(uf<0&&qr<jj&&qr>=.18&&nj<0.07){uf=qr;jj=qr;}}}vg;Zs m6{S nk=12,gw=5;S gx=2048,p5=5;Y gy=.35,q1=.28;Zs m7{ll q9;Y z7;S wx,wm,gz,q5;};Zs hc{m7 a[16]R n,nm;Zu cl(m7 q P j=n++;Vl j&&a[j-1].z7<q.z7)a[j]=a[j-1],--j;a[j]=q;}};Zs fk{qs m;S hd=0,q5=Wo zl=0,z7=0;};Xk nn(Y amp,T p3,S u,S v Jy amp*yp[((p3^T(u*509+v))*0x9e3779b9u)U4];}Z5 no(Yc,I qb&w,S h,Kc,Y z5,Y fl,T p3,fk&v8){hc xl[41],zs[41]R y6[2]={};Vc j7=X2*Ug;I Z5 bo=jm+s.G>=1.;Yi f=Z[h-1],t=Z[h];T z4=qd[f][t]D q8=0;q8<2;q8 Jx n=q8?N-h:h;E np=q8?zs:xl;V vn=0;vn<=L n-1,nk);vn Jx i=q8?h+vn:h-vn;S u=q8?Vg]:Kw X Ub(u,h-1+q8)>8)W E&q=np[y6[q8]];q.n=0;q.nm=u X!vn)q.cl({0,0,h,0,0,0});Yr V x8=1;x8<=L n-vn,gw);x8 Jx c=q8?i+x8:i-x8;qs m;O=q8?h:c;Vx=i;Xz=(q8?c:h)-1 X!qi(X0)Y4 S q5=w.xp(Va,Jo,0)X q5==w.qo U9 p=c?Z[c-J7,d=c<N?Z[c]:N;T kt=qd[p][d]+qd[Kw][Vg]];T xw=q8?qd[p][t]+qd[Kw][d]:qd[p][Vg]]+qd[f][d]R g=S(xw&Yp-S(kt&Yp,r=S(xw Xg-S(kt Xg;ll bp=(Yh[Uj]Wv Wx*(Yl[i]W4[O])-(Yl[Uj]W4 Wx*(Yh[i]Wv[O]);q.cl({bp,g*j7-r*.000002-bp*qf*qv-q5*qa,c,g,r,q5})M q.n)++y6[q8];}}Ke<y6[0];a++)V b=0;b<y6[1];b++J1&x=xl[a];E&y=zs[b]R u=x.nm,v=y.nm;if(u==f&&v==t)W T e=J0 R g=S(e&Yp-S(z4&Yp,r=S(e Xg-S(z4 Xg C m8=g*j7-r*.000002+z5;Y m9=nn(fl,p3,Qb C u4=Qs;Z8<x.n;Wp{E&l=x.a[i]X bo&&l.z7+y.a[0].z7<u4)Y4 Z6<y.n;j++J1&z=y.a[j]X bo&&l.z7+z.z7<u4)Y4 qs m;O=l.wx;Xz=z.wx-1;Vx=Wl+1;m.j=X4;m.pk=g+l.wm+z.wm;Qw=r+l.gz+z.gz;V8=l.q9+z.q9;S q5=l.q5+z.q5;Y d=Wz-qa*q5;if(d+z5<=0 Ui qz=d+z5+m9;if(qz>v8.z7)v8={m,h,q5,d,qz},u4=Qs;}}}U v8.hd!=0;}Xe bq(Z0,qb&w,I fk&v8 J1&m=v8.m;S h=v8.hd;E b=Z.Zy X Vx<h)rotate(b+O,b+Vx,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uj);s.zd(O,Xz);Uq);w.ji(Va,v8.q5);}Z5 g2(Ul P h=1+Xf(Un)X xa&&Xf(8)<p5)h=L Un,Ym[Qq]+1);fk a;T p3=J3 X!no(s,w,h,Uo,kx[p3&4095]/zm,gy/zm,p3,a)Z7 bq(s,w,a)X!w.qz)Uv Ye}};Xe jd(Yc){Ke<N;++a){yl[a]=-1e9;V c:q6[a])yl[a]=Q yl[a],sv(a,c)Vz(a,c)-ko*vd[c]);}}Xe nq(Z0,qb&w,T qe){z8=!z8;Uf(qR,je);Uf(kf,xt);Uf(kh,ka);reverse(pn.Zy,pn.Jz);Y6 P l=lo[i];lo[i]=Un-hi[i];hi[i]=Un-l;yd[i]={S(qR Wx,Qm};Uf(vy[i],vd Wx;xc[i]=0;Z6<i;j++){Uf(SR[i*N+j],SR[j*N+i]);Uf(jb[Vr,jb[j]Wx;Uf(f5[Vr,f5[j]Wx;Uf(qn[Vr,qn[j]Wx;Uf(fd[Vr,fd[j]Wx;}}V t=0;t<Xq;t Jx a J;Y7(a,N,-1)Jv{S v=X3[t]X v>=0)a[v]=u;}W2 X3[t]=a[u];}qg.vi();E g3=[&](qc&x){reverse(x.p.Zy,x.p.Jz);x.Uk;};Uf(za,ze)X xm.v7){m0 w0{};w0.v7=xm.v7;Y7(w0.zp,N,-1 Vu a Jx b=xm.zp[a]X b>=0)w0.zp[b]=a,w0.n[b]=xm.n[a];}xm=w0 M vg.y5 P kt J;Y7(kt,N,N Vu a++){kt[vg.j3[a]]=a;vg.ku[a]=Un-vg.ku[a];}Vj(kt,N,vg.j3 Vu a++){vg.y4[a][N/64]&=~(Q9(N%64))D b=0;b<a;b++J1&x=vg.y4[a][b/64];E&y=vg.y4[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Q9(b%64),y^=Q9(a%64);}}}g3(s);g3(jh);w.x6(s)X6)Jb[Vp=Jb[k]+w.qO[k];Z8<t5.n;Wp reverse(t5.p[i],t5.p[i]+N)R br J,bt J;W2{S a=Qa,b=Wk D v:kf[u])a=Q a,X4+1)D U0)b=L b,X4-1);br[u]=a;bt[u]=b;}Vc ys=.47,dis=.65,q9=.72;W2 Wq)if(qn[Xx>-100. P i=Wl,j=X4;E y7=Xa a,Ja,S d P q4=k-(d<k)C v2=Y((Yh[k]Wv[d])*je[a]-(Yl[k]W4[d])*qR[a])*qv;S jz=Q 0,Q br[a]-q4,q4-bt[a]))Qt q9*Xw v2,-.4*z6,2.*z6)+dis*z6*Kr.24*jz);}C rp=L y7(u,j,i),y7(v,i+1,j));qn[Xx=sv(Qb*X2-K6*rv(Qb-.075*f5[Xx-ys*(rp+z6*.55
*abs(i-j)/N);}jq(s);zy();w9(qe);zq();s.Uk;jh.Uk;jd(s);kr(s);}Ua vo=32,y8=5;B Y2 Y wn=.29,ta=1.3;We he(Ul Uh=Xf(N)X xa&&Xf(3)Jm)u=Qq R v=kv[u][Xf(32)]Xr;if(Xf(3)Jm&&nr[u]){v=u;u=U3,5))]W6 b=Wl+1,c=X4 X b+2>c Wf l=L b,1+Xf(y8)),q=L N-c,1+Xf(y8))X Xf(2))l=ze[u]X Xf(2))q=za[v]R a=b-l,d=c+q;if(a<0||d>N Wf t2=Q{b+1,Qa-4,U7-5}),t3=L{c-1,Wk+6,Uz+5})X t3<t2 Z7 ll qF=Wm,qB=Yh[d]Wv[c],qJ=Wn,qG=Yl[d]W4[c]R X9[d-1],i=a?Z[a-J7,j=d==N?N:Z[d],f=Z[b],t=Z[c-1];T jl=qd[i][f]+qd[t][j]+J0;T sub=Vk[i]+Vk[u]+Vk[t]+Vk[y]C p7=ta/zm;Y ql=0;m6::fk v8;V h=t2;h<=t3;h Jx k=Z[h-1],z=Z[h];T A=jl+qd[k][x]+qd[y][z],B0=sub+Vk[k];qs m;O=a;Vx=b;m.j=c;Xz=d-1;m.pk=S(A&Yp-S(B0&Yp;Qw=S(A Xg-S(B0 Xg;V8=(Yh[h]Wv[b])*qJ-(Yl[h]W4[b])*qF+(Yl[c]W4[h])*qB-(Yh[c]Wv[h])*qG;Y k3=kx[J3&4095]*p7;Y e1=m.pk*X2*Ug-Qw*2.e-6-V8*qf*qv+k3;if(e1+qa*Jo<=ql)W qs p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;S xl=w.xp(s,p,w.zf(p),0)X xl==w.qo U9 zs=w.xp(s,p2,w.zf(p2),0)X zs==w.qo Ui q5=Wz+k3-qa*(xl+zs)X q5<=ql||!qi(s,p)||!qi(s,p2))W ql=q5;v8={m,h,xl+zs,q5,q5}M!v8.hd Z7 m6::bq(s,w,v8)X!w.qz)Uv Ye}Zs se{X7 hf[32]J;S at=Wo tb=-1;Y v9(Yc,S n,Y fm,S jp,Y k5,Y ja P vp=0,xx=at++%n;Y6 Uh=Vg],v=Xp(i+1);vp+=hf[xx][u]!=v;hf[xx][u]=v M at<=n)U 1.;Y vq=(vp+.05*N)/(jp+.05*N)C f9=(N*(1.-exp(-k5*8192*n*.46/N))+.05*N)/(fm+.05*N)C sg=Xw vq/f9,.35,2.5)X tb<0)tb=sg;tb+=.17*(sg-tb)Qt pow(tb,ja);}}td;Zs si{Y c J,p J,g4 J,bb J;Zu xw(){Vj(vy,N,g4);Vj(vd,N,bb);Vj(vy,N,c);Vj(vd,N,p)U5 te(){Vj(g4,N,vy);Vj(bb,N,vd)U5 nu(Yc Qo xr=.05;Y p9=.92;Y u5=.1;V i=1;i<N;i++Uh=Kw,v=Vg];T q=J0 C nv=(q&Yp*Ue-(q Vd;Y err=nv-c[u]-p[v]C d=xr*Xw err,-z6,z6)C r=.5;c[u]+=r*d+u5*xr*(g4[u]-c[u]);p[v]+=(1.-r)*d+u5*xr*(bb[v]-p[v]);}Y y=0;Y6){vy[i]=g4[i]+p9*(c[i]-g4 Wx+y*.5;vd[i]=bb[i]+p9*(p[i]-bb Wx+y*.5;}}}k6;Zs hg{Y k7=-0.9926;Z5 nw(Ya,Y e1,Y z5,Y qy,Xv u6,Z5 hh,I qb&w,Y qa H e1+z5<u6-1.78*z6 Z7 E xz=K4 q=qd[x][y]Kn/z6;};Yf=Uj;Y d0=xz(a-1,b),d1=xz(b-1,c),d2=xz(c-1,a)C h=Q{d0,d1,d2}),g=d0+d1+d2-h-L{d0,d1,d2})C q=(e1+z5)/z6;Y z7=(0.37025)*(1.)+(0.1487)*(qy)+(1.2146)*(1./(zm*z6))+(0.09235)*(Kr z5/z6))+(0.4611)*(L 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xw V8*qf*qv/z6,-1.,1.))+(-0.46725)*Q1(qy>=jj));E wk=K4 q=Vk[x]Kn/z6;}C p0=wk(a-1,a),p1=wk(b-1,b),p2=wk(c-1,c);z7+=(1.4348)*(Q{p0,p1,p2}));z7-=(0.273175)+.9926;Z5 tf=z7>=k7;k7=Xw k7+.0022*(tf-(.72*(.45+qy))*hh),-6.,2.)Qt tf;}}fn;Zs e2{S at J,u7=0,n=0,vl J;qc wj;qb fo;Zu j4(S u H u>=0&&at[u]!=u7)at[u]=u7,vl Kt=u U5 ny(V9&r){++u7;n=0;j4(xa?Qq:Xf(N))R mv=L N,20)D t=0;n<mv&&t<n;t++Uh=vl[t],a=Wl,v=Xp(a+1);j4(v);j4(Xp(a-1));Z6<3;j++H Kv P y=vx[24*u+Xf(L 6,Kv))]Xr;j4(Xp(Ym[y]-1))M v>=0&&nr[v])j4(U3,6))])M Xq P y=X3[Xf(Xq)]X y>=0)j4(Xp(Ym[y]-1));}}}Z5 jr(V9&r,Qu Uh=vl[Xf(n)],i=Wl+1,j;if(i<N&&nr[Vg]]&&Xf(2)P v=Vg];j=i;i=Ym[U3,7))]]+1 U6{S v=kv[u][Xf(32)]Xr;if(Xq&&Xf(6)Jm)v=X3[Xf(Xq)U2 j=X4 M i==j||i==j+1 Z7 Z5 q8=Xf(2)R x8=Xf(2)?1:Xf(2)?1+Xf(5):q8?za[Z[j]]:ze[Kw]X i<j){O=q8?i:Q 0,i-x8);Vx=q8?j:i;Xz=(q8?L j+x8,N):j)-1 U6{O=j;Vx=q8?L i-1,j+x8):Q j+1,i-x8);Xz=i-1 M Vx==O||Vx>Xz Z7 zx(X0;Ye}S sj(Ul,Y qx){ny(s,r)R ti=1024;S bu=0,u8=0;wj=s;fo=w;E jb=[&](Jy s.qE()-qa*w.qz-(qf-1.)*Ur*qv;}C Qz=jb()C kt=zk;Yd<ti;++k H!(k&255)&&Z4>qx)Y4 Y t=1.78/zm;t*=Q.12,1.-Y(k)/ti);qs m X!jr(s,r,m)U9 zf=Jo C xp=Wz C ju=xp+kx[J3&4095]*t;ju+=zz.jl(X0 X ju+zf*qa<=-.28*z6||!qi(X0 U9 d=w.xp(Va,zf,0)X d==w.qo)W if(ju>d*qa H v4.mp(Va,ju
-qa*d))W uc(s,w,m,d)U6{zk=t*kz;q7=ky X!zw(s,w,m,ju,Uo,q7))W}++bu;v4.xy(s)X!w.qz)qt(s)C q=jb()X q>Qz){wj=s;fo=w;u8=bu;Qz=q;}}s=wj;w=fo;zk=kt;if(u8){v4.xy(s);}U!!u8;}}fp;Xk tj=.5;Xe n0(Z0,RNG&zh,Y qx,Y gy H N>=50)jg(Ut/Q Ut,jm+s.G));k6.xw();zz.x6()C k8=.12;Vc g5=0.11,tk=1,tn=0.982,CH=0.059,hj=.058;Yi n5=1,j6=4,p5=6;Vc n6=1.82,wo=.35,hl=0.747;fc=2;c9=.6;Y qq=1./vv;x4=29000/(qq*100+K6);U1){xc[i]=0;Z6<N;++j)jb[Vr=S(x4*(qq*sv(Kx-K6*rv(Kx));}x4*=qv;Vc u0=0.874,mf=1.4,rho=.27,n7=.05;Y tb=-1;S ug J;Y6)ug[Vg]]=Xp(i+1)R tq=8;Yi g6=256;ba=1.18;vj=1;gc=7;bc=5;if(N>=50)for(Y&d:yp Qo u=(Vo(1048576)+.5)/1048576.;d=-log(-log(u));}yq=.82;mj=.34;ml=.7;z6=W0;ky=12;kz=1.63;bg=30;mo=5;jj=.039;Vc n9=0.76,g7=1,fs=1.5;Yi w1=8;yr=.30;k2=3;Vc g8=2.52;d5=mo;if(d5&&N>=50)zq()C qr=0;Vc hn=g8*1.875,bv=.018;Yi g9=7;ub=4;v3=6;md=4;me=rq;Z8<4096;Wp kx[i]=-log((i+.5)/4096.);cy=13;vz=4;ma=2;rq=6;mc=6;cz=1.5;yh=.06;c3=.05;Y2 Z5 k9=Jn{Xq=qg.qj=0;Y7(za,N,1);Y7(ze,N,1);}Y zi=0.001+38.0*L 0.01,X2)C T0=zi*.38;Y ho=zi*.055;Y zm=Ut/T0,hp=0.0;long zp=Wo q1=Z4;q1-=tj/(1-tj)*(qx-q1)C cb=Ut/Q 1e-9,qx-q1);Uv long zo=0,q3=0;qb xs;qc ea;Y tr=Yj R eb=0 Zg I E&x7:xt)eb+=S(x7 Y8);I T qe=N<50?0u:(4*eb<N?6:13);Yi fq=15-n5;if(qe)w9(qe),ud(s);Z.reserve(N+16);Z5 jv=k9&&qe&&Ur<=qP;if(jv){Y7(xs.zj,N,4);xs.x6(s);xs.zu=Jn W2 if(Qa||Wk!=Un)xs.zu=Zo}Y pd=Ut;S zr=0;Vc ec=(k9&&qe)?js(s):0.0;Y qa=0.0,qf=Ut;E jw=[&](){jv=Zo if(!Wi)U;E p=vu(Z)X xf(p)&&jo(p)<=qP)s.x6(p);Yr s=jh;Wi=0;Uv}R pe=0,hq=0,ed=Wo vr=.625;Y y9=.385;Y2 Y hr=.92,ts=1.1,tt=.28;Y2 S ft=15;RNG u9(zh.s^0xd6b88aa9476ULL);B m6 cd;RNG tu(zh.s^0xabb195c18ULL)C mr=0 Zg;;q3++H(q3&255)Jm Qo t=Z4;d6=1+k2+S(q3>>10)Q5*cb;qr=qy;if(k9&&qy>=mr){printf("%.2f %.1f %ld %.3f;",mr,1e3*t,q3,s.qE());mr+=.1;}ky=qy<.44?12:12;tq=qy<.42?10:11;ma=3+(qy<.45?-1:1)*1;if(jv&&qy>=y9&&qy<.956&&!Qc){y9+=.25;k8=qy;k6.te();nq(s,xs,qe);zv.xx();k6.xw();tr=-1e20;E tv=[](E x7 P j3 J;Y7(j3,N,-1);Y6)if(x7[i]>=0)j3[x7[i]]=i;Vj(j3,N,x7);};tv(ug);Yd<L ft,td.at)Vm tv(td.hf[k])M jv&&qy>=k8){k8=qy+.052;if(qy>=.12&&qy<.959)zz.ji(s,qy);Yr zz.zg=0.;ud(s)M jv&&qy>.12&&qy<.958&&!Qc){zo+=fp.sj(s,xs,u9,zm,Uo,qx)M jv&&qy>=wn&&!(q3&(vo-1)))Z6<Q 1,256/vo);j++)zo+=he(s,xs,zh,zm,Uo)X jv&&qy>=cd.q1&&qy<.982&&!(q3&(cd.gx-1))&&cd.g2(s,xs,tu,zm,Uo))++zo;if(qe&&qy>=.08+xm.v7*.15)xm.ji(s)X qe&&!Qc)vg.v9(s,qy)X qe H!t5.n&&qy>=t5.qp){k6.te();jg(X2);jq(s);zy();w9(qe);zq();k6.xw();}t5.dm(s,qy)M qe&&qy>=vr&&qy<.975&&!Jg){vr+=.085;qc b=jh;Y f=j2;t5.yz(b,qx,Q 0,t5.n-960))X j2>f+1e-12&&j2-s.qE()+qa*Wi>(qf-1)*(jh.q9-Ur)*qv){s=jh;s.Uk X jv){Wi=0;xs.x6(s);}}Xb N>=20&&Qc==0 H!q3||(q3&Xo==0)jd(s);kr(s)M qe H qy>=.03 H!(q3&4095))k6.nu(s)M Ky)jy(s,zh)X(q3&4095)Jm Qo f=s.qE()-qa*Wi;if(f>tr){ea=s;tr=f M(q3&(zv.xv?32767:Xo)Jm H zv.xv&&Xq==16 H!(pe%8))qg.qj=12+ed++%4;X5!(pe%2))qg.qj=6+hq++%6;Yr qg.qj=pe/2%6;}pe++;qg.dm(ea,tr);zv.xx();tr=Yj;}Xb(q3&511)Jm Uh=Uy q3>>8)%N);w6(s,u);w6(s,(u+1)%N);ua(s,u);ua(s,(u+1)%N);w8(u,qe);w8((u+1)%N,qe);}qf=Ut+wo*ec*Q 0.0,Ut-qy/hl)M jv Qo u=qy/tn;if(u>=Ut)jw();Yr{if(q3&&!Wi)++zr;if(q3&&Ky){pd=Xw pd*exp(.10*(CH*.18-zr/32.0)),.04,4.0);zr=0 X!xs.zu&&(q3 Xr)Jm)xs.dz(s);}qa=zi*.075*.25*pd*pow(2.0/.075,u*u);}Xb q3&&Ky Qo ht=(zo-zp)/8192.0;Y ee=qe?hj:0.01;Y k5=n6*(qe?1.2:Ut)*.019*pow(ee,qy*(1+g5*(1-qy))*tk)R pg=0;Y6 P&h=ug[Vg]],v=Xp(i+1);pg+=h!=v;h=v;}Y fm=N*(1-exp(-mf*k5*8192/N))C vq=pg/(fm+.02)X qe){vq*=vg.ue;if(qy>=
tt)vq*=ts*td.v9(s,ft,fm,pg,k5,hr)M tb<0)tb=vq;tb+=(vq-tb)*rho;Y xr=Xw-n7*log(.025+u0*tb+(1-u0)*ht/(k5+1e-6)),-.06,.06);hp=Xw hp+xr,-1.8,Ut);zp=zo;}zm=Ut/(T0*pow(ho/T0,qy)*exp(hp));}zk=kz/zm;qs m;Y zn=-1;if(qe&&q3%g6==0 H!mi(Wb,zm,qf,jv?qa:0,zn))W}X5 qe&&(zh.s>>60)<(T)n5 H!((zh.s&7)?ga(Wb,j6,p5):ri(Wb,j6,p5)))W}X5 qe&&Uy zh.s>>60))<n5+fq H(S)(zh.s>>48&15)<tq H!fan(Wb,zm,Uo*L 10,Wi),zn))W}X5!c8(Wb))W}X5!jr(Wb,qe)Ui d=Wz X jv){d+=zz.jl(X0 R kt=xs.zf(m)C z5=Q7;E tw=[&]Q1 u6 H V3||qr<bv)U;Y uh=z5*(g8+qr*qr*hn)X qr>=jj+.01&&d+uh<=u6&&Uy zh.s>>34)&15)<w1 H d+uh+fs*z6<=u6&&d+z5+1.78*z6<=u6)U;E xz=Xa a,S b H a<0||b>=N)U 0.;S X9[b];Zi e=qd[x][y]Qt Jj(e&Yp*Ue+(e Vd;}C ez=Q{xz(O-1,Vx),xz(Xz,O),xz(Vx-1,Uj)});uh=g7*uh+n9*ez M fn.nw(Va,d,z5,qr,zm,qf,u6,d+uh>u6,xs,qa)&&qi(X0){q7=qr>=jj?ky:0;if(zw(s,xs,m,d+z5,Uo,q7)){v4.xy(s);++zo X!Wi)Uv}}}X d+z5+qa*kt<=0){tw(0);W}E tx=Xa x Jy d+z5<=qa*x;}R q5=xs.xp(Va,kt,tx)X q5==qb::qo||tx(q5)H!V3&&qr>=bv P z0=Z[O],z1=Z[Vx]R pay=xs.zu?0:xs.qn[O]*xs.qu(z0,O+Uj-Vx)+xs.qn[Vx]*xs.qu(z1,O);tw(qa*(pay-kt));}W}if(v4.mp(Va,d+z5-qa*q5))W if(!(V3==2?p6(X0:V3?xu(X0:qi(X0)H!V3&&S(zh.s>>50&15)<g9&&rt(Va,xs,z5,Uo,zh)){zo++X!Wi)Uv}W Xb!V3){Z5 ef=Zo if(qr>=jj&&qr<=.953&&d<qa*q5){q7=ky;ef=zw(s,xs,m,qa*q5,Uo,q7)M!ef)uc(s,xs,m,q5)U6{xd(X0;xs.ji(Va,q5);}v4.xy(s)U6{if(d<0&&d+(Q7)<=0)Jp;}zo++X!Wi&&(d>0||jv||qf!=Ut)&&Ur<=qP)Uv}k6.te();jw();Uv xa=0;}Xe ce(Z0,Y qx){Z5 va=Jn Vl va&&Z4<qx){va=Zo Ke<N&&Z4<qx;a++)V x8=1;x8<=4;x8++)V hu=0;hu<2;hu++)V d=1;d<N;d++){qs m;V3=0;if(hu==0){O=a;Vx=a+x8;Xz=Vx+d-1 U6{Vx=a;Xz=a+x8-1;O=a-d M O<0||Xz>=N||Vx>Xz)Y4 zx(X0 X xh(Va,1)>1e-12&&xg(X0){xd(X0;va=Jn}}}Uv}HX AI VF hv(Us s){VF a[4];Z8<4;Wp a[i]=Z3(s[2*i],s[Q4{0,8,1,9,4,12,5,13})+Z3(s[2*i],s[Q4{2,10,3,11,6,14,7,15});Z8<2;Wp a[i]=Z3(a[2*i],a[Q4{0,1,8,9,4,5,12,13})+Z3(a[2*i],a[Q4{2,3,10,11,6,7,14,15})Qt Z3(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Z3(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zu fu(F*o,Xj*t,Yi*ix,S n){Z8<n;i+=8)*Yy(o+i)=(VF)qw(t,*(Wg*)(ix+i));}AI VF vex(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yo(t+200.5f,VI)-200;VF r=(t-Yo(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF vlg(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Yo((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI F hs(VF s Jy s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI F hm(VF s){F x=s[0]D i=1;i<8;Wp x=Q x,s Wx;U x;}Zs xq{F CLIP=50;Ua qL=511;J4 qS Xs Xs,qD Xs Xs,vb Xs,es Xs,el Xs,t6 Xs,qQ[512*520];F*al,*be,*g,*z4,*tm;Wa bw;S KS=0,K=0;Yw)S ra Xs,ca Xs C e3 J,hw J,j5=10,j8=1,xe J,cen J,qN[506],qG[506],mu=1,hx=0,t0=J2 eg=0,qj J,k0=-1;Yq>in[506],ve[506];Zs hy{S a,b;Wa f,h;};Zl<hy>pr;Wa mar,msl;S cp[506];Zu ty(Yi*p){qN[0]=0 X6)qN[Vp=qN[k]+qR[Wj];qG[N]=0;Yg=N;k--;)qG[k]=qG[Vp+je[Wj]U5 fv(Y b){j5=b;Up(qS,Uc qS);Xj c=j5*.01,d=-K6*j5/j8;Y6){J4 x Xs;Z6<512;j++)x[j]=-80;Xc)x[j]=c*F(sv(Kx)+d*F(rv(Kx)-b;Z6<N;j+=8)*Yy(qS[i]+j)=vex(*Yy(x+j))D j=N;j<512;j++)qS[Vr=0;qS[i][i]=0;}Z8<512;Wp Z6<512;j++)qD[j][i]=qS[Vr;nh=0 U5 fx(Y qm Qo u=100*qm;Xc)e3[j]*=j8/u;j8=u U5 q1(Y qm){j8=100*qm;Yd<=Vh)Jd V1,Qp V1;Xc)in[lo[j]].Zz j),ve[hi[j]+1].Zz j);Yq>fr;K=0 X6){Yv:Qp)fr.Zz Z2)D j:Jd H fr.Xl)Z2=K++;Yr Z2=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);bw.Xu 5*z+16,0);F*p=bw.Ve;p+=(-Qn)p/4)&7;al
=p;be=al+z;g=be+z;z4=g+z;tm=z4+z;cp[0]=0;Xc)cp[j+1]=cp[j]+(hi[j]-lo[j]+8)/8*8;mar.Xu cp[N]+8,0);msl=mar;pr.clear(Vu a++)V b:xt[a])if(hi[a]>=lo[b])pr.Zz{a,b,Wa((hi[a]-lo[a]+8)/8*8,1),Wa((hi[b]-lo[b]+8)/8*8,1)});Y7(e3,N,0.);Y7(xe,N,1.);k0=-1;}F at(Ja,S j)Q2 al[k*KS+Wh*be[k*KS+Wh U5 nodes(){}Zu x7(S r){fu(qQ+r*KS,qD[ra[r]],ca,K)U5 e4(S c){J4 t Xs;fu(t,qS[ca[c]],ra,K)D Vt++)qQ[r*KS+c]=t[r];}Y eval(Vc*l,Y*gr){++eg;Y z=hx;Yi n=K/8,s0=Q k0,0);Z6<N;j+=8){VF x;Jh x[i]=j+i<N?F(j5*(l[j+i]-hw[j+i])):0.f;*Yy(el+j)=vex(x);}Up(es,Uc es);Y7(ra,512,qL);Y7(ca,512,qL);Xc)if(lo[j]<=s0&&hi[j]>=s0)es[Wh=el[j],J5=J6=j;V Vt++)x7(r);Yg=s0;k<Vh){VF*A=Yy(al+Qd*G=Yy(g+Qd*b=Yy(z4+Qd*e=Yy es,s{}X k>s0||k0<0 H k>s0)Yv:Jd)es[Wh=el[j];Xn)G[i]=b[i]*e[i]M k==s0){Xn)s+=A[i]=k0<0?G[i]:(Yy vb)[i]U6{Yv:Qp)if(J5==j)J5=qL,Up(qQ+Z2*KS,0,K*4)D j:Jd)J5=j,x7(Z2);Us qJ=Yy(al+(k-1)*KS)D Vt+=8){VF v[8]={};Xj*m=qQ+r*KS;Xn,m+=8){VF p=qJ[i];v[0]+=*Yy m*p;v[1]+=V2+Wy[2]+=V2+2*Wy[3]+=V2+3*Wy[4]+=V2+4*Wy[5]+=V2+5*Wy[6]+=V2+6*Wy[7]+=V2+7*KS)*p;}s+=A[r/8]=hv(v)*G[r/8];}Yv:Qp)if(Kb:Jd)J6=j,e4(Z2);}F t=hs(s);z+=log(t);t=1/t;Xn)A[i]*=t;}V c=0;c<K;c++)be[(Un)*KS+c]=ra[c]!=qL;Yg=Un;k>s0;k--){Yv:Jd)if(Kb:Qp)J6=j,e4(Z2);J4 buf Xs;VF*A=Yy(be+(k-1)*KS),*x=Yy(be+Qd*G=Yy(g+Qd*y=Yy buf,s{};Xn)y[i]=x[i]*G[i],A[i]=VF{}D Vt+=8){VF b=y[r/8]X hs(b)Jm)W VF c[8]D q=0;q<8;q++)c[q]=VF{}+b[q];Xj*m=qQ+r*KS;Xn,m+=8)A[i]+=*Yy m*c[0]+V2+J8[1]+V2+2*J8[2]+V2+3*J8[3]+V2+4*J8[4]+V2+5*J8[5]+V2+6*J8[6]+V2+7*J8[7];}Xn)s+=A[i];F t=1/hs(s);Xn)A[i]*=t;Yv:Jd)if(J5==j)J5=qL,Up(qQ+Z2*KS,0,K*4)D j:Qp)J5=j,x7(Z2);}Up(t6,Uc t6);Xc)gr[j]=xe[j]>1e-3?-xe[j]:0,z-=j5*(xe[j]>1e-3?xe[j]*l[j]:0);Yg=s0;k<=Vh H k>s0)Yv:Qp)gr[j]+=t6[Wh,t6[Wh=0;if(k==N)Y4 VF*A=Yy(al+Qd*b=Yy(be+Qd*v=Yy t6,s{};Xn)s+=A[i]*b[i];F t=1/hs(s);Xn)b[i]*=t;if(k>k0)Xn)v[i]+=A[i]*b[i];}U z/j5;}Ua qH=12;Y sH[qH]J,yH[qH]J,rH[qH]R nh=Wo yz(S eh,Y tol Jy 0 U5 ei(F u5){}Zu cg(Y u5){}Y bx(S qB,S eh,Y tol,F u5 Jy 0;}};Zs hz{J9>Zs St{Zn b[WN];F v,cq,qf;S zp;};B Y2 F NO=-1e30f;J4 nt Xs,Oc Xs,BT[64][256],LS[513*520]R LK=0;T Q8 P8[256][8];Xj*LP[513];Wa bz;F mb[513];Zl<Zl<T>>ug;Wa cs,z4;Zl<T>ci,fo,hk;Wa sk,ph;Zl<array<F,1>>dum;Y occ=.8;F eps=1e-4,wbe=1,ej=1;ll fy=0,ek=0,h0=0,em=0,e5=Wo ql=-1,b3=0;Yq>b4,x5;Y vc=-1;Y j9=0,rs=0,rw=1e-9;S xn=80,RR=1,RS=5;Y RQ=0;Zl<Q8>f4;Y RT=3,jv=.3,u5=.6;Wa en,e6;J4 L1 Xs Xs,L2 Xs Xs;Zu x6(){ftz()D m=0;m<256;m Jx n=0;Jh if(m>>i&1)P8[m]Kt=i Zg;n<8;)P8[m]Kt=0;}}Zu vs(I xq&G,S z3){Yi KS=G.KS;en.Xd(Zm(KS)*(N+2)+8);e6.Xd(en Y8);B F y[520],z[520];Xc P l=Q lo[j],z3-1),h=hi[j]+1;if(l>=h)W F s=J2 n=0;Yg=h;k>l;k--H k<h)s+=G.at(k,j);F q=L 1.f,Q 0.f,s));y[n]=Q q,eps);z Kt=Q 1-q,eps);}Z8<n;i+=8){VF a;Z1&a,y+i,Ko;Z1 y+i,&a,32);Z1&a,z+i,Ko;Z1 z+i,&a,32);}Xn)en[(h-i)*KS+G.Wh=y[i],e6[(h-i)*KS+G.Wh=z[i];}}J9>OX Zu sj(xq&G,S qS){Yi K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Kp.mu;ug.Xu N,{})X qS>9999){for(E*v:{&cs,&sk,&ph}Ka(10*qS)Zg E*v:{&ci,&hk}Ka(10*qS);}vs(G,0);{Xj c=G.j5*.01,d=-K6*G.j5/G.j8;Y6)Xc)L2[j][i]=L1[Vr=c*F(sv(Kx)+d*F(rv(Kx)-F(G.j5);}Q0<W9>>xo,nx;if(qS>9999)for(E*v:{&xo,&nx}Ka(5*qS);xo.Xu 1,W9>{});F qf=0;Xc)qf+=je[j];xo[0].qf=qf;xo[0].zp=K;Yw)S ag[520],ca[520];Y7(ag,520,xq::qL);Y7(ca,520,xq::qL)C xz=.2,q2=30;F eo=0;Z8<512;Wp L1[xq::qL][i]=L2[xq::qL][i]=0;Y7(LS+K*LK,K,0.f)C t0=j9>0?Z4:0,b5=0;ll b6=fy;f4.Xu N+1,0)X xn)Yg=0,l=N;k+2<Vh)if(RQ>0?(Un-k<=RQ*l&&l-(Un-k)>=5)||l-(Un-k)>=xn:(k+1)%xn==0)f4[k]=1,l=Un-k;B Zn pm
Xs[WN];Zn qH[WN];Z5 pc Xs;Zs MQ{F sc;T id;};Zl<MQ>mq X6){Yv:G.Qp)if(ag[G.Wh==j)ag[Js r=G.Z2;ag[r]=j;J4 t Xs;fu(t,L2[j],ca,K)D c=0;c<K;c++)LS[c*LK+r]=t[c];}V Xh)qH[w]=0;Yv:G.ve[Vp)qH[G.Z2>>6]|=1ull<<(G.Z2&63);Xj Ts=G.qN[Vp;I Zm n=xo Y8;F tz=0;{S c=0 Qe<n;q+=1+n/64)tz+=xo[q].qf,c++;tz/=c M j9>0&&k>40&&!(k&7)&&fy>b6 Qo now=Z4,wl=(now-t0-b5)/(fy-b6),xl=j9-now;V i=k;i<N;Wp if(f4[i])xl-=rs/rw*(N-i-1);qS=L 45000.,Q 3000.,xl/(N-k)/Q wl,1e-9)));}F ep=0,fz=0,dl Xs;Xj*be=G.be+k*G.KS,*Kq D Vt Jx j=ag[r];pc[r]=Zo if(j==xq::qL){nt[r]=NO;Oc[r]=dl[r]=0;W}F w=ly[r]-ej*F(G.j5*(G.e3[j]+G.cen[j]));dl[r]=ln[r]-w;ep+=w;Oc[r]=cc*qR[j];fz=Q fz,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(je[j]*Ts-F(qR[j])*je[j]+qR[j]*tz)D Xh)pm[r][w]=U8 p:kf[j])if(hi[p]>=k H lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Jn Yr nt[r]=NO;}}V g=0;g<n32;g++){F*t=BT[g];t[0]=U8 m=1;m<256;m Jx l=Vi(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z4.Xd(n);Y7(mb,K+1,NO);mq V1;ek+=n Qe<n;q++){Kg[q];I T Q8*y=(I T Q8*)s.b;F Kj,d=U8 g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];F x=s.v+ep+((a+b)+(c+d))-cc*(s.cq-Ts)*s.qf,dp=tz-s.qf;Zn m=U8 Xh)m|=qH[Jk __builtin_expect(m!=0,0)P dq=0,r=U8 Xh){Zn z=qH[Jk z)dq+=__builtin_popcountll(z),r=w*64+V0(z);}z4[q]=NO;if(dq==1)mq.Zz{x+nt[r]+LS[s.zp*LK+r]+dp*Oc[r],T(q<<9|r)});W}z4[q]=x;x+=Q 0.f,dp*fz)X x>mb[s.zp])mb[s.zp]=x;}F Qz=NO,mk[513]D c=0;c<=K;c++H mb[c]<=NO)W VF x=VF{}+NO;K5*nz=(Us)nt;Z8<n8;Wp{VF y=l[i]+nz[i];x=y>x?y:x;}mk[c]=hm(x);Qz=Q Qz,mb[c]+mk[c]);}for(E&x:mq)Qz=Q Qz,x.sc);Vc xe=qS/(1-xz);Zm xr=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,qS/16)));F ft=-1e20f;if(Qz<=-1e25f){ql=-1;U;}E t1=[&]Qn q,F th,F*os,T*oi)AL{Kg[q];Xj bs=z4[q],dp=tz-s.qf,tp=bs+Q 0.f,dp*fz);Xj*p=LP[s.zp]R o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Us)p+dp*((Us)p)[1];VI sl=((Wg*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(I VX*)s.b;wd=Z3(bb,ix)U6 Jh wd[i]=((Yi*)s.b)[ix[i]]R m=yx((VI)(sc>th))&~yx(wd<<(31-(sl&31)));VB pb;Z1&pb,P8[m],8);VI pv=Yo(pb,VI);VF a=Z3(sc,pv);VI b=Z3(sl|S(q<<9),pv);Z1 os+o,&a,32);Z1 oi+o,&b,32);o+=__builtin_popcount(m);}U o;}D att=0;;att++,q2*=2){Xj wa=n*20<xe||att>4?-1e20f:Qz-q2;bz.Xd(Zm(K+1)*(K+16)*3+64);F*lp=bz.Ve;lp+=(-Qn)lp/4)&7;V c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xj wx=wa-mb[c];Zs E2{F k;S r;}e[520]R m=0;K5*nz=(Us)nt;if(mk[c]>wx)Z8<n8;Wp{VF y=l[i]+nz[i]D z=yx((VI)(y>Q wx,-1e25f)));z;z&=z-1 P r=Vi(z);e[m++]={y[r],i*8+r};}Xb m>24)sort(e,e+m,[](I E2&a,I E2&b Jy a.k>b.k;});Yr V a=1;a<m;a++){E2 x=e[a]R b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Ke<m;a+=8,lp+=24)Jh{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jh lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 M n*20<xe){q2=60;Y4}ph V1;B F os[1024];B T oi[1024]V7 q=xr/2;q<n;q+=xr H z4[q]<=NO U9 m=t1(q,wa,os,oi);Z8<m;Wp ph.Zz os Wx;}for(Zm q=xr/2;q<mq Y8;q+=xr)if(mq[q].sc>wa)ph.Zz mq[q].sc);Zm rk=xe/xr;if(ph Y8>rk+1){Qg+rk,Vv;ft=ph[rk];q2=Q 4.,1.3*(Qz-ft)+1);Y4 Xb wa<=-1e19f){q2=60;Y4}}I Zm h2=2*Zm(xe)+64*(K+16)+1024;if(cs Y8<h2)cs.Xd(h2),ci.Xd(h2);Zm nc=0;E ya=[&]Qn to){ph.Xu cs.Zy,cs.Zy+nc);Qg+to,Vv;ft=ph[to];Zm m=0 V7 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>ft;}nc=m;}Qe<n;q++H z4[q]>NO)nc+=t1(q,ft,&cs[nc],&ci[nc])X Jt);}for(E&x:mq)if(x.sc>ft){cs[nc]=x.sc;ci[nc++]=x.id;if(Jt)M nc>1.25*xe+64)ya(xe);em+=nc X!nc){ql=-1;U W6 lg=8;Vl(1u<<lg)<nc*2)lg++;fo.Xu 1u<<
lg,0);nx.Xd(nc);hk.Xd(nc);sk.Xd(nc);T m=0;Xj cp=eo;F mx=NO V7 c=0;c<nc;c++){I T id=ci[c],r=id&511;Kg[id>>9];Yi j=ag[r]X pc[r]){Zn z=U8 Xh)z|=pm[r][Jk z)W}W9>&t=nx[m]D Xh)t.b[w]=(s.b[w]|(r>>6==T(w)?1ull<<(r&63):0))&~qH[w];B I Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jl,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;V Xh)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jl;T x=h>>(64-lg),tg=h&255;Xj v=s.v+LS[s.zp*LK+r]-cc*je[j]*s.cq-cp;S at=-1 Zg;fo[x];x=(x+1)&((1u<<lg)-1)H(fo[x]&255)!=tg)W T i=(fo[x]>>8)-1;I W9>&o=nx[i];Z5 e=o.zp==S(r)D Xh)e&=o.b[w]==t.b[w]X e){at=i;Y4}Xb at>=0){h0++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=Q mx,v);W}t.v=v;t.cq=s.cq+qR[j];t.qf=s.qf-je[j];t.zp=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=Q mx,v);fo[x]=++m<<8|tg M!m){ql=-1;U;}xz=.7*xz+.3*L.75,1-Y(m)/nc)X m>1.1*qS+64){ph.Xu sk.Zy,sk.Zy+m);Qg+qS,Vv;F c=ph[qS];T o=0 Zg T Zq<m;Wp if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}fy+=m;nx.Xd(m);ug[k].Xu hk.Zy,hk.Zy+m);eo=mx;xo.Uf(nx)D j:G.Qp)if(ca[G.Wh==j)ca[Js c=G.Z2;ca[c]=j;fu(LS+c*LK,L1[j],ag,K)M f4[k]Qo a=Z4;f0<WN>(G,k,xo);a=Z4-a;b5+=a;rs+=a;rw+=N-k-1;}}ch<WN>(xo);}J9>Zu f0(xq&G,Ja,Zl<W9>>&xo){Yi K=G.K;Kp.mu,Ts=G.qN[Vp;Xj*Kq,*be=G.be+k*G.KS;B F dl Xs R er Xs;Y7(er,512,-1);Xc)if(lo[j]<=k&&hi[j]>k)er[G.Wh=j;V Vt++)dl[r]=er[r]<0?0:ln[r]-ly[r]+ej*F(G.j5*(G.e3[er[r]]+G.cen[er[r]]));Wa sc(xo Y8);F Qz=NO Qe<xo Y8;q++J1&s=xo[q];F x=s.v-cc*(s.cq-Ts)*s.qf+wbe*log(be[s.zp]+1e-30f)D e=K1=s.b[e];b;b&=b-1)x+=dl[e*64+V0(b)];sc[q]=x;Qz=Q Qz,x);}Y e7=0;B F t6 Xs;Up(t6,Uc t6);Up(G.vb,Uc G.vb);G.t0=0 Qe<xo Y8;q++Qo w=jv*(sc[q]-Qz)X w<-12)W w=exp(w);E&s=xo[q];e7+=w;G.vb[s.zp]+=w;G.t0+=w*s.cq;V e=K1=s.b[e];b;b&=b-1)t6[e*64+V0(b)]+=w;}V Vt++)G.vb[r]/=e7;G.t0/=e7;Y7(G.xe,N,1.);Xc)if(hi[j]<=k)G.xe[j]=0;X5 lo[j]<=k)G.xe[j]=Q 0.,1-t6[G.Wh/e7);G.k0=k;G.nh=Wo dt=G.t0-G.qN[Vp D m=k+1;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.bx(RR,RS,RT,u5);vs(G,k+1);}J9>Zu ch(Zl<W9>>&xo){Yq>id(xo Y8)V7 Zq<id Y8;Wp id[i]=i;S kp=min<S>(id Y8,60);X1(id.Zy,id.Zy+kp-1,id.Jz,[&]Yu{U xo[a].v>xo[b].v;});ql=vc=-1;V q=0;q<kp;q++){Yq>r(N);T c=id[q];Yg=N;k--;){T x=ug[k][c];r[k]=x&511;c=x>>9;}Y g=0,e=0,t=0,co=jf X6 H k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*je[r[k]];t+=qR[r[k]];}Y f=(jm+g)/(jm+100.*(Un))*100*exp(-co*qv-K6*e)X f>vc)vc=f,x5=r,b3=g;if(co<=qP&&f>ql)ql=f,b4=r;}}Zu go(xq&G,S qS){}};B xq gd;B hz bm;We et(qc&xo,Y j9 Qo eu=tj;tj=0;Yq>p(N);Y6)p[i]=i;sort(p.Zy,p.Jz,[](Ww b P x=lo[a]+hi[a],y=lo[b]+hi[b]Qt x<y||(x==y&&a<b);});gd.q1(1/(jm+88.*(Un)))X gd.K>(gd.pr.Xl?.5:.3)*N H!gd.pr.Xl Z7 j9*=.5;eu=.2;}bm.x6();gd.ty(p.Ve)C Qz=-1;V z2=0;z2<6;z2++H z2){gd.ty(bm.x5.Ve);gd.k0=-1;Y7(gd.xe,N,1.);gd.fx(1/(jm+bm.b3));}gd.fv(20);gd.bx(z2?3:6,12,8,.6);bm.j9=z2?j9:U8 w=z2?30000:100;;w*=10){bm.go(gd,w)X!bm.x5.Xl||w>3000)Y4 Xb bm.x5.Xl)Y4 if(bm.ql>Qz){Qz=bm.ql;xo.x6(bm.b4);qt(xo)M(z2&&Qz>0)||Z4>j9)Y4 if(bm.ql<0)gd.mu*=1.5;}bm.ug V1 X Qz>0)tj=eu;U Qz>0;}
#undef V
#undef Y
#undef S
#undef U
#undef I
#undef B
#undef W
#undef F
#undef T
#undef X
#undef J
#undef Z
#undef E
#undef P
#undef D
#undef H
#undef R
#undef L
#undef M
#undef Q
#undef C
#undef O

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
#define V for(int
#define Y double
#define S int
#define U return
#define I const
#define B static
#define W continue;
#define F float
#define T unsigned
#define X ;if(
#define J [505]
#define Z s.p
#define E auto
#define P ){S
#define D ;V
#define H ){if(
#define R ;S
#define L min(
#define M ;}if(
#define Q max(
#define C ;Y
#define O m.a
LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;I Q8*tl=getenv("ROUTE_TL");Vc TL=tl?atof(tl):4.75;RNG zh(32769009469546ULL);synth();T_START=chrono::steady_clock::now();CPU_START=clock();N Uw;L0=zb();qP=zb();Qv.Xd(N);qR.Xd(N);je.Xd(N);b7.Xd(N);jm=0;Y6){Qv[i]=wp();qR[i]=zb();je[i]=zb();b7[i]=zb();jm+=Qv[i];jf+=je[i]*L0+qR[i]*b7[i];}SR.Xu(Zm)N*N,0)Ju=L vh(),100000u)Ju|=L vh
(),1000u)<<17;S qQ Uw;xt.Xu N,{});kf.Xu N,{})D e=0;e<qQ;e++Uh Uw-1,v Uw-1;xt[u].Zz v);kf[v].Zz u);}lo.Xd(N);hi.Xd(N);Y6){lo[i]Uw-1;hi[i]Uw-1;}qC=jm+100.0*(Un);qv=Ut/Q1)qP;jx();Y6)yd[i]={S(qR Wx,Qm}C wb=U8 a=0;a<N;a++Qo m=U8 b=0;b<N;b++)m=Q m,sv(Ks);wb+=m;}vv=Q Ut,jm+0.7*wb)Jv Wq)J0=(Q6);cv=.15;ut();jg(Ut/vv);zy();Yq>ct=km([](S,S v Jy um(v);})X ct.Xl||!xf(ct)){Zl<Q8>d3(N,0);ct V1;t8(d3,0,&ct)M!xf(ct))U 1;qc xo;xo.x6(ct);qt(xo)X N>=2 H N>=12&&!et(xo,TL*.5))for(;xo.q9>qP&&Z4<TL*.9;){qc a=xo;p8(a,zh,L TL*.96,Z4+TL*.065))X a.q9<xo.q9)xo=a;}{S ui=0;U1)ui+=hi[i]-lo[i];zv.xv=ui>.26*N*N&&qQ<2*N;n0(xo,zh,TL*(N<50?.962:.95),.7);xo=Jg?xo:jh;if(N>=50&&!Jg H t5.n)t5.yz(xo,L TL*.985,Z4+TL*0.05));}}qc s=Jg?xo:jh;ce(s,TL*0.994);}E&ve=Jg?xo.p:jh.p;printf("end %.0f F %.6f\n",1e3*Z4,j2)Qt 0;}
