#include <bits/stdc++.h>
#pragma GCC optimize("O1")
#define HX _Pragma("GCC optimize(\"O3\")")
#define LX _Pragma("GCC optimize(\"O1\")")
#define CW __attribute__((__optimize__("O1"),__noinline__))
#define OX __attribute__((__optimize__("O3")))
using namespace std;using ll=long long;static chrono::steady_clock::time_point T_START;static clock_t CPU_START;static bool CPU_BUDGET=false;typedef int VI __attribute__((vector_size(32)));typedef unsigned VU __attribute__((vector_size(32)));typedef float VF __attribute__((vector_size(32)));typedef short VH __attribute__((vector_size(32)));typedef long long VL __attribute__((vector_size(32)));typedef short VS __attribute__((vector_size(16)));typedef unsigned char VB __attribute__((vector_size(8)));typedef int VX __attribute__((vector_size(32),aligned(4)));
#define AL __attribute__((always_inline))
#define AI AL static inline
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
AI VI q8(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI kv(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned wl(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nl(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}static unsigned long long CT[10],T0_;
#define TK(i) {auto q_=__builtin_ia32_rdtsc();CT[i]+=q_-T0_;T0_=q_;}
#define R for(int
#define Y double
#define S int
#define Z return
#define P const
#define O static
#define Zg ;for(
#define B continue;
#define E float
#define Zj uint32_t
#define C unsigned
#define Zl vector
#define Zm uint64_t
#define Zn size_t
#define Zo false;
#define Zp j=0;j<N;j++)
#define X ;if(
#define Zr i=0;i
#define Q [505]
#define Zt qj[j]
#define F s.p
#define A auto
#define Zw memcpy(
#define Zx struct
#define Zy void
#define Zz begin()
#define Z0 j=0;j<N;
#define Z1 inline
#define Z2 u=0;u<N;u++)
#define Z3 push_back(
#define Z4 qc&s
#define Z5 bool
#define M Z Zo
#define Z7 R Zr
#define Z8 R k=0;k
#define J ){S
#define Ya P Z4,P qv&m
#define Yb Z4,P qv&m
#define Yc P Z4
#define Yd R k
#define Ye Z true;
#define Yf S a=m.a,b=m.b,c
#define H ;R
#define Yh __builtin_shuffle
#define Yi s.PO
#define Yj s.q1
#define Yk -numeric_limits<Y>::infinity()
#define Yl (VF*)
#define Ym alignas(32
#define Yn s.PP
#define L ){if(
#define Yp Zl<S
#define Yq 524287)
#define Yr else
#define Ys (S a,S b)
#define Yt __builtin_convertvector
#define Yu elapsed()
#define Yv =0;R
#define Yw P S
#define Yx (S a,S b
#define Yy O constexpr
#define Yz a=m.a,b=m.b,c
#define Y0 break;
#define Y1 sizeof
#define Y2 fill_n
#define Y3 O Z1
#define I min(
#define U ;S
#define D ;}if(
#define V max(
#define Y8 .size()
#define Y9 Z7<N;i++
#define Xa }if(
#define Xb [&](S
#define Xc P E
#define Xd resize
#define Xe int16_t
#define Xf O Y
#define Xg r.qh
#define Xh O Zy
#define Xi >>19)
#define Xj [512]
#define Xk ;Z8<N;k++
#define Xl w=0;w<WN;w++
#define Xm O S
#define Xn F[k]
#define Xo Z7<n;i++
#define Xp 131071)
#define Xq empty()
#define Xr s.at
#define Xs short
#define Xt qg.qm
#define Xu .001*s.qn
#define T ;Y
#define Xw assign(
#define Xx clamp(
#define Xy second
#define Xz s,m)
#define X0 Y z4,Y qf,Y
#define X1 &65535
#define X2 Yr if(
#define X3 P Y
#define X4 copy_n
#define X5 m.c
#define X6 Yj[v]
#define X7 while(
#define X8 nth_element
#define X9 u][v]
#define Va Y qf,Y qa
#define Vb qg.qr[u]
#define Vc IN[IP]
#define W m.a
#define Ve F[i]
#define Vf s,m
#define Vg k+1]
#define Vh x=F[a],y=F
#define Vi v=0;v<N;
#define Vj uint16_t
#define Vk Xi*.000002
#define Vl Y1(S)
#define Vm *s.qn-0.002*rv
#define Vn data()
#define Vo (S)
#define Vp s.zs
#define Vq template
#define Vr zk.qh
#define Vs i][j]
#define Vt Xb i,S j
#define Vu r=0;r<K;r
#define Vv )H a=0;a<N;
#define Vw ua.end(),greater<E>())
#define Vx m.b
#define Vy zk.qr()
#define Vz m.z9
#define V0 ;k++)
#define V1 R j:vs[k]
#define V2 __builtin_ctzll
#define V3 Y3 Z5
#define V4 *Yl(m
#define V5 .clear()
#define V6 >>32)
#define V7 Zg Zn
#define V8 R j
#define V9 m.dC
#define Ua Yc,RNG
#define Ub qb::qt
#define Uc Yd=a;k
#define Ud Z7<N;++i
#define Ue {0,1,2,3,4,5,6
#define Uf Zt]
#define Ug qr()
#define Uh N-1
#define Ui )B S
#define Uj swap
#define Uk J u
#define Ul X5+1
#define Um j:in[k]
#define Un X7 Vc>='0'&&Vc<='9'
#define Uo Z4,qb&w,RNG&r,X0 qa
#define Up Gi+=m.ph;s.Ei+=m.pk
#define Uq s.zd+=V9;s.Up;s.k5(
#define Ur 1.0
#define Us __builtin_ctz
#define Ut H Zp
#define Uu qf,qa
#define Uv p[k]
#define Uw .001+38*I.01,s.qn)
#define Ux memset
#define Uy i++)
#define Uz P VF*
#define U0 Zl<E>
#define U1 k*KS),
#define U2 ;Z
#define U3 >>17)
#define U4 S((
#define U5 ;}Yr
#define U6 hi[v]
#define U7 Yj[u]
#define U8 qp(s);
#define U9 v:xq[u]
#define Wa ]X v<0)M
#define Wb yh[v][Xg(I nr[v]
#define Wc )B Y
#define Wd lo[v]
#define We zf(0,Uh)
#define Wf F[i-1]
#define Wg P Yp>
#define Wh s.qn
#define Wi s.zd
#define Wj hi[u]
#define Wk x=F[p1],y=F[p2
#define Wl O Z5
#define Wm M S
#define Wn xu.qx
#define Wo Yi[b]-Yi[a]
#define Wp Yn[b]-Yn[a]
#define Wq char
#define Wr >>16
#define Ws ){Y
#define Wt 0;Y
#define Wu ;}Zy
#define Wv R Vi v++
#define Ww =Vo ze()
#define Wx pn[x]+vt[y]
#define Wy (k+1)*G.KS]
#define Wz Uu,q6-1)){jl.wh
#define W0 Ys{Z(a<0||b<0)
#define W1 P Zj qQ=524287u;m.ph=U4 n1&qQ
#define W2 -Yi
#define W3 xy(Vf,1
#define W4 KS)*p;v
#define W5 first
#define W6 R Z2
#define W7 -Yn
#define W8 ;memmove
#define W9 end()
#define Qa qy&&qe
#define Qb Ym)E
#define Qc St<WN
#define Qd lo[u]
#define Qe u,v)
#define Qf R t=0
#define Qg [i])
#define Qh lo[j]
#define Qi V8=0;j
#define Qj s,zk,m
#define Qk R a=0;a
#define Ql V7 q=0;q
#define Qm J p1=W,p2=X5
#define Qn X8(ua.Zz,ua.Zz
#define Qo J Yz=m.j,d=Ul
#define Qp Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qq Xi)-U4 o1 Xi+(o2 Xi+(o3 Xi
#define Qr pk+=U4 t U3+(z U3)-U4 l U3
#define Qs S(x8 Qg,Xe(lo Qg,Xe(hi Qg
#define Qt ;}S
#define Qu pw[Xg(xe)]
#define Qw V 0.,p4.xr-tt)-ts-1.e-12
#define Qx (Zn
#define Qy (Zj)
#define Qz qv&m
#define Q0 m.pk
#define Q1 ;}Y3 Zy
#define Q2 (IN[IP++]-
#define Q3 Vt L i<0||j==N)Z 0.;S
#define Q4 1e-12
#define Q5 top
#define Q6 O Zl
#define Q7 Y3 Y
#define Q8 (Y
#define Q9 Q Q
#define Ja Yy S
#define Jb P VI
#define Jc P{Z
#define Jd x8[j]
#define Je 2*i+1],VI
#define Jf );Q0=U4 n1 Xi+(n2 Xi+(n3
#define Jg ;Z7<K/8;Uy{VF
#define Jh sr(Qe&Xp+((sr(Qe U3<<19
#define Ji zm>=0?zm:vd[Vy&4095]/z4
#define Jj 1ULL<<
#define Jk S k
#define Jl 0;S
#define Jm I 1.,
#define Jn Wh*.001
#define Jo w.qz
#define Jp V0 if(k
#define Jq hi[j]
#define Jr W=a;Vx
#define Js je.p.Xq
#define Jt Z7<8;Uy
#define Ju y==x||y==x+1
#define Jv w]&~s.b[w]X
#define Jw 0xD6E8FEB86659FD93ull
#define Jx )X
#define Jy ==0
#define Jz ++J
#define J0 32)
#define J1 ;}Y
#define J2 ;P Z5
#define J3 +=8){VF
#define J4 w.zh(m)
#define J5 SR[Qx)a*N+b]
#define J6 Ya J Yz=X5,nb=b-a,nd
#define J7 ph+=U4 t&Xp+(z&Xp)-U4
#define J8 nc>2*Zn(zt)+256)yx(zt
#define J9 .002
#define Ka H Z2
#define Kb ;A
#define Kc true;
#define Kd O E
#define Ke 520]
#define Kf Vq<class
#define Kg qd[X9
#define Kh F[c
#define Ki ){A
#define Kj r.Ug
#define Kk qf*qu
#define Kl ra[Uf
#define Km ca[Uf
#define Kn xp::qH
#define Ko 1]:N
#define Kp zt[j]
#define Kq KS)*c
#define Kr Vq<S WN
#define Ks )v->reserve
#define Kt S v){Z
#define Ku Z8<N;++k
#define Kv um+(b-a)
#define Kw P Qc>&s=jc
#define Kx w=0;w<qT;w++
#define Ky a=0,b=0,c=0
#define Kz 56&15)<ps&&na)u=xx[(
#define K0 &](VI q)AL{VI x=q8(qK
#define K1 Q3 x=Ve,y=F[j];C q
#define K2 U2(Wx-(q&Yq*Xu+(q Vk
#define K3 Xc cc=G.xt*qu/G.ki*G
#define K4 ly=&e5[Wy,*ln=&rp[Wy
#define K5 a,b)
#define K6 [n++]
#define K7 ji[u]
#define K8 i,j)
#define K9 (q4&8191)Jy
#define Ha s.zf(W,X5)
#define Hb ++zz){Ud Ws qk=-1e6
#define Hc if(Km==j)Km=qH,rn(Zt
#define Hd 0;e<WN;e++)for(Zm b
#define He v=0;Un)v=v*10+Q2'0'
#define Hf U4 o1&qQ)+(o2&qQ)+(o3
#define Hg M Vz=2;Jr=b;X5=d-1
#define Hh J7 l&Xp+(h&Xp);m.Qr
#define Hi v;Zw&v,p,Y1 v)U2 v;
#define Hj v=vb[u][Xg(J0]X1;if
#define Hk i,J0;a=sj(a)*E(occ
#define Hl Uz l=(Uz)(LS+c*LK),
#define Hm 0.0
#define Hn copy
#define Ho qv m
#define Hp 506]
#define Hq };Zx
#define Hr F[a
#define Hs w.qx
#define Ht for(A
#define Hu &&Xt>=4
#define Hv qS[i]
#define Hw pair<S,S
#define Hx R zz=0;zz
#define Hy vv.x6(s)
#define Hz Z4,qb&w,P
#define H0 qS=Yl(al+U1
#define H1 *qu,-0.5*z3,2.0*z3
#define H2 i=Uh;i>=0;i--Uk=ub
#define H3 E(sv(K8)+d*E(rv(K8
#define H4 if(Kl==j)Kl=qH,Ux(qQ
#define H5 Uf=Kn;V8:G.in[k]J
#define H6 Z7<n8;Uy{VF y=l[i]
#define H7 [i]-pn[j]:qo[Vs-vt
#define H8 ;Zj l=sr(x,v),h=sr
#define H9 sr(y,v);m.Hh+(h U3
#define La s);z2();mt(qe);zp(
Zx RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm Ug{s^=s<<13;s^=s>>7;s^=s<<17;Z s J1 uni(){Z(Ug>>11)*(Ur/9007199254740992.0)Qt qh(S n){Z Vo(((Ug V6*(Zm)Qy n)V6;}};O P Wq*envs(P Wq*k,P Wq*d){P Wq*v=getenv(k)U2 v?v:d;}Q6<Wq>IN;O Zn IP=0;Xh fu(){IN.Xd(1<<22);Zn jh=0 Zg;;L jh==IN Y8)IN.Xd(IN Y8*2);Zn r=fread(IN.Vn+jh,1,IN Y8-jh,stdin)X r==0)Y0 jh+=r;}IN.Xd(jh);IN.Z3 0);}Xh u3(){X7 Vc&&(Vc==' '||Vc=='\n'||Vc=='\r'||Vc=='\t'||Vc=='\v'||Vc=='\f'))IP++;}O ll ze(){u3();ll He)U2 v;}Xf w8(){u3()T He)X Vc=='.'){IP++T f=0.1;Un){v+=Q2'0')*f;f*=0.1;}}Z v;}Xm N;O ll L0,qP;Q6<Y>Qv;Q6<ll>qR,x8,d4;Q6<Zj>SR;Q6<Yp>>xq,km;O Yp>lo,hi;Xf ju,qB;Y3 Zj sr W0?0u:J5;}Q7 sv W0?Hm:Q8)(J5&0x1FFFFu)*0.001;}Q7 rv W0?Hm:Q8)(J5 U3*0.001;}Q7 wx(Y G){Z qB==0?Hm:log(V ju+G,Q4));}Xf qu=Ur;Q7 wy(Y G,Y qn,Y dG L qB==0)Z Hm;if(qn>Ur||ju+G+dG<Ur)Z wx(G+dG)-wx(G)T x=dG*qn;if(x>=0.05||x<=-0.05)Z wx(G+dG)-wx(G)U2 x*(Ur-x*(0.5-x*(Ur/3.0-x*0.25)));}Q7 d5(Y z Ws zc=z>-20.0?z:-20.0;zc=zc<Hm?zc:Hm;int32_t w9=(int32_t)(12102203.0f*(E)zc+1064986823.0f);E r;Zw&r,&w9,Y1 r)T v=z>-20.0?Q8)r:Hm;Z z>=Hm?Ur:v;}Wl xd;O ll jo;O ll jv(Wg&p){ll ctx=0,c=jo;R a:p){c+=x8[a]*ctx;ctx+=qR[a];}Z c;}Xh yy(Wg&p,ll&Gi,ll&Ei){Gi=Ei=0;Z8+1<N V0{Zj v=SR[Qx)Uv*N+p[Vg];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xh d6(Wg&p,Y&G,Y&qH){ll Gi,Ei;yy(p,Gi,Ei);G=(Qp;}Xf d7(Wg&p Ws G,qH;d6(p,G,qH)U2 wx(G)-Q8)jv(p)/Q8)qP-0.002*qH;}Wl zx(Wg&p L(S)p Y8!=N)M Yp>q1(N,-1)Xk L Uv<0||Uv>=N||q1[Uv]!=-1)M q1[Uv]=k;}W6{if(q1[u]<Qd||q1[u]>Wj)M R U9)if(q1[u]>=q1[v])M}Ye}Zx rt{S o,p;Xe e,l;};O rt yz Q;O Yp>ub;Xm kw=0;Q6<Zm>kx,ko;V3 mc Ys{Z(kx[Qx)a*kw+(b>>6)]>>(b&63))&1ULL;}V3 md Ys{P Zm*da=&ko[Qx)a*kw],*ab=&kx[Qx)b*kw]H w=0;w<kw;++w)if(da[w]&ab[w])Ye M}V3 uc Ys{Z a!=b&&!mc(K5&&V lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!md(K5;}CW Xh kd(){Yp>ky(N,0)Ka R U9)ky[v]++;ub V5;Yp>st;W6 if(!ky[u])st.Z3 u);X7!st.Xq Uk=st.back();st.pop_back();ub.Z3 u)H U9)if(--ky[v]Jy)st.Z3 v)Qt qT=(N+63)/64;kw=qT;Zl<Zm>me(Qx)N*qT,0),c8(Qx)N*qT,0)H H2[i]H U9){me[Qx)u*qT+v/64]|=Jj(v%64)H Kx)me[Qx)u*qT+w]|=me[Qx)v*qT+w];}}Y9 J v=ub[i]H u:km[v]){c8[Qx)v*qT+u/64]|=Jj(u%64)H Kx)c8[Qx)v*qT+w]|=c8[Qx)u*qT+w];}}kx=c8;ko=me;A y4=[&](P Zl<Zm>&bs,S u){Yp>vs;R Kx){Zm x=bs[Qx)u*qT+w];X7 x J b=V2(x);vs.Z3 w*64+b);x&=x-1;}}Z vs;}H round=0;round<4;round++){Z5 jw=Zo R H2[i];Yp>d=y4(me,u)X d.Xq)B Yp>hs;R v:d)hs.Z3 U6);sort(hs.Zz,hs.W9)U qk=Wj V7 k=0;k<hs Y8 V0 qk=I qk,hs[k]-Vo(k+1)Jx qk<Wj){Wj=qk;jw=Kc}}Y9 J v=ub[i];Yp>a=y4(c8,v)X a.Xq)B Yp>ls;R u:a)ls.Z3 Qd);sort(ls.rbegin(),ls.rend())U qk=Wd V7 k=0;k<ls Y8 V0 qk=V qk,ls[k]+Vo(k+1)Jx qk>Wd){Wd=qk;jw=Kc}Xa!jw)Y0}}Wl fv(P Zl<Wq>&kz,S q9,Yp>*vs=nullptr){Yp>ky(N,0)Ka if(!kz[u])R U9)ky[v]++;Zl<Yp>>u4(N+1);priority_queue<Hw>,Zl<Hw>>,greater<Hw>>>ud;A y5=Xb v,Jk L Wd<=k)ud.push({U6,v});Yr u4[Wd].Z3 v);}Ka if(!kz[u]&&ky[u]Jy)y5(u,q9);Yd=q9;k<N V0{R v:u4[k])ud.push({U6,v});u4[k]V5 X ud.Xq)M A[h,v]=ud.Q5();ud.pop(Jx h<k)M if(vs)vs->Z3 v)H w:xq[v])if(--ky[w]Jy)y5(w,k+1);}Ye}Kf mf,class d8>O Yp>pd(mf k2,d8 d9){Yp>k3(N),bq(N),vx;Zl<Wq>kz(N)H Vi++v){k3[v]=km[v]Y8;++bq[U6];}Ku J qm=0,mg=k Zg;mg<N;++mg){qm+=bq[mg]X qm>=mg-k+1)Y0}S qk=-1,zo=k?vx.back():-1;Y zl=Yk H Vi++v L kz[v]||k3[v]||Wd>k||U6>mg||U6<k Wc x=k2(zo,v)X x>zl){qk=v;zl=x;}Xa qk<0)Z{};vx.Z3 qk);kz[qk]=1;--bq[hi[qk]]H v:xq[qk])--k3[v];d9(qk);}Z vx;}O Yp>k4(P function<Y(S,S)>&k2){Z pd(k2,[]Vo{});}O Yp>pe(
Wg&fx){Yp>ue(N)Xk)ue[fx[k]]=k;Z k4(Xb,Kt-Q8)ue[v];});}Xf pg=Ur;Q7 wEdge Ys{Z sv(K5-0.002*pg*rv(K5;}Xf u5(Kt qR[v]Jy?1e18:Q8)x8[v]/Q8)qR[v];}HX O Zj qd Q9;Ym)O Xe fy Q Xj;Kd y6;Zx ru{S v;ru(ll x=0):v(S(x)){}operator ll()Jc v;}Hq qc{Yp>p,q1;ru PO[Ke,PP[Ke;Zj zs Xj={}U lw Xj={};ll zd=0,Gi=0,Ei=Wt G=0,qH=0,qn=Ur;Zy k5(){G=(Qp;qn=(ju+G>=Ur)?(Ur/(ju+G)):2.0 Wu xv(Wg&rx){p=rx;q1.Xw N,0);We;zd=jv(p);yy(p,Gi,Ei);k5()Wu zf(S a,S c){Uc<=c V0{q1[Uv]=k;PO[Vg=PO[k]+qR[Uv];PP[Vg=PP[k]+x8[Uv];}Yd=V a-1,0);k<=c V0 u6(k)Wu u6(Jk Uk=Uv U v=k+1<N?p[Vg:N;zs[u]=v<N?Kg:0;lw[u]=fy[X9 J1 qD()Jc wx(G)-Q8)zd*qu-0.002*qH Qt at(Jk)Jc(k<0||k>=N)?-1:Uv;}Hq qv{S z9=0,Ky,ph=0,pk=0,j=0;ll dC=0;};Y3 Zj u7 Ys{Z a<0||b<0?0u:qd[a][b]Q1 zy(Yc,Qz J Yz=X5;S pa=Xr(a-1),x1=Hr],xb=F[b-1],y1=F[b],yc=Kh],nc=Xr(c+1);Zj o1=u7(pa,x1),o2=u7(xb,y1),o3=u7(yc,nc),n1=u7(pa,y1),n2=u7(yc,x1),n3=u7(xb,nc);W1)+(n2&qQ)+(n3&qQ))-Hf&qQ)Jf Qq);ll OA=Wo,PA=Wp,OB=Yi[c+1]W2[b],PB=Yn[c+1]W7[b];V9=OB*PA-OA*PB;}V3 ql(J6=c-b+1;if(nb<=nd){Uc<b V0 R y:xq[Xn]J q=Yj[y]X q>=b&&q<=c)M}}Yr{Yd=b;k<=c V0 R x:km[Xn]J q=Yj[x]X q>=a&&q<b)M}}Ye}V3 vu(J6=c-b+1;Uc<b Jp+nd>hi[Xn])M Yd=b;k<=c Jp-nb<lo[Xn])M Z ql(Xz Q1 u8(Yb J*p=F.Vn+W,x=Vx-W,y=Ul-Vx,t Q X x<y){Zw t,p,Vl*x)W8(p,p+x,Vl*y);Zw p+y,t,Vl*x)U5{Zw t,p+x,Vl*y)W8(p+y,p,Vl*x);Zw p,t,Vl*y);}Ha Q1 vy(Yc,Qz Qm;S Wk],a=Xr(p1-1),b=F[p1+1],c=F[p2-1],d=Xr(p2+1);Zj o1=u7(a,x),o2=u7(x,b),o3=u7(c,y),o4=u7(y,d),n1=u7(a,y),n2=u7(y,b),n3=u7(c,x),n4=u7(x,d);W1)+(n2&qQ)+(n3&qQ)+(n4&qQ))-Hf&qQ)+(o4&qQ)Jf Xi+(n4 Qq+(o4 Xi);ll OM=Yi[p2]W2[p1+1],PM=Yn[p2]W7[p1+1];V9=(qR[y]-qR[x])*PM+qR[y]*x8[x]+OM*x8[x]-qR[x]*x8[y]-OM*x8[y];}V3 xw(Ya Qm,Wk]H z:xq[x]J q=Yj[z]X q>p1&&q<=p2)M}R z:km[y]J q=Yj[z]X q>=p1&&q<p2)M}Ye}V3 jx(Ya Qm,Wk]X hi[x]<p2||lo[y]>p1)M Z xw(Xz Q1 wz(Yb){Uj(F[W],F[X5]);Ha;}Y3 S uf(RNG&zk L N<=1)Z 1;Zm r=Vy;Zj ry=Qy(r V6,rz=Qy r;S lim=(rz<3435973837u)?I Uh,12):(Uh)U2 1+Vo(((Zm)ry*Qy lim)V6;}Q6<Yp>>q7;O Yp>pl,ji;Xf pn Q,vt Q,qo Q9,jj,u9,k6;Xm q6;Xf br Q9,c9;O ll ne Q9;Xm nf Q,mh Q;Xh ya(){W6{S l=0,n=0;ll a Q;Wv)if(u!=v L mc(Qe||U6<=Qd)++l;X2!mc(v,u)&&Wd<Wj)a K6=qR[v]*x8[u]-qR[u]*x8[v];}sort(a,a+n);ll*p=ne[u];p[l]=0;Z8<n;++k)p[l+Vg=p[l+k]+a[k]U x=nf[u]=V l,Qd),y=mh[u]=I l+n,Wj);ll z6=*min_element(p+x,p+y+1);Yd=x;k<=y V0 Uv-=z6;}W6 Wv J l=V nf[u],nf[v]-1),r=I mh[u],mh[v]-1)X l>r){br[X9=1e5;B}A f=Xb k){Z ne[u][k]+ne[v][Vg;};X7 l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yr r=m;}br[X9=qu*f(l);}}Xh jp(Y t){jj=.72;u9=.55;k6=.48;q6=4;R u=0;u<N;++u)R Vi++v)qo[X9=uc(Qe?sv(Qe*t-J9*rv(Qe-c9*br[X9:-1e9;Hx<q6;Hb,Xy=qk;R Z0++j Ws q=zz%2?qo[j]H7[j]X q>qk)Xy=qk,qk=q;X2 q>Xy)Xy=q D qk<-10)qk=0;if(Xy<-10)Xy=qk;Y&x=zz%2?vt[i]:pn[i];x=.55*x+.45*(u9*Xy+(1-u9)*qk);}}}Xh jy(Yc){Hx<2;Hb;R Z0++j L Yj[zz%2?i:j]==1+Yj[zz%2?j:i]Wc q=zz%2?qo[j]H7[j];qk=V q,qk)D qk<-10 Wc&x=zz%2?vt[i]:pn[i];x=(x+qk)*.5;}}}Xh z2(){q7.Xw N,{}Vv++a Ki&jd=q7[a]H b=0;b<N;++b)if(uc(K5)jd.Z3 b)U qm=I 24,S(jd Y8));partial_sort(jd.Zz,jd.Zz+qm,jd.W9,Xb x,S y){Z qo[a][x]-jj*vt[x]>qo[a][y]-jj*vt[y];});jd.Xd(qm);}pl.Xw(Zn)N*24,0);ji.Xw N,0 Vv++a){ji[a]=Vo q7[a]Y8;Hn(q7[a].Zz,q7[a].W9,pl.Zz+Qx)a*24);}}Zx ug{S qr Q[16];C Wq ga Q[16][16],x9 Q[16];Zy vz(){Y9)Qi<qm;j Jz n=0;Z8<qm V0 if(qr[i][k]>=0&&qr[i][k]!=qr[Vs)ga[Vs K6=k;x9[Vs=n;}}S uh(S i,S j,C ui J n=x9[Vs;Z n?ga[Vs[(ui*n)>>8]:j Qt qm=0,qj=Wt kq[16]{};Zy ng(Yc,Y k7 L qm==16 J bt=0,ni=-1,mi=Jl r3[16]{};Z8<Uh
;++k Ki jd=qr[Xn]H j=0;j<16;j++)r3[j]+=jd[j]==F[Vg;}Z7<16;i++L r3[i]>ni)ni=r3[i],bt=i;if(kq[i]<kq[mi])mi=i;}qj=ni*10>=N*9?bt:mi;if(k7<kq[qj])Z;}kq[qj]=k7;Ud)qr[Ve][qj]=Xr(i+1);qj=(qj+1)&15;qm=I qm+1,16);vz();}};O ug qg;Xm zb Q,zg Q;Xm uj Q,xx Q,na;Xm gb,ps;Xf gc,y7;Xh ke(Ua&zk L N<4)Z;Xf ev Q,mj Q;Z7+1<N;++i J a=Ve,b=F[i+1];ev[i]=sv(K5 Vm(K5 U ml Yv j=0;j<Xt;j++)ml+=qg.qr[a][j]==b;uj[a]=ml;ev[i]+=gc*(.001+40*Wh)*ml/16.;mj[i]=ev[i];}na=0;uj[F.back()]Yv Zp if(uj[j]<gb)xx[na++]=j;S gf=((Uh)*58)/100;X8(mj,mj+gf,mj+(Uh))T thr=mj[gf]U q9=0;Ud L i+1==N||ev[i]<thr||i-q9+1>=16||!Vr(16)){Yd=q9;k<=i;++k){zb[Xn]=i-k+1;zg[Xn]=k-q9+1;}q9=i+1;}}}Xm pw Q,xe=0;Xf y8 Q;Xh k8(Yc){O pair<Y,S>xr Q;S n=0;Z8+1<N;++k J a=Xn,b=F[Vg T v=sv(K5 Vm(K5;xr K6={v-V v,y8[a])-k6*vt[b],a};}xe=V 1,I n,N/10));X8(xr,xr+xe-1,xr+n);Z7<xe;++i)pw[i]=xr[i].Xy;}Wl kr(Ua&zk,Qz,C qe=0){Zm r0=Vy;Zj b0=Qy(r0 V6,b1=Qy r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Vo(((Zm)b1*Qy N)V6,y;{Yw xb=Yj[pw[((b1 Wr)*Qy xe)Wr]],msk=-Vo((xe!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yw px=F[x];P Zj cs=I qe?qe:24u,Qy ji[px]);Zm r1=Vy U py=0;if(qe Hu&&(r1 V6<1073741824u J v=qg.qr[px][Vr(Xt)Wa y=X6;}X2!cs||Qy(r1 V6<687194767u)y=Vo(((Zm)Qy r1*Qy N)V6;Yr{Zj k1=1u+Qy(((Zm)Qy r1*cs)V6 U y9=pl[Qx)px*24+Vr(Vo k1)];y=Yj[y9&0xFFFF];py=y9 Wr D Ju)M Zm r2=Vy U r4=(qe||Qy(r2 V6<2576980378u)?I 6,N):N;S kf=1+Vo(((Zm)Qy r2*Qy r4)V6 J2 lt=x<y;Z5 sd=(r2&1ULL)!=0;if(py&&((r2>>40)&3ULL))sd=(py==2)X qe&&((r2>>42)&7ULL)<3ULL J r5=sd?zb[F[y]]:zg[px];kf=r5 Qt a1=sd?x+1:V 0,x-kf+1),b1p=sd?y:x+1,c1=sd?I Uh,y+kf-1):y-1;S b2=sd?I x,y+kf):V y+1,x-kf+1);Vz=0;W=lt?a1:y;Vx=lt?b1p:b2;X5=lt?c1:x;zy(Xz;Ye}if(N>=3&&b1<1073741824u J p1=Vr(N),d=1+uf(zk),p2=p1+d;if(p2>=N)M Vz=1;W=p1;X5=p2;Vx=-1;vy(Xz;Ye}Zj rl=Qy(Vy V6 U jh=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jh=4+Vr(5)U d=uf(zk),i=Vr(N)J2 fw=(Vy&1ULL)!=0;Vz=0;W=fw?i:i-d;Vx=fw?i+jh:i;X5=fw?i+jh+d-1:i+jh-1;if(W<0||Vx<=W||X5<Vx||X5>=N)M zy(Xz;Ye}V3 r6(Ua&zk,Qz,S kk,S uk){Zm r=Vy U x=Vr(N),y X(r&7)<2&&xe)x=Yj[pw[Vr(xe)]]U u=F[x]X(r&24)&&K7)y=Yj[pl[24*u+Vr(1+Vr(I 12,K7)))]X1];X2(r&J0 Hu J v=Vb[Vr(Xt)Wa y=X6 U5 y=Vr(N)X Ju)Wm a=I x+1,y),c=V x+1,y)U p=1+Vr(kk),q=1+Vr(kk)X(r&192)Jy)p=zb[F[y]],q=zg[u]X((r>>12)&15)<(C)uk)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U5 b=a+p,d=c+q;if(a<0||b>=c||d>N)Hg;m.j=c;A bu=Vt J x=Xr(i-1),y=Xr(j-1),v=Xr(i),w=Xr(j)H8(y,w),t=sr(x,w),z=H9);};bu(a,c);bu(b,d);V9=(Yi[d]W2[b])*(Yn[c]W7[a])-(Yn[d]W7[b])*(Yi[c]W2[a]);Ye}V3 ul(Ya Qo;Uc<b V0 R v:xq[Xn])if(X6>=b&&X6<d)M Yd=c;k<d V0 R v:km[Xn])if(X6>=b&&X6<c)M Ye}V3 mm(Ya Qo;Uc<b Jp+d-b>hi[Xn])M Yd=c;k<d Jp+a-c<lo[Xn])Wm xs=d-c-(b-a)X xs)Yd=b;k<c Jp+xs<lo[Xn]||k+xs>hi[Xn])M Z ul(Xz;}Xh w0(Yb Qo;S um Q;A p=F.Vn;Hn(p+a,p+b,um);Hn(p+c,p+d,Kv)W8(p+a+(d-c),p+b,(c-b)*Vl);Hn(um,Kv,p+d-(b-a));Hn(Kv,Kv+(d-c),p+a);s.zf(a,d-1);}V3 jz(Ya){Z Vz==2?mm(Xz:Vz==0?vu(Xz:jx(Xz Q1 xf(Yb L Vz==2)w0(Xz;X2 Vz==0)u8(Xz;Yr wz(Xz;Uq);}Q7 xy(Ya,S mo,Y qf=Ur L mo==0)Z-Q8)V9*qu;X3 v=wy(s.G,Wh,Q8)m.ph*0.001)-qf*Q8)V9*qu-Q8)Q0*2e-6;Z(Wi+V9>qP&&V9>0)?Yk:v;}Xf yb(Ua&zk,S mo Ws v0=Jl nj Yv it=0;it<4000&&nj<600;it++){Ho X!kr(Qj)Wc d=xy(Vf,mo)X d<0&&isfinite(d)){v0+=-d;nj++;}}Z nj?(v0/nj)/0.9:1e-6;}O qc je;Xf kg=Yk;Xh qp(Yc L Wi>qP)Z;Y f=s.qD(Jx f>kg){kg=f;je=s;}}Zx qb{Ja qw=1000000;Z5 z8=Zo S qx=0,qz Q={},qO[Ke,zj Q;Ym)Xe fz[528]{
},f0[528]{},qo[528]{};Zy nk(Yc){Ku J&w=zj[Xn];w=Xx w+(qO[k]?2:-1),4,20);}xv(s);Ku)qz[Vg=qz[k]+qO[k];qx=qz[N];}Xm qt(S v,Jk){Z V{0,Wd-k,k-U6})Wu ks(Yc,Jk J v=Xn;fz[k]=Wd-k;f0[k]=k-U6;qo[k]=zj[v];qO[k]=qo[k]*qt(v,k)Wu xv(Yc){Ku)ks(s,k)Qt zh(P Qz)Jc qx?qz[Ul]-qz[W]:0 Qt yd Yx,S e)P{O P VH id=Ue,7,8,9,10,11,12,13,14,15};VH v0{},bad{}Kb ye=[](P Xe*p)AL{VH Hi}H r=0;r<2;r++){P Xs sh=r?a-b:e-b;Yw to=r?e:b;R i=r?b:a;i<to;i+=16){VH x=ye(fz+i)-sh,y=ye(f0+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<Xs(to-i);bad|=d>8;v0+=d*ye(qo+i)D!nl(bad))Z qw D nl(v0))Z 0;VI t=((VI)v0<<16 Wr)+((VI)v0 Wr)U2 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=Xs __attribute__((__vector_size__(16)));Kf yf>Z5 f1(S xg,S to,S sh,S&q2,yf&xz)P{if(xg>to)Ye S i=xg;O P qF id=Ue,7};qF v0{},nm{}Kb ye=[](P Xe*p){qF Hi}Zg;i<=to;i+=8){qF x=ye(fz+i)-Xs(sh),y=ye(f0+i)+Xs(sh);qF d=x>y?x:y;d=d>nm?d:nm;if(i+7>to)d&=id<=Xs(to-i);qF j2=d>Xs(8)X __builtin_memcmp(&j2,&nm,Y1 j2))M v0+=d*ye(qo+i);}q2+=v0[0]+v0[1]+v0[2]+v0[3]+v0[4]+v0[5]+v0[6]+v0[7]U2!xz(q2);}Kf yf>S xh(Ya,S k9,yf xz)P{if(z8)Z 0;P Yf=X5;if(Vz==2 J j=m.j,d=c+1,z=-k9 X!f1(a,b-1,d-b,z,xz)||!f1(j,c,a-j,z,xz)||!f1(b,j-1,d-j-b+a,z,xz))Z qw;Z z D Vz J Vh[c],u=qt(x,c),v=qt(y,a)X V Qe>8)Z qw;Z qo[a]*u+qo[c]*v-qO[a]-qO[c]D f0[a]+c-b+1>8||fz[b]+b-a>8)Z qw;Yw z=yd(a,b,c+1)U2 z==qw?z:z-k9 Wu jq(Ya,S q2 L z8)Z;Yw bv=qx;qx+=q2;Yw a=W,c=X5;if(Vz==1){ks(s,a);ks(s,c)U5 Uc<=c;++k)ks(s,k)X qx){Yd=bv?a:0;k<=(bv?c:Uh);++k)qz[Vg=qz[k]+qO[k]X bv&&q2)Yd=c+2;k<=N V0 qz[k]+=q2;}}};Xf gg;O X3 un=0.253,gh=1.29,yg=1.16;O X3 r7=2.4;Xh mp(Yc,S u J i=U7,qm=Wt r=1./(Uw)T xr[24],z3=0.002+100.0*Wh;S*jd=pl.Vn+24*u;R v:q7[u]J j=X6,p=Xr(j-1)T u6=sv(Qe Vm(Qe,r8=sv(p,v)Vm(p,v)U dv=Ub(v,i+(i<j)),du=Ub(u,j-(i<j));ll rb,rc;if(i<j){ll om=Yi[j]W2[i+1],pm=Yn[j]W7[i+1];rb=qR[v]*pm-x8[v]*om;rc=om*x8[u]-pm*qR[u]U5{ll om1=Yi[i+1]W2[j+1],pm1=Yn[i+1]W7[j+1],om2=Yi[i]W2[j],pm2=Yn[i]W7[j];rb=om1*x8[v]-pm1*qR[v];rc=qR[u]*pm2-x8[u]*om2 J1 gi=z3*I 0.5,0.06*dv)+Xx 0.65*Y(rb)H1)T gj=z3*I 0.5,0.06*du)+Xx 0.65*Y(rc)H1)U y9=((gi<=gj?2:1)<<16)|v;Y wa=p<0?0:r8-pn[p]T zl=u6-gg*br[X9-k6*wa-(1-k6)*vt[v]*jj-I gi,gj)-z3*(0.25*abs(i-j)/N)X p>=0)zl-=y7*z3*(uj[p]/16.0)X v==q7[u].front())zl+=.35*z3;Y z=u6*r,reg=z-(vt[v]+pn[u])*r,di=abs(i+1-j),r9=r*br[X9 T pu=rc*(r*qu),pv=rb*(r*qu)T va=Xx I pu+.1*du,pv+.1*dv),-1.,3.)T xu=.29*I 8.,.2*I du,dv))-.74*Jm.2*du)-.54*Jm.2*dv)T x0=1.9*z+3.02*reg-1.16*V 0.,reg)-1.18*wa*r-1.37*Jm r9);x0+=xu-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q7[u].front());x0-=gh*(p>=0?uj[p]/16.:0.);x0-=yg*(.39*Xx pu,-1.,3.)+.25*Xx pv,-1.,3.)-.24*Xx I pu,pv),-1.,2.)+.71*va+.51*Xx va,0.,2.));zl=(1.-un)*zl*(r*4.9)+un*x0-r7*(i+1==j)U k=qm++;X7 k&&xr[k-1]<zl){xr[k]=xr[k-1];jd[k]=jd[k-1];--k;}xr[k]=zl;jd[k]=y9;}}Xf j3(Yc Ws v0=Hm;R Vi++v)v0+=abs(Y(qR[v])*Yn[N]-Y(x8[v])*Yi[N])*qu;Z Xx 0.003*N/(v0+0.1),0.45,4.0);}Xm vb Q[32],mr[25][32];Xh ms(S u,C sh J cs=I sh,(C)K7);Z7<32;++i J h=mr[cs][i];vb[u][i]=cs?pl[u*24+h]:u;}}Xh mt(C sh){Z7<=N;Uy qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Ws gk=0,g=Jl j Yv i=1;i<=k;++i)g+=Ur/i;Z7<k;++i){gk+=g/k;g-=Ur/(i+1);X7 j<32&&(j+.5)<32*gk)mr[k][j++]=i;}}R u=0;u<N;++u){ms(u,sh)H Vi++v)Kg=(Jh);}}Xm mv=2,hc=6,mw=3;V3 gl(Ua&zk,Qz){Zm r=Vy U u=U4 Zm(Zj(r))*N)V6 X S(r>>Kz(r Wr X1)*na)Wr];X2(r&3)Jy&&xe)u=pw[((r Wr X1)*xe)Wr]U id=0,x=U7,e=vb[u][(r>>35)&31]U v=e X1;if(U4 r>>47)&7)<mv Hu){id=
((r>>56)*Xt)>>8;v=Vb[id]X v<0||Xr(x+1)==v){id=qg.uh(u,id,(r>>4)&255);v=Vb[id Wa}e=v Qt y=X6 X Ju)M Z5 x4=x<y;Z5 za=((e Wr)&&((r>>40)&3))?Z5(e U3:Z5(r>>42&1)U kf=1+U4(r>>50 X1)*hc)>>14)X U4 r>>43)&7)<mw)kf=za?zb[v]:zg[u];{if(za?(x+S(x4)<Wd-8||x+S(x4)>U6+8):(y-S(x4)<Qd-8||y-S(x4)>Wj+8))M Xa!(e Wr)&&mv>S(r>>47&7)Hu J bw=id;kf=1;if(za){X7 y+kf<N&&qg.qr[F[y+kf-1]][bw]==F[y+kf])++kf U5{X7 x>=kf&&qg.qr[F[x-kf]][bw]==F[x+1-kf])++kf;}}S z=za?y+kf:x+1-kf;S a=W=x4?I x+1,V 0,z)):y;S b=Vx=x4?(za?y:x+1):I x,V y+1,z))U c=x4?V y,I N,z)):x+1;X5=c-1;S i=a?Hr-Ko,j=F[b-1],k=Kh-1],qS=Hr],qO=F[b],qN=c==N?N:Kh];Zj g=qd[i][qO]+qd[j][qN]+qd[k][qS],h=Vp[i]+Vp[j]+Vp[k];m.ph=S(g&Yq-S(h&Yq;Q0=S(g Xi-S(h Xi;V9=(Yi[c]W2[b])*(Wp)-(Yn[c]W7[b])*(Wo);Ye}Xm kt Q[6],xc Q,gm;Xf gn,ja;O Xe jk Q9;Y3 S vc(Yc,S a,S c Uk=Hr-1],v=Kh-1],Vh[c]U2 jk[u][y]+jk[v][x]-jk[u][x]-jk[v][y];}Xh uq(Yc,S u J a=U7+1,n=0,k[6]X a<N)R z=0;z<K7;z Jz b=Yj[pl[24*u+z]X1]U d=abs(b-a)X!b||d<2 Ui v=F[b-1],Vh[b]U qS=Ub(x,b)+Ub(y,a)U qP=Ub(u,b-1)+Ub(v,a-1)U g=vc(s,K5-S(gn*28000*Q8(d)/N+.16*I 9,I qS,qP)))Jx n>=6&&g<=k[5]Ui t=I n,5);X7 t&&k[t-1]<g)k[t]=k[t-1],kt[u][t]=kt[u][t-1],--t;k[t]=g;kt[u][t]=y;n=I 6,n+1);}xc[u]=n;}V3 gp(Ua&r,Qz,S kk,S uk Uk=Xg(N),x=U7+1 X!xc[u]||x>=N)Wm y=Yj[kt[u][Xg(1+Xg(xc[u]))]]X x>y)Uj(x,y)X!x||x+1>=y)Wm Ky,d=Wt qk=-1e99;Qi<gm;j++){Zm w=Kj U i=1+U4(w V6*kk)V6 U k=(w&15)<(C)uk?i:1+U4(w>>8 X1)*kk)Wr)U qS=x-(w&16?i:0),qN=y-(w&16?k:0),qP=qS+i,qO=qN+k X!qS||qS<0||qP>=qN||qO>=N Ui f=w&16?vc(s,qS,qN):vc(s,qP,qO);ll zd=(Yi[qO]W2[qP])*(Yn[qN]W7[qS])-(Yn[qO]W7[qP])*(Yi[qN]W2[qS])T q=f-zd*ja;if(q>qk)qk=q,a=qS,b=qP,c=qN,d=qO,V9=zd D!a)Hg;m.j=c;A jf=Vt J x=Wf,y=F[j-1],v=Ve,w=F[j]H8(y,w),t=sr(x,w),z=H9);};jf(a,c);jf(b,d);Ye}Xf vd[4096];Xm my,mz;V3 fan(Ua&r,Qz,X0 gq,Y&zm){Zm a=Kj,b=Kj U u=U4 Zm(Zj(a))*N)V6 X S(a>>Kz(a Wr X1)*na)Wr];X2!(a&3)&&xe)u=pw[((a Wr X1)*xe)Wr]U i=U7+1,e=vb[u][a>>35&31],v=e X1;if(S(a>>46&7)<mv Hu){v=Vb[(a>>56)*Xt>>8 Wa e=v Qt j=X6 X i==j||i-1==j)M Z5 za=e Wr&&(a>>40&3)?Z5(e U3:Z5(a>>42&1)X za?Ub(v,i-(i>j))>8:Ub(u,j-(i<=j))>8)Wm x=i==N?N:Ve,y=!j?N:F[j-1];ll q=Yi[j]W2[i],p=Yn[j]W7[i]T qK=qu*qf*p,qJ=qu*qf*q;S kf=S(a>>43&7)<mw?(za?zb[v]:zg[u]):1+U4(a>>50)*mz)>>14)U mn=i<j?(za?j+1:0):j+1,mx=i<j?(za?N:i-1):i-1;if(mn>mx)Wm k=za?I mx,j+kf):V mn,i-kf);Zj l=Kg,h=Vp[u]+Vp[y];X3 z3=Jn;Y th=1/z4,qk=Jl m0=-1;Qf;t<my;t Jz w=k+(za?t:-t)X w>mx||w<mn)w=za?mn+t-1:mx-t+1;if(w<mn||w>mx)Y0 S o=w?F[w-Ko,d=w<N?F[w]:N;Zj ge=l+qd[y][d]+qd[o][x],k9=h+Vp[o]U dg=S(ge&Yq-S(k9&Yq,dr=S(ge Xi-S(k9 Xi T xa=vd[b&4095]*th;Y z=gq+dg*z3-dr*2e-6-(Yi[w]W2 Qg*qK+(Yn[w]W7 Qg*qJ+xa;if(z>qk){qk=z;zm=xa;m0=w;m.ph=dg;Q0=dr;Y0}b>>=12 D m0<0)M k=m0;W=I{i,j,k});X5=V{i,j,k})-1;Vx=i+j+k-W-X5-1;V9=(Yi[k]W2 Qg*p-(Yn[k]W7 Qg*q;Ye}Xm ur,pz;Wl hd(Yb,qb&w,Y xa,Va,RNG&r J Yz=Ul;Z5 zr=b-a<c-b;if(I b-a,c-b)>4||c-a<3)M Zm w1[8]={}Kb&jd=zr?ko:kx;A jf=Xb v Ki*p=&jd[kw*v]H z=0;z<kw;z++)w1[z]|=p[z];}U l=zr?b:a,h=zr?c:b;Yd=zr?a:b;k<(zr?b:c)V0 jf(Xn)U p Q,t Q,n=0,f=0;Z5 m1=pz&&Xg(16)<pz;S kh=-1;R d=0;d<h-l;d Jz k=zr?l+d:h-d-1,x=Xn;Z5 m2=w1[x>>6]>>(x&63)&1 X!m2&&m1&&k==kh){m2=Kc jf(x)D m2 L n>=ur)M t K6=x;if(m1&&((zr?zb[x]:zg[x])>1))kh=k+(zr?1:-1)U5 p[a+f++]=x D!n||!f)M if(zr){Hn(F.Zz+a,F.Zz+b,p+a+f);Hn(t,t+n,p+c-n)U5{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hn(F.Zz+b,F.Zz+c,p+a+n)Qt dg=0,de=0,xh=-J4,u=Xr(a-1),v=u;ll po=Yi[a],dc
Yv i=a;i<=c;i Jz x=i==c?Xr(c):p[i],y=Xr(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xp-S(k&Xp;de+=S(j U3-S(k U3;u=x;v=y;if(i==c)Y0 S d=Ub(x,i)X d>8)M xh+=d*w.zj[x];dc+=(po-Yi[Yj[x]])*x8[x];po+=qR[x]D Wi+dc>qP||dg*Xu-de*2e-6-qf*dc*qu+xa<=qa*xh)M Hn(p+a,p+c,F.Zz+a);s.zf(a,c-1);Wi+=dc;s.Gi+=dg;s.Ei+=de;s.k5();w.jq(Vf,xh);Ye}Xf wb[65536],bx,v1;Xm gs,bz;Wl m3(Ua&r,Qz,X0 qa,Y&zm J a=(xe&&Xg(4)Jy)?(Yj[Qu]+1)%N:Xg(N)U jh=I N-a,Xg(16)<bz?zb[Hr]]:1+Xg(gs))U b=a+jh,Vh[b-1],fl=0,fm=N-jh;R i=a;i<b;i++Uk=Ve;fl=V fl,Qd-i+a);fm=I fm,Wj-i+a)H v:km[u])if(X6<a)fl=V fl,X6+1)H U9)if(X6>=b)fm=I fm,X6-jh)D fl>fm)Wm l=Xr(a-1),h=Xr(b)Kb zl=Vt){Zj z=u7(K8 U2 S(z&Yq*Jn-S(z Xi*2.e-6;}T jj=Kk*(Wp),b3=Kk*(Wo)T c0=zl(l,x)+zl(y,h)-zl(l,h)-jj*Yi[a]+b3*Yn[a];C he=Kj X1;Y qM=bx/z4,ss=Jl q1=-1;Y qk=c0+qM*v1*wb[Kj X1]-I 2.e-3,qa*8);Yd=fl;k<=fm+jh;k++L(k>=a&&k<=b)||(k<a?k:k-jh)<fl||(k<a?k:k-jh)>fm Ui i=Xr(k-1),j=Xr(k)T z=zl(i,x)+zl(y,j)-zl(K8-jj*Yi[k]+b3*Yn[k]T nx=wb[(he+k)X1]*qM;if(z+nx>qk)qk=z+nx,q1=k,ss=nx D q1<0)M W=I a,q1);X5=V b,q1)-1;Vx=q1<a?a:b;zy(Xz;zm=V 0.,ss);Ye}Xm nn,yh Q[12],nr Q;Xh zp(){Wv J n=Wt ue[12]Ka{if(qo[X9<-1e6 Wc x=qo[X9-jj*pn[u]U t=I 11,n)X n==12&&x<=ue[11])B X7 t&&x>ue[t-1])ue[t]=ue[t-1],yh[v][t]=yh[v][t-1],t--;ue[t]=x;yh[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xm ve;Xf jr,zu,vf;Xf wc,m4,m5,z7;O array<ll,3>m6[24];Xm q5;Xm np,vg;Xf we;O Vj f3 Q9;Xm b4,m7;Kf qM,class qF>AL Y3 Zy swing(qM*qS,S x,S y,S W5,S Xy){qM t[528];Yw n=x+y,qT=32/Y1(qM)Kb zm=[](qM*to,P qM*xg,S n,qM jf)AL{S i=0;qF v Zg;i+qT<=n;i+=qT){Zw&v,xg+i,J0;v+=jf;Zw to+i,&v,32)D i<n L n>=qT){Zw&v,xg+n-qT,J0;v+=jf;Zw to+n-qT,&v,32)U5 for(;i<n;Uy to[i]=xg[i]+jf;}};zm(t,qS,n,0);zm(qS,t+x,y,W5);zm(qS+y,t,x,Xy)Q1 us(Hz Qz,S q2 L w.z8){xf(Xz;Z;}Yw a=W,x=Vx-a,y=Ul-Vx,n=x+y,e=a+n,q=I x,y)U*p=F.Vn X q<=4){O Jb id=Ue,7};O P VS is=Ue,7}J2 up=x<=y;Yw l=n-q,xg=up?q:-q,W5=up?0:q,cz=a+(up?l:0),hf=up?a:Vx;Yw dO=up?S(Yi[a]W2[Vx]):S(Yi[e]W2[Vx]),dP=up?S(Yn[a]W7[Vx]):S(Yn[e]W7[Vx])U w2[4];Z8<q V0 w2[k]=p[hf+k]U*P TO=(S*)Yi+1,*P TP=(S*)Yn+1;A xs=Xb o)AL{Yw k=a+W5+o;Jb in=id<l-o;P VS is2=is<Xs(l-o)Kb nq=Xb*qS,S jf)AL{VI v,w;Zw&v,qS+k+xg,J0;Zw&w,qS+k,J0;v=in?v+jf:w;Zw qS+k,&v,J0;}Kb nu=[&](Xe*qS,S jf)AL{VS v,w;Zw&v,qS+k+xg,16);Zw&w,qS+k,16);v=is2?v+Xs(jf):w;Zw qS+k,&v,16)U2 v;};nq(p,0);nq(TO,dO);nq(TP,dP);nu(w.fz,xg);nu(w.f0,-xg);nu(w.qo,0);}X up)R o=0;o<l;o+=8)xs(o);Yr R o=(l-1)&~7;o>=0;o-=8)xs(o)U uo=TO[cz-1],up2=TP[cz-1];Z8<q V0{Yw v=w2[k],z=cz+k;P A&f=yz[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fz[z]=f.e-z;w.f0[z]=z-f.l;w.qo[z]=w.zj[v];}Uc<e V0 Yj[Uv]=k U5{S*z=p+a,t Q X x<y){Zw t,z,Vl*x)W8(z,z+x,Vl*y);Zw z+y,t,Vl*x)U5{Zw t,z+x,Vl*y)W8(z+y,z,Vl*x);Zw z,t,Vl*y);}ll o=Yi[a],r=Yn[a];Uc<e;k Jz v=Uv;A&z=yz[v];X6=k;Yi[Vg=o+=z.o;Yn[Vg=r+=z.p;w.fz[k]=z.e-k;w.f0[k]=k-z.l;w.qo[k]=w.zj[v];}}S bv=Hs;Hs+=q2;if(bv||Hs J q9=bv?Jo[a]:0;Uc<e;k+=8){VS u,v,c;Zw&u,w.fz+k,16);Zw&v,w.f0+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yt(u,VI);Zw w.qO+k,&d,J0;}Uc<e V0 Jo[Vg=q9+=w.qO[k]X Hs L!bv)fill(Jo+1,Jo+a+1,0)X!bv)fill(Jo+e+1,Jo+N+1,q9);X2 q2)Yd=e+1;k<=N V0 Jo[k]+=q2;}Xa W)s.u6(W-1);s.u6(W+y-1);s.u6(X5);Uq);}Zx v2{S yl Q[16],qj=0;Z5 xx=Zo Zy x5(){W6 Y2(yl[u],16,-1)Ka Qf;t<Xt;t Jz v=Vb[t]X v>=0)yl[v][t]=u;}}Zx nv{S i,j,k;}U gt(Yc,S g,nv*hg,S c2 L!xx||Xt<4)Z 0;Yw u=F[g-1],v=F[g]U m=0,l=0,r=0,k9[4],vs[4],t=qj;A nw=Vt,Jk L i<j?(k<i||k>j):(k>j&&k<i))hg[m++]={i,j,k};}
X++qj>=Xt)qj=0;A jf=Vt,S t J a=Wf,b=F[j]U h=i-1,k=j+1;h=V 0,i-zg[a]),k=I N,j+zb[b]);nw(i,j,k);nw(i,j,h);};constexpr S w3=2;R z=0;z<Xt;z++){t=(t+1==Xt?0:t+1)U a=yl[v][t],b=Vb[t]X a==u||b==v Ui i=a==-1?-1:Yj[a]+1,j=b==-1?-1:Yj[b]X i==-1&&j==-1)B Z5 p=l<w3&&a!=-1&&i!=g+1,q=r<w3&&b!=-1&&j+1!=g;R x=0;x<l;x++)if(k9[x]==a)p=Zo R x=0;x<r;x++)if(vs[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nw(g,j,i)X p){k9[l++]=a;jf(i,g,t)D q){vs[r++]=b;jf(g,j,t)D l>=w3&&r>=w3)Y0}Z m;}}zv;Zx Tide{S at=2048;Vj gu[32768]U x5(ll c,ll g,ll e)P{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Z5 m8(Ya,Y j4)Jc Vj(at-gu[x5(Wi+V9,s.Gi+m.ph,s.Ei+Q0)])<=32 Wu x6(Yc){gu[x5(Wi,s.Gi,s.Ei)]=++at;}}vv;Xm vh[24][3],b5[24][3];Zx hh{Y zi=0,ym=0,kl,ki,j5,z6=0,rr[Hp,bb[Hp;E rf[Hp,bf[Hp;Zy xv(){zi=0 Wu jq(Yc,Y q0){kl=Xu;ki=Uw T x7 Q;X4(pn,N,rr);X4(vt,N,bb);rr[N]=bb[N]=-1e9;Z8<Uh;k++Uk=Xn,v=F[Vg;C e=Vp[u];x7[k]=pn[u]+vt[v]-(e&Yq*kl+(e Vk Qt x=Uh-V 1,N/J0;X8(x7,x7+x,x7+Uh)T h=x7[x]+.035*ki X!z6)z6=h;Yr z6+=.22*(h-z6);ym=V.03*ki,z6);zi=.855;zi*=Xx.958-q0,0.,.16)*6.25;j5=.70*ki;R u=0;u<=N;u++)rf[u]=E(rr[u]-ym),bf[u]=E(bb[u]);}Z1 E c3(S u,S v,Zj e)P{Y z=rr[u]+bb[v]-(e&Yq*kl+(e Vk;Z E(zi*Xx z-ym,0.,j5));}Z1 Y wf(S x,S y,S z,S qS,S qP,S qN,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Jc c3(x,qP,e)+c3(y,qN,f)+c3(z,qS,g)-c3(x,qS,h)-c3(y,qP,i)-c3(z,qN,j);}Z1 Y jf(Ya)P{if(!zi||Vz)Z 0.;Yf=X5;S x=a?Hr-Ko,y=F[b-1],z=Kh],qS=Hr],qP=F[b],qN=c+1<N?Kh+Ko;Z wf(x,y,z,qS,qP,qN,qd[x][qP],qd[y][qN],qd[z][qS],Vp[x],Vp[y],Vp[z]);}}z5;Xh ut(Z4){X3 es=29000/(Wh*100+J9);y6=1/es;Xc sf=Xu*es,rf=2e-6*es,st=z5.zi,li=z5.j5*es;Y9){Xc a=st?z5.rf[i]*es:0;E b Xj Ut b[j]=st?a+z5.bf[j]*E(es):0;P Zj*q=qd[i];Xe*o=fy[i]Ut{E v=S(q[j]&Yq*sf-S(q[j]Xi*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;o[j]=Xs(S(v+st*z+4e4f+.5f)-40000);}o[N]=0;}Y2(fy[N],512,0);s.We;}Zx b6{Zx Way{C Xs a,b;Hq hj{Way fn[2];};hj gv Q9;Zx wg{Xs i,j,x,y;};wg x6(Ya,S g J l=W,c=Vx,h=Ul;S zh=g==l?h:g==c?l:c,gw=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xr(zh-1),y=Xr(gw)U2{(Xs)a,(Xs)b,(Xs)x,(Xs)y}Wu wh(wg u L xd)Uj(u.i,u.j),Uj(u.x,u.y)Kb&h=gv[u.i][u.j]U n=2;Jk=0;X7 k<n-1&&(h.fn[k].a!=u.x+2||h.fn[k].b!=u.y+2))k++Zg;k;k--)h.fn[k]=h.fn[k-1];h.fn[0]={(C Xs)(u.x+2),(C Xs)(u.y+2)}Qt f4(Yc,S g,v2::nv*c2,S tc J a=F[g-1],b=F[g]Kb&h=xd?gv[b][a]:gv[a][b]U n=2;R v=0;v<n;v++Ki q=h.fn[v]X!q.a)Y0 S x=q.a-2,y=q.b-2;if(xd)Uj(x,y)U i=x<0?0:Yj[x]+1,j=y<0?N:Yj[y]X i==g||j==g)B A jf=Xb p,S q,Jk L p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;if(k==q||k==p)Z;c2[tc++]={p,q,k};}X j<N)jf(g,j,i);X2 i>0)jf(i,g,j);}Z tc;}}jl;Ja MSZ=65536;Zx Memo{Zx Cell{Vj xr,hl;E j6;}gx[MSZ];C hn(Ya){C x=F[W]*509+F[Vx],y=F[X5]*509+F[Vx-1];C z=(Xr(W-1)+1)*509+Xr(Ul)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gy;Yy E m9=1e-5f;Xm js;Wl ku;Ja gz=5;Wl zw(Hz Qz,Y j6,Va,S q6 L q6==q5)ku=false,js=8;C x5=gy.hn(Xz;A&f5=gy.gx[x5/(65536/MSZ)Wr];P Vj g0=x5;E ny=j6;if(f5.xr==g0&&Vj(vv.at-f5.hl)<1024&&j6<=f5.j6+.024*z7)Wm k9=J4;m6[q6]={Wi,s.Gi,s.Ei}Kb no=[]Vo{M}U v=w.xh(Vf,k9,no)X v==w.qw)M us(s,w,m,v);j6-=v*qa;S n0[3]={W,W+Ul-Vx,Ul}U g=-1;Y rd=1e5;A wi=Xb k L k<=0||k>=N)Z;S x=F[k-1],y=Xn;Zj e=Vp[x]T z=(e&Yq*Xu-J9*((e Xi*.001)-pn[x]-vt[y]X z<rd)g=k,rd=z;}H t=0;t<3;t Jz k=n0[t];wi(k);vh[q6][t]=Xr(k-1);b5[q6][t]=Xr(k);}Yd=q6+1;k<=q5 V0 Qi<3;j Jz x=vh[k][j]X x>=
0&&Xr(Yj[x]+1)==b5[k][j])wi(Yj[x]+1)D g>0 Uk=F[g-1],v=F[g]U j5=I K7,m7)U n=I nn,nr[v])T qk=q6?-zu:0.,yo=Wt j7=q6?-zu-m4*z7:0.;Y wj=q6?m5*z7:0.;qv uu,vi;S g1=N,g3=N J2 p3=q6&&!ku;Y Xy=qk,kj=0.;S uv=j5+n;S ta=uv?b4:0;__builtin_prefetch(xd?&jl.gv[v][u]:&jl.gv[X9);v2::nv x9[64]U tc=zv.gt(s,g,x9,gz);tc=jl.f4(s,g,x9,tc);Ym)Xm ci[136],cj[136],ck[136]U ns=0;Yw*qK=F.Vn,*qJ=Yj.Vn;P ru*TO=Yi,*TP=Yn;R t=tc;t--;Ki&o=x9[t]X o.i==o.j||o.i==o.j+1)B ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k D ta J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]H z0=0;z0<uv;z0 Jz z=j5==n?(z0>>1)+((z0&1)?j5:0):z0,i=g,j=g;if(z<j5)j=qJ[pl[u*24+z]X1];Yr i=qJ[yh[v][z-j5]]+1 J2 in=i>j;Yw a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U4 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qf,z=0,kf=1;t<ta;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-kf);ck[ns+1]=I h1[z],k1[z]+kf);ns+=use[z]X++z==uv)z=0,++kf;}}R t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Xc sf=y6,cf=Kk,pf=qa,rm=j6;Yw*lk=s.lw;P Xe*jn=fy[0]Kb c4=[](VI x)AL{Z Yt(x,VF);}Kb tb=[K0,q-(q>0?(VI){}+1:(VI){}))U2 q==0?(VI){}+N:x;}Kb yp=[K0,q+(q==N))U2 q==N?(VI){}+N:x;};Ym)Kd wk[136];O C Wq zz[17];Xc rd=E(j7)-m9;Qf;t<ns;t+=8){Jb qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),re=qE<qI?qE:qI,ho=qE+qI-re,qG=re<K?re:K,qO=ho>K?ho:K,qN=qE+qI+K-qG-qO;VI ok=(K!=re)&(K!=ho)&~((qG==W)&(qO==Ul)&(qN==n0[1])Jx!w.z8)ok&=(kv(w.f0,qG)+qO-qN<=8)&(kv(w.fz,qN)+qN-qG<=8)X!wl(ok)){zz[t>>3]=0;B}Jb x1=tb(qE),y1=yp(qE),x2=tb(qI),y2=yp(qI),x3=tb(K),y3=yp(K);Jb f=kv(jn,(x1<<9)+y2)+kv(jn,(x2<<9)+y3)+kv(jn,(x3<<9)+y1)-q8(lk,x1)-q8(lk,x2)-q8(lk,x3);Jb po=q8(TO,qE),pp=q8(TP,qE);VF f6=rm+c4(f)*sf-(c4(q8(TO,K)-po)*c4(q8(TP,qI)-pp)-c4(q8(TP,K)-pp)*c4(q8(TO,qI)-po))*cf;if(Hs)f6+=pf*c4(q8(Jo,qO)-q8(Jo,qG));*Yl(wk+t)=f6;zz[t>>3]=wl(ok&(f6>rd));}Qf;t<ns;t+=8){for(C f=zz[t>>3];f;f&=f-1 L wk[t+Us(f)]<=E(j7)-m9)B Yw q=t+Us(f),i=ci[q],j=cj[q],k=ck[q],a=I K8,b=V K8,qG=I a,k),qO=V b,k),qN=a+b+k-qG-qO;Yw xi=i?qK[i-Ko,yi=i<N?qK[i]:N,xj=j?qK[j-Ko,yj=qK[j],xk=k?qK[k-Ko,yk=k<N?qK[k]:N;P ll po=TO[i],pp=TP[i];qv h;h.a=qG;h.b=qN;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],qS=e1+e2+e3,qA=Vp[xi]+Vp[xj]+Vp[xk];h.ph=S(qS&Yq-S(qA&Yq;h.pk=S(qS Xi-S(qA Xi T f6=j6+h.ph*Xu-.000002*h.pk-h.dC*Kk;S d=w.zh(h)T b7=0;if(z5.zi L f6+qa*d+.72*z7<=j7)B f6+=b7=z5.wf(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vp[xi],Vp[xj],Vp[xk])D f6+qa*d<=j7 Ui p=w.xh(s,h,d,Xb z){Z f6<=qa*z+j7;}Jx p==w.qw||f6<=qa*p+j7 Wc f7=j6+xy(s,h,1,qf)+b7;Y j4=f7-qa*p;if(j4<=j7)B array<ll,3>xr{Wi+h.dC,s.Gi+h.ph,s.Ei+h.pk}U ix=q6;X7 ix<=q5&&m6[ix]!=xr)ix++X ix<=q5)B if(j4>0 L vv.m8(s,h,j4)||!ql(s,h))B A b8=jl.x6(s,h,g)X q6&&js){--js;if(zw(s,w,h,p*qa,Wz(b8);Ye}}jl.wh(b8);us(s,w,h,p);Ye}{A n5=Xb x,S y,Zj e L x==N||y==N)Z 0.;Y q=Wx U2 q-(e&Yq*Xu+J9*((e Xi*.001);}T c2=V{n5(xi,yj,e1),n5(xj,yk,e2),n5(xk,yi,e3)});j4+=I wj,wc*c2)X j4<=(p3?Xy:qk)Ui x=qK[qG],y=qK[qO-1]X Vj(np-f3[x][y])<vg)j4-=we*z7;if(j4<=(p3?Xy:qk)||!ql(s,h))B if(j4>qk L p3)vi=uu,Xy=qk,kj=yo;qk=j4;uu=h;yo=f7;g1=x;g3=y;}X2 h.a!=uu.a||h.b!=uu.b||h.c!=uu.c){vi=h;Xy=j4;kj=f7;}j7=V j7,(p3?Xy:qk)-wj);}}Xa uu.b){b6::wg fn=jl.x6(s,uu,g)X zw(s,w,uu,yo,Wz(fn);Ye}f3[g1][g3]=np;if(vi.b&&!ku){ku=Kc b6::wg fn=jl.x6(s,vi,g)X zw(s,w,vi,kj,Wz(fn);Ye}}}}qv n6;n6.a=W;n6.c=X5;n6.b=n0[1];n6.dC=-V9;n6.ph=-m.ph;n6.pk=-Q0;us(s,w,n6,-v);f5={g0,Vj(vv.at),ny};M}Zx td{S w4=0,n Q,zo Q;Zy jq(Yc){++
w4 Xk Uk=Xn,v=Xr(k+1)X n[u]&&zo[u]==v)n[u]++;Yr n[u]=1,zo[u]=v;}}Y zi Ys Jc n[a]&&zo[a]==b?Jm Y(n[a])/V w4,1)):0.;}}xn;Zx wm{using b9=Zm;Ja qQ=3841,qL=8192,K=12288,qI=4096;Zx Arc{Xs v,kh;Hq db{S hp,qr;Y wk;Hq hq{b9 xr;S te;ll yq;b9 rg;Hq Map{hq v3[qQ+1]U qm=Jl jd[qL]={};Xe W5[4][qI],qr[4][qQ+1];Zy xv(){qm=0;Ux(jd,0,Y1(jd));Ux(W5,0,Y1 W5)Qt qj(b9 x){C g=(x*0x9e3779b97f4a7c15ull)>>(64-13);X7 jd[g]&&v3[jd[g]].xr!=x)g=(g+1)&(qL-1)U2 g Qt jf(b9 x,b9 rg=0 J&i=jd[qj(x)]X!i){i=++qm;v3[i]={x,-1,0,rg}H b=0;b<4;b++Ki&w=W5[b][(rg>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}Z i;}}tf[2];db g4[2][K];Arc tj Q[K];Xe p[qQ]Q;b9 xr Xj,w9[qQ],g0 Q,tk[qQ]U n=Jl size=3840;Y q9=0.283,qr=q9;wm(){RNG r(93979)H z=0;z<512;z++){xr[z]=(Kj&~511ull)|z;if(z<505)g0[z]=Kj&~(b9(qI-1)<<((z&3)*12));}}Zy ng(Yc,Y q0 L q0<qr||n>=size||n>=qQ-1)Z;X4(F.Vn,N,p K6);qr+=(.985-q9)/size Wu uw(Z4,Y j2,S yr=0,Y qf=1.){X4(F.Vn,N,p[n])U r=n+1-yr;Y2(w9,r,0);Y2(tk,r,0);Map*x=tf,*y=tf+1;db*u=g4[0],*v=g4[1];x->xv();x->v3[x->jf(0)].te=0;u[0]={N,-1,0}T kl=Jn;Y qk=Q4;S end=-1,hr=-1;Y zm=0;A w=[&]Ys{Zj h=qd[a][b]U2(h&Yq*kl-(h Vk;}U by[qQ]Xk L!(k&3)&&Yu>j2)Y0 y->xv()H j=0;j<r;j Jz v=p[j+yr][k];w9[j]^=xr[v];tk[j]^=g0[v];by[j]=y->jf(w9[j],tk[j])Qt q=Jl bw=Xn,y7=k?F[k-Ko;zm+=w(y7,bw)W2[k]*x8[bw]*qu*qf;R h=1;h<=x->qm;h++){hq&xg=x->v3[h]X xg.te<0)B R b=0;b<4;b++)R t=y->W5[b][(xg.rg>>(12*b))&(qI-1)];t;t=y->qr[b][t]){b9 q2=xg.xr^y->v3[t].xr;S z=q2&511 X(z&3)!=b||z>=N||q2!=xr[z]||lo[z]>k||hi[z]<k Wc f7=-1e30;S arg Yv i=xg.te;i>=0;i=u[i].qr Ws f=u[i].wk+w(u[i].hp,z)X f>f7)f7=f,arg=i;}f7-=xg.yq*x8[z]*qu*qf;hq&to=y->v3[t];to.yq=xg.yq+qR[z]X q>=K)B tj[k][q]={(Xs)z,(Xs)arg};v[q]={z,to.te,f7};to.te=q;if(t==by[r-1]J zo=k+1<N?F[Vg:N;Y f=f7-zm+w(z,zo)-w(bw,zo)X f>qk)qk=f,end=k,hr=q;}++q;}Xa!q)Y0 Uj(Qe;Uj(x,y)D end<0)Z;A p4=F;Yd=end;k>=0;k--Ki a=tj[k][hr];hr=a.kh;p4[k]=a.v D zx(p4)&&d7(p4)>s.qD()+Q4 L jv(p4)<=qP)s.xv(p4),U8 X2 qf<2.5&&Yu<j2)uw(s,j2,yr,qf==1.?1.5:2.5);}}};O wm fo;Zx Flow{Zm wn Q[8]={};Xe kh Q={},va Q={}U wo=Wt us=1.,ht=1.,ux=1.,uy=-1.;Zy p5(Yc,Y qs J hu=0,jf=0,g5=0 Xk Uk=Xn,v=k==Uh?N:F[Vg;Zm&jd=wn[u][v/64],h=Jj(v&63);hu+=v!=kh[u];jf+=!(jd&h);jd|=h;g5+=I 12,abs(va[u]-k));va[u]=k;kh[u]=v D++wo==1)Z;Y z=hu+.03*N;us+=.2*Q8(hu)/N-us);ht+=.2*(jf/z-ht)T tl=Xx g5/(9.*z)-(1.23-.46*qs),-.55,.55);ux=exp(0.5625*tl)T n7=ht;if(uy<0&&qs<jr&&qs>=.18&&n7<0.07){uy=qs;jr=qs;}}}vw;Zx tn{S ys=1,n9=12,g6=5;S g7=2048,uk=5;Y w5=.35,q9=.28;Zx tq{ll zd;Y xr;S mg,j4,g8,q2;Hq hv{tq a[16]U n,cb;Zy cz(tq q J j=n++;X7 j&&a[j-1].xr<q.xr)a[j]=a[j-1],--j;a[j]=q;}Hq f8{Ho;S hw=0,q2=Wt zl=0,xr=0;};Xf cd(Y amp,C ui,S u,Kt amp*wb[((ui^C(u*509+v))*0x9e3779b9u)Wr];}Z5 ce(Yc,P qb&w,S h,Va,Y xa,Y f9,C ui,f8&p4){hv x4[41],zr[41]U wp[2]={};X3 kl=Jn J2 dd=ju+s.G>=1.;Yw f=F[h-1],t=F[h];C z6=qd[f][t]H za=0;za<2;za Jz n=za?N-h:h;A cg=za?zr:x4;R vj=0;vj<=I n-1,n9);vj Jz i=za?h+vj:h-vj;S u=za?Ve:Wf X Ub(u,h-1+za)>8||(!vj&&ys==2))B A&q=cg[wp[za]];q.n=0;q.cb=u X!vj)q.cz({0,0,h,0,0,0});Yr R jh=1;jh<=I n-vj,g6);jh Jz c=za?i+jh:i-jh;Ho;W=za?h:c;Vx=i;X5=(za?c:h)-1 X!ql(Xz)Y0 S q2=w.xh(Vf,J4,[]Vo{M}Jx q2==w.qw Ui p=c?Kh-Ko,d=c<N?Kh]:N;C k9=qd[p][d]+qd[Wf][Ve];C x0=za?qd[p][t]+qd[Wf][d]:qd[p][Ve]+qd[f][d]U g=S(x0&Yq-S(k9&Yq,r=S(x0 Xi-S(k9 Xi;ll df=(Yi[Ul]W2 Qg*(Yn[i]W7[W])-(Yn[Ul]W7 Qg*(Yi[i]W2[W]);q.cz({df,g*kl-r*.000002-df*Kk-q2*qa,c,g,r,q2})D q.n)++wp[za];}}Qk<wp[0];a++
)R b=0;b<wp[1];b++Ki&x=x4[a]Kb&y=zr[b]U u=x.cb,v=y.cb X(u==f&&v==t)||(ys==3&&u!=f&&v!=t))B C e=Kg U g=S(e&Yq-S(z6&Yq,r=S(e Xi-S(z6 Xi T ts=g*kl-r*.000002+xa;Y tt=cd(f9,ui,Qe T vk=Qw;Z7<x.n;Uy{A&l=x.a[i]X dd&&l.xr+y.a[0].xr<vk)Y0 Qi<y.n;j++Ki&z=y.a[j]X dd&&l.xr+z.xr<vk)Y0 Ho;W=l.mg;X5=z.mg-1;Vx=U7+1;m.j=X6;m.ph=g+l.j4+z.j4;Q0=r+l.g8+z.g8;V9=l.zd+z.zd;S q2=l.q2+z.q2;Y d=W3,qf)-qa*q2;if(d+xa<=0 Wc qx=d+xa+tt;if(qx>p4.xr)p4={m,h,q2,d,qx},vk=Qw;}}}Z p4.hw!=0;}Xh dh(Hz f8&p4 Ki&m=p4.m;S h=p4.hw;A b=F.Zz X Vx<h)rotate(b+W,b+Vx,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ul);Ha;Uq);w.jq(Vf,p4.q2);}Z5 g9(Uo J h=1+Xg(Uh)X xe&&Xg(8)<uk)h=I Uh,Yj[Qu]+1);f8 a;C ui=Kj X!ce(s,w,h,Uu,vd[ui&4095]/z4,w5/z4,ui,a))M dh(s,w,a)X!Hs)U8 Ye}};Xh jm(Yc){Qk<N;++a){y8[a]=-1e9;R c:q7[a])y8[a]=V y8[a],sv(a,c)Vm(a,c)-k6*vt[c]);}}Xh ch(Z4,qb&w,C qe){xd=!xd;Uj(qR,x8);Uj(km,xq);Uj(kx,ko);reverse(ub.Zz,ub.W9);Y9 J l=lo[i];lo[i]=Uh-hi[i];hi[i]=Uh-l;yz[i]={S(qR Qg,Qs};Uj(pn[i],vt Qg;xc[i]Yv j=0;j<i;j++){Uj(SR[i*N+j],SR[j*N+i]);Uj(jk[Vs,jk[j]Qg;Uj(br[Vs,br[j]Qg;Uj(qo[Vs,qo[j]Qg;Uj(f3[Vs,f3[j]Qg;}}Qf;t<Xt;t Jz a Q;Y2(a,N,-1)Ka{S v=Vb[t]X v>=0)a[v]=u;}W6 Vb[t]=a[u];}qg.vz()Kb ea=[&](qc&x){reverse(x.p.Zz,x.p.W9);x.We;};Uj(zb,zg)X xn.w4){td mj{};mj.w4=xn.w4;Y2(mj.zo,N,-1 Vv a Jz b=xn.zo[a]X b>=0)mj.zo[b]=a,mj.n[b]=xn.n[a];}xn=mj D vw.wo J k9 Q;Y2(k9,N,N Vv a++){k9[vw.kh[a]]=a;vw.va[a]=Uh-vw.va[a];}X4(k9,N,vw.kh Vv a++){vw.wn[a][N/64]&=~(Jj(N%64))H b=0;b<a;b++Ki&x=vw.wn[a][b/64]Kb&y=vw.wn[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jj(b%64),y^=Jj(a%64);}}}ea(s);ea(je);w.xv(s)Xk)Jo[Vg=Jo[k]+w.qO[k];Z7<fo.n;Uy reverse(fo.p[i],fo.p[i]+N)U dj Q,dk Q;W6{S a=Qd,b=Wj H v:km[u])a=V a,X6+1)H U9)b=I b,X6-1);dj[u]=a;dk[u]=b;}X3 wf=.47,dis=.65,zd=.72;W6 Wv)if(qo[X9>-100. J i=U7,j=X6;A wq=Xb a,Jk,S d J q1=k-(d<k)T yd=Y((Yi[k]W2[d])*x8[a]-(Yn[k]W7[d])*qR[a])*qu;S kf=V 0,V dj[a]-q1,q1-dk[a]))U2 zd*Xx yd,-.4*z7,2.*z7)+dis*z7*Jm.24*kf);}T r9=I wq(u,j,i),wq(v,i+1,j));qo[X9=sv(Qe*Wh-J9*rv(Qe-.075*br[X9-wf*(r9+z7*.55*abs(i-j)/N);}jy(La);s.We;je.We;jm(s);k8(s);}Ja v4=32,wr=5;Yy Y w6=.29,tu=1.3;Wl hx(Uo Uk=Xg(N)X xe&&Xg(3)Jy)u=Qu U Hj(Xg(3)Jy&&nr[u]){v=u;u=Wb,5))]Qt b=U7+1,c=X6 X b+2>c)Wm l=I b,1+Xg(wr)),q=I N-c,1+Xg(wr)Jx Xg(2))l=zg[u]X Xg(2))q=zb[v]U a=b-l,d=c+q;if(a<0||d>N)Wm fl=V{b+1,Qd-4,Wd-5}),fm=I{c-1,Wj+6,U6+5}Jx fm<fl)M ll qG=Wo,qC=Yi[d]W2[c],qK=Wp,qJ=Yn[d]W7[c]U Vh[d-1],i=a?Hr-Ko,j=d==N?N:F[d],f=F[b],t=Kh-1];C jf=qd[i][f]+qd[t][j]+Kg;C sub=Vp[i]+Vp[u]+Vp[t]+Vp[y]T um=tu/z4;Y qk=0;tn::f8 p4;R h=fl;h<=fm;h Jz k=F[h-1],z=F[h];C qS=jf+qd[k][x]+qd[y][z],B0=sub+Vp[k];Ho;Jr=b;m.j=c;X5=d-1;m.ph=S(qS&Yq-S(B0&Yq;Q0=S(qS Xi-S(B0 Xi;V9=(Yi[h]W2[b])*qK-(Yn[h]W7[b])*qG+(Yn[c]W7[h])*qC-(Yi[c]W2[h])*qJ;Y kj=vd[Kj&4095]*um;Y rh=m.ph*Jn-Q0*2.e-6-V9*Kk+kj;if(rh+qa*J4<=qk)B qv p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;A no=[]Vo{M}U x4=w.xh(s,p,w.zh(p),no)X x4==w.qw Ui zr=w.xh(s,p2,w.zh(p2),no)X zr==w.qw Wc q2=W3,qf)+kj-qa*(x4+zr)X q2<=qk||!ql(s,p)||!ql(s,p2))B qk=q2;p4={m,h,x4+zr,q2,q2}D!p4.hw)M tn::dh(s,w,p4)X!Hs)U8 Ye}Zx Drift{Xs hy[32]Q;S at=Wt tv=-1;Y p5(Yc,S n,Y ba,S jw,Y vl,Y jj J v5=0,x5=at++%n;Y9 Uk=Ve,v=Xr(i+1);v5+=hy[x5][u]!=v;hy[x5][u]=v D at<=n)Z 1.;Y v6=(v5+.05*N)/(jw+.05*N)T bw=(N*(1.-exp(-vl*8192*n*.46/N))+.05*N)/(ba+.05*N)T rel=Xx v6/bw,.35,2.5)X tv<0)tv=rel;tv+=.17*(rel-tv)U2 pow(tv,jj);}}tw;Zx Purse{Y c Q,p Q,eb Q,bb
Q;Zy x0(){X4(pn,N,eb);X4(vt,N,bb);X4(pn,N,c);X4(vt,N,p)Wu tx(){X4(eb,N,pn);X4(bb,N,vt)Wu cl(Yc Ws xs=.05;Y un=.92;Y kn=.1;R i=1;i<N;i++Uk=Wf,v=Ve;C q=Kg T cm=(q&Yq*Xu-(q Vk;Y c5=cm-c[u]-p[v]T d=xs*Xx c5,-z7,z7)T r=.5;c[u]+=r*d+kn*xs*(eb[u]-c[u]);p[v]+=(1.-r)*d+kn*xs*(bb[v]-p[v])J1 y=0;Y9){pn[i]=eb[i]+un*(c[i]-eb Qg+y*.5;vt[i]=bb[i]+un*(p[i]-bb Qg+y*.5;}}}vm;Zx h0{Y vn=-0.9926;Z5 cn(Ya,Y rh,Y xa,Y q0,X0 yt,Z5 h2,P qb&w,Y qa L rh+xa<yt-1.78*z7)M A x7=K1=qd[x][y]K2)/z7;};Yf=Ul;Y d0=x7(a-1,b),d1=x7(b-1,c),d2=x7(c-1,a)T h=V{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})T q=(rh+xa)/z7;Y xr=(0.37025)*(1.)+(0.1487)*(q0)+(1.2146)*(1./(z4*z7))+(0.09235)*(Jm xa/z7))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xx V9*Kk/z7,-1.,1.))+(-0.46725)*Q8(q0>=jr))Kb w2=K1=Vp[x]K2)/z7;}T p0=w2(a-1,a),p1=w2(b-1,b),p2=w2(c-1,c);xr+=(1.4348)*(V{p0,p1,p2}));xr-=(0.273175)+.9926;Z5 ty=xr>=vn;vn=Xx vn+.0022*(ty-(.72*(.45+q0))*h2),-6.,2.)U2 ty;}}bc;Zx ri{Ja jg=8;S at Q,yu=0,n=0,vh Q;qc w1;qb bd;Zy jt(S u L u>=0&&at[u]!=yu)at[u]=yu,vh K6=u Wu cp(Ua&r){++yu;n=0;jt(xe&&!(jg&J0?Qu:Xg(N))U uv=I N,jg&1?8:jg&2?55:20)X jg&4 J l=Xx Yj[vh[0]]-Xg(uv),0,N-uv)H j=l;j<l+uv;j++)jt(F[j])U2;}Qf;n<uv&&t<n;t++Uk=vh[t],a=U7,v=Xr(a+1)X jg&8){jt(v);jt(Xr(a-1));}Qi<3;j++L K7 J y=pl[24*u+Xg(I 6,K7))]X1;jt(Xr(Yj[y]-1))D v>=0&&nr[v])jt(Wb,6))])D Xt J y=Vb[Xg(Xt)]X y>=0)jt(Xr(Yj[y]-1));}}}Z5 kr(Ua&r,Qz Uk=vh[Xg(n)],i=U7+1,j;if(i<N&&nr[Ve]&&Xg(2)J v=Ve;j=i;i=Yj[Wb,7))]]+1 U5{S Hj(Xt&&Xg(6)Jy)v=Vb[Xg(Xt)Wa j=X6 D i==j||i==j+1)M Z5 za=Xg(2)U jh=Xg(2)?1:Xg(2)?1+Xg(5):za?zb[F[j]]:zg[Wf]X i<j){W=za?i:V 0,i-jh);Vx=za?j:i;X5=(za?I j+jh,N):j)-1 U5{W=j;Vx=za?I i-1,j+jh):V j+1,i-jh);X5=i-1 D Vx==W||Vx>X5)M zy(Xz;Ye}S f1(Uo,Y q3){cp(s,r)U tz=jg&16?256:jg&64?4096:1024;S wt=0,p6=0;w1=s;bd=w;A jk=[&](){Z s.qD()-qa*Hs-(qf-1.)*Wi*qu;}T Q5=jk()T k9=zu;Z8<tz;++k L!(k&255)&&Yu>q3)Y0 Y t=(jg&128?.95:jg&256?2.85:1.78)/z4;t*=V.12,1.-Y(k)/tz);Ho X!kr(s,r,m)Ui zh=J4 T xh=W3,qf)T j6=xh+vd[Kj&4095]*t X!(jg&512))j6+=z5.jf(Xz X j6+zh*qa<=-(jg&1024?.6:.28)*z7||!ql(Xz Ui d=w.xh(Vf,zh,[]Vo{M}Jx d==w.qw)B if(j6>d*qa L vv.m8(Vf,j6-qa*d))B us(s,w,m,d)U5{zu=t*vf;q5=ve X!zw(s,w,m,j6,Uu,q5))B}++wt;Hy X!Hs)qp(s)T q=jk(Jx q>Q5){w1=s;bd=w;p6=wt;Q5=q;}Xa!(jg&2048)||!wt){s=w1;w=bd U5 p6=wt;zu=k9;if(p6){Hy;}Z!!p6;}}j8;Xf t1=.5;Xh cq(Z4,RNG&zk,Y q3,Y w5=Ur,Y mu0=Hm L w5>.5&&N>=50)jp(Ur/V Ur,ju+s.G));T0_=__builtin_ia32_rdtsc();vm.x0();z5.xv()T vo=.12;X3 ec=0.11,t2=1,t3=0.982,CH=0.059,h3=.058;Yw ys=1,kk=4,uk=6;X3 cr=1.82,w7=.35,h4=0.747;gm=2;gn=.6;Y qq=1./pg;ja=29000/(qq*100+J9);Ud){xc[i]Yv Z0++j)jk[Vs=S(ja*(qq*sv(K8-J9*rv(K8));}ja*=qu;X3 ed=0.874,m0=1.4,rho=.27,ct=.05;Y tv=-1;S uz Q;Y9)uz[Ve]=Xr(i+1)U t4=8;Yw ee=256;bx=1.18;v1=1;gs=7;bz=5;if(N>=50)for(Y&d:wb Ws u=(Vr(1048576)+.5)/1048576.;d=-log(-log(u));}wc=.82;m4=.34;m5=.7;z7=Uw;ve=12;vf=1.63;b4=30;m7=5;jr=.039;X3 cu=0.76,ef=1,bg=1.5;Yw ml=8;we=.30;vg=3;X3 eg=2.52;nn=m7;if(nn&&N>=50)zp()T qs=0;X3 h5=eg*1.875,dm=.018;Yw eh=7;ur=4;pz=6;my=4;mz=hc;Z7<4096;Uy vd[i]=-log((i+.5)/4096.);gb=13;ps=4;mv=2;hc=6;mw=6;gc=1.5;y7=.06;gg=.05 J2 t5=N>=20,qy=w5>0.5;if(qy){Xt=qg.qj=0;Y2(zb,N,1);Y2(zg,N,1)J1 z3=0.001+38.0*I 0.01,Wh)T T0=t5?z3*(qy?0.38:0.135):w5*yb(s,zk,1)T h6=t5?z3*0.055:T0*1e-4;Y z4=Ur/T0,h7=Hm;long zo=Wt q9=Yu X w5>.5)q9-=t1/(1-t1)*(q3-q9)T cv=Ur/V 1e-9,q3-q9);U8 long zn=0,q4=0;qb xu
;qc ei;Y t6=Yk;S ej=0 Zg P A&jd:xq)ej+=S(jd Y8);P C qe=N<50?0u:(4*ej<N?6:13);Yw fq=15-ys;if(qe)mt(qe),ut(s);F.reserve(N+16);Z5 j9=Qa&&Wi<=qP;if(j9){Y2(xu.zj,N,4);xu.xv(s);xu.z8=Kc W6 if(Qd||Wj!=Uh)xu.z8=Zo}Y p7=Ur;S zq=0;X3 ek=(Qa)?j3(s):Hm;Y qa=Hm,qf=Ur;A ka=[&](){j9=Zo if(!Wn)Z;A p=pe(F)X zx(p)&&jv(p)<=qP)s.xv(p);Yr s=je;Wn=0;U8}U p8=0,h8=0,em=Wt v7=.625;Y wu=.385;constexpr Y h9=.92,t7=1.1,t8=.28;constexpr S bh=15;RNG yv(zk.s^0xd6b88aa9476ULL);O tn bi;RNG t9(zk.s^0xabb195c18ULL)Zg;;q4++L(q4&255)Jy Ws t=Yu;np=1+vg+S(q4>>10)X t>q3)Y0 Y q0=(t-q9)*cv;qs=q0;ve=q0<.44?12:12;t4=q0<.42?10:11;mv=3+(q0<.45?-1:1)*1;TK(0)if(j9&&q0>=wu&&q0<.956&&!(q4&16383)){wu+=.25;vo=q0;vm.tx();ch(s,xu,qe);zv.x5();vm.x0();t6=-1e20;A fa=[](A jd J kh Q;Y2(kh,N,-1);Y9)if(jd[i]>=0)kh[jd[i]]=i;X4(kh,N,jd);};fa(uz);Z8<I bh,tw.at)V0 fa(tw.hy[k])D j9&&q0>=vo){vo=q0+.052;if(q0>=.12&&q0<.959)z5.jq(s,q0);Yr z5.zi=0.;ut(s);}TK(9)if(j9&&j8.jg&&q0>(j8.jg&4096?.58:.12)&&q0<.958&&!(q4&(j8.jg&8192?4095:j8.jg&16384?32767:16383))){zn+=j8.f1(s,xu,yv,z4,Uu,q3);}TK(3)if(j9&&q0>=w6&&!(q4&(v4-1)))Qi<V 1,256/v4);j++)zn+=hx(s,xu,zk,z4,Uu);TK(2)if(j9&&bi.ys&&q0>=bi.q9&&q0<.982&&!(q4&(bi.g7-1))&&bi.g9(s,xu,t9,z4,Uu))++zn;TK(4)if(Qa&&q0>=.08+xn.w4*.15)xn.jq(s)X Qa&&!(q4&16383))vw.p5(s,q0)X Qa L!fo.n&&q0>=fo.qr){vm.tx();jp(Wh);jy(La);vm.x0();}fo.ng(s,q0)D Qa&&q0>=v7&&q0<.975&&!Js){v7+=.085;qc b=je;Y f=kg;fo.uw(b,q3,V 0,fo.n-960)Jx kg>f+Q4&&kg-s.qD()+qa*Wn>(qf-1)*(je.zd-Wi)*qu){s=je;s.We X j9){Wn=0;xu.xv(s);}}}TK(5)if(N>=20&&(q4&16383)Jy L!q4||(q4&Xp==0)jm(s);k8(s)D qe L q0>=.03 L!(q4&4095))vm.cl(s)D K9)ke(s,zk)X qy&&(q4&4095)Jy Ws f=s.qD()-qa*Wn;if(f>t6){ei=s;t6=f D(q4&(zv.xx?32767:Xp)Jy L zv.xx&&Xt==16 L!(p8%8))qg.qj=12+em++%4;X2!(p8%2))qg.qj=6+h8++%6;Yr qg.qj=p8/2%6;}p8++;qg.ng(ei,t6);zv.x5();t6=Yk;}Xa(q4&511)Jy Uk=U4 q4>>8)%N);mp(s,u);mp(s,(u+1)%N);uq(s,u);uq(s,(u+1)%N);ms(u,qe);ms((u+1)%N,qe)D qy)qf=Ur+w7*ek*V Hm,Ur-q0/h4);X2 mu0>Hm)qf=Ur+mu0*V Hm,Ur-1.2*q0)D j9 Ws u=q0/t3;if(u>=Ur)ka();Yr{if(q4&&!Wn)++zq;if(q4&&K9){p7=Xx p7*exp(.10*(CH*.18-zq/32.0)),.04,4.0);zq=0 X!xu.z8&&(q4 X1)Jy)xu.nk(s);}qa=z3*.075*.25*p7*pow(2.0/.075,u*u);}Xa t5&&q4&&K9 Ws sa=(zn-zo)/8192.0;Y en=qe&&qy?h3:0.01;Y vl=cr*(qe?1.2:Ur)*(qy?0.019:0.003)*pow(en,q0*(1+ec*(1-q0))*t2)U p9=0;Y9 J&h=uz[Ve],v=Xr(i+1);p9+=h!=v;h=v J1 ba=N*(1-exp(-m0*vl*8192/N))T v6=p9/(ba+.02)X Qa){v6*=vw.ux;if(q0>=t8)v6*=t7*tw.p5(s,bh,ba,p9,vl,h9)D tv<0)tv=v6;tv+=(v6-tv)*rho;Y xs=Xx-ct*log(.025+ed*tv+(1-ed)*sa/(vl+1e-6)),-.06,.06);h7=Xx h7+xs,-1.8,Ur);zo=zn;}z4=Ur/(T0*pow(h6/T0,q0)*exp(h7))D!(q4&255))TK(6)zu=vf/z4;Ho;Y zm=-1;if(qe&&q4%ee==0 L!m3(Qj,z4,qf,j9?qa:0,zm))B}X2 qe&&(zk.s>>60)<(C)ys L!((zk.s&7)?gp(Qj,kk,uk):r6(Qj,kk,uk)))B}X2 qe&&U4 zk.s>>60))<ys+fq L Vo(zk.s>>48&15)<t4 L!fan(Qj,z4,Uu*I 10,Wn),zm))B}X2!gl(Qj))B}X2!kr(Qj,qe)Wc d=W3,qf)X j9){d+=z5.jf(Xz U k9=xu.zh(m)T xa=Ji;A fb=[&]Q8 yt L Vz||qs<dm)Z;Y u0=xa*(eg+qs*qs*h5)X qs>=jr+.01&&d+u0<=yt&&U4 zk.s>>34)&15)<ml L d+u0+bg*z7<=yt&&d+xa+1.78*z7<=yt)Z;A x7=[&]Yx L a<0||b>=N)Z 0.;S Vh[b];Zj e=qd[x][y]U2 Wx-(e&Yq*Xu+(e Vk;}T c2=V{x7(W-1,Vx),x7(X5,W),x7(Vx-1,Ul)});u0=ef*u0+cu*c2 D bc.cn(Vf,d,xa,qs,z4,qf,yt,d+u0>yt,xu,qa)&&ql(Xz){q5=qs>=jr?ve:0;TK(7)Z5 ok_=zw(s,xu,m,d+xa,Uu,q5);TK(1)if(ok_){Hy;++zn X!Wn)U8}}}X d+xa+qa*k9<=0){fb(0);B}A xz=Xb x){Z d+xa<=qa*x;}U q2=xu.xh(Vf,k9,xz)X q2==qb::qw||xz(q2)L!Vz&&qs
>=dm J z0=F[W],z1=F[Vx]U pay=xu.z8?0:xu.qo[W]*xu.qt(z0,W+Ul-Vx)+xu.qo[Vx]*xu.qt(z1,W);fb(qa*(pay-k9));}B}if(vv.m8(Vf,d+xa-qa*q2))B if(!(Vz==2?ul(Xz:Vz?xw(Xz:ql(Xz)L!Vz&&S(zk.s>>50&15)<eh&&hd(Vf,xu,xa,Uu,zk)){zn++X!Wn)U8}B Xa!Vz){Z5 eo=Zo if(qs>=jr&&qs<=.953&&d<qa*q2){q5=ve;TK(7)eo=zw(s,xu,m,qa*q2,Uu,q5);TK(1)Xa!eo)us(s,xu,m,q2)U5{xf(Xz;xu.jq(Vf,q2);}Hy U5{if(d<0&&d+(Ji)<=0)B if(!jz(Xz)B xf(Xz;}zn++;TK(7)if(!Wn&&(d>0||j9||qf!=Ur)&&Wi<=qP)U8 TK(8)}vm.tx();ka();U8 xe=0;}O Vj u1 Q9;Xm kb=0;Q7 dn Yx L a<0||b<0||a>=N||b>=N||!kb)Z Hm;Z I Ur,Y(u1[a][b])/kb);}LX Xh fc(Z4,Y q3){Yp>v8(N),u2(N);Z5 kc=Kc X7 kc&&Yu<q3){kc=Zo Qk<N&&Yu<q3;a++)R jh=1;jh<=4;jh++)R sb=0;sb<2;sb++)R d=1;d<N;d++){Ho;Vz=0;if(sb==0){Jr=a+jh;X5=Vx+d-1 U5{Vx=a;X5=a+jh-1;W=a-d D W<0||X5>=N||Vx>X5)Y0 zy(Xz X W3)>Q4&&jz(Xz){xf(Xz;kc=Kc}Xa Yu>=q3)Y0 Ud J fs=N,lp=-1;R v:xq[Ve])fs=I fs,X6)H u:km[Ve])lp=V lp,U7);v8[i]=fs;u2[i]=lp;}Qk+2<N&&Yu<q3;++a J x=Hr],se=I{Uh,hi[x],v8[a]-1})H c=a+2;c<=se;++c J y=Kh]X lo[y]>a||u2[c]>=a)B Ho{};Vz=1;Jr=-1;X5=c;vy(Xz X W3)>Q4&&jx(Xz){xf(Xz;kc=Kc Y0}}}}U8}Xh fp(qc&xl,Wg&vx){qc xm;xm.xv(vx);Z5 fd=xl.zd>qP?xm.zd<xl.zd:xm.zd<=qP&&xm.qD()>xl.qD()+Q4;if(fd&&zx(vx)){xl=std::move(xm);qp(xl);}}HX AI VF sg(Uz s){VF a[4];Z7<4;Uy a[i]=Yh(s[2*i],s[Je{0,8,1,9,4,12,5,13})+Yh(s[2*i],s[Je{2,10,3,11,6,14,7,15});Z7<2;Uy a[i]=Yh(a[2*i],a[Je{0,1,8,9,4,5,12,13})+Yh(a[2*i],a[Je{2,3,10,11,6,7,14,15})U2 Yh(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yh(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zy bj(E*o,Xc*t,Yw*ix,S n){Z7<n;i+=8)*Yl(o+i)=(VF)q8(t,*(Jb*)(ix+i));}AI VF si(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yt(t+200.5f,VI)-200;VF r=(t-Yt(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sj(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Yt((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI E hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI E hm(VF s){E x=s[0]H i=1;i<8;Uy x=V x,s[i])U2 x;}Zx xp{E ep=50;Ja qH=511;Qb qT Xj Xj,qF Xj Xj,vp Xj,es Xj,el Xj,ft Xj,qQ[512*Ke;E*al,*be,*g,*z6,*tm;U0 dq;S KS=0,K=0;Ym)S ra Xj,ca Xj T fe Q,er Q,xt=10,ki=1,zt Q,rj Q,qM[Hp,qJ[Hp,mu=1,cw=0,t0=Jl et=0,qj Q,k0=-1;Yp>in[Hp,vs[Hp;Zx sm{S a,b;U0 f,h;};Zl<sm>pr;U0 eu,ew;S ff[Hp;Zy fg(Yw*p){qM[0]=0 Xk)qM[Vg=qM[k]+qR[Uv];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Vg+x8[Uv]Wu bk(Y b){xt=b;Ux(qT,0,Y1 qT);Xc c=xt*.01,d=-J9*xt/ki;Y9){Qb x Xj H j=0;j<512;j++)x[j]=-80;R Zp x[j]=c*H3)-b;R Z0 j+=8)*Yl(qT[i]+j)=si(*Yl(x+j))H j=N;j<512;j++)qT[Vs=0;qT[i][i]=0;}Z7<512;Uy Qi<512;j++)qF[j][i]=qT[Vs;nh=0 Wu bl(Y qn Ws u=100*qn;R Zp fe[j]*=ki/u;ki=u Wu q9(Y qn){ki=100*qn;Z8<=N V0 in[k]V5,vs[k]V5 Ut in[Qh].Z3 j),vs[Jq+1].Z3 j);Yp>fr;K=0 Xk){V1)fr.Z3 Zt)H Um L fr.Xq)Zt=K++;Yr Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(KS)*(N+1);dq.Xw 5*z+16,0);E*p=dq.Vn;p+=(-Qx)p/4)&7;al=p;be=al+z;g=be+z;z6=g+z;tm=z6+z;ff[0]Yv Zp ff[j+1]=ff[j]+(Jq-Qh+8)/8*8;eu.Xw ff[N]+8,0);ew=eu;pr.clear(Vv a++)R b:xq[a])if(hi[a]>=lo[b])pr.Z3{a,b,U0((hi[a]-lo[a]+8)/8*8,1),U0((hi[b]-lo[b]+8)/8*8,1)});Y2(fe,N,0.);Y2(zt,N,1.);k0=-1;}E at(Jk,S j)Jc al[k*KS+Uf*be[k*KS+Uf Wu ex(){X3 u=mu*qu/ki;Xf pt[508],pq[508];pt[0]=pq[0]=0 Xk)pt[Vg=pt[k]+qM[k],pq[Vg=pq[k]+qJ[Vg;fill(ew.Zz,ew.W9,0.f)Kb jf=Xb j,P U0&v){E*x=&ew[ff[j]]V7 Zr<v Y8;i J3 a;Zw&a,&v[i],J0;a=sj(a);VF b;Zw&b,x+i,J0;b+=
a;Zw x+i,&b,J0;}}Zg A&e:pr)jf(e.a,e.f),jf(e.b,e.h)Ut{S l=Qh,h=Jq+1;rj[j]=u*(Jd*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);er[j]=fe[j];Xc*x=&ew[ff[j]];E*y=tm+Zt;Yd=l;k<h V0 y[k*KS]=x[k-l];}Qb a0 Xj,a1 Xj,a2 Xj;Y2(a0,512,-1e30f);Y2(a1,512,0.f);Y2(a2,512,0.f);cw=0 Xk){V1)a0[Uf=-1e30f,a1[Uf=a2[Zt]Yv Um)if(Kp>1e-3)a0[Uf=xt*(rj[j]+fe[j]),a1[Uf=xt*u*Jd,a2[Uf=xt*u*qR[j]X k<=k0)B Xc t=qM[k],q=qJ[Vg;VF x=VF{}-1e30f,*b=Yl(z6+U1*m=Yl(tm+k*KS)Jg w=(Yl a0)[i]-(Yl a1)[i]*t-(Yl a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}E c=hm(x);cw+=c Jg y=b[i]-c;b[i]=si(y<-ep?VF{}-ep:y);}}}Zy jd(S r){bj(qQ+r*KS,qF[ra[r]],ca,K)Wu rn(S c){Qb t Xj;bj(t,qT[ca[c]],ra,K)H Vu++)qQ[r*KS+c]=t[r]J1 cx(X3*l,Y*gr){++et;Y z=cw;Yw n=K/8,s0=V k0,0)H Z0 j J3 x;Jt x[i]=j+i<N?E(xt*(l[j+i]-er[j+i])):0.f;*Yl(el+j)=si(x);}Ux(es,0,Y1 es);Y2(ra,512,qH);Y2(ca,512,qH)Ut if(Qh<=s0&&Jq>=s0)es[Uf=el[j],Kl=Km=j;R Vu++)jd(r);Yd=s0;k<N V0{VF*H0*G=Yl(g+U1*b=Yl(z6+U1*e=Yl es,s{}X k>s0||k0<0 L k>s0)V8:in[k])es[Uf=el[j];Xo)G[i]=b[i]*e[i]D k==s0){Xo)s+=Hv=k0<0?G[i]:(Yl vp)[i]U5{V1)H4+Zt*KS,0,K*4)H Um)Kl=j,jd(Zt);Uz qK=Yl(al+(k-1)*KS)H Vu J3 v[8]={};Xc*m=qQ+r*KS;Xo,m J3 p=qK[i];v[0]+=*Yl m*p;v[1]+=V4+W4[2]+=V4+2*W4[3]+=V4+3*W4[4]+=V4+4*W4[5]+=V4+5*W4[6]+=V4+6*W4[7]+=V4+7*KS)*p;}s+=qS[r/8]=sg(v)*G[r/8];}V1)Hc)H Um)Km=j,rn(Zt);}E t=hs(s);z+=log(t);t=1/t;Xo)Hv*=t;}R c=0;c<K;c++)be[(Uh)*KS+c]=ra[c]!=qH;Yd=Uh;k>s0;k--){V8:in[k])Hc)H j:vs[k])Km=j,rn(Zt);Qb buf Xj;VF*qS=Yl(be+(k-1)*KS),*x=Yl(be+U1*G=Yl(g+U1*y=Yl buf,s{};Xo)y[i]=x[i]*G[i],Hv=VF{}H Vu J3 b=y[r/8]X hs(b)Jy)B VF c[8]H q=0;q<8;q++)c[q]=VF{}+b[q];Xc*m=qQ+r*KS;Xo,m+=8)Hv+=*Yl m*c[0]+V4+Kq[1]+V4+2*Kq[2]+V4+3*Kq[3]+V4+4*Kq[4]+V4+5*Kq[5]+V4+6*Kq[6]+V4+7*Kq[7];}Xo)s+=Hv;E t=1/hs(s);Xo)Hv*=t;V8:in[k])H4+Zt*KS,0,K*4)H j:vs[k])Kl=j,jd(Zt);}Ux(ft,0,Y1 ft)Ut gr[j]=Kp>1e-3?-Kp:0,z-=xt*(Kp>1e-3?Kp*l[j]:0);Yd=s0;k<=N;k++L k>s0)V1)gr[j]+=ft[Uf,ft[Uf=0;if(k==N)Y0 VF*H0*b=Yl(be+U1*v=Yl ft,s{};Xo)s+=Hv*b[i];E t=1/hs(s);Xo)b[i]*=t;if(k>k0)Xo)v[i]+=Hv*b[i];}Z z/xt;}Ja qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]U nh=Wt uw(S fh,Y sn Ws gr Q,d Q,l2 Q,g2 Q,f=cx(fe,gr),c5=0;A ey=[&](X3*a,X3*b Ws s Yv Zp s+=a[j]*b[j]U2 s;}H it=0;;it++){c5 Yv Zp c5+=fabs(gr[j]Jx c5<sn||it>=fh)Y0 Y aa[qL]U m=I nh,qL);X4(gr,N,d)H t=1;t<=m;t Jz h=(nh-t)%qL;aa[h]=ey(sH[h],d)*rH[h]Ut d[j]-=aa[h]*yH[h][j]J1 c=.5/xt;if(m J h=(nh-1)%qL;c=1/(rH[h]*ey(yH[h],yH[h]));}R Zp d[j]*=c;R t=m;t;t--J h=(nh-t)%qL;Y b=ey(yH[h],d)*rH[h]Ut d[j]+=(aa[h]-b)*sH[h][j]J1 gd=ey(gr,d),mx Yv Zp mx=V mx,fabs(d[j])Jx gd<=0 L!nh)Y0 nh=0;B}Y st=Jm 10/xt/mx),f2=Jl tr=0 Zg;tr<8;tr++,st*=.35){R Zp l2[j]=fe[j]-st*d[j];f2=cx(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Y0}if(tr==8 L!nh)Y0 nh=0;B}S h=nh%qL;R Zp sH[h][j]=l2[j]-fe[j],yH[h][j]=g2[j]-gr[j]T sy=ey(sH[h],yH[h]Jx sy>Q4)rH[h]=1/sy,nh++;X4(l2,N,fe);X4(g2,N,gr);f=f2;}cx(fe,gr)U2 c5 Wu fi(E kn){Kd c[Ke,d[Ke Ut{E*x=&eu[ff[j]];Xc*a=al+Zt,*b=be+Zt;Yd=Qh;k<=Jq V0 x[k-Qh]=k>k0?a[k*KS]*b[k*KS]:0;}Ht&e:pr){Yw a=e.a,b=e.b;if(zt[b]<=1e-3)B Yw la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xc da=1-zt[a]X zt[a]<=1e-3){fill(e.h.Zz,e.h.W9,1.f);B}E t=0,u=0,q=da,v=da;Xc*ma=&eu[ff[a]],*mb=&eu[ff[b]];Z8<=hb-lb V0 t+=c[k]=mb[k]/e.h[k];Z8<=ha-la V0 q+=d[k]=ma[k]/e.f[k];Xc ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--L k<=ha){E&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kn D k>=lb&&k<=hb)u+=c[k-lb];}Yd=I la,lb);k<=hb;k++L k>=lb){E&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kn D
k>=la&&k<=ha)v+=d[k-la];}}}Zy yw(Y kn){Xf o Q,p Q;Qb a1 Xj={},a2 Xj={}Xk){V1)a1[Uf=a2[Zt]Yv Um)a1[Uf=Jd,a2[Uf=qR[j];o[k]=Uv=0;if(k<=k0)B VF x{},y{},*H0*qP=Yl(be+k*KS)Jg w=Hv*qP[i];x+=w*(Yl a1)[i];y+=w*(Yl a2)[i];}Uv=hs(x);o[k]=hs(y)J1 t=k0<0?0:t0;Yd=k0+1;k<=N V0{qM[k]+=(t-qM[k])*kn;if(k<N)t+=o[k];}t=0;Yd=Uh;k>k0;k--){t+=Uv;qJ[k]+=(t-qJ[k])*kn;}}Y ds(S qC,S fh,Y sn,E kn Ws e Yv r=0;r<=qC;r++){ex();e=uw(fh,sn)X r<qC)fi(kn),yw(.8);}Z e;}Hq so{Kr>Zx St{Zm b[WN];E v,c6,qf;S zo;};Yy E NO=-1e30f;Qb nt Xj,Oc Xj,BT[64][256],LS[513*Ke U LK=0;C Wq P8[256][8];Xc*LP[513];U0 dw;E mb[513];Zl<Zl<C>>uz;U0 cs,z6;Zl<C>ci,bd,hk;U0 sk,ua;Zl<array<E,1>>dum;Y occ=.8;E eps=1e-4,wbe=1,ez=1;ll bn=0,e0=0,sp=0,e4=0,ro=Wt qk=-1,dx=0;Yp>dy,jb;Y vq=-1;Y j2=0,rs=0,rw=1e-9;S xo=80,RR=1,RS=5;Y RQ=0;Zl<Wq>bq;Y RT=3,j9=.3,kn=.6;U0 e5,rp;Qb L1 Xj Xj,L2 Xj Xj;Zy xv(){ftz()H m=0;m<256;m Jz n=0;Jt if(m>>i&1)P8[m]K6=i Zg;n<8;)P8[m]K6=0;}}Zy v9(P xp&G,S xg){Yw KS=G.KS;e5.Xd(Zn(KS)*(N+2)+8);rp.Xd(e5 Y8);Kd y[Ke,z[Ke Ut{S l=V Qh,xg-1),h=Jq+1;if(l>=h)B E s=Jl n=0;Yd=h;k>l;k--L k<h)s+=G.at(k,j);E q=I 1.f,V 0.f,s));y[n]=V q,eps);z K6=V 1-q,eps);}Z7<n;i J3 a;Zw&a,y+Hk);Zw y+i,&a,J0;Zw&a,z+Hk);Zw z+i,&a,J0;}Xo)e5[(h-i)*KS+G.Uf=y[i],rp[(h-i)*KS+G.Uf=z[i];}}Kr>OX Zy f1(xp&G,S qT){Yw K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K3.mu;uz.Xw N,{}Jx qT>9999){Ht*v:{&cs,&sk,&ua}Ks(10*qT)Zg A*v:{&ci,&hk}Ks(10*qT);}v9(G,0);{Xc c=G.xt*.01,d=-J9*G.xt/G.ki;Y9)R Zp L2[j][i]=L1[Vs=c*H3)-E(G.xt);}Q6<Qc>>jc,nx;if(qT>9999)Ht*v:{&jc,&nx}Ks(5*qT);jc.Xw 1,Qc>{});E qf Yv Zp qf+=Jd;jc[0].qf=qf;jc[0].zo=K;Ym)S ag[Ke,ca[Ke;Y2(ag,520,Kn);Y2(ca,520,Kn)T x7=.2,q6=30;E e6=0;Z7<512;Uy L1[Kn][i]=L2[Kn][i]=0;Y2(LS+K*LK,K,0.f)T t0=j2>0?Yu:0,dz=0;ll d3=bn;bq.Xw N+1,0)X xo)Yd=0,l=N;k+2<N V0 if(RQ>0?(Uh-k<=RQ*l&&l-(Uh-k)>=5)||l-(Uh-k)>=xo:(k+1)%xo==0)bq[k]=1,l=Uh-k;O Zm pm Xj[WN];Zm qL[WN];Z5 pc Xj;Zx MQ{E sc;C id;};Zl<MQ>mq Xk){V8:G.vs[k])if(ag[G.Uf==j)ag[G.H5 r=G.Zt;ag[r]=j;Qb t Xj;bj(t,L2[j],ca,K)H c=0;c<K;c++)LS[c*LK+r]=t[c];}R Xl)qL[w]Yv j:G.vs[Vg)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xc Ts=G.qM[Vg;P Zn n=jc Y8;E fj=0;{S c=0 Ql<n;q+=1+n/64)fj+=jc[q].qf,c++;fj/=c D j2>0&&k>40&&!(k&7)&&bn>d3 Ws now=Yu,w3=(now-t0-dz)/(bn-d3),x4=j2-now;R i=k;i<N;Uy if(bq[i])x4-=rs/rw*(N-i-1);qT=I 45000.,V 3000.,x4/(N-k)/V w3,1e-9)));}E e7=0,bo=0,dl Xj;Xc*be=G.be+k*G.KS,*K4 H Vu Jz j=ag[r];pc[r]=Zo if(j==Kn){nt[r]=NO;Oc[r]=dl[r]=0;B}E w=ly[r]-ez*E(G.xt*(G.fe[j]+G.rj[j]));dl[r]=ln[r]-w;e7+=w;Oc[r]=cc*qR[j];bo=V bo,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jd*Ts-E(qR[j])*Jd+qR[j]*fj)H Xl)pm[r][w]Yv p:km[j])if(hi[p]>=k L lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Kc Yr nt[r]=NO;}}R g=0;g<n32;g++){E*t=BT[g];t[0]Yv m=1;m<256;m Jz l=Us(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z6.Xd(n);Y2(mb,K+1,NO);mq V5;e0+=n Ql<n;q++){Kw[q];P C Wq*y=(P C Wq*)s.b;E Ky,d Yv g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];E x=s.v+e7+((a+b)+(c+d))-cc*(s.c6-Ts)*s.qf,dp=fj-s.qf;Zm m Yv Xl)m|=qL[Jv __builtin_expect(m!=0,0)J nj=0,r Yv Xl){Zm z=qL[Jv z)nj+=__builtin_popcountll(z),r=w*64+V2(z);}z6[q]=NO;if(nj==1)mq.Z3{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],C(q<<9|r)});B}z6[q]=x;x+=V 0.f,dp*bo)X x>mb[s.zo])mb[s.zo]=x;}E Q5=NO,mk[513]H c=0;c<=K;c++L mb[c]<=NO)B VF x=VF{}+NO;Hl*nz=(Uz)nt;H6+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q5=V Q5,mb[c]+mk[c]);}Ht&x:mq)Q5=V Q5,x.sc);X3 zt
=qT/(1-x7);Zn xs=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,qT/16)));E bh=-1e20f;if(Q5<=-1e25f){qk=-1;Z;}A fk=[&]Qx q,E th,E*os,C*oi)AL{Kw[q];Xc bs=z6[q],dp=fj-s.qf,tp=bs+V 0.f,dp*bo);Xc*p=LP[s.zo]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uz)p+dp*((Uz)p)[1];VI sl=((Jb*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(P VX*)s.b;wd=Yh(bb,ix)U5 Jt wd[i]=((Yw*)s.b)[ix[i]]U m=wl((VI)(sc>th))&~wl(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Yt(pb,VI);VF a=Yh(sc,pv);VI b=Yh(sl|S(q<<9),pv);Zw os+o,&a,J0;Zw oi+o,&b,J0;o+=__builtin_popcount(m);}Z o;}H att=0;;att++,q6*=2){Xc wv=n*20<zt||att>4?-1e20f:Q5-q6;dw.Xd(Zn(K+1)*(K+16)*3+64);E*lp=dw.Vn;lp+=(-Qx)lp/4)&7;R c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xc mg=wv-mb[c];Zx E2{E k;S r;}e[Ke U m=0;Hl*nz=(Uz)nt;if(mk[c]>mg)H6+nz[i]H z=wl((VI)(y>V mg,-1e25f)));z;z&=z-1 J r=Us(z);e[m++]={y[r],i*8+r};}Xa m>24)sort(e,e+m,[](P E2&a,P E2&b){Z a.k>b.k;});Yr R a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Qk<m;a+=8,lp+=24)Jt{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jt lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 D n*20<zt){q6=60;Y0}ua V5;Kd os[1024];O C oi[1024]V7 q=xs/2;q<n;q+=xs L z6[q]<=NO Ui m=fk(q,wv,os,oi);Z7<m;Uy ua.Z3 os Qg;}for(Zn q=xs/2;q<mq Y8;q+=xs)if(mq[q].sc>wv)ua.Z3 mq[q].sc);Zn rk=zt/xs;if(ua Y8>rk+1){Qn+rk,Vw;bh=ua[rk];q6=V 4.,1.3*(Q5-bh)+1);Y0}if(wv<=-1e19f){q6=60;Y0}}P Zn sq=2*Zn(zt)+64*(K+16)+1024;if(cs Y8<sq)cs.Xd(sq),ci.Xd(sq);Zn nc=0;A yx=[&]Qx to){ua.Xw cs.Zz,cs.Zz+nc);Qn+to,Vw;bh=ua[to];Zn m=0 V7 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bh;}nc=m;}Ql<n;q++L z6[q]>NO)nc+=fk(q,bh,&cs[nc],&ci[nc]Jx J8);}Ht&x:mq)if(x.sc>bh){cs[nc]=x.sc;ci[nc++]=x.id;if(J8)D nc>1.25*zt+64)yx(zt);e4+=nc X!nc){qk=-1;Z Qt lg=8;X7(1u<<lg)<nc*2)lg++;bd.Xw 1u<<lg,0);nx.Xd(nc);hk.Xd(nc);sk.Xd(nc);C m=0;Xc ff=e6;E mx=NO V7 c=0;c<nc;c++){P C id=ci[c],r=id&511;Kw[id>>9];Yw j=ag[r]X pc[r]){Zm z Yv Xl)z|=pm[r][Jv z)B}Qc>&t=nx[m]H Xl)t.b[w]=(s.b[w]|(r>>6==C(w)?1ull<<(r&63):0))&~qL[w];O P Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jw,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;R Xl)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jw;C x=h>>(64-lg),tg=h&255;Xc v=s.v+LS[s.zo*LK+r]-cc*Jd*s.c6-ff;S at=-1 Zg;bd[x];x=(x+1)&((1u<<lg)-1)L(bd[x]&255)!=tg)B C i=(bd[x]>>8)-1;P Qc>&o=nx[i];Z5 e=o.zo==S(r)H Xl)e&=o.b[w]==t.b[w]X e){at=i;Y0}Xa at>=0){sp++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);B}t.v=v;t.c6=s.c6+qR[j];t.qf=s.qf-Jd;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);bd[x]=++m<<8|tg D!m){qk=-1;Z;}x7=.7*x7+.3*I.75,1-Y(m)/nc)X m>1.1*qT+64){ua.Xw sk.Zz,sk.Zz+m);Qn+qT,Vw;E c=ua[qT];C o=0 Zg C Zr<m;Uy if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bn+=m;nx.Xd(m);uz[k].Xw hk.Zz,hk.Zz+m);e6=mx;jc.Uj(nx)H j:G.vs[k])if(ca[G.Uf==j)ca[G.H5 c=G.Zt;ca[c]=j;bj(LS+c*LK,L1[j],ag,K)D bq[k]Ws a=Yu;bp<WN>(G,k,jc);a=Yu-a;dz+=a;rs+=a;rw+=N-k-1;}}cy<WN>(jc);}Kr>Zy bp(xp&G,Jk,Zl<Qc>>&jc){Yw K=G.K;K3.mu,Ts=G.qM[Vg;Xc*K4,*be=G.be+k*G.KS;Kd dl Xj U e8 Xj;Y2(e8,512,-1)Ut if(Qh<=k&&Jq>k)e8[G.Uf=j;R Vu++)dl[r]=e8[r]<0?0:ln[r]-ly[r]+ez*E(G.xt*(G.fe[e8[r]]+G.rj[e8[r]]));U0 sc(jc Y8);E Q5=NO Ql<jc Y8;q++Ki&s=jc[q];E x=s.v-cc*(s.c6-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)H e=Hd=s.b[e];b;b&=b-1)x+=dl[e*64+V2(b)];sc[q]=x;Q5=V Q5,x)J1 rq=0;Kd
ft Xj;Ux(ft,0,Y1 ft);Ux(G.vp,0,Y1 G.vp);G.t0=0 Ql<jc Y8;q++Ws w=j9*(sc[q]-Q5)X w<-12)B w=exp(w)Kb&s=jc[q];rq+=w;G.vp[s.zo]+=w;G.t0+=w*s.c6;R e=Hd=s.b[e];b;b&=b-1)ft[e*64+V2(b)]+=w;}R Vu++)G.vp[r]/=rq;G.t0/=rq;Y2(G.zt,N,1.)Ut if(Jq<=k)G.Kp=0;X2 Qh<=k)G.Kp=V 0.,1-ft[G.Uf/rq);G.k0=k;G.nh=Wt dt=G.t0-G.qM[Vg H m=k+1;m<=N;m++)G.qM[m]+=dt*Y(N-m)/(N-k-1.);G.ds(RR,RS,RT,kn);v9(G,k+1);}Kr>Zy cy(Zl<Qc>>&jc){Yp>id(jc Y8)V7 Zr<id Y8;Uy id[i]=i;S kp=min<S>(id Y8,60);X8(id.Zz,id.Zz+kp-1,id.W9,[&]Ys{Z jc[a].v>jc[b].v;});qk=vq=-1;R q=0;q<kp;q++){Yp>r(N);C c=id[q];Yd=N;k--;){C x=uz[k][c];r[k]=x&511;c=x>>9 J1 g=0,e=0,t=0,co=jo Xk L k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x8[r[k]];t+=qR[r[k]]J1 f=(ju+g)/(ju+100.*(Uh))*100*exp(-co*qu-J9*e)X f>vq)vq=f,jb=r,dx=g;if(co<=qP&&f>qk)qk=f,dy=r;}}Zy go(xp&G,S qT){G.K<=128?f1<2>(G,qT):G.K<=256?f1<4>(G,qT):f1<8>(G,qT);}};Xf KMX=.3;O xp gd;O so bm;Wl e9(qc&jc,Y j2 Ws su=t1;t1=0;Yp>p(N);Y9)p[i]=i;sort(p.Zz,p.W9,[]Yx J x=lo[a]+hi[a],y=lo[b]+hi[b]U2 x<y||(x==y&&a<b);});gd.q9(1/(ju+88.*(Uh))Jx gd.K>(gd.pr.Xq?KMX+.2:KMX)*N)M bm.xv();gd.fg(p.Vn)T Q5=-1;Hx<6;zz++L zz){gd.fg(bm.jb.Vn);gd.k0=-1;Y2(gd.zt,N,1.);gd.bl(1/(ju+bm.dx));}gd.bk(20);gd.ds(zz?3:6,12,8,.6);bm.j2=zz?j2:0;R w=zz?30000:100;;w*=10){bm.go(gd,w)X!bm.jb.Xq||w>3000)Y0}if(bm.jb.Xq)Y0 if(bm.qk>Q5){Q5=bm.qk;jc.xv(bm.dy);qp(jc)D(zz&&Q5>0)||Yu>j2)Y0 if(bm.qk<0)gd.mu*=1.5;}bm.uz V5 X Q5>0)t1=su;Z Q5>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X3 TL=atof(envs("ROUTE_TL","4.75"));RNG zk(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fu();N Ww;L0=ze();qP=ze();Qv.Xd(N);qR.Xd(N);x8.Xd(N);d4.Xd(N);ju=0;Y9){Qv[i]=w8();qR[i]=ze();x8[i]=ze();d4[i]=ze();ju+=Qv[i];jo+=x8[i]*L0+qR[i]*d4[i];}SR.Xw(Zn)N*N,0);{u3()V7 Zr<Qx)N*N;Uy{Zj h=(Zj(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(C Q2 35)*1111+h%1111)|((h Wr)%1001<<17);}}S qQ Ww;xq.Xw N,{});km.Xw N,{})H e=0;e<qQ;e++Uk Ww-1,v Ww-1;xq[u].Z3 v);km[v].Z3 u);}lo.Xd(N);hi.Xd(N);Y9){lo[i]Ww-1;hi[i]Ww-1;}qB=ju+100.0*(Uh);qu=Ur/Q8)qP;kd();Y9)yz[i]={S(qR Qg,Qs}T ww Yv a=0;a<N;a++Ws m Yv b=0;b<N;b++)m=V m,sv(K5);ww+=m;}pg=V Ur,ju+0.7*ww)Ka Wv)Kg=(Jh);c9=.15;ya();jp(Ur/pg);z2();Yp>c7=k4([](S,Kt u5(v);}Jx c7.Xq||!zx(c7)){Zl<Wq>nl(N,0);c7 V5;fv(nl,0,&c7)D!zx(c7))Z 1;qc jc;jc.xv(c7);qp(jc)X N>=2){e9(jc,TL*.5);{S vr=0;Ud)vr+=hi[i]-lo[i];zv.xx=vr>.26*N*N&&qQ<2*N;Y vk=N>=150&&vr>.22*N*N&&qQ<3*N?.95:.95;cq(jc,zk,TL*(N<50?.962:vk),.7);jc=Js?jc:je;if(N>=50&&!Js Ws tm=Yu X fo.n)fo.uw(jc,I TL*.985,tm+TL*0.05));}}qc s=Js?jc:je;fc(s,TL*0.994)X!Js&&Yu<TL){s=je;fc(s,TL);}}TK(0)Z7<10;Uy printf("%.0f ",CT[i]*1e-6);C hs Yv x:je.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),kg,hs,vv.at)U2 0;}
