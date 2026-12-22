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
AI VI qx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fu(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned y6(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nf(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned hd(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int nd(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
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
#define Z7 )Z Zo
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
#define Yk R k
#define Yl -numeric_limits<Y>::infinity()
#define Ym alignas(32
#define Yn s.PP
#define Yo s.q4
#define Yp elapsed()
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
#define X5 qg.qr[u]
#define X6 Yo[v]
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
#define Vu zi.qr()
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
#define Ub Yk=a;k
#define Uc I k=0;k
#define Ud Zt]
#define Ue qr()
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
#define U9 ]X v<0 Z7
#define Wa u1[v][Xg(L nr[v]
#define Wb >>16
#define Wc ;}Yv
#define Wd lo[v]
#define We ze(0,Uf)
#define Wf ;}Zx
#define Wg )M S
#define Wh Yk=0;k
#define Wi s,zi,m
#define Wj xl(s,m,1,qf)
#define Wk v=0;Yx'9')v=v*10
#define Wl x=V[p1],y=V[p2
#define Wm A Yh
#define Wn Z7 S
#define Wo H VI
#define Wp xu.qz
#define Wq hi[u]
#define Wr Yo[u]
#define Ws Yi[b]-Yi[a]
#define Wt Yn[b]-Yn[a]
#define Wu ){Y
#define Wv 0;Y
#define Ww R Vc v++
#define Wx Ur,q3-1)){jg.yz
#define Wy Yz{Z(a<0||b<0)
#define Wz H Zj qP=524287u;m.pl=U5 n1&qP
#define W0 ;Z
#define W1 -Yi
#define W2 S a,S
#define W3 [i])
#define W4 KS)*p;v
#define W5 Ui+38*L.01,X3)
#define W6 first
#define W7 R Z1
#define W8 -Yn
#define W9 ;memmove
#define Qa ;}S
#define Qb (Zj)
#define Qc H Yu>
#define Qd end()
#define Qe Ym)F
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
#define Qs S(x5 W3,X0(lo W3,X0(hi W3
#define Qt (Zm
#define Qu v1[Xg(xe)]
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
#define Jb qt m X!jt(Wi)Uk d=xl(s
#define Jc X t>qy)Yw Y q0=(t-q2)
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
#define Jn w.q1
#define Jo hi[j]
#define Jp Uj=0;j
#define Jq *(VI*)
#define Jr jk.p.Xl
#define Js Z6<8;Xx
#define Jt y==x||y==x+1
#define Ju vz[x]+vf[y]-
#define Jv w]&~s.b[w]X
#define Jw 0xD6E8FEB86659FD93ull
#define Jx )X
#define Jy ==0
#define Jz true;
#define J0 ++J
#define J1 +=8){VF
#define J2 w.zg(m)
#define J3 SR[Qt)a*N+b]
#define J4 M if(!xh(Xv)M xf(Xv
#define J5 Z9 J Yy=X1,dy=b-a,dz
#define J6 pl+=U5 t&Xo+(z&Xo)-U5
#define J7 nc>2*Zm(zw)+256)yg(zw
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
#define Kx H Qf>&s=xp
#define Ky w=0;w<W;w++
#define Kz a=0,b=0,c=0
#define K0 Z7 V2=2;O=a;Vv=b;X1
#define K1 56&15)<v0&&na)u=xx[(
#define K2 &](VI q)AL{VI x=qx(qJ
#define K3 W0(Ju(q&Yt*Ug+(q Vd)
#define K4 Y6 cc=G.xt*qw/G.j5*G
#define K5 ly=&e8[Qw,*ln=&rx[Qw
#define K6 a,b)
#define K7 [n++]
#define K8 jd[u]
#define K9 Vg-1]
#define Ha i,j)
#define Hb (q5&8191)Jy
#define Hc s.ze(O,X1)
#define Hd ++z6){U8 Wu qm=-1e6
#define He 0;r<2;r++){H X8 sh
#define Hf if(Kl==j)Kl=qH,rt(Zt
#define Hg 0;e<WN;e++)for(Zn b
#define Hh U5 o1&qP)+(o2&qP)+(o3
#define Hi J6 l&Xo+(h&Xo);m.Qq
#define Hj v=ky[u][Xg(Kf]Xr;if
#define Hk Q2 x=Vg],y=V[j];D
#define Hl i,Kf;a=sp(a)*F(occ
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
#define Hw jx&&q0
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
#define Lb Qx{Wo qG=Jq(ci+t),qK
#define Lc AL{Yf i=ci[q],j=cj
#define Ld if(Kk==j)Kk=qH,Ut(qP
#define Le Ud=Km;Uj:G.in[k]J
#define Lf Z6<n8;Xx{VF y=l[i]
#define Lg [i]-vz[j]:qo[Vp-vf
#define Lh ;Zj l=sr(x,v),h=sr
#define Li sr(y,v);m.Hi+(h U4
#define Lj Hq=ns;t&7;t++)ci[t
#define Lk Jq(cj+t),K=Jq(ck+t
#define Ll jw+xl(s,h,1,qf)+k7
#define Lm s);z3();mf(qe);zr(
Zu RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Ue{s^=s<<13;s^=s>>7;s^=s<<17;Z s Jj uni(){Z(Ue>>11)*(Uy/9007199254740992.0)Qa qh(S n){Z(S)(((Ue V3*(Zn)Qb n)V3;}};Q4<Jg>IN;A Zm IP=0;Xe fh(){IN.Xd(1<<22);Zm jc=0 Zg;;Q jc==IN Y8)IN.Xd(IN Y8*2);Zm r=fread(IN.Ve+jc,1,IN Y8-jc,stdin)X r==0)Yw jc+=r;}IN.Xd(jc);IN.Z3 0);}Xe uq(){Vk IN[IP]&&(Vo' '||Vo'\n'||Vo'\r'||Vo'\t'||Vo'\v'||Vo'\f'))IP++;}A ll zd(){uq();ll Wk+Vf;Z v;}A Zj vi(){uq();Zj Wk+Qb Vf;v*=1000;if(Vo'.'){IP++;Zj zj=100;Yx'9'){v+=zj*Qb Vf;zj/=10;}}Z v;}Xf wu(){uq()C Wk+Vf X Vo'.'){IP++C f=0.1;Yx'9'){v+=Vf*f;f*=0.1;}}Z v;}Xk N;A ll L0,qQ;Q4<Y>Qv;Q4<ll>qR,x5,dn;Q4<Zj>SR;Q4<Yu>>xv,kh;A Yu>lo,hi;Xf jp,qB;Y2 Zj sr Wy?0u:J3;}J9 sv Wy?0.0:Q5)(J3&0x1FFFFu)*0.001;}J9 rv Wy?0.0:Q5)(J3 U4*0.001;}J9 wh(Y G){Z qB==0?0.0:log(E jp+G,1e-12));}Xf qw=Uy;J9 wi(Y G,Y qn,Y dG Q qB==0)Z 0.0;if(qn>Uy||jp+G+dG<Uy)Z wh(G+dG)-wh(G)C x=dG*qn;if(x>=0.05||x<=-0.05)Z wh(G+dG)-wh(G)W0 x*(Uy-x*(0.5-x*(Uy/3.0-x*0.25)));}J9 ur(Y z Wu zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t wv=(int32_t)(12102203.0f*(F)zc+1064986823.0f);F r;Zz&r,&wv,sizeof r)C v=z>-20.0?Q5)r:0.0;Z z>=0.0?Uy:v;}Wm zz;A ll ji;A ll jq(Qc&p){ll s1=0,c=ji;R a:p){c+=x5[a]*s1;s1+=qR[a];}Z c;}Xe yh(Qc&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk=0;Vi<N Vl{Zj v=SR[Qt)Us*N+p[Va];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xe dq(Qc&p,Y&G,Y&qH){ll Gi,Ei;yh(p,Gi,Ei);G=(Qo;}Xf ds(Qc&p Wu G,qH;dq(p,G,qH)W0 wh(G)-Q5)jq(p)/Q5)qQ-0.002*qH;}Wm xg(Qc&p Q(S)p Y8!=N Z7 Yu>q4(N,-1)I Z5{if(Us<0||Us>=N||q4[Us]!=-1 Z7 q4[Us]=k;}W7{if(q4[u]<Qg||q4[u]>Wq Z7 R U7)if(q4[u]>=q4[v]Z7}Yc}Zu rz{S o,p;X0 e,l;};A rz yl P;A Yu>ps;Xk ki=0;Q4<Zn>kj,kb;Vz ww Yz{Z(kj[Qt)a*ki+(b>>6)]>>(b&63))&1ULL;}Vz wx Yz{H Zn*da=&kb[Qt)a*ki],*ab=&kj[Qt)b*ki]I w=0;w<ki;++w)if(da[w]&ab[w])Yc Z Zo}Vz pw Yz{Z a!=b&&!ww(K6&&E lo[a]+1,lo[b])<=L hi[a]+1,hi[b])&&!wx(K6;}CW Xe jz(){Yu>kk(N,0)Ka R U7)kk[v]++;ps Um;Yu>st;W7 if(!kk[u])st.Z3 u);Vk!st.Xl U2=st.back();st.pop_back();ps.Z3 u)I U7)if(--kk[v]Jy)st.Z3 v)Qa W=(N+63)/64;ki=W;Zl<Zn>wy(Qt)N*W,0),c8(Qt)N*W,0)I La[i]I U7){wy[Qt)u*W+v/64]|=Jh(v%64)I Ky)wy[Qt)u*W+w]|=wy[Qt)v*W+w];}}Y9 J v=ps[i]I u:kh[v]){c8[Qt)v*W+u/64]|=Jh(u%64)I Ky)c8[Qt)v*W+w]|=c8[Qt)u*W+w];}}kj=c8;kb=wy;B ym=[&](H Zl<Zn>&bs,Kb){Yu>kc;R Ky){Zn x=bs[Qt)u*W+w];Vk x J b=Vy(x);kc.Z3 w*64+b);x&=x-1;}}Z kc;}I round=0;round<4;round++){Yh jr=Zo R La[i];Yu>d=ym(wy,u)X d.Xl)M Yu>hs;R v:d)hs.Z3 U6);sort(hs.Zy,hs.Qd)U qm=Wq V0 k=0;k<hs Y8 Vl qm=L qm,hs[k]-(S)(Vi)Jx qm<Wq){Wq=qm;jr=Jz}}Y9 J v=ps[i];Yu>a=ym(c8,v)X a.Xl)M Yu>ls;R u:a)ls.Z3 Qg);sort(ls.rbegin(),ls.rend())U qm=Wd V0 k=0;k<ls Y8 Vl qm=E qm,ls[k]+(S)(Vi)Jx qm>Wd){Wd=qm;jr=Jz}Xc!jr)Yw}}Wm fi(H Zl<Jg>&kl,S q2,Yu>*kc=nullptr){Yu>kk(N,0)Ka if(!kl[u])R U7)kk[v]++;Zl<Yu>>us(N+1);priority_queue<H1>,Zl<H1>>,greater<H1>>>py;B yo=Xb v,Ji Q Wd<=k)py.push({U6,v});Yv us[Wd].Z3 v);}Ka if(!kl[u]&&kk[u]Jy)yo(u,q2)I k=q2;k<N Vl{R v:us[k])py.push({U6,v});us[k]Um X py.Xl Z7 B[h,v]=py.Q3();py.pop(Jx h<k Z7 if(kc)kc->Z3 v)I w:xv[v])if(--kk[w]Jy)yo(w,Vi);}Yc}V4<class wz,class dw>A Yu>vu(wz km,dw dx){Yu>kn(N),bh(N),w0;Zl<Jg>kl(N)I Vc++v){kn[v]=kh[v]Y8;++bh[U6];}Wh<N;++k J ql=0,w1=k Zg;w1<N;++w1){ql+=bh[w1]X ql>=w1-Vi)Yw}S qm=-1,zq=k?w0.back():-1;Y zm=Yl I Vc++v Q kl[v]||kn[v]||Wd>k||U6>w1||U6<k Uk x=km(zq,v)X x>zm){qm=v;zm=x;}Xc qm<0)Z{};w0.Z3 qm);kl[qm]=1;--bh[hi[qm]]I v:xv[qm])--kn[v];dx(qm);}Z w0;
}A Yu>ko(H function<Y(S,S)>&km){Z vu(km,[](S){});}A Yu>vv(Qc&fj){Yu>pz(N)I Z5 pz[fj[k]]=k;Z ko(Xb,Ks-Q5)pz[v];});}Xf vw=Uy;J9 s2 Yz{Z sv(K6-0.002*vw*rv(K6;}Xf ut(Ks qR[v]Jy?1e18:Q5)x5[v]/Q5)qR[v];}HX A Zj qd Kc;Ym)Xk fk P Xh;Kd yp;Zu r3{S v;r3(ll x=0):v(S(x)){}operator ll()Q6 v;}Hs qc{Yu>p,q4;r3 PO[Ke,PP[Ke;Zj zu Xh={}U lw Xh={};ll za=0,Gi=0,Ei=Wv G=0,qH=0,qn=Uy;Zx kq(){G=(Qo;qn=(jp+G>=Uy)?(Uy/(jp+G)):2.0 Wf x9(Qc&r4){p=r4;q4.Xt N,0);We;za=jq(p);yh(p,Gi,Ei);kq()Wf ze(W2 c){Ub<=c Vl{q4[Us]=k;PO[Va=PO[k]+qR[Us];PP[Va=PP[k]+x5[Us];}Yk=E a-1,0);k<=c Vl uu(k)Wf uu(Ji U2=Us U v=Vi<N?p[Va:N;zu[u]=v<N?Kh:0;lw[u]=X0(fk[X4)Jj qE()Q6 wh(G)-Q5)za*qw-0.002*qH Qa at(Ji)Q6(k<0||k>=N)?-1:Us;}Hs qt{S xd=0,Kz,pl=0,pn=0,j=0;ll dC=0;};Y2 Zj uv Yz{Z a<0||b<0?0u:qd[a][b]Q1 z2(Yb,Qz J Yy=X1;S pa=Xp(a-1),x1=V[a],xb=V[b-1],y1=V[b],yc=Ht],nc=Xp(c+1);Zj o1=uv(pa,x1),o2=uv(xb,y1),o3=uv(yc,nc),n1=uv(pa,y1),n2=uv(yc,x1),n3=uv(xb,nc);Wz)+(n2&qP)+(n3&qP))-Hh&qP)Jf Qp);ll OA=Ws,PA=Wt,OB=Yi[c+1]W1[b],PB=Yn[c+1]W8[b];V6=OB*PA-OA*PB;}Vz qk(J5=c-b+1;if(dy<=dz){Ub<b Vl R y:xv[Xm]J q=Yo[y]X q>=b&&q<=c Z7}}Yv{Yk=b;k<=c Vl R x:kh[Xm]J q=Yo[x]X q>=a&&q<b Z7}}Yc}Vz vg(J5=c-b+1;Ub<b Vl Jk+dz>hi[Xm]Z7 Yk=b;k<=c Vl Jk-dy<lo[Xm]Z7 Z qk(Xv Q1 uw(Ya J*p=V.Ve+O,x=Vv-O,y=Ul-Vv,t P X x<y){Zz t,p,Y1*x)W9(p,p+x,Y1*y);Zz p+y,t,Y1*x)Wc{Zz t,p+x,Y1*y)W9(p+y,p,Y1*x);Zz p,t,Y1*y);}Hc Q1 wj(Yb,Qz Ql;S Wl],a=Xp(p1-1),b=V[p1+1],c=V[p2-1],d=Xp(p2+1);Zj o1=uv(a,x),o2=uv(x,b),o3=uv(c,y),o4=uv(y,d),n1=uv(a,y),n2=uv(y,b),n3=uv(c,x),n4=uv(x,d);Wz)+(n2&qP)+(n3&qP)+(n4&qP))-Hh&qP)+(o4&qP)Jf Xi+(n4 Qp+(o4 Xi);ll OM=Yi[p2]W1[p1+1],PM=Yn[p2]W8[p1+1];V6=(qR[y]-qR[x])*PM+qR[y]*x5[x]+OM*x5[x]-qR[x]*x5[y]-OM*x5[y];}Vz xw(Z9 Ql,Wl]I z:xv[x]J q=Yo[z]X q>p1&&q<=p2 Z7}R z:kh[y]J q=Yo[z]X q>=p1&&q<p2 Z7}Yc}Vz vx(Z9 Ql,Wl]X hi[x]<p2||lo[y]>p1 Z7 Z xw(Xv Q1 wk(Ya){Uh(V[O],V[X1]);Hc;}Y2 S p3(RNG&zi Q N<=1)Z 1;Zn r=Vu;Zj r5=Qb(r V3,r6=Qb r;S lim=(r6<3435973837u)?L Uf,12):(Uf)W0 1+Q8)r5*Qb lim)V3;}Q4<Yu>>q7;A Yu>vy,jd;Xf vz P,vf P,qo Kc,je,ux,kr;Xk q3;Xf bi Kc,c9;A ll d3 Kc;Xk d4 P,w2 P;Xe uy(){W7{S l=0,n=0;ll a P;Ww)if(u!=v Q ww(Qh||U6<=Qg)++l;X7!ww(v,u)&&Wd<Wq)a K7=qR[v]*x5[u]-qR[u]*x5[v];}sort(a,a+n);ll*p=d3[u];p[l]=0;Wh<n;++k)p[l+Va=p[l+k]+a[k]U x=d4[u]=E l,Qg),y=w2[u]=L l+n,Wq);ll z5=*min_element(p+x,p+y+1)I k=x;k<=y Vl Us-=z5;}W7 Ww J l=E d4[u],d4[v]-1),r=L w2[u],w2[v]-1)X l>r){bi[X4=1e5;M}B f=Xb k){Z d3[u][k]+d3[v][Va;};Vk l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yv r=m;}bi[X4=qw*f(l);}}Xe jj(Y t){je=.72;ux=.55;kr=.48;q3=4;R u=0;u<N;++u)R Vc++v)qo[X4=pw(Qh?sv(Qh*t-Hn*rv(Qh-c9*bi[X4:-1e9;H4<q3;Hd,V5=qm;R Z0++j Wu q=z6%2?qo[j]Lg[j]X q>qm)V5=qm,qm=q;X7 q>V5)V5=q T qm<-10)qm=0;if(V5<-10)V5=qm;Y&x=z6%2?vf[i]:vz[i];x=.55*x+.45*(ux*V5+(1-ux)*qm);}}}Xe js(Yb){H4<2;Hd;R Z0++j Q Yo[z6%2?i:j]==1+Yo[z6%2?j:i]Uk q=z6%2?qo[j]Lg[j];qm=E q,qm)T qm<-10 Uk&x=z6%2?vf[i]:vz[i];x=(x+qm)*.5;}}}Xe z3(){q7.Xt N,{}Vs++a Ki&ja=q7[a]I b=0;b<N;++b)if(pw(K6)ja.Z3 b)U ql=L 24,S(ja Y8));partial_sort(ja.Zy,ja.Zy+ql,ja.Qd,Xb x,S y){Z qo[a][x]-je*vf[x]>qo[a][y]-je*vf[y];});ja.Xd(ql);}vy.Xt(Zm)N*24,0);jd.Xt N,0 Vs++a){jd[a]=(S)q7[a]Y8;Ho(q7[a].Zy,q7[a].Qd,vy.Zy+Qt)a*24);}}Zu p4{S qr P[16];D Jg ga P[16][16],x6 P[16];Zx vj(){Y9)Jp<ql;j J0 n=0;Wh<ql Vl if(qr[i][k]>=0&&qr[i][k]!=qr[Vp)ga[Vp K7=k;x6[Vp=n;}}S p5(S i,S j,D p6 J n=x6[Vp;Z n?ga[Vp[(p6*n)>>8]:j Qa ql=0,qj=Wv kd[16
]{};Zx d5(Yb,Y ks Q ql==16 J bj=0,d6=-1,w3=Jl r7[16]{}Uc<Uf;++k Ki ja=qr[Xm]Ku<16;j++)r7[j]+=ja[j]==V[Va;}Z6<16;i++Q r7[i]>d6)d6=r7[i],bj=i;if(kd[i]<kd[w3])w3=i;}qj=d6*10>=N*9?bj:w3;if(ks<kd[qj])Z;}kd[qj]=ks;U8)qr[Vg]][qj]=Xp(i+1);qj=(qj+1)&15;ql=L ql+1,16);vj();}};A p4 qg;Xk zb P,zf P;Xk p7 P,xx P,na;Xk gb,v0;Xf gc,yq;Xe j2(V7&zi Q N<4)Z;Xf ev P,w4 P;Z6+1<N;++i J a=Vg],b=Vg+1];ev[i]=sv(K6 Vw(K6 U w5 Yr j=0;j<Xq;j++)w5+=qg.qr[a][j]==b;p7[a]=w5;ev[i]+=gc*(Ui+40*X3)*w5/16.;w4[i]=ev[i];}na=0;p7[V.back()]Yr Zp if(p7[j]<gb)xx[na++]=j;S gf=((Uf)*58)/100;X2(w4,w4+gf,w4+(Uf))C thr=w4[gf]U q2=0;U8 Q i+1==N||ev[i]<thr||i-q2+1>=16||!Vn(16)){Yk=q2;k<=i;++k){zb[Xm]=i-Vi;zf[Xm]=k-q2+1;}q2=i+1;}}}Xk v1 P,xe=0;Xf yr P;Xe kt(Yb){A pair<Y,S>xa P;S n=0;Yk=0;Vi<N;++k J a=Xm,b=V[Va C v=sv(K6 Vw(K6;xa K7={v-E v,yr[a])-kr*vf[b],a};}xe=E 1,L n,N/10));X2(xa,xa+xe-1,xa+n);Z6<xe;++i)v1[i]=xa[i].V5;}Wm jt(V7&zi,Qz,D qe=0){Zn r0=Vu;Zj b0=Qb(r0 V3,b1=Qb r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Q8)b1*Qb N)V3,y;{Yf xb=Yo[v1[((b1 Wb)*Qb xe)Wb]],s3=-(S)((xe!=0)&((b1&0xFFFFu)<16384u));x=(xb&s3)|(x&~s3);}Yf px=V[x];H Zj cs=L qe?qe:24u,Qb jd[px]);Zn r1=Vu U v2=0;if(qe Hy&&(r1 V3<1073741824u J v=qg.qr[px][Vn(Xq)U9 y=X6;}X7!cs||Qb(r1 V3<687194767u)y=Q8)Qb r1*Qb N)V3;Yv{Zj k1=1u+Qb(((Zn)Qb r1*cs)V3 U ys=vy[Qt)px*24+Vn((S)k1)];y=Yo[ys&0xFFFF];v2=ys Wb T Jt Z7 Zn r2=Vu U r8=(qe||Qb(r2 V3<2576980378u)?L 6,N):N;S j3=1+Q8)Qb r2*Qb r8)V3 Hu lt=x<y;Yh sd=(r2&1ULL)!=0;if(v2&&((r2>>40)&3ULL))sd=(v2==2)X qe&&((r2>>42)&7ULL)<3ULL J r9=sd?zb[V[y]]:zf[px];j3=r9 Qa a1=sd?x+1:E 0,x-j3+1),b1p=sd?y:x+1,c1=sd?L Uf,y+j3-1):y-1;S b2=sd?L x,y+j3):E y+1,x-j3+1);V2=0;O=lt?a1:y;Vv=lt?b1p:b2;X1=lt?c1:x;z2(Xv;Yc}if(N>=3&&b1<1073741824u J p1=Vn(N),d=1+p3(zi),p2=p1+d;if(p2>=N Z7 V2=1;O=p1;X1=p2;Vv=-1;wj(Xv;Yc}Zj rl=Qb(Vu V3 U jc=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jc=4+Vn(5)U d=p3(zi),i=Vn(N)Hu fw=(Vu&1ULL)!=0;V2=0;O=fw?i:i-d;Vv=fw?i+jc:i;X1=fw?i+jc+d-1:i+jc-1;if(O<0||Vv<=O||X1<Vv||X1>=N Z7 z2(Xv;Yc}Vz hc(V7&zi,Qz,S j7,S p8){Zn r=Vu U x=Vn(N),y X(r&7)<2&&xe)x=Yo[v1[Vn(xe)]]U u=V[x]X(r&24)&&K8)y=Yo[vy[24*u+Vn(1+Vn(L 12,K8)))]Xr];X7(r&Kf Hy J v=X5[Vn(Xq)U9 y=X6 Wc y=Vn(N)X Jt Wn a=L x+1,y),c=E x+1,y)U p=1+Vn(j7),q=1+Vn(j7)X(r&192)Jy)p=zb[V[y]],q=zf[u]X((r>>12)&15)<(D)p8)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wc b=a+p,d=c+q;if(a<0||b>=c||d>N K0=d-1;m.j=c;B bk=Vq J x=Xp(i-1),y=Xp(j-1),v=Xp(i),w=Xp(j)Lh(y,w),t=sr(x,w),z=Li);};bk(a,c);bk(b,d);V6=(Yi[d]W1[b])*(Yn[c]W8[a])-(Yn[d]W8[b])*(Yi[c]W1[a]);Yc}Vz p9(Z9 Qn;Ub<b Vl R v:xv[Xm])if(X6>=b&&X6<d Z7 Yk=c;k<d Vl R v:kh[Xm])if(X6>=b&&X6<c Z7 Yc}Vz w6(Z9 Qn;Ub<b Vl Jk+d-b>hi[Xm]Z7 Yk=c;k<d Vl Jk+a-c<lo[Xm]Wn xs=d-c-(b-a)X xs)Yk=b;k<c Vl Jk+xs<lo[Xm]||k+xs>hi[Xm]Z7 Z p9(Xv;}Xe wl(Ya Qn;S ua P;B p=V.Ve;Ho(p+a,p+b,ua);Ho(p+c,p+d,Kw)W9(p+a+(d-c),p+b,(c-b)*Y1);Ho(ua,Kw,p+d-(b-a));Ho(Kw,Kw+(d-c),p+a);s.ze(a,d-1);}Vz xh(Z9){Z V2==2?w6(Xv:V2==0?vg(Xv:vx(Xv Q1 xf(Ya Q V2==2)wl(Xv;X7 V2==0)uw(Xv;Yv wk(Xv;Uq);}J9 xl(Z9,S w7,Y qf=Uy Q w7==0)Z-Q5)V6*qw;Xy v=wi(s.G,X3,Q5)m.pl*0.001)-qf*Q5)V6*qw-Q5)Q0*2e-6;Z(Uu+V6>qQ&&V6>0)?Yl:v;}Xf uz(V7&zi,S w7 Wu fl=Jl d7 Yr it=0;it<4000&&d7<600;it++){Jb,m,w7)X d<0&&isfinite(d)){fl+=-d;d7++;}}Z d7?(fl/d7)/0.9:1e-6;}A qc jk;Xf ku=Yl;Xe qu(Yb Q Uu>qQ)Z;Y f=s.qE(Jx f>ku){ku=f;jk=s;}}Xe ub(Z4,RNG&zi,Y qy){qc kv=s;Y T0=uz
(s,zi,0),qO=T0,zn=Uy/qO,q2=Yp Zg long it=0;Uu>qQ;it++Q(it&255)Jy Wu t=Yp Jc/E 1e-9,qy-q2);qO=T0*pow(1e-4,q0);zn=Uy/qO;}Jb,m,0)X d<0&&zi.uni()>=ur(d*zn))J4 X Uu<kv.za)kv=s;}s=std::move(kv);}Zu qb{V8 qp=1000000;Yh zv=Zo S qz=0,q1 P={},qN[Ke,zk P;Ym)X0 w8[528]{},w9[528]{},qo[528]{},d8[32],d9[32];Zx nb(W2 e){R g=a>>4;g<=(e-1)>>4;g++)d8[g]=nd(*Uz(w8+16*g)),d9[g]=nd(*Uz(w9+16*g))Wf ne(Yb){Wh<N;++k J&w=zk[Xm];w=Xw w+(qN[k]?2:-1),4,20);}x9(s)Uc<N;++k)q1[Va=q1[k]+qN[k];qz=q1[N];}Xk qv(S v,Ji){Z E{0,Wd-k,k-U6})Wf ke(Yb,Ji J v=Xm;w8[k]=Wd-k;w9[k]=k-U6;qo[k]=zk[v];qN[k]=qo[k]*qv(v,k)Wf x9(Yb){Wh<N;++k)ke(s,k)I k=N;k<528 Vl w8[k]=w9[k]=-9999;R g=0;g<32;g++)d8[g]=d9[g]=-9999;nb(0,N)Qa zg(H Qz)Q6 qz?q1[Ul]-q1[O]:0 Qa fm(W2 e,S sh)H{S z=0;Ub<e Vl{Yf d=E{0,w8[k]-sh,w9[k]+sh}Jx d>8)Z qp;z+=d*qo[k];}Z z Qa v3(W2 b,S e)H{A H VH id=Qr,7,8,9,10,11,12,13,14,15};D wm[2][2]={}I r=He=r?a-b:e-b,z7=r?b:a,to=r?e:b,g0=z7>>4,g1=(to-1)>>4,i0=(z7+15)>>4,i1=to>>4;R h=g0>>4;h<=g1>>4;h++){VH x=(Uz d8)[h]-sh,y=(Uz d9)[h]+sh;x=x>y?x:y;H VH q=id+X8(h*16)X!nf((x>8)&(q>=i0)&(q<i1)))Z qp;wm[r][h]=hd((x>0)&(q>=g0)&(q<=g1));}Xc!(wm[0][0]|wm[0][1]|wm[1][0]|wm[1][1]))Z 0;VH fl{},s4{}I r=He=r?a-b:e-b,z7=r?b:a,to=r?e:b;R h=0;h<2;h++)for(D f=wm[r][h];f;f&=f-1,H8 g=h*16+(Vh(f)>>1);H VH k=id+X8(g*16);VH u=(Uz w8)[g]-sh,v=(Uz w9)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=z7)&(k<to)?u:(VH){};s4|=u>8;fl+=u*(Uz qo)[g];}Xc!nf(s4))Z qp;VI t=((VI)fl<<16 Wb)+((VI)fl Wb)W0 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}V4<class ng>S xq(Z9,S kw,ng)H{if(zv)Z 0;H Yd=X1,j=m.j,d=c+1;S z;if(V2==2){z=0;Yf t[3][3]={{a,b,d-b},{j,d,a-j},{b,j,d-j-b+a}}Zg B&q:t){Yf x=fm(q[0],q[1],q[2]Jx x==qp)Z x;z+=x;}Z z-kw T V2 J Vb[c],u=qv(x,c),v=qv(y,a)X E Qh>8)Z qp;Z qo[a]*u+qo[c]*v-qN[a]-qN[c]T w9[a]+c-b+1>8||w8[b]+b-a>8)Z qp;z=v3(a,b,d)W0 z==qp?z:z-kw Wf jl(Z9,S q6 Q zv)Z;Yf bl=qz;qz+=q6;Yf a=O,c=X1;if(V2==1){ke(s,a);ke(s,c)Wc Ub<=c;++k)ke(s,k);nb(a,c+1)X qz){Yk=bl?a:0;k<=(bl?c:Uf);++k)q1[Va=q1[k]+qN[k]X bl&&q6)Yk=c+2;k<=N Vl q1[k]+=q6;}}};Xf gg;A Xy uc=0.253,gh=1.29,u0=1.16;A Xy he=2.4;Xe mc(Yb,Kb J i=Wr,ql=Wv r=1./(W5)C xa[24],zj=0.002+100.0*X3;S*ja=vy.Ve+24*u;R v:q7[u]J j=X6,p=Xp(j-1)C uu=sv(Qh Vw(Qh,hf=sv(p,v)Vw(p,v)U dv=V9(v,i+(i<j)),du=V9(u,j-(i<j));ll rh,ri;if(i<j){ll om=Yi[j]W1[i+1],pm=Yn[j]W8[i+1];rh=qR[v]*pm-x5[v]*om;ri=om*x5[u]-pm*qR[u]Wc{ll om1=Yi[i+1]W1[j+1],pm1=Yn[i+1]W8[j+1],om2=Yi[i]W1[j],pm2=Yn[i]W8[j];rh=om1*x5[v]-pm1*qR[v];ri=qR[u]*pm2-x5[u]*om2 Jj gi=zj*L 0.5,0.06*dv)+Xw 0.65*Y(rh)H9)C gj=zj*L 0.5,0.06*du)+Xw 0.65*Y(ri)H9)U ys=((gi<=gj?2:1)<<16)|v;Y yt=p<0?0:hf-vz[p]C zm=uu-gg*bi[X4-kr*yt-(1-kr)*vf[v]*je-L gi,gj)-zj*(0.25*abs(i-j)/N)X p>=0)zm-=yq*zj*(p7[p]/16.0)X v==q7[u].front())zm+=.35*zj;Y z=uu*r,s5=z-(vf[v]+vz[u])*r,di=abs(i+1-j),hg=r*bi[X4 C pu=ri*(r*qw),pv=rh*(r*qw)C kx=Xw L pu+.1*du,pv+.1*dv),-1.,3.)C xu=.29*L 8.,.2*L du,dv))-.74*Jm.2*du)-.54*Jm.2*dv)C xy=1.9*z+3.02*s5-1.16*E 0.,s5)-1.18*yt*r-1.37*Jm hg);xy+=xu-.4*L 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q7[u].front());xy-=gh*(p>=0?p7[p]/16.:0.);xy-=u0*(.39*Xw pu,-1.,3.)+.25*Xw pv,-1.,3.)-.24*Xw L pu,pv),-1.,2.)+.71*kx+.51*Xw kx,0.,2.));zm=(1.-uc)*zm*(r*4.9)+uc*xy-he*(i+1==j)U k=ql++;Vk k&&xa[k-1]<zm){xa[k]=xa[k-1];ja[k]=ja[k-1];--k;}xa[k]=zm;ja[k]=ys;}}Xf ju(Yb Wu fl=0.0;R Vc++v)fl+=abs(Y(qR[v])*Yn[N]-Y(x5[v])*Yi[N])*qw;Z Xw 0.003*N/(fl+0.1),0.45,4.0);}Xk ky P[32],md[25][32];Xe me
(Kb,D sh J cs=L sh,(D)K8);Z6<32;++i J h=md[cs][i];ky[u][i]=cs?vy[u*24+h]:u;}}Xe mf(D sh){Z6<=N;Xx qd[i][N]=qd[N][i]=0;Yk=1;k<=24;++k Wu gk=0,g=Jl j Yr i=1;i<=k;++i)g+=Uy/i;Z6<k;++i){gk+=g/k;g-=Uy/(i+1);Vk j<32&&(j+.5)<32*gk)md[k][j++]=i;}}R u=0;u<N;++u){me(u,sh)I Vc++v)Kh=(Jd);}}Xk mg=2,hh=6,mh=3;Vz gl(V7&zi,Qz){Zn r=Vu U u=U5 Zn(Zj(r))*N)V3 X S(r>>K1(r Wb Xr)*na)Wb];X7(r&3)Jy&&xe)u=v1[((r Wb Xr)*xe)Wb]U id=0,x=Wr,e=ky[u][(r>>35)&31]U v=e Xr;if(U5 r>>47)&7)<mg Hy){id=((r>>56)*Xq)>>8;v=X5[id]X v<0||Xp(x+1)==v){id=qg.p5(u,id,(r>>4)&255);v=X5[id U9}e=v Qa y=X6 X Jt Z7 Yh xm=x<y;Yh q9=((e Wb)&&((r>>40)&3))?Yh(e U4:Yh(r>>42&1)U j3=1+U5(r>>50 Xr)*hh)>>14)X U5 r>>43)&7)<mh)j3=q9?zb[v]:zf[u];{if(q9?(x+S(xm)<Wd-8||x+S(xm)>U6+8):(y-S(xm)<Qg-8||y-S(xm)>Wq+8)Z7 Xc!(e Wb)&&mg>S(r>>47&7)Hy J bn=id;j3=1;if(q9){Vk y+j3<N&&qg.qr[V[y+j3-1]][bn]==V[y+j3])++j3 Wc{Vk x>=j3&&qg.qr[V[x-j3]][bn]==V[x+1-j3])++j3;}}S z=q9?y+j3:x+1-j3;S a=O=xm?L x+1,E 0,z)):y;S b=Vv=xm?(q9?y:x+1):L x,E y+1,z))U c=xm?E y,L N,z)):x+1;X1=c-1;S i=a?V[a-Kn,j=V[b-1],k=Ht-1],qS=V[a],qN=V[b],qM=c==N?N:Ht];Zj g=qd[i][qN]+qd[j][qM]+qd[k][qS],h=Vj[i]+Vj[j]+Vj[k];m.pl=S(g&Yt-S(h&Yt;Q0=S(g Xi-S(h Xi;V6=(Yi[c]W1[b])*(Wt)-(Yn[c]W8[b])*(Ws);Yc}Xk kf P[6],xc P,fm;Xf gm,x7;A X0 jf Kc;Y2 S kz(Yb,W2 c U2=V[a-1],v=Ht-1],Vb[c]W0 jf[u][y]+jf[v][x]-jf[u][x]-jf[v][y];}Xe ud(Yb,Kb J a=Wr+1,n=0,k[6]X a<N)R z=0;z<K8;z J0 b=Yo[vy[24*u+z]Xr]U d=abs(b-a)X!b||d<2 Wg v=V[b-1],Vb[b]U qS=V9(x,b)+V9(y,a)U qQ=V9(u,b-1)+V9(v,a-1)U g=kz(s,K6-S(gm*28000*Q5(d)/N+.16*L 9,L qS,qQ)))Jx n>=6&&g<=k[5]Wg t=L n,5);Vk t&&k[t-1]<g)k[t]=k[t-1],kf[u][t]=kf[u][t-1],--t;k[t]=g;kf[u][t]=y;n=L 6,n+1);}xc[u]=n;}Vz gn(V7&r,Qz,S j7,S p8 U2=Xg(N),x=Wr+1 X!xc[u]||x>=N Wn y=Yo[kf[u][Xg(1+Xg(xc[u]))]]X x>y)Uh(x,y)X!x||x+1>=y Wn Kz,d=Wv qm=-1e99;Jp<fm;j++){Zn w=Kj U i=1+U5(w V3*j7)V3 U k=(w&15)<(D)p8?i:1+U5(w>>8 Xr)*j7)Wb)U qS=x-(w&16?i:0),qM=y-(w&16?k:0),qQ=qS+i,qN=qM+k X!qS||qS<0||qQ>=qM||qN>=N Wg f=w&16?kz(s,qS,qM):kz(s,qQ,qN);ll za=(Yi[qN]W1[qQ])*(Yn[qM]W8[qS])-(Yn[qN]W8[qQ])*(Yi[qM]W1[qS])C q=f-za*x7;if(q>qm)qm=q,a=qS,b=qQ,c=qM,d=qN,V6=za T!a K0=d-1;m.j=c;B jb=Vq J x=K9,y=V[j-1],v=Vg],w=V[j]Lh(y,w),t=sr(x,w),z=Li);};jb(a,c);jb(b,d);Yc}Xf k2[4096];Xk mi,mj;Vz fan(V7&r,Qz,Xu gp,Y&zo){Zn a=Kj,b=Kj U u=U5 Zn(Zj(a))*N)V3 X S(a>>K1(a Wb Xr)*na)Wb];X7!(a&3)&&xe)u=v1[((a Wb Xr)*xe)Wb]U i=Wr+1,e=ky[u][a>>35&31],v=e Xr;if(S(a>>46&7)<mg Hy){v=X5[(a>>56)*Xq>>8 U9 e=v Qa j=X6 X i==j||i-1==j Z7 Yh q9=e Wb&&(a>>40&3)?Yh(e U4:Yh(a>>42&1)X q9?V9(v,i-(i>j))>8:V9(u,j-(i<=j))>8 Wn x=i==N?N:Vg],y=!j?N:V[j-1];ll q=Yi[j]W1[i],p=Yn[j]W8[i]C qJ=qw*qf*p,qI=qw*qf*q;S j3=S(a>>43&7)<mh?(q9?zb[v]:zf[u]):1+U5(a>>50)*mj)>>14)U mn=i<j?(q9?j+1:0):j+1,mx=i<j?(q9?N:i-1):i-1;if(mn>mx Wn k=q9?L mx,j+j3):E mn,i-j3);Zj l=Kh,h=Vj[u]+Vj[y];Xy zj=X3*Ui;Y th=1/zn,qm=Jl ml=-1;Hq=0;t<mi;t J0 w=k+(q9?t:-t)X w>mx||w<mn)w=q9?mn+t-1:mx-t+1;if(w<mn||w>mx)Yw S o=w?V[w-Kn,d=w<N?V[w]:N;Zj ge=l+qd[y][d]+qd[o][x],kw=h+Vj[o]U dg=S(ge&Yt-S(kw&Yt,dr=S(ge Xi-S(kw Xi C z8=k2[b&4095]*th;Y z=gp+dg*zj-dr*2e-6-(Yi[w]W1 W3*qJ+(Yn[w]W8 W3*qI+z8;if(z>qm){qm=z;zo=z8;ml=w;m.pl=dg;Q0=dr;Yw}b>>=12 T ml<0 Z7 k=ml;O=L{i,j,k});X1=E{i,j,k})-1;Vv=i+j+k-O-X1-1;V6=(Yi[k]W1 W3*p-(Yn[k]W8 W3*q;Yc}Xk ue,v4;Wm hj(Ya,qb&w,Y z8,Kt,RNG&r J Yy=Ul;Yh zt=b-a<c-b;if(L b-a,c-b)>4||c-a<3 Z7 Zn wn[8]={}Hp&ja=zt?kb:kj;B jb=Xb v Ki*p=&ja[ki*v]I z=0;z<ki;z++
)wn[z]|=p[z];}U l=zt?b:a,h=zt?c:b;Yk=zt?a:b;k<(zt?b:c)Vl jb(Xm)U p P,t P,n=0,f=0;Yh mm=v4&&Xg(16)<v4;S j4=-1;R d=0;d<h-l;d J0 k=zt?l+d:h-d-1,x=Xm;Yh mo=wn[x>>6]>>(x&63)&1 X!mo&&mm&&k==j4){mo=Jz jb(x)T mo Q n>=ue Z7 t K7=x;if(mm&&((zt?zb[x]:zf[x])>1))j4=k+(zt?1:-1)Wc p[a+f++]=x T!n||!f Z7 if(zt){Ho(V.Zy+a,V.Zy+b,p+a+f);Ho(t,t+n,p+c-n)Wc{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Ho(V.Zy+b,V.Zy+c,p+a+n)Qa dg=0,de=0,xq=-J2,u=Xp(a-1),v=u;ll po=Yi[a],dc Yr i=a;i<=c;i J0 x=i==c?Xp(c):p[i],y=Xp(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xo-S(k&Xo;de+=S(j U4-S(k U4;u=x;v=y;if(i==c)Yw S d=V9(x,i)X d>8 Z7 xq+=d*w.zk[x];dc+=(po-Yi[Yo[x]])*x5[x];po+=qR[x]T Uu+dc>qQ||dg*Ug-de*2e-6-qf*dc*qw+z8<=qa*xq Z7 Ho(p+a,p+c,V.Zy+a);s.ze(a,c-1);Uu+=dc;s.Gi+=dg;s.Ei+=de;s.kq();w.jl(s,m,xq);Yc}Xf yu[65536],bo,vk;Xk gq,bp;Wm mp(V7&r,Qz,Xu qa,Y&zo J a=(xe&&Xg(4)Jy)?(Yo[Qu]+1)%N:Xg(N)U jc=L N-a,Xg(16)<bp?zb[V[a]]:1+Xg(gq))U b=a+jc,Vb[b-1],fc=0,fd=N-jc;R i=a;i<b;i++U2=Vg];fc=E fc,Qg-i+a);fd=L fd,Wq-i+a)I v:kh[u])if(X6<a)fc=E fc,X6+1)I U7)if(X6>=b)fd=L fd,X6-jc)T fc>fd Wn l=Xp(a-1),h=Xp(b)Hp zm=Vq){Zj z=uv(Ha W0 S(z&Yt*X3*Ui-S(z Xi*2.e-6;}C je=qf*qw*(Wt),bq=qf*qw*(Ws)C c0=zm(l,x)+zm(y,h)-zm(l,h)-je*Yi[a]+bq*Yn[a];D hl=Kj Xr;Y qO=bo/zn,ss=Jl q4=-1;Y qm=c0+qO*vk*yu[Kj Xr]-L 2.e-3,qa*8)I k=fc;k<=fd+jc;k++Q(k>=a&&k<=b)||(k<a?k:k-jc)<fc||(k<a?k:k-jc)>fd Wg i=Xp(k-1),j=Xp(k)C z=zm(i,x)+zm(y,j)-zm(Ha-je*Yi[k]+bq*Yn[k]C nx=yu[(hl+k)Xr]*qO;if(z+nx>qm)qm=z+nx,q4=k,ss=nx T q4<0 Z7 O=L a,q4);X1=E b,q4)-1;Vv=q4<a?a:b;z2(Xv;zo=E 0.,ss);Yc}Xk ni,u1 P[12],nr P;Xe zr(){Ww J n=Wv pz[12]Ka{if(qo[X4<-1e6 Uk x=qo[X4-je*vz[u]U t=L 11,n)X n==12&&x<=pz[11])M Vk t&&x>pz[t-1])pz[t]=pz[t-1],u1[v][t]=u1[v][t-1],t--;pz[t]=x;u1[v][t]=u;n=L 12,n+1);}nr[v]=n;}}Xk k3;Xf jm,zl,k4;Xf yv,mr,ms,z9;A array<ll,3>mt[24];Xk q8;Xk nj,k5;Xf yw;A Vm fn Kc;Xk br,mv;V4<class qO,class qC>AL Y2 Zx s6(qO*qS,S x,S y,S W6,S V5){qO t[528];Yf n=x+y,W=32/sizeof(qO)Hp zo=[](qO*to,H qO*z7,S n,qO jb)AL{S i=0;qC v Zg;i+W<=n;i+=W){Zz&v,z7+i,Kf;v+=jb;Zz to+i,&v,32)T i<n Q n>=W){Zz&v,z7+n-W,Kf;v+=jb;Zz to+n-W,&v,32)Wc for(;i<n;Xx to[i]=z7[i]+jb;}};zo(t,qS,n,0);zo(qS,t+x,y,W6);zo(qS+y,t,x,V5)Q1 uf(H6 Qz,S q6 Q w.zv){xf(Xv;Z;}Yf a=O,x=Vv-a,y=Ul-Vv,n=x+y,e=a+n,q=L x,y)U*p=V.Ve X q<=4){A Wo id=Qr,7};A H VS is=Qr,7}Hu up=x<=y;Yf l=n-q,z7=up?q:-q,W6=up?0:q,c2=a+(up?l:0),hn=up?a:Vv;Yf dO=up?S(Yi[a]W1[Vv]):S(Yi[e]W1[Vv]),dP=up?S(Yn[a]W8[Vv]):S(Yn[e]W8[Vv])U wo[4]Uc<q Vl wo[k]=p[hn+k]U*H TO=(S*)Yi+1,*H TP=(S*)Yn+1;B xs=Xb o)AL{Yf k=a+W6+o;Wo in=id<l-o;H VS is2=is<X8(l-o)Hp nk=Xb*qS,S jb)AL{VI v,w;Zz&v,qS+k+z7,Kf;Zz&w,qS+k,Kf;v=in?v+jb:w;Zz qS+k,&v,Kf;}Hp nm=[&](X0*qS,S jb)AL{VS v,w;Zz&v,qS+k+z7,16);Zz&w,qS+k,16);v=is2?v+X8(jb):w;Zz qS+k,&v,16)W0 v;};nk(p,0);nk(TO,dO);nk(TP,dP);nm(w.w8,z7);nm(w.w9,-z7);nm(w.qo,0);}X up)R o=0;o<l;o+=8)xs(o);Yv R o=(l-1)&~7;o>=0;o-=8)xs(o)U uo=TO[c2-1],up2=TP[c2-1]Uc<q Vl{Yf v=wo[k],z=c2+k;H B&f=yl[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.w8[z]=f.e-z;w.w9[z]=z-f.l;w.qo[z]=w.zk[v];}Ub<e Vl Yo[Us]=k Wc{S*z=p+a,t P X x<y){Zz t,z,Y1*x)W9(z,z+x,Y1*y);Zz z+y,t,Y1*x)Wc{Zz t,z+x,Y1*y)W9(z+y,z,Y1*x);Zz z,t,Y1*y);}ll o=Yi[a],r=Yn[a]I k=a;k<e;k J0 v=Us;B&z=yl[v];X6=k;Yi[Va=o+=z.o;Yn[Va=r+=z.p;w.w8[k]=z.e-k;w.w9[k]=k-z.l;w.qo[k]=w.zk[v];}}w.nb(a,e)U bl=Hv;Hv+=q6;if(bl||Hv J q2=bl?Jn[a]:0;Ub<e;k+=8){VS u,v,c;Zz&u,w.w8+k
,16);Zz&v,w.w9+k,16);Zz&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Ys(u,VI);Zz w.qN+k,&d,Kf;}Ub<e Vl Jn[Va=q2+=w.qN[k]X Hv Q!bl)fill(Jn+1,Jn+a+1,0)X!bl)fill(Jn+e+1,Jn+N+1,q2);X7 q6)Yk=e+1;k<=N Vl Jn[k]+=q6;}Xc O)s.uu(O-1);s.uu(O+y-1);s.uu(X1);Uq);}Zu vl{S u2 P[16],qj=0;Yh xx=Zo Zx xz(){W7 Y0(u2[u],16,-1)Ka Hq=0;t<Xq;t J0 v=X5[t]X v>=0)u2[v][t]=u;}}Zu nn{S i,j,k;}U gs(Yb,S g,nn*ho,S rj Q!xx||Xq<4)Z 0;Yf u=V[g-1],v=V[g]U m=0,l=0,r=0,kw[4],kc[4],t=qj;B no=Vq,Ji Q i<j?(k<i||k>j):(k>j&&k<i))ho[m++]={i,j,k};}X++qj>=Xq)qj=0;B jb=Vq,S t J a=K9,b=V[j]U h=i-1,k=j+1;h=E 0,i-zf[a]),k=L N,j+zb[b]);no(i,j,k);no(i,j,h);};Y5 S wp=2;R z=0;z<Xq;z++){t=(t+1==Xq?0:t+1)U a=u2[v][t],b=X5[t]X a==u||b==v Wg i=a==-1?-1:Yo[a]+1,j=b==-1?-1:Yo[b]X i==-1&&j==-1)M Yh p=l<wp&&a!=-1&&i!=g+1,q=r<wp&&b!=-1&&j+1!=g;R x=0;x<l;x++)if(kw[x]==a)p=Zo R x=0;x<r;x++)if(kc[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)no(g,j,i)X p){kw[l++]=a;jb(i,g,t)T q){kc[r++]=b;jb(g,j,t)T l>=wp&&r>=wp)Yw}Z m;}}zx;Zu Tide{S at=2048;Vm gt[32768]U xz(ll c,ll g,ll e)H{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Yh mw(Z9,Y wq)Q6 Vm(at-gt[xz(Uu+V6,s.Gi+m.pl,s.Ei+Q0)])<=32 Wf x0(Yb){gt[xz(Uu,s.Gi,s.Ei)]=++at;}}v5;Xk vm[24][3],bt[24][3];Zu hp{Y zh=0,u3=0,j8,j5,jv,z5=0,rr[Hr,bb[Hr;F rf[Hr,bf[Hr;Zx x9(){zh=0 Wf jl(Yb,Y q0){j8=Ug;j5=W5 C x4 P;Xz(vz,N,rr);Xz(vf,N,bb);rr[N]=bb[N]=-1e9;Wh<Uf;k++U2=Xm,v=V[Va;D e=Vj[u];x4[k]=vz[u]+vf[v]-(e&Yt*j8+(e Vd Qa x=Uf-E 1,N/Kf;X2(x4,x4+x,x4+Uf)C h=x4[x]+.035*j5 X!z5)z5=h;Yv z5+=.22*(h-z5);u3=E.03*j5,z5);zh=.855;zh*=Xw.958-q0,0.,.16)*6.25;jv=.70*j5;R u=0;u<=N;u++)rf[u]=F(rr[u]-u3),bf[u]=F(bb[u]);}Z2 F c3(Kb,S v,Zj e)H{Y z=rr[u]+bb[v]-(e&Yt*j8+(e Vd;Z F(zh*Xw z-u3,0.,jv));}Z2 Y yx(S x,S y,S z,S qS,S qQ,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q6 c3(x,qQ,e)+c3(y,qM,f)+c3(z,qS,g)-c3(x,qS,h)-c3(y,qQ,i)-c3(z,qM,j);}Z2 Y jb(Z9)H{if(!zh||V2)Z 0.;Yd=X1;S x=a?V[a-Kn,y=V[b-1],z=Ht],qS=V[a],qQ=V[b],qM=c+1<N?Ht+Kn;Z yx(x,y,z,qS,qQ,qM,qd[x][qQ],qd[y][qM],qd[z][qS],Vj[x],Vj[y],Vj[z]);}}z4;Xe ug(Z4){Xy es=29000/(X3*100+Hn);yp=1/es;Y6 sf=Ug*es,rf=2e-6*es,st=z4.zh,li=z4.jv*es;Y9){Y6 a=st?z4.rf[i]*es:0;F b Xh U3 b[j]=st?a+z4.bf[j]*F(es):0;H Zj*q=qd[i]U*o=fk[i];Y6 rs=vz[i]*es;Kg{F v=S(q[j]&Yt*sf-S(q[j]Xi*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;F k=L 32000.f,E 0.f,rs+F(vf[j])*F(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xr)|S(k)<<16;}o[N]=0;}Y0(fk[N],512,0);s.We;}Zu bu{Zu Way{D X8 a,b;Hs hq{Way fe[2];};hq gu Kc;Zu yy{X8 i,j,x,y;};yy x0(Z9,S g J l=O,c=Vv,h=Ul;S zg=g==l?h:g==c?l:c,gv=g==l?c:g==c?h:l;S a=V[g-1],b=V[g],x=Xp(zg-1),y=Xp(gv)W0{(X8)a,(X8)b,(X8)x,(X8)y}Wf yz(yy u Q zz)Uh(u.i,u.j),Uh(u.x,u.y)Hp&h=gu[u.i][u.j]U n=2;Ji=0;Vk k<n-1&&(h.fe[k].a!=u.x+2||h.fe[k].b!=u.y+2))k++Zg;k;k--)h.fe[k]=h.fe[k-1];h.fe[0]={(D X8)(u.x+2),(D X8)(u.y+2)}Qa fo(Yb,S g,vl::nn*rj,S tc J a=V[g-1],b=V[g]Hp&h=zz?gu[b][a]:gu[a][b]U n=2;R v=0;v<n;v++Ki q=h.fe[v]X!q.a)Yw S x=q.a-2,y=q.b-2;if(zz)Uh(x,y)U i=x<0?0:Yo[x]+1,j=y<0?N:Yo[y]X i==g||j==g)M B jb=Xb p,S q,Ji Q p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;Jk==q||k==p)Z;rj[tc++]={p,q,k};}X j<N)jb(g,j,i);X7 i>0)jb(i,g,j);}Z tc;}}jg;V8 s7=65536;Zu Memo{Zu Cell{Vm xa,hr;F jw;}gw[s7];D ht(Z9){D x=V[O]*509+V[Vv],y=V[X1]*509+V[Vv-1];D z=(Xp(O-1)+1)*509+Xp(Ul)+1;Z x*0x9137bc35u+y*0x9e3779b9u
+z*0xa92d143du;}}gx;A Y5 F my=1e-5f;Xk jo;Wm kg;V8 gy=5;Wm zy(H6 Qz,Y jw,Kt,S q3 Q q3==q8)kg=false,jo=8;D xz=gx.ht(Xv;B&fp=gx.gw[xz/(65536/s7)Wb];H Vm gz=xz;F np=jw;if(fp.xa==gz&&Vm(v5.at-fp.hr)<1024&&jw<=fp.jw+.024*z9 Wn kw=J2;mt[q3]={Uu,s.Gi,s.Ei}U v=H2,m,kw,0)X v==w.qp Z7 uf(s,w,m,v);jw-=v*qa;S nq[3]={O,O+Ul-Vv,Ul}U g=-1;Y g3=1e5;B y4=Xb k Q k<=0||k>=N)Z;S x=V[k-1],y=Xm;Zj e=Vj[x]C z=(e&Yt*Ug-Hn*((e Xi*Ui)-vz[x]-vf[y]X z<g3)g=k,g3=z;}I t=0;t<3;t J0 k=nq[t];y4(k);vm[q3][t]=Xp(k-1);bt[q3][t]=Xp(k);}Yk=q3+1;k<=q8 Vl Jp<3;j J0 x=vm[k][j]X x>=0&&Xp(Yo[x]+1)==bt[k][j])y4(Yo[x]+1)T g>0 U2=V[g-1],v=V[g]U jv=L K8,mv)U n=L ni,nr[v])C qm=q3?-zl:0.,mz=Wv g4=q3?-zl-mr*z9:0.;Y fs=q3?ms*z9:0.;qt v6,v7;S g5=N,g6=N Hu nu=q3&&!kg;Y k6=0.;S m0=jv+n;S m1=m0?br:0;__builtin_prefetch(zz?&jg.gu[v][u]:&jg.gu[X4);vl::nn x6[64]U tc=zx.gs(s,g,x6,gy);tc=jg.fo(s,g,x6,tc);Ym)Xk ci[136],cj[136],ck[136]U ns=0;Yf*qJ=V.Ve,*qI=Yo.Ve;H r3*TO=Yi,*TP=Yn;Hq=tc;t--;Ki&o=x6[t]X o.i==o.j||o.i==o.j+1)M ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k T m1 J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],s8[12]I z0=0;z0<m0;z0 J0 z=jv==n?(z0>>1)+((z0&1)?jv:0):z0,i=g,j=g;if(z<jv)j=qI[vy[u*24+z]Xr];Yv i=qI[u1[v][z-jv]]+1 Hu in=i>j;Yf a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;s8[z0]=2*U5 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Hq=0,z=0,j3=1;t<m1;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=E l0[z],k0[z]-j3);ck[ns+1]=L h1[z],k1[z]+j3);ns+=s8[z]X++z==m0)z=0,++j3;}}Lj]=ck[t]=1,cj[t]=2;Y6 sf=yp,cf=qf*qw,pf=qa,rm=jw;Yf*lk=s.lw,*jn=fk[0];Y6 cw=q3?yv*sf:0,cc=fs;B nv=[](VI x)AL{Z Ys(x,VF);}Hp m2=[K2,q-(q>0?(VI){}+1:(VI){}))W0 q==0?(VI){}+N:x;}Hp u4=[K2,q+(q==N))W0 q==N?(VI){}+N:x;};Ym)Kd y5[136],g7[136];A D Jg z6[17];Y6 g3=F(g4)-my;{S u5 Yr Lb=Lk),ft=qG<qK?qG:qK,c4=qG+qK-ft,qF=ft<K?ft:K,qN=c4>K?c4:K,qM=qG+qK+K-qF-qN;VI ok=(K!=ft)&(K!=c4)&~((qF==O)&(qN==Ul)&(qM==nq[1])Jx!w.zv)ok&=(fu(w.w9,qF)+qN-qM<=8)&(fu(w.w8,qM)+qM-qF<=8)Zg D f=y6(ok);f;H8 q=t+Vh(f);Yf x=ci[q],y=cj[q],z=ck[q];ci[u5]=x;cj[u5]=y;ck[u5++]=z;}}ns=u5;Lj]=ck[t]=1,cj[t]=2;}R Lb=Lk),ft=qG<qK?qG:qK,c4=qG+qK-ft,qF=ft<K?ft:K,qN=c4>K?c4:K,ok=K!=ft;Wo x1=m2(qG),y1=u4(qG),x2=m2(qK),y2=u4(qK),x3=m2(K),y3=u4(K);Wo f1=qx(jn,(x1<<9)+y2),f2=qx(jn,(x2<<9)+y3),f3=qx(jn,(x3<<9)+y1);Wo f=(f1<<16 Wb)+(f2<<16 Wb)+(f3<<16 Wb)-qx(lk,x1)-qx(lk,x2)-qx(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=nv(o Wb)*cw;*Yj(g7+t)=cr<cc?cr:(VF){}+cc;Wo po=qx(TO,qG),pp=qx(TP,qG);VF hu=rm+nv(f)*sf-(nv(qx(TO,K)-po)*nv(qx(TP,qK)-pp)-nv(qx(TP,K)-pp)*nv(qx(TO,qK)-po))*cf;if(Hv)hu+=pf*nv(qx(Jn,qN)-qx(Jn,qF));*Yj(y5+t)=hu;z6[t>>3]=y6(ok&(hu>g3));}Zu hv{F xa;S q,p;}u6[136]U nl=0;B m3=Xb q,qt&h)Lc[q],k=ck[q],a=L Ha,b=E Ha;h.a=L a,k);h.c=E b,k);h.b=a+b+k-h.a-h.c;h.c--;}Hp bv=Xb q,qt&h,Zj*e,Y&k7)Lc[q],k=ck[q],xi=i?qJ[i-Kn,yi=i<N?qJ[i]:N,xj=j?qJ[j-Kn,yj=qJ[j],xk=k?qJ[k-Kn,yk=k<N?qJ[k]:N;H ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zj qS=e[0]+e[1]+e[2],qA=Vj[xi]+Vj[xj]+Vj[xk];h.pl=S(qS&Yt-S(qA&Yt;h.pn=S(qS Xi-S(qA Xi;k7=z4.zh?z4.yx(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vj[xi],Vj[xj],Vj[xk]):0.;}Hp v8=[&](H qt&h){array<ll,3>xa{Uu+h.dC,s.Gi+h.pl,s.Ei+h.pn}I x=q3;x<=q8;x++)if(mt[x]==xa)Yc Z Zo}I Qx for(D f=z6[t>>3];f;H8 q=t+Vh(f);qt h;m3(q,h);Yf p=w.zv?0:w.v3(h.a,h.b,h.c+1)X p==w.qp)M Y6 v=y5[q]-pf*p;if(v<=g3)M Yf d=p-w.zg(h)X v>-my){Zj e[3]C k7;bv(q,h,e,k7)C wq=Ll-
qa*d;if(wq>0 Q v8(h)||v5.mw(s,h,wq)||!qk(s,h))M B bw=jg.x0(s,h,g)X q3&&jo){--jo;if(zy(s,w,h,d*qa,Wx(bw);Yc}}jg.yz(bw);uf(s,w,h,d);Yc}Xc q3)u6[nl++]={v+g7[q],q,0};}R xm=nu?2:1;nl;J x Yr i=1;i<nl;Xx if(u6[i].xa>u6[x].xa)x=i;H hv l=u6[x];u6[x]=u6[--nl]X l.xa<=F(-zl))Yw qt h;m3(l.q,h)U u=qJ[h.a],y=qJ[h.c]X!l.p&&Vm(nj-fn[u][y])<k5){u6[nl++]={l.xa-F(yw*z9),l.q,1};M Xc!qk(s,h))M Zj e[3]C k7;bv(l.q,h,e,k7)X v8(h)||(v6.b&&h.a==v6.a&&h.b==v6.b&&h.c==v6.c)Uk fv=Ll;if(fv<-1e9)M if(!v6.b)v6=h,mz=fv,g5=u,g6=y;Yv v7=h,k6=fv X!--xm)Yw}if(v6.b){bu::yy fe=jg.x0(s,v6,g)X zy(s,w,v6,mz,Wx(fe);Yc}fn[g5][g6]=nj;if(v7.b&&!kg){kg=Jz bu::yy fe=jg.x0(s,v7,g)X zy(s,w,v7,k6,Wx(fe);Yc}}}}qt nw;nw.a=O;nw.c=X1;nw.b=nq[1];nw.dC=-V6;nw.pl=-m.pl;nw.pn=-Q0;uf(s,w,nw,-v);fp={gz,Vm(v5.at),np}W0 Zo}Zu m4{S v8=0,n P,zq P;Zx jl(Yb){++v8;R Z5{Kb=Xm,v=Xp(Vi)X n[u]&&zq[u]==v)n[u]++;Yv n[u]=1,zq[u]=v;}}Y zh Yz Q6 n[a]&&zq[a]==b?Jm Y(n[a])/E v8,1)):0.;}}xn;Zu y7{using bx=Zn;V8 qP=3841,qL=8192,K=12288,qK=4096;Zu Arc{X8 v,j4;Hs bz{S hw,qr;Y y5;Hs hx{bx xa;S m5;ll u7;bx rn;Hs Map{hx vn[qP+1]U ql=Jl ja[qL]={};X0 W6[4][qK],qr[4][qP+1];Zx x9(){ql=0;Ut(ja,Ua(ja));Ut(W6,Ua W6)Qa qj(bx x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vk ja[g]&&vn[ja[g]].xa!=x)g=(g+1)&(qL-1)W0 g Qa jb(bx x,bx rn=0 J&i=ja[qj(x)]X!i){i=++ql;vn[i]={x,-1,0,rn}I b=0;b<4;b++Ki&w=W6[b][(rn>>(b*12))&(qK-1)];qr[b][i]=w;w=i;}}Z i;}}m6[2];bz g8[2][K];Arc m7 P[K];X0 p[qP]P;bx xa Xh,wv[qP],gz P,m8[qP]U n=Jl size=3840;Y q2=0.283,qr=q2;y7(){RNG r(93979)I z=0;z<512;z++){xa[z]=(Kj&~511ull)|z;if(z<505)gz[z]=Kj&~(bx(qK-1)<<((z&3)*12));}}Zx d5(Yb,Y q0 Q q0<qr||n>=size||n>=qP-1)Z;Xz(V.Ve,N,p K7);qr+=(.985-q2)/size Wf uh(Z4,Y j9,S u8=0,Y qf=1.){Xz(V.Ve,N,p[n])U r=n+1-u8;Y0(wv,r,0);Y0(m8,r,0);Map*x=m6,*y=m6+1;bz*u=g8[0],*v=g8[1];x->x9();x->vn[x->jb(0)].m5=0;u[0]={N,-1,0}C j8=X3*Ui;Y qm=1e-12;S end=-1,hy=-1;Y zo=0;B w=[&]Yz{Zj h=qd[a][b]W0(h&Yt*j8-(h Vd;}U by[qP]I Z5{if(!(k&3)&&Yp>j9)Yw y->x9()Ku<r;j J0 v=p[j+u8][k];wv[j]^=xa[v];m8[j]^=gz[v];by[j]=y->jb(wv[j],m8[j])Qa q=Jl bn=Xm,yq=k?V[k-Kn;zo+=w(yq,bn)W1[k]*x5[bn]*qw*qf;R h=1;h<=x->ql;h++){hx&z7=x->vn[h]X z7.m5<0)M R b=0;b<4;b++)Hq=y->W6[b][(z7.rn>>(12*b))&(qK-1)];t;t=y->qr[b][t]){bx q6=z7.xa^y->vn[t].xa;S z=q6&511 X(z&3)!=b||z>=N||q6!=xa[z]||lo[z]>k||hi[z]<k Uk fv=-1e30;S arg Yr i=z7.m5;i>=0;i=u[i].qr Wu f=u[i].y5+w(u[i].hw,z)X f>fv)fv=f,arg=i;}fv-=z7.u7*x5[z]*qw*qf;hx&to=y->vn[t];to.u7=z7.u7+qR[z]X q>=K)M m7[k][q]={(X8)z,(X8)arg};v[q]={z,to.m5,fv};to.m5=q;if(t==by[r-1]J zq=Vi<N?V[Va:N;Y f=fv-zo+w(z,zq)-w(bn,zq)X f>qm)qm=f,end=k,hy=q;}++q;}Xc!q)Yw Uh(Qh;Uh(x,y)T end<0)Z;B v9=V;Yk=end;k>=0;k--Ki a=m7[k][hy];hy=a.j4;v9[k]=a.v T xg(v9)&&ds(v9)>s.qE()+1e-12 Q jq(v9)<=qQ)s.x9(v9),U0 X7 qf<2.5&&Yp<j9)uh(s,j9,u8,qf==1.?1.5:2.5);}}};A y7 ff;Zu Flow{Zn y8 P[8]={};X0 j4 P={},kx P={}U y9=Wv uf=1.,hz=1.,ui=1.,uj=-1.;Zx pd(Yb,Y qs J h0=0,jb=0,g9 Yr Z5{Kb=Xm,v=k==Uf?N:V[Va;Zn&ja=y8[u][v/64],h=Jh(v&63);h0+=v!=j4[u];jb+=!(ja&h);ja|=h;g9+=L 12,abs(kx[u]-k));kx[u]=k;j4[u]=v T++y9==1)Z;Y z=h0+.03*N;uf+=.2*Q5(h0)/N-uf);hz+=.2*(jb/z-hz)C m9=Xw g9/(9.*z)-(1.23-.46*qs),-.55,.55);ui=exp(0.5625*m9)C ny=hz;if(uj<0&&qs<jm&&qs>=.18&&ny<0.07){uj=qs;jm=qs;}}}vh;Zu ta{S n0=12,ea=5;S eb=2048,p8=5;Y ec=.35,q2=.28;Zu tb{ll za;Y xa;S w1,wq,ed,q6;Hs h2{tb a[16]U n,n5;Zx c2(tb q J j=n++;Vk j&&a[j-1].xa<q.xa)a[j]=a[j-1],--j;a[j]=q;}Hs fx{qt m;S h3
=0,q6=Wv zm=0,xa=0;};Xf n6(Y amp,D p6,Kb,Ks amp*yu[((p6^D(u*509+v))*0x9e3779b9u)Wb];}Yh n7(Yb,H qb&w,S h,Kt,Y z8,Y fy,D p6,fx&v9){h2 xm[41],zt[41]U wa[2]={};Xy j8=X3*Ui Hu b3=jp+s.G>=1.;Yf f=V[h-1],t=V[h];D z5=qd[f][t]I q9=0;q9<2;q9 J0 n=q9?N-h:h;B n9=q9?zt:xm;R vo=0;vo<=L n-1,n0);vo J0 i=q9?h+vo:h-vo;Kb=q9?Vg]:K9 X V9(u,h-1+q9)>8)M B&q=n9[wa[q9]];q.n=0;q.n5=u X!vo)q.c2({0,0,h,0,0,0});Yv R jc=1;jc<=L n-vo,ea);jc J0 c=q9?i+jc:i-jc;qt m;O=q9?h:c;Vv=i;X1=(q9?c:h)-1 X!qk(Xv)Yw S q6=H2,m,J2,0)X q6==w.qp Wg p=c?Ht-Kn,d=c<N?Ht]:N;D kw=qd[p][d]+qd[K9][Vg]];D xy=q9?qd[p][t]+qd[K9][d]:qd[p][Vg]]+qd[f][d]U g=S(xy&Yt-S(kw&Yt,r=S(xy Xi-S(kw Xi;ll b4=(Yi[Ul]W1 W3*(Yn[i]W8[O])-(Yn[Ul]W8 W3*(Yi[i]W1[O]);q.c2({b4,g*j8-r*.000002-b4*qf*qw-q6*qa,c,g,r,q6})T q.n)++wa[q9];}}Kv<wa[0];a++)R b=0;b<wa[1];b++Ki&x=xm[a]Hp&y=zt[b]U u=x.n5,v=y.n5;if(u==f&&v==t)M D e=Kh U g=S(e&Yt-S(z5&Yt,r=S(e Xi-S(z5 Xi C td=g*j8-r*.000002+z8;Y te=n6(fy,p6,Qh C u9=Qy;Z6<x.n;Xx{B&l=x.a[i]X b3&&l.xa+y.a[0].xa<u9)Yw Jp<y.n;j++Ki&z=y.a[j]X b3&&l.xa+z.xa<u9)Yw qt m;O=l.w1;X1=z.w1-1;Vv=Wr+1;m.j=X6;m.pl=g+l.wq+z.wq;Q0=r+l.ed+z.ed;V6=l.za+z.za;S q6=l.q6+z.q6;Y d=Wj-qa*q6;if(d+z8<=0 Uk qz=d+z8+te;if(qz>v9.xa)v9={m,h,q6,d,qz},u9=Qy;}}}Z v9.h3!=0;}Xe b5(H6 fx&v9 Ki&m=v9.m;S h=v9.h3;B b=V.Zy X Vv<h)rotate(b+O,b+Vv,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ul);Hc;Uq);w.jl(s,m,v9.q6);}Yh ee(Uo J h=1+Xg(Uf)X xe&&Xg(8)<p8)h=L Uf,Yo[Qu]+1);fx a;D p6=Kj X!n7(s,w,h,Ur,k2[p6&4095]/zn,ec/zn,p6,a)Z7 b5(s,w,a)X!Hv)U0 Yc}};Xe jh(Yb){Kv<N;++a){yr[a]=-1e9;R c:q7[a])yr[a]=E yr[a],sv(a,c)Vw(a,c)-kr*vf[c]);}}Xe cb(Z4,qb&w,D qe){zz=!zz;Uh(qR,x5);Uh(kh,xv);Uh(kj,kb);reverse(ps.Zy,ps.Qd);Y9 J l=lo[i];lo[i]=Uf-hi[i];hi[i]=Uf-l;yl[i]={S(qR W3,Qs};Uh(vz[i],vf W3;xc[i]Yr j=0;j<i;j++){Uh(SR[i*N+j],SR[j*N+i]);Uh(jf[Vp,jf[j]W3;Uh(bi[Vp,bi[j]W3;Uh(qo[Vp,qo[j]W3;Uh(fn[Vp,fn[j]W3;}}Hq=0;t<Xq;t J0 a P;Y0(a,N,-1)Ka{S v=X5[t]X v>=0)a[v]=u;}W7 X5[t]=a[u];}qg.vj()Hp ef=[&](qc&x){reverse(x.p.Zy,x.p.Qd);x.We;};Uh(zb,zf)X xn.v8){m4 w4{};w4.v8=xn.v8;Y0(w4.zq,N,-1 Vs a J0 b=xn.zq[a]X b>=0)w4.zq[b]=a,w4.n[b]=xn.n[a];}xn=w4 T vh.y9 J kw P;Y0(kw,N,N Vs a++){kw[vh.j4[a]]=a;vh.kx[a]=Uf-vh.kx[a];}Xz(kw,N,vh.j4 Vs a++){vh.y8[a][N/64]&=~(Jh(N%64))I b=0;b<a;b++Ki&x=vh.y8[a][b/64]Hp&y=vh.y8[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jh(b%64),y^=Jh(a%64);}}}ef(s);ef(jk);w.x9(s)I Z5 Jn[Va=Jn[k]+w.qN[k];Z6<ff.n;Xx reverse(ff.p[i],ff.p[i]+N)U b6 P,b7 P;W7{S a=Qg,b=Wq I v:kh[u])a=E a,X6+1)I U7)b=L b,X6-1);b6[u]=a;b7[u]=b;}Xy yx=.47,dis=.65,za=.72;W7 Ww)if(qo[X4>-100. J i=Wr,j=X6;B wb=Xb a,Ji,S d J q4=k-(d<k)C v3=Y((Yi[k]W1[d])*x5[a]-(Yn[k]W8[d])*qR[a])*qw;S j3=E 0,E b6[a]-q4,q4-b7[a]))W0 za*Xw v3,-.4*z9,2.*z9)+dis*z9*Jm.24*j3);}C hg=L wb(u,j,i),wb(v,i+1,j));qo[X4=sv(Qh*X3-Hn*rv(Qh-.075*bi[X4-yx*(hg+z9*.55*abs(i-j)/N);}js(Lm);s.We;jk.We;jh(s);kt(s);}V8 vp=32,wc=5;A Y5 Y wr=.29,tf=1.3;Wm h4(Uo U2=Xg(N)X xe&&Xg(3)Jy)u=Qu U Hj(Xg(3)Jy&&nr[u]){v=u;u=Wa,5))]Qa b=Wr+1,c=X6 X b+2>c Wn l=L b,1+Xg(wc)),q=L N-c,1+Xg(wc)Jx Xg(2))l=zf[u]X Xg(2))q=zb[v]U a=b-l,d=c+q;if(a<0||d>N Wn fc=E{b+1,Qg-4,Wd-5}),fd=L{c-1,Wq+6,U6+5}Jx fd<fc Z7 ll qF=Ws,qD=Yi[d]W1[c],qJ=Wt,qI=Yn[d]W8[c]U Vb[d-1],i=a?V[a-Kn,j=d==N?N:V[d],f=V[b],t=Ht-1];D jb=qd[i][f]+qd[t][j]+Kh;D sub=Vj[i]+Vj[u]+Vj[t]+Vj[y]C ua=tf/zn;Y qm=0;ta::fx v9;R h=fc;h<=fd;h J0 k=V[h-1],z=V[h];D qS=jb+qd[k][x]+qd[y][z],B0
=sub+Vj[k];qt m;O=a;Vv=b;m.j=c;X1=d-1;m.pl=S(qS&Yt-S(B0&Yt;Q0=S(qS Xi-S(B0 Xi;V6=(Yi[h]W1[b])*qJ-(Yn[h]W8[b])*qF+(Yn[c]W8[h])*qD-(Yi[c]W1[h])*qI;Y k6=k2[Kj&4095]*ua;Y ro=m.pl*X3*Ui-Q0*2.e-6-V6*qf*qw+k6;if(ro+qa*J2<=qm)M qt p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;S xm=H2,p,w.zg(p),0)X xm==w.qp Wg zt=H2,p2,w.zg(p2),0)X zt==w.qp Uk q6=Wj+k6-qa*(xm+zt)X q6<=qm||!qk(s,p)||!qk(s,p2))M qm=q6;v9={m,h,xm+zt,q6,q6}T!v9.h3 Z7 ta::b5(s,w,v9)X!Hv)U0 Yc}Zu Drift{X8 h5[32]P;S at=Wv tj=-1;Y pd(Yb,S n,Y fz,S jr,Y k8,Y je J vq=0,xz=at++%n;Y9 U2=Vg],v=Xp(i+1);vq+=h5[xz][u]!=v;h5[xz][u]=v T at<=n)Z 1.;Y vr=(vq+.05*N)/(jr+.05*N)C bn=(N*(1.-exp(-k8*8192*n*.46/N))+.05*N)/(fz+.05*N)C rel=Xw vr/bn,.35,2.5)X tj<0)tj=rel;tj+=.17*(rel-tj)W0 pow(tj,je);}}tk;Zu Purse{Y c P,p P,eg P,bb P;Zx xy(){Xz(vz,N,eg);Xz(vf,N,bb);Xz(vz,N,c);Xz(vf,N,p)Wf tn(){Xz(eg,N,vz);Xz(bb,N,vf)Wf cd(Yb Wu xs=.05;Y uc=.92;Y ka=.1;R i=1;i<N;i++U2=K9,v=Vg];D q=Kh C ce=(q&Yt*Ug-(q Vd;Y c5=ce-c[u]-p[v]C d=xs*Xw c5,-z9,z9)C r=.5;c[u]+=r*d+ka*xs*(eg[u]-c[u]);p[v]+=(1.-r)*d+ka*xs*(bb[v]-p[v])Jj y=0;Y9){vz[i]=eg[i]+uc*(c[i]-eg W3+y*.5;vf[i]=bb[i]+uc*(p[i]-bb W3+y*.5;}}}k9;Zu h6{Y va=-0.9926;Yh cg(Z9,Y ro,Y z8,Y q0,Xu ya,Yh h7,H qb&w,Y qa Q ro+z8<ya-1.78*z9 Z7 B x4=Hk q=qd[x][y]K3/z9;};Yd=Ul;Y d0=x4(a-1,b),d1=x4(b-1,c),d2=x4(c-1,a)C h=E{d0,d1,d2}),g=d0+d1+d2-h-L{d0,d1,d2})C q=(ro+z8)/z9;Y xa=(0.37025)*(1.)+(0.1487)*(q0)+(1.2146)*(1./(zn*z9))+(0.09235)*(Jm z8/z9))+(0.4611)*(L 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xw V6*qf*qw/z9,-1.,1.))+(-0.46725)*Q5(q0>=jm))Hp wo=Hk q=Vj[x]K3/z9;}C p0=wo(a-1,a),p1=wo(b-1,b),p2=wo(c-1,c);xa+=(1.4348)*(E{p0,p1,p2}));xa-=(0.273175)+.9926;Yh tq=xa>=va;va=Xw va+.0022*(tq-(.72*(.45+q0))*h7),-6.,2.)W0 tq;}}f0;Zu rp{S at P,yb=0,n=0,vm P;qc wn;qb f4;Zx j6(Kb Q u>=0&&at[u]!=yb)at[u]=yb,vm K7=u Wf ch(V7&r){++yb;n=0;j6(xe?Qu:Xg(N))U m0=L N,20)I t=0;n<m0&&t<n;t++U2=vm[t],a=Wr,v=Xp(a+1);j6(v);j6(Xp(a-1))Ku<3;j++Q K8 J y=vy[24*u+Xg(L 6,K8))]Xr;j6(Xp(Yo[y]-1))T v>=0&&nr[v])j6(Wa,6))])T Xq J y=X5[Xg(Xq)]X y>=0)j6(Xp(Yo[y]-1));}}}Yh jt(V7&r,Qz U2=vm[Xg(n)],i=Wr+1,j;if(i<N&&nr[Vg]]&&Xg(2)J v=Vg];j=i;i=Yo[Wa,7))]]+1 Wc{S Hj(Xq&&Xg(6)Jy)v=X5[Xg(Xq)U9 j=X6 T i==j||i==j+1 Z7 Yh q9=Xg(2)U jc=Xg(2)?1:Xg(2)?1+Xg(5):q9?zb[V[j]]:zf[K9]X i<j){O=q9?i:E 0,i-jc);Vv=q9?j:i;X1=(q9?L j+jc,N):j)-1 Wc{O=j;Vv=q9?L i-1,j+jc):E j+1,i-jc);X1=i-1 T Vv==O||Vv>X1 Z7 z2(Xv;Yc}S eh(Uo,Y qy){ch(s,r)U ts=1024;S b8=0,yd=0;wn=s;f4=w;B jf=[&](){Z s.qE()-qa*Hv-(qf-1.)*Uu*qw;}C Q3=jf()C kw=zl;Wh<ts;++k Q!(k&255)&&Yp>qy)Yw Y t=1.78/zn;t*=E.12,1.-Y(k)/ts);qt m X!jt(s,r,m)Wg zg=J2 C xq=Wj C jw=xq+k2[Kj&4095]*t;jw+=z4.jb(Xv X jw+zg*qa<=-.28*z9||!qk(Xv Wg d=H2,m,zg,0)X d==w.qp)M if(jw>d*qa Q v5.mw(s,m,jw-qa*d))M uf(s,w,m,d)Wc{zl=t*k4;q8=k3 X!zy(s,w,m,jw,Ur,q8))M}++b8;H5 X!Hv)qu(s)C q=jf(Jx q>Q3){wn=s;f4=w;yd=b8;Q3=q;}}s=wn;w=f4;zl=kw;if(yd){H5;}Z!!yd;}}f5;Xf tt=.5;Xe cl(Z4,RNG&zi,Y qy,Y ec Q N>=50)jj(Uy/E Uy,jp+s.G));k9.xy();z4.x9()C vb=.12;Xy ei=0.11,tu=1,tv=0.982,CH=0.059,h8=.058;Yf cm=1,j7=4,p8=6;Xy cn=1.82,wt=.35,h9=0.747;fm=2;gm=.6;Y qq=1./vw;x7=29000/(qq*100+Hn);U8){xc[i]Yr Z0++j)jf[Vp=S(x7*(qq*sv(Ha-Hn*rv(Ha));}x7*=qw;Xy u5=0.874,ml=1.4,rho=.27,cp=.05;Y tj=-1;S uk P;Y9)uk[Vg]]=Xp(i+1)U tw=8;Yf ej=256;bo=1.18;vk=1;gq=7;bp=5;if(N>=50)for(Y&d:yu Wu u=(Vn(1048576)+.5)/1048576.;d=-log(-log(u));}yv=.82;mr=.34;ms=.7
;z9=W5;k3=12;k4=1.63;br=30;mv=5;jm=.039;Xy cq=0.76,ek=1,f6=1.5;Yf w5=8;yw=.30;k5=3;Xy em=2.52;ni=mv;if(ni&&N>=50)zr()C qs=0;Xy sa=em*1.875,b9=.018;Yf en=7;ue=4;v4=6;mi=4;mj=hh;Z6<4096;Xx k2[i]=-log((i+.5)/4096.);gb=13;v0=4;mg=2;hh=6;mh=6;gc=1.5;yq=.06;gg=.05;Y5 Yh ul=Jz{Xq=qg.qj=0;Y0(zb,N,1);Y0(zf,N,1)Jj zj=0.001+38.0*L 0.01,X3)C T0=zj*.38;Y sb=zj*.055;Y zn=Uy/T0,se=0.0;long zq=Wv q2=Yp;q2-=tt/(1-tt)*(qy-q2)C ct=Uy/E 1e-9,qy-q2);U0 long zp=0,q5=0;qb xu;qc eo;Y tx=Yl;S ep=0 Zg H B&ja:xv)ep+=S(ja Y8);H D qe=N<50?0u:(4*ep<N?6:13);Yf fq=15-cm;if(qe)mf(qe),ug(s);V.reserve(N+16);Yh jx=ul&&qe&&Uu<=qQ;if(jx){Y0(xu.zk,N,4);xu.x9(s);xu.zv=Jz W7 if(Qg||Wq!=Uf)xu.zv=Zo}Y pe=Uy;S zs=0;Xy er=(ul&&qe)?ju(s):0.0;Y qa=0.0,qf=Uy;B jy=[&](){jx=Zo if(!Wp)Z;B p=vv(V)X xg(p)&&jq(p)<=qQ)s.x9(p);Yv s=jk;Wp=0;U0}U pg=0,sg=0,et=Wv vs=.625;Y we=.385;Y5 Y si=.92,ty=1.1,tz=.28;Y5 S f7=15;RNG ye(zi.s^0xd6b88aa9476ULL);A ta cu;RNG t1(zi.s^0xabb195c18ULL)Zg;;q5++Q(q5&255)Jy Wu t=Yp;nj=1+k5+S(q5>>10)Jc*ct;qs=q0;k3=q0<.44?12:12;tw=q0<.42?10:11;mg=3+(q0<.45?-1:1)*1;if(Hw>=we&&q0<.956&&!Qj){we+=.25;vb=q0;k9.tn();cb(s,xu,qe);zx.xz();k9.xy();tx=-1e20;B t2=[](B ja J j4 P;Y0(j4,N,-1);Y9)if(ja[i]>=0)j4[ja[i]]=i;Xz(j4,N,ja);};t2(uk)Uc<L f7,tk.at)Vl t2(tk.h5[k])T Hw>=vb){vb=q0+.052;if(q0>=.12&&q0<.959)z4.jl(s,q0);Yv z4.zh=0.;ug(s)T Hw>.12&&q0<.958&&!Qj){zp+=f5.eh(s,xu,ye,zn,Ur,qy)T Hw>=wr&&!(q5&(vp-1)))Jp<E 1,256/vp);j++)zp+=h4(s,xu,zi,zn,Ur)X Hw>=cu.q2&&q0<.982&&!(q5&(cu.eb-1))&&cu.ee(s,xu,t1,zn,Ur))++zp;if(qe&&q0>=.08+xn.v8*.15)xn.jl(s)X qe&&!Qj)vh.pd(s,q0)X qe Q!ff.n&&q0>=ff.qr){k9.tn();jj(X3);js(Lm);k9.xy();}ff.d5(s,q0)T qe&&q0>=vs&&q0<.975&&!Jr){vs+=.085;qc b=jk;Y f=ku;ff.uh(b,qy,E 0,ff.n-960)Jx ku>f+1e-12&&ku-s.qE()+qa*Wp>(qf-1)*(jk.za-Uu)*qw){s=jk;s.We X jx){Wp=0;xu.x9(s);}}Xc N>=20&&Qj==0 Q!q5||(q5&Xo==0)jh(s);kt(s)T qe Q q0>=.03 Q!(q5&4095))k9.cd(s)T Hb)j2(s,zi)X(q5&4095)Jy Wu f=s.qE()-qa*Wp;if(f>tx){eo=s;tx=f T(q5&(zx.xx?32767:Xo)Jy Q zx.xx&&Xq==16 Q!(pg%8))qg.qj=12+et++%4;X7!(pg%2))qg.qj=6+sg++%6;Yv qg.qj=pg/2%6;}pg++;qg.d5(eo,tx);zx.xz();tx=Yl;}Xc(q5&511)Jy U2=U5 q5>>8)%N);mc(s,u);mc(s,(u+1)%N);ud(s,u);ud(s,(u+1)%N);me(u,qe);me((u+1)%N,qe);}qf=Uy+wt*er*E 0.0,Uy-q0/h9)T jx Wu u=q0/tv;if(u>=Uy)jy();Yv{if(q5&&!Wp)++zs;if(q5&&Hb){pe=Xw pe*exp(.10*(CH*.18-zs/32.0)),.04,4.0);zs=0 X!xu.zv&&(q5 Xr)Jy)xu.ne(s);}qa=zj*.075*.25*pe*pow(2.0/.075,u*u);}Xc q5&&Hb Wu sj=(zp-zq)/8192.0;Y eu=qe?h8:0.01;Y k8=cn*(qe?1.2:Uy)*.019*pow(eu,q0*(1+ei*(1-q0))*tu)U ph=0;Y9 J&h=uk[Vg]],v=Xp(i+1);ph+=h!=v;h=v Jj fz=N*(1-exp(-ml*k8*8192/N))C vr=ph/(fz+.02)X qe){vr*=vh.ui;if(q0>=tz)vr*=ty*tk.pd(s,f7,fz,ph,k8,si)T tj<0)tj=vr;tj+=(vr-tj)*rho;Y xs=Xw-cp*log(.025+u5*tj+(1-u5)*sj/(k8+1e-6)),-.06,.06);se=Xw se+xs,-1.8,Uy);zq=zp;}zn=Uy/(T0*pow(sb/T0,q0)*exp(se));}zl=k4/zn;qt m;Y zo=-1;if(qe&&q5%ej==0 Q!mp(Wi,zn,qf,jx?qa:0,zo))M}X7 qe&&(zi.s>>60)<(D)cm Q!((zi.s&7)?gn(Wi,j7,p8):hc(Wi,j7,p8)))M}X7 qe&&U5 zi.s>>60))<cm+fq Q(S)(zi.s>>48&15)<tw Q!fan(Wi,zn,Ur*L 10,Wp),zo))M}X7!gl(Wi))M}X7!jt(Wi,qe)Uk d=Wj X jx){d+=z4.jb(Xv U kw=xu.zg(m)C z8=Je;B t3=[&]Q5 ya Q V2||qs<b9)Z;Y um=z8*(em+qs*qs*sa)X qs>=jm+.01&&d+um<=ya&&U5 zi.s>>34)&15)<w5 Q d+um+f6*z9<=ya&&d+z8+1.78*z9<=ya)Z;B x4=Xb a,S b Q a<0||b>=N)Z 0.;S Vb[b];Zj e=qd[x][y]W0 Ju(e&Yt*Ug+(e Vd;}C rj=E{x4(O-1,Vv),x4(X1,O),x4(Vv-1,Ul)});um=ek*um+cq*rj T f0.cg(s,m,d,z8,qs,zn,qf,
ya,d+um>ya,xu,qa)&&qk(Xv){q8=qs>=jm?k3:0;if(zy(s,xu,m,d+z8,Ur,q8)){H5;++zp X!Wp)U0}}}X d+z8+qa*kw<=0){t3(0);M}B t4=Xb x){Z d+z8<=qa*x;}U q6=xu.xq(s,m,kw,t4)X q6==qb::qp||t4(q6)Q!V2&&qs>=b9 J z0=V[O],z1=V[Vv]U pay=xu.zv?0:xu.qo[O]*xu.qv(z0,O+Ul-Vv)+xu.qo[Vv]*xu.qv(z1,O);t3(qa*(pay-kw));}M}if(v5.mw(s,m,d+z8-qa*q6))M if(!(V2==2?p9(Xv:V2?xw(Xv:qk(Xv)Q!V2&&S(zi.s>>50&15)<en&&hj(s,m,xu,z8,Ur,zi)){zp++X!Wp)U0}M Xc!V2){Yh ew=Zo if(qs>=jm&&qs<=.953&&d<qa*q6){q8=k3;ew=zy(s,xu,m,qa*q6,Ur,q8)T!ew)uf(s,xu,m,q6)Wc{xf(Xv;xu.jl(s,m,q6);}H5 Wc{if(d<0&&d+(Je)<=0)J4;}zp++X!Wp&&(d>0||jx||qf!=Uy)&&Uu<=qQ)U0}k9.tn();jy();U0 xe=0;}Xe cv(Z4,Y qy){Yh vc=Jz Vk vc&&Yp<qy){vc=Zo Kv<N&&Yp<qy;a++)R jc=1;jc<=4;jc++)R sm=0;sm<2;sm++)R d=1;d<N;d++){qt m;V2=0;if(sm==0){O=a;Vv=a+jc;X1=Vv+d-1 Wc{Vv=a;X1=a+jc-1;O=a-d T O<0||X1>=N||Vv>X1)Yw z2(Xv X xl(s,m,1)>1e-12&&xh(Xv){xf(Xv;vc=Jz}}}U0}HX AI VF sn(Uv s){VF a[4];Z6<4;Xx a[i]=Yg(s[2*i],s[Q9{0,8,1,9,4,12,5,13})+Yg(s[2*i],s[Q9{2,10,3,11,6,14,7,15});Z6<2;Xx a[i]=Yg(a[2*i],a[Q9{0,1,8,9,4,5,12,13})+Yg(a[2*i],a[Q9{2,3,10,11,6,7,14,15})W0 Yg(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yg(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx f8(F*o,Y6*t,Yf*ix,S n){Z6<n;i+=8)*Yj(o+i)=(VF)qx(t,*(Wo*)(ix+i));}AI VF so(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Ys(t+200.5f,VI)-200;VF r=(t-Ys(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sp(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Ys((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI F hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI F hm(VF s){F x=s[0]I i=1;i<8;Xx x=E x,s W3 W0 x;}Zu xr{F ex=50;V8 qH=511;Qe W Xh Xh,qC Xh Xh,vd Xh,es Xh,el Xh,fg Xh,qP[512*Ke;F*al,*be,*g,*z5,*tm;Uw db;S KS=0,K=0;Ym)S ra Xh,ca Xh C t5 P,ey P,xt=10,j5=1,zw P,rq P,qO[Hr,qI[Hr,mu=1,cx=0,t0=Jl ez=0,qj P,k0=-1;Yu>in[Hr,kc[Hr;Zu sq{S a,b;Uw f,h;};Zl<sq>pr;Uw e0,e1;S t6[Hr;Zx t7(Yf*p){qO[0]Yr Z5 qO[Va=qO[k]+qR[Us];qI[N]=0;Yk=N;k--;)qI[k]=qI[Va+x5[Us]Wf f9(Y b){xt=b;Ut(W,Ua W);Y6 c=xt*.01,d=-Hn*xt/j5;Y9){Qe x Xh Ku<512;j++)x[j]=-80;Kg x[j]=c*H3)-b;R Z0 j+=8)*Yj(W[i]+j)=so(*Yj(x+j))I j=N;j<512;j++)W[Vp=0;W[i][i]=0;}Z6<512;Xx Jp<512;j++)qC[j][i]=W[Vp;nh=0 Wf ba(Y qn Wu u=100*qn;Kg t5[j]*=j5/u;j5=u Wf q2(Y qn){j5=100*qn;Wh<=N Vl in[k]Um,kc[k]Um U3 in[Qi].Z3 j),kc[Jo+1].Z3 j);Yu>fr;K Yr Z5{Vx)fr.Z3 Zt)I Un Q fr.Xl)Zt=K++;Yv Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);db.Xt 5*z+16,0);F*p=db.Ve;p+=(-Qt)p/4)&7;al=p;be=al+z;g=be+z;z5=g+z;tm=z5+z;t6[0]Yr Zp t6[j+1]=t6[j]+(Jo-Qi+8)/8*8;e0.Xt t6[N]+8,0);e1=e0;pr.clear(Vs a++)R b:xv[a])if(hi[a]>=lo[b])pr.Z3{a,b,Uw((hi[a]-lo[a]+8)/8*8,1),Uw((hi[b]-lo[b]+8)/8*8,1)});Y0(t5,N,0.);Y0(zw,N,1.);k0=-1;}F at(Ji,S j)Q6 al[k*KS+Ud*be[k*KS+Ud Wf e2(){Xy u=mu*qw/j5;Xf pt[508],pq[508];pt[0]=pq[0]Yr Z5 pt[Va=pt[k]+qO[k],pq[Va=pq[k]+qI[Va;fill(e1.Zy,e1.Qd,0.f)Hp jb=Xb j,H Uw&v){F*x=&e1[t6[j]]V0 Zr<v Y8;i J1 a;Zz&a,&v[i],Kf;a=sp(a);VF b;Zz&b,x+i,Kf;b+=a;Zz x+i,&b,Kf;}}Zg B&e:pr)jb(e.a,e.f),jb(e.b,e.h)U3{S l=Qi,h=Jo+1;rq[j]=u*(Q7*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);ey[j]=t5[j];Y6*x=&e1[t6[j]];F*y=tm+Zt;Yk=l;k<h Vl y[k*KS]=x[k-l];}Qe a0 Xh,a1 Xh,a2 Xh;Y0(a0,512,-1e30f);Y0(a1,512,0.f);Y0(a2,512,0.f);cx Yr Z5{Vx)a0[Ud=-1e30f,a1[Ud=a2[Zt]Yr Un)if(Ko>1e-3)a0[Ud=xt*(rq[j]+t5[j]),a1[Ud=xt*u
*Q7,a2[Ud=xt*u*qR[j]X k<=k0)M Y6 t=qO[k],q=qI[Va;VF x=VF{}-1e30f,*b=Yj(z5+Ux*m=Yj(tm+k*KS)Ja w=(Yj a0)[i]-(Yj a1)[i]*t-(Yj a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}F c=hm(x);cx+=c Ja y=b[i]-c;b[i]=so(y<-ex?VF{}-ex:y);}}}Zx ja(S r){f8(qP+r*KS,qC[ra[r]],ca,K)Wf rt(S c){Qe t Xh;f8(t,W[ca[c]],ra,K)I Vr++)qP[r*KS+c]=t[r]Jj cy(Xy*l,Y*gr){++ez;Y z=cx;Yf n=K/8,s0=E k0,0)I Z0 j J1 x;Js x[i]=j+i<N?F(xt*(l[j+i]-ey[j+i])):0.f;*Yj(el+j)=so(x);}Ut(es,Ua es);Y0(ra,512,qH);Y0(ca,512,qH)U3 if(Qi<=s0&&Jo>=s0)es[Ud=el[j],Kk=Kl=j;R Vr++)ja(r)I k=s0;k<N Vl{VF*H7*G=Yj(g+Ux*b=Yj(z5+Ux*e=Yj es,s{}X k>s0||k0<0 Q k>s0)Uj:in[k])es[Ud=el[j];Xn)G[i]=b[i]*e[i]T k==s0){Xn)s+=Hz=k0<0?G[i]:(Yj vd)[i]Wc{Vx)Ld+Zt*KS,0,K*4)I Un)Kk=j,ja(Zt);Uv qJ=Yj(al+(k-1)*KS)I Vr J1 v[8]={};Y6*m=qP+r*KS;Xn,m J1 p=qJ[i];v[0]+=*Yj m*p;v[1]+=V1+W4[2]+=V1+2*W4[3]+=V1+3*W4[4]+=V1+4*W4[5]+=V1+5*W4[6]+=V1+6*W4[7]+=V1+7*KS)*p;}s+=qS[r/8]=sn(v)*G[r/8];}Vx)Hf)I Un)Kl=j,rt(Zt);}F t=hs(s);z+=log(t);t=1/t;Xn)Hz*=t;}R c=0;c<K;c++)be[(Uf)*KS+c]=ra[c]!=qH;Yk=Uf;k>s0;k--){Uj:in[k])Hf)I j:kc[k])Kl=j,rt(Zt);Qe e3 Xh;VF*qS=Yj(be+(k-1)*KS),*x=Yj(be+Ux*G=Yj(g+Ux*y=Yj e3,s{};Xn)y[i]=x[i]*G[i],Hz=VF{}I Vr J1 b=y[r/8]X hs(b)Jy)M VF c[8]I q=0;q<8;q++)c[q]=VF{}+b[q];Y6*m=qP+r*KS;Xn,m+=8)Hz+=*Yj m*c[0]+V1+Kp[1]+V1+2*Kp[2]+V1+3*Kp[3]+V1+4*Kp[4]+V1+5*Kp[5]+V1+6*Kp[6]+V1+7*Kp[7];}Xn)s+=Hz;F t=1/hs(s);Xn)Hz*=t;Uj:in[k])Ld+Zt*KS,0,K*4)I j:kc[k])Kk=j,ja(Zt);}Ut(fg,Ua fg)U3 gr[j]=Ko>1e-3?-Ko:0,z-=xt*(Ko>1e-3?Ko*l[j]:0)I k=s0;k<=N;k++Q k>s0)Vx)gr[j]+=fg[Ud,fg[Ud=0;Jk==N)Yw VF*H7*b=Yj(be+Ux*v=Yj fg,s{};Xn)s+=Hz*b[i];F t=1/hs(s);Xn)b[i]*=t;Jk>k0)Xn)v[i]+=Hz*b[i];}Z z/xt;}V8 qL=12;Y sH[qL]P,yH[qL]P,rH[qL]U nh=Wv uh(S t8,Y su Wu gr P,d P,l2 P,g2 P,f=cy(t5,gr),c5=0;B e4=[&](Xy*a,Xy*b Wu s Yr Zp s+=a[j]*b[j]W0 s;}I it=0;;it++){c5 Yr Zp c5+=fabs(gr[j]Jx c5<su||it>=t8)Yw Y aa[qL]U m=L nh,qL);Xz(gr,N,d)I t=1;t<=m;t J0 h=(nh-t)%qL;aa[h]=e4(sH[h],d)*rH[h]U3 d[j]-=aa[h]*yH[h][j]Jj c=.5/xt;if(m J h=(nh-1)%qL;c=1/(rH[h]*e4(yH[h],yH[h]));}Kg d[j]*=c;Hq=m;t;t--J h=(nh-t)%qL;Y b=e4(yH[h],d)*rH[h]U3 d[j]+=(aa[h]-b)*sH[h][j]Jj gd=e4(gr,d),mx Yr Zp mx=E mx,fabs(d[j])Jx gd<=0 Q!nh)Yw nh=0;M}Y st=Jm 10/xt/mx),f2=Jl tr=0 Zg;tr<8;tr++,st*=.35){Kg l2[j]=t5[j]-st*d[j];f2=cy(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yw}if(tr==8 Q!nh)Yw nh=0;M}S h=nh%qL;Kg sH[h][j]=l2[j]-t5[j],yH[h][j]=g2[j]-gr[j]C sy=e4(sH[h],yH[h]Jx sy>1e-12)rH[h]=1/sy,nh++;Xz(l2,N,t5);Xz(g2,N,gr);f=f2;}cy(t5,gr)W0 c5 Wf t9(F ka){Kd c[Ke,d[Ke U3{F*x=&e0[t6[j]];Y6*a=al+Zt,*b=be+Zt;Yk=Qi;k<=Jo Vl x[k-Qi]=k>k0?a[k*KS]*b[k*KS]:0;}Hx&e:pr){Yf a=e.a,b=e.b;if(zw[b]<=1e-3)M Yf la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Y6 da=1-zw[a]X zw[a]<=1e-3){fill(e.h.Zy,e.h.Qd,1.f);M}F t=0,u=0,q=da,v=da;Y6*ma=&e0[t6[a]],*mb=&e0[t6[b]]Uc<=hb-lb Vl t+=c[k]=mb[k]/e.h[k]Uc<=ha-la Vl q+=d[k]=ma[k]/e.f[k];Y6 ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yk=E ha,hb);k>=la;k--Q k<=ha){F&f=e.f[k-la];f+=((ti>0?E 1e-4f,u*ti):1.f)-f)*ka T k>=lb&&k<=hb)u+=c[k-lb];}Yk=L la,lb);k<=hb;k++Q k>=lb){F&f=e.h[k-lb];f+=((qi>0?E 1e-4f,v*qi):1.f)-f)*ka T k>=la&&k<=ha)v+=d[k-la];}}}Zx yf(Y ka){Xf o P,p P;Qe a1 Xh={},a2 Xh={}I Z5{Vx)a1[Ud=a2[Zt]Yr Un)a1[Ud=Q7,a2[Ud=qR[j];o[k]=Us=0;Jk<=k0)M VF x{},y{},*H7*qQ=Yj(be+k*KS)Ja w=Hz*qQ[i];x+=w*(Yj a1)[i];y+=w*(Yj a2)[i];}Us=hs(x);o[k]=hs(y)Jj t=k0<0?0:t0;Yk=k0+1;k<=N Vl{qO[k]+=(t-qO[k])*ka;Jk<N)t+=o[k];}t=0;Yk=Uf;k>k0;k--){t+=Us;qI[k]+=(t-qI[k])*ka;}}Y dd(S qD,S t8,Y
su,F ka Wu e Yr r=0;r<=qD;r++){e2();e=uh(t8,su)X r<qD)t9(ka),yf(.8);}Z e;}Hs sw{Kq>Zu St{Zn b[WN];F v,c6,qf;S zq;};A Y5 F NO=-1e30f;Qe nt Xh,Oc Xh,BT[64][256],LS[513*Ke U LK=0;D Jg P8[256][8];Y6*LP[513];Uw df;F mb[513];Zl<Zl<D>>uk;Uw cs,z5;Zl<D>ci,f4,hk;Uw sk,pk;Zl<array<F,1>>dum;Y occ=.8;F eps=1e-4,wbe=1,e5=1;ll bc=0,e6=0,sx=0,e7=0,ru=Wv qm=-1,dh=0;Yu>dj,x8;Y ve=-1;Y j9=0,rs=0,rw=1e-9;S xo=80,RR=1,RS=5;Y RQ=0;Zl<Jg>bh;Y RT=3,jx=.3,ka=.6;Uw e8,rx;Qe L1 Xh Xh,L2 Xh Xh;Zx x9(){ftz()I m=0;m<256;m J0 n=0;Js if(m>>i&1)P8[m]K7=i Zg;n<8;)P8[m]K7=0;}}Zx vt(H xr&G,S z7){Yf KS=G.KS;e8.Xd(Zm(KS)*(N+2)+8);rx.Xd(e8 Y8);Kd y[Ke,z[Ke U3{S l=E Qi,z7-1),h=Jo+1;if(l>=h)M F s=Jl n=0;Yk=h;k>l;k--Q k<h)s+=G.at(k,j);F q=L 1.f,E 0.f,s));y[n]=E q,eps);z K7=E 1-q,eps);}Z6<n;i J1 a;Zz&a,y+Hl);Zz y+i,&a,Kf;Zz&a,z+Hl);Zz z+i,&a,Kf;}Xn)e8[(h-i)*KS+G.Ud=y[i],rx[(h-i)*KS+G.Ud=z[i];}}Kq>OX Zx eh(xr&G,S W){Yf K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K4.mu;uk.Xt N,{}Jx W>9999){Hx*v:{&cs,&sk,&pk}Kr(10*W)Zg B*v:{&ci,&hk}Kr(10*W);}vt(G,0);{Y6 c=G.xt*.01,d=-Hn*G.xt/G.j5;Y9)Kg L2[j][i]=L1[Vp=c*H3)-F(G.xt);}Q4<Qf>>xp,nx;if(W>9999)Hx*v:{&xp,&nx}Kr(5*W);xp.Xt 1,Qf>{});F qf Yr Zp qf+=Q7;xp[0].qf=qf;xp[0].zq=K;Ym)S ag[Ke,ca[Ke;Y0(ag,520,Km);Y0(ca,520,Km)C x4=.2,q3=30;F e9=0;Z6<512;Xx L1[Km][i]=L2[Km][i]=0;Y0(LS+K*LK,K,0.f)C t0=j9>0?Yp:0,dk=0;ll dm=bc;bh.Xt N+1,0)X xo)Yk=0,l=N;k+2<N Vl if(RQ>0?(Uf-k<=RQ*l&&l-(Uf-k)>=5)||l-(Uf-k)>=xo:(Vi)%xo==0)bh[k]=1,l=Uf-k;A Zn pm Xh[WN];Zn qL[WN];Yh pc Xh;Zu MQ{F sc;D id;};Zl<MQ>mq;R Z5{Uj:G.kc[k])if(ag[G.Ud==j)ag[G.Le r=G.Zt;ag[r]=j;Qe t Xh;f8(t,L2[j],ca,K)I c=0;c<K;c++)LS[c*LK+r]=t[c];}R Xj)qL[w]Yr j:G.kc[Va)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Y6 Ts=G.qO[Va;H Zm n=xp Y8;F fa=0;{S c=0 Qk<n;q+=1+n/64)fa+=xp[q].qf,c++;fa/=c T j9>0&&k>40&&!(k&7)&&bc>dm Wu now=Yp,wp=(now-t0-dk)/(bc-dm),xm=j9-now;R i=k;i<N;Xx if(bh[i])xm-=rs/rw*(N-i-1);W=L 45000.,E 3000.,xm/(N-k)/E wp,1e-9)));}F rb=0,bd=0,dl Xh;Y6*be=G.be+k*G.KS,*K5 I Vr J0 j=ag[r];pc[r]=Zo if(j==Km){nt[r]=NO;Oc[r]=dl[r]=0;M}F w=ly[r]-e5*F(G.xt*(G.t5[j]+G.rq[j]));dl[r]=ln[r]-w;rb+=w;Oc[r]=cc*qR[j];bd=E bd,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Q7*Ts-F(qR[j])*Q7+qR[j]*fa)I Xj)pm[r][w]Yr p:kh[j])if(hi[p]>=k Q lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Jz Yv nt[r]=NO;}}R g=0;g<n32;g++){F*t=BT[g];t[0]Yr m=1;m<256;m J0 l=Vh(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z5.Xd(n);Y0(mb,K+1,NO);mq Um;e6+=n Qk<n;q++){Kx[q];H D Jg*y=(H D Jg*)s.b;F Kz,d Yr g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];F x=s.v+rb+((a+b)+(c+d))-cc*(s.c6-Ts)*s.qf,dp=fa-s.qf;Zn m Yr Xj)m|=qL[Jv __builtin_expect(m!=0,0)J d7=0,r Yr Xj){Zn z=qL[Jv z)d7+=__builtin_popcountll(z),r=w*64+Vy(z);}z5[q]=NO;if(d7==1)mq.Z3{x+nt[r]+LS[s.zq*LK+r]+dp*Oc[r],D(q<<9|r)});M}z5[q]=x;x+=E 0.f,dp*bd)X x>mb[s.zq])mb[s.zq]=x;}F Q3=NO,mk[513]I c=0;c<=K;c++Q mb[c]<=NO)M VF x=VF{}+NO;Hm*nz=(Uv)nt;Lf+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q3=E Q3,mb[c]+mk[c]);}Hx&x:mq)Q3=E Q3,x.sc);Xy zw=W/(1-x4);Zm xs=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,W/16)));F f7=-1e20f;if(Q3<=-1e25f){qm=-1;Z;}B fb=[&]Qt q,F th,F*os,D*oi)AL{Kx[q];Y6 bs=z5[q],dp=fa-s.qf,tp=bs+E 0.f,dp*bd);Y6*p=LP[s.zq]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uv)p+dp*((Uv)p)[1];VI sl=((Wo*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(H VX*)s.b;wd=Yg(bb,ix)Wc Js wd[i]=((Yf*)s.b)[ix[i]]U m=y6(
(VI)(sc>th))&~y6(wd<<(31-(sl&31)));VB pb;Zz&pb,P8[m],8);VI pv=Ys(pb,VI);VF a=Yg(sc,pv);VI b=Yg(sl|S(q<<9),pv);Zz os+o,&a,Kf;Zz oi+o,&b,Kf;o+=__builtin_popcount(m);}Z o;}I att=0;;att++,q3*=2){Y6 wf=n*20<zw||att>4?-1e20f:Q3-q3;df.Xd(Zm(K+1)*(K+16)*3+64);F*lp=df.Ve;lp+=(-Qt)lp/4)&7;R c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Y6 w1=wf-mb[c];Zu E2{F k;S r;}e[Ke U m=0;Hm*nz=(Uv)nt;if(mk[c]>w1)Lf+nz[i]I z=y6((VI)(y>E w1,-1e25f)));z;z&=z-1 J r=Vh(z);e[m++]={y[r],i*8+r};}Xc m>24)sort(e,e+m,[](H E2&a,H E2&b){Z a.k>b.k;});Yv R a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Kv<m;a+=8,lp+=24)Js{Yh u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Js lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 T n*20<zw){q3=60;Yw}pk Um;Kd os[1024];A D oi[1024]V0 q=xs/2;q<n;q+=xs Q z5[q]<=NO Wg m=fb(q,wf,os,oi);Z6<m;Xx pk.Z3 os W3;}for(Zm q=xs/2;q<mq Y8;q+=xs)if(mq[q].sc>wf)pk.Z3 mq[q].sc);Zm rk=zw/xs;if(pk Y8>rk+1){Qm+rk,Vt;f7=pk[rk];q3=E 4.,1.3*(Q3-f7)+1);Yw}if(wf<=-1e19f){q3=60;Yw}}H Zm sz=2*Zm(zw)+64*(K+16)+1024;if(cs Y8<sz)cs.Xd(sz),ci.Xd(sz);Zm nc=0;B yg=[&]Qt to){pk.Xt cs.Zy,cs.Zy+nc);Qm+to,Vt;f7=pk[to];Zm m=0 V0 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f7;}nc=m;}Qk<n;q++Q z5[q]>NO)nc+=fb(q,f7,&cs[nc],&ci[nc]Jx J7);}Hx&x:mq)if(x.sc>f7){cs[nc]=x.sc;ci[nc++]=x.id;if(J7)T nc>1.25*zw+64)yg(zw);e7+=nc X!nc){qm=-1;Z Qa lg=8;Vk(1u<<lg)<nc*2)lg++;f4.Xt 1u<<lg,0);nx.Xd(nc);hk.Xd(nc);sk.Xd(nc);D m=0;Y6 t6=e9;F mx=NO V0 c=0;c<nc;c++){H D id=ci[c],r=id&511;Kx[id>>9];Yf j=ag[r]X pc[r]){Zn z Yr Xj)z|=pm[r][Jv z)M}Qf>&t=nx[m]I Xj)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];A H Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jw,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;R Xj)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jw;D x=h>>(64-lg),tg=h&255;Y6 v=s.v+LS[s.zq*LK+r]-cc*Q7*s.c6-t6;S at=-1 Zg;f4[x];x=(x+1)&((1u<<lg)-1)Q(f4[x]&255)!=tg)M D i=(f4[x]>>8)-1;H Qf>&o=nx[i];Yh e=o.zq==S(r)I Xj)e&=o.b[w]==t.b[w]X e){at=i;Yw}Xc at>=0){sx++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=E mx,v);M}t.v=v;t.c6=s.c6+qR[j];t.qf=s.qf-Q7;t.zq=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=E mx,v);f4[x]=++m<<8|tg T!m){qm=-1;Z;}x4=.7*x4+.3*L.75,1-Y(m)/nc)X m>1.1*W+64){pk.Xt sk.Zy,sk.Zy+m);Qm+W,Vt;F c=pk[W];D o=0 Zg D Zr<m;Xx if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bc+=m;nx.Xd(m);uk[k].Xt hk.Zy,hk.Zy+m);e9=mx;xp.Uh(nx)I j:G.kc[k])if(ca[G.Ud==j)ca[G.Le c=G.Zt;ca[c]=j;f8(LS+c*LK,L1[j],ag,K)T bh[k]Wu a=Yp;bg<WN>(G,k,xp);a=Yp-a;dk+=a;rs+=a;rw+=N-k-1;}}cz<WN>(xp);}Kq>Zx bg(xr&G,Ji,Zl<Qf>>&xp){Yf K=G.K;K4.mu,Ts=G.qO[Va;Y6*K5,*be=G.be+k*G.KS;Kd dl Xh U rc Xh;Y0(rc,512,-1)U3 if(Qi<=k&&Jo>k)rc[G.Ud=j;R Vr++)dl[r]=rc[r]<0?0:ln[r]-ly[r]+e5*F(G.xt*(G.t5[rc[r]]+G.rq[rc[r]]));Uw sc(xp Y8);F Q3=NO Qk<xp Y8;q++Ki&s=xp[q];F x=s.v-cc*(s.c6-Ts)*s.qf+wbe*log(be[s.zq]+1e-30f)I e=Hg=s.b[e];b;b&=b-1)x+=dl[e*64+Vy(b)];sc[q]=x;Q3=E Q3,x)Jj ry=0;Kd fg Xh;Ut(fg,Ua fg);Ut(G.vd,Ua G.vd);G.t0=0 Qk<xp Y8;q++Wu w=jx*(sc[q]-Q3)X w<-12)M w=exp(w)Hp&s=xp[q];ry+=w;G.vd[s.zq]+=w;G.t0+=w*s.c6;R e=Hg=s.b[e];b;b&=b-1)fg[e*64+Vy(b)]+=w;}R Vr++)G.vd[r]/=ry;G.t0/=ry;Y0(G.zw,N,1.)U3 if(Jo<=k)G.Ko=0;X7 Qi<=k)G.Ko=E 0.,1-fg[G.Ud/ry);G.k0=k;G.nh=Wv dt=G.t0-G.qO[Va I m=Vi;m<=N;m++)G.qO[m]+=dt*Y(N-m)/(N-k-1.);G.dd(RR,RS
,RT,ka);vt(G,Vi);}Kq>Zx cz(Zl<Qf>>&xp){Yu>id(xp Y8)V0 Zr<id Y8;Xx id[i]=i;S kp=min<S>(id Y8,60);X2(id.Zy,id.Zy+kp-1,id.Qd,[&]Yz{Z xp[a].v>xp[b].v;});qm=ve=-1;R q=0;q<kp;q++){Yu>r(N);D c=id[q]I k=N;k--;){D x=uk[k][c];r[k]=x&511;c=x>>9 Jj g=0,e=0,t=0,co=ji;R Z5{Jk)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x5[r[k]];t+=qR[r[k]]Jj f=(jp+g)/(jp+100.*(Uf))*100*exp(-co*qw-Hn*e)X f>ve)ve=f,x8=r,dh=g;if(co<=qQ&&f>qm)qm=f,dj=r;}}Zx go(xr&G,S W){G.K<=128?eh<2>(G,W):G.K<=256?eh<4>(G,W):eh<8>(G,W);}};A xr gd;A sw bm;Wm rd(qc&xp,Y j9 Wu re=tt;tt=0;Yu>p(N);Y9)p[i]=i;sort(p.Zy,p.Qd,[](W2 b J x=lo[a]+hi[a],y=lo[b]+hi[b]W0 x<y||(x==y&&a<b);});gd.q2(1/(jp+88.*(Uf))Jx gd.K>(gd.pr.Xl?.5:.3)*N Q!gd.pr.Xl Z7 j9*=.5;re=.2;}bm.x9();gd.t7(p.Ve)C Q3=-1;H4<6;z6++Q z6){gd.t7(bm.x8.Ve);gd.k0=-1;Y0(gd.zw,N,1.);gd.ba(1/(jp+bm.dh));}gd.f9(20);gd.dd(z6?3:6,12,8,.6);bm.j9=z6?j9:0;R w=z6?30000:100;;w*=10){bm.go(gd,w)X!bm.x8.Xl||w>3000)Yw}if(bm.x8.Xl)Yw if(bm.qm>Q3){Q3=bm.qm;xp.x9(bm.dj);qu(xp)T(z6&&Q3>0)||Yp>j9)Yw if(bm.qm<0)gd.mu*=1.5;}bm.uk Um X Q3>0)tt=re;Z Q3>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=H0==nullptr;H Jg*tl=H0;Xy TL=tl?atof(tl):4.75;RNG zi(32769009469546ULL);fh();N U1;L0=zd();qQ=zd();Qv.Xd(N);qR.Xd(N);x5.Xd(N);dn.Xd(N);jp=0;Y9){Qv[i]=wu();qR[i]=zd();x5[i]=zd();dn[i]=zd();jp+=Qv[i];ji+=x5[i]*L0+qR[i]*dn[i];}SR.Xt(Zm)N*N,0)J8=L vi(),100000u)J8|=L vi(),1000u)<<17;S qP U1;xv.Xt N,{});kh.Xt N,{})I e=0;e<qP;e++U2 U1-1,v U1-1;xv[u].Z3 v);kh[v].Z3 u);}lo.Xd(N);hi.Xd(N);Y9){lo[i]U1-1;hi[i]U1-1;}qB=jp+100.0*(Uf);qw=Uy/Q5)qQ;jz();Y9)yl[i]={S(qR W3,Qs}C wg Yr a=0;a<N;a++Wu m Yr b=0;b<N;b++)m=E m,sv(K6);wg+=m;}vw=E Uy,jp+0.7*wg)Ka Ww)Kh=(Jd);c9=.15;uy();jj(Uy/vw);z3();Yu>c7=ko([](S,Ks ut(v);}Jx c7.Xl||!xg(c7)){Zl<Jg>nf(N,0);c7 Um;fi(nf,0,&c7)T!xg(c7))Z 1;qc xp;xp.x9(c7);qu(xp)X N>=2 Q N>=12&&!rd(xp,TL*.5))for(;xp.za>qQ&&Yp<TL*.9;){qc a=xp;ub(a,zi,L TL*.96,Yp+TL*.065)Jx a.za<xp.za)xp=a;}{S un=0;U8)un+=hi[i]-lo[i];zx.xx=un>.26*N*N&&qP<2*N;cl(xp,zi,TL*(N<50?.962:.95),.7);xp=Jr?xp:jk;if(N>=50&&!Jr Q ff.n)ff.uh(xp,L TL*.985,Yp+TL*0.05));}}qc s=Jr?xp:jk;cv(s,TL*0.994);}B&kc=Jr?xp.p:jk.p;string e3;R Z5{e3+=to_string(kc[zz?Uf-k:k]+1);e3+=Vi<N?' ':'\n';}fputs(e3.c_str(),stdout)W0 0;}
