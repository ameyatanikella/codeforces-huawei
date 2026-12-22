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
AI VI qx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned y6(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool ni(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned hc(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int nf(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
#include <sys/resource.h>
extern "C" int GetProcessTimes(void*,void*a,void*b,void*c,void*d){rusage r;getrusage(RUSAGE_SELF,&r);*(unsigned long long*)c=r.ru_stime.tv_sec*10000000ull+r.ru_stime.tv_usec*10;*(unsigned long long*)d=r.ru_utime.tv_sec*10000000ull+r.ru_utime.tv_usec*10;return 1;}
static double processCPU(){uint64_t c=0,e=0,k=0,u=0;if(!GetProcessTimes((void*)(intptr_t)-1,&c,&e,&k,&u))return-1.0;return(double)(k+u)*1e-7;}
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;static double lastWall=-1.0,lastCPU=0.0;if(wall-lastWall>0.005){double c=processCPU();lastCPU=c>=0.0?c:wall;lastWall=wall;}static double used=0.;used=max(used,lastCPU+(wall-lastWall));return max(used,.5*wall);}
#define R for(int
#define Y double
#define S int
#define Z return
#define H const
#define Zf static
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
#define Q [505]
#define Zt qj[j]
#define Zu struct
#define V s.p
#define O auto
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
#define A Z Zo
#define J ){S
#define Z9 H Z4,H qt&m
#define Ya Z4,H qt&m
#define Yb H Z4
#define Yc Z true;
#define Yd S a=m.a,b=m.b,c
#define E ;R
#define Yf H S
#define Yg __builtin_shuffle
#define Yh bool
#define Yi s.PO
#define Yj (VF*)
#define Yk R k
#define Yl -numeric_limits<Y>::infinity()
#define Ym elapsed()
#define Yn alignas(32
#define Yo s.PP
#define Yp s.q5
#define Yq Zl<S
#define Yr =0;R
#define Ys else
#define Yt __builtin_convertvector
#define Yu 524287)
#define P ){if(
#define Yw break;
#define Yx while(IN[IP]>='0'&&IN[IP]<=
#define Yy a=m.a,b=m.b,c
#define Yz (S a,S b)
#define Y0 fill_n
#define Y1 sizeof(S)
#define Y2 Zf Z2
#define L min(
#define U ;S
#define Y5 Zf constexpr
#define T ;}if(
#define Y7 H F
#define I max(
#define Y9 .size()
#define Xa Z6<N;i++
#define Xb [&](S
#define Xc }if(
#define Xd resize
#define Xe Zf Y
#define Xf Zf Zx
#define Xg r.qh
#define Xh [512]
#define Xi >>19)
#define Xj w=0;w<WN;w++
#define Xk Zf S
#define Xl empty()
#define Xm V[k]
#define Xn Z6<n;i++
#define Xo 131071)
#define Xp s.at
#define Xq qg.ql
#define C ;Y
#define Xs &65535
#define Xt assign(
#define Xu Y zo,Y qf,Y
#define Xv s,m)
#define Xw clamp(
#define Xx i++)
#define Xy H Y
#define Xz copy_n
#define X0 int16_t
#define X1 m.c
#define X2 Ys if(
#define X3 nth_element
#define X4 s.qn
#define X5 u][v]
#define X6 qg.qr[u]
#define X7 Yp[v]
#define X8 short
#define B m.a
#define Va k+1]
#define Vb x=V[a],y=V
#define Vc v=0;v<N;
#define Vd Xi*.000002
#define Ve data()
#define Vf (IN[IP++]-'0')
#define Vg V[i
#define Vh __builtin_ctz
#define Vi k+1
#define Vj s.zv
#define Vk while(
#define Vl ;k++)
#define Vm uint16_t
#define Vn zg.qh
#define Vo IN[IP]==
#define Vp i][j]
#define Vq Xb i,S j
#define Vr r=0;r<K;r
#define Vs )E a=0;a<N;
#define Vt pw.end(),greater<F>())
#define Vu zg.qr()
#define Vv m.b
#define Vw *X4-0.002*rv
#define Vx R j:kc[k]
#define Vy __builtin_ctzll
#define Vz Y2 Yh
#define V0 Zg Zm
#define V1 *Yj(m
#define V2 m.xf
#define V3 >>32)
#define V4 template
#define V5 second
#define V6 m.dC
#define V7 Yb,RNG
#define V8 qb::qv
#define V9 0,sizeof
#define Ua Yk=a;k
#define Ub E k=0;k
#define Uc Zt]
#define Ud qr()
#define Ue N-1
#define Uf .001*X4
#define Ug 1.0
#define Uh swap
#define Ui .001
#define Uj R j
#define Uk )M Y
#define Ul X1+1
#define Um .clear()
#define Un j:in[k]
#define Uo Z4,qb&w,RNG&r,Xu qa
#define Up Gi+=m.py;s.Ei+=m.pz
#define Uq s.zb+=V6;s.Up;s.kq(
#define Ur qf,qa
#define Us p[k]
#define Ut memset
#define Uu s.zb
#define Uv H VF*
#define Uw Zl<F>
#define Ux k*KS),
#define Uy (H VH*)
#define Uz qu(s);
#define U0 =(S)ze()
#define U1 J u
#define U2 E Zp
#define U3 >>17)
#define U4 S((
#define U5 hi[v]
#define U6 v:xx[u]
#define U7 Z6<N;++i
#define U8 ]X v<0)A
#define U9 u2[v][Xg(L nr[v]
#define Wa >>16
#define Wb ;}Ys
#define Wc lo[v]
#define Wd zf(0,Ue)
#define We H Yq>
#define Wf ;}Zx
#define Wg )M S
#define Wh hi[u]
#define Wi Yk=0;k
#define Wj s,zg,m
#define Wk xm(s,m,1,qf)
#define Wl v=0;Yx'9')v=v*10
#define Wm x=V[p1],y=V[p2
#define Wn Zf Yh
#define Wo A S
#define Wp H VI
#define Wq ){Y
#define Wr xw.q0
#define Ws Yp[u]
#define Wt Yi[b]-Yi[a]
#define Wu Yo[b]-Yo[a]
#define Wv char
#define Ww 0;Y
#define Wx R Vc v++
#define Wy Ur,q4-1)){jj.yz
#define Wz Yz{Z(a<0||b<0)
#define W0 H Zj qP=524287u;m.py=U4 n1&qP
#define W1 ;Z
#define W2 -Yi
#define W3 S a,S
#define W4 [i])
#define W5 xn.p.Xl
#define W6 KS)*p;v
#define W7 Ui+38*L.01,X4)
#define W8 first
#define W9 R Z1
#define Qa -Yo
#define Qb ;memmove
#define Qc ;}S
#define Qd (Zj)
#define Qe end()
#define Qf q1&&qe
#define Qg Yn)F
#define Qh St<WN
#define Qi lo[u]
#define Qj u,v)
#define Qk lo[j]
#define Ql (q6&16383)
#define Qm V0 q=0;q
#define Qn J p1=B,p2=X1
#define Qo X3(pw.Zy,pw.Zy
#define Qp J Yy=m.j,d=Ul
#define Qq Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qr Xi)-U4 o1 Xi+(o2 Xi+(o3 Xi
#define Qs pz+=U4 t U3+(z U3)-U4 l U3
#define Qt {0,1,2,3,4,5,6
#define Qu S(x8 W4,X0(lo W4,X0(hi W4
#define Qw (Zm
#define Qx v5[Xg(xg)]
#define Qy (Vi)*G.KS]
#define Qz t=0;t<ns;t+=8)
#define Q0 I 0.,ph.xe-tf)-te-1.e-12
#define Q1 qt&m
#define Q2 m.pz
#define Q3 ;}Y2 Zx
#define Q4 Vq P i<0||j==N)Z 0.;S
#define Q5 top
#define Q6 Zf Zl
#define Q7 (Y
#define Q8 H{Z
#define Q9 x8[j]
#define Ja (S)(((Zn
#define Jb 2*i+1],VI
#define Jc ;Z6<K/8;Xx{VF
#define Jd qt m X!ju(Wj)Uk d=xm(s
#define Je X t>qy)Yw Y qz=(t-q3)
#define Jf );Q2=U4 n1 Xi+(n2 Xi+(n3
#define Jg sr(Qj&Xo+((sr(Qj U3<<19
#define Jh zp>=0?zp:k3[Vu&4095]/zo
#define Ji 1ULL<<
#define Jj S k
#define Jk ;}Y
#define Jl if(k
#define Jm 0;S
#define Jn L 1.,
#define Jo w.q2
#define Jp hi[j]
#define Jq Uj=0;j
#define Jr *(VI*)
#define Js Z6<8;Xx
#define Jt y==x||y==x+1
#define Ju v3[x]+vj[y]-
#define Jv w]&~s.b[w]X
#define Jw 0xD6E8FEB86659FD93ull
#define Jx )X
#define Jy ==0
#define Jz ++J
#define J0 ;H Yh
#define J1 +=8){VF
#define J2 w.zi(m)
#define J3 SR[Qw)a*N+b]
#define J4 M if(!xl(Xv)M xh(Xv
#define J5 Z9 J Yy=X1,d3=b-a,d4
#define J6 py+=U4 t&Xo+(z&Xo)-U4
#define J7 nc>2*Zm(zx)+256)yg(zx
#define J8 V0 Zr<Qw)N*N;Xx SR[i]
#define J9 Y2 Y
#define Ka E Z1
#define Kb S u
#define Kc Q Q
#define Kd Zf F
#define Ke 520]
#define Kf 32)
#define Kg Y5 S
#define Kh R Zp
#define Ki qd[X5
#define Kj ){O
#define Kk r.Ud
#define Kl ra[Uc
#define Km ca[Uc
#define Kn xt::qH
#define Ko 1]:N
#define Kp zx[j]
#define Kq KS)*c
#define Kr V4<S WN
#define Ks )v->reserve
#define Kt S v){Z
#define Ku Y qf,Y qa
#define Kv E j=0;j
#define Kw R a=0;a
#define Kx ue+(b-a)
#define Ky H Qh>&s=xr
#define Kz w=0;w<W;w++
#define K0 a=0,b=0,c=0
#define K1 A V2=2;B=a;Vv=b;X1
#define K2 56&15)<v4&&na)u=x0[(
#define K3 &](VI q)AL{VI x=qx(qJ
#define K4 W1(Ju(q&Yu*Uf+(q Vd)
#define K5 Y7 cc=G.xv*qw/G.j6*G
#define K6 ly=&e8[Qy,*ln=&ru[Qy
#define K7 a,b)
#define K8 [n++]
#define K9 jg[u]
#define Ha Vg-1]
#define Hb i,j)
#define Hc (q6&8191)Jy
#define Hd s.zf(B,X1)
#define He ++z8){U7 Wq qm=-1e6
#define Hf 0;r<2;r++){H X8 sh
#define Hg if(Km==j)Km=qH,rq(Zt
#define Hh 0;e<WN;e++)for(Zn b
#define Hi U4 o1&qP)+(o2&qP)+(o3
#define Hj J6 l&Xo+(h&Xo);m.Qs
#define Hk v=kz[u][Xg(Kf]Xs;if
#define Hl Q4 x=Vg],y=V[j];D
#define Hm i,Kf;a=so(a)*F(occ
#define Hn Uv l=(Uv)(LS+c*LK),
#define Ho .002
#define Hp copy
#define Hq ;O
#define Hr true;
#define Hs R t
#define Ht 506]
#define Hu };Zu
#define Hv V[c
#define Hw w.q0
#define Hx jy&&qz
#define Hy for(O
#define Hz &&Xq>=4
#define H0 qS[i]
#define H1 pair<S,S
#define H2 w.xs(s
#define H3 F(sv(Hb)+d*F(rv(Hb
#define H4 R z8=0;z8
#define H5 v9.x6(s)
#define H6 Z4,qb&w,H
#define H7 qS=Yj(al+Ux
#define H8 f&=f-1){Yf
#define H9 *qw,-0.5*zk,2.0*zk
#define La i=Ue;i>=0;i--U1=p3
#define Lb Qz{Wp qG=Jr(ci+t),qK
#define Lc AL{Yf i=ci[q],j=cj
#define Ld if(Kl==j)Kl=qH,Ut(qP
#define Le Uc=Kn;Uj:G.in[k]J
#define Lf Z6<n8;Xx{VF y=l[i]
#define Lg [i]-v3[j]:qo[Vp-vj
#define Lh ;Zj l=sr(x,v),h=sr
#define Li sr(y,v);m.Hj+(h U3
#define Lj Hs=ns;t&7;t++)ci[t
#define Lk Jr(cj+t),K=Jr(ck+t
#define Ll jx+xm(s,h,1,qf)+k8
#define Lm s);z5();mg(qe);zs(
Zu RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Ud{s^=s<<13;s^=s>>7;s^=s<<17;Z s Jk uni(){Z(Ud>>11)*(Ug/9007199254740992.0)Qc qh(S n){Z(S)(((Ud V3*(Zn)Qd n)V3;}};Zf H Wv*envs(H Wv*k,H Wv*d){H Wv*v=getenv(k)W1 v?v:d;}Q6<Wv>IN;Zf Zm IP=0;Xf fj(){IN.Xd(1<<22);Zm jf=0 Zg;;P jf==IN Y9)IN.Xd(IN Y9*2);Zm r=fread(IN.Ve+jf,1,IN Y9-jf,stdin)X r==0)Yw jf+=r;}IN.Xd(jf);IN.Z3 0);}Xf us(){Vk IN[IP]&&(Vo' '||Vo'\n'||Vo'\r'||Vo'\t'||Vo'\v'||Vo'\f'))IP++;}Zf ll ze(){us();ll Wl+Vf;Z v;}Zf Zj vm(){us();Zj Wl+Qd Vf;v*=1000;if(Vo'.'){IP++;Zj zk=100;Yx'9'){v+=zk*Qd Vf;zk/=10;}}Z v;}Xe wv(){us()C Wl+Vf X Vo'.'){IP++C f=0.1;Yx'9'){v+=Vf*f;f*=0.1;}}Z v;}Xk N;Zf ll L0,qQ;Q6<Y>Qv;Q6<ll>qR,x8,ds;Q6<Zj>SR;Q6<Yq>>xx,kh;Zf Yq>lo,hi;Xe jr,qB;Y2 Zj sr Wz?0u:J3;}J9 sv Wz?0.0:Q7)(J3&0x1FFFFu)*0.001;}J9 rv Wz?0.0:Q7)(J3 U3*0.001;}J9 wh(Y G){Z qB==0?0.0:log(I jr+G,1e-12));}Xe qw=Ug;J9 wi(Y G,Y qn,Y dG P qB==0)Z 0.0;if(qn>Ug||jr+G+dG<Ug)Z wh(G+dG)-wh(G)C x=dG*qn;if(x>=0.05||x<=-0.05)Z wh(G+dG)-wh(G)W1 x*(Ug-x*(0.5-x*(Ug/3.0-x*0.25)));}J9 ut(Y z Wq zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t ww=(int32_t)(12102203.0f*(F)zc+1064986823.0f);F r;Zz&r,&ww,sizeof r)C v=z>-20.0?Q7)r:0.0;Z z>=0.0?Ug:v;}Wn z2;Zf ll jl;Zf ll xy(We&p){ll ctx=0,c=jl;R a:p){c+=x8[a]*ctx;ctx+=qR[a];}Z c;}Xf yh(We&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk=0;Vi<N Vl{Zj v=SR[Qw)Us*N+p[Va];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xf dw(We&p,Y&G,Y&qH){ll Gi,Ei;yh(p,Gi,Ei);G=(Qq;}Xe dx(We&p Wq G,qH;dw(p,G,qH)W1 wh(G)-Q7)xy(p)/Q7)qQ-0.002*qH;}Wn z3(We&p P(S)p Y9!=N)A Yq>q5(N,-1)E Z5{if(Us<0||Us>=N||q5[Us]!=-1)A q5[Us]=k;}W9{if(q5[u]<Qi||q5[u]>Wh)A R U6)if(q5[u]>=q5[v])A}Yc}Zu ry{S o,p;X0 e,l;};Zf ry yl Q;Zf Yq>p3;Xk ki=0;Q6<Zn>kj,kb;Vz wx Yz{Z(kj[Qw)a*ki+(b>>6)]>>(b&63))&1ULL;}Vz wy Yz{H Zn*da=&kb[Qw)a*ki],*ab=&kj[Qw)b*ki]E w=0;w<ki;++w)if(da[w]&ab[w])Yc A}Vz p4 Yz{Z a!=b&&!wx(K7&&I lo[a]+1,lo[b])<=L hi[a]+1,hi[b])&&!wy(K7;}CW Xf j2(){Yq>kk(N,0)Ka R U6)kk[v]++;p3 Um;Yq>st;W9 if(!kk[u])st.Z3 u);Vk!st.Xl U1=st.back();st.pop_back();p3.Z3 u)E U6)if(--kk[v]Jy)st.Z3 v)Qc W=(N+63)/64;ki=W;Zl<Zn>wz(Qw)N*W,0),c9(Qw)N*W,0)E La[i]E U6){wz[Qw)u*W+v/64]|=Ji(v%64)E Kz)wz[Qw)u*W+w]|=wz[Qw)v*W+w];}}Xa J v=p3[i]E u:kh[v]){c9[Qw)v*W+u/64]|=Ji(u%64)E Kz)c9[Qw)v*W+w]|=c9[Qw)u*W+w];}}kj=c9;kb=wz;O ym=[&](H Zl<Zn>&bs,Kb){Yq>kc;R Kz){Zn x=bs[Qw)u*W+w];Vk x J b=Vy(x);kc.Z3 w*64+b);x&=x-1;}}Z kc;}E round=0;round<4;round++){Yh js=Zo R La[i];Yq>d=ym(wz,u)X d.Xl)M Yq>hs;R v:d)hs.Z3 U5);sort(hs.Zy,hs.Qe)U qm=Wh V0 k=0;k<hs Y9 Vl qm=L qm,hs[k]-(S)(Vi)Jx qm<Wh){Wh=qm;js=Hr}}Xa J v=p3[i];Yq>a=ym(c9,v)X a.Xl)M Yq>ls;R u:a)ls.Z3 Qi);sort(ls.rbegin(),ls.rend())U qm=Wc V0 k=0;k<ls Y9 Vl qm=I qm,ls[k]+(S)(Vi)Jx qm>Wc){Wc=qm;js=Hr}Xc!js)Yw}}Wn fk(H Zl<Wv>&kl,S q3,Yq>*kc=nullptr){Yq>kk(N,0)Ka if(!kl[u])R U6)kk[v]++;Zl<Yq>>uu(N+1);priority_queue<H1>,Zl<H1>>,greater<H1>>>p5;O yo=Xb v,Jj P Wc<=k)p5.push({U5,v});Ys uu[Wc].Z3 v);}Ka if(!kl[u]&&kk[u]Jy)yo(u,q3)E k=q3;k<N Vl{R v:uu[k])p5.push({U5,v});uu[k]Um X p5.Xl)A O[h,v]=p5.Q5();p5.pop(Jx h<k)A if(kc)kc->Z3 v)E w:xx[v])if(--kk[w]Jy)yo(w,Vi);}Yc}V4<class w0,class dy>Zf Yq>vy(w0 km,dy dz){Yq>kn(N),bj(N),w1;Zl<Wv>kl(N)E Vc++v){kn[v]=kh[v]Y9;++bj[U5];}Wi<N;++k J ql=0,w2=k Zg;w2<N;++w2){ql+=bj[w2]X ql>=w2-Vi)Yw}S qm=-1,zr=k?w1.back():-1;Y zn=Yl E Vc++v P kl[v]||kn[v]||Wc>k||U5>w2||U5<k Uk x=km(zr,v)X x>zn){qm=v;zn=x;}Xc qm<0)Z{};w1.Z3 qm
);kl[qm]=1;--bj[hi[qm]]E v:xx[qm])--kn[v];dz(qm);}Z w1;}Zf Yq>ko(H function<Y(S,S)>&km){Z vy(km,[](S){});}Zf Yq>vz(We&fl){Yq>p6(N)E Z5 p6[fl[k]]=k;Z ko(Xb,Kt-Q7)p6[v];});}Xe v0=Ug;J9 wEdge Yz{Z sv(K7-0.002*v0*rv(K7;}Xe uv(Kt qR[v]Jy?1e18:Q7)x8[v]/Q7)qR[v];}HX Zf Zj qd Kc;Yn)Xk fm Q Xh;Kd yp;Zu rz{S v;rz(ll x=0):v(S(x)){}operator ll()Q8 v;}Hu qc{Yq>p,q5;rz PO[Ke,PP[Ke;Zj zv Xh={}U lw Xh={};ll zb=0,Gi=0,Ei=Ww G=0,qH=0,qn=Ug;Zx kq(){G=(Qq;qn=(jr+G>=Ug)?(Ug/(jr+G)):2.0 Wf jc(We&r3){p=r3;q5.Xt N,0);Wd;zb=xy(p);yh(p,Gi,Ei);kq()Wf zf(W3 c){Ua<=c Vl{q5[Us]=k;PO[Va=PO[k]+qR[Us];PP[Va=PP[k]+x8[Us];}Yk=I a-1,0);k<=c Vl uw(k)Wf uw(Jj U1=Us U v=Vi<N?p[Va:N;zv[u]=v<N?Ki:0;lw[u]=X0(fm[X5)Jk qE()Q8 wh(G)-Q7)zb*qw-0.002*qH Qc at(Jj)Q8(k<0||k>=N)?-1:Us;}Hu qt{S xf=0,K0,py=0,pz=0,j=0;ll dC=0;};Y2 Zj ux Yz{Z a<0||b<0?0u:qd[a][b]Q3 z4(Yb,Q1 J Yy=X1;S pa=Xp(a-1),x1=V[a],xb=V[b-1],y1=V[b],yc=Hv],nc=Xp(c+1);Zj o1=ux(pa,x1),o2=ux(xb,y1),o3=ux(yc,nc),n1=ux(pa,y1),n2=ux(yc,x1),n3=ux(xb,nc);W0)+(n2&qP)+(n3&qP))-Hi&qP)Jf Qr);ll OA=Wt,PA=Wu,OB=Yi[c+1]W2[b],PB=Yo[c+1]Qa[b];V6=OB*PA-OA*PB;}Vz qk(J5=c-b+1;if(d3<=d4){Ua<b Vl R y:xx[Xm]J q=Yp[y]X q>=b&&q<=c)A}}Ys{Yk=b;k<=c Vl R x:kh[Xm]J q=Yp[x]X q>=a&&q<b)A}}Yc}Vz vk(J5=c-b+1;Ua<b Vl Jl+d4>hi[Xm])A Yk=b;k<=c Vl Jl-d3<lo[Xm])A Z qk(Xv Q3 uy(Ya J*p=V.Ve+B,x=Vv-B,y=Ul-Vv,t Q X x<y){Zz t,p,Y1*x)Qb(p,p+x,Y1*y);Zz p+y,t,Y1*x)Wb{Zz t,p+x,Y1*y)Qb(p+y,p,Y1*x);Zz p,t,Y1*y);}Hd Q3 wj(Yb,Q1 Qn;S Wm],a=Xp(p1-1),b=V[p1+1],c=V[p2-1],d=Xp(p2+1);Zj o1=ux(a,x),o2=ux(x,b),o3=ux(c,y),o4=ux(y,d),n1=ux(a,y),n2=ux(y,b),n3=ux(c,x),n4=ux(x,d);W0)+(n2&qP)+(n3&qP)+(n4&qP))-Hi&qP)+(o4&qP)Jf Xi+(n4 Qr+(o4 Xi);ll OM=Yi[p2]W2[p1+1],PM=Yo[p2]Qa[p1+1];V6=(qR[y]-qR[x])*PM+qR[y]*x8[x]+OM*x8[x]-qR[x]*x8[y]-OM*x8[y];}Vz xz(Z9 Qn,Wm]E z:xx[x]J q=Yp[z]X q>p1&&q<=p2)A}R z:kh[y]J q=Yp[z]X q>=p1&&q<p2)A}Yc}Vz v1(Z9 Qn,Wm]X hi[x]<p2||lo[y]>p1)A Z xz(Xv Q3 wk(Ya){Uh(V[B],V[X1]);Hd;}Y2 S p7(RNG&zg P N<=1)Z 1;Zn r=Vu;Zj r4=Qd(r V3,r5=Qd r;S lim=(r5<3435973837u)?L Ue,12):(Ue)W1 1+Ja)r4*Qd lim)V3;}Q6<Yq>>q8;Zf Yq>v2,jg;Xe v3 Q,vj Q,qo Kc,jh,uz,kr;Xk q4;Xe bk Kc,ga;Zf ll d5 Kc;Xk d6 Q,w3 Q;Xf u0(){W9{S l=0,n=0;ll a Q;Wx)if(u!=v P wx(Qj||U5<=Qi)++l;X2!wx(v,u)&&Wc<Wh)a K8=qR[v]*x8[u]-qR[u]*x8[v];}sort(a,a+n);ll*p=d5[u];p[l]=0;Wi<n;++k)p[l+Va=p[l+k]+a[k]U x=d6[u]=I l,Qi),y=w3[u]=L l+n,Wh);ll z7=*min_element(p+x,p+y+1)E k=x;k<=y Vl Us-=z7;}W9 Wx J l=I d6[u],d6[v]-1),r=L w3[u],w3[v]-1)X l>r){bk[X5=1e5;M}O f=Xb k){Z d5[u][k]+d5[v][Va;};Vk l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Ys r=m;}bk[X5=qw*f(l);}}Xf jm(Y t){jh=.72;uz=.55;kr=.48;q4=4;R u=0;u<N;++u)R Vc++v)qo[X5=p4(Qj?sv(Qj*t-Ho*rv(Qj-ga*bk[X5:-1e9;H4<q4;He,V5=qm;R Z0++j Wq q=z8%2?qo[j]Lg[j]X q>qm)V5=qm,qm=q;X2 q>V5)V5=q T qm<-10)qm=0;if(V5<-10)V5=qm;Y&x=z8%2?vj[i]:v3[i];x=.55*x+.45*(uz*V5+(1-uz)*qm);}}}Xf jt(Yb){H4<2;He;R Z0++j P Yp[z8%2?i:j]==1+Yp[z8%2?j:i]Uk q=z8%2?qo[j]Lg[j];qm=I q,qm)T qm<-10 Uk&x=z8%2?vj[i]:v3[i];x=(x+qm)*.5;}}}Xf z5(){q8.Xt N,{}Vs++a Kj&jd=q8[a]E b=0;b<N;++b)if(p4(K7)jd.Z3 b)U ql=L 24,S(jd Y9));partial_sort(jd.Zy,jd.Zy+ql,jd.Qe,Xb x,S y){Z qo[a][x]-jh*vj[x]>qo[a][y]-jh*vj[y];});jd.Xd(ql);}v2.Xt(Zm)N*24,0);jg.Xt N,0 Vs++a){jg[a]=(S)q8[a]Y9;Hp(q8[a].Zy,q8[a].Qe,v2.Zy+Qw)a*24);}}Zu p8{S qr Q[16];D Wv gb Q[16][16],x9 Q[16];Zx vn(){Xa)Jq<ql;j Jz n=0;Wi<ql Vl if(qr[i][k]>=0&&qr[i][k]!=qr[Vp)gb[Vp K8=k;x9[Vp=n;}}S p9(S i,S j
,D ua J n=x9[Vp;Z n?gb[Vp[(ua*n)>>8]:j Qc ql=0,qj=Ww kd[16]{};Zx d7(Yb,Y ks P ql==16 J bl=0,d8=-1,w4=Jm r6[16]{}Ub<Ue;++k Kj jd=qr[Xm]Kv<16;j++)r6[j]+=jd[j]==V[Va;}Z6<16;i++P r6[i]>d8)d8=r6[i],bl=i;if(kd[i]<kd[w4])w4=i;}qj=d8*10>=N*9?bl:w4;if(ks<kd[qj])Z;}kd[qj]=ks;U7)qr[Vg]][qj]=Xp(i+1);qj=(qj+1)&15;ql=L ql+1,16);vn();}};Zf p8 qg;Xk zd Q,zh Q;Xk ub Q,x0 Q,na;Xk gc,v4;Xe gf,yq;Xf j3(V7&zg P N<4)Z;Xe ev Q,w5 Q;Z6+1<N;++i J a=Vg],b=Vg+1];ev[i]=sv(K7 Vw(K7 U w6 Yr j=0;j<Xq;j++)w6+=qg.qr[a][j]==b;ub[a]=w6;ev[i]+=gf*(Ui+40*X4)*w6/16.;w5[i]=ev[i];}na=0;ub[V.back()]Yr Zp if(ub[j]<gc)x0[na++]=j;S gg=((Ue)*58)/100;X3(w5,w5+gg,w5+(Ue))C thr=w5[gg]U q3=0;U7 P i+1==N||ev[i]<thr||i-q3+1>=16||!Vn(16)){Yk=q3;k<=i;++k){zd[Xm]=i-Vi;zh[Xm]=k-q3+1;}q3=i+1;}}}Xk v5 Q,xg=0;Xe yr Q;Xf kt(Yb){Zf pair<Y,S>xe Q;S n=0;Yk=0;Vi<N;++k J a=Xm,b=V[Va C v=sv(K7 Vw(K7;xe K8={v-I v,yr[a])-kr*vj[b],a};}xg=I 1,L n,N/10));X3(xe,xe+xg-1,xe+n);Z6<xg;++i)v5[i]=xe[i].V5;}Wn ju(V7&zg,Q1,D qe=0){Zn r0=Vu;Zj b0=Qd(r0 V3,b1=Qd r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Ja)b1*Qd N)V3,y;{Yf xb=Yp[v5[((b1 Wa)*Qd xg)Wa]],msk=-(S)((xg!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yf px=V[x];H Zj cs=L qe?qe:24u,Qd jg[px]);Zn r1=Vu U v6=0;if(qe Hz&&(r1 V3<1073741824u J v=qg.qr[px][Vn(Xq)U8 y=X7;}X2!cs||Qd(r1 V3<687194767u)y=Ja)Qd r1*Qd N)V3;Ys{Zj k1=1u+Qd(((Zn)Qd r1*cs)V3 U ys=v2[Qw)px*24+Vn((S)k1)];y=Yp[ys&0xFFFF];v6=ys Wa T Jt)A Zn r2=Vu U r7=(qe||Qd(r2 V3<2576980378u)?L 6,N):N;S j4=1+Ja)Qd r2*Qd r7)V3 J0 lt=x<y;Yh sd=(r2&1ULL)!=0;if(v6&&((r2>>40)&3ULL))sd=(v6==2)X qe&&((r2>>42)&7ULL)<3ULL J r8=sd?zd[V[y]]:zh[px];j4=r8 Qc a1=sd?x+1:I 0,x-j4+1),b1p=sd?y:x+1,c1=sd?L Ue,y+j4-1):y-1;S b2=sd?L x,y+j4):I y+1,x-j4+1);V2=0;B=lt?a1:y;Vv=lt?b1p:b2;X1=lt?c1:x;z4(Xv;Yc}if(N>=3&&b1<1073741824u J p1=Vn(N),d=1+p7(zg),p2=p1+d;if(p2>=N)A V2=1;B=p1;X1=p2;Vv=-1;wj(Xv;Yc}Zj rl=Qd(Vu V3 U jf=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jf=4+Vn(5)U d=p7(zg),i=Vn(N)J0 fw=(Vu&1ULL)!=0;V2=0;B=fw?i:i-d;Vv=fw?i+jf:i;X1=fw?i+jf+d-1:i+jf-1;if(B<0||Vv<=B||X1<Vv||X1>=N)A z4(Xv;Yc}Vz r9(V7&zg,Q1,S j8,S uc){Zn r=Vu U x=Vn(N),y X(r&7)<2&&xg)x=Yp[v5[Vn(xg)]]U u=V[x]X(r&24)&&K9)y=Yp[v2[24*u+Vn(1+Vn(L 12,K9)))]Xs];X2(r&Kf Hz J v=X6[Vn(Xq)U8 y=X7 Wb y=Vn(N)X Jt)Wo a=L x+1,y),c=I x+1,y)U p=1+Vn(j8),q=1+Vn(j8)X(r&192)Jy)p=zd[V[y]],q=zh[u]X((r>>12)&15)<(D)uc)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wb b=a+p,d=c+q;if(a<0||b>=c||d>N)K1=d-1;m.j=c;O bn=Vq J x=Xp(i-1),y=Xp(j-1),v=Xp(i),w=Xp(j)Lh(y,w),t=sr(x,w),z=Li);};bn(a,c);bn(b,d);V6=(Yi[d]W2[b])*(Yo[c]Qa[a])-(Yo[d]Qa[b])*(Yi[c]W2[a]);Yc}Vz ud(Z9 Qp;Ua<b Vl R v:xx[Xm])if(X7>=b&&X7<d)A Yk=c;k<d Vl R v:kh[Xm])if(X7>=b&&X7<c)A Yc}Vz w7(Z9 Qp;Ua<b Vl Jl+d-b>hi[Xm])A Yk=c;k<d Vl Jl+a-c<lo[Xm])Wo xu=d-c-(b-a)X xu)Yk=b;k<c Vl Jl+xu<lo[Xm]||k+xu>hi[Xm])A Z ud(Xv;}Xf wl(Ya Qp;S ue Q;O p=V.Ve;Hp(p+a,p+b,ue);Hp(p+c,p+d,Kx)Qb(p+a+(d-c),p+b,(c-b)*Y1);Hp(ue,Kx,p+d-(b-a));Hp(Kx,Kx+(d-c),p+a);s.zf(a,d-1);}Vz xl(Z9){Z V2==2?w7(Xv:V2==0?vk(Xv:v1(Xv Q3 xh(Ya P V2==2)wl(Xv;X2 V2==0)uy(Xv;Ys wk(Xv;Uq);}J9 xm(Z9,S w8,Y qf=Ug P w8==0)Z-Q7)V6*qw;Xy v=wi(s.G,X4,Q7)m.py*0.001)-qf*Q7)V6*qw-Q7)Q2*2e-6;Z(Uu+V6>qQ&&V6>0)?Yl:v;}Xe ku(V7&zg,S w8 Wq fn=Jm d9 Yr it=0;it<4000&&d9<600;it++){Jd,m,w8)X d<0&&isfinite(d)){fn+=-d;d9++;}}Z d9?(fn/d9)/0.9:1e-6;}Zf qc xn;Xe kv=Yl;Xf qu(Yb P Uu>qQ)Z;Y
f=s.qE(Jx f>kv){kv=f;xn=s;}}Xf uf(Z4,RNG&zg,Y qy){qc kw=s;Y T0=ku(s,zg,0),qO=T0,zo=Ug/qO,q3=Ym Zg long it=0;Uu>qQ;it++P(it&255)Jy Wq t=Ym Je/I 1e-9,qy-q3);qO=T0*pow(1e-4,qz);zo=Ug/qO;}Jd,m,0)X d<0&&zg.uni()>=ut(d*zo))J4 X Uu<kw.zb)kw=s;}s=std::move(kw);}Zu qb{Kg qp=1000000;Yh zw=Zo S q0=0,q2 Q={},qN[Ke,zl Q;Yn)X0 w9[528]{},mc[528]{},qo[528]{},nb[32],nd[32];Zx ne(W3 e){R g=a>>4;g<=(e-1)>>4;g++)nb[g]=nf(*Uy(w9+16*g)),nd[g]=nf(*Uy(mc+16*g))Wf ng(Yb){Wi<N;++k J&w=zl[Xm];w=Xw w+(qN[k]?2:-1),4,20);}jc(s)Ub<N;++k)q2[Va=q2[k]+qN[k];q0=q2[N];}Xk qv(S v,Jj){Z I{0,Wc-k,k-U5})Wf ke(Yb,Jj J v=Xm;w9[k]=Wc-k;mc[k]=k-U5;qo[k]=zl[v];qN[k]=qo[k]*qv(v,k)Wf jc(Yb){Wi<N;++k)ke(s,k)E k=N;k<528 Vl w9[k]=mc[k]=-9999;R g=0;g<32;g++)nb[g]=nd[g]=-9999;ne(0,N)Qc zi(H Q1)Q8 q0?q2[Ul]-q2[B]:0 Qc fo(W3 e,S sh)H{S z=0;Ua<e Vl{Yf d=I{0,w9[k]-sh,mc[k]+sh}Jx d>8)Z qp;z+=d*qo[k];}Z z Qc v7(W3 b,S e)H{Zf H VH id=Qt,7,8,9,10,11,12,13,14,15};D wm[2][2]={}E r=Hf=r?a-b:e-b,z9=r?b:a,to=r?e:b,g0=z9>>4,g1=(to-1)>>4,i0=(z9+15)>>4,i1=to>>4;R h=g0>>4;h<=g1>>4;h++){VH x=(Uy nb)[h]-sh,y=(Uy nd)[h]+sh;x=x>y?x:y;H VH q=id+X8(h*16)X!ni((x>8)&(q>=i0)&(q<i1)))Z qp;wm[r][h]=hc((x>0)&(q>=g0)&(q<=g1));}Xc!(wm[0][0]|wm[0][1]|wm[1][0]|wm[1][1]))Z 0;VH fn{},bad{}E r=Hf=r?a-b:e-b,z9=r?b:a,to=r?e:b;R h=0;h<2;h++)for(D f=wm[r][h];f;f&=f-1,H8 g=h*16+(Vh(f)>>1);H VH k=id+X8(g*16);VH u=(Uy w9)[g]-sh,v=(Uy mc)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=z9)&(k<to)?u:(VH){};bad|=u>8;fn+=u*(Uy qo)[g];}Xc!ni(bad))Z qp;VI t=((VI)fn<<16 Wa)+((VI)fn Wa)W1 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}V4<class nj>S xs(Z9,S kx,nj)H{if(zw)Z 0;H Yd=X1,j=m.j,d=c+1;S z;if(V2==2){z=0;Yf t[3][3]={{a,b,d-b},{j,d,a-j},{b,j,d-j-b+a}}Zg O&q:t){Yf x=fo(q[0],q[1],q[2]Jx x==qp)Z x;z+=x;}Z z-kx T V2 J Vb[c],u=qv(x,c),v=qv(y,a)X I Qj>8)Z qp;Z qo[a]*u+qo[c]*v-qN[a]-qN[c]T mc[a]+c-b+1>8||w9[b]+b-a>8)Z qp;z=v7(a,b,d)W1 z==qp?z:z-kx Wf jo(Z9,S q7 P zw)Z;Yf bo=q0;q0+=q7;Yf a=B,c=X1;if(V2==1){ke(s,a);ke(s,c)Wb Ua<=c;++k)ke(s,k);ne(a,c+1)X q0){Yk=bo?a:0;k<=(bo?c:Ue);++k)q2[Va=q2[k]+qN[k]X bo&&q7)Yk=c+2;k<=N Vl q2[k]+=q7;}}};Xe gh;Zf Xy ug=0.253,gi=1.29,u1=1.16;Zf Xy hd=2.4;Xf md(Yb,Kb J i=Ws,ql=Ww r=1./(W7)C xe[24],zk=0.002+100.0*X4;S*jd=v2.Ve+24*u;R v:q8[u]J j=X7,p=Xp(j-1)C uw=sv(Qj Vw(Qj,he=sv(p,v)Vw(p,v)U dv=V8(v,i+(i<j)),du=V8(u,j-(i<j));ll rg,rh;if(i<j){ll om=Yi[j]W2[i+1],pm=Yo[j]Qa[i+1];rg=qR[v]*pm-x8[v]*om;rh=om*x8[u]-pm*qR[u]Wb{ll om1=Yi[i+1]W2[j+1],pm1=Yo[i+1]Qa[j+1],om2=Yi[i]W2[j],pm2=Yo[i]Qa[j];rg=om1*x8[v]-pm1*qR[v];rh=qR[u]*pm2-x8[u]*om2 Jk gj=zk*L 0.5,0.06*dv)+Xw 0.65*Y(rg)H9)C gk=zk*L 0.5,0.06*du)+Xw 0.65*Y(rh)H9)U ys=((gj<=gk?2:1)<<16)|v;Y yt=p<0?0:he-v3[p]C zn=uw-gh*bk[X5-kr*yt-(1-kr)*vj[v]*jh-L gj,gk)-zk*(0.25*abs(i-j)/N)X p>=0)zn-=yq*zk*(ub[p]/16.0)X v==q8[u].front())zn+=.35*zk;Y z=uw*r,reg=z-(vj[v]+v3[u])*r,di=abs(i+1-j),hf=r*bk[X5 C pu=rh*(r*qw),pv=rg*(r*qw)C ky=Xw L pu+.1*du,pv+.1*dv),-1.,3.)C xw=.29*L 8.,.2*L du,dv))-.74*Jn.2*du)-.54*Jn.2*dv)C x4=1.9*z+3.02*reg-1.16*I 0.,reg)-1.18*yt*r-1.37*Jn hf);x4+=xw-.4*L 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q8[u].front());x4-=gi*(p>=0?ub[p]/16.:0.);x4-=u1*(.39*Xw pu,-1.,3.)+.25*Xw pv,-1.,3.)-.24*Xw L pu,pv),-1.,2.)+.71*ky+.51*Xw ky,0.,2.));zn=(1.-ug)*zn*(r*4.9)+ug*x4-hd*(i+1==j)U k=ql++;Vk k&&xe[k-1]<zn){xe[k]=xe[k-1];jd[k]=jd[k-1];--k;}xe[k]=zn;jd[k]=ys;}}Xe jv(Yb Wq fn=0.0;R Vc++v)fn+=abs(Y(qR[v])*Yo[N]-Y(x8[v])*Yi
[N])*qw;Z Xw 0.003*N/(fn+0.1),0.45,4.0);}Xk kz Q[32],me[25][32];Xf mf(Kb,D sh J cs=L sh,(D)K9);Z6<32;++i J h=me[cs][i];kz[u][i]=cs?v2[u*24+h]:u;}}Xf mg(D sh){Z6<=N;Xx qd[i][N]=qd[N][i]=0;Yk=1;k<=24;++k Wq gl=0,g=Jm j Yr i=1;i<=k;++i)g+=Ug/i;Z6<k;++i){gl+=g/k;g-=Ug/(i+1);Vk j<32&&(j+.5)<32*gl)me[k][j++]=i;}}R u=0;u<N;++u){mf(u,sh)E Vc++v)Ki=(Jg);}}Xk mh=2,hg=6,mi=3;Vz gm(V7&zg,Q1){Zn r=Vu U u=U4 Zn(Zj(r))*N)V3 X S(r>>K2(r Wa Xs)*na)Wa];X2(r&3)Jy&&xg)u=v5[((r Wa Xs)*xg)Wa]U id=0,x=Ws,e=kz[u][(r>>35)&31]U v=e Xs;if(U4 r>>47)&7)<mh Hz){id=((r>>56)*Xq)>>8;v=X6[id]X v<0||Xp(x+1)==v){id=qg.p9(u,id,(r>>4)&255);v=X6[id U8}e=v Qc y=X7 X Jt)A Yh xo=x<y;Yh za=((e Wa)&&((r>>40)&3))?Yh(e U3:Yh(r>>42&1)U j4=1+U4(r>>50 Xs)*hg)>>14)X U4 r>>43)&7)<mi)j4=za?zd[v]:zh[u];{if(za?(x+S(xo)<Wc-8||x+S(xo)>U5+8):(y-S(xo)<Qi-8||y-S(xo)>Wh+8))A Xc!(e Wa)&&mh>S(r>>47&7)Hz J bp=id;j4=1;if(za){Vk y+j4<N&&qg.qr[V[y+j4-1]][bp]==V[y+j4])++j4 Wb{Vk x>=j4&&qg.qr[V[x-j4]][bp]==V[x+1-j4])++j4;}}S z=za?y+j4:x+1-j4;S a=B=xo?L x+1,I 0,z)):y;S b=Vv=xo?(za?y:x+1):L x,I y+1,z))U c=xo?I y,L N,z)):x+1;X1=c-1;S i=a?V[a-Ko,j=V[b-1],k=Hv-1],qS=V[a],qN=V[b],qM=c==N?N:Hv];Zj g=qd[i][qN]+qd[j][qM]+qd[k][qS],h=Vj[i]+Vj[j]+Vj[k];m.py=S(g&Yu-S(h&Yu;Q2=S(g Xi-S(h Xi;V6=(Yi[c]W2[b])*(Wu)-(Yo[c]Qa[b])*(Wt);Yc}Xk kf Q[6],xc Q,fo;Xe gn,ja;Zf X0 ji Kc;Y2 S k2(Yb,W3 c U1=V[a-1],v=Hv-1],Vb[c]W1 ji[u][y]+ji[v][x]-ji[u][x]-ji[v][y];}Xf uh(Yb,Kb J a=Ws+1,n=0,k[6]X a<N)R z=0;z<K9;z Jz b=Yp[v2[24*u+z]Xs]U d=abs(b-a)X!b||d<2 Wg v=V[b-1],Vb[b]U qS=V8(x,b)+V8(y,a)U qQ=V8(u,b-1)+V8(v,a-1)U g=k2(s,K7-S(gn*28000*Q7(d)/N+.16*L 9,L qS,qQ)))Jx n>=6&&g<=k[5]Wg t=L n,5);Vk t&&k[t-1]<g)k[t]=k[t-1],kf[u][t]=kf[u][t-1],--t;k[t]=g;kf[u][t]=y;n=L 6,n+1);}xc[u]=n;}Vz gp(V7&r,Q1,S j8,S uc U1=Xg(N),x=Ws+1 X!xc[u]||x>=N)Wo y=Yp[kf[u][Xg(1+Xg(xc[u]))]]X x>y)Uh(x,y)X!x||x+1>=y)Wo K0,d=Ww qm=-1e99;Jq<fo;j++){Zn w=Kk U i=1+U4(w V3*j8)V3 U k=(w&15)<(D)uc?i:1+U4(w>>8 Xs)*j8)Wa)U qS=x-(w&16?i:0),qM=y-(w&16?k:0),qQ=qS+i,qN=qM+k X!qS||qS<0||qQ>=qM||qN>=N Wg f=w&16?k2(s,qS,qM):k2(s,qQ,qN);ll zb=(Yi[qN]W2[qQ])*(Yo[qM]Qa[qS])-(Yo[qN]Qa[qQ])*(Yi[qM]W2[qS])C q=f-zb*ja;if(q>qm)qm=q,a=qS,b=qQ,c=qM,d=qN,V6=zb T!a)K1=d-1;m.j=c;O je=Vq J x=Ha,y=V[j-1],v=Vg],w=V[j]Lh(y,w),t=sr(x,w),z=Li);};je(a,c);je(b,d);Yc}Xe k3[4096];Xk mj,ml;Vz fan(V7&r,Q1,Xu gq,Y&zp){Zn a=Kk,b=Kk U u=U4 Zn(Zj(a))*N)V3 X S(a>>K2(a Wa Xs)*na)Wa];X2!(a&3)&&xg)u=v5[((a Wa Xs)*xg)Wa]U i=Ws+1,e=kz[u][a>>35&31],v=e Xs;if(S(a>>46&7)<mh Hz){v=X6[(a>>56)*Xq>>8 U8 e=v Qc j=X7 X i==j||i-1==j)A Yh za=e Wa&&(a>>40&3)?Yh(e U3:Yh(a>>42&1)X za?V8(v,i-(i>j))>8:V8(u,j-(i<=j))>8)Wo x=i==N?N:Vg],y=!j?N:V[j-1];ll q=Yi[j]W2[i],p=Yo[j]Qa[i]C qJ=qw*qf*p,qI=qw*qf*q;S j4=S(a>>43&7)<mi?(za?zd[v]:zh[u]):1+U4(a>>50)*ml)>>14)U mn=i<j?(za?j+1:0):j+1,mx=i<j?(za?N:i-1):i-1;if(mn>mx)Wo k=za?L mx,j+j4):I mn,i-j4);Zj l=Ki,h=Vj[u]+Vj[y];Xy zk=X4*Ui;Y th=1/zo,qm=Jm mm=-1;Hs=0;t<mj;t Jz w=k+(za?t:-t)X w>mx||w<mn)w=za?mn+t-1:mx-t+1;if(w<mn||w>mx)Yw S o=w?V[w-Ko,d=w<N?V[w]:N;Zj ge=l+qd[y][d]+qd[o][x],kx=h+Vj[o]U dg=S(ge&Yu-S(kx&Yu,dr=S(ge Xi-S(kx Xi C xa=k3[b&4095]*th;Y z=gq+dg*zk-dr*2e-6-(Yi[w]W2 W4*qJ+(Yo[w]Qa W4*qI+xa;if(z>qm){qm=z;zp=xa;mm=w;m.py=dg;Q2=dr;Yw}b>>=12 T mm<0)A k=mm;B=L{i,j,k});X1=I{i,j,k})-1;Vv=i+j+k-B-X1-1;V6=(Yi[k]W2 W4*p-(Yo[k]Qa W4*q;Yc}Xk ui,v8;Wn hh(Ya,qb&w,Y xa,Ku,RNG&r J Yy=Ul;Yh zu=b-a<c-b;if(L b-a,c-b)>4||c-a
<3)A Zn wn[8]={}Hq&jd=zu?kb:kj;O je=Xb v Kj*p=&jd[ki*v]E z=0;z<ki;z++)wn[z]|=p[z];}U l=zu?b:a,h=zu?c:b;Yk=zu?a:b;k<(zu?b:c)Vl je(Xm)U p Q,t Q,n=0,f=0;Yh mo=v8&&Xg(16)<v8;S j5=-1;R d=0;d<h-l;d Jz k=zu?l+d:h-d-1,x=Xm;Yh mp=wn[x>>6]>>(x&63)&1 X!mp&&mo&&k==j5){mp=Hr je(x)T mp P n>=ui)A t K8=x;if(mo&&((zu?zd[x]:zh[x])>1))j5=k+(zu?1:-1)Wb p[a+f++]=x T!n||!f)A if(zu){Hp(V.Zy+a,V.Zy+b,p+a+f);Hp(t,t+n,p+c-n)Wb{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hp(V.Zy+b,V.Zy+c,p+a+n)Qc dg=0,de=0,xs=-J2,u=Xp(a-1),v=u;ll po=Yi[a],dc Yr i=a;i<=c;i Jz x=i==c?Xp(c):p[i],y=Xp(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xo-S(k&Xo;de+=S(j U3-S(k U3;u=x;v=y;if(i==c)Yw S d=V8(x,i)X d>8)A xs+=d*w.zl[x];dc+=(po-Yi[Yp[x]])*x8[x];po+=qR[x]T Uu+dc>qQ||dg*Uf-de*2e-6-qf*dc*qw+xa<=qa*xs)A Hp(p+a,p+c,V.Zy+a);s.zf(a,c-1);Uu+=dc;s.Gi+=dg;s.Ei+=de;s.kq();w.jo(s,m,xs);Yc}Xe yu[65536],bq,vo;Xk gs,br;Wn mr(V7&r,Q1,Xu qa,Y&zp J a=(xg&&Xg(4)Jy)?(Yp[Qx]+1)%N:Xg(N)U jf=L N-a,Xg(16)<br?zd[V[a]]:1+Xg(gs))U b=a+jf,Vb[b-1],fe=0,ff=N-jf;R i=a;i<b;i++U1=Vg];fe=I fe,Qi-i+a);ff=L ff,Wh-i+a)E v:kh[u])if(X7<a)fe=I fe,X7+1)E U6)if(X7>=b)ff=L ff,X7-jf)T fe>ff)Wo l=Xp(a-1),h=Xp(b)Hq zn=Vq){Zj z=ux(Hb W1 S(z&Yu*X4*Ui-S(z Xi*2.e-6;}C jh=qf*qw*(Wu),bt=qf*qw*(Wt)C c0=zn(l,x)+zn(y,h)-zn(l,h)-jh*Yi[a]+bt*Yo[a];D hj=Kk Xs;Y qO=bq/zo,ss=Jm q5=-1;Y qm=c0+qO*vo*yu[Kk Xs]-L 2.e-3,qa*8)E k=fe;k<=ff+jf;k++P(k>=a&&k<=b)||(k<a?k:k-jf)<fe||(k<a?k:k-jf)>ff Wg i=Xp(k-1),j=Xp(k)C z=zn(i,x)+zn(y,j)-zn(Hb-jh*Yi[k]+bt*Yo[k]C nx=yu[(hj+k)Xs]*qO;if(z+nx>qm)qm=z+nx,q5=k,ss=nx T q5<0)A B=L a,q5);X1=I b,q5)-1;Vv=q5<a?a:b;z4(Xv;zp=I 0.,ss);Yc}Xk nk,u2 Q[12],nr Q;Xf zs(){Wx J n=Ww p6[12]Ka{if(qo[X5<-1e6 Uk x=qo[X5-jh*v3[u]U t=L 11,n)X n==12&&x<=p6[11])M Vk t&&x>p6[t-1])p6[t]=p6[t-1],u2[v][t]=u2[v][t-1],t--;p6[t]=x;u2[v][t]=u;n=L 12,n+1);}nr[v]=n;}}Xk k4;Xe jp,zm,k5;Xe yv,ms,mt,xd;Zf array<ll,3>mv[24];Xk q9;Xk nm,k6;Xe yw;Zf Vm fp Kc;Xk bu,mw;V4<class qO,class qC>AL Y2 Zx swing(qO*qS,S x,S y,S W8,S V5){qO t[528];Yf n=x+y,W=32/sizeof(qO)Hq zp=[](qO*to,H qO*z9,S n,qO je)AL{S i=0;qC v Zg;i+W<=n;i+=W){Zz&v,z9+i,Kf;v+=je;Zz to+i,&v,32)T i<n P n>=W){Zz&v,z9+n-W,Kf;v+=je;Zz to+n-W,&v,32)Wb for(;i<n;Xx to[i]=z9[i]+je;}};zp(t,qS,n,0);zp(qS,t+x,y,W8);zp(qS+y,t,x,V5)Q3 uj(H6 Q1,S q7 P w.zw){xh(Xv;Z;}Yf a=B,x=Vv-a,y=Ul-Vv,n=x+y,e=a+n,q=L x,y)U*p=V.Ve X q<=4){Zf Wp id=Qt,7};Zf H VS is=Qt,7}J0 up=x<=y;Yf l=n-q,z9=up?q:-q,W8=up?0:q,c3=a+(up?l:0),hl=up?a:Vv;Yf dO=up?S(Yi[a]W2[Vv]):S(Yi[e]W2[Vv]),dP=up?S(Yo[a]Qa[Vv]):S(Yo[e]Qa[Vv])U wo[4]Ub<q Vl wo[k]=p[hl+k]U*H TO=(S*)Yi+1,*H TP=(S*)Yo+1;O xu=Xb o)AL{Yf k=a+W8+o;Wp in=id<l-o;H VS is2=is<X8(l-o)Hq nn=Xb*qS,S je)AL{VI v,w;Zz&v,qS+k+z9,Kf;Zz&w,qS+k,Kf;v=in?v+je:w;Zz qS+k,&v,Kf;}Hq no=[&](X0*qS,S je)AL{VS v,w;Zz&v,qS+k+z9,16);Zz&w,qS+k,16);v=is2?v+X8(je):w;Zz qS+k,&v,16)W1 v;};nn(p,0);nn(TO,dO);nn(TP,dP);no(w.w9,z9);no(w.mc,-z9);no(w.qo,0);}X up)R o=0;o<l;o+=8)xu(o);Ys R o=(l-1)&~7;o>=0;o-=8)xu(o)U uo=TO[c3-1],up2=TP[c3-1]Ub<q Vl{Yf v=wo[k],z=c3+k;H O&f=yl[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.w9[z]=f.e-z;w.mc[z]=z-f.l;w.qo[z]=w.zl[v];}Ua<e Vl Yp[Us]=k Wb{S*z=p+a,t Q X x<y){Zz t,z,Y1*x)Qb(z,z+x,Y1*y);Zz z+y,t,Y1*x)Wb{Zz t,z+x,Y1*y)Qb(z+y,z,Y1*x);Zz z,t,Y1*y);}ll o=Yi[a],r=Yo[a]E k=a;k<e;k Jz v=Us;O&z=yl[v];X7=k;Yi[Va=o+=z.o;Yo[Va=r+=z.p;w.w9[k]=z.e-k;w.mc[k]=k-z.l;w.qo[k]=w.zl[v];}}w.ne(a,e
)U bo=Hw;Hw+=q7;if(bo||Hw J q3=bo?Jo[a]:0;Ua<e;k+=8){VS u,v,c;Zz&u,w.w9+k,16);Zz&v,w.mc+k,16);Zz&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yt(u,VI);Zz w.qN+k,&d,Kf;}Ua<e Vl Jo[Va=q3+=w.qN[k]X Hw P!bo)fill(Jo+1,Jo+a+1,0)X!bo)fill(Jo+e+1,Jo+N+1,q3);X2 q7)Yk=e+1;k<=N Vl Jo[k]+=q7;}Xc B)s.uw(B-1);s.uw(B+y-1);s.uw(X1);Uq);}Zu vp{S u3 Q[16],qj=0;Yh x0=Zo Zx x5(){W9 Y0(u3[u],16,-1)Ka Hs=0;t<Xq;t Jz v=X6[t]X v>=0)u3[v][t]=u;}}Zu np{S i,j,k;}U gt(Yb,S g,np*hn,S ri P!x0||Xq<4)Z 0;Yf u=V[g-1],v=V[g]U m=0,l=0,r=0,kx[4],kc[4],t=qj;O nq=Vq,Jj P i<j?(k<i||k>j):(k>j&&k<i))hn[m++]={i,j,k};}X++qj>=Xq)qj=0;O je=Vq,S t J a=Ha,b=V[j]U h=i-1,k=j+1;h=I 0,i-zh[a]),k=L N,j+zd[b]);nq(i,j,k);nq(i,j,h);};constexpr S wp=2;R z=0;z<Xq;z++){t=(t+1==Xq?0:t+1)U a=u3[v][t],b=X6[t]X a==u||b==v Wg i=a==-1?-1:Yp[a]+1,j=b==-1?-1:Yp[b]X i==-1&&j==-1)M Yh p=l<wp&&a!=-1&&i!=g+1,q=r<wp&&b!=-1&&j+1!=g;R x=0;x<l;x++)if(kx[x]==a)p=Zo R x=0;x<r;x++)if(kc[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nq(g,j,i)X p){kx[l++]=a;je(i,g,t)T q){kc[r++]=b;je(g,j,t)T l>=wp&&r>=wp)Yw}Z m;}}zy;Zu Tide{S at=2048;Vm gu[32768]U x5(ll c,ll g,ll e)H{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Yh my(Z9,Y wq)Q8 Vm(at-gu[x5(Uu+V6,s.Gi+m.py,s.Ei+Q2)])<=32 Wf x6(Yb){gu[x5(Uu,s.Gi,s.Ei)]=++at;}}v9;Xk vq[24][3],bv[24][3];Zu ho{Y zj=0,u4=0,j9,j6,jw,z7=0,rr[Ht,bb[Ht;F rf[Ht,bf[Ht;Zx jc(){zj=0 Wf jo(Yb,Y qz){j9=Uf;j6=W7 C x7 Q;Xz(v3,N,rr);Xz(vj,N,bb);rr[N]=bb[N]=-1e9;Wi<Ue;k++U1=Xm,v=V[Va;D e=Vj[u];x7[k]=v3[u]+vj[v]-(e&Yu*j9+(e Vd Qc x=Ue-I 1,N/Kf;X3(x7,x7+x,x7+Ue)C h=x7[x]+.035*j6 X!z7)z7=h;Ys z7+=.22*(h-z7);u4=I.03*j6,z7);zj=.855;zj*=Xw.958-qz,0.,.16)*6.25;jw=.70*j6;R u=0;u<=N;u++)rf[u]=F(rr[u]-u4),bf[u]=F(bb[u]);}Z2 F c4(Kb,S v,Zj e)H{Y z=rr[u]+bb[v]-(e&Yu*j9+(e Vd;Z F(zj*Xw z-u4,0.,jw));}Z2 Y yx(S x,S y,S z,S qS,S qQ,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q8 c4(x,qQ,e)+c4(y,qM,f)+c4(z,qS,g)-c4(x,qS,h)-c4(y,qQ,i)-c4(z,qM,j);}Z2 Y je(Z9)H{if(!zj||V2)Z 0.;Yd=X1;S x=a?V[a-Ko,y=V[b-1],z=Hv],qS=V[a],qQ=V[b],qM=c+1<N?Hv+Ko;Z yx(x,y,z,qS,qQ,qM,qd[x][qQ],qd[y][qM],qd[z][qS],Vj[x],Vj[y],Vj[z]);}}z6;Xf uk(Z4){Xy es=29000/(X4*100+Ho);yp=1/es;Y7 sf=Uf*es,rf=2e-6*es,st=z6.zj,li=z6.jw*es;Xa){Y7 a=st?z6.rf[i]*es:0;F b Xh U2 b[j]=st?a+z6.bf[j]*F(es):0;H Zj*q=qd[i]U*o=fm[i];Y7 rs=v3[i]*es;Kh{F v=S(q[j]&Yu*sf-S(q[j]Xi*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;F k=L 32000.f,I 0.f,rs+F(vj[j])*F(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xs)|S(k)<<16;}o[N]=0;}Y0(fm[N],512,0);s.Wd;}Zu bw{Zu Way{D X8 a,b;Hu hp{Way fg[2];};hp gv Kc;Zu yy{X8 i,j,x,y;};yy x6(Z9,S g J l=B,c=Vv,h=Ul;S zi=g==l?h:g==c?l:c,gw=g==l?c:g==c?h:l;S a=V[g-1],b=V[g],x=Xp(zi-1),y=Xp(gw)W1{(X8)a,(X8)b,(X8)x,(X8)y}Wf yz(yy u P z2)Uh(u.i,u.j),Uh(u.x,u.y)Hq&h=gv[u.i][u.j]U n=2;Jj=0;Vk k<n-1&&(h.fg[k].a!=u.x+2||h.fg[k].b!=u.y+2))k++Zg;k;k--)h.fg[k]=h.fg[k-1];h.fg[0]={(D X8)(u.x+2),(D X8)(u.y+2)}Qc fs(Yb,S g,vp::np*ri,S tc J a=V[g-1],b=V[g]Hq&h=z2?gv[b][a]:gv[a][b]U n=2;R v=0;v<n;v++Kj q=h.fg[v]X!q.a)Yw S x=q.a-2,y=q.b-2;if(z2)Uh(x,y)U i=x<0?0:Yp[x]+1,j=y<0?N:Yp[y]X i==g||j==g)M O je=Xb p,S q,Jj P p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;Jl==q||k==p)Z;ri[tc++]={p,q,k};}X j<N)je(g,j,i);X2 i>0)je(i,g,j);}Z tc;}}jj;Kg MSZ=65536;Zu Memo{Zu Cell{Vm xe,hq;F jx;}gx[MSZ];D hr(Z9){D x=V[B]*509+V
[Vv],y=V[X1]*509+V[Vv-1];D z=(Xp(B-1)+1)*509+Xp(Ul)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gy;Y5 F mz=1e-5f;Xk jq;Wn kg;Kg gz=5;Wn zz(H6 Q1,Y jx,Ku,S q4 P q4==q9)kg=false,jq=8;D x5=gy.hr(Xv;O&ft=gy.gx[x5/(65536/MSZ)Wa];H Vm g3=x5;F nu=jx;if(ft.xe==g3&&Vm(v9.at-ft.hq)<1024&&jx<=ft.jx+.024*xd)Wo kx=J2;mv[q4]={Uu,s.Gi,s.Ei}U v=H2,m,kx,0)X v==w.qp)A uj(s,w,m,v);jx-=v*qa;S nv[3]={B,B+Ul-Vv,Ul}U g=-1;Y g4=1e5;O y4=Xb k P k<=0||k>=N)Z;S x=V[k-1],y=Xm;Zj e=Vj[x]C z=(e&Yu*Uf-Ho*((e Xi*Ui)-v3[x]-vj[y]X z<g4)g=k,g4=z;}E t=0;t<3;t Jz k=nv[t];y4(k);vq[q4][t]=Xp(k-1);bv[q4][t]=Xp(k);}Yk=q4+1;k<=q9 Vl Jq<3;j Jz x=vq[k][j]X x>=0&&Xp(Yp[x]+1)==bv[k][j])y4(Yp[x]+1)T g>0 U1=V[g-1],v=V[g]U jw=L K9,mw)U n=L nk,nr[v])C qm=q4?-zm:0.,m0=Ww g5=q4?-zm-ms*xd:0.;Y fu=q4?mt*xd:0.;qt pd,pe;S g6=N,g7=N J0 nw=q4&&!kg;Y k7=0.;S m1=jw+n;S m2=m1?bu:0;__builtin_prefetch(z2?&jj.gv[v][u]:&jj.gv[X5);vp::np x9[64]U tc=zy.gt(s,g,x9,gz);tc=jj.fs(s,g,x9,tc);Yn)Xk ci[136],cj[136],ck[136]U ns=0;Yf*qJ=V.Ve,*qI=Yp.Ve;H rz*TO=Yi,*TP=Yo;Hs=tc;t--;Kj&o=x9[t]X o.i==o.j||o.i==o.j+1)M ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k T m2 J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]E z0=0;z0<m1;z0 Jz z=jw==n?(z0>>1)+((z0&1)?jw:0):z0,i=g,j=g;if(z<jw)j=qI[v2[u*24+z]Xs];Ys i=qI[u2[v][z-jw]]+1 J0 in=i>j;Yf a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U4 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Hs=0,z=0,j4=1;t<m2;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=I l0[z],k0[z]-j4);ck[ns+1]=L h1[z],k1[z]+j4);ns+=use[z]X++z==m1)z=0,++j4;}}Lj]=ck[t]=1,cj[t]=2;Y7 sf=yp,cf=qf*qw,pf=qa,rm=jx;Yf*lk=s.lw,*jn=fm[0];Y7 cw=q4?yv*sf:0,cc=fu;O ny=[](VI x)AL{Z Yt(x,VF);}Hq m3=[K3,q-(q>0?(VI){}+1:(VI){}))W1 q==0?(VI){}+N:x;}Hq u5=[K3,q+(q==N))W1 q==N?(VI){}+N:x;};Yn)Kd y5[136],g8[136];Zf D Wv z8[17];Y7 g4=F(g5)-mz;{S u6 Yr Lb=Lk),fv=qG<qK?qG:qK,c5=qG+qK-fv,qF=fv<K?fv:K,qN=c5>K?c5:K,qM=qG+qK+K-qF-qN;VI ok=(K!=fv)&(K!=c5)&~((qF==B)&(qN==Ul)&(qM==nv[1])Jx!w.zw)ok&=(fx(w.mc,qF)+qN-qM<=8)&(fx(w.w9,qM)+qM-qF<=8)Zg D f=y6(ok);f;H8 q=t+Vh(f);Yf x=ci[q],y=cj[q],z=ck[q];ci[u6]=x;cj[u6]=y;ck[u6++]=z;}}ns=u6;Lj]=ck[t]=1,cj[t]=2;}R Lb=Lk),fv=qG<qK?qG:qK,c5=qG+qK-fv,qF=fv<K?fv:K,qN=c5>K?c5:K,ok=K!=fv;Wp x1=m3(qG),y1=u5(qG),x2=m3(qK),y2=u5(qK),x3=m3(K),y3=u5(K);Wp f1=qx(jn,(x1<<9)+y2),f2=qx(jn,(x2<<9)+y3),f3=qx(jn,(x3<<9)+y1);Wp f=(f1<<16 Wa)+(f2<<16 Wa)+(f3<<16 Wa)-qx(lk,x1)-qx(lk,x2)-qx(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=ny(o Wa)*cw;*Yj(g8+t)=cr<cc?cr:(VF){}+cc;Wp po=qx(TO,qG),pp=qx(TP,qG);VF ht=rm+ny(f)*sf-(ny(qx(TO,K)-po)*ny(qx(TP,qK)-pp)-ny(qx(TP,K)-pp)*ny(qx(TO,qK)-po))*cf;if(Hw)ht+=pf*ny(qx(Jo,qN)-qx(Jo,qF));*Yj(y5+t)=ht;z8[t>>3]=y6(ok&(ht>g4));}Zu hu{F xe;S q,p;}u7[136]U nl=0;O m4=Xb q,qt&h)Lc[q],k=ck[q],a=L Hb,b=I Hb;h.a=L a,k);h.c=I b,k);h.b=a+b+k-h.a-h.c;h.c--;}Hq bx=Xb q,qt&h,Zj*e,Y&k8)Lc[q],k=ck[q],xi=i?qJ[i-Ko,yi=i<N?qJ[i]:N,xj=j?qJ[j-Ko,yj=qJ[j],xk=k?qJ[k-Ko,yk=k<N?qJ[k]:N;H ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zj qS=e[0]+e[1]+e[2],qA=Vj[xi]+Vj[xj]+Vj[xk];h.py=S(qS&Yu-S(qA&Yu;h.pz=S(qS Xi-S(qA Xi;k8=z6.zj?z6.yx(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vj[xi],Vj[xj],Vj[xk]):0.;}Hq pg=[&](H qt&h){array<ll,3>xe{Uu+h.dC,s.Gi+h.py,s.Ei+h.pz}E x=q4;x<=q9;x++)if(mv[x]==xe)Yc A}E Qz for(D f=z8[t>>3];f;H8 q=t+Vh(f);qt h;m4(q,h);Yf p=w.zw?0:w.v7(h.a,h.b,h.c+1)X p==w.qp)M Y7
v=y5[q]-pf*p;if(v<=g4)M Yf d=p-w.zi(h)X v>-mz){Zj e[3]C k8;bx(q,h,e,k8)C wq=Ll-qa*d;if(wq>0 P pg(h)||v9.my(s,h,wq)||!qk(s,h))M O bz=jj.x6(s,h,g)X q4&&jq){--jq;if(zz(s,w,h,d*qa,Wy(bz);Yc}}jj.yz(bz);uj(s,w,h,d);Yc}Xc q4)u7[nl++]={v+g8[q],q,0};}R xo=nw?2:1;nl;J x Yr i=1;i<nl;Xx if(u7[i].xe>u7[x].xe)x=i;H hu l=u7[x];u7[x]=u7[--nl]X l.xe<=F(-zm))Yw qt h;m4(l.q,h)U u=qJ[h.a],y=qJ[h.c]X!l.p&&Vm(nm-fp[u][y])<k6){u7[nl++]={l.xe-F(yw*xd),l.q,1};M Xc!qk(s,h))M Zj e[3]C k8;bx(l.q,h,e,k8)X pg(h)||(pd.b&&h.a==pd.a&&h.b==pd.b&&h.c==pd.c)Uk fy=Ll;if(fy<-1e9)M if(!pd.b)pd=h,m0=fy,g6=u,g7=y;Ys pe=h,k7=fy X!--xo)Yw}if(pd.b){bw::yy fg=jj.x6(s,pd,g)X zz(s,w,pd,m0,Wy(fg);Yc}fp[g6][g7]=nm;if(pe.b&&!kg){kg=Hr bw::yy fg=jj.x6(s,pe,g)X zz(s,w,pe,k7,Wy(fg);Yc}}}}qt n0;n0.a=B;n0.c=X1;n0.b=nv[1];n0.dC=-V6;n0.py=-m.py;n0.pz=-Q2;uj(s,w,n0,-v);ft={g3,Vm(v9.at),nu};A}Zu m5{S pg=0,n Q,zr Q;Zx jo(Yb){++pg;R Z5{Kb=Xm,v=Xp(Vi)X n[u]&&zr[u]==v)n[u]++;Ys n[u]=1,zr[u]=v;}}Y zj Yz Q8 n[a]&&zr[a]==b?Jn Y(n[a])/I pg,1)):0.;}}xp;Zu y7{using b3=Zn;Kg qP=3841,qL=8192,K=12288,qK=4096;Zu Arc{X8 v,j5;Hu b4{S hv,qr;Y y5;Hu hw{b3 xe;S m6;ll u8;b3 rj;Hu Map{hw vr[qP+1]U ql=Jm jd[qL]={};X0 W8[4][qK],qr[4][qP+1];Zx jc(){ql=0;Ut(jd,V9(jd));Ut(W8,V9 W8)Qc qj(b3 x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vk jd[g]&&vr[jd[g]].xe!=x)g=(g+1)&(qL-1)W1 g Qc je(b3 x,b3 rj=0 J&i=jd[qj(x)]X!i){i=++ql;vr[i]={x,-1,0,rj}E b=0;b<4;b++Kj&w=W8[b][(rj>>(b*12))&(qK-1)];qr[b][i]=w;w=i;}}Z i;}}m7[2];b4 g9[2][K];Arc m8 Q[K];X0 p[qP]Q;b3 xe Xh,ww[qP],g3 Q,m9[qP]U n=Jm size=3840;Y q3=0.283,qr=q3;y7(){RNG r(93979)E z=0;z<512;z++){xe[z]=(Kk&~511ull)|z;if(z<505)g3[z]=Kk&~(b3(qK-1)<<((z&3)*12));}}Zx d7(Yb,Y qz P qz<qr||n>=size||n>=qP-1)Z;Xz(V.Ve,N,p K8);qr+=(.985-q3)/size Wf ul(Z4,Y k9,S u9=0,Y qf=1.){Xz(V.Ve,N,p[n])U r=n+1-u9;Y0(ww,r,0);Y0(m9,r,0);Map*x=m7,*y=m7+1;b4*u=g9[0],*v=g9[1];x->jc();x->vr[x->je(0)].m6=0;u[0]={N,-1,0}C j9=X4*Ui;Y qm=1e-12;S end=-1,hx=-1;Y zp=0;O w=[&]Yz{Zj h=qd[a][b]W1(h&Yu*j9-(h Vd;}U by[qP]E Z5{if(!(k&3)&&Ym>k9)Yw y->jc()Kv<r;j Jz v=p[j+u9][k];ww[j]^=xe[v];m9[j]^=g3[v];by[j]=y->je(ww[j],m9[j])Qc q=Jm bp=Xm,yq=k?V[k-Ko;zp+=w(yq,bp)W2[k]*x8[bp]*qw*qf;R h=1;h<=x->ql;h++){hw&z9=x->vr[h]X z9.m6<0)M R b=0;b<4;b++)Hs=y->W8[b][(z9.rj>>(12*b))&(qK-1)];t;t=y->qr[b][t]){b3 q7=z9.xe^y->vr[t].xe;S z=q7&511 X(z&3)!=b||z>=N||q7!=xe[z]||lo[z]>k||hi[z]<k Uk fy=-1e30;S arg Yr i=z9.m6;i>=0;i=u[i].qr Wq f=u[i].y5+w(u[i].hv,z)X f>fy)fy=f,arg=i;}fy-=z9.u8*x8[z]*qw*qf;hw&to=y->vr[t];to.u8=z9.u8+qR[z]X q>=K)M m8[k][q]={(X8)z,(X8)arg};v[q]={z,to.m6,fy};to.m6=q;if(t==by[r-1]J zr=Vi<N?V[Va:N;Y f=fy-zp+w(z,zr)-w(bp,zr)X f>qm)qm=f,end=k,hx=q;}++q;}Xc!q)Yw Uh(Qj;Uh(x,y)T end<0)Z;O ph=V;Yk=end;k>=0;k--Kj a=m8[k][hx];hx=a.j5;ph[k]=a.v T z3(ph)&&dx(ph)>s.qE()+1e-12 P xy(ph)<=qQ)s.jc(ph),Uz X2 qf<2.5&&Ym<k9)ul(s,k9,u9,qf==1.?1.5:2.5);}}};Zf y7 fh;Zu Flow{Zn y8 Q[8]={};X0 j5 Q={},ky Q={}U y9=Ww uj=1.,hy=1.,um=1.,un=-1.;Zx pk(Yb,Y qs J hz=0,je=0,ea Yr Z5{Kb=Xm,v=k==Ue?N:V[Va;Zn&jd=y8[u][v/64],h=Ji(v&63);hz+=v!=j5[u];je+=!(jd&h);jd|=h;ea+=L 12,abs(ky[u]-k));ky[u]=k;j5[u]=v T++y9==1)Z;Y z=hz+.03*N;uj+=.2*Q7(hz)/N-uj);hy+=.2*(je/z-hy)C ta=Xw ea/(9.*z)-(1.23-.46*qs),-.55,.55);um=exp(0.5625*ta)C n5=hy;if(un<0&&qs<jp&&qs>=.18&&n5<0.07){un=qs;jp=qs;}}}vl;Zu tb{S n6=12,eb=5;S ec=2048,uc=5;Y wr=.35,q3=.28;Zu td{ll zb;Y xe;S w2,wq,ed,q7;Hu h0{td a[16]U n,n7
;Zx c3(td q J j=n++;Vk j&&a[j-1].xe<q.xe)a[j]=a[j-1],--j;a[j]=q;}Hu fz{qt m;S h2=0,q7=Ww zn=0,xe=0;};Xe n9(Y amp,D ua,Kb,Kt amp*yu[((ua^D(u*509+v))*0x9e3779b9u)Wa];}Yh cb(Yb,H qb&w,S h,Ku,Y xa,Y f0,D ua,fz&ph){h0 xo[41],zu[41]U wa[2]={};Xy j9=X4*Ui J0 b5=jr+s.G>=1.;Yf f=V[h-1],t=V[h];D z7=qd[f][t]E za=0;za<2;za Jz n=za?N-h:h;O cd=za?zu:xo;R vs=0;vs<=L n-1,n6);vs Jz i=za?h+vs:h-vs;Kb=za?Vg]:Ha X V8(u,h-1+za)>8)M O&q=cd[wa[za]];q.n=0;q.n7=u X!vs)q.c3({0,0,h,0,0,0});Ys R jf=1;jf<=L n-vs,eb);jf Jz c=za?i+jf:i-jf;qt m;B=za?h:c;Vv=i;X1=(za?c:h)-1 X!qk(Xv)Yw S q7=H2,m,J2,0)X q7==w.qp Wg p=c?Hv-Ko,d=c<N?Hv]:N;D kx=qd[p][d]+qd[Ha][Vg]];D x4=za?qd[p][t]+qd[Ha][d]:qd[p][Vg]]+qd[f][d]U g=S(x4&Yu-S(kx&Yu,r=S(x4 Xi-S(kx Xi;ll b6=(Yi[Ul]W2 W4*(Yo[i]Qa[B])-(Yo[Ul]Qa W4*(Yi[i]W2[B]);q.c3({b6,g*j9-r*.000002-b6*qf*qw-q7*qa,c,g,r,q7})T q.n)++wa[za];}}Kw<wa[0];a++)R b=0;b<wa[1];b++Kj&x=xo[a]Hq&y=zu[b]U u=x.n7,v=y.n7;if(u==f&&v==t)M D e=Ki U g=S(e&Yu-S(z7&Yu,r=S(e Xi-S(z7 Xi C te=g*j9-r*.000002+xa;Y tf=n9(f0,ua,Qj C va=Q0;Z6<x.n;Xx{O&l=x.a[i]X b5&&l.xe+y.a[0].xe<va)Yw Jq<y.n;j++Kj&z=y.a[j]X b5&&l.xe+z.xe<va)Yw qt m;B=l.w2;X1=z.w2-1;Vv=Ws+1;m.j=X7;m.py=g+l.wq+z.wq;Q2=r+l.ed+z.ed;V6=l.zb+z.zb;S q7=l.q7+z.q7;Y d=Wk-qa*q7;if(d+xa<=0 Uk q0=d+xa+tf;if(q0>ph.xe)ph={m,h,q7,d,q0},va=Q0;}}}Z ph.h2!=0;}Xf b7(H6 fz&ph Kj&m=ph.m;S h=ph.h2;O b=V.Zy X Vv<h)rotate(b+B,b+Vv,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ul);Hd;Uq);w.jo(s,m,ph.q7);}Yh ee(Uo J h=1+Xg(Ue)X xg&&Xg(8)<uc)h=L Ue,Yp[Qx]+1);fz a;D ua=Kk X!cb(s,w,h,Ur,k3[ua&4095]/zo,wr/zo,ua,a))A b7(s,w,a)X!Hw)Uz Yc}};Xf jk(Yb){Kw<N;++a){yr[a]=-1e9;R c:q8[a])yr[a]=I yr[a],sv(a,c)Vw(a,c)-kr*vj[c]);}}Xf ce(Z4,qb&w,D qe){z2=!z2;Uh(qR,x8);Uh(kh,xx);Uh(kj,kb);reverse(p3.Zy,p3.Qe);Xa J l=lo[i];lo[i]=Ue-hi[i];hi[i]=Ue-l;yl[i]={S(qR W4,Qu};Uh(v3[i],vj W4;xc[i]Yr j=0;j<i;j++){Uh(SR[i*N+j],SR[j*N+i]);Uh(ji[Vp,ji[j]W4;Uh(bk[Vp,bk[j]W4;Uh(qo[Vp,qo[j]W4;Uh(fp[Vp,fp[j]W4;}}Hs=0;t<Xq;t Jz a Q;Y0(a,N,-1)Ka{S v=X6[t]X v>=0)a[v]=u;}W9 X6[t]=a[u];}qg.vn()Hq ef=[&](qc&x){reverse(x.p.Zy,x.p.Qe);x.Wd;};Uh(zd,zh)X xp.pg){m5 w5{};w5.pg=xp.pg;Y0(w5.zr,N,-1 Vs a Jz b=xp.zr[a]X b>=0)w5.zr[b]=a,w5.n[b]=xp.n[a];}xp=w5 T vl.y9 J kx Q;Y0(kx,N,N Vs a++){kx[vl.j5[a]]=a;vl.ky[a]=Ue-vl.ky[a];}Xz(kx,N,vl.j5 Vs a++){vl.y8[a][N/64]&=~(Ji(N%64))E b=0;b<a;b++Kj&x=vl.y8[a][b/64]Hq&y=vl.y8[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Ji(b%64),y^=Ji(a%64);}}}ef(s);ef(xn);w.jc(s)E Z5 Jo[Va=Jo[k]+w.qN[k];Z6<fh.n;Xx reverse(fh.p[i],fh.p[i]+N)U b8 Q,b9 Q;W9{S a=Qi,b=Wh E v:kh[u])a=I a,X7+1)E U6)b=L b,X7-1);b8[u]=a;b9[u]=b;}Xy yx=.47,dis=.65,zb=.72;W9 Wx)if(qo[X5>-100. J i=Ws,j=X7;O wb=Xb a,Jj,S d J q5=k-(d<k)C v7=Y((Yi[k]W2[d])*x8[a]-(Yo[k]Qa[d])*qR[a])*qw;S j4=I 0,I b8[a]-q5,q5-b9[a]))W1 zb*Xw v7,-.4*xd,2.*xd)+dis*xd*Jn.24*j4);}C hf=L wb(u,j,i),wb(v,i+1,j));qo[X5=sv(Qj*X4-Ho*rv(Qj-.075*bk[X5-yx*(hf+xd*.55*abs(i-j)/N);}jt(Lm);s.Wd;xn.Wd;jk(s);kt(s);}Kg vt=32,wc=5;Y5 Y wt=.29,tj=1.3;Wn h3(Uo U1=Xg(N)X xg&&Xg(3)Jy)u=Qx U Hk(Xg(3)Jy&&nr[u]){v=u;u=U9,5))]Qc b=Ws+1,c=X7 X b+2>c)Wo l=L b,1+Xg(wc)),q=L N-c,1+Xg(wc)Jx Xg(2))l=zh[u]X Xg(2))q=zd[v]U a=b-l,d=c+q;if(a<0||d>N)Wo fe=I{b+1,Qi-4,Wc-5}),ff=L{c-1,Wh+6,U5+5}Jx ff<fe)A ll qF=Wt,qD=Yi[d]W2[c],qJ=Wu,qI=Yo[d]Qa[c]U Vb[d-1],i=a?V[a-Ko,j=d==N?N:V[d],f=V[b],t=Hv-1];D je=qd[i][f]+qd[t][j]+Ki;D sub=Vj[i]+Vj[u]+Vj[t]+Vj[y]C ue=tj/zo;Y
qm=0;tb::fz ph;R h=fe;h<=ff;h Jz k=V[h-1],z=V[h];D qS=je+qd[k][x]+qd[y][z],B0=sub+Vj[k];qt m;B=a;Vv=b;m.j=c;X1=d-1;m.py=S(qS&Yu-S(B0&Yu;Q2=S(qS Xi-S(B0 Xi;V6=(Yi[h]W2[b])*qJ-(Yo[h]Qa[b])*qF+(Yo[c]Qa[h])*qD-(Yi[c]W2[h])*qI;Y k7=k3[Kk&4095]*ue;Y rn=m.py*X4*Ui-Q2*2.e-6-V6*qf*qw+k7;if(rn+qa*J2<=qm)M qt p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;S xo=H2,p,w.zi(p),0)X xo==w.qp Wg zu=H2,p2,w.zi(p2),0)X zu==w.qp Uk q7=Wk+k7-qa*(xo+zu)X q7<=qm||!qk(s,p)||!qk(s,p2))M qm=q7;ph={m,h,xo+zu,q7,q7}T!ph.h2)A tb::b7(s,w,ph)X!Hw)Uz Yc}Zu Drift{X8 h4[32]Q;S at=Ww tk=-1;Y pk(Yb,S n,Y f4,S js,Y vb,Y jh J vu=0,x5=at++%n;Xa U1=Vg],v=Xp(i+1);vu+=h4[x5][u]!=v;h4[x5][u]=v T at<=n)Z 1.;Y vv=(vu+.05*N)/(js+.05*N)C bp=(N*(1.-exp(-vb*8192*n*.46/N))+.05*N)/(f4+.05*N)C rel=Xw vv/bp,.35,2.5)X tk<0)tk=rel;tk+=.17*(rel-tk)W1 pow(tk,jh);}}tl;Zu Purse{Y c Q,p Q,eg Q,bb Q;Zx x4(){Xz(v3,N,eg);Xz(vj,N,bb);Xz(v3,N,c);Xz(vj,N,p)Wf tn(){Xz(eg,N,v3);Xz(bb,N,vj)Wf cg(Yb Wq xu=.05;Y ug=.92;Y ka=.1;R i=1;i<N;i++U1=Ha,v=Vg];D q=Ki C ch=(q&Yu*Uf-(q Vd;Y c6=ch-c[u]-p[v]C d=xu*Xw c6,-xd,xd)C r=.5;c[u]+=r*d+ka*xu*(eg[u]-c[u]);p[v]+=(1.-r)*d+ka*xu*(bb[v]-p[v])Jk y=0;Xa){v3[i]=eg[i]+ug*(c[i]-eg W4+y*.5;vj[i]=bb[i]+ug*(p[i]-bb W4+y*.5;}}}vc;Zu h5{Y vd=-0.9926;Yh cl(Z9,Y rn,Y xa,Y qz,Xu ya,Yh h6,H qb&w,Y qa P rn+xa<ya-1.78*xd)A O x7=Hl q=qd[x][y]K4/xd;};Yd=Ul;Y d0=x7(a-1,b),d1=x7(b-1,c),d2=x7(c-1,a)C h=I{d0,d1,d2}),g=d0+d1+d2-h-L{d0,d1,d2})C q=(rn+xa)/xd;Y xe=(0.37025)*(1.)+(0.1487)*(qz)+(1.2146)*(1./(zo*xd))+(0.09235)*(Jn xa/xd))+(0.4611)*(L 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xw V6*qf*qw/xd,-1.,1.))+(-0.46725)*Q7(qz>=jp))Hq wo=Hl q=Vj[x]K4/xd;}C p0=wo(a-1,a),p1=wo(b-1,b),p2=wo(c-1,c);xe+=(1.4348)*(I{p0,p1,p2}));xe-=(0.273175)+.9926;Yh tq=xe>=vd;vd=Xw vd+.0022*(tq-(.72*(.45+qz))*h6),-6.,2.)W1 tq;}}f5;Zu ro{S at Q,yb=0,n=0,vq Q;qc wn;qb f6;Zx j7(Kb P u>=0&&at[u]!=yb)at[u]=yb,vq K8=u Wf cm(V7&r){++yb;n=0;j7(xg?Qx:Xg(N))U m1=L N,20)E t=0;n<m1&&t<n;t++U1=vq[t],a=Ws,v=Xp(a+1);j7(v);j7(Xp(a-1))Kv<3;j++P K9 J y=v2[24*u+Xg(L 6,K9))]Xs;j7(Xp(Yp[y]-1))T v>=0&&nr[v])j7(U9,6))])T Xq J y=X6[Xg(Xq)]X y>=0)j7(Xp(Yp[y]-1));}}}Yh ju(V7&r,Q1 U1=vq[Xg(n)],i=Ws+1,j;if(i<N&&nr[Vg]]&&Xg(2)J v=Vg];j=i;i=Yp[U9,7))]]+1 Wb{S Hk(Xq&&Xg(6)Jy)v=X6[Xg(Xq)U8 j=X7 T i==j||i==j+1)A Yh za=Xg(2)U jf=Xg(2)?1:Xg(2)?1+Xg(5):za?zd[V[j]]:zh[Ha]X i<j){B=za?i:I 0,i-jf);Vv=za?j:i;X1=(za?L j+jf,N):j)-1 Wb{B=j;Vv=za?L i-1,j+jf):I j+1,i-jf);X1=i-1 T Vv==B||Vv>X1)A z4(Xv;Yc}S eh(Uo,Y qy){cm(s,r)U ts=1024;S db=0,yd=0;wn=s;f6=w;O ji=[&](){Z s.qE()-qa*Hw-(qf-1.)*Uu*qw;}C Q5=ji()C kx=zm;Wi<ts;++k P!(k&255)&&Ym>qy)Yw Y t=1.78/zo;t*=I.12,1.-Y(k)/ts);qt m X!ju(s,r,m)Wg zi=J2 C xs=Wk C jx=xs+k3[Kk&4095]*t;jx+=z6.je(Xv X jx+zi*qa<=-.28*xd||!qk(Xv Wg d=H2,m,zi,0)X d==w.qp)M if(jx>d*qa P v9.my(s,m,jx-qa*d))M uj(s,w,m,d)Wb{zm=t*k5;q9=k4 X!zz(s,w,m,jx,Ur,q9))M}++db;H5 X!Hw)qu(s)C q=ji(Jx q>Q5){wn=s;f6=w;yd=db;Q5=q;}}s=wn;w=f6;zm=kx;if(yd){H5;}Z!!yd;}}f7;Xe tt=.5;Xf cn(Z4,RNG&zg,Y qy,Y wr=Ug,Y mu0=0.0 P wr>.5&&N>=50)jm(Ug/I Ug,jr+s.G));vc.x4();z6.jc()C ve=.12;Xy ei=0.11,tu=1,tv=0.982,CH=0.059,h7=.058;Yf cp=1,j8=4,uc=6;Xy cq=1.82,wu=.35,h8=0.747;fo=2;gn=.6;Y qq=1./v0;ja=29000/(qq*100+Ho);U7){xc[i]Yr Z0++j)ji[Vp=S(ja*(qq*sv(Hb-Ho*rv(Hb));}ja*=qw;Xy u6=0.874,mm=1.4,rho=.27,ct=.05;Y tk=-1;S uq Q;Xa)uq[Vg]]=Xp(i+1)U tw=8;Yf ej=256;bq=1.18;vo
=1;gs=7;br=5;if(N>=50)for(Y&d:yu Wq u=(Vn(1048576)+.5)/1048576.;d=-log(-log(u));}yv=.82;ms=.34;mt=.7;xd=W7;k4=12;k5=1.63;bu=30;mw=5;jp=.039;Xy cu=0.76,ek=1,f8=1.5;Yf w6=8;yw=.30;k6=3;Xy em=2.52;nk=mw;if(nk&&N>=50)zs()C qs=0;Xy h9=em*1.875,dd=.018;Yf en=7;ui=4;v8=6;mj=4;ml=hg;Z6<4096;Xx k3[i]=-log((i+.5)/4096.);gc=13;v4=4;mh=2;hg=6;mi=6;gf=1.5;yq=.06;gh=.05 J0 tx=N>=20,q1=wr>0.5;if(q1){Xq=qg.qj=0;Y0(zd,N,1);Y0(zh,N,1)Jk zk=0.001+38.0*L 0.01,X4)C T0=tx?zk*(q1?0.38:0.135):wr*ku(s,zg,1)C sa=tx?zk*0.055:T0*1e-4;Y zo=Ug/T0,sb=0.0;long zr=Ww q3=Ym X wr>.5)q3-=tt/(1-tt)*(qy-q3)C cv=Ug/I 1e-9,qy-q3);Uz long zq=0,q6=0;qb xw;qc eo;Y ty=Yl;S ep=0 Zg H O&jd:xx)ep+=S(jd Y9);H D qe=N<50?0u:(4*ep<N?6:13);Yf fq=15-cp;if(qe)mg(qe),uk(s);V.reserve(N+16);Yh jy=Qf&&Uu<=qQ;if(jy){Y0(xw.zl,N,4);xw.jc(s);xw.zw=Hr W9 if(Qi||Wh!=Ue)xw.zw=Zo}Y pl=Ug;S zt=0;Xy er=(Qf)?jv(s):0.0;Y qa=0.0,qf=Ug;O jz=[&](){jy=Zo if(!Wr)Z;O p=vz(V)X z3(p)&&xy(p)<=qQ)s.jc(p);Ys s=xn;Wr=0;Uz}U pn=0,se=0,et=Ww vw=.625;Y we=.385;constexpr Y sg=.92,tz=1.1,t1=.28;constexpr S f9=15;RNG ye(zg.s^0xd6b88aa9476ULL);Zf tb cx;RNG t2(zg.s^0xabb195c18ULL)Zg;;q6++P(q6&255)Jy Wq t=Ym;nm=1+k6+S(q6>>10)Je*cv;qs=qz;k4=qz<.44?12:12;tw=qz<.42?10:11;mh=3+(qz<.45?-1:1)*1;if(Hx>=we&&qz<.956&&!Ql){we+=.25;ve=qz;vc.tn();ce(s,xw,qe);zy.x5();vc.x4();ty=-1e20;O t3=[](O jd J j5 Q;Y0(j5,N,-1);Xa)if(jd[i]>=0)j5[jd[i]]=i;Xz(j5,N,jd);};t3(uq)Ub<L f9,tl.at)Vl t3(tl.h4[k])T Hx>=ve){ve=qz+.052;if(qz>=.12&&qz<.959)z6.jo(s,qz);Ys z6.zj=0.;uk(s)T Hx>.12&&qz<.958&&!Ql){zq+=f7.eh(s,xw,ye,zo,Ur,qy)T Hx>=wt&&!(q6&(vt-1)))Jq<I 1,256/vt);j++)zq+=h3(s,xw,zg,zo,Ur)X Hx>=cx.q3&&qz<.982&&!(q6&(cx.ec-1))&&cx.ee(s,xw,t2,zo,Ur))++zq;if(Qf&&qz>=.08+xp.pg*.15)xp.jo(s)X Qf&&!Ql)vl.pk(s,qz)X Qf P!fh.n&&qz>=fh.qr){vc.tn();jm(X4);jt(Lm);vc.x4();}fh.d7(s,qz)T Qf&&qz>=vw&&qz<.975&&!W5){vw+=.085;qc b=xn;Y f=kv;fh.ul(b,qy,I 0,fh.n-960)Jx kv>f+1e-12&&kv-s.qE()+qa*Wr>(qf-1)*(xn.zb-Uu)*qw){s=xn;s.Wd X jy){Wr=0;xw.jc(s);}}Xc N>=20&&Ql==0 P!q6||(q6&Xo==0)jk(s);kt(s)T qe P qz>=.03 P!(q6&4095))vc.cg(s)T Hc)j3(s,zg)X q1&&(q6&4095)Jy Wq f=s.qE()-qa*Wr;if(f>ty){eo=s;ty=f T(q6&(zy.x0?32767:Xo)Jy P zy.x0&&Xq==16 P!(pn%8))qg.qj=12+et++%4;X2!(pn%2))qg.qj=6+se++%6;Ys qg.qj=pn/2%6;}pn++;qg.d7(eo,ty);zy.x5();ty=Yl;}Xc(q6&511)Jy U1=U4 q6>>8)%N);md(s,u);md(s,(u+1)%N);uh(s,u);uh(s,(u+1)%N);mf(u,qe);mf((u+1)%N,qe)T q1)qf=Ug+wu*er*I 0.0,Ug-qz/h8);X2 mu0>0.0)qf=Ug+mu0*I 0.0,Ug-1.2*qz)T jy Wq u=qz/tv;if(u>=Ug)jz();Ys{if(q6&&!Wr)++zt;if(q6&&Hc){pl=Xw pl*exp(.10*(CH*.18-zt/32.0)),.04,4.0);zt=0 X!xw.zw&&(q6 Xs)Jy)xw.ng(s);}qa=zk*.075*.25*pl*pow(2.0/.075,u*u);}Xc tx&&q6&&Hc Wq si=(zq-zr)/8192.0;Y eu=qe&&q1?h7:0.01;Y vb=cq*(qe?1.2:Ug)*(q1?0.019:0.003)*pow(eu,qz*(1+ei*(1-qz))*tu)U ps=0;Xa J&h=uq[Vg]],v=Xp(i+1);ps+=h!=v;h=v Jk f4=N*(1-exp(-mm*vb*8192/N))C vv=ps/(f4+.02)X Qf){vv*=vl.um;if(qz>=t1)vv*=tz*tl.pk(s,f9,f4,ps,vb,sg)T tk<0)tk=vv;tk+=(vv-tk)*rho;Y xu=Xw-ct*log(.025+u6*tk+(1-u6)*si/(vb+1e-6)),-.06,.06);sb=Xw sb+xu,-1.8,Ug);zr=zq;}zo=Ug/(T0*pow(sa/T0,qz)*exp(sb));}zm=k5/zo;qt m;Y zp=-1;if(qe&&q6%ej==0 P!mr(Wj,zo,qf,jy?qa:0,zp))M}X2 qe&&(zg.s>>60)<(D)cp P!((zg.s&7)?gp(Wj,j8,uc):r9(Wj,j8,uc)))M}X2 qe&&U4 zg.s>>60))<cp+fq P(S)(zg.s>>48&15)<tw P!fan(Wj,zo,Ur*L 10,Wr),zp))M}X2!gm(Wj))M}X2!ju(Wj,qe)Uk d=Wk X jy){d+=z6.je(Xv U kx=xw.zi(m)C xa=Jh;O t4=[&]Q7 ya P V2||qs<dd)Z;Y ur=xa*(em+qs*qs*h9)X qs>=jp
+.01&&d+ur<=ya&&U4 zg.s>>34)&15)<w6 P d+ur+f8*xd<=ya&&d+xa+1.78*xd<=ya)Z;O x7=Xb a,S b P a<0||b>=N)Z 0.;S Vb[b];Zj e=qd[x][y]W1 Ju(e&Yu*Uf+(e Vd;}C ri=I{x7(B-1,Vv),x7(X1,B),x7(Vv-1,Ul)});ur=ek*ur+cu*ri T f5.cl(s,m,d,xa,qs,zo,qf,ya,d+ur>ya,xw,qa)&&qk(Xv){q9=qs>=jp?k4:0;if(zz(s,xw,m,d+xa,Ur,q9)){H5;++zq X!Wr)Uz}}}X d+xa+qa*kx<=0){t4(0);M}O t5=Xb x){Z d+xa<=qa*x;}U q7=xw.xs(s,m,kx,t5)X q7==qb::qp||t5(q7)P!V2&&qs>=dd J z0=V[B],z1=V[Vv]U pay=xw.zw?0:xw.qo[B]*xw.qv(z0,B+Ul-Vv)+xw.qo[Vv]*xw.qv(z1,B);t4(qa*(pay-kx));}M}if(v9.my(s,m,d+xa-qa*q7))M if(!(V2==2?ud(Xv:V2?xz(Xv:qk(Xv)P!V2&&S(zg.s>>50&15)<en&&hh(s,m,xw,xa,Ur,zg)){zq++X!Wr)Uz}M Xc!V2){Yh ew=Zo if(qs>=jp&&qs<=.953&&d<qa*q7){q9=k4;ew=zz(s,xw,m,qa*q7,Ur,q9)T!ew)uj(s,xw,m,q7)Wb{xh(Xv;xw.jo(s,m,q7);}H5 Wb{if(d<0&&d+(Jh)<=0)J4;}zq++X!Wr&&(d>0||jy||qf!=Ug)&&Uu<=qQ)Uz}vc.tn();jz();Uz xg=0;}Xf t6(Z4,Y qy){Yh vf=Hr Vk vf&&Ym<qy){vf=Zo Kw<N&&Ym<qy;a++)R jf=1;jf<=4;jf++)R sj=0;sj<2;sj++)R d=1;d<N;d++){qt m;V2=0;if(sj==0){B=a;Vv=a+jf;X1=Vv+d-1 Wb{Vv=a;X1=a+jf-1;B=a-d T B<0||X1>=N||Vv>X1)Yw z4(Xv X xm(s,m,1)>1e-12&&xl(Xv){xh(Xv;vf=Hr}}}Uz}HX AI VF sm(Uv s){VF a[4];Z6<4;Xx a[i]=Yg(s[2*i],s[Jb{0,8,1,9,4,12,5,13})+Yg(s[2*i],s[Jb{2,10,3,11,6,14,7,15});Z6<2;Xx a[i]=Yg(a[2*i],a[Jb{0,1,8,9,4,5,12,13})+Yg(a[2*i],a[Jb{2,3,10,11,6,7,14,15})W1 Yg(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yg(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx ba(F*o,Y7*t,Yf*ix,S n){Z6<n;i+=8)*Yj(o+i)=(VF)qx(t,*(Wp*)(ix+i));}AI VF sn(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yt(t+200.5f,VI)-200;VF r=(t-Yt(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF so(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Yt((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI F hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI F hm(VF s){F x=s[0]E i=1;i<8;Xx x=I x,s W4 W1 x;}Zu xt{F ex=50;Kg qH=511;Qg W Xh Xh,qC Xh Xh,vg Xh,es Xh,el Xh,fi Xh,qP[512*Ke;F*al,*be,*g,*z7,*tm;Uw df;S KS=0,K=0;Yn)S ra Xh,ca Xh C t7 Q,ey Q,xv=10,j6=1,zx Q,rp Q,qO[Ht,qI[Ht,mu=1,cy=0,t0=Jm ez=0,qj Q,k0=-1;Yq>in[Ht,kc[Ht;Zu sp{S a,b;Uw f,h;};Zl<sp>pr;Uw e0,e1;S t8[Ht;Zx t9(Yf*p){qO[0]Yr Z5 qO[Va=qO[k]+qR[Us];qI[N]=0;Yk=N;k--;)qI[k]=qI[Va+x8[Us]Wf bc(Y b){xv=b;Ut(W,V9 W);Y7 c=xv*.01,d=-Ho*xv/j6;Xa){Qg x Xh Kv<512;j++)x[j]=-80;Kh x[j]=c*H3)-b;R Z0 j+=8)*Yj(W[i]+j)=sn(*Yj(x+j))E j=N;j<512;j++)W[Vp=0;W[i][i]=0;}Z6<512;Xx Jq<512;j++)qC[j][i]=W[Vp;nh=0 Wf bd(Y qn Wq u=100*qn;Kh t7[j]*=j6/u;j6=u Wf q3(Y qn){j6=100*qn;Wi<=N Vl in[k]Um,kc[k]Um U2 in[Qk].Z3 j),kc[Jp+1].Z3 j);Yq>fr;K Yr Z5{Vx)fr.Z3 Zt)E Un P fr.Xl)Zt=K++;Ys Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);df.Xt 5*z+16,0);F*p=df.Ve;p+=(-Qw)p/4)&7;al=p;be=al+z;g=be+z;z7=g+z;tm=z7+z;t8[0]Yr Zp t8[j+1]=t8[j]+(Jp-Qk+8)/8*8;e0.Xt t8[N]+8,0);e1=e0;pr.clear(Vs a++)R b:xx[a])if(hi[a]>=lo[b])pr.Z3{a,b,Uw((hi[a]-lo[a]+8)/8*8,1),Uw((hi[b]-lo[b]+8)/8*8,1)});Y0(t7,N,0.);Y0(zx,N,1.);k0=-1;}F at(Jj,S j)Q8 al[k*KS+Uc*be[k*KS+Uc Wf e2(){Xy u=mu*qw/j6;Xe pt[508],pq[508];pt[0]=pq[0]Yr Z5 pt[Va=pt[k]+qO[k],pq[Va=pq[k]+qI[Va;fill(e1.Zy,e1.Qe,0.f)Hq je=Xb j,H Uw&v){F*x=&e1[t8[j]]V0 Zr<v Y9;i J1 a;Zz&a,&v[i],Kf;a=so(a);VF b;Zz&b,x+i,Kf;b+=a;Zz x+i,&b,Kf;}}Zg O&e:pr)je(e.a,e.f),je(e.b,e.h)U2{S l=Qk,h=Jp+1;rp[j]=u*(Q9*(pt[h]-pt[l])+qR[j]*(pq[
h]-pq[l]))/(h-l);ey[j]=t7[j];Y7*x=&e1[t8[j]];F*y=tm+Zt;Yk=l;k<h Vl y[k*KS]=x[k-l];}Qg a0 Xh,a1 Xh,a2 Xh;Y0(a0,512,-1e30f);Y0(a1,512,0.f);Y0(a2,512,0.f);cy Yr Z5{Vx)a0[Uc=-1e30f,a1[Uc=a2[Zt]Yr Un)if(Kp>1e-3)a0[Uc=xv*(rp[j]+t7[j]),a1[Uc=xv*u*Q9,a2[Uc=xv*u*qR[j]X k<=k0)M Y7 t=qO[k],q=qI[Va;VF x=VF{}-1e30f,*b=Yj(z7+Ux*m=Yj(tm+k*KS)Jc w=(Yj a0)[i]-(Yj a1)[i]*t-(Yj a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}F c=hm(x);cy+=c Jc y=b[i]-c;b[i]=sn(y<-ex?VF{}-ex:y);}}}Zx jd(S r){ba(qP+r*KS,qC[ra[r]],ca,K)Wf rq(S c){Qg t Xh;ba(t,W[ca[c]],ra,K)E Vr++)qP[r*KS+c]=t[r]Jk cz(Xy*l,Y*gr){++ez;Y z=cy;Yf n=K/8,s0=I k0,0)E Z0 j J1 x;Js x[i]=j+i<N?F(xv*(l[j+i]-ey[j+i])):0.f;*Yj(el+j)=sn(x);}Ut(es,V9 es);Y0(ra,512,qH);Y0(ca,512,qH)U2 if(Qk<=s0&&Jp>=s0)es[Uc=el[j],Kl=Km=j;R Vr++)jd(r)E k=s0;k<N Vl{VF*H7*G=Yj(g+Ux*b=Yj(z7+Ux*e=Yj es,s{}X k>s0||k0<0 P k>s0)Uj:in[k])es[Uc=el[j];Xn)G[i]=b[i]*e[i]T k==s0){Xn)s+=H0=k0<0?G[i]:(Yj vg)[i]Wb{Vx)Ld+Zt*KS,0,K*4)E Un)Kl=j,jd(Zt);Uv qJ=Yj(al+(k-1)*KS)E Vr J1 v[8]={};Y7*m=qP+r*KS;Xn,m J1 p=qJ[i];v[0]+=*Yj m*p;v[1]+=V1+W6[2]+=V1+2*W6[3]+=V1+3*W6[4]+=V1+4*W6[5]+=V1+5*W6[6]+=V1+6*W6[7]+=V1+7*KS)*p;}s+=qS[r/8]=sm(v)*G[r/8];}Vx)Hg)E Un)Km=j,rq(Zt);}F t=hs(s);z+=log(t);t=1/t;Xn)H0*=t;}R c=0;c<K;c++)be[(Ue)*KS+c]=ra[c]!=qH;Yk=Ue;k>s0;k--){Uj:in[k])Hg)E j:kc[k])Km=j,rq(Zt);Qg e3 Xh;VF*qS=Yj(be+(k-1)*KS),*x=Yj(be+Ux*G=Yj(g+Ux*y=Yj e3,s{};Xn)y[i]=x[i]*G[i],H0=VF{}E Vr J1 b=y[r/8]X hs(b)Jy)M VF c[8]E q=0;q<8;q++)c[q]=VF{}+b[q];Y7*m=qP+r*KS;Xn,m+=8)H0+=*Yj m*c[0]+V1+Kq[1]+V1+2*Kq[2]+V1+3*Kq[3]+V1+4*Kq[4]+V1+5*Kq[5]+V1+6*Kq[6]+V1+7*Kq[7];}Xn)s+=H0;F t=1/hs(s);Xn)H0*=t;Uj:in[k])Ld+Zt*KS,0,K*4)E j:kc[k])Kl=j,jd(Zt);}Ut(fi,V9 fi)U2 gr[j]=Kp>1e-3?-Kp:0,z-=xv*(Kp>1e-3?Kp*l[j]:0)E k=s0;k<=N;k++P k>s0)Vx)gr[j]+=fi[Uc,fi[Uc=0;Jl==N)Yw VF*H7*b=Yj(be+Ux*v=Yj fi,s{};Xn)s+=H0*b[i];F t=1/hs(s);Xn)b[i]*=t;Jl>k0)Xn)v[i]+=H0*b[i];}Z z/xv;}Kg qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]U nh=Ww ul(S fa,Y sq Wq gr Q,d Q,l2 Q,g2 Q,f=cz(t7,gr),c6=0;O e4=[&](Xy*a,Xy*b Wq s Yr Zp s+=a[j]*b[j]W1 s;}E it=0;;it++){c6 Yr Zp c6+=fabs(gr[j]Jx c6<sq||it>=fa)Yw Y aa[qL]U m=L nh,qL);Xz(gr,N,d)E t=1;t<=m;t Jz h=(nh-t)%qL;aa[h]=e4(sH[h],d)*rH[h]U2 d[j]-=aa[h]*yH[h][j]Jk c=.5/xv;if(m J h=(nh-1)%qL;c=1/(rH[h]*e4(yH[h],yH[h]));}Kh d[j]*=c;Hs=m;t;t--J h=(nh-t)%qL;Y b=e4(yH[h],d)*rH[h]U2 d[j]+=(aa[h]-b)*sH[h][j]Jk gd=e4(gr,d),mx Yr Zp mx=I mx,fabs(d[j])Jx gd<=0 P!nh)Yw nh=0;M}Y st=Jn 10/xv/mx),f2=Jm tr=0 Zg;tr<8;tr++,st*=.35){Kh l2[j]=t7[j]-st*d[j];f2=cz(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yw}if(tr==8 P!nh)Yw nh=0;M}S h=nh%qL;Kh sH[h][j]=l2[j]-t7[j],yH[h][j]=g2[j]-gr[j]C sy=e4(sH[h],yH[h]Jx sy>1e-12)rH[h]=1/sy,nh++;Xz(l2,N,t7);Xz(g2,N,gr);f=f2;}cz(t7,gr)W1 c6 Wf fb(F ka){Kd c[Ke,d[Ke U2{F*x=&e0[t8[j]];Y7*a=al+Zt,*b=be+Zt;Yk=Qk;k<=Jp Vl x[k-Qk]=k>k0?a[k*KS]*b[k*KS]:0;}Hy&e:pr){Yf a=e.a,b=e.b;if(zx[b]<=1e-3)M Yf la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Y7 da=1-zx[a]X zx[a]<=1e-3){fill(e.h.Zy,e.h.Qe,1.f);M}F t=0,u=0,q=da,v=da;Y7*ma=&e0[t8[a]],*mb=&e0[t8[b]]Ub<=hb-lb Vl t+=c[k]=mb[k]/e.h[k]Ub<=ha-la Vl q+=d[k]=ma[k]/e.f[k];Y7 ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yk=I ha,hb);k>=la;k--P k<=ha){F&f=e.f[k-la];f+=((ti>0?I 1e-4f,u*ti):1.f)-f)*ka T k>=lb&&k<=hb)u+=c[k-lb];}Yk=L la,lb);k<=hb;k++P k>=lb){F&f=e.h[k-lb];f+=((qi>0?I 1e-4f,v*qi):1.f)-f)*ka T k>=la&&k<=ha)v+=d[k-la];}}}Zx yf(Y ka){Xe o Q,p Q;Qg a1 Xh={},a2 Xh={}E Z5{Vx)a1[Uc=a2[Zt]Yr Un)a1[Uc=Q9,a2[Uc=qR[j];
o[k]=Us=0;Jl<=k0)M VF x{},y{},*H7*qQ=Yj(be+k*KS)Jc w=H0*qQ[i];x+=w*(Yj a1)[i];y+=w*(Yj a2)[i];}Us=hs(x);o[k]=hs(y)Jk t=k0<0?0:t0;Yk=k0+1;k<=N Vl{qO[k]+=(t-qO[k])*ka;Jl<N)t+=o[k];}t=0;Yk=Ue;k>k0;k--){t+=Us;qI[k]+=(t-qI[k])*ka;}}Y dh(S qD,S fa,Y sq,F ka Wq e Yr r=0;r<=qD;r++){e2();e=ul(fa,sq)X r<qD)fb(ka),yf(.8);}Z e;}Hu su{Kr>Zu St{Zn b[WN];F v,c7,qf;S zr;};Y5 F NO=-1e30f;Qg nt Xh,Oc Xh,BT[64][256],LS[513*Ke U LK=0;D Wv P8[256][8];Y7*LP[513];Uw dj;F mb[513];Zl<Zl<D>>uq;Uw cs,z7;Zl<D>ci,f6,hk;Uw sk,pw;Zl<array<F,1>>dum;Y occ=.8;F eps=1e-4,wbe=1,e5=1;ll bg=0,e6=0,sw=0,e7=0,rt=Ww qm=-1,dk=0;Yq>dm,jb;Y vh=-1;Y k9=0,rs=0,rw=1e-9;S xq=80,RR=1,RS=5;Y RQ=0;Zl<Wv>bj;Y RT=3,jy=.3,ka=.6;Uw e8,ru;Qg L1 Xh Xh,L2 Xh Xh;Zx jc(){ftz()E m=0;m<256;m Jz n=0;Js if(m>>i&1)P8[m]K8=i Zg;n<8;)P8[m]K8=0;}}Zx vx(H xt&G,S z9){Yf KS=G.KS;e8.Xd(Zm(KS)*(N+2)+8);ru.Xd(e8 Y9);Kd y[Ke,z[Ke U2{S l=I Qk,z9-1),h=Jp+1;if(l>=h)M F s=Jm n=0;Yk=h;k>l;k--P k<h)s+=G.at(k,j);F q=L 1.f,I 0.f,s));y[n]=I q,eps);z K8=I 1-q,eps);}Z6<n;i J1 a;Zz&a,y+Hm);Zz y+i,&a,Kf;Zz&a,z+Hm);Zz z+i,&a,Kf;}Xn)e8[(h-i)*KS+G.Uc=y[i],ru[(h-i)*KS+G.Uc=z[i];}}Kr>OX Zx eh(xt&G,S W){Yf K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K5.mu;uq.Xt N,{}Jx W>9999){Hy*v:{&cs,&sk,&pw}Ks(10*W)Zg O*v:{&ci,&hk}Ks(10*W);}vx(G,0);{Y7 c=G.xv*.01,d=-Ho*G.xv/G.j6;Xa)Kh L2[j][i]=L1[Vp=c*H3)-F(G.xv);}Q6<Qh>>xr,nx;if(W>9999)Hy*v:{&xr,&nx}Ks(5*W);xr.Xt 1,Qh>{});F qf Yr Zp qf+=Q9;xr[0].qf=qf;xr[0].zr=K;Yn)S ag[Ke,ca[Ke;Y0(ag,520,Kn);Y0(ca,520,Kn)C x7=.2,q4=30;F e9=0;Z6<512;Xx L1[Kn][i]=L2[Kn][i]=0;Y0(LS+K*LK,K,0.f)C t0=k9>0?Ym:0,dn=0;ll dq=bg;bj.Xt N+1,0)X xq)Yk=0,l=N;k+2<N Vl if(RQ>0?(Ue-k<=RQ*l&&l-(Ue-k)>=5)||l-(Ue-k)>=xq:(Vi)%xq==0)bj[k]=1,l=Ue-k;Zf Zn pm Xh[WN];Zn qL[WN];Yh pc Xh;Zu MQ{F sc;D id;};Zl<MQ>mq;R Z5{Uj:G.kc[k])if(ag[G.Uc==j)ag[G.Le r=G.Zt;ag[r]=j;Qg t Xh;ba(t,L2[j],ca,K)E c=0;c<K;c++)LS[c*LK+r]=t[c];}R Xj)qL[w]Yr j:G.kc[Va)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Y7 Ts=G.qO[Va;H Zm n=xr Y9;F fc=0;{S c=0 Qm<n;q+=1+n/64)fc+=xr[q].qf,c++;fc/=c T k9>0&&k>40&&!(k&7)&&bg>dq Wq now=Ym,wp=(now-t0-dn)/(bg-dq),xo=k9-now;R i=k;i<N;Xx if(bj[i])xo-=rs/rw*(N-i-1);W=L 45000.,I 3000.,xo/(N-k)/I wp,1e-9)));}F rb=0,bh=0,dl Xh;Y7*be=G.be+k*G.KS,*K6 E Vr Jz j=ag[r];pc[r]=Zo if(j==Kn){nt[r]=NO;Oc[r]=dl[r]=0;M}F w=ly[r]-e5*F(G.xv*(G.t7[j]+G.rp[j]));dl[r]=ln[r]-w;rb+=w;Oc[r]=cc*qR[j];bh=I bh,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Q9*Ts-F(qR[j])*Q9+qR[j]*fc)E Xj)pm[r][w]Yr p:kh[j])if(hi[p]>=k P lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Hr Ys nt[r]=NO;}}R g=0;g<n32;g++){F*t=BT[g];t[0]Yr m=1;m<256;m Jz l=Vh(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z7.Xd(n);Y0(mb,K+1,NO);mq Um;e6+=n Qm<n;q++){Ky[q];H D Wv*y=(H D Wv*)s.b;F K0,d Yr g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];F x=s.v+rb+((a+b)+(c+d))-cc*(s.c7-Ts)*s.qf,dp=fc-s.qf;Zn m Yr Xj)m|=qL[Jv __builtin_expect(m!=0,0)J d9=0,r Yr Xj){Zn z=qL[Jv z)d9+=__builtin_popcountll(z),r=w*64+Vy(z);}z7[q]=NO;if(d9==1)mq.Z3{x+nt[r]+LS[s.zr*LK+r]+dp*Oc[r],D(q<<9|r)});M}z7[q]=x;x+=I 0.f,dp*bh)X x>mb[s.zr])mb[s.zr]=x;}F Q5=NO,mk[513]E c=0;c<=K;c++P mb[c]<=NO)M VF x=VF{}+NO;Hn*nz=(Uv)nt;Lf+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q5=I Q5,mb[c]+mk[c]);}Hy&x:mq)Q5=I Q5,x.sc);Xy zx=W/(1-x7);Zm xu=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,W/16)));F f9=-1e20f;if(Q5<=-1e25f){qm=-1;Z;}O fd=[&]Qw q,F th,F*os
,D*oi)AL{Ky[q];Y7 bs=z7[q],dp=fc-s.qf,tp=bs+I 0.f,dp*bh);Y7*p=LP[s.zr]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uv)p+dp*((Uv)p)[1];VI sl=((Wp*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(H VX*)s.b;wd=Yg(bb,ix)Wb Js wd[i]=((Yf*)s.b)[ix[i]]U m=y6((VI)(sc>th))&~y6(wd<<(31-(sl&31)));VB pb;Zz&pb,P8[m],8);VI pv=Yt(pb,VI);VF a=Yg(sc,pv);VI b=Yg(sl|S(q<<9),pv);Zz os+o,&a,Kf;Zz oi+o,&b,Kf;o+=__builtin_popcount(m);}Z o;}E att=0;;att++,q4*=2){Y7 wf=n*20<zx||att>4?-1e20f:Q5-q4;dj.Xd(Zm(K+1)*(K+16)*3+64);F*lp=dj.Ve;lp+=(-Qw)lp/4)&7;R c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Y7 w2=wf-mb[c];Zu E2{F k;S r;}e[Ke U m=0;Hn*nz=(Uv)nt;if(mk[c]>w2)Lf+nz[i]E z=y6((VI)(y>I w2,-1e25f)));z;z&=z-1 J r=Vh(z);e[m++]={y[r],i*8+r};}Xc m>24)sort(e,e+m,[](H E2&a,H E2&b){Z a.k>b.k;});Ys R a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Kw<m;a+=8,lp+=24)Js{Yh u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Js lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 T n*20<zx){q4=60;Yw}pw Um;Kd os[1024];Zf D oi[1024]V0 q=xu/2;q<n;q+=xu P z7[q]<=NO Wg m=fd(q,wf,os,oi);Z6<m;Xx pw.Z3 os W4;}for(Zm q=xu/2;q<mq Y9;q+=xu)if(mq[q].sc>wf)pw.Z3 mq[q].sc);Zm rk=zx/xu;if(pw Y9>rk+1){Qo+rk,Vt;f9=pw[rk];q4=I 4.,1.3*(Q5-f9)+1);Yw}if(wf<=-1e19f){q4=60;Yw}}H Zm sx=2*Zm(zx)+64*(K+16)+1024;if(cs Y9<sx)cs.Xd(sx),ci.Xd(sx);Zm nc=0;O yg=[&]Qw to){pw.Xt cs.Zy,cs.Zy+nc);Qo+to,Vt;f9=pw[to];Zm m=0 V0 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f9;}nc=m;}Qm<n;q++P z7[q]>NO)nc+=fd(q,f9,&cs[nc],&ci[nc]Jx J7);}Hy&x:mq)if(x.sc>f9){cs[nc]=x.sc;ci[nc++]=x.id;if(J7)T nc>1.25*zx+64)yg(zx);e7+=nc X!nc){qm=-1;Z Qc lg=8;Vk(1u<<lg)<nc*2)lg++;f6.Xt 1u<<lg,0);nx.Xd(nc);hk.Xd(nc);sk.Xd(nc);D m=0;Y7 t8=e9;F mx=NO V0 c=0;c<nc;c++){H D id=ci[c],r=id&511;Ky[id>>9];Yf j=ag[r]X pc[r]){Zn z Yr Xj)z|=pm[r][Jv z)M}Qh>&t=nx[m]E Xj)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];Zf H Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jw,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;R Xj)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jw;D x=h>>(64-lg),tg=h&255;Y7 v=s.v+LS[s.zr*LK+r]-cc*Q9*s.c7-t8;S at=-1 Zg;f6[x];x=(x+1)&((1u<<lg)-1)P(f6[x]&255)!=tg)M D i=(f6[x]>>8)-1;H Qh>&o=nx[i];Yh e=o.zr==S(r)E Xj)e&=o.b[w]==t.b[w]X e){at=i;Yw}Xc at>=0){sw++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=I mx,v);M}t.v=v;t.c7=s.c7+qR[j];t.qf=s.qf-Q9;t.zr=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=I mx,v);f6[x]=++m<<8|tg T!m){qm=-1;Z;}x7=.7*x7+.3*L.75,1-Y(m)/nc)X m>1.1*W+64){pw.Xt sk.Zy,sk.Zy+m);Qo+W,Vt;F c=pw[W];D o=0 Zg D Zr<m;Xx if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bg+=m;nx.Xd(m);uq[k].Xt hk.Zy,hk.Zy+m);e9=mx;xr.Uh(nx)E j:G.kc[k])if(ca[G.Uc==j)ca[G.Le c=G.Zt;ca[c]=j;ba(LS+c*LK,L1[j],ag,K)T bj[k]Wq a=Ym;bi<WN>(G,k,xr);a=Ym-a;dn+=a;rs+=a;rw+=N-k-1;}}c2<WN>(xr);}Kr>Zx bi(xt&G,Jj,Zl<Qh>>&xr){Yf K=G.K;K5.mu,Ts=G.qO[Va;Y7*K6,*be=G.be+k*G.KS;Kd dl Xh U rc Xh;Y0(rc,512,-1)U2 if(Qk<=k&&Jp>k)rc[G.Uc=j;R Vr++)dl[r]=rc[r]<0?0:ln[r]-ly[r]+e5*F(G.xv*(G.t7[rc[r]]+G.rp[rc[r]]));Uw sc(xr Y9);F Q5=NO Qm<xr Y9;q++Kj&s=xr[q];F x=s.v-cc*(s.c7-Ts)*s.qf+wbe*log(be[s.zr]+1e-30f)E e=Hh=s.b[e];b;b&=b-1)x+=dl[e*64+Vy(b)];sc[q]=x;Q5=I Q5,x)Jk rx=0;Kd fi Xh;Ut(fi,V9 fi);Ut(G.vg,V9 G.vg);G.t0=0 Qm<xr Y9;q++Wq w=jy*(sc[q]-Q5)X w<-12)M w=exp(w)Hq&s=xr[q];rx+=w;G.vg[s.zr]+=
w;G.t0+=w*s.c7;R e=Hh=s.b[e];b;b&=b-1)fi[e*64+Vy(b)]+=w;}R Vr++)G.vg[r]/=rx;G.t0/=rx;Y0(G.zx,N,1.)U2 if(Jp<=k)G.Kp=0;X2 Qk<=k)G.Kp=I 0.,1-fi[G.Uc/rx);G.k0=k;G.nh=Ww dt=G.t0-G.qO[Va E m=Vi;m<=N;m++)G.qO[m]+=dt*Y(N-m)/(N-k-1.);G.dh(RR,RS,RT,ka);vx(G,Vi);}Kr>Zx c2(Zl<Qh>>&xr){Yq>id(xr Y9)V0 Zr<id Y9;Xx id[i]=i;S kp=min<S>(id Y9,60);X3(id.Zy,id.Zy+kp-1,id.Qe,[&]Yz{Z xr[a].v>xr[b].v;});qm=vh=-1;R q=0;q<kp;q++){Yq>r(N);D c=id[q]E k=N;k--;){D x=uq[k][c];r[k]=x&511;c=x>>9 Jk g=0,e=0,t=0,co=jl;R Z5{Jl)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x8[r[k]];t+=qR[r[k]]Jk f=(jr+g)/(jr+100.*(Ue))*100*exp(-co*qw-Ho*e)X f>vh)vh=f,jb=r,dk=g;if(co<=qQ&&f>qm)qm=f,dm=r;}}Zx go(xt&G,S W){G.K<=128?eh<2>(G,W):G.K<=256?eh<4>(G,W):eh<8>(G,W);}};Xe KMX=.3;Zf xt gd;Zf su bm;Wn rd(qc&xr,Y k9 Wq warm=tt;tt=0;Yq>p(N);Xa)p[i]=i;sort(p.Zy,p.Qe,[](W3 b J x=lo[a]+hi[a],y=lo[b]+hi[b]W1 x<y||(x==y&&a<b);});gd.q3(1/(jr+88.*(Ue))Jx gd.K>(gd.pr.Xl?KMX+.2:KMX)*N)A bm.jc();gd.t9(p.Ve)C Q5=-1;H4<6;z8++P z8){gd.t9(bm.jb.Ve);gd.k0=-1;Y0(gd.zx,N,1.);gd.bd(1/(jr+bm.dk));}gd.bc(20);gd.dh(z8?3:6,12,8,.6);bm.k9=z8?k9:0;R w=z8?30000:100;;w*=10){bm.go(gd,w)X!bm.jb.Xl||w>3000)Yw}if(bm.jb.Xl)Yw if(bm.qm>Q5){Q5=bm.qm;xr.jc(bm.dm);qu(xr)T(z8&&Q5>0)||Ym>k9)Yw if(bm.qm<0)gd.mu*=1.5;}bm.uq Um X Q5>0)tt=warm;Z Q5>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xy TL=atof(envs("ROUTE_TL","4.75"));RNG zg(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fj();N U0;L0=ze();qQ=ze();Qv.Xd(N);qR.Xd(N);x8.Xd(N);ds.Xd(N);jr=0;Xa){Qv[i]=wv();qR[i]=ze();x8[i]=ze();ds[i]=ze();jr+=Qv[i];jl+=x8[i]*L0+qR[i]*ds[i];}SR.Xt(Zm)N*N,0)J8=L vm(),100000u)J8|=L vm(),1000u)<<17;S qP U0;xx.Xt N,{});kh.Xt N,{})E e=0;e<qP;e++U1 U0-1,v U0-1;xx[u].Z3 v);kh[v].Z3 u);}lo.Xd(N);hi.Xd(N);Xa){lo[i]U0-1;hi[i]U0-1;}qB=jr+100.0*(Ue);qw=Ug/Q7)qQ;j2();Xa)yl[i]={S(qR W4,Qu}C wg Yr a=0;a<N;a++Wq m Yr b=0;b<N;b++)m=I m,sv(K7);wg+=m;}v0=I Ug,jr+0.7*wg)Ka Wx)Ki=(Jg);ga=.15;u0();jm(Ug/v0);z5();Yq>c8=ko([](S,Kt uv(v);}Jx c8.Xl||!z3(c8)){Zl<Wv>ni(N,0);c8 Um;fk(ni,0,&c8)T!z3(c8))Z 1;qc xr;xr.jc(c8);qu(xr)X N>=2 P N>=12&&!rd(xr,TL*.5))for(;xr.zb>qQ&&Ym<TL*.9;){qc a=xr;uf(a,zg,L TL*.96,Ym+TL*.065)Jx a.zb<xr.zb)xr=a;}{S vi=0;U7)vi+=hi[i]-lo[i];zy.x0=vi>.26*N*N&&qP<2*N;Y va=N>=150&&vi>.22*N*N&&qP<3*N?.95:.95;cn(xr,zg,TL*(N<50?.962:va),.7);xr=W5?xr:xn;if(N>=50&&!W5 Wq tm=Ym X fh.n)fh.ul(xr,L TL*.985,tm+TL*0.05));}}qc s=W5?xr:xn;t6(s,TL*0.994)X!W5&&Ym<TL){s=xn;t6(s,TL);}}We&kc=(!W5&&z3(xn.p)&&xy(xn.p)<=qQ)?xn.p:xr.p;string e3;R Z5{e3+=to_string(kc[z2?Ue-k:k]+1);e3+=Vi<N?' ':'\n';}fputs(e3.c_str(),stdout)W1 0;}
