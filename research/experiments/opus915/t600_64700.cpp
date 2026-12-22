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
AI VI qx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fu(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned y6(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nf(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned hc(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int nd(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
extern "C" __declspec(dllimport)int __stdcall GetProcessTimes(void*,void*,void*,void*,void*);static double processCPU(){uint64_t c=0,e=0,k=0,u=0;if(!GetProcessTimes((void*)(intptr_t)-1,&c,&e,&k,&u))return-1.0;return(double)(k+u)*1e-7;}
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;static double lastWall=-1.0,lastCPU=0.0;if(wall-lastWall>0.005){double c=processCPU();lastCPU=c>=0.0?c:wall;lastWall=wall;}static double used=0.;used=max(used,lastCPU+(wall-lastWall));return max(used,.5*wall);}
#define F for(int
#define Y double
#define S int
#define Z return
#define H const
#define T static
#define Zg ;for(
#define B continue;
#define R float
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
#define V s.p
#define A auto
#define Zx void
#define Zy begin()
#define Zz memcpy(
#define Z0 j=0;j<N;
#define Z1 u=0;u<N;u++)
#define Z2 inline
#define Z3 push_back(
#define Z4 qc&s
#define Z5 k=0;k<N;k++)
#define Z6 F Zr
#define Z7 )Z Zo
#define J ){S
#define Z9 H Z4,H qt&m
#define Ya Z4,H qt&m
#define Yb H Z4
#define Yc Z true;
#define Yd S a=m.a,b=m.b,c
#define I ;F
#define Yf H S
#define Yg __builtin_shuffle
#define Yh bool
#define Yi s.PO
#define Yj (VF*)
#define Yk F k
#define Yl elapsed()
#define Ym -numeric_limits<Y>::infinity()
#define Yn alignas(32
#define Yo s.PP
#define Yp s.q4
#define Yq Zl<S
#define Yr =0;F
#define Q ){if(
#define Yt __builtin_convertvector
#define Yu 524287)
#define Yv else
#define Yw break;
#define Yx while(IN[IP]>='0'&&IN[IP]<=
#define Yy a=m.a,b=m.b,c
#define Yz (S a,S b)
#define Y0 fill_n
#define Y1 sizeof(S)
#define Y2 T Z2
#define L min(
#define U ;S
#define Y5 constexpr
#define Y6 H R
#define M ;}if(
#define Y8 .size()
#define Y9 Z6<N;i++
#define E max(
#define Xb [&](S
#define Xc }if(
#define Xd resize
#define Xe T Zx
#define Xf T Y
#define Xg empty()
#define Xh r.qh
#define Xi [512]
#define Xj >>19)
#define Xk w=0;w<WN;w++
#define Xl T S
#define Xm ;}T
#define Xn V[k]
#define Xo Z6<n;i++
#define Xp 131071)
#define Xq s.at
#define Xr qg.ql
#define Xs &65535
#define C ;Y
#define Xu assign(
#define Xv Y zn,Y qf,Y
#define Xw s,m)
#define Xx clamp(
#define Xy H Y
#define Xz copy_n
#define X0 int16_t
#define X1 m.c
#define X2 nth_element
#define X3 s.qn
#define X4 u][v]
#define X5 qg.qr[u]
#define X6 Yp[v]
#define X7 Yv if(
#define X8 short
#define O m.a
#define Va k+1]
#define Vb x=V[a],y=V
#define Vc v=0;v<N;
#define Vd Xj*.000002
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
#define Vt pn.end(),greater<R>())
#define Vu zi.qr()
#define Vv m.b
#define Vw *X3-0.002*rv
#define Vx F j:kc[k]
#define Vy __builtin_ctzll
#define Vz Y2 Yh
#define V0 Zg Zm
#define V1 *Yj(m
#define V2 m.xe
#define V3 template
#define V4 second
#define V5 >>32)
#define V6 m.dC
#define V7 Yb,RNG
#define V8 qb::qv
#define V9 0,sizeof
#define Ua Yk=a;k
#define Ub I k=0;k
#define Uc Zt]
#define Ud qr()
#define Ue N-1
#define Uf .001*X3
#define Ug swap
#define Uh .001
#define Ui F j
#define Uj )B Y
#define Uk X1+1
#define Ul .clear()
#define Um j:in[k]
#define Un Z4,qb&w,RNG&r,Xv qa
#define Uo Gi+=m.ps;s.Ei+=m.pw
#define Up qf,qa
#define Uq s.za+=V6;s.Uo;s.kq(
#define Ur p[k]
#define Us memset
#define Ut s.za
#define Uu i++)
#define Uv H VF*
#define Uw Zl<R>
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
#define U7 v:xw[u]
#define U8 Z6<N;++i
#define U9 ]X v<0 Z7
#define Wa u2[v][Xh(L nr[v]
#define Wb >>16
#define Wc ;}Yv
#define Wd lo[v]
#define We ze(0,Ue)
#define Wf H Yq>
#define Wg ;}Zx
#define Wh )B S
#define Wi Yk=0;k
#define Wj s,zi,m
#define Wk xl(s,m,1,qf)
#define Wl v=0;Yx'9')v=v*10
#define Wm x=V[p1],y=V[p2
#define Wn Z7 S
#define Wo H VI
#define Wp ){Y
#define Wq xv.qz
#define Wr hi[u]
#define Ws Yp[u]
#define Wt Yi[b]-Yi[a]
#define Wu Yo[b]-Yo[a]
#define Wv char
#define Ww ;Z
#define Wx 0;Y
#define Wy F Vc v++
#define Wz Up,q3-1)){ji.yz
#define W0 Yz{Z(a<0||b<0)
#define W1 H Zj qP=524287u;m.ps=U5 n1&qP
#define W2 -Yi
#define W3 S a,S
#define W4 [i])
#define W5 xm.p.Xg
#define W6 KS)*p;v
#define W7 Uh+38*L.01,X3)
#define W8 first
#define W9 F Z1
#define Qa -Yo
#define Qb ;memmove
#define Qc Y5 S
#define Qd ;}S
#define Qe (Zj)
#define Qf end()
#define Qg Yn)R
#define Qh St<WN
#define Qi lo[u]
#define Qj u,v)
#define Qk lo[j]
#define Ql (q5&16383)
#define Qm V0 q=0;q
#define Qn J p1=O,p2=X1
#define Qo X2(pn.Zy,pn.Zy
#define Qp J Yy=m.j,d=Uk
#define Qq Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qr Xj)-U5 o1 Xj+(o2 Xj+(o3 Xj
#define Qs pw+=U5 t U4+(z U4)-U5 l U4
#define Qt {0,1,2,3,4,5,6
#define Qu S(x7 W4,X0(lo W4,X0(hi W4
#define Qw (Zm
#define Qx v3[Xh(xf)]
#define Qy (Vi)*G.KS]
#define Qz t=0;t<ns;t+=8)
#define Q0 E 0.,pe.xd-te)-td-1.e-12
#define Q1 qt&m
#define Q2 m.pw
#define Q3 ;}Y2 Zx
#define Q4 Vq Q i<0||j==N)Z 0.;S
#define Q5 top
#define Q6 (Y
#define Q7 H{Z
#define Q8 x7[j]
#define Q9 (S)(((Zn
#define Ja 2*i+1],VI
#define Jb ;Z6<K/8;Uu{VF
#define Jc qt m X!jt(Wj)Uj d=xl(s
#define Jd X t>qy)Yw Y q0=(t-q2)
#define Je zo>=0?zo:k2[Vu&4095]/zn
#define Jf );Q2=U5 n1 Xj+(n2 Xj+(n3
#define Jg sr(Qj&Xp+((sr(Qj U4<<19
#define Jh 1ULL<<
#define Ji S k
#define Jj ;}Y
#define Jk if(k
#define Jl 0;S
#define Jm L 1.,
#define Jn w.q1
#define Jo hi[j]
#define Jp Ui=0;j
#define Jq *(VI*)
#define Jr Z6<8;Uu
#define Js y==x||y==x+1
#define Jt 32);a=vlg(a)
#define Ju v1[x]+vh[y]-
#define Jv w]&~s.b[w]X
#define Jw 0xD6E8FEB86659FD93ull
#define Jx )X
#define Jy ==0
#define Jz true;
#define J0 ++J
#define J1 +=8){VF
#define J2 w.zg(m)
#define J3 SR[Qw)a*N+b]
#define J4 B if(!xh(Xw)B xg(Xw
#define J5 Z9 J Yy=X1,dy=b-a,dz
#define J6 ps+=U5 t&Xp+(z&Xp)-U5
#define J7 nc>2*Zm(zw)+256)yg(zw
#define J8 V0 Zr<Qw)N*N;Uu SR[i]
#define J9 Y2 Y
#define Ka I Z1
#define Kb S u
#define Kc T Yh
#define Kd P P
#define Ke T R
#define Kf 520]
#define Kg F Zp
#define Kh qd[X4
#define Ki ){A
#define Kj r.Ud
#define Kk ra[Uc
#define Kl ca[Uc
#define Km xs::qH
#define Kn 1]:N
#define Ko zw[j]
#define Kp KS)*c
#define Kq V3<S WN
#define Kr )v->reserve
#define Ks S v){Z
#define Kt Y qf,Y qa
#define Ku I j=0;j
#define Kv F a=0;a
#define Kw uc+(b-a)
#define Kx H Qh>&s=xq
#define Ky w=0;w<W;w++
#define Kz a=0,b=0,c=0
#define K0 Z7 V2=2;O=a;Vv=b;X1
#define K1 56&15)<v2&&na)u=xz[(
#define K2 &](VI q)AL{VI x=qx(qJ
#define K3 Ww(Ju(q&Yu*Uf+(q Vd)
#define K4 Y6 cc=G.xu*qw/G.j5*G
#define K5 ly=&e7[Qy,*ln=&ru[Qy
#define K6 a,b)
#define K7 [n++]
#define K8 &&Xr>=4
#define K9 jf[u]
#define Ha Vg-1]
#define Hb i,j)
#define Hc (q5&8191)Jy
#define Hd s.ze(O,X1)
#define He ++z7){U8 Wp qm=-1e6
#define Hf 0;r<2;r++){H X8 sh
#define Hg if(Kl==j)Kl=qH,rq(Zt
#define Hh 0;e<WN;e++)for(Zn b
#define Hi U5 o1&qP)+(o2&qP)+(o3
#define Hj J6 l&Xp+(h&Xp);m.Qs
#define Hk Q4 x=Vg],y=V[j];D
#define Hl Uv l=(Uv)(LS+c*LK),
#define Hm .002
#define Hn copy
#define Ho ;A
#define Hp F t
#define Hq 506]
#define Hr };Zu
#define Hs V[c
#define Ht ;H Yh
#define Hu w.qz
#define Hv jx&&q0
#define Hw for(A
#define Hx qS[i]
#define Hy pair<S,S
#define Hz w.xr(s
#define H0 F z7=0;z7
#define H1 v7.x5(s)
#define H2 Z4,qb&w,H
#define H3 R(sv(Hb)+d*R(rv(Hb
#define H4 qS=Yj(al+Ux
#define H5 f&=f-1){Yf
#define H6 *qw,-0.5*zj,2.0*zj
#define H7 i=Ue;i>=0;i--U2=py
#define H8 Qz{Wo qG=Jq(ci+t),qK
#define H9 AL{Yf i=ci[q],j=cj
#define La ky[u][Xh(32)]Xs;if
#define Lb if(Kk==j)Kk=qH,Us(qP
#define Lc Uc=Km;Ui:G.in[k]J
#define Ld Z6<n8;Uu{VF y=l[i]
#define Le [i]-v1[j]:qo[Vp-vh
#define Lf ;Zj l=sr(x,v),h=sr
#define Lg sr(y,v);m.Hj+(h U4
#define Lh Hp=ns;t&7;t++)ci[t
#define Li Jq(cj+t),K=Jq(ck+t
#define Lj jw+xl(s,h,1,qf)+k7
#define Lk s);z4();mf(qe);zr(
Zu RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Ud{s^=s<<13;s^=s>>7;s^=s<<17;Z s Jj uni(){Z(Ud>>11)*(Uy/9007199254740992.0)Qd qh(S n){Z(S)(((Ud V5*(Zn)Qe n)V5;}};T H Wv*envs(H Wv*k,H Wv*d){H Wv*v=getenv(k)Ww v?v:d Xm Zl<Wv>IN;T Zm IP=0;Xe fh(){IN.Xd(1<<22);Zm je=0 Zg;;Q je==IN Y8)IN.Xd(IN Y8*2);Zm r=fread(IN.Ve+je,1,IN Y8-je,stdin)X r==0)Yw je+=r;}IN.Xd(je);IN.Z3 0);}Xe ur(){Vk IN[IP]&&(Vo' '||Vo'\n'||Vo'\r'||Vo'\t'||Vo'\v'||Vo'\f'))IP++Xm ll zd(){ur();ll Wl+Vf;Z v Xm Zj vk(){ur();Zj Wl+Qe Vf;v*=1000;if(Vo'.'){IP++;Zj zj=100;Yx'9'){v+=zj*Qe Vf;zj/=10;}}Z v;}Xf wu(){ur()C Wl+Vf X Vo'.'){IP++C f=0.1;Yx'9'){v+=Vf*f;f*=0.1;}}Z v;}Xl N;T ll L0,qQ;T Zl<Y>Qv;T Zl<ll>qR,x7,dn;T Zl<Zj>SR;T Zl<Yq>>xw,kh;T Yq>lo,hi;Xf jq,qB;Y2 Zj sr W0?0u:J3;}J9 sv W0?0.0:Q6)(J3&0x1FFFFu)*0.001;}J9 rv W0?0.0:Q6)(J3 U4*0.001;}J9 wh(Y G){Z qB==0?0.0:log(E jq+G,1e-12));}Xf qw=Uy;J9 wi(Y G,Y qn,Y dG Q qB==0)Z 0.0;if(qn>Uy||jq+G+dG<Uy)Z wh(G+dG)-wh(G)C x=dG*qn;if(x>=0.05||x<=-0.05)Z wh(G+dG)-wh(G)Ww x*(Uy-x*(0.5-x*(Uy/3.0-x*0.25)));}J9 us(Y z Wp zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t wv=(int32_t)(12102203.0f*(R)zc+1064986823.0f);R r;Zz&r,&wv,sizeof r)C v=z>-20.0?Q6)r:0.0;Z z>=0.0?Uy:v Xm Yh zz;T ll jk;T ll xx(Wf&p){ll ctx=0,c=jk;F a:p){c+=x7[a]*ctx;ctx+=qR[a];}Z c;}Xe yh(Wf&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk=0;Vi<N Vl{Zj v=SR[Qw)Ur*N+p[Va];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xe dq(Wf&p,Y&G,Y&qH){ll Gi,Ei;yh(p,Gi,Ei);G=(Qq;}Xf ds(Wf&p Wp G,qH;dq(p,G,qH)Ww wh(G)-Q6)xx(p)/Q6)qQ-0.002*qH Xm Yh z2(Wf&p Q(S)p Y8!=N Z7 Yq>q4(N,-1)I Z5{if(Ur<0||Ur>=N||q4[Ur]!=-1 Z7 q4[Ur]=k;}W9{if(q4[u]<Qi||q4[u]>Wr Z7 F U7)if(q4[u]>=q4[v]Z7}Yc}Zu ry{S o,p;X0 e,l;};T ry yl P;T Yq>py;Xl ki=0;T Zl<Zn>kj,kb;Vz ww Yz{Z(kj[Qw)a*ki+(b>>6)]>>(b&63))&1ULL;}Vz wx Yz{H Zn*da=&kb[Qw)a*ki],*ab=&kj[Qw)b*ki]I w=0;w<ki;++w)if(da[w]&ab[w])Yc Z Zo}Vz pz Yz{Z a!=b&&!ww(K6&&E lo[a]+1,lo[b])<=L hi[a]+1,hi[b])&&!wx(K6;}CW Xe jz(){Yq>kk(N,0)Ka F U7)kk[v]++;py Ul;Yq>st;W9 if(!kk[u])st.Z3 u);Vk!st.Xg U2=st.back();st.pop_back();py.Z3 u)I U7)if(--kk[v]Jy)st.Z3 v)Qd W=(N+63)/64;ki=W;Zl<Zn>wy(Qw)N*W,0),c7(Qw)N*W,0)I H7[i]I U7){wy[Qw)u*W+v/64]|=Jh(v%64)I Ky)wy[Qw)u*W+w]|=wy[Qw)v*W+w];}}Y9 J v=py[i]I u:kh[v]){c7[Qw)v*W+u/64]|=Jh(u%64)I Ky)c7[Qw)v*W+w]|=c7[Qw)u*W+w];}}kj=c7;kb=wy;A ym=[&](H Zl<Zn>&bs,Kb){Yq>kc;F Ky){Zn x=bs[Qw)u*W+w];Vk x J b=Vy(x);kc.Z3 w*64+b);x&=x-1;}}Z kc;}I round=0;round<4;round++){Yh jr=Zo F H7[i];Yq>d=ym(wy,u)X d.Xg)B Yq>hs;F v:d)hs.Z3 U6);sort(hs.Zy,hs.Qf)U qm=Wr V0 k=0;k<hs Y8 Vl qm=L qm,hs[k]-(S)(Vi)Jx qm<Wr){Wr=qm;jr=Jz}}Y9 J v=py[i];Yq>a=ym(c7,v)X a.Xg)B Yq>ls;F u:a)ls.Z3 Qi);sort(ls.rbegin(),ls.rend())U qm=Wd V0 k=0;k<ls Y8 Vl qm=E qm,ls[k]+(S)(Vi)Jx qm>Wd){Wd=qm;jr=Jz}Xc!jr)Yw}}Kc fi(H Zl<Wv>&kl,S q2,Yq>*kc=nullptr){Yq>kk(N,0)Ka if(!kl[u])F U7)kk[v]++;Zl<Yq>>ut(N+1);priority_queue<Hy>,Zl<Hy>>,greater<Hy>>>p3;A yo=Xb v,Ji Q Wd<=k)p3.push({U6,v});Yv ut[Wd].Z3 v);}Ka if(!kl[u]&&kk[u]Jy)yo(u,q2)I k=q2;k<N Vl{F v:ut[k])p3.push({U6,v});ut[k]Ul X p3.Xg Z7 A[h,v]=p3.Q5();p3.pop(Jx h<k Z7 if(kc)kc->Z3 v)I w:xw[v])if(--kk[w]Jy)yo(w,Vi);}Yc}V3<class wz,class dw>T Yq>vw(wz km,dw dx){Yq>kn(N),bh(N),w0;Zl<Wv>kl(N)I Vc++v){kn[v]=kh[v]Y8;++bh[U6];}Wi<N;++k J ql=0,w1=k Zg;w1<N;++w1){ql+=bh[w1]X ql>=w1-Vi)Yw}S qm=-1,zq=k?w0.back():-1;Y zm=Ym I Vc++v Q kl[v]||kn[v]||Wd>k||U6>w1||U6<k Uj x=km(zq,v)X x>zm){qm=v;zm=x;
}Xc qm<0)Z{};w0.Z3 qm);kl[qm]=1;--bh[hi[qm]]I v:xw[qm])--kn[v];dx(qm);}Z w0 Xm Yq>ko(H function<Y(S,S)>&km){Z vw(km,[](S){})Xm Yq>vx(Wf&fj){Yq>p4(N)I Z5 p4[fj[k]]=k;Z ko(Xb,Ks-Q6)p4[v];});}Xf vy=Uy;J9 wEdge Yz{Z sv(K6-0.002*vy*rv(K6;}Xf uu(Ks qR[v]Jy?1e18:Q6)x7[v]/Q6)qR[v];}HX T Zj qd Kd;Yn)Xl fk P Xi;Ke yp;Zu rz{S v;rz(ll x=0):v(S(x)){}operator ll()Q7 v;}Hr qc{Yq>p,q4;rz PO[Kf,PP[Kf;Zj zu Xi={}U lw Xi={};ll za=0,Gi=0,Ei=Wx G=0,qH=0,qn=Uy;Zx kq(){G=(Qq;qn=(jq+G>=Uy)?(Uy/(jq+G)):2.0 Wg jb(Wf&r3){p=r3;q4.Xu N,0);We;za=xx(p);yh(p,Gi,Ei);kq()Wg ze(W3 c){Ua<=c Vl{q4[Ur]=k;PO[Va=PO[k]+qR[Ur];PP[Va=PP[k]+x7[Ur];}Yk=E a-1,0);k<=c Vl uv(k)Wg uv(Ji U2=Ur U v=Vi<N?p[Va:N;zu[u]=v<N?Kh:0;lw[u]=X0(fk[X4)Jj qE()Q7 wh(G)-Q6)za*qw-0.002*qH Qd at(Ji)Q7(k<0||k>=N)?-1:Ur;}Hr qt{S xe=0,Kz,ps=0,pw=0,j=0;ll dC=0;};Y2 Zj uw Yz{Z a<0||b<0?0u:qd[a][b]Q3 z3(Yb,Q1 J Yy=X1;S pa=Xq(a-1),x1=V[a],xb=V[b-1],y1=V[b],yc=Hs],nc=Xq(c+1);Zj o1=uw(pa,x1),o2=uw(xb,y1),o3=uw(yc,nc),n1=uw(pa,y1),n2=uw(yc,x1),n3=uw(xb,nc);W1)+(n2&qP)+(n3&qP))-Hi&qP)Jf Qr);ll OA=Wt,PA=Wu,OB=Yi[c+1]W2[b],PB=Yo[c+1]Qa[b];V6=OB*PA-OA*PB;}Vz qk(J5=c-b+1;if(dy<=dz){Ua<b Vl F y:xw[Xn]J q=Yp[y]X q>=b&&q<=c Z7}}Yv{Yk=b;k<=c Vl F x:kh[Xn]J q=Yp[x]X q>=a&&q<b Z7}}Yc}Vz vi(J5=c-b+1;Ua<b Vl Jk+dz>hi[Xn]Z7 Yk=b;k<=c Vl Jk-dy<lo[Xn]Z7 Z qk(Xw Q3 ux(Ya J*p=V.Ve+O,x=Vv-O,y=Uk-Vv,t P X x<y){Zz t,p,Y1*x)Qb(p,p+x,Y1*y);Zz p+y,t,Y1*x)Wc{Zz t,p+x,Y1*y)Qb(p+y,p,Y1*x);Zz p,t,Y1*y);}Hd Q3 wj(Yb,Q1 Qn;S Wm],a=Xq(p1-1),b=V[p1+1],c=V[p2-1],d=Xq(p2+1);Zj o1=uw(a,x),o2=uw(x,b),o3=uw(c,y),o4=uw(y,d),n1=uw(a,y),n2=uw(y,b),n3=uw(c,x),n4=uw(x,d);W1)+(n2&qP)+(n3&qP)+(n4&qP))-Hi&qP)+(o4&qP)Jf Xj+(n4 Qr+(o4 Xj);ll OM=Yi[p2]W2[p1+1],PM=Yo[p2]Qa[p1+1];V6=(qR[y]-qR[x])*PM+qR[y]*x7[x]+OM*x7[x]-qR[x]*x7[y]-OM*x7[y];}Vz xy(Z9 Qn,Wm]I z:xw[x]J q=Yp[z]X q>p1&&q<=p2 Z7}F z:kh[y]J q=Yp[z]X q>=p1&&q<p2 Z7}Yc}Vz vz(Z9 Qn,Wm]X hi[x]<p2||lo[y]>p1 Z7 Z xy(Xw Q3 wk(Ya){Ug(V[O],V[X1]);Hd;}Y2 S p5(RNG&zi Q N<=1)Z 1;Zn r=Vu;Zj r4=Qe(r V5,r5=Qe r;S lim=(r5<3435973837u)?L Ue,12):(Ue)Ww 1+Q9)r4*Qe lim)V5 Xm Zl<Yq>>q7;T Yq>v0,jf;Xf v1 P,vh P,qo Kd,jg,uy,kr;Xl q3;Xf bi Kd,c8;T ll d3 Kd;Xl d4 P,w2 P;Xe uz(){W9{S l=0,n=0;ll a P;Wy)if(u!=v Q ww(Qj||U6<=Qi)++l;X7!ww(v,u)&&Wd<Wr)a K7=qR[v]*x7[u]-qR[u]*x7[v];}sort(a,a+n);ll*p=d3[u];p[l]=0;Wi<n;++k)p[l+Va=p[l+k]+a[k]U x=d4[u]=E l,Qi),y=w2[u]=L l+n,Wr);ll z6=*min_element(p+x,p+y+1)I k=x;k<=y Vl Ur-=z6;}W9 Wy J l=E d4[u],d4[v]-1),r=L w2[u],w2[v]-1)X l>r){bi[X4=1e5;B}A f=Xb k){Z d3[u][k]+d3[v][Va;};Vk l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yv r=m;}bi[X4=qw*f(l);}}Xe jl(Y t){jg=.72;uy=.55;kr=.48;q3=4;F u=0;u<N;++u)F Vc++v)qo[X4=pz(Qj?sv(Qj*t-Hm*rv(Qj-c8*bi[X4:-1e9;H0<q3;He,V4=qm;F Z0++j Wp q=z7%2?qo[j]Le[j]X q>qm)V4=qm,qm=q;X7 q>V4)V4=q M qm<-10)qm=0;if(V4<-10)V4=qm;Y&x=z7%2?vh[i]:v1[i];x=.55*x+.45*(uy*V4+(1-uy)*qm);}}}Xe js(Yb){H0<2;He;F Z0++j Q Yp[z7%2?i:j]==1+Yp[z7%2?j:i]Uj q=z7%2?qo[j]Le[j];qm=E q,qm)M qm<-10 Uj&x=z7%2?vh[i]:v1[i];x=(x+qm)*.5;}}}Xe z4(){q7.Xu N,{}Vs++a Ki&jc=q7[a]I b=0;b<N;++b)if(pz(K6)jc.Z3 b)U ql=L 24,S(jc Y8));partial_sort(jc.Zy,jc.Zy+ql,jc.Qf,Xb x,S y){Z qo[a][x]-jg*vh[x]>qo[a][y]-jg*vh[y];});jc.Xd(ql);}v0.Xu(Zm)N*24,0);jf.Xu N,0 Vs++a){jf[a]=(S)q7[a]Y8;Hn(q7[a].Zy,q7[a].Qf,v0.Zy+Qw)a*24);}}Zu p6{S qr P[16];D Wv c9 P[16][16],x8 P[16];Zx vl(){Y9)Jp<ql;j J0 n=0;Wi<ql Vl if(qr[i][k]>=0&&qr[i][k]!=qr[Vp)c9[Vp K7=k;x8[Vp
=n;}}S p7(S i,S j,D p8 J n=x8[Vp;Z n?c9[Vp[(p8*n)>>8]:j Qd ql=0,qj=Wx kd[16]{};Zx d5(Yb,Y ks Q ql==16 J bj=0,d6=-1,w3=Jl r6[16]{}Ub<Ue;++k Ki jc=qr[Xn]Ku<16;j++)r6[j]+=jc[j]==V[Va;}Z6<16;i++Q r6[i]>d6)d6=r6[i],bj=i;if(kd[i]<kd[w3])w3=i;}qj=d6*10>=N*9?bj:w3;if(ks<kd[qj])Z;}kd[qj]=ks;U8)qr[Vg]][qj]=Xq(i+1);qj=(qj+1)&15;ql=L ql+1,16);vl();}};T p6 qg;Xl zb P,zf P;Xl p9 P,xz P,na;Xl ga,v2;Xf gb,yq;Xe j2(V7&zi Q N<4)Z;Xf ev P,w4 P;Z6+1<N;++i J a=Vg],b=Vg+1];ev[i]=sv(K6 Vw(K6 U w5 Yr j=0;j<Xr;j++)w5+=qg.qr[a][j]==b;p9[a]=w5;ev[i]+=gb*(Uh+40*X3)*w5/16.;w4[i]=ev[i];}na=0;p9[V.back()]Yr Zp if(p9[j]<ga)xz[na++]=j;S gc=((Ue)*58)/100;X2(w4,w4+gc,w4+(Ue))C thr=w4[gc]U q2=0;U8 Q i+1==N||ev[i]<thr||i-q2+1>=16||!Vn(16)){Yk=q2;k<=i;++k){zb[Xn]=i-Vi;zf[Xn]=k-q2+1;}q2=i+1;}}}Xl v3 P,xf=0;Xf yr P;Xe kt(Yb){T pair<Y,S>xd P;S n=0;Yk=0;Vi<N;++k J a=Xn,b=V[Va C v=sv(K6 Vw(K6;xd K7={v-E v,yr[a])-kr*vh[b],a};}xf=E 1,L n,N/10));X2(xd,xd+xf-1,xd+n);Z6<xf;++i)v3[i]=xd[i].V4 Xm Yh jt(V7&zi,Q1,D qe=0){Zn r0=Vu;Zj b0=Qe(r0 V5,b1=Qe r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Q9)b1*Qe N)V5,y;{Yf xb=Yp[v3[((b1 Wb)*Qe xf)Wb]],msk=-(S)((xf!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yf px=V[x];H Zj cs=L qe?qe:24u,Qe jf[px]);Zn r1=Vu U v4=0;if(qe K8&&(r1 V5<1073741824u J v=qg.qr[px][Vn(Xr)U9 y=X6;}X7!cs||Qe(r1 V5<687194767u)y=Q9)Qe r1*Qe N)V5;Yv{Zj k1=1u+Qe(((Zn)Qe r1*cs)V5 U ys=v0[Qw)px*24+Vn((S)k1)];y=Yp[ys&0xFFFF];v4=ys Wb M Js Z7 Zn r2=Vu U r7=(qe||Qe(r2 V5<2576980378u)?L 6,N):N;S j3=1+Q9)Qe r2*Qe r7)V5 Ht lt=x<y;Yh sd=(r2&1ULL)!=0;if(v4&&((r2>>40)&3ULL))sd=(v4==2)X qe&&((r2>>42)&7ULL)<3ULL J r8=sd?zb[V[y]]:zf[px];j3=r8 Qd a1=sd?x+1:E 0,x-j3+1),b1p=sd?y:x+1,c1=sd?L Ue,y+j3-1):y-1;S b2=sd?L x,y+j3):E y+1,x-j3+1);V2=0;O=lt?a1:y;Vv=lt?b1p:b2;X1=lt?c1:x;z3(Xw;Yc}if(N>=3&&b1<1073741824u J p1=Vn(N),d=1+p5(zi),p2=p1+d;if(p2>=N Z7 V2=1;O=p1;X1=p2;Vv=-1;wj(Xw;Yc}Zj rl=Qe(Vu V5 U je=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)je=4+Vn(5)U d=p5(zi),i=Vn(N)Ht fw=(Vu&1ULL)!=0;V2=0;O=fw?i:i-d;Vv=fw?i+je:i;X1=fw?i+je+d-1:i+je-1;if(O<0||Vv<=O||X1<Vv||X1>=N Z7 z3(Xw;Yc}Vz r9(V7&zi,Q1,S j7,S ua){Zn r=Vu U x=Vn(N),y X(r&7)<2&&xf)x=Yp[v3[Vn(xf)]]U u=V[x]X(r&24)&&K9)y=Yp[v0[24*u+Vn(1+Vn(L 12,K9)))]Xs];X7(r&32)K8 J v=X5[Vn(Xr)U9 y=X6 Wc y=Vn(N)X Js Wn a=L x+1,y),c=E x+1,y)U p=1+Vn(j7),q=1+Vn(j7)X(r&192)Jy)p=zb[V[y]],q=zf[u]X((r>>12)&15)<(D)ua)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wc b=a+p,d=c+q;if(a<0||b>=c||d>N K0=d-1;m.j=c;A bk=Vq J x=Xq(i-1),y=Xq(j-1),v=Xq(i),w=Xq(j)Lf(y,w),t=sr(x,w),z=Lg);};bk(a,c);bk(b,d);V6=(Yi[d]W2[b])*(Yo[c]Qa[a])-(Yo[d]Qa[b])*(Yi[c]W2[a]);Yc}Vz ub(Z9 Qp;Ua<b Vl F v:xw[Xn])if(X6>=b&&X6<d Z7 Yk=c;k<d Vl F v:kh[Xn])if(X6>=b&&X6<c Z7 Yc}Vz w6(Z9 Qp;Ua<b Vl Jk+d-b>hi[Xn]Z7 Yk=c;k<d Vl Jk+a-c<lo[Xn]Wn xt=d-c-(b-a)X xt)Yk=b;k<c Vl Jk+xt<lo[Xn]||k+xt>hi[Xn]Z7 Z ub(Xw;}Xe wl(Ya Qp;S uc P;A p=V.Ve;Hn(p+a,p+b,uc);Hn(p+c,p+d,Kw)Qb(p+a+(d-c),p+b,(c-b)*Y1);Hn(uc,Kw,p+d-(b-a));Hn(Kw,Kw+(d-c),p+a);s.ze(a,d-1);}Vz xh(Z9){Z V2==2?w6(Xw:V2==0?vi(Xw:vz(Xw Q3 xg(Ya Q V2==2)wl(Xw;X7 V2==0)ux(Xw;Yv wk(Xw;Uq);}J9 xl(Z9,S w7,Y qf=Uy Q w7==0)Z-Q6)V6*qw;Xy v=wi(s.G,X3,Q6)m.ps*0.001)-qf*Q6)V6*qw-Q6)Q2*2e-6;Z(Ut+V6>qQ&&V6>0)?Ym:v;}Xf u0(V7&zi,S w7 Wp fl=Jl d7 Yr it=0;it<4000&&d7<600;it++){Jc,m,w7)X d<0&&isfinite(d)){fl+=-d;d7++;}}Z d7?(fl/d7)/0.9:1e-6 Xm qc xm;Xf ku=Ym;Xe qu
(Yb Q Ut>qQ)Z;Y f=s.qE(Jx f>ku){ku=f;xm=s;}}Xe ud(Z4,RNG&zi,Y qy){qc kv=s;Y T0=u0(s,zi,0),qO=T0,zn=Uy/qO,q2=Yl Zg long it=0;Ut>qQ;it++Q(it&255)Jy Wp t=Yl Jd/E 1e-9,qy-q2);qO=T0*pow(1e-4,q0);zn=Uy/qO;}Jc,m,0)X d<0&&zi.uni()>=us(d*zn))J4 X Ut<kv.za)kv=s;}s=std::move(kv);}Zu qb{T Qc qp=1000000;Yh zv=Zo S qz=0,q1 P={},qN[Kf,zk P;Yn)X0 w8[528]{},w9[528]{},qo[528]{},d8[32],d9[32];Zx nb(W3 e){F g=a>>4;g<=(e-1)>>4;g++)d8[g]=nd(*Uz(w8+16*g)),d9[g]=nd(*Uz(w9+16*g))Wg ne(Yb){Wi<N;++k J&w=zk[Xn];w=Xx w+(qN[k]?2:-1),4,20);}jb(s)Ub<N;++k)q1[Va=q1[k]+qN[k];qz=q1[N];}Xl qv(S v,Ji){Z E{0,Wd-k,k-U6})Wg ke(Yb,Ji J v=Xn;w8[k]=Wd-k;w9[k]=k-U6;qo[k]=zk[v];qN[k]=qo[k]*qv(v,k)Wg jb(Yb){Wi<N;++k)ke(s,k)I k=N;k<528 Vl w8[k]=w9[k]=-9999;F g=0;g<32;g++)d8[g]=d9[g]=-9999;nb(0,N)Qd zg(H Q1)Q7 qz?q1[Uk]-q1[O]:0 Qd fm(W3 e,S sh)H{S z=0;Ua<e Vl{Yf d=E{0,w8[k]-sh,w9[k]+sh}Jx d>8)Z qp;z+=d*qo[k];}Z z Qd v5(W3 b,S e)H{T H VH id=Qt,7,8,9,10,11,12,13,14,15};D wm[2][2]={}I r=Hf=r?a-b:e-b,z8=r?b:a,to=r?e:b,g0=z8>>4,g1=(to-1)>>4,i0=(z8+15)>>4,i1=to>>4;F h=g0>>4;h<=g1>>4;h++){VH x=(Uz d8)[h]-sh,y=(Uz d9)[h]+sh;x=x>y?x:y;H VH q=id+X8(h*16)X!nf((x>8)&(q>=i0)&(q<i1)))Z qp;wm[r][h]=hc((x>0)&(q>=g0)&(q<=g1));}Xc!(wm[0][0]|wm[0][1]|wm[1][0]|wm[1][1]))Z 0;VH fl{},bad{}I r=Hf=r?a-b:e-b,z8=r?b:a,to=r?e:b;F h=0;h<2;h++)for(D f=wm[r][h];f;f&=f-1,H5 g=h*16+(Vh(f)>>1);H VH k=id+X8(g*16);VH u=(Uz w8)[g]-sh,v=(Uz w9)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=z8)&(k<to)?u:(VH){};bad|=u>8;fl+=u*(Uz qo)[g];}Xc!nf(bad))Z qp;VI t=((VI)fl<<16 Wb)+((VI)fl Wb)Ww t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}V3<class ng>S xr(Z9,S kw,ng)H{if(zv)Z 0;H Yd=X1,j=m.j,d=c+1;S z;if(V2==2){z=0;Yf t[3][3]={{a,b,d-b},{j,d,a-j},{b,j,d-j-b+a}}Zg A&q:t){Yf x=fm(q[0],q[1],q[2]Jx x==qp)Z x;z+=x;}Z z-kw M V2 J Vb[c],u=qv(x,c),v=qv(y,a)X E Qj>8)Z qp;Z qo[a]*u+qo[c]*v-qN[a]-qN[c]M w9[a]+c-b+1>8||w8[b]+b-a>8)Z qp;z=v5(a,b,d)Ww z==qp?z:z-kw Wg jm(Z9,S q6 Q zv)Z;Yf bl=qz;qz+=q6;Yf a=O,c=X1;if(V2==1){ke(s,a);ke(s,c)Wc Ua<=c;++k)ke(s,k);nb(a,c+1)X qz){Yk=bl?a:0;k<=(bl?c:Ue);++k)q1[Va=q1[k]+qN[k]X bl&&q6)Yk=c+2;k<=N Vl q1[k]+=q6;}}};Xf gf;T Xy ue=0.253,gg=1.29,u1=1.16;T Xy hd=2.4;Xe mc(Yb,Kb J i=Ws,ql=Wx r=1./(W7)C xd[24],zj=0.002+100.0*X3;S*jc=v0.Ve+24*u;F v:q7[u]J j=X6,p=Xq(j-1)C uv=sv(Qj Vw(Qj,he=sv(p,v)Vw(p,v)U dv=V8(v,i+(i<j)),du=V8(u,j-(i<j));ll rg,rh;if(i<j){ll om=Yi[j]W2[i+1],pm=Yo[j]Qa[i+1];rg=qR[v]*pm-x7[v]*om;rh=om*x7[u]-pm*qR[u]Wc{ll om1=Yi[i+1]W2[j+1],pm1=Yo[i+1]Qa[j+1],om2=Yi[i]W2[j],pm2=Yo[i]Qa[j];rg=om1*x7[v]-pm1*qR[v];rh=qR[u]*pm2-x7[u]*om2 Jj gh=zj*L 0.5,0.06*dv)+Xx 0.65*Y(rg)H6)C gi=zj*L 0.5,0.06*du)+Xx 0.65*Y(rh)H6)U ys=((gh<=gi?2:1)<<16)|v;Y yt=p<0?0:he-v1[p]C zm=uv-gf*bi[X4-kr*yt-(1-kr)*vh[v]*jg-L gh,gi)-zj*(0.25*abs(i-j)/N)X p>=0)zm-=yq*zj*(p9[p]/16.0)X v==q7[u].front())zm+=.35*zj;Y z=uv*r,reg=z-(vh[v]+v1[u])*r,di=abs(i+1-j),hf=r*bi[X4 C pu=rh*(r*qw),pv=rg*(r*qw)C kx=Xx L pu+.1*du,pv+.1*dv),-1.,3.)C xv=.29*L 8.,.2*L du,dv))-.74*Jm.2*du)-.54*Jm.2*dv)C x0=1.9*z+3.02*reg-1.16*E 0.,reg)-1.18*yt*r-1.37*Jm hf);x0+=xv-.4*L 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q7[u].front());x0-=gg*(p>=0?p9[p]/16.:0.);x0-=u1*(.39*Xx pu,-1.,3.)+.25*Xx pv,-1.,3.)-.24*Xx L pu,pv),-1.,2.)+.71*kx+.51*Xx kx,0.,2.));zm=(1.-ue)*zm*(r*4.9)+ue*x0-hd*(i+1==j)U k=ql++;Vk k&&xd[k-1]<zm){xd[k]=xd[k-1];jc[k]=jc[k-1];--k;}xd[k]=zm;jc[k]=ys;}}Xf ju(Yb Wp fl=0.0;F Vc++v)fl+=abs(Y(qR[
v])*Yo[N]-Y(x7[v])*Yi[N])*qw;Z Xx 0.003*N/(fl+0.1),0.45,4.0);}Xl ky P[32],md[25][32];Xe me(Kb,D sh J cs=L sh,(D)K9);Z6<32;++i J h=md[cs][i];ky[u][i]=cs?v0[u*24+h]:u;}}Xe mf(D sh){Z6<=N;Uu qd[i][N]=qd[N][i]=0;Yk=1;k<=24;++k Wp gj=0,g=Jl j Yr i=1;i<=k;++i)g+=Uy/i;Z6<k;++i){gj+=g/k;g-=Uy/(i+1);Vk j<32&&(j+.5)<32*gj)md[k][j++]=i;}}F u=0;u<N;++u){me(u,sh)I Vc++v)Kh=(Jg);}}Xl mg=2,hg=6,mh=3;Vz gk(V7&zi,Q1){Zn r=Vu U u=U5 Zn(Zj(r))*N)V5 X S(r>>K1(r Wb Xs)*na)Wb];X7(r&3)Jy&&xf)u=v3[((r Wb Xs)*xf)Wb]U id=0,x=Ws,e=ky[u][(r>>35)&31]U v=e Xs;if(U5 r>>47)&7)<mg K8){id=((r>>56)*Xr)>>8;v=X5[id]X v<0||Xq(x+1)==v){id=qg.p7(u,id,(r>>4)&255);v=X5[id U9}e=v Qd y=X6 X Js Z7 Yh xn=x<y;Yh q9=((e Wb)&&((r>>40)&3))?Yh(e U4:Yh(r>>42&1)U j3=1+U5(r>>50 Xs)*hg)>>14)X U5 r>>43)&7)<mh)j3=q9?zb[v]:zf[u];{if(q9?(x+S(xn)<Wd-8||x+S(xn)>U6+8):(y-S(xn)<Qi-8||y-S(xn)>Wr+8)Z7 Xc!(e Wb)&&mg>S(r>>47&7)K8 J bn=id;j3=1;if(q9){Vk y+j3<N&&qg.qr[V[y+j3-1]][bn]==V[y+j3])++j3 Wc{Vk x>=j3&&qg.qr[V[x-j3]][bn]==V[x+1-j3])++j3;}}S z=q9?y+j3:x+1-j3;S a=O=xn?L x+1,E 0,z)):y;S b=Vv=xn?(q9?y:x+1):L x,E y+1,z))U c=xn?E y,L N,z)):x+1;X1=c-1;S i=a?V[a-Kn,j=V[b-1],k=Hs-1],qS=V[a],qN=V[b],qM=c==N?N:Hs];Zj g=qd[i][qN]+qd[j][qM]+qd[k][qS],h=Vj[i]+Vj[j]+Vj[k];m.ps=S(g&Yu-S(h&Yu;Q2=S(g Xj-S(h Xj;V6=(Yi[c]W2[b])*(Wu)-(Yo[c]Qa[b])*(Wt);Yc}Xl kf P[6],xc P,fm;Xf gl,x9;T X0 jh Kd;Y2 S kz(Yb,W3 c U2=V[a-1],v=Hs-1],Vb[c]Ww jh[u][y]+jh[v][x]-jh[u][x]-jh[v][y];}Xe uf(Yb,Kb J a=Ws+1,n=0,k[6]X a<N)F z=0;z<K9;z J0 b=Yp[v0[24*u+z]Xs]U d=abs(b-a)X!b||d<2 Wh v=V[b-1],Vb[b]U qS=V8(x,b)+V8(y,a)U qQ=V8(u,b-1)+V8(v,a-1)U g=kz(s,K6-S(gl*28000*Q6(d)/N+.16*L 9,L qS,qQ)))Jx n>=6&&g<=k[5]Wh t=L n,5);Vk t&&k[t-1]<g)k[t]=k[t-1],kf[u][t]=kf[u][t-1],--t;k[t]=g;kf[u][t]=y;n=L 6,n+1);}xc[u]=n;}Vz gm(V7&r,Q1,S j7,S ua U2=Xh(N),x=Ws+1 X!xc[u]||x>=N Wn y=Yp[kf[u][Xh(1+Xh(xc[u]))]]X x>y)Ug(x,y)X!x||x+1>=y Wn Kz,d=Wx qm=-1e99;Jp<fm;j++){Zn w=Kj U i=1+U5(w V5*j7)V5 U k=(w&15)<(D)ua?i:1+U5(w>>8 Xs)*j7)Wb)U qS=x-(w&16?i:0),qM=y-(w&16?k:0),qQ=qS+i,qN=qM+k X!qS||qS<0||qQ>=qM||qN>=N Wh f=w&16?kz(s,qS,qM):kz(s,qQ,qN);ll za=(Yi[qN]W2[qQ])*(Yo[qM]Qa[qS])-(Yo[qN]Qa[qQ])*(Yi[qM]W2[qS])C q=f-za*x9;if(q>qm)qm=q,a=qS,b=qQ,c=qM,d=qN,V6=za M!a K0=d-1;m.j=c;A jd=Vq J x=Ha,y=V[j-1],v=Vg],w=V[j]Lf(y,w),t=sr(x,w),z=Lg);};jd(a,c);jd(b,d);Yc}Xf k2[4096];Xl mi,mj;Vz fan(V7&r,Q1,Xv gn,Y&zo){Zn a=Kj,b=Kj U u=U5 Zn(Zj(a))*N)V5 X S(a>>K1(a Wb Xs)*na)Wb];X7!(a&3)&&xf)u=v3[((a Wb Xs)*xf)Wb]U i=Ws+1,e=ky[u][a>>35&31],v=e Xs;if(S(a>>46&7)<mg K8){v=X5[(a>>56)*Xr>>8 U9 e=v Qd j=X6 X i==j||i-1==j Z7 Yh q9=e Wb&&(a>>40&3)?Yh(e U4:Yh(a>>42&1)X q9?V8(v,i-(i>j))>8:V8(u,j-(i<=j))>8 Wn x=i==N?N:Vg],y=!j?N:V[j-1];ll q=Yi[j]W2[i],p=Yo[j]Qa[i]C qJ=qw*qf*p,qI=qw*qf*q;S j3=S(a>>43&7)<mh?(q9?zb[v]:zf[u]):1+U5(a>>50)*mj)>>14)U mn=i<j?(q9?j+1:0):j+1,mx=i<j?(q9?N:i-1):i-1;if(mn>mx Wn k=q9?L mx,j+j3):E mn,i-j3);Zj l=Kh,h=Vj[u]+Vj[y];Xy zj=X3*Uh;Y th=1/zn,qm=Jl ml=-1;Hp=0;t<mi;t J0 w=k+(q9?t:-t)X w>mx||w<mn)w=q9?mn+t-1:mx-t+1;if(w<mn||w>mx)Yw S o=w?V[w-Kn,d=w<N?V[w]:N;Zj ge=l+qd[y][d]+qd[o][x],kw=h+Vj[o]U dg=S(ge&Yu-S(kw&Yu,dr=S(ge Xj-S(kw Xj C z9=k2[b&4095]*th;Y z=gn+dg*zj-dr*2e-6-(Yi[w]W2 W4*qJ+(Yo[w]Qa W4*qI+z9;if(z>qm){qm=z;zo=z9;ml=w;m.ps=dg;Q2=dr;Yw}b>>=12 M ml<0 Z7 k=ml;O=L{i,j,k});X1=E{i,j,k})-1;Vv=i+j+k-O-X1-1;V6=(Yi[k]W2 W4*p-(Yo[k]Qa W4*q;Yc}Xl ug,v6;Kc hh(Ya,qb&w,Y z9,Kt,RNG&r J Yy=Uk;Yh zt=b-a<c-b;
if(L b-a,c-b)>4||c-a<3 Z7 Zn wn[8]={}Ho&jc=zt?kb:kj;A jd=Xb v Ki*p=&jc[ki*v]I z=0;z<ki;z++)wn[z]|=p[z];}U l=zt?b:a,h=zt?c:b;Yk=zt?a:b;k<(zt?b:c)Vl jd(Xn)U p P,t P,n=0,f=0;Yh mm=v6&&Xh(16)<v6;S j4=-1;F d=0;d<h-l;d J0 k=zt?l+d:h-d-1,x=Xn;Yh mo=wn[x>>6]>>(x&63)&1 X!mo&&mm&&k==j4){mo=Jz jd(x)M mo Q n>=ug Z7 t K7=x;if(mm&&((zt?zb[x]:zf[x])>1))j4=k+(zt?1:-1)Wc p[a+f++]=x M!n||!f Z7 if(zt){Hn(V.Zy+a,V.Zy+b,p+a+f);Hn(t,t+n,p+c-n)Wc{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hn(V.Zy+b,V.Zy+c,p+a+n)Qd dg=0,de=0,xr=-J2,u=Xq(a-1),v=u;ll po=Yi[a],dc Yr i=a;i<=c;i J0 x=i==c?Xq(c):p[i],y=Xq(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xp-S(k&Xp;de+=S(j U4-S(k U4;u=x;v=y;if(i==c)Yw S d=V8(x,i)X d>8 Z7 xr+=d*w.zk[x];dc+=(po-Yi[Yp[x]])*x7[x];po+=qR[x]M Ut+dc>qQ||dg*Uf-de*2e-6-qf*dc*qw+z9<=qa*xr Z7 Hn(p+a,p+c,V.Zy+a);s.ze(a,c-1);Ut+=dc;s.Gi+=dg;s.Ei+=de;s.kq();w.jm(s,m,xr);Yc}Xf yu[65536],bo,vm;Xl gp,bp;Kc mp(V7&r,Q1,Xv qa,Y&zo J a=(xf&&Xh(4)Jy)?(Yp[Qx]+1)%N:Xh(N)U je=L N-a,Xh(16)<bp?zb[V[a]]:1+Xh(gp))U b=a+je,Vb[b-1],fc=0,fd=N-je;F i=a;i<b;i++U2=Vg];fc=E fc,Qi-i+a);fd=L fd,Wr-i+a)I v:kh[u])if(X6<a)fc=E fc,X6+1)I U7)if(X6>=b)fd=L fd,X6-je)M fc>fd Wn l=Xq(a-1),h=Xq(b)Ho zm=Vq){Zj z=uw(Hb Ww S(z&Yu*X3*Uh-S(z Xj*2.e-6;}C jg=qf*qw*(Wu),bq=qf*qw*(Wt)C c0=zm(l,x)+zm(y,h)-zm(l,h)-jg*Yi[a]+bq*Yo[a];D hj=Kj Xs;Y qO=bo/zn,ss=Jl q4=-1;Y qm=c0+qO*vm*yu[Kj Xs]-L 2.e-3,qa*8)I k=fc;k<=fd+je;k++Q(k>=a&&k<=b)||(k<a?k:k-je)<fc||(k<a?k:k-je)>fd Wh i=Xq(k-1),j=Xq(k)C z=zm(i,x)+zm(y,j)-zm(Hb-jg*Yi[k]+bq*Yo[k]C nx=yu[(hj+k)Xs]*qO;if(z+nx>qm)qm=z+nx,q4=k,ss=nx M q4<0 Z7 O=L a,q4);X1=E b,q4)-1;Vv=q4<a?a:b;z3(Xw;zo=E 0.,ss);Yc}Xl ni,u2 P[12],nr P;Xe zr(){Wy J n=Wx p4[12]Ka{if(qo[X4<-1e6 Uj x=qo[X4-jg*v1[u]U t=L 11,n)X n==12&&x<=p4[11])B Vk t&&x>p4[t-1])p4[t]=p4[t-1],u2[v][t]=u2[v][t-1],t--;p4[t]=x;u2[v][t]=u;n=L 12,n+1);}nr[v]=n;}}Xl k3;Xf jo,zl,k4;Xf yv,mr,ms,xa;T array<ll,3>mt[24];Xl q8;Xl nj,k5;Xf yw;T Vm fn Kd;Xl br,mv;V3<class qO,class qC>AL Y2 Zx swing(qO*qS,S x,S y,S W8,S V4){qO t[528];Yf n=x+y,W=32/sizeof(qO)Ho zo=[](qO*to,H qO*z8,S n,qO jd)AL{S i=0;qC v Zg;i+W<=n;i+=W){Zz&v,z8+i,32);v+=jd;Zz to+i,&v,32)M i<n Q n>=W){Zz&v,z8+n-W,32);v+=jd;Zz to+n-W,&v,32)Wc for(;i<n;Uu to[i]=z8[i]+jd;}};zo(t,qS,n,0);zo(qS,t+x,y,W8);zo(qS+y,t,x,V4)Q3 uh(H2 Q1,S q6 Q w.zv){xg(Xw;Z;}Yf a=O,x=Vv-a,y=Uk-Vv,n=x+y,e=a+n,q=L x,y)U*p=V.Ve X q<=4){T Wo id=Qt,7};T H VS is=Qt,7}Ht up=x<=y;Yf l=n-q,z8=up?q:-q,W8=up?0:q,cz=a+(up?l:0),hl=up?a:Vv;Yf dO=up?S(Yi[a]W2[Vv]):S(Yi[e]W2[Vv]),dP=up?S(Yo[a]Qa[Vv]):S(Yo[e]Qa[Vv])U wo[4]Ub<q Vl wo[k]=p[hl+k]U*H TO=(S*)Yi+1,*H TP=(S*)Yo+1;A xt=Xb o)AL{Yf k=a+W8+o;Wo in=id<l-o;H VS is2=is<X8(l-o)Ho nk=Xb*qS,S jd)AL{VI v,w;Zz&v,qS+k+z8,32);Zz&w,qS+k,32);v=in?v+jd:w;Zz qS+k,&v,32);}Ho nm=[&](X0*qS,S jd)AL{VS v,w;Zz&v,qS+k+z8,16);Zz&w,qS+k,16);v=is2?v+X8(jd):w;Zz qS+k,&v,16)Ww v;};nk(p,0);nk(TO,dO);nk(TP,dP);nm(w.w8,z8);nm(w.w9,-z8);nm(w.qo,0);}X up)F o=0;o<l;o+=8)xt(o);Yv F o=(l-1)&~7;o>=0;o-=8)xt(o)U uo=TO[cz-1],up2=TP[cz-1]Ub<q Vl{Yf v=wo[k],z=cz+k;H A&f=yl[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.w8[z]=f.e-z;w.w9[z]=z-f.l;w.qo[z]=w.zk[v];}Ua<e Vl Yp[Ur]=k Wc{S*z=p+a,t P X x<y){Zz t,z,Y1*x)Qb(z,z+x,Y1*y);Zz z+y,t,Y1*x)Wc{Zz t,z+x,Y1*y)Qb(z+y,z,Y1*x);Zz z,t,Y1*y);}ll o=Yi[a],r=Yo[a]I k=a;k<e;k J0 v=Ur;A&z=yl[v];X6=k;Yi[Va=o+=z.o;Yo[Va=r+=z.p;w.w8[k]=z.e-k;w.w9[k]=k-z.l;
w.qo[k]=w.zk[v];}}w.nb(a,e)U bl=Hu;Hu+=q6;if(bl||Hu J q2=bl?Jn[a]:0;Ua<e;k+=8){VS u,v,c;Zz&u,w.w8+k,16);Zz&v,w.w9+k,16);Zz&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yt(u,VI);Zz w.qN+k,&d,32);}Ua<e Vl Jn[Va=q2+=w.qN[k]X Hu Q!bl)fill(Jn+1,Jn+a+1,0)X!bl)fill(Jn+e+1,Jn+N+1,q2);X7 q6)Yk=e+1;k<=N Vl Jn[k]+=q6;}Xc O)s.uv(O-1);s.uv(O+y-1);s.uv(X1);Uq);}Zu vn{S u3 P[16],qj=0;Yh xz=Zo Zx x4(){W9 Y0(u3[u],16,-1)Ka Hp=0;t<Xr;t J0 v=X5[t]X v>=0)u3[v][t]=u;}}Zu nn{S i,j,k;}U gq(Yb,S g,nn*hn,S ri Q!xz||Xr<4)Z 0;Yf u=V[g-1],v=V[g]U m=0,l=0,r=0,kw[4],kc[4],t=qj;A no=Vq,Ji Q i<j?(k<i||k>j):(k>j&&k<i))hn[m++]={i,j,k};}X++qj>=Xr)qj=0;A jd=Vq,S t J a=Ha,b=V[j]U h=i-1,k=j+1;h=E 0,i-zf[a]),k=L N,j+zb[b]);no(i,j,k);no(i,j,h);};Qc wp=2;F z=0;z<Xr;z++){t=(t+1==Xr?0:t+1)U a=u3[v][t],b=X5[t]X a==u||b==v Wh i=a==-1?-1:Yp[a]+1,j=b==-1?-1:Yp[b]X i==-1&&j==-1)B Yh p=l<wp&&a!=-1&&i!=g+1,q=r<wp&&b!=-1&&j+1!=g;F x=0;x<l;x++)if(kw[x]==a)p=Zo F x=0;x<r;x++)if(kc[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)no(g,j,i)X p){kw[l++]=a;jd(i,g,t)M q){kc[r++]=b;jd(g,j,t)M l>=wp&&r>=wp)Yw}Z m;}}zx;Zu Tide{S at=2048;Vm gs[32768]U x4(ll c,ll g,ll e)H{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Yh mw(Z9,Y wq)Q7 Vm(at-gs[x4(Ut+V6,s.Gi+m.ps,s.Ei+Q2)])<=32 Wg x5(Yb){gs[x4(Ut,s.Gi,s.Ei)]=++at;}}v7;Xl vo[24][3],bt[24][3];Zu ho{Y zh=0,u4=0,j8,j5,jv,z6=0,rr[Hq,bb[Hq;R rf[Hq,bf[Hq;Zx jb(){zh=0 Wg jm(Yb,Y q0){j8=Uf;j5=W7 C x6 P;Xz(v1,N,rr);Xz(vh,N,bb);rr[N]=bb[N]=-1e9;Wi<Ue;k++U2=Xn,v=V[Va;D e=Vj[u];x6[k]=v1[u]+vh[v]-(e&Yu*j8+(e Vd Qd x=Ue-E 1,N/32);X2(x6,x6+x,x6+Ue)C h=x6[x]+.035*j5 X!z6)z6=h;Yv z6+=.22*(h-z6);u4=E.03*j5,z6);zh=.855;zh*=Xx.958-q0,0.,.16)*6.25;jv=.70*j5;F u=0;u<=N;u++)rf[u]=R(rr[u]-u4),bf[u]=R(bb[u]);}Z2 R c2(Kb,S v,Zj e)H{Y z=rr[u]+bb[v]-(e&Yu*j8+(e Vd;Z R(zh*Xx z-u4,0.,jv));}Z2 Y yx(S x,S y,S z,S qS,S qQ,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q7 c2(x,qQ,e)+c2(y,qM,f)+c2(z,qS,g)-c2(x,qS,h)-c2(y,qQ,i)-c2(z,qM,j);}Z2 Y jd(Z9)H{if(!zh||V2)Z 0.;Yd=X1;S x=a?V[a-Kn,y=V[b-1],z=Hs],qS=V[a],qQ=V[b],qM=c+1<N?Hs+Kn;Z yx(x,y,z,qS,qQ,qM,qd[x][qQ],qd[y][qM],qd[z][qS],Vj[x],Vj[y],Vj[z]);}}z5;Xe ui(Z4){Xy es=29000/(X3*100+Hm);yp=1/es;Y6 sf=Uf*es,rf=2e-6*es,st=z5.zh,li=z5.jv*es;Y9){Y6 a=st?z5.rf[i]*es:0;R b Xi U3 b[j]=st?a+z5.bf[j]*R(es):0;H Zj*q=qd[i]U*o=fk[i];Y6 rs=v1[i]*es;Kg{R v=S(q[j]&Yu*sf-S(q[j]Xj*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;R k=L 32000.f,E 0.f,rs+R(vh[j])*R(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xs)|S(k)<<16;}o[N]=0;}Y0(fk[N],512,0);s.We;}Zu bu{Zu Way{D X8 a,b;Hr hp{Way fe[2];};hp gt Kd;Zu yy{X8 i,j,x,y;};yy x5(Z9,S g J l=O,c=Vv,h=Uk;S zg=g==l?h:g==c?l:c,gu=g==l?c:g==c?h:l;S a=V[g-1],b=V[g],x=Xq(zg-1),y=Xq(gu)Ww{(X8)a,(X8)b,(X8)x,(X8)y}Wg yz(yy u Q zz)Ug(u.i,u.j),Ug(u.x,u.y)Ho&h=gt[u.i][u.j]U n=2;Ji=0;Vk k<n-1&&(h.fe[k].a!=u.x+2||h.fe[k].b!=u.y+2))k++Zg;k;k--)h.fe[k]=h.fe[k-1];h.fe[0]={(D X8)(u.x+2),(D X8)(u.y+2)}Qd fo(Yb,S g,vn::nn*ri,S tc J a=V[g-1],b=V[g]Ho&h=zz?gt[b][a]:gt[a][b]U n=2;F v=0;v<n;v++Ki q=h.fe[v]X!q.a)Yw S x=q.a-2,y=q.b-2;if(zz)Ug(x,y)U i=x<0?0:Yp[x]+1,j=y<0?N:Yp[y]X i==g||j==g)B A jd=Xb p,S q,Ji Q p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;Jk==q||k==p)Z;ri[tc++]={p,q,k};}X j<N)jd(g,j,i);X7 i>0)jd(i,g,j);}Z tc;}}ji;T Qc MSZ=65536;Zu Memo{Zu Cell{Vm xd,hq;R jw;}gv[MSZ];D hr(
Z9){D x=V[O]*509+V[Vv],y=V[X1]*509+V[Vv-1];D z=(Xq(O-1)+1)*509+Xq(Uk)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gw;T Y5 R my=1e-5f;Xl jp;Kc kg;T Qc gx=5;Kc zy(H2 Q1,Y jw,Kt,S q3 Q q3==q8)kg=false,jp=8;D x4=gw.hr(Xw;A&fp=gw.gv[x4/(65536/MSZ)Wb];H Vm gy=x4;R np=jw;if(fp.xd==gy&&Vm(v7.at-fp.hq)<1024&&jw<=fp.jw+.024*xa Wn kw=J2;mt[q3]={Ut,s.Gi,s.Ei}U v=Hz,m,kw,0)X v==w.qp Z7 uh(s,w,m,v);jw-=v*qa;S nq[3]={O,O+Uk-Vv,Uk}U g=-1;Y gz=1e5;A y4=Xb k Q k<=0||k>=N)Z;S x=V[k-1],y=Xn;Zj e=Vj[x]C z=(e&Yu*Uf-Hm*((e Xj*Uh)-v1[x]-vh[y]X z<gz)g=k,gz=z;}I t=0;t<3;t J0 k=nq[t];y4(k);vo[q3][t]=Xq(k-1);bt[q3][t]=Xq(k);}Yk=q3+1;k<=q8 Vl Jp<3;j J0 x=vo[k][j]X x>=0&&Xq(Yp[x]+1)==bt[k][j])y4(Yp[x]+1)M g>0 U2=V[g-1],v=V[g]U jv=L K9,mv)U n=L ni,nr[v])C qm=q3?-zl:0.,mz=Wx g3=q3?-zl-mr*xa:0.;Y fs=q3?ms*xa:0.;qt v8,v9;S g4=N,g5=N Ht nu=q3&&!kg;Y k6=0.;S m0=jv+n;S m1=m0?br:0;__builtin_prefetch(zz?&ji.gt[v][u]:&ji.gt[X4);vn::nn x8[64]U tc=zx.gq(s,g,x8,gx);tc=ji.fo(s,g,x8,tc);Yn)Xl ci[136],cj[136],ck[136]U ns=0;Yf*qJ=V.Ve,*qI=Yp.Ve;H rz*TO=Yi,*TP=Yo;Hp=tc;t--;Ki&o=x8[t]X o.i==o.j||o.i==o.j+1)B ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k M m1 J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]I z0=0;z0<m0;z0 J0 z=jv==n?(z0>>1)+((z0&1)?jv:0):z0,i=g,j=g;if(z<jv)j=qI[v0[u*24+z]Xs];Yv i=qI[u2[v][z-jv]]+1 Ht in=i>j;Yf a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U5 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Hp=0,z=0,j3=1;t<m1;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=E l0[z],k0[z]-j3);ck[ns+1]=L h1[z],k1[z]+j3);ns+=use[z]X++z==m0)z=0,++j3;}}Lh]=ck[t]=1,cj[t]=2;Y6 sf=yp,cf=qf*qw,pf=qa,rm=jw;Yf*lk=s.lw,*jn=fk[0];Y6 cw=q3?yv*sf:0,cc=fs;A nv=[](VI x)AL{Z Yt(x,VF);}Ho m2=[K2,q-(q>0?(VI){}+1:(VI){}))Ww q==0?(VI){}+N:x;}Ho u5=[K2,q+(q==N))Ww q==N?(VI){}+N:x;};Yn)Ke y5[136],g6[136];T D Wv z7[17];Y6 gz=R(g3)-my;{S u6 Yr H8=Li),ft=qG<qK?qG:qK,c3=qG+qK-ft,qF=ft<K?ft:K,qN=c3>K?c3:K,qM=qG+qK+K-qF-qN;VI ok=(K!=ft)&(K!=c3)&~((qF==O)&(qN==Uk)&(qM==nq[1])Jx!w.zv)ok&=(fu(w.w9,qF)+qN-qM<=8)&(fu(w.w8,qM)+qM-qF<=8)Zg D f=y6(ok);f;H5 q=t+Vh(f);Yf x=ci[q],y=cj[q],z=ck[q];ci[u6]=x;cj[u6]=y;ck[u6++]=z;}}ns=u6;Lh]=ck[t]=1,cj[t]=2;}F H8=Li),ft=qG<qK?qG:qK,c3=qG+qK-ft,qF=ft<K?ft:K,qN=c3>K?c3:K,ok=K!=ft;Wo x1=m2(qG),y1=u5(qG),x2=m2(qK),y2=u5(qK),x3=m2(K),y3=u5(K);Wo f1=qx(jn,(x1<<9)+y2),f2=qx(jn,(x2<<9)+y3),f3=qx(jn,(x3<<9)+y1);Wo f=(f1<<16 Wb)+(f2<<16 Wb)+(f3<<16 Wb)-qx(lk,x1)-qx(lk,x2)-qx(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=nv(o Wb)*cw;*Yj(g6+t)=cr<cc?cr:(VF){}+cc;Wo po=qx(TO,qG),pp=qx(TP,qG);VF ht=rm+nv(f)*sf-(nv(qx(TO,K)-po)*nv(qx(TP,qK)-pp)-nv(qx(TP,K)-pp)*nv(qx(TO,qK)-po))*cf;if(Hu)ht+=pf*nv(qx(Jn,qN)-qx(Jn,qF));*Yj(y5+t)=ht;z7[t>>3]=y6(ok&(ht>gz));}Zu hu{R xd;S q,p;}u7[136]U nl=0;A m3=Xb q,qt&h)H9[q],k=ck[q],a=L Hb,b=E Hb;h.a=L a,k);h.c=E b,k);h.b=a+b+k-h.a-h.c;h.c--;}Ho bv=Xb q,qt&h,Zj*e,Y&k7)H9[q],k=ck[q],xi=i?qJ[i-Kn,yi=i<N?qJ[i]:N,xj=j?qJ[j-Kn,yj=qJ[j],xk=k?qJ[k-Kn,yk=k<N?qJ[k]:N;H ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zj qS=e[0]+e[1]+e[2],qA=Vj[xi]+Vj[xj]+Vj[xk];h.ps=S(qS&Yu-S(qA&Yu;h.pw=S(qS Xj-S(qA Xj;k7=z5.zh?z5.yx(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vj[xi],Vj[xj],Vj[xk]):0.;}Ho pd=[&](H qt&h){array<ll,3>xd{Ut+h.dC,s.Gi+h.ps,s.Ei+h.pw}I x=q3;x<=q8;x++)if(mt[x]==xd)Yc Z Zo}I Qz for(D f=z7[t>>3];f;H5 q=t+Vh(f);qt h;m3(q,h);Yf p=w.zv?0:w.
v5(h.a,h.b,h.c+1)X p==w.qp)B Y6 v=y5[q]-pf*p;if(v<=gz)B Yf d=p-w.zg(h)X v>-my){Zj e[3]C k7;bv(q,h,e,k7)C wq=Lj-qa*d;if(wq>0 Q pd(h)||v7.mw(s,h,wq)||!qk(s,h))B A bw=ji.x5(s,h,g)X q3&&jp){--jp;if(zy(s,w,h,d*qa,Wz(bw);Yc}}ji.yz(bw);uh(s,w,h,d);Yc}Xc q3)u7[nl++]={v+g6[q],q,0};}F xn=nu?2:1;nl;J x Yr i=1;i<nl;Uu if(u7[i].xd>u7[x].xd)x=i;H hu l=u7[x];u7[x]=u7[--nl]X l.xd<=R(-zl))Yw qt h;m3(l.q,h)U u=qJ[h.a],y=qJ[h.c]X!l.p&&Vm(nj-fn[u][y])<k5){u7[nl++]={l.xd-R(yw*xa),l.q,1};B Xc!qk(s,h))B Zj e[3]C k7;bv(l.q,h,e,k7)X pd(h)||(v8.b&&h.a==v8.a&&h.b==v8.b&&h.c==v8.c)Uj fv=Lj;if(fv<-1e9)B if(!v8.b)v8=h,mz=fv,g4=u,g5=y;Yv v9=h,k6=fv X!--xn)Yw}if(v8.b){bu::yy fe=ji.x5(s,v8,g)X zy(s,w,v8,mz,Wz(fe);Yc}fn[g4][g5]=nj;if(v9.b&&!kg){kg=Jz bu::yy fe=ji.x5(s,v9,g)X zy(s,w,v9,k6,Wz(fe);Yc}}}}qt nw;nw.a=O;nw.c=X1;nw.b=nq[1];nw.dC=-V6;nw.ps=-m.ps;nw.pw=-Q2;uh(s,w,nw,-v);fp={gy,Vm(v7.at),np}Ww Zo}Zu m4{S pd=0,n P,zq P;Zx jm(Yb){++pd;F Z5{Kb=Xn,v=Xq(Vi)X n[u]&&zq[u]==v)n[u]++;Yv n[u]=1,zq[u]=v;}}Y zh Yz Q7 n[a]&&zq[a]==b?Jm Y(n[a])/E pd,1)):0.;}}xo;Zu y7{using bx=Zn;T Qc qP=3841,qL=8192,K=12288,qK=4096;Zu Arc{X8 v,j4;Hr bz{S hv,qr;Y y5;Hr hw{bx xd;S m5;ll u8;bx rj;Hr Map{hw vp[qP+1]U ql=Jl jc[qL]={};X0 W8[4][qK],qr[4][qP+1];Zx jb(){ql=0;Us(jc,V9(jc));Us(W8,V9 W8)Qd qj(bx x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vk jc[g]&&vp[jc[g]].xd!=x)g=(g+1)&(qL-1)Ww g Qd jd(bx x,bx rj=0 J&i=jc[qj(x)]X!i){i=++ql;vp[i]={x,-1,0,rj}I b=0;b<4;b++Ki&w=W8[b][(rj>>(b*12))&(qK-1)];qr[b][i]=w;w=i;}}Z i;}}m6[2];bz g7[2][K];Arc m7 P[K];X0 p[qP]P;bx xd Xi,wv[qP],gy P,m8[qP]U n=Jl size=3840;Y q2=0.283,qr=q2;y7(){RNG r(93979)I z=0;z<512;z++){xd[z]=(Kj&~511ull)|z;if(z<505)gy[z]=Kj&~(bx(qK-1)<<((z&3)*12));}}Zx d5(Yb,Y q0 Q q0<qr||n>=size||n>=qP-1)Z;Xz(V.Ve,N,p K7);qr+=(.985-q2)/size Wg uj(Z4,Y j9,S u9=0,Y qf=1.){Xz(V.Ve,N,p[n])U r=n+1-u9;Y0(wv,r,0);Y0(m8,r,0);Map*x=m6,*y=m6+1;bz*u=g7[0],*v=g7[1];x->jb();x->vp[x->jd(0)].m5=0;u[0]={N,-1,0}C j8=X3*Uh;Y qm=1e-12;S end=-1,hx=-1;Y zo=0;A w=[&]Yz{Zj h=qd[a][b]Ww(h&Yu*j8-(h Vd;}U by[qP]I Z5{if(!(k&3)&&Yl>j9)Yw y->jb()Ku<r;j J0 v=p[j+u9][k];wv[j]^=xd[v];m8[j]^=gy[v];by[j]=y->jd(wv[j],m8[j])Qd q=Jl bn=Xn,yq=k?V[k-Kn;zo+=w(yq,bn)W2[k]*x7[bn]*qw*qf;F h=1;h<=x->ql;h++){hw&z8=x->vp[h]X z8.m5<0)B F b=0;b<4;b++)Hp=y->W8[b][(z8.rj>>(12*b))&(qK-1)];t;t=y->qr[b][t]){bx q6=z8.xd^y->vp[t].xd;S z=q6&511 X(z&3)!=b||z>=N||q6!=xd[z]||lo[z]>k||hi[z]<k Uj fv=-1e30;S arg Yr i=z8.m5;i>=0;i=u[i].qr Wp f=u[i].y5+w(u[i].hv,z)X f>fv)fv=f,arg=i;}fv-=z8.u8*x7[z]*qw*qf;hw&to=y->vp[t];to.u8=z8.u8+qR[z]X q>=K)B m7[k][q]={(X8)z,(X8)arg};v[q]={z,to.m5,fv};to.m5=q;if(t==by[r-1]J zq=Vi<N?V[Va:N;Y f=fv-zo+w(z,zq)-w(bn,zq)X f>qm)qm=f,end=k,hx=q;}++q;}Xc!q)Yw Ug(Qj;Ug(x,y)M end<0)Z;A pe=V;Yk=end;k>=0;k--Ki a=m7[k][hx];hx=a.j4;pe[k]=a.v M z2(pe)&&ds(pe)>s.qE()+1e-12 Q xx(pe)<=qQ)s.jb(pe),U0 X7 qf<2.5&&Yl<j9)uj(s,j9,u9,qf==1.?1.5:2.5);}}};T y7 ff;Zu Flow{Zn y8 P[8]={};X0 j4 P={},kx P={}U y9=Wx uh=1.,hy=1.,uk=1.,ul=-1.;Zx pg(Yb,Y qs J hz=0,jd=0,g8 Yr Z5{Kb=Xn,v=k==Ue?N:V[Va;Zn&jc=y8[u][v/64],h=Jh(v&63);hz+=v!=j4[u];jd+=!(jc&h);jc|=h;g8+=L 12,abs(kx[u]-k));kx[u]=k;j4[u]=v M++y9==1)Z;Y z=hz+.03*N;uh+=.2*Q6(hz)/N-uh);hy+=.2*(jd/z-hy)C m9=Xx g8/(9.*z)-(1.23-.46*qs),-.55,.55);uk=exp(0.5625*m9)C ny=hy;if(ul<0&&qs<jo&&qs>=.18&&ny<0.07){ul=qs;jo=qs;}}}vj;Zu ta{S n0=12,g9=5;S ea=2048,ua=5;Y eb=.35,q2=.28;Zu tb{ll za;Y xd
;S w1,wq,ec,q6;Hr h0{tb a[16]U n,n5;Zx cz(tb q J j=n++;Vk j&&a[j-1].xd<q.xd)a[j]=a[j-1],--j;a[j]=q;}Hr fx{qt m;S h2=0,q6=Wx zm=0,xd=0;};Xf n6(Y amp,D p8,Kb,Ks amp*yu[((p8^D(u*509+v))*0x9e3779b9u)Wb];}Yh n7(Yb,H qb&w,S h,Kt,Y z9,Y fy,D p8,fx&pe){h0 xn[41],zt[41]U wa[2]={};Xy j8=X3*Uh Ht b3=jq+s.G>=1.;Yf f=V[h-1],t=V[h];D z6=qd[f][t]I q9=0;q9<2;q9 J0 n=q9?N-h:h;A n9=q9?zt:xn;F vq=0;vq<=L n-1,n0);vq J0 i=q9?h+vq:h-vq;Kb=q9?Vg]:Ha X V8(u,h-1+q9)>8)B A&q=n9[wa[q9]];q.n=0;q.n5=u X!vq)q.cz({0,0,h,0,0,0});Yv F je=1;je<=L n-vq,g9);je J0 c=q9?i+je:i-je;qt m;O=q9?h:c;Vv=i;X1=(q9?c:h)-1 X!qk(Xw)Yw S q6=Hz,m,J2,0)X q6==w.qp Wh p=c?Hs-Kn,d=c<N?Hs]:N;D kw=qd[p][d]+qd[Ha][Vg]];D x0=q9?qd[p][t]+qd[Ha][d]:qd[p][Vg]]+qd[f][d]U g=S(x0&Yu-S(kw&Yu,r=S(x0 Xj-S(kw Xj;ll b4=(Yi[Uk]W2 W4*(Yo[i]Qa[O])-(Yo[Uk]Qa W4*(Yi[i]W2[O]);q.cz({b4,g*j8-r*.000002-b4*qf*qw-q6*qa,c,g,r,q6})M q.n)++wa[q9];}}Kv<wa[0];a++)F b=0;b<wa[1];b++Ki&x=xn[a]Ho&y=zt[b]U u=x.n5,v=y.n5;if(u==f&&v==t)B D e=Kh U g=S(e&Yu-S(z6&Yu,r=S(e Xj-S(z6 Xj C td=g*j8-r*.000002+z9;Y te=n6(fy,p8,Qj C k8=Q0;Z6<x.n;Uu{A&l=x.a[i]X b3&&l.xd+y.a[0].xd<k8)Yw Jp<y.n;j++Ki&z=y.a[j]X b3&&l.xd+z.xd<k8)Yw qt m;O=l.w1;X1=z.w1-1;Vv=Ws+1;m.j=X6;m.ps=g+l.wq+z.wq;Q2=r+l.ec+z.ec;V6=l.za+z.za;S q6=l.q6+z.q6;Y d=Wk-qa*q6;if(d+z9<=0 Uj qz=d+z9+te;if(qz>pe.xd)pe={m,h,q6,d,qz},k8=Q0;}}}Z pe.h2!=0;}Xe b5(H2 fx&pe Ki&m=pe.m;S h=pe.h2;A b=V.Zy X Vv<h)rotate(b+O,b+Vv,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uk);Hd;Uq);w.jm(s,m,pe.q6);}Yh ed(Un J h=1+Xh(Ue)X xf&&Xh(8)<ua)h=L Ue,Yp[Qx]+1);fx a;D p8=Kj X!n7(s,w,h,Up,k2[p8&4095]/zn,eb/zn,p8,a)Z7 b5(s,w,a)X!Hu)U0 Yc}};Xe jj(Yb){Kv<N;++a){yr[a]=-1e9;F c:q7[a])yr[a]=E yr[a],sv(a,c)Vw(a,c)-kr*vh[c]);}}Xe cb(Z4,qb&w,D qe){zz=!zz;Ug(qR,x7);Ug(kh,xw);Ug(kj,kb);reverse(py.Zy,py.Qf);Y9 J l=lo[i];lo[i]=Ue-hi[i];hi[i]=Ue-l;yl[i]={S(qR W4,Qu};Ug(v1[i],vh W4;xc[i]Yr j=0;j<i;j++){Ug(SR[i*N+j],SR[j*N+i]);Ug(jh[Vp,jh[j]W4;Ug(bi[Vp,bi[j]W4;Ug(qo[Vp,qo[j]W4;Ug(fn[Vp,fn[j]W4;}}Hp=0;t<Xr;t J0 a P;Y0(a,N,-1)Ka{S v=X5[t]X v>=0)a[v]=u;}W9 X5[t]=a[u];}qg.vl()Ho ee=[&](qc&x){reverse(x.p.Zy,x.p.Qf);x.We;};Ug(zb,zf)X xo.pd){m4 w4{};w4.pd=xo.pd;Y0(w4.zq,N,-1 Vs a J0 b=xo.zq[a]X b>=0)w4.zq[b]=a,w4.n[b]=xo.n[a];}xo=w4 M vj.y9 J kw P;Y0(kw,N,N Vs a++){kw[vj.j4[a]]=a;vj.kx[a]=Ue-vj.kx[a];}Xz(kw,N,vj.j4 Vs a++){vj.y8[a][N/64]&=~(Jh(N%64))I b=0;b<a;b++Ki&x=vj.y8[a][b/64]Ho&y=vj.y8[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jh(b%64),y^=Jh(a%64);}}}ee(s);ee(xm);w.jb(s)I Z5 Jn[Va=Jn[k]+w.qN[k];Z6<ff.n;Uu reverse(ff.p[i],ff.p[i]+N)U b6 P,b7 P;W9{S a=Qi,b=Wr I v:kh[u])a=E a,X6+1)I U7)b=L b,X6-1);b6[u]=a;b7[u]=b;}Xy yx=.47,dis=.65,za=.72;W9 Wy)if(qo[X4>-100. J i=Ws,j=X6;A wb=Xb a,Ji,S d J q4=k-(d<k)C v5=Y((Yi[k]W2[d])*x7[a]-(Yo[k]Qa[d])*qR[a])*qw;S j3=E 0,E b6[a]-q4,q4-b7[a]))Ww za*Xx v5,-.4*xa,2.*xa)+dis*xa*Jm.24*j3);}C hf=L wb(u,j,i),wb(v,i+1,j));qo[X4=sv(Qj*X3-Hm*rv(Qj-.075*bi[X4-yx*(hf+xa*.55*abs(i-j)/N);}js(Lk);s.We;xm.We;jj(s);kt(s)Xm Qc vr=32,wc=5;T Y5 Y wr=.29,tf=1.3;Kc h3(Un U2=Xh(N)X xf&&Xh(3)Jy)u=Qx U v=La(Xh(3)Jy&&nr[u]){v=u;u=Wa,5))]Qd b=Ws+1,c=X6 X b+2>c Wn l=L b,1+Xh(wc)),q=L N-c,1+Xh(wc)Jx Xh(2))l=zf[u]X Xh(2))q=zb[v]U a=b-l,d=c+q;if(a<0||d>N Wn fc=E{b+1,Qi-4,Wd-5}),fd=L{c-1,Wr+6,U6+5}Jx fd<fc Z7 ll qF=Wt,qD=Yi[d]W2[c],qJ=Wu,qI=Yo[d]Qa[c]U Vb[d-1],i=a?V[a-Kn,j=d==N?N:V[d],f=V[b],t=Hs-1];D jd=qd[i][f]+qd[t][j]+Kh;D
sub=Vj[i]+Vj[u]+Vj[t]+Vj[y]C uc=tf/zn;Y qm=0;ta::fx pe;F h=fc;h<=fd;h J0 k=V[h-1],z=V[h];D qS=jd+qd[k][x]+qd[y][z],B0=sub+Vj[k];qt m;O=a;Vv=b;m.j=c;X1=d-1;m.ps=S(qS&Yu-S(B0&Yu;Q2=S(qS Xj-S(B0 Xj;V6=(Yi[h]W2[b])*qJ-(Yo[h]Qa[b])*qF+(Yo[c]Qa[h])*qD-(Yi[c]W2[h])*qI;Y k6=k2[Kj&4095]*uc;Y rn=m.ps*X3*Uh-Q2*2.e-6-V6*qf*qw+k6;if(rn+qa*J2<=qm)B qt p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;S xn=Hz,p,w.zg(p),0)X xn==w.qp Wh zt=Hz,p2,w.zg(p2),0)X zt==w.qp Uj q6=Wk+k6-qa*(xn+zt)X q6<=qm||!qk(s,p)||!qk(s,p2))B qm=q6;pe={m,h,xn+zt,q6,q6}M!pe.h2 Z7 ta::b5(s,w,pe)X!Hu)U0 Yc}Zu Drift{X8 h4[32]P;S at=Wx tj=-1;Y pg(Yb,S n,Y fz,S jr,Y k9,Y jg J vs=0,x4=at++%n;Y9 U2=Vg],v=Xq(i+1);vs+=h4[x4][u]!=v;h4[x4][u]=v M at<=n)Z 1.;Y vt=(vs+.05*N)/(jr+.05*N)C bn=(N*(1.-exp(-k9*8192*n*.46/N))+.05*N)/(fz+.05*N)C rel=Xx vt/bn,.35,2.5)X tj<0)tj=rel;tj+=.17*(rel-tj)Ww pow(tj,jg);}}tk;Zu Purse{Y c P,p P,ef P,bb P;Zx x0(){Xz(v1,N,ef);Xz(vh,N,bb);Xz(v1,N,c);Xz(vh,N,p)Wg tl(){Xz(ef,N,v1);Xz(bb,N,vh)Wg cd(Yb Wp xt=.05;Y ue=.92;Y ka=.1;F i=1;i<N;i++U2=Ha,v=Vg];D q=Kh C ce=(q&Yu*Uf-(q Vd;Y c4=ce-c[u]-p[v]C d=xt*Xx c4,-xa,xa)C r=.5;c[u]+=r*d+ka*xt*(ef[u]-c[u]);p[v]+=(1.-r)*d+ka*xt*(bb[v]-p[v])Jj y=0;Y9){v1[i]=ef[i]+ue*(c[i]-ef W4+y*.5;vh[i]=bb[i]+ue*(p[i]-bb W4+y*.5;}}}va;Zu h5{Y vb=-0.9926;Yh cg(Z9,Y rn,Y z9,Y q0,Xv ya,Yh paid,H qb&w,Y qa Q rn+z9<ya-1.78*xa Z7 A x6=Hk q=qd[x][y]K3/xa;};Yd=Uk;Y d0=x6(a-1,b),d1=x6(b-1,c),d2=x6(c-1,a)C h=E{d0,d1,d2}),g=d0+d1+d2-h-L{d0,d1,d2})C q=(rn+z9)/xa;Y xd=(0.37025)*(1.)+(0.1487)*(q0)+(1.2146)*(1./(zn*xa))+(0.09235)*(Jm z9/xa))+(0.4611)*(L 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xx V6*qf*qw/xa,-1.,1.))+(-0.46725)*Q6(q0>=jo))Ho wo=Hk q=Vj[x]K3/xa;}C p0=wo(a-1,a),p1=wo(b-1,b),p2=wo(c-1,c);xd+=(1.4348)*(E{p0,p1,p2}));xd-=(0.273175)+.9926;Yh tn=xd>=vb;vb=Xx vb+.0022*(tn-(.72*(.45+q0))*paid),-6.,2.)Ww tn;}}f0;Zu ro{S at P,yb=0,n=0,vo P;qc wn;qb f4;Zx j6(Kb Q u>=0&&at[u]!=yb)at[u]=yb,vo K7=u Wg ch(V7&r){++yb;n=0;j6(xf?Qx:Xh(N))U m0=L N,20)I t=0;n<m0&&t<n;t++U2=vo[t],a=Ws,v=Xq(a+1);j6(v);j6(Xq(a-1))Ku<3;j++Q K9 J y=v0[24*u+Xh(L 6,K9))]Xs;j6(Xq(Yp[y]-1))M v>=0&&nr[v])j6(Wa,6))])M Xr J y=X5[Xh(Xr)]X y>=0)j6(Xq(Yp[y]-1));}}}Yh jt(V7&r,Q1 U2=vo[Xh(n)],i=Ws+1,j;if(i<N&&nr[Vg]]&&Xh(2)J v=Vg];j=i;i=Yp[Wa,7))]]+1 Wc{S v=La(Xr&&Xh(6)Jy)v=X5[Xh(Xr)U9 j=X6 M i==j||i==j+1 Z7 Yh q9=Xh(2)U je=Xh(2)?1:Xh(2)?1+Xh(5):q9?zb[V[j]]:zf[Ha]X i<j){O=q9?i:E 0,i-je);Vv=q9?j:i;X1=(q9?L j+je,N):j)-1 Wc{O=j;Vv=q9?L i-1,j+je):E j+1,i-je);X1=i-1 M Vv==O||Vv>X1 Z7 z3(Xw;Yc}S eg(Un,Y qy){ch(s,r)U tq=1024;S b8=0,yd=0;wn=s;f4=w;A jh=[&](){Z s.qE()-qa*Hu-(qf-1.)*Ut*qw;}C Q5=jh()C kw=zl;Wi<tq;++k Q!(k&255)&&Yl>qy)Yw Y t=1.78/zn;t*=E.12,1.-Y(k)/tq);qt m X!jt(s,r,m)Wh zg=J2 C xr=Wk C jw=xr+k2[Kj&4095]*t;jw+=z5.jd(Xw X jw+zg*qa<=-.28*xa||!qk(Xw Wh d=Hz,m,zg,0)X d==w.qp)B if(jw>d*qa Q v7.mw(s,m,jw-qa*d))B uh(s,w,m,d)Wc{zl=t*k4;q8=k3 X!zy(s,w,m,jw,Up,q8))B}++b8;H1 X!Hu)qu(s)C q=jh(Jx q>Q5){wn=s;f4=w;yd=b8;Q5=q;}}s=wn;w=f4;zl=kw;if(yd){H1;}Z!!yd;}}f5;Xf ts=.5;Xe cl(Z4,RNG&zi,Y qy,Y eb Q N>=50)jl(Uy/E Uy,jq+s.G));va.x0();z5.jb()C vc=.12;Xy eh=0.11,tt=1,tu=0.982,CH=0.059,fade=.058;Yf cm=1,j7=4,ua=6;Xy cn=1.82,wt=.35,pEnd=0.747;fm=2;gl=.6;Y qq=1./vy;x9=29000/(qq*100+Hm);U8){xc[i]Yr Z0++j)jh[Vp=S(x9*(qq*sv(Hb-Hm*rv(Hb));}x9*=qw;Xy u6=0.874,ml=1.4,rho=.27,cp=.05;Y tj=-1;S um P;Y9)um[Vg]]=Xq(
i+1)U tv=8;Yf ei=256;bo=1.18;vm=1;gp=7;bp=5;if(N>=50)for(Y&d:yu Wp u=(Vn(1048576)+.5)/1048576.;d=-log(-log(u));}yv=.82;mr=.34;ms=.7;xa=W7;k3=12;k4=1.63;br=30;mv=5;jo=.039;Xy cq=0.76,ej=1,f6=1.5;Yf w5=8;yw=.30;k5=3;Xy ek=2.52;ni=mv;if(ni&&N>=50)zr()C qs=0;Xy ramp=ek*1.875,b9=.018;Yf em=7;ug=4;v6=6;mi=4;mj=hg;Z6<4096;Uu k2[i]=-log((i+.5)/4096.);ga=13;v2=4;mg=2;hg=6;mh=6;gb=1.5;yq=.06;gf=.05;Y5 Yh un=Jz{Xr=qg.qj=0;Y0(zb,N,1);Y0(zf,N,1)Jj zj=0.001+38.0*L 0.01,X3)C T0=zj*.38;Y Tend=zj*.055;Y zn=Uy/T0,adj=0.0;long zq=Wx q2=Yl;q2-=ts/(1-ts)*(qy-q2)C ct=Uy/E 1e-9,qy-q2);U0 long zp=0,q5=0;qb xv;qc en;Y tw=Ym;S eo=0 Zg H A&jc:xw)eo+=S(jc Y8);H D qe=N<50?0u:(4*eo<N?6:13);Yf fq=15-cm;if(qe)mf(qe),ui(s);V.reserve(N+16);Yh jx=un&&qe&&Ut<=qQ;if(jx){Y0(xv.zk,N,4);xv.jb(s);xv.zv=Jz W9 if(Qi||Wr!=Ue)xv.zv=Zo}Y ph=Uy;S zs=0;Xy ep=(un&&qe)?ju(s):0.0;Y qa=0.0,qf=Uy;A jy=[&](){jx=Zo if(!Wq)Z;A p=vx(V)X z2(p)&&xx(p)<=qQ)s.jb(p);Yv s=xm;Wq=0;U0}U pk=0,mid0=0,er=Wx vu=.625;Y we=.385;Y5 Y sens=.92,tx=1.1,ty=.28;Qc f7=15;RNG ye(zi.s^0xd6b88aa9476ULL);T ta cu;RNG tz(zi.s^0xabb195c18ULL)Zg;;q5++Q(q5&255)Jy Wp t=Yl;nj=1+k5+S(q5>>10)Jd*ct;qs=q0;k3=q0<.44?12:12;tv=q0<.42?10:11;mg=3+(q0<.45?-1:1)*1;if(Hv>=we&&q0<.956&&!Ql){we+=.25;vc=q0;va.tl();cb(s,xv,qe);zx.x4();va.x0();tw=-1e20;A t1=[](A jc J j4 P;Y0(j4,N,-1);Y9)if(jc[i]>=0)j4[jc[i]]=i;Xz(j4,N,jc);};t1(um)Ub<L f7,tk.at)Vl t1(tk.h4[k])M Hv>=vc){vc=q0+.052;if(q0>=.12&&q0<.959)z5.jm(s,q0);Yv z5.zh=0.;ui(s)M Hv>.12&&q0<.958&&!Ql){zp+=f5.eg(s,xv,ye,zn,Up,qy)M Hv>=wr&&!(q5&(vr-1)))Jp<E 1,256/vr);j++)zp+=h3(s,xv,zi,zn,Up)X Hv>=cu.q2&&q0<.982&&!(q5&(cu.ea-1))&&cu.ed(s,xv,tz,zn,Up))++zp;if(qe&&q0>=.08+xo.pd*.15)xo.jm(s)X qe&&!Ql)vj.pg(s,q0)X qe Q!ff.n&&q0>=ff.qr){va.tl();jl(X3);js(Lk);va.x0();}ff.d5(s,q0)M qe&&q0>=vu&&q0<.975&&!W5){vu+=.085;qc b=xm;Y f=ku;ff.uj(b,qy,E 0,ff.n-960)Jx ku>f+1e-12&&ku-s.qE()+qa*Wq>(qf-1)*(xm.za-Ut)*qw){s=xm;s.We X jx){Wq=0;xv.jb(s);}}Xc N>=20&&Ql==0 Q!q5||(q5&Xp==0)jj(s);kt(s)M qe Q q0>=.03 Q!(q5&4095))va.cd(s)M Hc)j2(s,zi)X(q5&4095)Jy Wp f=s.qE()-qa*Wq;if(f>tw){en=s;tw=f M(q5&(zx.xz?32767:Xp)Jy Q zx.xz&&Xr==16 Q!(pk%8))qg.qj=12+er++%4;X7!(pk%2))qg.qj=6+mid0++%6;Yv qg.qj=pk/2%6;}pk++;qg.d5(en,tw);zx.x4();tw=Ym;}Xc(q5&511)Jy U2=U5 q5>>8)%N);mc(s,u);mc(s,(u+1)%N);uf(s,u);uf(s,(u+1)%N);me(u,qe);me((u+1)%N,qe);}qf=Uy+wt*ep*E 0.0,Uy-q0/pEnd)M jx Wp u=q0/tu;if(u>=Uy)jy();Yv{if(q5&&!Wq)++zs;if(q5&&Hc){ph=Xx ph*exp(.10*(CH*.18-zs/32.0)),.04,4.0);zs=0 X!xv.zv&&(q5 Xs)Jy)xv.ne(s);}qa=zj*.075*.25*ph*pow(2.0/.075,u*u);}Xc q5&&Hc Wp rate=(zp-zq)/8192.0;Y et=qe?fade:0.01;Y k9=cn*(qe?1.2:Uy)*.019*pow(et,q0*(1+eh*(1-q0))*tt)U pl=0;Y9 J&h=um[Vg]],v=Xq(i+1);pl+=h!=v;h=v Jj fz=N*(1-exp(-ml*k9*8192/N))C vt=pl/(fz+.02)X qe){vt*=vj.uk;if(q0>=ty)vt*=tx*tk.pg(s,f7,fz,pl,k9,sens)M tj<0)tj=vt;tj+=(vt-tj)*rho;Y xt=Xx-cp*log(.025+u6*tj+(1-u6)*rate/(k9+1e-6)),-.06,.06);adj=Xx adj+xt,-1.8,Uy);zq=zp;}zn=Uy/(T0*pow(Tend/T0,q0)*exp(adj));}zl=k4/zn;qt m;Y zo=-1;if(qe&&q5%ei==0 Q!mp(Wj,zn,qf,jx?qa:0,zo))B}X7 qe&&(zi.s>>60)<(D)cm Q!((zi.s&7)?gm(Wj,j7,ua):r9(Wj,j7,ua)))B}X7 qe&&U5 zi.s>>60))<cm+fq Q(S)(zi.s>>48&15)<tv Q!fan(Wj,zn,Up*L 10,Wq),zo))B}X7!gk(Wj))B}X7!jt(Wj,qe)Uj d=Wk X jx){d+=z5.jd(Xw U kw=xv.zg(m)C z9=Je;A t2=[&]Q6 ya Q V2||qs<b9)Z;Y uq=z9*(ek+qs*qs*ramp)X qs>=jo+.01&&d+uq<=ya&&U5 zi.s>>34)&15)<w5 Q d+uq+f6*xa<=ya&&d+z9+1.78*xa<=ya)Z;A x6=Xb
a,S b Q a<0||b>=N)Z 0.;S Vb[b];Zj e=qd[x][y]Ww Ju(e&Yu*Uf+(e Vd;}C ri=E{x6(O-1,Vv),x6(X1,O),x6(Vv-1,Uk)});uq=ej*uq+cq*ri M f0.cg(s,m,d,z9,qs,zn,qf,ya,d+uq>ya,xv,qa)&&qk(Xw){q8=qs>=jo?k3:0;if(zy(s,xv,m,d+z9,Up,q8)){H1;++zp X!Wq)U0}}}X d+z9+qa*kw<=0){t2(0);B}A t3=Xb x){Z d+z9<=qa*x;}U q6=xv.xr(s,m,kw,t3)X q6==qb::qp||t3(q6)Q!V2&&qs>=b9 J z0=V[O],z1=V[Vv]U pay=xv.zv?0:xv.qo[O]*xv.qv(z0,O+Uk-Vv)+xv.qo[Vv]*xv.qv(z1,O);t2(qa*(pay-kw));}B}if(v7.mw(s,m,d+z9-qa*q6))B if(!(V2==2?ub(Xw:V2?xy(Xw:qk(Xw)Q!V2&&S(zi.s>>50&15)<em&&hh(s,m,xv,z9,Up,zi)){zp++X!Wq)U0}B Xc!V2){Yh eu=Zo if(qs>=jo&&qs<=.953&&d<qa*q6){q8=k3;eu=zy(s,xv,m,qa*q6,Up,q8)M!eu)uh(s,xv,m,q6)Wc{xg(Xw;xv.jm(s,m,q6);}H1 Wc{if(d<0&&d+(Je)<=0)J4;}zp++X!Wq&&(d>0||jx||qf!=Uy)&&Ut<=qQ)U0}va.tl();jy();U0 xf=0;}Xe t4(Z4,Y qy){Yh vd=Jz Vk vd&&Yl<qy){vd=Zo Kv<N&&Yl<qy;a++)F je=1;je<=4;je++)F dir=0;dir<2;dir++)F d=1;d<N;d++){qt m;V2=0;if(dir==0){O=a;Vv=a+je;X1=Vv+d-1 Wc{Vv=a;X1=a+je-1;O=a-d M O<0||X1>=N||Vv>X1)Yw z3(Xw X xl(s,m,1)>1e-12&&xh(Xw){xg(Xw;vd=Jz}}}U0}HX AI VF sum8(Uv s){VF a[4];Z6<4;Uu a[i]=Yg(s[2*i],s[Ja{0,8,1,9,4,12,5,13})+Yg(s[2*i],s[Ja{2,10,3,11,6,14,7,15});Z6<2;Uu a[i]=Yg(a[2*i],a[Ja{0,1,8,9,4,5,12,13})+Yg(a[2*i],a[Ja{2,3,10,11,6,7,14,15})Ww Yg(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yg(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx f8(R*o,Y6*t,Yf*ix,S n){Z6<n;i+=8)*Yj(o+i)=(VF)qx(t,*(Wo*)(ix+i));}AI VF vex(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yt(t+200.5f,VI)-200;VF r=(t-Yt(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF vlg(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Yt((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI R hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI R hm(VF s){R x=s[0]I i=1;i<8;Uu x=E x,s W4 Ww x;}Zu xs{R ew=50;T Qc qH=511;Qg W Xi Xi,qC Xi Xi,ve Xi,es Xi,el Xi,fg Xi,qP[512*Kf;R*al,*be,*g,*z6,*tm;Uw db;S KS=0,K=0;Yn)S ra Xi,ca Xi C t5 P,ex P,xu=10,j5=1,zw P,rp P,qO[Hq,qI[Hq,mu=1,cv=0,t0=Jl ey=0,qj P,k0=-1;Yq>in[Hq,kc[Hq;Zu Pair{S a,b;Uw f,h;};Zl<Pair>pr;Uw ez,e0;S t6[Hq;Zx t7(Yf*p){qO[0]Yr Z5 qO[Va=qO[k]+qR[Ur];qI[N]=0;Yk=N;k--;)qI[k]=qI[Va+x7[Ur]Wg f9(Y b){xu=b;Us(W,V9 W);Y6 c=xu*.01,d=-Hm*xu/j5;Y9){Qg x Xi Ku<512;j++)x[j]=-80;Kg x[j]=c*H3)-b;F Z0 j+=8)*Yj(W[i]+j)=vex(*Yj(x+j))I j=N;j<512;j++)W[Vp=0;W[i][i]=0;}Z6<512;Uu Jp<512;j++)qC[j][i]=W[Vp;nh=0 Wg ba(Y qn Wp u=100*qn;Kg t5[j]*=j5/u;j5=u Wg q2(Y qn){j5=100*qn;Wi<=N Vl in[k]Ul,kc[k]Ul U3 in[Qk].Z3 j),kc[Jo+1].Z3 j);Yq>fr;K Yr Z5{Vx)fr.Z3 Zt)I Um Q fr.Xg)Zt=K++;Yv Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);db.Xu 5*z+16,0);R*p=db.Ve;p+=(-Qw)p/4)&7;al=p;be=al+z;g=be+z;z6=g+z;tm=z6+z;t6[0]Yr Zp t6[j+1]=t6[j]+(Jo-Qk+8)/8*8;ez.Xu t6[N]+8,0);e0=ez;pr.clear(Vs a++)F b:xw[a])if(hi[a]>=lo[b])pr.Z3{a,b,Uw((hi[a]-lo[a]+8)/8*8,1),Uw((hi[b]-lo[b]+8)/8*8,1)});Y0(t5,N,0.);Y0(zw,N,1.);k0=-1;}R at(Ji,S j)Q7 al[k*KS+Uc*be[k*KS+Uc Wg e1(){Xy u=mu*qw/j5;Xf pt[508],pq[508];pt[0]=pq[0]Yr Z5 pt[Va=pt[k]+qO[k],pq[Va=pq[k]+qI[Va;fill(e0.Zy,e0.Qf,0.f)Ho jd=Xb j,H Uw&v){R*x=&e0[t6[j]]V0 Zr<v Y8;i J1 a;Zz&a,&v[i],Jt;VF b;Zz&b,x+i,32);b+=a;Zz x+i,&b,32);}}Zg A&e:pr)jd(e.a,e.f),jd(e.b,e.h)U3{S l=Qk,h=Jo+1;rp[j]=u*(Q8*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);ex[j]=t5[j];Y6*x=&e0[t6[j]];R*y=tm+Zt;Yk=l;k<h Vl y[k*KS
]=x[k-l];}Qg a0 Xi,a1 Xi,a2 Xi;Y0(a0,512,-1e30f);Y0(a1,512,0.f);Y0(a2,512,0.f);cv Yr Z5{Vx)a0[Uc=-1e30f,a1[Uc=a2[Zt]Yr Um)if(Ko>1e-3)a0[Uc=xu*(rp[j]+t5[j]),a1[Uc=xu*u*Q8,a2[Uc=xu*u*qR[j]X k<=k0)B Y6 t=qO[k],q=qI[Va;VF x=VF{}-1e30f,*b=Yj(z6+Ux*m=Yj(tm+k*KS)Jb w=(Yj a0)[i]-(Yj a1)[i]*t-(Yj a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}R c=hm(x);cv+=c Jb y=b[i]-c;b[i]=vex(y<-ew?VF{}-ew:y);}}}Zx jc(S r){f8(qP+r*KS,qC[ra[r]],ca,K)Wg rq(S c){Qg t Xi;f8(t,W[ca[c]],ra,K)I Vr++)qP[r*KS+c]=t[r]Jj cx(Xy*l,Y*gr){++ey;Y z=cv;Yf n=K/8,s0=E k0,0)I Z0 j J1 x;Jr x[i]=j+i<N?R(xu*(l[j+i]-ex[j+i])):0.f;*Yj(el+j)=vex(x);}Us(es,V9 es);Y0(ra,512,qH);Y0(ca,512,qH)U3 if(Qk<=s0&&Jo>=s0)es[Uc=el[j],Kk=Kl=j;F Vr++)jc(r)I k=s0;k<N Vl{VF*H4*G=Yj(g+Ux*b=Yj(z6+Ux*e=Yj es,s{}X k>s0||k0<0 Q k>s0)Ui:in[k])es[Uc=el[j];Xo)G[i]=b[i]*e[i]M k==s0){Xo)s+=Hx=k0<0?G[i]:(Yj ve)[i]Wc{Vx)Lb+Zt*KS,0,K*4)I Um)Kk=j,jc(Zt);Uv qJ=Yj(al+(k-1)*KS)I Vr J1 v[8]={};Y6*m=qP+r*KS;Xo,m J1 p=qJ[i];v[0]+=*Yj m*p;v[1]+=V1+W6[2]+=V1+2*W6[3]+=V1+3*W6[4]+=V1+4*W6[5]+=V1+5*W6[6]+=V1+6*W6[7]+=V1+7*KS)*p;}s+=qS[r/8]=sum8(v)*G[r/8];}Vx)Hg)I Um)Kl=j,rq(Zt);}R t=hs(s);z+=log(t);t=1/t;Xo)Hx*=t;}F c=0;c<K;c++)be[(Ue)*KS+c]=ra[c]!=qH;Yk=Ue;k>s0;k--){Ui:in[k])Hg)I j:kc[k])Kl=j,rq(Zt);Qg e2 Xi;VF*qS=Yj(be+(k-1)*KS),*x=Yj(be+Ux*G=Yj(g+Ux*y=Yj e2,s{};Xo)y[i]=x[i]*G[i],Hx=VF{}I Vr J1 b=y[r/8]X hs(b)Jy)B VF c[8]I q=0;q<8;q++)c[q]=VF{}+b[q];Y6*m=qP+r*KS;Xo,m+=8)Hx+=*Yj m*c[0]+V1+Kp[1]+V1+2*Kp[2]+V1+3*Kp[3]+V1+4*Kp[4]+V1+5*Kp[5]+V1+6*Kp[6]+V1+7*Kp[7];}Xo)s+=Hx;R t=1/hs(s);Xo)Hx*=t;Ui:in[k])Lb+Zt*KS,0,K*4)I j:kc[k])Kk=j,jc(Zt);}Us(fg,V9 fg)U3 gr[j]=Ko>1e-3?-Ko:0,z-=xu*(Ko>1e-3?Ko*l[j]:0)I k=s0;k<=N;k++Q k>s0)Vx)gr[j]+=fg[Uc,fg[Uc=0;Jk==N)Yw VF*H4*b=Yj(be+Ux*v=Yj fg,s{};Xo)s+=Hx*b[i];R t=1/hs(s);Xo)b[i]*=t;Jk>k0)Xo)v[i]+=Hx*b[i];}Z z/xu Xm Qc qL=12;Y sH[qL]P,yH[qL]P,rH[qL]U nh=Wx uj(S t8,Y tol Wp gr P,d P,l2 P,g2 P,f=cx(t5,gr),c4=0;A e3=[&](Xy*a,Xy*b Wp s Yr Zp s+=a[j]*b[j]Ww s;}I it=0;;it++){c4 Yr Zp c4+=fabs(gr[j]Jx c4<tol||it>=t8)Yw Y aa[qL]U m=L nh,qL);Xz(gr,N,d)I t=1;t<=m;t J0 h=(nh-t)%qL;aa[h]=e3(sH[h],d)*rH[h]U3 d[j]-=aa[h]*yH[h][j]Jj c=.5/xu;if(m J h=(nh-1)%qL;c=1/(rH[h]*e3(yH[h],yH[h]));}Kg d[j]*=c;Hp=m;t;t--J h=(nh-t)%qL;Y b=e3(yH[h],d)*rH[h]U3 d[j]+=(aa[h]-b)*sH[h][j]Jj gd=e3(gr,d),mx Yr Zp mx=E mx,fabs(d[j])Jx gd<=0 Q!nh)Yw nh=0;B}Y st=Jm 10/xu/mx),f2=Jl tr=0 Zg;tr<8;tr++,st*=.35){Kg l2[j]=t5[j]-st*d[j];f2=cx(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yw}if(tr==8 Q!nh)Yw nh=0;B}S h=nh%qL;Kg sH[h][j]=l2[j]-t5[j],yH[h][j]=g2[j]-gr[j]C sy=e3(sH[h],yH[h]Jx sy>1e-12)rH[h]=1/sy,nh++;Xz(l2,N,t5);Xz(g2,N,gr);f=f2;}cx(t5,gr)Ww c4 Wg t9(R ka){Ke c[Kf,d[Kf U3{R*x=&ez[t6[j]];Y6*a=al+Zt,*b=be+Zt;Yk=Qk;k<=Jo Vl x[k-Qk]=k>k0?a[k*KS]*b[k*KS]:0;}Hw&e:pr){Yf a=e.a,b=e.b;if(zw[b]<=1e-3)B Yf la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Y6 da=1-zw[a]X zw[a]<=1e-3){fill(e.h.Zy,e.h.Qf,1.f);B}R t=0,u=0,q=da,v=da;Y6*ma=&ez[t6[a]],*mb=&ez[t6[b]]Ub<=hb-lb Vl t+=c[k]=mb[k]/e.h[k]Ub<=ha-la Vl q+=d[k]=ma[k]/e.f[k];Y6 ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yk=E ha,hb);k>=la;k--Q k<=ha){R&f=e.f[k-la];f+=((ti>0?E 1e-4f,u*ti):1.f)-f)*ka M k>=lb&&k<=hb)u+=c[k-lb];}Yk=L la,lb);k<=hb;k++Q k>=lb){R&f=e.h[k-lb];f+=((qi>0?E 1e-4f,v*qi):1.f)-f)*ka M k>=la&&k<=ha)v+=d[k-la];}}}Zx yf(Y ka){Xf o P,p P;Qg a1 Xi={},a2 Xi={}I Z5{Vx)a1[Uc=a2[Zt]Yr Um)a1[Uc=Q8,a2[Uc=qR[j];o[k]=Ur=0;Jk<=k0)B VF x{},y{},*H4*qQ=Yj(be+k*KS)Jb w=Hx*qQ[i];x+=w*
(Yj a1)[i];y+=w*(Yj a2)[i];}Ur=hs(x);o[k]=hs(y)Jj t=k0<0?0:t0;Yk=k0+1;k<=N Vl{qO[k]+=(t-qO[k])*ka;Jk<N)t+=o[k];}t=0;Yk=Ue;k>k0;k--){t+=Ur;qI[k]+=(t-qI[k])*ka;}}Y dd(S qD,S t8,Y tol,R ka Wp e Yr r=0;r<=qD;r++){e1();e=uj(t8,tol)X r<qD)t9(ka),yf(.8);}Z e;}Hr Beam{Kq>Zu St{Zn b[WN];R v,c5,qf;S zq;};T Y5 R NO=-1e30f;Qg nt Xi,Oc Xi,BT[64][256],LS[513*Kf U LK=0;D Wv P8[256][8];Y6*LP[513];Uw df;R mb[513];Zl<Zl<D>>um;Uw cs,z6;Zl<D>ci,f4,hk;Uw sk,pn;Zl<array<R,1>>dum;Y occ=.8;R eps=1e-4,wbe=1,e4=1;ll bc=0,e5=0,dups=0,e6=0,rt=Wx qm=-1,dh=0;Yq>dj,ja;Y vf=-1;Y j9=0,rs=0,rw=1e-9;S xp=80,RR=1,RS=5;Y RQ=0;Zl<Wv>bh;Y RT=3,jx=.3,ka=.6;Uw e7,ru;Qg L1 Xi Xi,L2 Xi Xi;Zx jb(){ftz()I m=0;m<256;m J0 n=0;Jr if(m>>i&1)P8[m]K7=i Zg;n<8;)P8[m]K7=0;}}Zx vv(H xs&G,S z8){Yf KS=G.KS;e7.Xd(Zm(KS)*(N+2)+8);ru.Xd(e7 Y8);Ke y[Kf,z[Kf U3{S l=E Qk,z8-1),h=Jo+1;if(l>=h)B R s=Jl n=0;Yk=h;k>l;k--Q k<h)s+=G.at(k,j);R q=L 1.f,E 0.f,s));y[n]=E q,eps);z K7=E 1-q,eps);}Z6<n;i J1 a;Zz&a,y+i,Jt*R(occ);Zz y+i,&a,32);Zz&a,z+i,Jt*R(occ);Zz z+i,&a,32);}Xo)e7[(h-i)*KS+G.Uc=y[i],ru[(h-i)*KS+G.Uc=z[i];}}Kq>OX Zx eg(xs&G,S W){Yf K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K4.mu;um.Xu N,{}Jx W>9999){Hw*v:{&cs,&sk,&pn}Kr(10*W)Zg A*v:{&ci,&hk}Kr(10*W);}vv(G,0);{Y6 c=G.xu*.01,d=-Hm*G.xu/G.j5;Y9)Kg L2[j][i]=L1[Vp=c*H3)-R(G.xu)Xm Zl<Qh>>xq,nx;if(W>9999)Hw*v:{&xq,&nx}Kr(5*W);xq.Xu 1,Qh>{});R qf Yr Zp qf+=Q8;xq[0].qf=qf;xq[0].zq=K;Yn)S ag[Kf,ca[Kf;Y0(ag,520,Km);Y0(ca,520,Km)C x6=.2,q3=30;R e8=0;Z6<512;Uu L1[Km][i]=L2[Km][i]=0;Y0(LS+K*LK,K,0.f)C t0=j9>0?Yl:0,dk=0;ll dm=bc;bh.Xu N+1,0)X xp)Yk=0,l=N;k+2<N Vl if(RQ>0?(Ue-k<=RQ*l&&l-(Ue-k)>=5)||l-(Ue-k)>=xp:(Vi)%xp==0)bh[k]=1,l=Ue-k;T Zn pm Xi[WN];Zn qL[WN];Yh pc Xi;Zu MQ{R sc;D id;};Zl<MQ>mq;F Z5{Ui:G.kc[k])if(ag[G.Uc==j)ag[G.Lc r=G.Zt;ag[r]=j;Qg t Xi;f8(t,L2[j],ca,K)I c=0;c<K;c++)LS[c*LK+r]=t[c];}F Xk)qL[w]Yr j:G.kc[Va)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Y6 Ts=G.qO[Va;H Zm n=xq Y8;R fa=0;{S c=0 Qm<n;q+=1+n/64)fa+=xq[q].qf,c++;fa/=c M j9>0&&k>40&&!(k&7)&&bc>dm Wp now=Yl,wp=(now-t0-dk)/(bc-dm),xn=j9-now;F i=k;i<N;Uu if(bh[i])xn-=rs/rw*(N-i-1);W=L 45000.,E 3000.,xn/(N-k)/E wp,1e-9)));}R e9=0,bd=0,dl Xi;Y6*be=G.be+k*G.KS,*K5 I Vr J0 j=ag[r];pc[r]=Zo if(j==Km){nt[r]=NO;Oc[r]=dl[r]=0;B}R w=ly[r]-e4*R(G.xu*(G.t5[j]+G.rp[j]));dl[r]=ln[r]-w;e9+=w;Oc[r]=cc*qR[j];bd=E bd,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Q8*Ts-R(qR[j])*Q8+qR[j]*fa)I Xk)pm[r][w]Yr p:kh[j])if(hi[p]>=k Q lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Jz Yv nt[r]=NO;}}F g=0;g<n32;g++){R*t=BT[g];t[0]Yr m=1;m<256;m J0 l=Vh(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z6.Xd(n);Y0(mb,K+1,NO);mq Ul;e5+=n Qm<n;q++){Kx[q];H D Wv*y=(H D Wv*)s.b;R Kz,d Yr g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];R x=s.v+e9+((a+b)+(c+d))-cc*(s.c5-Ts)*s.qf,dp=fa-s.qf;Zn m Yr Xk)m|=qL[Jv __builtin_expect(m!=0,0)J d7=0,r Yr Xk){Zn z=qL[Jv z)d7+=__builtin_popcountll(z),r=w*64+Vy(z);}z6[q]=NO;if(d7==1)mq.Z3{x+nt[r]+LS[s.zq*LK+r]+dp*Oc[r],D(q<<9|r)});B}z6[q]=x;x+=E 0.f,dp*bd)X x>mb[s.zq])mb[s.zq]=x;}R Q5=NO,mk[513]I c=0;c<=K;c++Q mb[c]<=NO)B VF x=VF{}+NO;Hl*nz=(Uv)nt;Ld+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q5=E Q5,mb[c]+mk[c]);}Hw&x:mq)Q5=E Q5,x.sc);Xy zw=W/(1-x6);Zm xt=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,W/16)));R f7=-1e20f;if(Q5<=-1e25f){qm=-1;Z;}A fb=[&]Qw q,R th,R*os,D*oi)AL{Kx[q];Y6 bs=z6[q],dp=fa-s
.qf,tp=bs+E 0.f,dp*bd);Y6*p=LP[s.zq]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uv)p+dp*((Uv)p)[1];VI sl=((Wo*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(H VX*)s.b;wd=Yg(bb,ix)Wc Jr wd[i]=((Yf*)s.b)[ix[i]]U m=y6((VI)(sc>th))&~y6(wd<<(31-(sl&31)));VB pb;Zz&pb,P8[m],8);VI pv=Yt(pb,VI);VF a=Yg(sc,pv);VI b=Yg(sl|S(q<<9),pv);Zz os+o,&a,32);Zz oi+o,&b,32);o+=__builtin_popcount(m);}Z o;}I att=0;;att++,q3*=2){Y6 wf=n*20<zw||att>4?-1e20f:Q5-q3;df.Xd(Zm(K+1)*(K+16)*3+64);R*lp=df.Ve;lp+=(-Qw)lp/4)&7;F c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Y6 w1=wf-mb[c];Zu E2{R k;S r;}e[Kf U m=0;Hl*nz=(Uv)nt;if(mk[c]>w1)Ld+nz[i]I z=y6((VI)(y>E w1,-1e25f)));z;z&=z-1 J r=Vh(z);e[m++]={y[r],i*8+r};}Xc m>24)sort(e,e+m,[](H E2&a,H E2&b){Z a.k>b.k;});Yv F a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Kv<m;a+=8,lp+=24)Jr{Yh u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jr lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 M n*20<zw){q3=60;Yw}pn Ul;Ke os[1024];T D oi[1024]V0 q=xt/2;q<n;q+=xt Q z6[q]<=NO Wh m=fb(q,wf,os,oi);Z6<m;Uu pn.Z3 os W4;}for(Zm q=xt/2;q<mq Y8;q+=xt)if(mq[q].sc>wf)pn.Z3 mq[q].sc);Zm rk=zw/xt;if(pn Y8>rk+1){Qo+rk,Vt;f7=pn[rk];q3=E 4.,1.3*(Q5-f7)+1);Yw}if(wf<=-1e19f){q3=60;Yw}}H Zm cap=2*Zm(zw)+64*(K+16)+1024;if(cs Y8<cap)cs.Xd(cap),ci.Xd(cap);Zm nc=0;A yg=[&]Qw to){pn.Xu cs.Zy,cs.Zy+nc);Qo+to,Vt;f7=pn[to];Zm m=0 V0 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f7;}nc=m;}Qm<n;q++Q z6[q]>NO)nc+=fb(q,f7,&cs[nc],&ci[nc]Jx J7);}Hw&x:mq)if(x.sc>f7){cs[nc]=x.sc;ci[nc++]=x.id;if(J7)M nc>1.25*zw+64)yg(zw);e6+=nc X!nc){qm=-1;Z Qd lg=8;Vk(1u<<lg)<nc*2)lg++;f4.Xu 1u<<lg,0);nx.Xd(nc);hk.Xd(nc);sk.Xd(nc);D m=0;Y6 t6=e8;R mx=NO V0 c=0;c<nc;c++){H D id=ci[c],r=id&511;Kx[id>>9];Yf j=ag[r]X pc[r]){Zn z Yr Xk)z|=pm[r][Jv z)B}Qh>&t=nx[m]I Xk)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];T H Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jw,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;F Xk)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jw;D x=h>>(64-lg),tg=h&255;Y6 v=s.v+LS[s.zq*LK+r]-cc*Q8*s.c5-t6;S at=-1 Zg;f4[x];x=(x+1)&((1u<<lg)-1)Q(f4[x]&255)!=tg)B D i=(f4[x]>>8)-1;H Qh>&o=nx[i];Yh e=o.zq==S(r)I Xk)e&=o.b[w]==t.b[w]X e){at=i;Yw}Xc at>=0){dups++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=E mx,v);B}t.v=v;t.c5=s.c5+qR[j];t.qf=s.qf-Q8;t.zq=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=E mx,v);f4[x]=++m<<8|tg M!m){qm=-1;Z;}x6=.7*x6+.3*L.75,1-Y(m)/nc)X m>1.1*W+64){pn.Xu sk.Zy,sk.Zy+m);Qo+W,Vt;R c=pn[W];D o=0 Zg D Zr<m;Uu if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bc+=m;nx.Xd(m);um[k].Xu hk.Zy,hk.Zy+m);e8=mx;xq.Ug(nx)I j:G.kc[k])if(ca[G.Uc==j)ca[G.Lc c=G.Zt;ca[c]=j;f8(LS+c*LK,L1[j],ag,K)M bh[k]Wp a=Yl;bg<WN>(G,k,xq);a=Yl-a;dk+=a;rs+=a;rw+=N-k-1;}}cy<WN>(xq);}Kq>Zx bg(xs&G,Ji,Zl<Qh>>&xq){Yf K=G.K;K4.mu,Ts=G.qO[Va;Y6*K5,*be=G.be+k*G.KS;Ke dl Xi U rb Xi;Y0(rb,512,-1)U3 if(Qk<=k&&Jo>k)rb[G.Uc=j;F Vr++)dl[r]=rb[r]<0?0:ln[r]-ly[r]+e4*R(G.xu*(G.t5[rb[r]]+G.rp[rb[r]]));Uw sc(xq Y8);R Q5=NO Qm<xq Y8;q++Ki&s=xq[q];R x=s.v-cc*(s.c5-Ts)*s.qf+wbe*log(be[s.zq]+1e-30f)I e=Hh=s.b[e];b;b&=b-1)x+=dl[e*64+Vy(b)];sc[q]=x;Q5=E Q5,x)Jj rx=0;Ke fg Xi;Us(fg,V9 fg);Us(G.ve,V9 G.ve);G.t0=0 Qm<xq Y8;q++Wp w=jx*(sc[q]-Q5)X w<-12)B w=exp(w)Ho&s=xq[q];rx+=w;G.ve[s.zq]+=w;G.t0+=w*s.c5;F e=Hh=s.b[
e];b;b&=b-1)fg[e*64+Vy(b)]+=w;}F Vr++)G.ve[r]/=rx;G.t0/=rx;Y0(G.zw,N,1.)U3 if(Jo<=k)G.Ko=0;X7 Qk<=k)G.Ko=E 0.,1-fg[G.Uc/rx);G.k0=k;G.nh=Wx dt=G.t0-G.qO[Va I m=Vi;m<=N;m++)G.qO[m]+=dt*Y(N-m)/(N-k-1.);G.dd(RR,RS,RT,ka);vv(G,Vi);}Kq>Zx cy(Zl<Qh>>&xq){Yq>id(xq Y8)V0 Zr<id Y8;Uu id[i]=i;S kp=min<S>(id Y8,60);X2(id.Zy,id.Zy+kp-1,id.Qf,[&]Yz{Z xq[a].v>xq[b].v;});qm=vf=-1;F q=0;q<kp;q++){Yq>r(N);D c=id[q]I k=N;k--;){D x=um[k][c];r[k]=x&511;c=x>>9 Jj g=0,e=0,t=0,co=jk;F Z5{Jk)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x7[r[k]];t+=qR[r[k]]Jj f=(jq+g)/(jq+100.*(Ue))*100*exp(-co*qw-Hm*e)X f>vf)vf=f,ja=r,dh=g;if(co<=qQ&&f>qm)qm=f,dj=r;}}Zx go(xs&G,S W){G.K<=128?eg<2>(G,W):G.K<=256?eg<4>(G,W):eg<8>(G,W);}};T xs gd;T Beam bm;Kc rc(qc&xq,Y j9 Wp rd=ts;ts=0;Yq>p(N);Y9)p[i]=i;sort(p.Zy,p.Qf,[](W3 b J x=lo[a]+hi[a],y=lo[b]+hi[b]Ww x<y||(x==y&&a<b);});gd.q2(1/(jq+88.*(Ue))Jx gd.K>(gd.pr.Xg?.5:.3)*N Q!gd.pr.Xg Z7 j9*=.5;rd=.2;}bm.jb();gd.t7(p.Ve)C Q5=-1;H0<6;z7++Q z7){gd.t7(bm.ja.Ve);gd.k0=-1;Y0(gd.zw,N,1.);gd.ba(1/(jq+bm.dh));}gd.f9(20);gd.dd(z7?3:6,12,8,.6);bm.j9=z7?j9:0;F w=z7?30000:100;;w*=10){bm.go(gd,w)X!bm.ja.Xg||w>3000)Yw}if(bm.ja.Xg)Yw if(bm.qm>Q5){Q5=bm.qm;xq.jb(bm.dj);qu(xq)M(z7&&Q5>0)||Yl>j9)Yw if(bm.qm<0)gd.mu*=1.5;}bm.um Ul X Q5>0)ts=rd;Z Q5>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xy TL=atof(envs("ROUTE_TL","4.75"));RNG zi(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fh();N U1;L0=zd();qQ=zd();Qv.Xd(N);qR.Xd(N);x7.Xd(N);dn.Xd(N);jq=0;Y9){Qv[i]=wu();qR[i]=zd();x7[i]=zd();dn[i]=zd();jq+=Qv[i];jk+=x7[i]*L0+qR[i]*dn[i];}SR.Xu(Zm)N*N,0)J8=L vk(),100000u)J8|=L vk(),1000u)<<17;S qP U1;xw.Xu N,{});kh.Xu N,{})I e=0;e<qP;e++U2 U1-1,v U1-1;xw[u].Z3 v);kh[v].Z3 u);}lo.Xd(N);hi.Xd(N);Y9){lo[i]U1-1;hi[i]U1-1;}qB=jq+100.0*(Ue);qw=Uy/Q6)qQ;jz();Y9)yl[i]={S(qR W4,Qu}C wg Yr a=0;a<N;a++Wp m Yr b=0;b<N;b++)m=E m,sv(K6);wg+=m;}vy=E Uy,jq+0.7*wg)Ka Wy)Kh=(Jg);c8=.15;uz();jl(Uy/vy);z4();Yq>c6=ko([](S,Ks uu(v);}Jx c6.Xg||!z2(c6)){Zl<Wv>nf(N,0);c6 Ul;fi(nf,0,&c6)M!z2(c6))Z 1;qc xq;xq.jb(c6);qu(xq)X N>=2 Q N>=12&&!rc(xq,TL*.5))for(;xq.za>qQ&&Yl<TL*.9;){qc a=xq;ud(a,zi,L TL*.96,Yl+TL*.065)Jx a.za<xq.za)xq=a;}{S vg=0;U8)vg+=hi[i]-lo[i];zx.xz=vg>.26*N*N&&qP<2*N;Y k8=N>=150&&vg>.22*N*N&&qP<3*N?.95:.95;cl(xq,zi,TL*(N<50?.962:k8),.7);xq=W5?xq:xm;if(N>=50&&!W5 Wp tm=Yl X ff.n)ff.uj(xq,L TL*.985,tm+TL*0.05));}}qc s=W5?xq:xm;t4(s,TL*0.994)X!W5&&Yl<TL){s=xm;t4(s,TL);}}Wf&kc=(!W5&&z2(xm.p)&&xx(xm.p)<=qQ)?xm.p:xq.p;string e2;F Z5{e2+=to_string(kc[zz?Ue-k:k]+1);e2+=Vi<N?' ':'\n';}fputs(e2.c_str(),stdout)Ww 0;}
