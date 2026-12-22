#include <bits/stdc++.h>
#pragma GCC optimize("O1")
#define HX _Pragma("GCC optimize(\"O3\")")
#define LX _Pragma("GCC optimize(\"O1\")")
#define CW __attribute__((__optimize__("O1"),__noinline__))
#define OX __attribute__((__optimize__("O3")))
using namespace std;using ll=long long;static chrono::steady_clock::time_point T_START;static clock_t CPU_START;static bool CPU_BUDGET=false;typedef int VI __attribute__((vector_size(32)));typedef unsigned VU __attribute__((vector_size(32)));typedef float VF __attribute__((vector_size(32)));typedef short VH __attribute__((vector_size(32)));typedef long long VL __attribute__((vector_size(32)));typedef char VC __attribute__((vector_size(32)));typedef short VS __attribute__((vector_size(16)));typedef unsigned char VB __attribute__((vector_size(8)));typedef int VX __attribute__((vector_size(32),aligned(4)));
#define AL __attribute__((always_inline))
#define AI AL static inline
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
AI VI qx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fs(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned y5(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nd(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned r9(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int d9(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
#include <sys/resource.h>
extern "C" int GetProcessTimes(void*,void*a,void*b,void*c,void*d){rusage r;getrusage(RUSAGE_SELF,&r);*(unsigned long long*)c=r.ru_stime.tv_sec*10000000ull+r.ru_stime.tv_usec*10;*(unsigned long long*)d=r.ru_utime.tv_sec*10000000ull+r.ru_utime.tv_usec*10;return 1;}
static double processCPU(){uint64_t c=0,e=0,k=0,u=0;if(!GetProcessTimes((void*)(intptr_t)-1,&c,&e,&k,&u))return-1.0;return(double)(k+u)*1e-7;}
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;static double lastWall=-1.0,lastCPU=0.0;if(wall-lastWall>0.005){double c=processCPU();lastCPU=c>=0.0?c:wall;lastWall=wall;}static double used=0.;used=max(used,lastCPU+(wall-lastWall));return max(used,.5*wall);}
#define R for(int
#define Y double
#define S int
#define Z return
#define H const
#define A static
#define Zg ;for(
#define M continue;
#define F float
#define Zj uint32_t
#define D unsigned
#define Zl vector
#define Zm size_t
#define Zn uint64_t
#define Zo false;
#define Zp j=0;j<N;j++)
#define X ;if(
#define Zr i=0;i
#define P [505]
#define Zt qj[j]
#define Zu struct
#define B auto
#define V s.p
#define Zx void
#define Zy begin()
#define Zz memcpy(
#define Z0 j=0;j<N;
#define Z1 u=0;u<N;u++)
#define Z2 inline
#define Z3 push_back(
#define Z4 qc&s
#define Z5 k=0;k<N;k++)
#define Z6 R Zr
#define W Z Zo
#define J ){S
#define Z9 H Z4,H qt&m
#define Ya Z4,H qt&m
#define Yb H Z4
#define Yc Z true;
#define Yd S a=m.a,b=m.b,c
#define I ;R
#define Yf H S
#define Yg __builtin_shuffle
#define Yh bool
#define Yi s.PO
#define Yj (VF*)
#define Yk elapsed()
#define Yl R k
#define Ym -numeric_limits<Y>::infinity()
#define Yn alignas(32
#define Yo s.PP
#define Yp s.q4
#define Q ){if(
#define Yr =0;R
#define Ys __builtin_convertvector
#define Yt 524287)
#define Yu Zl<S
#define Yv else
#define Yw break;
#define Yx while(IN[IP]>='0'&&IN[IP]<=
#define Yy a=m.a,b=m.b,c
#define Yz (S a,S b)
#define Y0 fill_n
#define Y1 sizeof(S)
#define Y2 A Z2
#define L min(
#define U ;S
#define Y5 constexpr
#define Y6 H F
#define T ;}if(
#define Y8 .size()
#define Y9 Z6<N;i++
#define E max(
#define Xb [&](S
#define Xc }if(
#define Xd resize
#define Xe A Zx
#define Xf A Y
#define Xg r.qh
#define Xh [512]
#define Xi >>19)
#define Xj w=0;w<WN;w++
#define Xk A S
#define Xl empty()
#define Xm V[k]
#define Xn Z6<n;i++
#define Xo 131071)
#define Xp s.at
#define Xq qg.ql
#define Xr &65535
#define C ;Y
#define Xt assign(
#define Xu Y zn,Y qf,Y
#define Xv s,m)
#define Xw clamp(
#define Xx i++)
#define Xy H Y
#define Xz copy_n
#define X0 int16_t
#define X1 m.c
#define X2 nth_element
#define X3 s.qn
#define X4 u][v]
#define X5 qg.qp[u]
#define X6 Yp[v]
#define X7 Yv if(
#define X8 short
#define O m.a
#define Va k+1]
#define Vb x=V[a],y=V
#define Vc v=0;v<N;
#define Vd Xi*.000002
#define Ve data()
#define Vf (IN[IP++]-'0')
#define Vg V[i
#define Vh __builtin_ctz
#define Vi k+1
#define Vj s.zu
#define Vk while(
#define Vl ;k++)
#define Vm uint16_t
#define Vn zi.qh
#define Vo IN[IP]==
#define Vp i][j]
#define Vq Xb i,S j
#define Vr r=0;r<K;r
#define Vs )I a=0;a<N;
#define Vt pk.end(),greater<F>())
#define Vu zi.qp()
#define Vv m.b
#define Vw *X3-0.002*rv
#define Vx R j:kc[k]
#define Vy __builtin_ctzll
#define Vz Y2 Yh
#define V0 Zg Zm
#define V1 *Yj(m
#define V2 m.xd
#define V3 >>32)
#define V4 template
#define V5 second
#define V6 m.dC
#define V7 Yb,RNG
#define V8 A Y5 S
#define V9 qb::qv
#define Ua 0,sizeof
#define Ub Yl=a;k
#define Uc I k=0;k
#define Ud Zt]
#define Ue qp()
#define Uf N-1
#define Ug .001*X3
#define Uh swap
#define Ui .001
#define Uj R j
#define Uk )M Y
#define Ul X1+1
#define Um .clear()
#define Un j:in[k]
#define Uo Z4,qb&w,RNG&r,Xu qa
#define Up Gi+=m.pl;s.Ei+=m.pn
#define Uq s.za+=V6;s.Up;s.kq(
#define Ur qf,qa
#define Us p[k]
#define Ut memset
#define Uu s.za
#define Uv H VF*
#define Uw Zl<F>
#define Ux k*KS),
#define Uy 1.0
#define Uz (H VH*)
#define U0 qu(s);
#define U1 =(S)zd()
#define U2 J u
#define U3 I Zp
#define U4 >>17)
#define U5 S((
#define U6 hi[v]
#define U7 v:xv[u]
#define U8 Z6<N;++i
#define U9 ]X v<0)W
#define Wa u0[v][Xg(L nr[v]
#define Wb >>16
#define Wc ;}Yv
#define Wd lo[v]
#define We ze(0,Uf)
#define Wf ){Y
#define Wg ;}Zx
#define Wh )M S
#define Wi hi[u]
#define Wj Yl=0;k
#define Wk s,zi,m
#define Wl xm(s,m,1,qf)
#define Wm v=0;Yx'9')v=v*10
#define Wn x=V[p1],y=V[p2
#define Wo A Yh
#define Wp W S
#define Wq H VI
#define Wr xu.qz
#define Ws Yp[u]
#define Wt Yi[b]-Yi[a]
#define Wu Yo[b]-Yo[a]
#define Wv 0;Y
#define Ww R Vc v++
#define Wx Ur,q3-1)){jg.yy
#define Wy Yz{Z(a<0||b<0)
#define Wz H Zj qP=524287u;m.pl=U5 n1&qP
#define W0 -Yi
#define W1 S a,S
#define W2 [i])
#define W3 KS)*p;v
#define W4 Ui+38*L.01,X3)
#define W5 first
#define W6 ;Z
#define W7 R Z1
#define W8 -Yo
#define W9 ;memmove
#define Qa ;}S
#define Qb (Zj)
#define Qc H Yu>
#define Qd end()
#define Qe Yn)F
#define Qf St<WN
#define Qg lo[u]
#define Qh u,v)
#define Qi lo[j]
#define Qj (q5&16383)
#define Qk V0 q=0;q
#define Ql J p1=O,p2=X1
#define Qm X2(pk.Zy,pk.Zy
#define Qn J Yy=m.j,d=Ul
#define Qo Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qp Xi)-U5 o1 Xi+(o2 Xi+(o3 Xi
#define Qq pn+=U5 t U4+(z U4)-U5 l U4
#define Qr {0,1,2,3,4,5,6
#define Qs S(x5 W2,X0(lo W2,X0(hi W2
#define Qt (Zm
#define Qu v0[Xg(xe)]
#define Qw (Vi)*G.KS]
#define Qx t=0;t<ns;t+=8)
#define Qy E 0.,v9.xa-te)-td-1.e-12
#define Qz qt&m
#define Q0 m.pn
#define Q1 ;}Y2 Zx
#define Q2 Vq Q i<0||j==N)Z 0.;S
#define Q3 top
#define Q4 A Zl
#define Q5 (Y
#define Q6 H{Z
#define Q7 x5[j]
#define Q8 (S)(((Zn
#define Q9 2*i+1],VI
#define Ja ;Z6<K/8;Xx{VF
#define Jb qt m X!jt(Wk)Uk d=xm(s
#define Jc X t>qy)Yw Y q1=(t-q0)
#define Jd sr(Qh&Xo+((sr(Qh U4<<19
#define Je zo>=0?zo:k2[Vu&4095]/zn
#define Jf );Q0=U5 n1 Xi+(n2 Xi+(n3
#define Jg char
#define Jh 1ULL<<
#define Ji S k
#define Jj ;}Y
#define Jk if(k
#define Jl 0;S
#define Jm L 1.,
#define Jn w.q2
#define Jo hi[j]
#define Jp Uj=0;j
#define Jq *(VI*)
#define Jr jk.p.Xl
#define Js Z6<8;Xx
#define Jt y==x||y==x+1
#define Ju vy[x]+ve[y]-
#define Jv w]&~s.b[w]X
#define Jw 0xD6E8FEB86659FD93ull
#define Jx )X
#define Jy ==0
#define Jz true;
#define J0 ++J
#define J1 +=8){VF
#define J2 w.zg(m)
#define J3 SR[Qt)a*N+b]
#define J4 M if(!xl(Xv)M xf(Xv
#define J5 Z9 J Yy=X1,dw=b-a,dx
#define J6 pl+=U5 t&Xo+(z&Xo)-U5
#define J7 nc>2*Zm(zw)+256)yf(zw
#define J8 V0 Zr<Qt)N*N;Xx SR[i]
#define J9 Y2 Y
#define Ka I Z1
#define Kb S u
#define Kc P P
#define Kd A F
#define Ke 520]
#define Kf 32)
#define Kg R Zp
#define Kh qd[X4
#define Ki ){B
#define Kj r.Ue
#define Kk ra[Ud
#define Kl ca[Ud
#define Km xr::qH
#define Kn 1]:N
#define Ko zw[j]
#define Kp KS)*c
#define Kq V4<S WN
#define Kr )v->reserve
#define Ks S v){Z
#define Kt Y qf,Y qa
#define Ku I j=0;j
#define Kv R a=0;a
#define Kw ua+(b-a)
#define Kx H Qf>&s=xg
#define Ky w=0;w<qT;w++
#define Kz a=0,b=0,c=0
#define K0 W V2=2;O=a;Vv=b;X1
#define K1 56&15)<vz&&na)u=xx[(
#define K2 &](VI q)AL{VI x=qx(qJ
#define K3 W6(Ju(q&Yt*Ug+(q Vd)
#define K4 Y6 cc=G.xt*qw/G.j5*G
#define K5 ly=&e6[Qw,*ln=&rt[Qw
#define K6 a,b)
#define K7 [n++]
#define K8 jd[u]
#define K9 Vg-1]
#define Ha i,j)
#define Hb (q5&8191)Jy
#define Hc s.ze(O,X1)
#define Hd ++z6){U8 Wf qm=-1e6
#define He 0;r<2;r++){H X8 sh
#define Hf if(Kl==j)Kl=qH,rp(Zt
#define Hg 0;e<WN;e++)for(Zn b
#define Hh U5 o1&qP)+(o2&qP)+(o3
#define Hi J6 l&Xo+(h&Xo);m.Qq
#define Hj v=ky[u][Xg(Kf]Xr;if
#define Hk Q2 x=Vg],y=V[j];D
#define Hl i,Kf;a=so(a)*F(occ
#define Hm Uv l=(Uv)(LS+c*LK),
#define Hn .002
#define Ho copy
#define Hp ;B
#define Hq R t
#define Hr 506]
#define Hs };Zu
#define Ht V[c
#define Hu ;H Yh
#define Hv w.qz
#define Hw jx&&q1
#define Hx for(B
#define Hy &&Xq>=4
#define Hz qS[i]
#define H0 getenv("ROUTE_TL")
#define H1 pair<S,S
#define H2 w.xq(s
#define H3 F(sv(Ha)+d*F(rv(Ha
#define H4 R z6=0;z6
#define H5 v5.x0(s)
#define H6 Z4,qb&w,H
#define H7 qS=Yj(al+Ux
#define H8 f&=f-1){Yf
#define H9 *qw,-0.5*zj,2.0*zj
#define La i=Uf;i>=0;i--U2=ps
#define Lb Qx{Wq qG=Jq(ci+t),qK
#define Lc AL{Yf i=ci[q],j=cj
#define Ld if(Kk==j)Kk=qH,Ut(qP
#define Le Ud=Km;Uj:G.in[k]J
#define Lf Z6<n8;Xx{VF y=l[i]
#define Lg [i]-vy[j]:qo[Vp-ve
#define Lh ;Zj l=sr(x,v),h=sr
#define Li sr(y,v);m.Hi+(h U4
#define Lj Hq=ns;t&7;t++)ci[t
#define Lk Jq(cj+t),K=Jq(ck+t
#define Ll jw+xm(s,h,1,qf)+k6
#define Lm s);z3();mf(qe);zr(
Zu RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Ue{s^=s<<13;s^=s>>7;s^=s<<17;Z s Jj uni(){Z(Ue>>11)*(Uy/9007199254740992.0)Qa qh(S n){Z(S)(((Ue V3*(Zn)Qb n)V3;}};Q4<Jg>IN;A Zm IP=0;Xe ff(){IN.Xd(1<<22);Zm jc=0 Zg;;Q jc==IN Y8)IN.Xd(IN Y8*2);Zm r=fread(IN.Ve+jc,1,IN Y8-jc,stdin)X r==0)Yw jc+=r;}IN.Xd(jc);IN.Z3 0);}Xe un(){Vk IN[IP]&&(Vo' '||Vo'\n'||Vo'\r'||Vo'\t'||Vo'\v'||Vo'\f'))IP++;}A ll zd(){un();ll Wm+Vf;Z v;}A Zj vh(){un();Zj Wm+Qb Vf;v*=1000;if(Vo'.'){IP++;Zj zj=100;Yx'9'){v+=zj*Qb Vf;zj/=10;}}Z v;}Xf wu(){un()C Wm+Vf X Vo'.'){IP++C f=0.1;Yx'9'){v+=Vf*f;f*=0.1;}}Z v;}Xk N;A ll L0,qQ;Q4<Y>Qv;Q4<ll>qR,x5,dk;Q4<Zj>SR;Q4<Yu>>xv,kh;A Yu>lo,hi;Xf jp,qB;Y2 Zj sr Wy?0u:J3;}J9 sv Wy?0.0:Q5)(J3&0x1FFFFu)*0.001;}J9 rv Wy?0.0:Q5)(J3 U4*0.001;}J9 wg(Y G){Z qB==0?0.0:log(E jp+G,1e-12));}Xf qw=Uy;J9 wh(Y G,Y qn,Y dG Q qB==0)Z 0.0;if(qn>Uy||jp+G+dG<Uy)Z wg(G+dG)-wg(G)C x=dG*qn;if(x>=0.05||x<=-0.05)Z wg(G+dG)-wg(G)W6 x*(Uy-x*(0.5-x*(Uy/3.0-x*0.25)));}J9 uq(Y z Wf zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t wv=(int32_t)(12102203.0f*(F)zc+1064986823.0f);F r;Zz&r,&wv,sizeof r)C v=z>-20.0?Q5)r:0.0;Z z>=0.0?Uy:v;}Wo zz;A ll ji;A ll jq(Qc&p){ll sz=0,c=ji;R a:p){c+=x5[a]*sz;sz+=qR[a];}Z c;}Xe yg(Qc&p,ll&Gi,ll&Ei){Gi=Ei=0;Yl=0;Vi<N Vl{Zj v=SR[Qt)Us*N+p[Va];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xe dm(Qc&p,Y&G,Y&qH){ll Gi,Ei;yg(p,Gi,Ei);G=(Qo;}Xf dn(Qc&p Wf G,qH;dm(p,G,qH)W6 wg(G)-Q5)jq(p)/Q5)qQ-0.002*qH;}Wo xh(Qc&p Q(S)p Y8!=N)W Yu>q4(N,-1)I Z5{if(Us<0||Us>=N||q4[Us]!=-1)W q4[Us]=k;}W7{if(q4[u]<Qg||q4[u]>Wi)W R U7)if(q4[u]>=q4[v])W}Yc}Zu rx{S o,p;X0 e,l;};A rx yh P;A Yu>ps;Xk ki=0;Q4<Zn>kj,kb;Vz ww Yz{Z(kj[Qt)a*ki+(b>>6)]>>(b&63))&1ULL;}Vz wx Yz{H Zn*da=&kb[Qt)a*ki],*ab=&kj[Qt)b*ki]I w=0;w<ki;++w)if(da[w]&ab[w])Yc W}Vz pw Yz{Z a!=b&&!ww(K6&&E lo[a]+1,lo[b])<=L hi[a]+1,hi[b])&&!wx(K6;}CW Xe jz(){Yu>kk(N,0)Ka R U7)kk[v]++;ps Um;Yu>st;W7 if(!kk[u])st.Z3 u);Vk!st.Xl U2=st.back();st.pop_back();ps.Z3 u)I U7)if(--kk[v]Jy)st.Z3 v)Qa qT=(N+63)/64;ki=qT;Zl<Zn>wy(Qt)N*qT,0),c6(Qt)N*qT,0)I La[i]I U7){wy[Qt)u*qT+v/64]|=Jh(v%64)I Ky)wy[Qt)u*qT+w]|=wy[Qt)v*qT+w];}}Y9 J v=ps[i]I u:kh[v]){c6[Qt)v*qT+u/64]|=Jh(u%64)I Ky)c6[Qt)v*qT+w]|=c6[Qt)u*qT+w];}}kj=c6;kb=wy;B yl=[&](H Zl<Zn>&bs,Kb){Yu>kc;R Ky){Zn x=bs[Qt)u*qT+w];Vk x J b=Vy(x);kc.Z3 w*64+b);x&=x-1;}}Z kc;}I round=0;round<4;round++){Yh jr=Zo R La[i];Yu>d=yl(wy,u)X d.Xl)M Yu>hs;R v:d)hs.Z3 U6);sort(hs.Zy,hs.Qd)U qm=Wi V0 k=0;k<hs Y8 Vl qm=L qm,hs[k]-(S)(Vi)Jx qm<Wi){Wi=qm;jr=Jz}}Y9 J v=ps[i];Yu>a=yl(c6,v)X a.Xl)M Yu>ls;R u:a)ls.Z3 Qg);sort(ls.rbegin(),ls.rend())U qm=Wd V0 k=0;k<ls Y8 Vl qm=E qm,ls[k]+(S)(Vi)Jx qm>Wd){Wd=qm;jr=Jz}Xc!jr)Yw}}Wo fg(H Zl<Jg>&kl,S q0,Yu>*kc=nullptr){Yu>kk(N,0)Ka if(!kl[u])R U7)kk[v]++;Zl<Yu>>ur(N+1);priority_queue<H1>,Zl<H1>>,greater<H1>>>py;B ym=Xb v,Ji Q Wd<=k)py.push({U6,v});Yv ur[Wd].Z3 v);}Ka if(!kl[u]&&kk[u]Jy)ym(u,q0)I k=q0;k<N Vl{R v:ur[k])py.push({U6,v});ur[k]Um X py.Xl)W B[h,v]=py.Q3();py.pop(Jx h<k)W if(kc)kc->Z3 v)I w:xv[v])if(--kk[w]Jy)ym(w,Vi);}Yc}V4<class wz,class dq>A Yu>vt(wz km,dq ds){Yu>kn(N),bd(N),w0;Zl<Jg>kl(N)I Vc++v){kn[v]=kh[v]Y8;++bd[U6];}Wj<N;++k J ql=0,w1=k Zg;w1<N;++w1){ql+=bd[w1]X ql>=w1-Vi)Yw}S qm=-1,zq=k?w0.back():-1;Y zm=Ym I Vc++v Q kl[v]||kn[v]||Wd>k||U6>w1||U6<k Uk x=km(zq,v)X x>zm){qm=v;zm=x;}Xc qm<0)Z{};w0.Z3 qm);kl[qm]=1;--bd[hi[qm]]I v:xv[qm])--kn[v];ds(qm);}Z w0;}A
Yu>ko(H function<Y(S,S)>&km){Z vt(km,[](S){});}A Yu>vu(Qc&fh){Yu>pz(N)I Z5 pz[fh[k]]=k;Z ko(Xb,Ks-Q5)pz[v];});}Xf vv=Uy;J9 s1 Yz{Z sv(K6-0.002*vv*rv(K6;}Xf us(Ks qR[v]Jy?1e18:Q5)x5[v]/Q5)qR[v];}HX A Zj qd Kc;Yn)Xk fi P Xh;Kd yo;Zu ry{S v;ry(ll x=0):v(S(x)){}operator ll()Q6 v;}Hs qc{Yu>p,q4;ry PO[Ke,PP[Ke;Zj zu Xh={}U lw Xh={};ll za=0,Gi=0,Ei=Wv G=0,qH=0,qn=Uy;Zx kq(){G=(Qo;qn=(jp+G>=Uy)?(Uy/(jp+G)):2.0 Wg x9(Qc&rz){p=rz;q4.Xt N,0);We;za=jq(p);yg(p,Gi,Ei);kq()Wg ze(W1 c){Ub<=c Vl{q4[Us]=k;PO[Va=PO[k]+qR[Us];PP[Va=PP[k]+x5[Us];}Yl=E a-1,0);k<=c Vl ut(k)Wg ut(Ji U2=Us U v=Vi<N?p[Va:N;zu[u]=v<N?Kh:0;lw[u]=X0(fi[X4)Jj qE()Q6 wg(G)-Q5)za*qw-0.002*qH Qa at(Ji)Q6(k<0||k>=N)?-1:Us;}Hs qt{S xd=0,Kz,pl=0,pn=0,j=0;ll dC=0;};Y2 Zj uu Yz{Z a<0||b<0?0u:qd[a][b]Q1 z2(Yb,Qz J Yy=X1;S pa=Xp(a-1),x1=V[a],xb=V[b-1],y1=V[b],yc=Ht],nc=Xp(c+1);Zj o1=uu(pa,x1),o2=uu(xb,y1),o3=uu(yc,nc),n1=uu(pa,y1),n2=uu(yc,x1),n3=uu(xb,nc);Wz)+(n2&qP)+(n3&qP))-Hh&qP)Jf Qp);ll OA=Wt,PA=Wu,OB=Yi[c+1]W0[b],PB=Yo[c+1]W8[b];V6=OB*PA-OA*PB;}Vz qk(J5=c-b+1;if(dw<=dx){Ub<b Vl R y:xv[Xm]J q=Yp[y]X q>=b&&q<=c)W}}Yv{Yl=b;k<=c Vl R x:kh[Xm]J q=Yp[x]X q>=a&&q<b)W}}Yc}Vz vf(J5=c-b+1;Ub<b Vl Jk+dx>hi[Xm])W Yl=b;k<=c Vl Jk-dw<lo[Xm])W Z qk(Xv Q1 uv(Ya J*p=V.Ve+O,x=Vv-O,y=Ul-Vv,t P X x<y){Zz t,p,Y1*x)W9(p,p+x,Y1*y);Zz p+y,t,Y1*x)Wc{Zz t,p+x,Y1*y)W9(p+y,p,Y1*x);Zz p,t,Y1*y);}Hc Q1 wi(Yb,Qz Ql;S Wn],a=Xp(p1-1),b=V[p1+1],c=V[p2-1],d=Xp(p2+1);Zj o1=uu(a,x),o2=uu(x,b),o3=uu(c,y),o4=uu(y,d),n1=uu(a,y),n2=uu(y,b),n3=uu(c,x),n4=uu(x,d);Wz)+(n2&qP)+(n3&qP)+(n4&qP))-Hh&qP)+(o4&qP)Jf Xi+(n4 Qp+(o4 Xi);ll OM=Yi[p2]W0[p1+1],PM=Yo[p2]W8[p1+1];V6=(qR[y]-qR[x])*PM+qR[y]*x5[x]+OM*x5[x]-qR[x]*x5[y]-OM*x5[y];}Vz xw(Z9 Ql,Wn]I z:xv[x]J q=Yp[z]X q>p1&&q<=p2)W}R z:kh[y]J q=Yp[z]X q>=p1&&q<p2)W}Yc}Vz vw(Z9 Ql,Wn]X hi[x]<p2||lo[y]>p1)W Z xw(Xv Q1 wj(Ya){Uh(V[O],V[X1]);Hc;}Y2 S p3(RNG&zi Q N<=1)Z 1;Zn r=Vu;Zj r3=Qb(r V3,r4=Qb r;S lim=(r4<3435973837u)?L Uf,12):(Uf)W6 1+Q8)r3*Qb lim)V3;}Q4<Yu>>q7;A Yu>vx,jd;Xf vy P,ve P,qo Kc,je,uw,kr;Xk q3;Xf bg Kc,c7;A ll dy Kc;Xk dz P,w2 P;Xe ux(){W7{S l=0,n=0;ll a P;Ww)if(u!=v Q ww(Qh||U6<=Qg)++l;X7!ww(v,u)&&Wd<Wi)a K7=qR[v]*x5[u]-qR[u]*x5[v];}sort(a,a+n);ll*p=dy[u];p[l]=0;Wj<n;++k)p[l+Va=p[l+k]+a[k]U x=dz[u]=E l,Qg),y=w2[u]=L l+n,Wi);ll z5=*min_element(p+x,p+y+1)I k=x;k<=y Vl Us-=z5;}W7 Ww J l=E dz[u],dz[v]-1),r=L w2[u],w2[v]-1)X l>r){bg[X4=1e5;M}B f=Xb k){Z dy[u][k]+dy[v][Va;};Vk l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yv r=m;}bg[X4=qw*f(l);}}Xe jj(Y t){je=.72;uw=.55;kr=.48;q3=4;R u=0;u<N;++u)R Vc++v)qo[X4=pw(Qh?sv(Qh*t-Hn*rv(Qh-c7*bg[X4:-1e9;H4<q3;Hd,V5=qm;R Z0++j Wf q=z6%2?qo[j]Lg[j]X q>qm)V5=qm,qm=q;X7 q>V5)V5=q T qm<-10)qm=0;if(V5<-10)V5=qm;Y&x=z6%2?ve[i]:vy[i];x=.55*x+.45*(uw*V5+(1-uw)*qm);}}}Xe js(Yb){H4<2;Hd;R Z0++j Q Yp[z6%2?i:j]==1+Yp[z6%2?j:i]Uk q=z6%2?qo[j]Lg[j];qm=E q,qm)T qm<-10 Uk&x=z6%2?ve[i]:vy[i];x=(x+qm)*.5;}}}Xe z3(){q7.Xt N,{}Vs++a Ki&ja=q7[a]I b=0;b<N;++b)if(pw(K6)ja.Z3 b)U ql=L 24,S(ja Y8));partial_sort(ja.Zy,ja.Zy+ql,ja.Qd,Xb x,S y){Z qo[a][x]-je*ve[x]>qo[a][y]-je*ve[y];});ja.Xd(ql);}vx.Xt(Zm)N*24,0);jd.Xt N,0 Vs++a){jd[a]=(S)q7[a]Y8;Ho(q7[a].Zy,q7[a].Qd,vx.Zy+Qt)a*24);}}Zu p4{S qp P[16];D Jg c8 P[16][16],x6 P[16];Zx vi(){Y9)Jp<ql;j J0 n=0;Wj<ql Vl if(qp[i][k]>=0&&qp[i][k]!=qp[Vp)c8[Vp K7=k;x6[Vp=n;}}S p5(S i,S j,D p6 J n=x6[Vp;Z n?c8[Vp[(p6*n)>>8]:j Qa ql=0,qj=Wv kd[16]{
};Zx d3(Yb,Y ks Q ql==16 J bh=0,d4=-1,w3=Jl r5[16]{}Uc<Uf;++k Ki ja=qp[Xm]Ku<16;j++)r5[j]+=ja[j]==V[Va;}Z6<16;i++Q r5[i]>d4)d4=r5[i],bh=i;if(kd[i]<kd[w3])w3=i;}qj=d4*10>=N*9?bh:w3;if(ks<kd[qj])Z;}kd[qj]=ks;U8)qp[Vg]][qj]=Xp(i+1);qj=(qj+1)&15;ql=L ql+1,16);vi();}};A p4 qg;Xk zb P,zf P;Xk p7 P,xx P,na;Xk c9,vz;Xf ga,yp;Xe j2(V7&zi Q N<4)Z;Xf ev P,w4 P;Z6+1<N;++i J a=Vg],b=Vg+1];ev[i]=sv(K6 Vw(K6 U w5 Yr j=0;j<Xq;j++)w5+=qg.qp[a][j]==b;p7[a]=w5;ev[i]+=ga*(Ui+40*X3)*w5/16.;w4[i]=ev[i];}na=0;p7[V.back()]Yr Zp if(p7[j]<c9)xx[na++]=j;S gb=((Uf)*58)/100;X2(w4,w4+gb,w4+(Uf))C thr=w4[gb]U q0=0;U8 Q i+1==N||ev[i]<thr||i-q0+1>=16||!Vn(16)){Yl=q0;k<=i;++k){zb[Xm]=i-Vi;zf[Xm]=k-q0+1;}q0=i+1;}}}Xk v0 P,xe=0;Xf yq P;Xe kt(Yb){A pair<Y,S>xa P;S n=0;Yl=0;Vi<N;++k J a=Xm,b=V[Va C v=sv(K6 Vw(K6;xa K7={v-E v,yq[a])-kr*ve[b],a};}xe=E 1,L n,N/10));X2(xa,xa+xe-1,xa+n);Z6<xe;++i)v0[i]=xa[i].V5;}Wo jt(V7&zi,Qz,D qe=0){Zn r0=Vu;Zj b0=Qb(r0 V3,b1=Qb r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Q8)b1*Qb N)V3,y;{Yf xb=Yp[v0[((b1 Wb)*Qb xe)Wb]],s2=-(S)((xe!=0)&((b1&0xFFFFu)<16384u));x=(xb&s2)|(x&~s2);}Yf px=V[x];H Zj cs=L qe?qe:24u,Qb jd[px]);Zn r1=Vu U v1=0;if(qe Hy&&(r1 V3<1073741824u J v=qg.qp[px][Vn(Xq)U9 y=X6;}X7!cs||Qb(r1 V3<687194767u)y=Q8)Qb r1*Qb N)V3;Yv{Zj k1=1u+Qb(((Zn)Qb r1*cs)V3 U yr=vx[Qt)px*24+Vn((S)k1)];y=Yp[yr&0xFFFF];v1=yr Wb T Jt)W Zn r2=Vu U r6=(qe||Qb(r2 V3<2576980378u)?L 6,N):N;S j3=1+Q8)Qb r2*Qb r6)V3 Hu lt=x<y;Yh sd=(r2&1ULL)!=0;if(v1&&((r2>>40)&3ULL))sd=(v1==2)X qe&&((r2>>42)&7ULL)<3ULL J r7=sd?zb[V[y]]:zf[px];j3=r7 Qa a1=sd?x+1:E 0,x-j3+1),b1p=sd?y:x+1,c1=sd?L Uf,y+j3-1):y-1;S b2=sd?L x,y+j3):E y+1,x-j3+1);V2=0;O=lt?a1:y;Vv=lt?b1p:b2;X1=lt?c1:x;z2(Xv;Yc}if(N>=3&&b1<1073741824u J p1=Vn(N),d=1+p3(zi),p2=p1+d;if(p2>=N)W V2=1;O=p1;X1=p2;Vv=-1;wi(Xv;Yc}Zj rl=Qb(Vu V3 U jc=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jc=4+Vn(5)U d=p3(zi),i=Vn(N)Hu fw=(Vu&1ULL)!=0;V2=0;O=fw?i:i-d;Vv=fw?i+jc:i;X1=fw?i+jc+d-1:i+jc-1;if(O<0||Vv<=O||X1<Vv||X1>=N)W z2(Xv;Yc}Vz r8(V7&zi,Qz,S j7,S p8){Zn r=Vu U x=Vn(N),y X(r&7)<2&&xe)x=Yp[v0[Vn(xe)]]U u=V[x]X(r&24)&&K8)y=Yp[vx[24*u+Vn(1+Vn(L 12,K8)))]Xr];X7(r&Kf Hy J v=X5[Vn(Xq)U9 y=X6 Wc y=Vn(N)X Jt)Wp a=L x+1,y),c=E x+1,y)U p=1+Vn(j7),q=1+Vn(j7)X(r&192)Jy)p=zb[V[y]],q=zf[u]X((r>>12)&15)<(D)p8)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wc b=a+p,d=c+q;if(a<0||b>=c||d>N)K0=d-1;m.j=c;B bi=Vq J x=Xp(i-1),y=Xp(j-1),v=Xp(i),w=Xp(j)Lh(y,w),t=sr(x,w),z=Li);};bi(a,c);bi(b,d);V6=(Yi[d]W0[b])*(Yo[c]W8[a])-(Yo[d]W8[b])*(Yi[c]W0[a]);Yc}Vz p9(Z9 Qn;Ub<b Vl R v:xv[Xm])if(X6>=b&&X6<d)W Yl=c;k<d Vl R v:kh[Xm])if(X6>=b&&X6<c)W Yc}Vz w6(Z9 Qn;Ub<b Vl Jk+d-b>hi[Xm])W Yl=c;k<d Vl Jk+a-c<lo[Xm])Wp xs=d-c-(b-a)X xs)Yl=b;k<c Vl Jk+xs<lo[Xm]||k+xs>hi[Xm])W Z p9(Xv;}Xe wk(Ya Qn;S ua P;B p=V.Ve;Ho(p+a,p+b,ua);Ho(p+c,p+d,Kw)W9(p+a+(d-c),p+b,(c-b)*Y1);Ho(ua,Kw,p+d-(b-a));Ho(Kw,Kw+(d-c),p+a);s.ze(a,d-1);}Vz xl(Z9){Z V2==2?w6(Xv:V2==0?vf(Xv:vw(Xv Q1 xf(Ya Q V2==2)wk(Xv;X7 V2==0)uv(Xv;Yv wj(Xv;Uq);}J9 xm(Z9,S w7,Y qf=Uy Q w7==0)Z-Q5)V6*qw;Xy v=wh(s.G,X3,Q5)m.pl*0.001)-qf*Q5)V6*qw-Q5)Q0*2e-6;Z(Uu+V6>qQ&&V6>0)?Ym:v;}Xf uy(V7&zi,S w7 Wf fj=Jl d5 Yr it=0;it<4000&&d5<600;it++){Jb,m,w7)X d<0&&isfinite(d)){fj+=-d;d5++;}}Z d5?(fj/d5)/0.9:1e-6;}A qc jk;Xf ku=Ym;Xe qu(Yb Q Uu>qQ)Z;Y f=s.qE(Jx f>ku){ku=f;jk=s;}}Xe ub(Z4,RNG&zi,Y qy){qc kv=s;Y T0=
uy(s,zi,0),qO=T0,zn=Uy/qO,q0=Yk Zg long it=0;Uu>qQ;it++Q(it&255)Jy Wf t=Yk Jc/E 1e-9,qy-q0);qO=T0*pow(1e-4,q1);zn=Uy/qO;}Jb,m,0)X d<0&&zi.uni()>=uq(d*zn))J4 X Uu<kv.za)kv=s;}s=std::move(kv);}Zu qb{V8 qr=1000000;Yh zv=Zo S qz=0,q2 P={},qN[Ke,zk P;Yn)X0 w8[528]{},w9[528]{},qo[528]{},d6[32],d7[32];Zx d8(W1 e){R g=a>>4;g<=(e-1)>>4;g++)d6[g]=d9(*Uz(w8+16*g)),d7[g]=d9(*Uz(w9+16*g))Wg nb(Yb){Wj<N;++k J&w=zk[Xm];w=Xw w+(qN[k]?2:-1),4,20);}x9(s)Uc<N;++k)q2[Va=q2[k]+qN[k];qz=q2[N];}Xk qv(S v,Ji){Z E{0,Wd-k,k-U6})Wg ke(Yb,Ji J v=Xm;w8[k]=Wd-k;w9[k]=k-U6;qo[k]=zk[v];qN[k]=qo[k]*qv(v,k)Wg x9(Yb){Wj<N;++k)ke(s,k)I k=N;k<528 Vl w8[k]=w9[k]=-9999;R g=0;g<32;g++)d6[g]=d7[g]=-9999;d8(0,N)Qa zg(H Qz)Q6 qz?q2[Ul]-q2[O]:0 Qa fk(W1 e,S sh)H{S z=0;Ub<e Vl{Yf d=E{0,w8[k]-sh,w9[k]+sh}Jx d>8)Z qr;z+=d*qo[k];}Z z Qa v2(W1 b,S e)H{A H VH id=Qr,7,8,9,10,11,12,13,14,15};D wl[2][2]={}I r=He=r?a-b:e-b,z7=r?b:a,to=r?e:b,g0=z7>>4,g1=(to-1)>>4,i0=(z7+15)>>4,i1=to>>4;R h=g0>>4;h<=g1>>4;h++){VH x=(Uz d6)[h]-sh,y=(Uz d7)[h]+sh;x=x>y?x:y;H VH q=id+X8(h*16)X!nd((x>8)&(q>=i0)&(q<i1)))Z qr;wl[r][h]=r9((x>0)&(q>=g0)&(q<=g1));}Xc!(wl[0][0]|wl[0][1]|wl[1][0]|wl[1][1]))Z 0;VH fj{},s3{}I r=He=r?a-b:e-b,z7=r?b:a,to=r?e:b;R h=0;h<2;h++)for(D f=wl[r][h];f;f&=f-1,H8 g=h*16+(Vh(f)>>1);H VH k=id+X8(g*16);VH u=(Uz w8)[g]-sh,v=(Uz w9)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=z7)&(k<to)?u:(VH){};s3|=u>8;fj+=u*(Uz qo)[g];}Xc!nd(s3))Z qr;VI t=((VI)fj<<16 Wb)+((VI)fj Wb)W6 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}V4<class ne>S xq(Z9,S kw,ne)H{if(zv)Z 0;H Yd=X1,j=m.j,d=c+1;S z;if(V2==2){z=0;Yf t[3][3]={{a,b,d-b},{j,d,a-j},{b,j,d-j-b+a}}Zg B&q:t){Yf x=fk(q[0],q[1],q[2]Jx x==qr)Z x;z+=x;}Z z-kw T V2 J Vb[c],u=qv(x,c),v=qv(y,a)X E Qh>8)Z qr;Z qo[a]*u+qo[c]*v-qN[a]-qN[c]T w9[a]+c-b+1>8||w8[b]+b-a>8)Z qr;z=v2(a,b,d)W6 z==qr?z:z-kw Wg jl(Z9,S q6 Q zv)Z;Yf bj=qz;qz+=q6;Yf a=O,c=X1;if(V2==1){ke(s,a);ke(s,c)Wc Ub<=c;++k)ke(s,k);d8(a,c+1)X qz){Yl=bj?a:0;k<=(bj?c:Uf);++k)q2[Va=q2[k]+qN[k]X bj&&q6)Yl=c+2;k<=N Vl q2[k]+=q6;}}};Xf gc;A Xy uc=0.253,gf=1.29,uz=1.16;A Xy hc=2.4;Xe mc(Yb,Kb J i=Ws,ql=Wv r=1./(W4)C xa[24],zj=0.002+100.0*X3;S*ja=vx.Ve+24*u;R v:q7[u]J j=X6,p=Xp(j-1)C ut=sv(Qh Vw(Qh,hd=sv(p,v)Vw(p,v)U dv=V9(v,i+(i<j)),du=V9(u,j-(i<j));ll re,rg;if(i<j){ll om=Yi[j]W0[i+1],pm=Yo[j]W8[i+1];re=qR[v]*pm-x5[v]*om;rg=om*x5[u]-pm*qR[u]Wc{ll om1=Yi[i+1]W0[j+1],pm1=Yo[i+1]W8[j+1],om2=Yi[i]W0[j],pm2=Yo[i]W8[j];re=om1*x5[v]-pm1*qR[v];rg=qR[u]*pm2-x5[u]*om2 Jj gg=zj*L 0.5,0.06*dv)+Xw 0.65*Y(re)H9)C gh=zj*L 0.5,0.06*du)+Xw 0.65*Y(rg)H9)U yr=((gg<=gh?2:1)<<16)|v;Y ys=p<0?0:hd-vy[p]C zm=ut-gc*bg[X4-kr*ys-(1-kr)*ve[v]*je-L gg,gh)-zj*(0.25*abs(i-j)/N)X p>=0)zm-=yp*zj*(p7[p]/16.0)X v==q7[u].front())zm+=.35*zj;Y z=ut*r,s4=z-(ve[v]+vy[u])*r,di=abs(i+1-j),he=r*bg[X4 C pu=rg*(r*qw),pv=re*(r*qw)C kx=Xw L pu+.1*du,pv+.1*dv),-1.,3.)C xu=.29*L 8.,.2*L du,dv))-.74*Jm.2*du)-.54*Jm.2*dv)C xy=1.9*z+3.02*s4-1.16*E 0.,s4)-1.18*ys*r-1.37*Jm he);xy+=xu-.4*L 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q7[u].front());xy-=gf*(p>=0?p7[p]/16.:0.);xy-=uz*(.39*Xw pu,-1.,3.)+.25*Xw pv,-1.,3.)-.24*Xw L pu,pv),-1.,2.)+.71*kx+.51*Xw kx,0.,2.));zm=(1.-uc)*zm*(r*4.9)+uc*xy-hc*(i+1==j)U k=ql++;Vk k&&xa[k-1]<zm){xa[k]=xa[k-1];ja[k]=ja[k-1];--k;}xa[k]=zm;ja[k]=yr;}}Xf ju(Yb Wf fj=0.0;R Vc++v)fj+=abs(Y(qR[v])*Yo[N]-Y(x5[v])*Yi[N])*qw;Z Xw 0.003*N/(fj+0.1),0.45,4.0);}Xk ky P[32],md[25][32];Xe me
(Kb,D sh J cs=L sh,(D)K8);Z6<32;++i J h=md[cs][i];ky[u][i]=cs?vx[u*24+h]:u;}}Xe mf(D sh){Z6<=N;Xx qd[i][N]=qd[N][i]=0;Yl=1;k<=24;++k Wf gi=0,g=Jl j Yr i=1;i<=k;++i)g+=Uy/i;Z6<k;++i){gi+=g/k;g-=Uy/(i+1);Vk j<32&&(j+.5)<32*gi)md[k][j++]=i;}}R u=0;u<N;++u){me(u,sh)I Vc++v)Kh=(Jd);}}Xk mg=2,hf=6,mh=3;Vz gj(V7&zi,Qz){Zn r=Vu U u=U5 Zn(Zj(r))*N)V3 X S(r>>K1(r Wb Xr)*na)Wb];X7(r&3)Jy&&xe)u=v0[((r Wb Xr)*xe)Wb]U id=0,x=Ws,e=ky[u][(r>>35)&31]U v=e Xr;if(U5 r>>47)&7)<mg Hy){id=((r>>56)*Xq)>>8;v=X5[id]X v<0||Xp(x+1)==v){id=qg.p5(u,id,(r>>4)&255);v=X5[id U9}e=v Qa y=X6 X Jt)W Yh xn=x<y;Yh q9=((e Wb)&&((r>>40)&3))?Yh(e U4:Yh(r>>42&1)U j3=1+U5(r>>50 Xr)*hf)>>14)X U5 r>>43)&7)<mh)j3=q9?zb[v]:zf[u];{if(q9?(x+S(xn)<Wd-8||x+S(xn)>U6+8):(y-S(xn)<Qg-8||y-S(xn)>Wi+8))W Xc!(e Wb)&&mg>S(r>>47&7)Hy J bk=id;j3=1;if(q9){Vk y+j3<N&&qg.qp[V[y+j3-1]][bk]==V[y+j3])++j3 Wc{Vk x>=j3&&qg.qp[V[x-j3]][bk]==V[x+1-j3])++j3;}}S z=q9?y+j3:x+1-j3;S a=O=xn?L x+1,E 0,z)):y;S b=Vv=xn?(q9?y:x+1):L x,E y+1,z))U c=xn?E y,L N,z)):x+1;X1=c-1;S i=a?V[a-Kn,j=V[b-1],k=Ht-1],qS=V[a],qN=V[b],qM=c==N?N:Ht];Zj g=qd[i][qN]+qd[j][qM]+qd[k][qS],h=Vj[i]+Vj[j]+Vj[k];m.pl=S(g&Yt-S(h&Yt;Q0=S(g Xi-S(h Xi;V6=(Yi[c]W0[b])*(Wu)-(Yo[c]W8[b])*(Wt);Yc}Xk kf P[6],xc P,fk;Xf gk,x7;A X0 jf Kc;Y2 S kz(Yb,W1 c U2=V[a-1],v=Ht-1],Vb[c]W6 jf[u][y]+jf[v][x]-jf[u][x]-jf[v][y];}Xe ud(Yb,Kb J a=Ws+1,n=0,k[6]X a<N)R z=0;z<K8;z J0 b=Yp[vx[24*u+z]Xr]U d=abs(b-a)X!b||d<2 Wh v=V[b-1],Vb[b]U qS=V9(x,b)+V9(y,a)U qQ=V9(u,b-1)+V9(v,a-1)U g=kz(s,K6-S(gk*28000*Q5(d)/N+.16*L 9,L qS,qQ)))Jx n>=6&&g<=k[5]Wh t=L n,5);Vk t&&k[t-1]<g)k[t]=k[t-1],kf[u][t]=kf[u][t-1],--t;k[t]=g;kf[u][t]=y;n=L 6,n+1);}xc[u]=n;}Vz gl(V7&r,Qz,S j7,S p8 U2=Xg(N),x=Ws+1 X!xc[u]||x>=N)Wp y=Yp[kf[u][Xg(1+Xg(xc[u]))]]X x>y)Uh(x,y)X!x||x+1>=y)Wp Kz,d=Wv qm=-1e99;Jp<fk;j++){Zn w=Kj U i=1+U5(w V3*j7)V3 U k=(w&15)<(D)p8?i:1+U5(w>>8 Xr)*j7)Wb)U qS=x-(w&16?i:0),qM=y-(w&16?k:0),qQ=qS+i,qN=qM+k X!qS||qS<0||qQ>=qM||qN>=N Wh f=w&16?kz(s,qS,qM):kz(s,qQ,qN);ll za=(Yi[qN]W0[qQ])*(Yo[qM]W8[qS])-(Yo[qN]W8[qQ])*(Yi[qM]W0[qS])C q=f-za*x7;if(q>qm)qm=q,a=qS,b=qQ,c=qM,d=qN,V6=za T!a)K0=d-1;m.j=c;B jb=Vq J x=K9,y=V[j-1],v=Vg],w=V[j]Lh(y,w),t=sr(x,w),z=Li);};jb(a,c);jb(b,d);Yc}Xf k2[4096];Xk mi,mj;Vz fan(V7&r,Qz,Xu gm,Y&zo){Zn a=Kj,b=Kj U u=U5 Zn(Zj(a))*N)V3 X S(a>>K1(a Wb Xr)*na)Wb];X7!(a&3)&&xe)u=v0[((a Wb Xr)*xe)Wb]U i=Ws+1,e=ky[u][a>>35&31],v=e Xr;if(S(a>>46&7)<mg Hy){v=X5[(a>>56)*Xq>>8 U9 e=v Qa j=X6 X i==j||i-1==j)W Yh q9=e Wb&&(a>>40&3)?Yh(e U4:Yh(a>>42&1)X q9?V9(v,i-(i>j))>8:V9(u,j-(i<=j))>8)Wp x=i==N?N:Vg],y=!j?N:V[j-1];ll q=Yi[j]W0[i],p=Yo[j]W8[i]C qJ=qw*qf*p,qI=qw*qf*q;S j3=S(a>>43&7)<mh?(q9?zb[v]:zf[u]):1+U5(a>>50)*mj)>>14)U mn=i<j?(q9?j+1:0):j+1,mx=i<j?(q9?N:i-1):i-1;if(mn>mx)Wp k=q9?L mx,j+j3):E mn,i-j3);Zj l=Kh,h=Vj[u]+Vj[y];Xy zj=X3*Ui;Y th=1/zn,qm=Jl ml=-1;Hq=0;t<mi;t J0 w=k+(q9?t:-t)X w>mx||w<mn)w=q9?mn+t-1:mx-t+1;if(w<mn||w>mx)Yw S o=w?V[w-Kn,d=w<N?V[w]:N;Zj ge=l+qd[y][d]+qd[o][x],kw=h+Vj[o]U dg=S(ge&Yt-S(kw&Yt,dr=S(ge Xi-S(kw Xi C z8=k2[b&4095]*th;Y z=gm+dg*zj-dr*2e-6-(Yi[w]W0 W2*qJ+(Yo[w]W8 W2*qI+z8;if(z>qm){qm=z;zo=z8;ml=w;m.pl=dg;Q0=dr;Yw}b>>=12 T ml<0)W k=ml;O=L{i,j,k});X1=E{i,j,k})-1;Vv=i+j+k-O-X1-1;V6=(Yi[k]W0 W2*p-(Yo[k]W8 W2*q;Yc}Xk ue,v3;Wo hg(Ya,qb&w,Y z8,Kt,RNG&r J Yy=Ul;Yh zt=b-a<c-b;if(L b-a,c-b)>4||c-a<3)W Zn wm[8]={}Hp&ja=zt?kb:kj;B jb=Xb v Ki*p=&ja[ki*v]I z=0;z<ki;z++
)wm[z]|=p[z];}U l=zt?b:a,h=zt?c:b;Yl=zt?a:b;k<(zt?b:c)Vl jb(Xm)U p P,t P,n=0,f=0;Yh mm=v3&&Xg(16)<v3;S j4=-1;R d=0;d<h-l;d J0 k=zt?l+d:h-d-1,x=Xm;Yh mo=wm[x>>6]>>(x&63)&1 X!mo&&mm&&k==j4){mo=Jz jb(x)T mo Q n>=ue)W t K7=x;if(mm&&((zt?zb[x]:zf[x])>1))j4=k+(zt?1:-1)Wc p[a+f++]=x T!n||!f)W if(zt){Ho(V.Zy+a,V.Zy+b,p+a+f);Ho(t,t+n,p+c-n)Wc{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Ho(V.Zy+b,V.Zy+c,p+a+n)Qa dg=0,de=0,xq=-J2,u=Xp(a-1),v=u;ll po=Yi[a],dc Yr i=a;i<=c;i J0 x=i==c?Xp(c):p[i],y=Xp(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xo-S(k&Xo;de+=S(j U4-S(k U4;u=x;v=y;if(i==c)Yw S d=V9(x,i)X d>8)W xq+=d*w.zk[x];dc+=(po-Yi[Yp[x]])*x5[x];po+=qR[x]T Uu+dc>qQ||dg*Ug-de*2e-6-qf*dc*qw+z8<=qa*xq)W Ho(p+a,p+c,V.Zy+a);s.ze(a,c-1);Uu+=dc;s.Gi+=dg;s.Ei+=de;s.kq();w.jl(s,m,xq);Yc}Xf yt[65536],bl,vj;Xk gn,bn;Wo mp(V7&r,Qz,Xu qa,Y&zo J a=(xe&&Xg(4)Jy)?(Yp[Qu]+1)%N:Xg(N)U jc=L N-a,Xg(16)<bn?zb[V[a]]:1+Xg(gn))U b=a+jc,Vb[b-1],fb=0,fc=N-jc;R i=a;i<b;i++U2=Vg];fb=E fb,Qg-i+a);fc=L fc,Wi-i+a)I v:kh[u])if(X6<a)fb=E fb,X6+1)I U7)if(X6>=b)fc=L fc,X6-jc)T fb>fc)Wp l=Xp(a-1),h=Xp(b)Hp zm=Vq){Zj z=uu(Ha W6 S(z&Yt*X3*Ui-S(z Xi*2.e-6;}C je=qf*qw*(Wu),bo=qf*qw*(Wt)C c0=zm(l,x)+zm(y,h)-zm(l,h)-je*Yi[a]+bo*Yo[a];D hh=Kj Xr;Y qO=bl/zn,ss=Jl q4=-1;Y qm=c0+qO*vj*yt[Kj Xr]-L 2.e-3,qa*8)I k=fb;k<=fc+jc;k++Q(k>=a&&k<=b)||(k<a?k:k-jc)<fb||(k<a?k:k-jc)>fc Wh i=Xp(k-1),j=Xp(k)C z=zm(i,x)+zm(y,j)-zm(Ha-je*Yi[k]+bo*Yo[k]C nx=yt[(hh+k)Xr]*qO;if(z+nx>qm)qm=z+nx,q4=k,ss=nx T q4<0)W O=L a,q4);X1=E b,q4)-1;Vv=q4<a?a:b;z2(Xv;zo=E 0.,ss);Yc}Xk nf,u0 P[12],nr P;Xe zr(){Ww J n=Wv pz[12]Ka{if(qo[X4<-1e6 Uk x=qo[X4-je*vy[u]U t=L 11,n)X n==12&&x<=pz[11])M Vk t&&x>pz[t-1])pz[t]=pz[t-1],u0[v][t]=u0[v][t-1],t--;pz[t]=x;u0[v][t]=u;n=L 12,n+1);}nr[v]=n;}}Xk v4;Xf jm,zl,k3;Xf yu,mr,ms,z9;A array<ll,3>mt[24];Xk q8;Xk ng,k4;Xf yv;A Vm fl Kc;Xk bp,mv;V4<class qO,class qC>AL Y2 Zx s5(qO*qS,S x,S y,S W5,S V5){qO t[528];Yf n=x+y,qT=32/sizeof(qO)Hp zo=[](qO*to,H qO*z7,S n,qO jb)AL{S i=0;qC v Zg;i+qT<=n;i+=qT){Zz&v,z7+i,Kf;v+=jb;Zz to+i,&v,32)T i<n Q n>=qT){Zz&v,z7+n-qT,Kf;v+=jb;Zz to+n-qT,&v,32)Wc for(;i<n;Xx to[i]=z7[i]+jb;}};zo(t,qS,n,0);zo(qS,t+x,y,W5);zo(qS+y,t,x,V5)Q1 uf(H6 Qz,S q6 Q w.zv){xf(Xv;Z;}Yf a=O,x=Vv-a,y=Ul-Vv,n=x+y,e=a+n,q=L x,y)U*p=V.Ve X q<=4){A Wq id=Qr,7};A H VS is=Qr,7}Hu up=x<=y;Yf l=n-q,z7=up?q:-q,W5=up?0:q,cy=a+(up?l:0),hj=up?a:Vv;Yf dO=up?S(Yi[a]W0[Vv]):S(Yi[e]W0[Vv]),dP=up?S(Yo[a]W8[Vv]):S(Yo[e]W8[Vv])U wn[4]Uc<q Vl wn[k]=p[hj+k]U*H TO=(S*)Yi+1,*H TP=(S*)Yo+1;B xs=Xb o)AL{Yf k=a+W5+o;Wq in=id<l-o;H VS is2=is<X8(l-o)Hp ni=Xb*qS,S jb)AL{VI v,w;Zz&v,qS+k+z7,Kf;Zz&w,qS+k,Kf;v=in?v+jb:w;Zz qS+k,&v,Kf;}Hp nj=[&](X0*qS,S jb)AL{VS v,w;Zz&v,qS+k+z7,16);Zz&w,qS+k,16);v=is2?v+X8(jb):w;Zz qS+k,&v,16)W6 v;};ni(p,0);ni(TO,dO);ni(TP,dP);nj(w.w8,z7);nj(w.w9,-z7);nj(w.qo,0);}X up)R o=0;o<l;o+=8)xs(o);Yv R o=(l-1)&~7;o>=0;o-=8)xs(o)U uo=TO[cy-1],up2=TP[cy-1]Uc<q Vl{Yf v=wn[k],z=cy+k;H B&f=yh[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.w8[z]=f.e-z;w.w9[z]=z-f.l;w.qo[z]=w.zk[v];}Ub<e Vl Yp[Us]=k Wc{S*z=p+a,t P X x<y){Zz t,z,Y1*x)W9(z,z+x,Y1*y);Zz z+y,t,Y1*x)Wc{Zz t,z+x,Y1*y)W9(z+y,z,Y1*x);Zz z,t,Y1*y);}ll o=Yi[a],r=Yo[a]I k=a;k<e;k J0 v=Us;B&z=yh[v];X6=k;Yi[Va=o+=z.o;Yo[Va=r+=z.p;w.w8[k]=z.e-k;w.w9[k]=k-z.l;w.qo[k]=w.zk[v];}}w.d8(a,e)U bj=Hv;Hv+=q6;if(bj||Hv J q0=bj?Jn[a]:0;Ub<e;k+=8){VS u,v,c;Zz&u,w.w8+k
,16);Zz&v,w.w9+k,16);Zz&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Ys(u,VI);Zz w.qN+k,&d,Kf;}Ub<e Vl Jn[Va=q0+=w.qN[k]X Hv Q!bj)fill(Jn+1,Jn+a+1,0)X!bj)fill(Jn+e+1,Jn+N+1,q0);X7 q6)Yl=e+1;k<=N Vl Jn[k]+=q6;}Xc O)s.ut(O-1);s.ut(O+y-1);s.ut(X1);Uq);}Zu vk{S u1 P[16],qj=0;Yh xx=Zo Zx xz(){W7 Y0(u1[u],16,-1)Ka Hq=0;t<Xq;t J0 v=X5[t]X v>=0)u1[v][t]=u;}}Zu nk{S i,j,k;}U gp(Yb,S g,nk*hl,S rh Q!xx||Xq<4)Z 0;Yf u=V[g-1],v=V[g]U m=0,l=0,r=0,kw[4],kc[4],t=qj;B nm=Vq,Ji Q i<j?(k<i||k>j):(k>j&&k<i))hl[m++]={i,j,k};}X++qj>=Xq)qj=0;B jb=Vq,S t J a=K9,b=V[j]U h=i-1,k=j+1;h=E 0,i-zf[a]),k=L N,j+zb[b]);nm(i,j,k);nm(i,j,h);};Y5 S wo=2;R z=0;z<Xq;z++){t=(t+1==Xq?0:t+1)U a=u1[v][t],b=X5[t]X a==u||b==v Wh i=a==-1?-1:Yp[a]+1,j=b==-1?-1:Yp[b]X i==-1&&j==-1)M Yh p=l<wo&&a!=-1&&i!=g+1,q=r<wo&&b!=-1&&j+1!=g;R x=0;x<l;x++)if(kw[x]==a)p=Zo R x=0;x<r;x++)if(kc[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nm(g,j,i)X p){kw[l++]=a;jb(i,g,t)T q){kc[r++]=b;jb(g,j,t)T l>=wo&&r>=wo)Yw}Z m;}}zx;Zu Tide{S at=2048;Vm gq[32768]U xz(ll c,ll g,ll e)H{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Yh mw(Z9,Y wp)Q6 Vm(at-gq[xz(Uu+V6,s.Gi+m.pl,s.Ei+Q0)])<=32 Wg x0(Yb){gq[xz(Uu,s.Gi,s.Ei)]=++at;}}v5;Xk vl[24][3],bq[24][3];Zu hn{Y zh=0,u2=0,j8,j5,jv,z5=0,rr[Hr,bb[Hr;F rf[Hr,bf[Hr;Zx x9(){zh=0 Wg jl(Yb,Y q1){j8=Ug;j5=W4 C x4 P;Xz(vy,N,rr);Xz(ve,N,bb);rr[N]=bb[N]=-1e9;Wj<Uf;k++U2=Xm,v=V[Va;D e=Vj[u];x4[k]=vy[u]+ve[v]-(e&Yt*j8+(e Vd Qa x=Uf-E 1,N/Kf;X2(x4,x4+x,x4+Uf)C h=x4[x]+.035*j5 X!z5)z5=h;Yv z5+=.22*(h-z5);u2=E.03*j5,z5);zh=.855;zh*=Xw.958-q1,0.,.16)*6.25;jv=.70*j5;R u=0;u<=N;u++)rf[u]=F(rr[u]-u2),bf[u]=F(bb[u]);}Z2 F cz(Kb,S v,Zj e)H{Y z=rr[u]+bb[v]-(e&Yt*j8+(e Vd;Z F(zh*Xw z-u2,0.,jv));}Z2 Y yw(S x,S y,S z,S qS,S qQ,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q6 cz(x,qQ,e)+cz(y,qM,f)+cz(z,qS,g)-cz(x,qS,h)-cz(y,qQ,i)-cz(z,qM,j);}Z2 Y jb(Z9)H{if(!zh||V2)Z 0.;Yd=X1;S x=a?V[a-Kn,y=V[b-1],z=Ht],qS=V[a],qQ=V[b],qM=c+1<N?Ht+Kn;Z yw(x,y,z,qS,qQ,qM,qd[x][qQ],qd[y][qM],qd[z][qS],Vj[x],Vj[y],Vj[z]);}}z4;Xe ug(Z4){Xy es=29000/(X3*100+Hn);yo=1/es;Y6 sf=Ug*es,rf=2e-6*es,st=z4.zh,li=z4.jv*es;Y9){Y6 a=st?z4.rf[i]*es:0;F b Xh U3 b[j]=st?a+z4.bf[j]*F(es):0;H Zj*q=qd[i]U*o=fi[i];Y6 rs=vy[i]*es;Kg{F v=S(q[j]&Yt*sf-S(q[j]Xi*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;F k=L 32000.f,E 0.f,rs+F(ve[j])*F(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xr)|S(k)<<16;}o[N]=0;}Y0(fi[N],512,0);s.We;}Zu br{Zu Way{D X8 a,b;Hs ho{Way fd[2];};ho gs Kc;Zu yx{X8 i,j,x,y;};yx x0(Z9,S g J l=O,c=Vv,h=Ul;S zg=g==l?h:g==c?l:c,gt=g==l?c:g==c?h:l;S a=V[g-1],b=V[g],x=Xp(zg-1),y=Xp(gt)W6{(X8)a,(X8)b,(X8)x,(X8)y}Wg yy(yx u Q zz)Uh(u.i,u.j),Uh(u.x,u.y)Hp&h=gs[u.i][u.j]U n=2;Ji=0;Vk k<n-1&&(h.fd[k].a!=u.x+2||h.fd[k].b!=u.y+2))k++Zg;k;k--)h.fd[k]=h.fd[k-1];h.fd[0]={(D X8)(u.x+2),(D X8)(u.y+2)}Qa fm(Yb,S g,vk::nk*rh,S tc J a=V[g-1],b=V[g]Hp&h=zz?gs[b][a]:gs[a][b]U n=2;R v=0;v<n;v++Ki q=h.fd[v]X!q.a)Yw S x=q.a-2,y=q.b-2;if(zz)Uh(x,y)U i=x<0?0:Yp[x]+1,j=y<0?N:Yp[y]X i==g||j==g)M B jb=Xb p,S q,Ji Q p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;Jk==q||k==p)Z;rh[tc++]={p,q,k};}X j<N)jb(g,j,i);X7 i>0)jb(i,g,j);}Z tc;}}jg;V8 s6=65536;Zu Memo{Zu Cell{Vm xa,hp;F jw;}gu[s6];D hq(Z9){D x=V[O]*509+V[Vv],y=V[X1]*509+V[Vv-1];D z=(Xp(O-1)+1)*509+Xp(Ul)+1;Z x*0x9137bc35u+y*0x9e3779b9u
+z*0xa92d143du;}}gv;A Y5 F my=1e-5f;Xk jo;Wo kg;V8 gw=5;Wo zy(H6 Qz,Y jw,Kt,S q3 Q q3==q8)kg=false,jo=8;D xz=gv.hq(Xv;B&fn=gv.gu[xz/(65536/s6)Wb];H Vm gx=xz;F nn=jw;if(fn.xa==gx&&Vm(v5.at-fn.hp)<1024&&jw<=fn.jw+.024*z9)Wp kw=J2;mt[q3]={Uu,s.Gi,s.Ei}U v=H2,m,kw,0)X v==w.qr)W uf(s,w,m,v);jw-=v*qa;S no[3]={O,O+Ul-Vv,Ul}U g=-1;Y gy=1e5;B yz=Xb k Q k<=0||k>=N)Z;S x=V[k-1],y=Xm;Zj e=Vj[x]C z=(e&Yt*Ug-Hn*((e Xi*Ui)-vy[x]-ve[y]X z<gy)g=k,gy=z;}I t=0;t<3;t J0 k=no[t];yz(k);vl[q3][t]=Xp(k-1);bq[q3][t]=Xp(k);}Yl=q3+1;k<=q8 Vl Jp<3;j J0 x=vl[k][j]X x>=0&&Xp(Yp[x]+1)==bq[k][j])yz(Yp[x]+1)T g>0 U2=V[g-1],v=V[g]U jv=L K8,mv)U n=L nf,nr[v])C qm=q3?-zl:0.,mz=Wv gz=q3?-zl-mr*z9:0.;Y fo=q3?ms*z9:0.;qt v6,v7;S g3=N,g4=N Hu np=q3&&!kg;Y k5=0.;S m0=jv+n;S m1=m0?bp:0;__builtin_prefetch(zz?&jg.gs[v][u]:&jg.gs[X4);vk::nk x6[64]U tc=zx.gp(s,g,x6,gw);tc=jg.fm(s,g,x6,tc);Yn)Xk ci[136],cj[136],ck[136]U ns=0;Yf*qJ=V.Ve,*qI=Yp.Ve;H ry*TO=Yi,*TP=Yo;Hq=tc;t--;Ki&o=x6[t]X o.i==o.j||o.i==o.j+1)M ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k T m1 J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],s7[12]I z0=0;z0<m0;z0 J0 z=jv==n?(z0>>1)+((z0&1)?jv:0):z0,i=g,j=g;if(z<jv)j=qI[vx[u*24+z]Xr];Yv i=qI[u0[v][z-jv]]+1 Hu in=i>j;Yf a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;s7[z0]=2*U5 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Hq=0,z=0,j3=1;t<m1;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=E l0[z],k0[z]-j3);ck[ns+1]=L h1[z],k1[z]+j3);ns+=s7[z]X++z==m0)z=0,++j3;}}Lj]=ck[t]=1,cj[t]=2;Y6 sf=yo,cf=qf*qw,pf=qa,rm=jw;Yf*lk=s.lw,*jn=fi[0];Y6 cw=q3?yu*sf:0,cc=fo;B nq=[](VI x)AL{Z Ys(x,VF);}Hp m2=[K2,q-(q>0?(VI){}+1:(VI){}))W6 q==0?(VI){}+N:x;}Hp u3=[K2,q+(q==N))W6 q==N?(VI){}+N:x;};Yn)Kd y4[136],g5[136];A D Jg z6[17];Y6 gy=F(gz)-my;{S u4 Yr Lb=Lk),fp=qG<qK?qG:qK,c2=qG+qK-fp,qF=fp<K?fp:K,qN=c2>K?c2:K,qM=qG+qK+K-qF-qN;VI ok=(K!=fp)&(K!=c2)&~((qF==O)&(qN==Ul)&(qM==no[1])Jx!w.zv)ok&=(fs(w.w9,qF)+qN-qM<=8)&(fs(w.w8,qM)+qM-qF<=8)Zg D f=y5(ok);f;H8 q=t+Vh(f);Yf x=ci[q],y=cj[q],z=ck[q];ci[u4]=x;cj[u4]=y;ck[u4++]=z;}}ns=u4;Lj]=ck[t]=1,cj[t]=2;}R Lb=Lk),fp=qG<qK?qG:qK,c2=qG+qK-fp,qF=fp<K?fp:K,qN=c2>K?c2:K,ok=K!=fp;Wq x1=m2(qG),y1=u3(qG),x2=m2(qK),y2=u3(qK),x3=m2(K),y3=u3(K);Wq f1=qx(jn,(x1<<9)+y2),f2=qx(jn,(x2<<9)+y3),f3=qx(jn,(x3<<9)+y1);Wq f=(f1<<16 Wb)+(f2<<16 Wb)+(f3<<16 Wb)-qx(lk,x1)-qx(lk,x2)-qx(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=nq(o Wb)*cw;*Yj(g5+t)=cr<cc?cr:(VF){}+cc;Wq po=qx(TO,qG),pp=qx(TP,qG);VF hr=rm+nq(f)*sf-(nq(qx(TO,K)-po)*nq(qx(TP,qK)-pp)-nq(qx(TP,K)-pp)*nq(qx(TO,qK)-po))*cf;if(Hv)hr+=pf*nq(qx(Jn,qN)-qx(Jn,qF));*Yj(y4+t)=hr;z6[t>>3]=y5(ok&(hr>gy));}Zu ht{F xa;S q,p;}u5[136]U nl=0;B m3=Xb q,qt&h)Lc[q],k=ck[q],a=L Ha,b=E Ha;h.a=L a,k);h.c=E b,k);h.b=a+b+k-h.a-h.c;h.c--;}Hp bt=Xb q,qt&h,Zj*e,Y&k6)Lc[q],k=ck[q],xi=i?qJ[i-Kn,yi=i<N?qJ[i]:N,xj=j?qJ[j-Kn,yj=qJ[j],xk=k?qJ[k-Kn,yk=k<N?qJ[k]:N;H ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zj qS=e[0]+e[1]+e[2],qA=Vj[xi]+Vj[xj]+Vj[xk];h.pl=S(qS&Yt-S(qA&Yt;h.pn=S(qS Xi-S(qA Xi;k6=z4.zh?z4.yw(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vj[xi],Vj[xj],Vj[xk]):0.;}Hp v8=[&](H qt&h){array<ll,3>xa{Uu+h.dC,s.Gi+h.pl,s.Ei+h.pn}I x=q3;x<=q8;x++)if(mt[x]==xa)Yc W}I Qx for(D f=z6[t>>3];f;H8 q=t+Vh(f);qt h;m3(q,h);Yf p=w.zv?0:w.v2(h.a,h.b,h.c+1)X p==w.qr)M Y6 v=y4[q]-pf*p;if(v<=gy)M Yf d=p-w.zg(h)X v>-my){Zj e[3]C k6;bt(q,h,e,k6)C wp=Ll-qa*
d;if(wp>0 Q v8(h)||v5.mw(s,h,wp)||!qk(s,h))M B bu=jg.x0(s,h,g)X q3&&jo){--jo;if(zy(s,w,h,d*qa,Wx(bu);Yc}}jg.yy(bu);uf(s,w,h,d);Yc}Xc q3)u5[nl++]={v+g5[q],q,0};}R xn=np?2:1;nl;J x Yr i=1;i<nl;Xx if(u5[i].xa>u5[x].xa)x=i;H ht l=u5[x];u5[x]=u5[--nl]X l.xa<=F(-zl))Yw qt h;m3(l.q,h)U u=qJ[h.a],y=qJ[h.c]X!l.p&&Vm(ng-fl[u][y])<k4){u5[nl++]={l.xa-F(yv*z9),l.q,1};M Xc!qk(s,h))M Zj e[3]C k6;bt(l.q,h,e,k6)X v8(h)||(v6.b&&h.a==v6.a&&h.b==v6.b&&h.c==v6.c)Uk ft=Ll;if(ft<-1e9)M if(!v6.b)v6=h,mz=ft,g3=u,g4=y;Yv v7=h,k5=ft X!--xn)Yw}if(v6.b){br::yx fd=jg.x0(s,v6,g)X zy(s,w,v6,mz,Wx(fd);Yc}fl[g3][g4]=ng;if(v7.b&&!kg){kg=Jz br::yx fd=jg.x0(s,v7,g)X zy(s,w,v7,k5,Wx(fd);Yc}}}}qt nu;nu.a=O;nu.c=X1;nu.b=no[1];nu.dC=-V6;nu.pl=-m.pl;nu.pn=-Q0;uf(s,w,nu,-v);fn={gx,Vm(v5.at),nn};W}Zu m4{S v8=0,n P,zq P;Zx jl(Yb){++v8;R Z5{Kb=Xm,v=Xp(Vi)X n[u]&&zq[u]==v)n[u]++;Yv n[u]=1,zq[u]=v;}}Y zh Yz Q6 n[a]&&zq[a]==b?Jm Y(n[a])/E v8,1)):0.;}}xo;Zu y6{using bv=Zn;V8 qP=3841,qL=8192,K=12288,qK=4096;Zu Arc{X8 v,j4;Hs bw{S hu,qp;Y y4;Hs hv{bv xa;S m5;ll u6;bv ri;Hs Map{hv vm[qP+1]U ql=Jl ja[qL]={};X0 W5[4][qK],qp[4][qP+1];Zx x9(){ql=0;Ut(ja,Ua(ja));Ut(W5,Ua W5)Qa qj(bv x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vk ja[g]&&vm[ja[g]].xa!=x)g=(g+1)&(qL-1)W6 g Qa jb(bv x,bv ri=0 J&i=ja[qj(x)]X!i){i=++ql;vm[i]={x,-1,0,ri}I b=0;b<4;b++Ki&w=W5[b][(ri>>(b*12))&(qK-1)];qp[b][i]=w;w=i;}}Z i;}}m6[2];bw g6[2][K];Arc m7 P[K];X0 p[qP]P;bv xa Xh,wv[qP],gx P,m8[qP]U n=Jl size=3840;Y q0=0.283,qp=q0;y6(){RNG r(93979)I z=0;z<512;z++){xa[z]=(Kj&~511ull)|z;if(z<505)gx[z]=Kj&~(bv(qK-1)<<((z&3)*12));}}Zx d3(Yb,Y q1 Q q1<qp||n>=size||n>=qP-1)Z;Xz(V.Ve,N,p K7);qp+=(.985-q0)/size Wg uh(Z4,Y j9,S u7=0,Y qf=1.){Xz(V.Ve,N,p[n])U r=n+1-u7;Y0(wv,r,0);Y0(m8,r,0);Map*x=m6,*y=m6+1;bw*u=g6[0],*v=g6[1];x->x9();x->vm[x->jb(0)].m5=0;u[0]={N,-1,0}C j8=X3*Ui;Y qm=1e-12;S end=-1,hw=-1;Y zo=0;B w=[&]Yz{Zj h=qd[a][b]W6(h&Yt*j8-(h Vd;}U by[qP]I Z5{if(!(k&3)&&Yk>j9)Yw y->x9()Ku<r;j J0 v=p[j+u7][k];wv[j]^=xa[v];m8[j]^=gx[v];by[j]=y->jb(wv[j],m8[j])Qa q=Jl bk=Xm,yp=k?V[k-Kn;zo+=w(yp,bk)W0[k]*x5[bk]*qw*qf;R h=1;h<=x->ql;h++){hv&z7=x->vm[h]X z7.m5<0)M R b=0;b<4;b++)Hq=y->W5[b][(z7.ri>>(12*b))&(qK-1)];t;t=y->qp[b][t]){bv q6=z7.xa^y->vm[t].xa;S z=q6&511 X(z&3)!=b||z>=N||q6!=xa[z]||lo[z]>k||hi[z]<k Uk ft=-1e30;S s8 Yr i=z7.m5;i>=0;i=u[i].qp Wf f=u[i].y4+w(u[i].hu,z)X f>ft)ft=f,s8=i;}ft-=z7.u6*x5[z]*qw*qf;hv&to=y->vm[t];to.u6=z7.u6+qR[z]X q>=K)M m7[k][q]={(X8)z,(X8)s8};v[q]={z,to.m5,ft};to.m5=q;if(t==by[r-1]J zq=Vi<N?V[Va:N;Y f=ft-zo+w(z,zq)-w(bk,zq)X f>qm)qm=f,end=k,hw=q;}++q;}Xc!q)Yw Uh(Qh;Uh(x,y)T end<0)Z;B v9=V;Yl=end;k>=0;k--Ki a=m7[k][hw];hw=a.j4;v9[k]=a.v T xh(v9)&&dn(v9)>s.qE()+1e-12 Q jq(v9)<=qQ)s.x9(v9),U0 X7 qf<2.5&&Yk<j9)uh(s,j9,u7,qf==1.?1.5:2.5);}}};A y6 wq;Zu Flow{Zn y7 P[8]={};X0 j4 P={},kx P={}U y8=Wv uf=1.,hx=1.,ui=1.,uj=-1.;Zx pd(Yb,Y qs J hy=0,jb=0,g7 Yr Z5{Kb=Xm,v=k==Uf?N:V[Va;Zn&ja=y7[u][v/64],h=Jh(v&63);hy+=v!=j4[u];jb+=!(ja&h);ja|=h;g7+=L 12,abs(kx[u]-k));kx[u]=k;j4[u]=v T++y8==1)Z;Y z=hy+.03*N;uf+=.2*Q5(hy)/N-uf);hx+=.2*(jb/z-hx)C m9=Xw g7/(9.*z)-(1.23-.46*qs),-.55,.55);ui=exp(0.5625*m9)C nv=hx;if(uj<0&&qs<jm&&qs>=.18&&nv<0.07){uj=qs;jm=qs;}}}vg;Zu ta{S nw=12,g8=5;S g9=2048,p8=5;Y hz=.35,q0=.28;Zu tb{ll za;Y xa;S w1,wp,ea,q6;Hs h0{tb a[16]U n,ny;Zx cy(tb q J j=n++;Vk j&&a[j-1].xa<q.xa)a[j]=a[j-1],--j;a[j]=q;}Hs fu{qt m;S h2=0,q6=Wv
zm=0,xa=0;};Xf n0(Y amp,D p6,Kb,Ks amp*yt[((p6^D(u*509+v))*0x9e3779b9u)Wb];}Yh n5(Yb,H qb&w,S h,Kt,Y z8,Y fv,D p6,fu&v9){h0 xn[41],zt[41]U y9[2]={};Xy j8=X3*Ui Hu bx=jp+s.G>=1.;Yf f=V[h-1],t=V[h];D z5=qd[f][t]I q9=0;q9<2;q9 J0 n=q9?N-h:h;B n6=q9?zt:xn;R vn=0;vn<=L n-1,nw);vn J0 i=q9?h+vn:h-vn;Kb=q9?Vg]:K9 X V9(u,h-1+q9)>8)M B&q=n6[y9[q9]];q.n=0;q.ny=u X!vn)q.cy({0,0,h,0,0,0});Yv R jc=1;jc<=L n-vn,g8);jc J0 c=q9?i+jc:i-jc;qt m;O=q9?h:c;Vv=i;X1=(q9?c:h)-1 X!qk(Xv)Yw S q6=H2,m,J2,0)X q6==w.qr Wh p=c?Ht-Kn,d=c<N?Ht]:N;D kw=qd[p][d]+qd[K9][Vg]];D xy=q9?qd[p][t]+qd[K9][d]:qd[p][Vg]]+qd[f][d]U g=S(xy&Yt-S(kw&Yt,r=S(xy Xi-S(kw Xi;ll bz=(Yi[Ul]W0 W2*(Yo[i]W8[O])-(Yo[Ul]W8 W2*(Yi[i]W0[O]);q.cy({bz,g*j8-r*.000002-bz*qf*qw-q6*qa,c,g,r,q6})T q.n)++y9[q9];}}Kv<y9[0];a++)R b=0;b<y9[1];b++Ki&x=xn[a]Hp&y=zt[b]U u=x.ny,v=y.ny;if(u==f&&v==t)M D e=Kh U g=S(e&Yt-S(z5&Yt,r=S(e Xi-S(z5 Xi C td=g*j8-r*.000002+z8;Y te=n0(fv,p6,Qh C u8=Qy;Z6<x.n;Xx{B&l=x.a[i]X bx&&l.xa+y.a[0].xa<u8)Yw Jp<y.n;j++Ki&z=y.a[j]X bx&&l.xa+z.xa<u8)Yw qt m;O=l.w1;X1=z.w1-1;Vv=Ws+1;m.j=X6;m.pl=g+l.wp+z.wp;Q0=r+l.ea+z.ea;V6=l.za+z.za;S q6=l.q6+z.q6;Y d=Wl-qa*q6;if(d+z8<=0 Uk qz=d+z8+te;if(qz>v9.xa)v9={m,h,q6,d,qz},u8=Qy;}}}Z v9.h2!=0;}Xe b3(H6 fu&v9 Ki&m=v9.m;S h=v9.h2;B b=V.Zy X Vv<h)rotate(b+O,b+Vv,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ul);Hc;Uq);w.jl(s,m,v9.q6);}Yh eb(Uo J h=1+Xg(Uf)X xe&&Xg(8)<p8)h=L Uf,Yp[Qu]+1);fu a;D p6=Kj X!n5(s,w,h,Ur,k2[p6&4095]/zn,hz/zn,p6,a))W b3(s,w,a)X!Hv)U0 Yc}};Xe jh(Yb){Kv<N;++a){yq[a]=-1e9;R c:q7[a])yq[a]=E yq[a],sv(a,c)Vw(a,c)-kr*ve[c]);}}Xe n7(Z4,qb&w,D qe){zz=!zz;Uh(qR,x5);Uh(kh,xv);Uh(kj,kb);reverse(ps.Zy,ps.Qd);Y9 J l=lo[i];lo[i]=Uf-hi[i];hi[i]=Uf-l;yh[i]={S(qR W2,Qs};Uh(vy[i],ve W2;xc[i]Yr j=0;j<i;j++){Uh(SR[i*N+j],SR[j*N+i]);Uh(jf[Vp,jf[j]W2;Uh(bg[Vp,bg[j]W2;Uh(qo[Vp,qo[j]W2;Uh(fl[Vp,fl[j]W2;}}Hq=0;t<Xq;t J0 a P;Y0(a,N,-1)Ka{S v=X5[t]X v>=0)a[v]=u;}W7 X5[t]=a[u];}qg.vi()Hp ec=[&](qc&x){reverse(x.p.Zy,x.p.Qd);x.We;};Uh(zb,zf)X xo.v8){m4 w4{};w4.v8=xo.v8;Y0(w4.zq,N,-1 Vs a J0 b=xo.zq[a]X b>=0)w4.zq[b]=a,w4.n[b]=xo.n[a];}xo=w4 T vg.y8 J kw P;Y0(kw,N,N Vs a++){kw[vg.j4[a]]=a;vg.kx[a]=Uf-vg.kx[a];}Xz(kw,N,vg.j4 Vs a++){vg.y7[a][N/64]&=~(Jh(N%64))I b=0;b<a;b++Ki&x=vg.y7[a][b/64]Hp&y=vg.y7[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jh(b%64),y^=Jh(a%64);}}}ec(s);ec(jk);w.x9(s)I Z5 Jn[Va=Jn[k]+w.qN[k];Z6<wq.n;Xx reverse(wq.p[i],wq.p[i]+N)U b4 P,b5 P;W7{S a=Qg,b=Wi I v:kh[u])a=E a,X6+1)I U7)b=L b,X6-1);b4[u]=a;b5[u]=b;}Xy yw=.47,dis=.65,za=.72;W7 Ww)if(qo[X4>-100. J i=Ws,j=X6;B wa=Xb a,Ji,S d J q4=k-(d<k)C v2=Y((Yi[k]W0[d])*x5[a]-(Yo[k]W8[d])*qR[a])*qw;S j3=E 0,E b4[a]-q4,q4-b5[a]))W6 za*Xw v2,-.4*z9,2.*z9)+dis*z9*Jm.24*j3);}C he=L wa(u,j,i),wa(v,i+1,j));qo[X4=sv(Qh*X3-Hn*rv(Qh-.075*bg[X4-yw*(he+z9*.55*abs(i-j)/N);}js(Lm);s.We;jk.We;jh(s);kt(s);}V8 vo=32,wb=5;A Y5 Y wr=.29,tf=1.3;Wo h3(Uo U2=Xg(N)X xe&&Xg(3)Jy)u=Qu U Hj(Xg(3)Jy&&nr[u]){v=u;u=Wa,5))]Qa b=Ws+1,c=X6 X b+2>c)Wp l=L b,1+Xg(wb)),q=L N-c,1+Xg(wb)Jx Xg(2))l=zf[u]X Xg(2))q=zb[v]U a=b-l,d=c+q;if(a<0||d>N)Wp fb=E{b+1,Qg-4,Wd-5}),fc=L{c-1,Wi+6,U6+5}Jx fc<fb)W ll qF=Wt,qD=Yi[d]W0[c],qJ=Wu,qI=Yo[d]W8[c]U Vb[d-1],i=a?V[a-Kn,j=d==N?N:V[d],f=V[b],t=Ht-1];D jb=qd[i][f]+qd[t][j]+Kh;D sub=Vj[i]+Vj[u]+Vj[t]+Vj[y]C ua=tf/zn;Y qm=0;ta::fu v9;R h=fb;h<=fc;h J0 k=V[h-1],z=V[h];D qS=jb+qd[k][x]+qd[y][z],B0=sub+Vj
[k];qt m;O=a;Vv=b;m.j=c;X1=d-1;m.pl=S(qS&Yt-S(B0&Yt;Q0=S(qS Xi-S(B0 Xi;V6=(Yi[h]W0[b])*qJ-(Yo[h]W8[b])*qF+(Yo[c]W8[h])*qD-(Yi[c]W0[h])*qI;Y k5=k2[Kj&4095]*ua;Y rj=m.pl*X3*Ui-Q0*2.e-6-V6*qf*qw+k5;if(rj+qa*J2<=qm)M qt p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;S xn=H2,p,w.zg(p),0)X xn==w.qr Wh zt=H2,p2,w.zg(p2),0)X zt==w.qr Uk q6=Wl+k5-qa*(xn+zt)X q6<=qm||!qk(s,p)||!qk(s,p2))M qm=q6;v9={m,h,xn+zt,q6,q6}T!v9.h2)W ta::b3(s,w,v9)X!Hv)U0 Yc}Zu Drift{X8 h4[32]P;S at=Wv tj=-1;Y pd(Yb,S n,Y fx,S jr,Y k7,Y je J vp=0,xz=at++%n;Y9 U2=Vg],v=Xp(i+1);vp+=h4[xz][u]!=v;h4[xz][u]=v T at<=n)Z 1.;Y vq=(vp+.05*N)/(jr+.05*N)C bk=(N*(1.-exp(-k7*8192*n*.46/N))+.05*N)/(fx+.05*N)C rel=Xw vq/bk,.35,2.5)X tj<0)tj=rel;tj+=.17*(rel-tj)W6 pow(tj,je);}}tk;Zu Purse{Y c P,p P,ed P,bb P;Zx xy(){Xz(vy,N,ed);Xz(ve,N,bb);Xz(vy,N,c);Xz(ve,N,p)Wg tn(){Xz(ed,N,vy);Xz(bb,N,ve)Wg n9(Yb Wf xs=.05;Y uc=.92;Y ka=.1;R i=1;i<N;i++U2=K9,v=Vg];D q=Kh C cb=(q&Yt*Ug-(q Vd;Y c3=cb-c[u]-p[v]C d=xs*Xw c3,-z9,z9)C r=.5;c[u]+=r*d+ka*xs*(ed[u]-c[u]);p[v]+=(1.-r)*d+ka*xs*(bb[v]-p[v])Jj y=0;Y9){vy[i]=ed[i]+uc*(c[i]-ed W2+y*.5;ve[i]=bb[i]+uc*(p[i]-bb W2+y*.5;}}}k8;Zu h5{Y k9=-0.9926;Yh cd(Z9,Y rj,Y z8,Y q1,Xu u9,Yh h6,H qb&w,Y qa Q rj+z8<u9-1.78*z9)W B x4=Hk q=qd[x][y]K3/z9;};Yd=Ul;Y d0=x4(a-1,b),d1=x4(b-1,c),d2=x4(c-1,a)C h=E{d0,d1,d2}),g=d0+d1+d2-h-L{d0,d1,d2})C q=(rj+z8)/z9;Y xa=(0.37025)*(1.)+(0.1487)*(q1)+(1.2146)*(1./(zn*z9))+(0.09235)*(Jm z8/z9))+(0.4611)*(L 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xw V6*qf*qw/z9,-1.,1.))+(-0.46725)*Q5(q1>=jm))Hp wn=Hk q=Vj[x]K3/z9;}C p0=wn(a-1,a),p1=wn(b-1,b),p2=wn(c-1,c);xa+=(1.4348)*(E{p0,p1,p2}));xa-=(0.273175)+.9926;Yh tq=xa>=k9;k9=Xw k9+.0022*(tq-(.72*(.45+q1))*h6),-6.,2.)W6 tq;}}fy;Zu rn{S at P,ya=0,n=0,vl P;qc wm;qb fz;Zx j6(Kb Q u>=0&&at[u]!=ya)at[u]=ya,vl K7=u Wg ce(V7&r){++ya;n=0;j6(xe?Qu:Xg(N))U m0=L N,20)I t=0;n<m0&&t<n;t++U2=vl[t],a=Ws,v=Xp(a+1);j6(v);j6(Xp(a-1))Ku<3;j++Q K8 J y=vx[24*u+Xg(L 6,K8))]Xr;j6(Xp(Yp[y]-1))T v>=0&&nr[v])j6(Wa,6))])T Xq J y=X5[Xg(Xq)]X y>=0)j6(Xp(Yp[y]-1));}}}Yh jt(V7&r,Qz U2=vl[Xg(n)],i=Ws+1,j;if(i<N&&nr[Vg]]&&Xg(2)J v=Vg];j=i;i=Yp[Wa,7))]]+1 Wc{S Hj(Xq&&Xg(6)Jy)v=X5[Xg(Xq)U9 j=X6 T i==j||i==j+1)W Yh q9=Xg(2)U jc=Xg(2)?1:Xg(2)?1+Xg(5):q9?zb[V[j]]:zf[K9]X i<j){O=q9?i:E 0,i-jc);Vv=q9?j:i;X1=(q9?L j+jc,N):j)-1 Wc{O=j;Vv=q9?L i-1,j+jc):E j+1,i-jc);X1=i-1 T Vv==O||Vv>X1)W z2(Xv;Yc}S ee(Uo,Y qy){ce(s,r)U ts=1024;S b6=0,yb=0;wm=s;fz=w;B jf=[&](){Z s.qE()-qa*Hv-(qf-1.)*Uu*qw;}C Q3=jf()C kw=zl;Wj<ts;++k Q!(k&255)&&Yk>qy)Yw Y t=1.78/zn;t*=E.12,1.-Y(k)/ts);qt m X!jt(s,r,m)Wh zg=J2 C xq=Wl C jw=xq+k2[Kj&4095]*t;jw+=z4.jb(Xv X jw+zg*qa<=-.28*z9||!qk(Xv Wh d=H2,m,zg,0)X d==w.qr)M if(jw>d*qa Q v5.mw(s,m,jw-qa*d))M uf(s,w,m,d)Wc{zl=t*k3;q8=v4 X!zy(s,w,m,jw,Ur,q8))M}++b6;H5 X!Hv)qu(s)C q=jf(Jx q>Q3){wm=s;fz=w;yb=b6;Q3=q;}}s=wm;w=fz;zl=kw;if(yb){H5;}Z!!yb;}}f0;Xf tt=.5;Xe cg(Z4,RNG&zi,Y qy Q N>=50)jj(Uy/E Uy,jp+s.G));k8.xy();z4.x9()C va=.12;Xy ef=0.11,tu=0.982,CH=0.059,h7=.058;Yf ch=1,j7=4,p8=6;Xy cl=1.82,wt=.35,h8=0.747;fk=2;gk=.6;Y qq=1./vv;x7=29000/(qq*100+Hn);U8){xc[i]Yr Z0++j)jf[Vp=S(x7*(qq*sv(Ha-Hn*rv(Ha));}x7*=qw;Xy u4=0.874,ml=1.4,rho=.27,cm=.05;Y tj=-1;S uk P;Y9)uk[Vg]]=Xp(i+1)U tv=8;Yf eg=256;bl=1.18;vj=1;gn=7;bn=5;if(N>=50)for(Y&d:yt Wf u=(Vn(1048576)+.5)/1048576.;d=-log(-log(u));}yu=.82;mr=.34;ms=.7;z9=W4;v4=12;k3=1.63
;bp=30;mv=5;jm=.039;Xy cn=0.76,eh=1,f4=1.5;Yf w5=8;yv=.30;k4=3;Xy ei=2.52;nf=mv;if(nf&&N>=50)zr()C qs=0;Xy h9=ei*1.875,b7=.018;Yf ej=7;ue=4;v3=6;mi=4;mj=hf;Z6<4096;Xx k2[i]=-log((i+.5)/4096.);c9=13;vz=4;mg=2;hf=6;mh=6;ga=1.5;yp=.06;gc=.05;Y5 Yh ek=Jz{Xq=qg.qj=0;Y0(zb,N,1);Y0(zf,N,1)Jj zj=0.001+38.0*L 0.01,X3)C T0=zj*.38;Y sa=zj*.055;Y zn=Uy/T0,sb=0.0;long zq=Wv q0=Yk;q0-=tt/(1-tt)*(qy-q0)C cp=Uy/E 1e-9,qy-q0);U0 long zp=0,q5=0;qb xu;qc em;Y tw=Ym;S en=0 Zg H B&ja:xv)en+=S(ja Y8);H D qe=N<50?0u:(4*en<N?6:13);Yf fq=15-ch;if(qe)mf(qe),ug(s);V.reserve(N+16);Yh jx=qe&&Uu<=qQ;if(jx){Y0(xu.zk,N,4);xu.x9(s);xu.zv=Jz W7 if(Qg||Wi!=Uf)xu.zv=Zo}Y pe=Uy;S zs=0;Xy eo=qe?ju(s):0.0;Y qa=0.0,qf=Uy;B jy=[&](){jx=Zo if(!Wr)Z;B p=vu(V)X xh(p)&&jq(p)<=qQ)s.x9(p);Yv s=jk;Wr=0;U0}U pg=0,se=0,ep=Wv vr=.625;Y wc=.385;Y5 Y sg=.92,tx=1.1,ty=.28;Y5 S f5=15;RNG yd(zi.s^0xd6b88aa9476ULL);A ta cq;RNG tz(zi.s^0xabb195c18ULL)Zg;;q5++Q(q5&255)Jy Wf t=Yk;ng=1+k4+S(q5>>10)Jc*cp;qs=q1;tv=q1<.42?10:11;mg=3+(q1<.45?-1:1)*1;if(Hw>=wc&&q1<.956&&!Qj){wc+=.25;va=q1;k8.tn();n7(s,xu,qe);zx.xz();k8.xy();tw=-1e20;B t1=[](B ja J j4 P;Y0(j4,N,-1);Y9)if(ja[i]>=0)j4[ja[i]]=i;Xz(j4,N,ja);};t1(uk)Uc<L f5,tk.at)Vl t1(tk.h4[k])T Hw>=va){va=q1+.052;if(q1>=.12&&q1<.959)z4.jl(s,q1);Yv z4.zh=0.;ug(s)T Hw>.12&&q1<.958&&!Qj){zp+=f0.ee(s,xu,yd,zn,Ur,qy)T Hw>=wr&&!(q5&(vo-1)))Jp<E 1,256/vo);j++)zp+=h3(s,xu,zi,zn,Ur)X Hw>=cq.q0&&q1<.982&&!(q5&(cq.g9-1))&&cq.eb(s,xu,tz,zn,Ur))++zp;if(qe&&q1>=.08+xo.v8*.15)xo.jl(s)X qe&&!Qj)vg.pd(s,q1)X qe Q!wq.n&&q1>=wq.qp){k8.tn();jj(X3);js(Lm);k8.xy();}wq.d3(s,q1)T qe&&q1>=vr&&q1<.975&&!Jr){vr+=.085;qc b=jk;Y f=ku;wq.uh(b,qy,E 0,wq.n-960)Jx ku>f+1e-12&&ku-s.qE()+qa*Wr>(qf-1)*(jk.za-Uu)*qw){s=jk;s.We X jx){Wr=0;xu.x9(s);}}Xc N>=20&&Qj==0 Q!q5||(q5&Xo==0)jh(s);kt(s)T qe Q q1>=.03 Q!(q5&4095))k8.n9(s)T Hb)j2(s,zi)X(q5&4095)Jy Wf f=s.qE()-qa*Wr;if(f>tw){em=s;tw=f T(q5&(zx.xx?32767:Xo)Jy Q zx.xx&&Xq==16 Q!(pg%8))qg.qj=12+ep++%4;X7!(pg%2))qg.qj=6+se++%6;Yv qg.qj=pg/2%6;}pg++;qg.d3(em,tw);zx.xz();tw=Ym;}Xc(q5&511)Jy U2=U5 q5>>8)%N);mc(s,u);mc(s,(u+1)%N);ud(s,u);ud(s,(u+1)%N);me(u,qe);me((u+1)%N,qe);}qf=Uy+wt*eo*E 0.0,Uy-q1/h8)T jx Wf u=q1/tu;if(u>=Uy)jy();Yv{if(q5&&!Wr)++zs;if(q5&&Hb){pe=Xw pe*exp(.10*(CH*.18-zs/32.0)),.04,4.0);zs=0 X!xu.zv&&(q5 Xr)Jy)xu.nb(s);}qa=zj*.075*.25*pe*pow(2.0/.075,u*u);}Xc q5&&Hb Wf si=(zp-zq)/8192.0;Y er=qe?h7:0.01;Y k7=cl*(qe?1.2:Uy)*.019*pow(er,q1*(1+ef*(1-q1)))U ph=0;Y9 J&h=uk[Vg]],v=Xp(i+1);ph+=h!=v;h=v Jj fx=N*(1-exp(-ml*k7*8192/N))C vq=ph/(fx+.02)X qe){vq*=vg.ui;if(q1>=ty)vq*=tx*tk.pd(s,f5,fx,ph,k7,sg)T tj<0)tj=vq;tj+=(vq-tj)*rho;Y xs=Xw-cm*log(.025+u4*tj+(1-u4)*si/(k7+1e-6)),-.06,.06);sb=Xw sb+xs,-1.8,Uy);zq=zp;}zn=Uy/(T0*pow(sa/T0,q1)*exp(sb));}zl=k3/zn;qt m;Y zo=-1;if(qe&&q5%eg==0 Q!mp(Wk,zn,qf,jx?qa:0,zo))M}X7 qe&&(zi.s>>60)<(D)ch Q!((zi.s&7)?gl(Wk,j7,p8):r8(Wk,j7,p8)))M}X7 qe&&U5 zi.s>>60))<ch+fq Q(S)(zi.s>>48&15)<tv Q!fan(Wk,zn,Ur*L 10,Wr),zo))M}X7!gj(Wk))M}X7!jt(Wk,qe)Uk d=Wl X jx){d+=z4.jb(Xv U kw=xu.zg(m)C z8=Je;B t2=[&]Q5 u9 Q V2||qs<b7)Z;Y ul=z8*(ei+qs*qs*h9)X qs>=jm+.01&&d+ul<=u9&&U5 zi.s>>34)&15)<w5 Q d+ul+f4*z9<=u9&&d+z8+1.78*z9<=u9)Z;B x4=Xb a,S b Q a<0||b>=N)Z 0.;S Vb[b];Zj e=qd[x][y]W6 Ju(e&Yt*Ug+(e Vd;}C rh=E{x4(O-1,Vv),x4(X1,O),x4(Vv-1,Ul)});ul=eh*ul+cn*rh T fy.cd(s,m,d,z8,qs,zn,qf,u9,d+ul>u9,xu,qa)&&qk(Xv){q8=qs>=jm?v4:0;if(zy(s,
xu,m,d+z8,Ur,q8)){H5;++zp X!Wr)U0}}}X d+z8+qa*kw<=0){t2(0);M}B t3=Xb x){Z d+z8<=qa*x;}U q6=xu.xq(s,m,kw,t3)X q6==qb::qr||t3(q6)Q!V2&&qs>=b7 J z0=V[O],z1=V[Vv]U pay=xu.zv?0:xu.qo[O]*xu.qv(z0,O+Ul-Vv)+xu.qo[Vv]*xu.qv(z1,O);t2(qa*(pay-kw));}M}if(v5.mw(s,m,d+z8-qa*q6))M if(!(V2==2?p9(Xv:V2?xw(Xv:qk(Xv)Q!V2&&S(zi.s>>50&15)<ej&&hg(s,m,xu,z8,Ur,zi)){zp++X!Wr)U0}M Xc!V2){Yh et=Zo if(qs>=jm&&qs<=.953&&d<qa*q6){q8=v4;et=zy(s,xu,m,qa*q6,Ur,q8)T!et)uf(s,xu,m,q6)Wc{xf(Xv;xu.jl(s,m,q6);}H5 Wc{if(d<0&&d+(Je)<=0)J4;}zp++X!Wr&&(d>0||jx||qf!=Uy)&&Uu<=qQ)U0}k8.tn();jy();U0 xe=0;}Xe ct(Z4,Y qy){Yh vb=Jz Vk vb&&Yk<qy){vb=Zo Kv<N&&Yk<qy;a++)R jc=1;jc<=4;jc++)R sj=0;sj<2;sj++)R d=1;d<N;d++){qt m;V2=0;if(sj==0){O=a;Vv=a+jc;X1=Vv+d-1 Wc{Vv=a;X1=a+jc-1;O=a-d T O<0||X1>=N||Vv>X1)Yw z2(Xv X xm(s,m,1)>1e-12&&xl(Xv){xf(Xv;vb=Jz}}}U0}HX AI VF sm(Uv s){VF a[4];Z6<4;Xx a[i]=Yg(s[2*i],s[Q9{0,8,1,9,4,12,5,13})+Yg(s[2*i],s[Q9{2,10,3,11,6,14,7,15});Z6<2;Xx a[i]=Yg(a[2*i],a[Q9{0,1,8,9,4,5,12,13})+Yg(a[2*i],a[Q9{2,3,10,11,6,7,14,15})W6 Yg(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yg(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx f6(F*o,Y6*t,Yf*ix,S n){Z6<n;i+=8)*Yj(o+i)=(VF)qx(t,*(Wq*)(ix+i));}AI VF sn(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Ys(t+200.5f,VI)-200;VF r=(t-Ys(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF so(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Ys((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI F hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI F hm(VF s){F x=s[0]I i=1;i<8;Xx x=E x,s W2 W6 x;}Zu xr{F eu=50;V8 qH=511;Qe qT Xh Xh,qC Xh Xh,vc Xh,es Xh,el Xh,fe Xh,qP[512*Ke;F*al,*be,*g,*z5,*tm;Uw b8;S KS=0,K=0;Yn)S ra Xh,ca Xh C t4 P,ew P,xt=10,j5=1,zw P,ro P,qO[Hr,qI[Hr,mu=1,cu=0,t0=Jl ex=0,qj P,k0=-1;Yu>in[Hr,kc[Hr;Zu sp{S a,b;Uw f,h;};Zl<sp>pr;Uw ey,ez;S t5[Hr;Zx t6(Yf*p){qO[0]Yr Z5 qO[Va=qO[k]+qR[Us];qI[N]=0;Yl=N;k--;)qI[k]=qI[Va+x5[Us]Wg f7(Y b){xt=b;Ut(qT,Ua qT);Y6 c=xt*.01,d=-Hn*xt/j5;Y9){Qe x Xh Ku<512;j++)x[j]=-80;Kg x[j]=c*H3)-b;R Z0 j+=8)*Yj(qT[i]+j)=sn(*Yj(x+j))I j=N;j<512;j++)qT[Vp=0;qT[i][i]=0;}Z6<512;Xx Jp<512;j++)qC[j][i]=qT[Vp;nh=0 Wg f8(Y qn Wf u=100*qn;Kg t4[j]*=j5/u;j5=u Wg q0(Y qn){j5=100*qn;Wj<=N Vl in[k]Um,kc[k]Um U3 in[Qi].Z3 j),kc[Jo+1].Z3 j);Yu>fr;K Yr Z5{Vx)fr.Z3 Zt)I Un Q fr.Xl)Zt=K++;Yv Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);b8.Xt 5*z+16,0);F*p=b8.Ve;p+=(-Qt)p/4)&7;al=p;be=al+z;g=be+z;z5=g+z;tm=z5+z;t5[0]Yr Zp t5[j+1]=t5[j]+(Jo-Qi+8)/8*8;ey.Xt t5[N]+8,0);ez=ey;pr.clear(Vs a++)R b:xv[a])if(hi[a]>=lo[b])pr.Z3{a,b,Uw((hi[a]-lo[a]+8)/8*8,1),Uw((hi[b]-lo[b]+8)/8*8,1)});Y0(t4,N,0.);Y0(zw,N,1.);k0=-1;}F at(Ji,S j)Q6 al[k*KS+Ud*be[k*KS+Ud Wg e0(){Xy u=mu*qw/j5;Xf pt[508],pq[508];pt[0]=pq[0]Yr Z5 pt[Va=pt[k]+qO[k],pq[Va=pq[k]+qI[Va;fill(ez.Zy,ez.Qd,0.f)Hp jb=Xb j,H Uw&v){F*x=&ez[t5[j]]V0 Zr<v Y8;i J1 a;Zz&a,&v[i],Kf;a=so(a);VF b;Zz&b,x+i,Kf;b+=a;Zz x+i,&b,Kf;}}Zg B&e:pr)jb(e.a,e.f),jb(e.b,e.h)U3{S l=Qi,h=Jo+1;ro[j]=u*(Q7*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);ew[j]=t4[j];Y6*x=&ez[t5[j]];F*y=tm+Zt;Yl=l;k<h Vl y[k*KS]=x[k-l];}Qe a0 Xh,a1 Xh,a2 Xh;Y0(a0,512,-1e30f);Y0(a1,512,0.f);Y0(a2,512,0.f);cu Yr Z5{Vx)a0[Ud=-1e30f,a1[Ud=a2[Zt]Yr Un)if(Ko>1e-3)a0[Ud=xt*(ro[j]+t4[j]),a1[Ud=xt*u*Q7,a2[Ud=xt*u*qR[j]X k<=k0)M Y6 t=qO[k],q=qI[Va;VF
x=VF{}-1e30f,*b=Yj(z5+Ux*m=Yj(tm+k*KS)Ja w=(Yj a0)[i]-(Yj a1)[i]*t-(Yj a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}F c=hm(x);cu+=c Ja y=b[i]-c;b[i]=sn(y<-eu?VF{}-eu:y);}}}Zx ja(S r){f6(qP+r*KS,qC[ra[r]],ca,K)Wg rp(S c){Qe t Xh;f6(t,qT[ca[c]],ra,K)I Vr++)qP[r*KS+c]=t[r]Jj cv(Xy*l,Y*gr){++ex;Y z=cu;Yf n=K/8,s0=E k0,0)I Z0 j J1 x;Js x[i]=j+i<N?F(xt*(l[j+i]-ew[j+i])):0.f;*Yj(el+j)=sn(x);}Ut(es,Ua es);Y0(ra,512,qH);Y0(ca,512,qH)U3 if(Qi<=s0&&Jo>=s0)es[Ud=el[j],Kk=Kl=j;R Vr++)ja(r)I k=s0;k<N Vl{VF*H7*G=Yj(g+Ux*b=Yj(z5+Ux*e=Yj es,s{}X k>s0||k0<0 Q k>s0)Uj:in[k])es[Ud=el[j];Xn)G[i]=b[i]*e[i]T k==s0){Xn)s+=Hz=k0<0?G[i]:(Yj vc)[i]Wc{Vx)Ld+Zt*KS,0,K*4)I Un)Kk=j,ja(Zt);Uv qJ=Yj(al+(k-1)*KS)I Vr J1 v[8]={};Y6*m=qP+r*KS;Xn,m J1 p=qJ[i];v[0]+=*Yj m*p;v[1]+=V1+W3[2]+=V1+2*W3[3]+=V1+3*W3[4]+=V1+4*W3[5]+=V1+5*W3[6]+=V1+6*W3[7]+=V1+7*KS)*p;}s+=qS[r/8]=sm(v)*G[r/8];}Vx)Hf)I Un)Kl=j,rp(Zt);}F t=hs(s);z+=log(t);t=1/t;Xn)Hz*=t;}R c=0;c<K;c++)be[(Uf)*KS+c]=ra[c]!=qH;Yl=Uf;k>s0;k--){Uj:in[k])Hf)I j:kc[k])Kl=j,rp(Zt);Qe e1 Xh;VF*qS=Yj(be+(k-1)*KS),*x=Yj(be+Ux*G=Yj(g+Ux*y=Yj e1,s{};Xn)y[i]=x[i]*G[i],Hz=VF{}I Vr J1 b=y[r/8]X hs(b)Jy)M VF c[8]I q=0;q<8;q++)c[q]=VF{}+b[q];Y6*m=qP+r*KS;Xn,m+=8)Hz+=*Yj m*c[0]+V1+Kp[1]+V1+2*Kp[2]+V1+3*Kp[3]+V1+4*Kp[4]+V1+5*Kp[5]+V1+6*Kp[6]+V1+7*Kp[7];}Xn)s+=Hz;F t=1/hs(s);Xn)Hz*=t;Uj:in[k])Ld+Zt*KS,0,K*4)I j:kc[k])Kk=j,ja(Zt);}Ut(fe,Ua fe)U3 gr[j]=Ko>1e-3?-Ko:0,z-=xt*(Ko>1e-3?Ko*l[j]:0)I k=s0;k<=N;k++Q k>s0)Vx)gr[j]+=fe[Ud,fe[Ud=0;Jk==N)Yw VF*H7*b=Yj(be+Ux*v=Yj fe,s{};Xn)s+=Hz*b[i];F t=1/hs(s);Xn)b[i]*=t;Jk>k0)Xn)v[i]+=Hz*b[i];}Z z/xt;}V8 qL=12;Y sH[qL]P,yH[qL]P,rH[qL]U nh=Wv uh(S t7,Y sq Wf gr P,d P,l2 P,g2 P,f=cv(t4,gr),c3=0;B e2=[&](Xy*a,Xy*b Wf s Yr Zp s+=a[j]*b[j]W6 s;}I it=0;;it++){c3 Yr Zp c3+=fabs(gr[j]Jx c3<sq||it>=t7)Yw Y aa[qL]U m=L nh,qL);Xz(gr,N,d)I t=1;t<=m;t J0 h=(nh-t)%qL;aa[h]=e2(sH[h],d)*rH[h]U3 d[j]-=aa[h]*yH[h][j]Jj c=.5/xt;if(m J h=(nh-1)%qL;c=1/(rH[h]*e2(yH[h],yH[h]));}Kg d[j]*=c;Hq=m;t;t--J h=(nh-t)%qL;Y b=e2(yH[h],d)*rH[h]U3 d[j]+=(aa[h]-b)*sH[h][j]Jj gd=e2(gr,d),mx Yr Zp mx=E mx,fabs(d[j])Jx gd<=0 Q!nh)Yw nh=0;M}Y st=Jm 10/xt/mx),f2=Jl tr=0 Zg;tr<8;tr++,st*=.35){Kg l2[j]=t4[j]-st*d[j];f2=cv(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yw}if(tr==8 Q!nh)Yw nh=0;M}S h=nh%qL;Kg sH[h][j]=l2[j]-t4[j],yH[h][j]=g2[j]-gr[j]C sy=e2(sH[h],yH[h]Jx sy>1e-12)rH[h]=1/sy,nh++;Xz(l2,N,t4);Xz(g2,N,gr);f=f2;}cv(t4,gr)W6 c3 Wg t8(F ka){Kd c[Ke,d[Ke U3{F*x=&ey[t5[j]];Y6*a=al+Zt,*b=be+Zt;Yl=Qi;k<=Jo Vl x[k-Qi]=k>k0?a[k*KS]*b[k*KS]:0;}Hx&e:pr){Yf a=e.a,b=e.b;if(zw[b]<=1e-3)M Yf la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Y6 da=1-zw[a]X zw[a]<=1e-3){fill(e.h.Zy,e.h.Qd,1.f);M}F t=0,u=0,q=da,v=da;Y6*ma=&ey[t5[a]],*mb=&ey[t5[b]]Uc<=hb-lb Vl t+=c[k]=mb[k]/e.h[k]Uc<=ha-la Vl q+=d[k]=ma[k]/e.f[k];Y6 ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yl=E ha,hb);k>=la;k--Q k<=ha){F&f=e.f[k-la];f+=((ti>0?E 1e-4f,u*ti):1.f)-f)*ka T k>=lb&&k<=hb)u+=c[k-lb];}Yl=L la,lb);k<=hb;k++Q k>=lb){F&f=e.h[k-lb];f+=((qi>0?E 1e-4f,v*qi):1.f)-f)*ka T k>=la&&k<=ha)v+=d[k-la];}}}Zx ye(Y ka){Xf o P,p P;Qe a1 Xh={},a2 Xh={}I Z5{Vx)a1[Ud=a2[Zt]Yr Un)a1[Ud=Q7,a2[Ud=qR[j];o[k]=Us=0;Jk<=k0)M VF x{},y{},*H7*qQ=Yj(be+k*KS)Ja w=Hz*qQ[i];x+=w*(Yj a1)[i];y+=w*(Yj a2)[i];}Us=hs(x);o[k]=hs(y)Jj t=k0<0?0:t0;Yl=k0+1;k<=N Vl{qO[k]+=(t-qO[k])*ka;Jk<N)t+=o[k];}t=0;Yl=Uf;k>k0;k--){t+=Us;qI[k]+=(t-qI[k])*ka;}}Y b9(S qD,S t7,Y sq,F ka Wf e Yr r=0;r<=qD;r++){e0();e=uh(t7,sq)X
r<qD)t8(ka),ye(.8);}Z e;}Hs su{Kq>Zu St{Zn b[WN];F v,c4,qf;S zq;};A Y5 F NO=-1e30f;Qe nt Xh,Oc Xh,BT[64][256],LS[513*Ke U LK=0;D Jg P8[256][8];Y6*LP[513];Uw db;F mb[513];Zl<Zl<D>>uk;Uw cs,z5;Zl<D>ci,fz,hk;Uw sk,pk;Zl<array<F,1>>dum;Y occ=.8;F eps=1e-4,wbe=1,e3=1;ll f9=0,e4=0,sw=0,e5=0,rq=Wv qm=-1,dd=0;Yu>df,x8;Y vd=-1;Y j9=0,rs=0,rw=1e-9;S xp=80,RR=1,RS=5;Y RQ=0;Zl<Jg>bd;Y RT=3,jx=.3,ka=.6;Uw e6,rt;Qe L1 Xh Xh,L2 Xh Xh;Zx x9(){ftz()I m=0;m<256;m J0 n=0;Js if(m>>i&1)P8[m]K7=i Zg;n<8;)P8[m]K7=0;}}Zx vs(H xr&G,S z7){Yf KS=G.KS;e6.Xd(Zm(KS)*(N+2)+8);rt.Xd(e6 Y8);Kd y[Ke,z[Ke U3{S l=E Qi,z7-1),h=Jo+1;if(l>=h)M F s=Jl n=0;Yl=h;k>l;k--Q k<h)s+=G.at(k,j);F q=L 1.f,E 0.f,s));y[n]=E q,eps);z K7=E 1-q,eps);}Z6<n;i J1 a;Zz&a,y+Hl);Zz y+i,&a,Kf;Zz&a,z+Hl);Zz z+i,&a,Kf;}Xn)e6[(h-i)*KS+G.Ud=y[i],rt[(h-i)*KS+G.Ud=z[i];}}Kq>OX Zx ee(xr&G,S qT){Yf K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K4.mu;uk.Xt N,{}Jx qT>9999){Hx*v:{&cs,&sk,&pk}Kr(10*qT)Zg B*v:{&ci,&hk}Kr(10*qT);}vs(G,0);{Y6 c=G.xt*.01,d=-Hn*G.xt/G.j5;Y9)Kg L2[j][i]=L1[Vp=c*H3)-F(G.xt);}Q4<Qf>>xg,nx;if(qT>9999)Hx*v:{&xg,&nx}Kr(5*qT);xg.Xt 1,Qf>{});F qf Yr Zp qf+=Q7;xg[0].qf=qf;xg[0].zq=K;Yn)S ag[Ke,ca[Ke;Y0(ag,520,Km);Y0(ca,520,Km)C x4=.2,q3=30;F e7=0;Z6<512;Xx L1[Km][i]=L2[Km][i]=0;Y0(LS+K*LK,K,0.f)C t0=j9>0?Yk:0,dh=0;ll dj=f9;bd.Xt N+1,0)X xp)Yl=0,l=N;k+2<N Vl if(RQ>0?(Uf-k<=RQ*l&&l-(Uf-k)>=5)||l-(Uf-k)>=xp:(Vi)%xp==0)bd[k]=1,l=Uf-k;A Zn pm Xh[WN];Zn qL[WN];Yh pc Xh;Zu MQ{F sc;D id;};Zl<MQ>mq;R Z5{Uj:G.kc[k])if(ag[G.Ud==j)ag[G.Le r=G.Zt;ag[r]=j;Qe t Xh;f6(t,L2[j],ca,K)I c=0;c<K;c++)LS[c*LK+r]=t[c];}R Xj)qL[w]Yr j:G.kc[Va)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Y6 Ts=G.qO[Va;H Zm n=xg Y8;F t9=0;{S c=0 Qk<n;q+=1+n/64)t9+=xg[q].qf,c++;t9/=c T j9>0&&k>40&&!(k&7)&&f9>dj Wf now=Yk,wo=(now-t0-dh)/(f9-dj),xn=j9-now;R i=k;i<N;Xx if(bd[i])xn-=rs/rw*(N-i-1);qT=L 45000.,E 3000.,xn/(N-k)/E wo,1e-9)));}F e8=0,ba=0,dl Xh;Y6*be=G.be+k*G.KS,*K5 I Vr J0 j=ag[r];pc[r]=Zo if(j==Km){nt[r]=NO;Oc[r]=dl[r]=0;M}F w=ly[r]-e3*F(G.xt*(G.t4[j]+G.ro[j]));dl[r]=ln[r]-w;e8+=w;Oc[r]=cc*qR[j];ba=E ba,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Q7*Ts-F(qR[j])*Q7+qR[j]*t9)I Xj)pm[r][w]Yr p:kh[j])if(hi[p]>=k Q lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Jz Yv nt[r]=NO;}}R g=0;g<n32;g++){F*t=BT[g];t[0]Yr m=1;m<256;m J0 l=Vh(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z5.Xd(n);Y0(mb,K+1,NO);mq Um;e4+=n Qk<n;q++){Kx[q];H D Jg*y=(H D Jg*)s.b;F Kz,d Yr g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];F x=s.v+e8+((a+b)+(c+d))-cc*(s.c4-Ts)*s.qf,dp=t9-s.qf;Zn m Yr Xj)m|=qL[Jv __builtin_expect(m!=0,0)J d5=0,r Yr Xj){Zn z=qL[Jv z)d5+=__builtin_popcountll(z),r=w*64+Vy(z);}z5[q]=NO;if(d5==1)mq.Z3{x+nt[r]+LS[s.zq*LK+r]+dp*Oc[r],D(q<<9|r)});M}z5[q]=x;x+=E 0.f,dp*ba)X x>mb[s.zq])mb[s.zq]=x;}F Q3=NO,mk[513]I c=0;c<=K;c++Q mb[c]<=NO)M VF x=VF{}+NO;Hm*nz=(Uv)nt;Lf+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q3=E Q3,mb[c]+mk[c]);}Hx&x:mq)Q3=E Q3,x.sc);Xy zw=qT/(1-x4);Zm xs=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,qT/16)));F f5=-1e20f;if(Q3<=-1e25f){qm=-1;Z;}B fa=[&]Qt q,F th,F*os,D*oi)AL{Kx[q];Y6 bs=z5[q],dp=t9-s.qf,tp=bs+E 0.f,dp*ba);Y6*p=LP[s.zq]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uv)p+dp*((Uv)p)[1];VI sl=((Wq*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(H VX*)s.b;wd=Yg(bb,ix)Wc Js wd[i]=((Yf*)s.b)[ix[i]]U m=y5((VI)(sc>th))&~y5(wd<<(31-(sl&31)));VB pb;Zz&pb,P8[
m],8);VI pv=Ys(pb,VI);VF a=Yg(sc,pv);VI b=Yg(sl|S(q<<9),pv);Zz os+o,&a,Kf;Zz oi+o,&b,Kf;o+=__builtin_popcount(m);}Z o;}I att=0;;att++,q3*=2){Y6 we=n*20<zw||att>4?-1e20f:Q3-q3;db.Xd(Zm(K+1)*(K+16)*3+64);F*lp=db.Ve;lp+=(-Qt)lp/4)&7;R c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Y6 w1=we-mb[c];Zu E2{F k;S r;}e[Ke U m=0;Hm*nz=(Uv)nt;if(mk[c]>w1)Lf+nz[i]I z=y5((VI)(y>E w1,-1e25f)));z;z&=z-1 J r=Vh(z);e[m++]={y[r],i*8+r};}Xc m>24)sort(e,e+m,[](H E2&a,H E2&b){Z a.k>b.k;});Yv R a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Kv<m;a+=8,lp+=24)Js{Yh u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Js lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 T n*20<zw){q3=60;Yw}pk Um;Kd os[1024];A D oi[1024]V0 q=xs/2;q<n;q+=xs Q z5[q]<=NO Wh m=fa(q,we,os,oi);Z6<m;Xx pk.Z3 os W2;}for(Zm q=xs/2;q<mq Y8;q+=xs)if(mq[q].sc>we)pk.Z3 mq[q].sc);Zm rk=zw/xs;if(pk Y8>rk+1){Qm+rk,Vt;f5=pk[rk];q3=E 4.,1.3*(Q3-f5)+1);Yw}if(we<=-1e19f){q3=60;Yw}}H Zm sx=2*Zm(zw)+64*(K+16)+1024;if(cs Y8<sx)cs.Xd(sx),ci.Xd(sx);Zm nc=0;B yf=[&]Qt to){pk.Xt cs.Zy,cs.Zy+nc);Qm+to,Vt;f5=pk[to];Zm m=0 V0 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f5;}nc=m;}Qk<n;q++Q z5[q]>NO)nc+=fa(q,f5,&cs[nc],&ci[nc]Jx J7);}Hx&x:mq)if(x.sc>f5){cs[nc]=x.sc;ci[nc++]=x.id;if(J7)T nc>1.25*zw+64)yf(zw);e5+=nc X!nc){qm=-1;Z Qa lg=8;Vk(1u<<lg)<nc*2)lg++;fz.Xt 1u<<lg,0);nx.Xd(nc);hk.Xd(nc);sk.Xd(nc);D m=0;Y6 t5=e7;F mx=NO V0 c=0;c<nc;c++){H D id=ci[c],r=id&511;Kx[id>>9];Yf j=ag[r]X pc[r]){Zn z Yr Xj)z|=pm[r][Jv z)M}Qf>&t=nx[m]I Xj)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];A H Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jw,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;R Xj)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jw;D x=h>>(64-lg),tg=h&255;Y6 v=s.v+LS[s.zq*LK+r]-cc*Q7*s.c4-t5;S at=-1 Zg;fz[x];x=(x+1)&((1u<<lg)-1)Q(fz[x]&255)!=tg)M D i=(fz[x]>>8)-1;H Qf>&o=nx[i];Yh e=o.zq==S(r)I Xj)e&=o.b[w]==t.b[w]X e){at=i;Yw}Xc at>=0){sw++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=E mx,v);M}t.v=v;t.c4=s.c4+qR[j];t.qf=s.qf-Q7;t.zq=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=E mx,v);fz[x]=++m<<8|tg T!m){qm=-1;Z;}x4=.7*x4+.3*L.75,1-Y(m)/nc)X m>1.1*qT+64){pk.Xt sk.Zy,sk.Zy+m);Qm+qT,Vt;F c=pk[qT];D o=0 Zg D Zr<m;Xx if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}f9+=m;nx.Xd(m);uk[k].Xt hk.Zy,hk.Zy+m);e7=mx;xg.Uh(nx)I j:G.kc[k])if(ca[G.Ud==j)ca[G.Le c=G.Zt;ca[c]=j;f6(LS+c*LK,L1[j],ag,K)T bd[k]Wf a=Yk;bc<WN>(G,k,xg);a=Yk-a;dh+=a;rs+=a;rw+=N-k-1;}}cx<WN>(xg);}Kq>Zx bc(xr&G,Ji,Zl<Qf>>&xg){Yf K=G.K;K4.mu,Ts=G.qO[Va;Y6*K5,*be=G.be+k*G.KS;Kd dl Xh U e9 Xh;Y0(e9,512,-1)U3 if(Qi<=k&&Jo>k)e9[G.Ud=j;R Vr++)dl[r]=e9[r]<0?0:ln[r]-ly[r]+e3*F(G.xt*(G.t4[e9[r]]+G.ro[e9[r]]));Uw sc(xg Y8);F Q3=NO Qk<xg Y8;q++Ki&s=xg[q];F x=s.v-cc*(s.c4-Ts)*s.qf+wbe*log(be[s.zq]+1e-30f)I e=Hg=s.b[e];b;b&=b-1)x+=dl[e*64+Vy(b)];sc[q]=x;Q3=E Q3,x)Jj ru=0;Kd fe Xh;Ut(fe,Ua fe);Ut(G.vc,Ua G.vc);G.t0=0 Qk<xg Y8;q++Wf w=jx*(sc[q]-Q3)X w<-12)M w=exp(w)Hp&s=xg[q];ru+=w;G.vc[s.zq]+=w;G.t0+=w*s.c4;R e=Hg=s.b[e];b;b&=b-1)fe[e*64+Vy(b)]+=w;}R Vr++)G.vc[r]/=ru;G.t0/=ru;Y0(G.zw,N,1.)U3 if(Jo<=k)G.Ko=0;X7 Qi<=k)G.Ko=E 0.,1-fe[G.Ud/ru);G.k0=k;G.nh=Wv dt=G.t0-G.qO[Va I m=Vi;m<=N;m++)G.qO[m]+=dt*Y(N-m)/(N-k-1.);G.b9(RR,RS,RT,ka);vs(G,Vi);}Kq>Zx cx(Zl<Qf>>&xg){Yu>id(xg Y8
)V0 Zr<id Y8;Xx id[i]=i;S kp=min<S>(id Y8,60);X2(id.Zy,id.Zy+kp-1,id.Qd,[&]Yz{Z xg[a].v>xg[b].v;});qm=vd=-1;R q=0;q<kp;q++){Yu>r(N);D c=id[q]I k=N;k--;){D x=uk[k][c];r[k]=x&511;c=x>>9 Jj g=0,e=0,t=0,co=ji;R Z5{Jk)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x5[r[k]];t+=qR[r[k]]Jj f=(jp+g)/(jp+100.*(Uf))*100*exp(-co*qw-Hn*e)X f>vd)vd=f,x8=r,dd=g;if(co<=qQ&&f>qm)qm=f,df=r;}}Zx go(xr&G,S qT){G.K<=128?ee<2>(G,qT):G.K<=256?ee<4>(G,qT):ee<8>(G,qT);}};A xr gd;A su bm;Wo rb(qc&xg,Y j9 Wf rc=tt;tt=0;Yu>p(N);Y9)p[i]=i;sort(p.Zy,p.Qd,[](W1 b J x=lo[a]+hi[a],y=lo[b]+hi[b]W6 x<y||(x==y&&a<b);});gd.q0(1/(jp+88.*(Uf))Jx gd.K>(gd.pr.Xl?.5:.3)*N Q!gd.pr.Xl||N<99)W j9*=.5;rc=.35;}bm.x9();gd.t6(p.Ve)C Q3=-1;H4<6;z6++Q z6){gd.t6(bm.x8.Ve);gd.k0=-1;Y0(gd.zw,N,1.);gd.f8(1/(jp+bm.dd));}gd.f7(20);gd.b9(z6?3:6,12,8,.6);bm.j9=z6?j9:0;R w=z6?30000:100;;w*=10){bm.go(gd,w)X!bm.x8.Xl||w>3000)Yw}if(bm.x8.Xl)Yw if(bm.qm>Q3){Q3=bm.qm;xg.x9(bm.df);qu(xg)T(z6&&Q3>0)||Yk>j9)Yw if(bm.qm<0)gd.mu*=1.5;}bm.uk Um X Q3>0)tt=rc;Z Q3>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=H0==nullptr;H Jg*tl=H0;Xy TL=tl?atof(tl):4.75;RNG zi(32769009469546ULL);ff();N U1;L0=zd();qQ=zd();Qv.Xd(N);qR.Xd(N);x5.Xd(N);dk.Xd(N);jp=0;Y9){Qv[i]=wu();qR[i]=zd();x5[i]=zd();dk[i]=zd();jp+=Qv[i];ji+=x5[i]*L0+qR[i]*dk[i];}SR.Xt(Zm)N*N,0)J8=L vh(),100000u)J8|=L vh(),1000u)<<17;S qP U1;xv.Xt N,{});kh.Xt N,{})I e=0;e<qP;e++U2 U1-1,v U1-1;xv[u].Z3 v);kh[v].Z3 u);}lo.Xd(N);hi.Xd(N);Y9){lo[i]U1-1;hi[i]U1-1;}qB=jp+100.0*(Uf);qw=Uy/Q5)qQ;jz();Y9)yh[i]={S(qR W2,Qs}C wf Yr a=0;a<N;a++Wf m Yr b=0;b<N;b++)m=E m,sv(K6);wf+=m;}vv=E Uy,jp+0.7*wf)Ka Ww)Kh=(Jd);c7=.15;ux();jj(Uy/vv);z3();Yu>c5=ko([](S,Ks us(v);}Jx c5.Xl||!xh(c5)){Zl<Jg>nd(N,0);c5 Um;fg(nd,0,&c5)T!xh(c5))Z 1;qc xg;xg.x9(c5);qu(xg)X N>=2 Q N>=12&&!rb(xg,TL*.5))for(;xg.za>qQ&&Yk<TL*.9;){qc a=xg;ub(a,zi,L TL*.96,Yk+TL*.065)Jx a.za<xg.za)xg=a;}{S um=0;U8)um+=hi[i]-lo[i];zx.xx=um>.26*N*N&&qP<2*N;R r=N<150?4:1;r;r--Wf t=Yk;wq.n=0;wq.qp=wq.q0;cg(xg,zi,t+(TL*.95-t)/r);}xg=Jr?xg:jk;if(N>=50&&!Jr Q wq.n)wq.uh(xg,L TL*.985,Yk+TL*0.05));}Xc!Jr)xg=jk;ct(xg,TL*0.994);}B&kc=Jr?xg.p:jk.p;string e1;R Z5{e1+=to_string(kc[zz?Uf-k:k]+1);e1+=Vi<N?' ':'\n';}fputs(e1.c_str(),stdout)W6 0;}
