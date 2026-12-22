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
AI VI qx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fv(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned y5(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nj(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned hc(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int ng(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}static unsigned long long CT[8],T0_;
#define TK(i) {auto q_=__builtin_ia32_rdtsc();CT[i]+=q_-T0_;T0_=q_;}
#define R for(int
#define Y double
#define S int
#define Z return
#define P const
#define A static
#define Zg ;for(
#define D continue;
#define F float
#define Zj uint32_t
#define T unsigned
#define Zl vector
#define Zm uint64_t
#define Zn size_t
#define Zo j=0;j<N;j++)
#define Zp false;
#define X ;if(
#define Zr i=0;i
#define J [505]
#define Zt qj[j]
#define Zu struct
#define V s.p
#define M auto
#define Zx void
#define Zy begin()
#define Zz memcpy(
#define Z0 j=0;j<N;
#define Z1 inline
#define Z2 u=0;u<N;u++)
#define Z3 push_back(
#define Z4 qc&s
#define Z5 bool
#define Z6 R Zr
#define Z7 R k=0;k
#define O Z Zp
#define Q ){S
#define Ya P Z4,P qu&m
#define Yb Z4,P qu&m
#define Yc P Z4
#define Yd R k
#define Ye Z true;
#define Yf S a=m.a,b=m.b,c
#define C ;R
#define Yh __builtin_shuffle
#define Yi s.PO
#define Yj (VF*)
#define Yk P S
#define Yl -numeric_limits<Y>::infinity()
#define Ym alignas(32
#define Yn s.PP
#define Yo s.q4
#define Yp Zl<S
#define E ){if(
#define Yr =0;R
#define Ys (S a,S b)
#define Yt __builtin_convertvector
#define Yu 524287)
#define Yv else
#define Yw (S a,S b
#define Yx a=m.a,b=m.b,c
#define Yy fill_n
#define Yz A Z1
#define Y0 S a
#define Y1 sizeof(S)
#define Y2 break;
#define L min(
#define B ;}if(
#define U ;S
#define Y6 A constexpr
#define Y7 P F
#define Y8 .size()
#define Y9 Z6<N;i++
#define I max(
#define Xb }if(
#define Xc resize
#define Xd [&](S
#define Xe A Y
#define Xf elapsed()
#define Xg A Zx
#define Xh A S
#define Xi r.qh
#define Xj [512]
#define Xk ;Z7<N;k++
#define Xl >>19)
#define Xm w=0;w<WN;w++
#define Xn V[k]
#define Xo Z6<n;i++
#define Xp 131071)
#define Xq empty()
#define Xr s.at
#define Xs qg.ql
#define H ;Y
#define Xu &65535
#define Xv assign(
#define Xw Y z3,Y qf,Y
#define Xx i++)
#define Xy clamp(
#define Xz P Y
#define X0 copy_n
#define X1 int16_t
#define X2 Yv if(
#define X3 nth_element
#define X4 s.qn
#define X5 u][v]
#define X6 qg.qs[u]
#define X7 Yo[v]
#define X8 IN[IP]
#define X9 short
#define Va m.c
#define Vb k+1]
#define Vc s,m)
#define Vd x=V[a],y=V
#define Ve while(
#define Vf v=0;v<N;
#define Vg uint16_t
#define Vh Xl*.000002
#define Vi data()
#define Vj m.a
#define Vk V[i
#define Vl s.zs
#define Vm ;k++)
#define Vn zk.qh
#define Vo i][j]
#define Vp Xd i,S j
#define Vq r=0;r<K;r
#define Vr )C a=0;a<N;
#define Vs pw.end(),greater<F>())
#define Vt zk.qs()
#define Vu Yd=a;k
#define Vv *X4-0.002*rv
#define Vw R j:vh[k]
#define Vx __builtin_ctzll
#define Vy Yz Z5
#define Vz *Yj(m
#define V0 template
#define V1 second
#define V2 Zg Zn
#define V3 >>32)
#define V4 m.dC
#define V5 m.b
#define V6 Yc,RNG
#define V7 m.xh
#define V8 qb::qv
#define V9 0,sizeof
#define Ua Zt]
#define Ub .001*X4
#define Uc swap
#define Ud .001
#define Ue Q u
#define Uf R j
#define Ug N-1
#define Uh Va+1
#define Ui .clear()
#define Uj j:in[k]
#define Uk Ve X8>='0'&&X8<='9'
#define Ul Z4,qb&w,RNG&r,Xw qa
#define Um Gi+=m.py;s.Ei+=m.pz
#define Un 1.0
#define Uo __builtin_ctz
#define Up qf,qa
#define Uq s.zb+=V4;s.Um;s.ks(
#define Ur p[k]
#define Us memset
#define Ut P VF*
#define Uu Zl<F>
#define Uv k*KS),
#define Uw (P VH*)
#define Ux r.qs()
#define Uy qp(s);
#define Uz =(S)zd()
#define U0 >>16
#define U1 C Zo
#define U2 >>17)
#define U3 )D Y
#define U4 S((
#define U5 hi[v]
#define U6 v:xu[u]
#define U7 Z6<N;++i
#define U8 ]X v<0)O
#define U9 u2[v][Xi(L nr[v]
#define Wa lo[v]
#define Wb ze(0,Ug)
#define Wc P Yp>
#define Wd ;}Zx
#define We ;}Yv
#define Wf s.zb
#define Wg )D S
#define Wh hi[u]
#define Wi jk(s,m,1,qf)
#define Wj x=V[p1],y=V[p2
#define Wk A Z5
#define Wl KS)
#define Wm xt.qy
#define Wn Yo[u]
#define Wo Yi[b]-Yi[a]
#define Wp Yn[b]-Yn[a]
#define Wq char
#define Wr ;Z
#define Ws ){Y
#define Wt 0;Y
#define Wu R Vf v++
#define Wv (k+1)*G.KS]
#define Ww y==x||y==x+1)O
#define Wx Up,q0-1)){jg.yy
#define Wy Ys{Z(a<0||b<0)
#define Wz P Zj qQ=524287u;m.py=U4 n1&qQ
#define W0 -Yi
#define W1 [i])
#define W2 Ud+38*L.01,X4)
#define W3 first
#define W4 R Z2
#define W5 -Yn
#define W6 ;memmove
#define W7 P VI
#define W8 ;}S
#define W9 end()
#define Qa qz&&qe
#define Qb Ym)F
#define Qc St<WN
#define Qd lo[u]
#define Qe u,v)
#define Qf lo[j]
#define Qg s,zk,m
#define Qh (q5&16383)
#define Qi R t=0;t
#define Qj V2 q=0;q
#define Qk Q p1=Vj,p2=Va
#define Ql X3(pw.Zy,pw.Zy
#define Qm Q Yx=m.j,d=Uh
#define Qn Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qo Xl)-U4 o1 Xl+(o2 Xl+(o3 Xl
#define Qp pz+=U4 t U2+(z U2)-U4 l U2
#define Qq {0,1,2,3,4,5,6
#define Qr S(x5 W1,X1(lo W1,X1(hi W1
#define Qs v5[Xi(xe)]
#define Qt I 0.,ph.xa-td)-tb-1.e-12
#define Qu (Zn
#define Qw S k
#define Qx (Zj)
#define Qy qu&m
#define Qz m.pz
#define Q0 ;}Yz Zx
#define Q1 (IN[IP++]-
#define Q2 (S)(((Zm)
#define Q3 Vp E i<0||j==N)Z 0.;S
#define Q4 top
#define Q5 A Zl
#define Q6 Yz Y
#define Q7 (Y
#define Q8 J J
#define Q9 O S
#define Ja P{Z
#define Jb x5[j]
#define Jc 2*i+1],VI
#define Jd sr(Qe&Xp+((sr(Qe U2<<19
#define Je zm>=0?zm:k2[Vt&4095]/z3
#define Jf );Qz=U4 n1 Xl+(n2 Xl+(n3
#define Jg 1ULL<<
#define Jh ;}Y
#define Ji 0;S
#define Jj L 1.,
#define Jk w.q1
#define Jl Vm if(k
#define Jm hi[j]
#define Jn Uf=0;j
#define Jo jb.p.Xq
#define Jp Z6<8;Xx
#define Jq Wl*p;v
#define Jr Z6<K/8;Xx{VF
#define Js v3[x]+vi[y]-
#define Jt w]&~s.b[w]X
#define Ju 0xD6E8FEB86659FD93ull
#define Jv ++Q
#define Jw ;P Z5
#define Jx +=8){VF
#define Jy w.zg(m)
#define Jz (q5&8191)==0
#define J0 SR[Qu)a*N+b]
#define J1 Ya Q Yx=Va,d4=b-a,d5
#define J2 py+=U4 t&Xp+(z&Xp)-U4
#define J3 nc>2*Zn(zu)+256)yf(zu
#define J4 )X
#define J5 C Z2
#define J6 A F
#define J7 520]
#define J8 32)
#define J9 Y6 S
#define Ka R Zo
#define Kb qd[X5
#define Kc ){M
#define Kd ra[Ua
#define Ke ca[Ua
#define Kf xq::qH
#define Kg 1]:N
#define Kh zu[j]
#define Ki V0<S WN
#define Kj )v->reserve
#define Kk S v){Z
#define Kl Y qf,Y qa
#define Km Z7<N;++k
#define Kn C j=0;j
#define Ko ue+(b-a)
#define Kp P Qc>&s=x9
#define Kq w=0;w<W;w++
#define Kr O V7=2;Vj=a;V5=b;Va
#define Ks 56&15)<v4&&na)u=xx[(
#define Kt &](VI q)AL{VI x=qx(qK
#define Ku Wr(Js(q&Yu*Ub+(q Vh)
#define Kv Y7 cc=G.xs*qw/G.j8*G
#define Kw ly=&e8[Wv,*ln=&ru[Wv
#define Kx a,b)
#define Ky [n++]
#define Kz jd[u]
#define K0 Vk-1]
#define K1 i,j)
#define K2 s.ze(Vj,Va)
#define K3 ++zy){U7 Ws qm=-1e6
#define K4 0;r<2;r++){P X9 sh
#define K5 0;e<WN;e++)for(Zm b
#define K6 v=0;Uk)v=v*10+Q1'0'
#define K7 F(sv(K1)+d*F(rv(K1
#define K8 if(Ke==j)Ke=qH,rq(Zt
#define K9 U4 o1&qQ)+(o2&qQ)+(o3
#define Ha J2 l&Xp+(h&Xp);m.Qp
#define Hb v=ky[u][Xi(J8]Xu;if
#define Hc Q3 x=Vk],y=V[j];T
#define Hd i,J8;a=sp(a)*F(occ
#define He Ut l=(Ut)(LS+c*LK),
#define Hf 0.0
#define Hg .002
#define Hh copy
#define Hi ;M
#define Hj 506]
#define Hk };Zu
#define Hl V[c
#define Hm w.qy
#define Hn jw&&q2
#define Ho for(M
#define Hp &&Xs>=4
#define Hq qS[i]
#define Hr pair<S,S
#define Hs w.xp(s
#define Ht R zy=0;zy
#define Hu vk.x0(s)
#define Hv Z4,qb&w,P
#define Hw qS=Yj(al+Uv
#define Hx *qw,-0.5*z2,2.0*z2
#define Hy i=Ug;i>=0;i--Ue=p3
#define Hz AL{Yk i=ci[q],j=cj
#define H0 if(Kd==j)Kd=qH,Us(qQ
#define H1 Ua=Kf;Uf:G.in[k]Q
#define H2 Z6<n8;Xx{VF y=l[i]
#define H3 [i]-v3[j]:qo[Vo-vi
#define H4 ;Zj l=sr(x,v),h=sr
#define H5 sr(y,v);m.Ha+(h U2
#define H6 jv+jk(s,h,1,qf)+k7
#define H7 s);zz();me(qe);zp(
Zu RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm qs(){s^=s<<13;s^=s>>7;s^=s<<17;Z s Jh uni(){Z(qs()>>11)*(Un/9007199254740992.0)W8 qh(S n){Z(S)(((qs()V3*(Zm)Qx n)V3;}};A P Wq*envs(P Wq*k,P Wq*d){P Wq*v=getenv(k)Wr v?v:d;}Q5<Wq>IN;A Zn IP=0;Xg fj(){IN.Xc(1<<22);Zn jz=0 Zg;;E jz==IN Y8)IN.Xc(IN Y8*2);Zn r=fread(IN.Vi+jz,1,IN Y8-jz,stdin)X r==0)Y2 jz+=r;}IN.Xc(jz);IN.Z3 0);}Xg us(){Ve X8&&(X8==' '||X8=='\n'||X8=='\r'||X8=='\t'||X8=='\v'||X8=='\f'))IP++;}A ll zd(){us();ll K6)Wr v;}Xe wu(){us()H K6)X X8=='.'){IP++H f=0.1;Uk){v+=Q1'0')*f;f*=0.1;}}Z v;}Xh N;A ll L0,qP;Q5<Y>Qv;Q5<ll>qR,x5,ds;Q5<Zj>SR;Q5<Yp>>xu,kj;A Yp>lo,hi;Xe jp,qB;Yz Zj sr Wy?0u:J0;}Q6 sv Wy?Hf:Q7)(J0&0x1FFFFu)*0.001;}Q6 rv Wy?Hf:Q7)(J0 U2*0.001;}Q6 wg(Y G){Z qB==0?Hf:log(I jp+G,1e-12));}Xe qw=Un;Q6 wh(Y G,Y qn,Y dG E qB==0)Z Hf;if(qn>Un||jp+G+dG<Un)Z wg(G+dG)-wg(G)H x=dG*qn;if(x>=0.05||x<=-0.05)Z wg(G+dG)-wg(G)Wr x*(Un-x*(0.5-x*(Un/3.0-x*0.25)));}Q6 dw(Y z Ws zc=z>-20.0?z:-20.0;zc=zc<Hf?zc:Hf;int32_t wv=(int32_t)(12102203.0f*(F)zc+1064986823.0f);F r;Zz&r,&wv,sizeof r)H v=z>-20.0?Q7)r:Hf;Z z>=Hf?Un:v;}Wk xd;A ll ji;A ll jq(Wc&p){ll ctx=0,c=ji;R a:p){c+=x5[a]*ctx;ctx+=qR[a];}Z c;}Xg yg(Wc&p,ll&Gi,ll&Ei){Gi=Ei=0;Z7+1<N Vm{Zj v=SR[Qu)Ur*N+p[Vb];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xg dx(Wc&p,Y&G,Y&qH){ll Gi,Ei;yg(p,Gi,Ei);G=(Qn;}Xe dy(Wc&p Ws G,qH;dx(p,G,qH)Wr wg(G)-Q7)jq(p)/Q7)qP-0.002*qH;}Wk zx(Wc&p E(S)p Y8!=N)O Yp>q4(N,-1)Xk E Ur<0||Ur>=N||q4[Ur]!=-1)O q4[Ur]=k;}W4{if(q4[u]<Qd||q4[u]>Wh)O R U6)if(q4[u]>=q4[v])O}Ye}Zu ry{S o,p;X1 e,l;};A ry yh J;A Yp>p3;Xh kk=0;Q5<Zm>kl,kd;Vy ww Ys{Z(kl[Qu)a*kk+(b>>6)]>>(b&63))&1ULL;}Vy wx Ys{P Zm*da=&kd[Qu)a*kk],*ab=&kl[Qu)b*kk]C w=0;w<kk;++w)if(da[w]&ab[w])Ye O}Vy p4 Ys{Z a!=b&&!ww(Kx&&I lo[a]+1,lo[b])<=L hi[a]+1,hi[b])&&!wx(Kx;}CW Xg j2(){Yp>km(N,0)J5 R U6)km[v]++;p3 Ui;Yp>st;W4 if(!km[u])st.Z3 u);Ve!st.Xq Ue=st.back();st.pop_back();p3.Z3 u)C U6)if(--km[v]==0)st.Z3 v)W8 W=(N+63)/64;kk=W;Zl<Zm>wy(Qu)N*W,0),c9(Qu)N*W,0)C Hy[i]C U6){wy[Qu)u*W+v/64]|=Jg(v%64)C Kq)wy[Qu)u*W+w]|=wy[Qu)v*W+w];}}Y9 Q v=p3[i]C u:kj[v]){c9[Qu)v*W+u/64]|=Jg(u%64)C Kq)c9[Qu)v*W+w]|=c9[Qu)u*W+w];}}kl=c9;kd=wy;M yl=[&](P Zl<Zm>&bs,S u){Yp>vh;R Kq){Zm x=bs[Qu)u*W+w];Ve x Q b=Vx(x);vh.Z3 w*64+b);x&=x-1;}}Z vh;}C round=0;round<4;round++){Z5 jr=Zp R Hy[i];Yp>d=yl(wy,u)X d.Xq)D Yp>hs;R v:d)hs.Z3 U5);sort(hs.Zy,hs.W9)U qm=Wh V2 k=0;k<hs Y8 Vm qm=L qm,hs[k]-(S)(k+1)J4 qm<Wh){Wh=qm;jr=true;}}Y9 Q v=p3[i];Yp>a=yl(c9,v)X a.Xq)D Yp>ls;R u:a)ls.Z3 Qd);sort(ls.rbegin(),ls.rend())U qm=Wa V2 k=0;k<ls Y8 Vm qm=I qm,ls[k]+(S)(k+1)J4 qm>Wa){Wa=qm;jr=true;}Xb!jr)Y2}}Wk fk(P Zl<Wq>&kn,S q8,Yp>*vh=nullptr){Yp>km(N,0)J5 if(!kn[u])R U6)km[v]++;Zl<Yp>>ut(N+1);priority_queue<Hr>,Zl<Hr>>,greater<Hr>>>p5;M ym=Xd v,Qw E Wa<=k)p5.push({U5,v});Yv ut[Wa].Z3 v);}J5 if(!kn[u]&&km[u]==0)ym(u,q8);Yd=q8;k<N Vm{R v:ut[k])p5.push({U5,v});ut[k]Ui X p5.Xq)O M[h,v]=p5.Q4();p5.pop(J4 h<k)O if(vh)vh->Z3 v)C w:xu[v])if(--km[w]==0)ym(w,k+1);}Ye}V0<class wz,class dz>A Yp>vy(wz ko,dz d3){Yp>kq(N),bi(N),vm;Zl<Wq>kn(N)C Vf++v){kq[v]=kj[v]Y8;++bi[U5];}Km Q ql=0,w0=k Zg;w0<N;++w0){ql+=bi[w0]X ql>=w0-k+1)Y2}S qm=-1,zo=k?vm.back():-1;Y zl=Yl C Vf++v E kn[v]||kq[v]||Wa>k||U5>w0||U5<k U3 x=ko(zo,v)X x>zl){qm=v;zl=x;}Xb qm<0)Z{};vm.Z3 qm);kn[qm]=1;--bi[hi[qm]]C v:xu[qm])--kq[v];d3(qm);}Z vm;}A Yp>kr(P function<Y(S,S)>
&ko){Z vy(ko,[](S){});}A Yp>vz(Wc&fl){Yp>p6(N)Xk)p6[fl[k]]=k;Z kr(Xd,Kk-Q7)p6[v];});}Xe v0=Un;Q6 wEdge Ys{Z sv(Kx-0.002*v0*rv(Kx;}Xe uu(Kk qR[v]==0?1e18:Q7)x5[v]/Q7)qR[v];}HX A Zj qd Q8;Ym)Xh fm J Xj;J6 yo;Zu rz{S v;rz(ll x=0):v(S(x)){}operator ll()Ja v;}Hk qc{Yp>p,q4;rz PO[J7,PP[J7;Zj zs Xj={}U lw Xj={};ll zb=0,Gi=0,Ei=Wt G=0,qH=0,qn=Un;Zx ks(){G=(Qn;qn=(jp+G>=Un)?(Un/(jp+G)):2.0 Wd xv(Wc&r3){p=r3;q4.Xv N,0);Wb;zb=jq(p);yg(p,Gi,Ei);ks()Wd ze(Y0,S c){Vu<=c Vm{q4[Ur]=k;PO[Vb=PO[k]+qR[Ur];PP[Vb=PP[k]+x5[Ur];}Yd=I a-1,0);k<=c Vm uv(k)Wd uv(Qw Ue=Ur U v=k+1<N?p[Vb:N;zs[u]=v<N?Kb:0;lw[u]=X1(fm[X5)Jh qE()Ja wg(G)-Q7)zb*qw-0.002*qH W8 at(Qw)Ja(k<0||k>=N)?-1:Ur;}Hk qu{S xh=0,a=0,b=0,c=0,py=0,pz=0,j=0;ll dC=0;};Yz Zj uw Ys{Z a<0||b<0?0u:qd[a][b]Q0 xl(Yc,Qy Q Yx=Va;S pa=Xr(a-1),x1=V[a],xb=V[b-1],y1=V[b],yc=Hl],nc=Xr(c+1);Zj o1=uw(pa,x1),o2=uw(xb,y1),o3=uw(yc,nc),n1=uw(pa,y1),n2=uw(yc,x1),n3=uw(xb,nc);Wz)+(n2&qQ)+(n3&qQ))-K9&qQ)Jf Qo);ll OA=Wo,PA=Wp,OB=Yi[c+1]W0[b],PB=Yn[c+1]W5[b];V4=OB*PA-OA*PB;}Vy qk(J1=c-b+1;if(d4<=d5){Vu<b Vm R y:xu[Xn]Q q=Yo[y]X q>=b&&q<=c)O}}Yv{Yd=b;k<=c Vm R x:kj[Xn]Q q=Yo[x]X q>=a&&q<b)O}}Ye}Vy vj(J1=c-b+1;Vu<b Jl+d5>hi[Xn])O Yd=b;k<=c Jl-d4<lo[Xn])O Z qk(Vc Q0 ux(Yb Q*p=V.Vi+Vj,x=V5-Vj,y=Uh-V5,t J X x<y){Zz t,p,Y1*x)W6(p,p+x,Y1*y);Zz p+y,t,Y1*x)We{Zz t,p+x,Y1*y)W6(p+y,p,Y1*x);Zz p,t,Y1*y);}K2 Q0 wi(Yc,Qy Qk;S Wj],a=Xr(p1-1),b=V[p1+1],c=V[p2-1],d=Xr(p2+1);Zj o1=uw(a,x),o2=uw(x,b),o3=uw(c,y),o4=uw(y,d),n1=uw(a,y),n2=uw(y,b),n3=uw(c,x),n4=uw(x,d);Wz)+(n2&qQ)+(n3&qQ)+(n4&qQ))-K9&qQ)+(o4&qQ)Jf Xl+(n4 Qo+(o4 Xl);ll OM=Yi[p2]W0[p1+1],PM=Yn[p2]W5[p1+1];V4=(qR[y]-qR[x])*PM+qR[y]*x5[x]+OM*x5[x]-qR[x]*x5[y]-OM*x5[y];}Vy xw(Ya Qk,Wj]C z:xu[x]Q q=Yo[z]X q>p1&&q<=p2)O}R z:kj[y]Q q=Yo[z]X q>=p1&&q<p2)O}Ye}Vy v1(Ya Qk,Wj]X hi[x]<p2||lo[y]>p1)O Z xw(Vc Q0 wj(Yb){Uc(V[Vj],V[Va]);K2;}Yz S p7(RNG&zk E N<=1)Z 1;Zm r=Vt;Zj r4=Qx(r V3,r5=Qx r;S lim=(r5<3435973837u)?L Ug,12):(Ug)Wr 1+Q2 r4*Qx lim)V3;}Q5<Yp>>q7;A Yp>v2,jd;Xe v3 J,vi J,qo Q8,je,uy,kt;Xh q0;Xe bj Q8,ga;A ll d6 Q8;Xh d7 J,w1 J;Xg uz(){W4{S l=0,n=0;ll a J;Wu)if(u!=v E ww(Qe||U5<=Qd)++l;X2!ww(v,u)&&Wa<Wh)a Ky=qR[v]*x5[u]-qR[u]*x5[v];}sort(a,a+n);ll*p=d6[u];p[l]=0;Z7<n;++k)p[l+Vb=p[l+k]+a[k]U x=d7[u]=I l,Qd),y=w1[u]=L l+n,Wh);ll z6=*min_element(p+x,p+y+1);Yd=x;k<=y Vm Ur-=z6;}W4 Wu Q l=I d7[u],d7[v]-1),r=L w1[u],w1[v]-1)X l>r){bj[X5=1e5;D}M f=Xd k){Z d6[u][k]+d6[v][Vb;};Ve l<r Q m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yv r=m;}bj[X5=qw*f(l);}}Xg jj(Y t){je=.72;uy=.55;kt=.48;q0=4;R u=0;u<N;++u)R Vf++v)qo[X5=p4(Qe?sv(Qe*t-Hg*rv(Qe-ga*bj[X5:-1e9;Ht<q0;K3,V1=qm;R Z0++j Ws q=zy%2?qo[j]H3[j]X q>qm)V1=qm,qm=q;X2 q>V1)V1=q B qm<-10)qm=0;if(V1<-10)V1=qm;Y&x=zy%2?vi[i]:v3[i];x=.55*x+.45*(uy*V1+(1-uy)*qm);}}}Xg js(Yc){Ht<2;K3;R Z0++j E Yo[zy%2?i:j]==1+Yo[zy%2?j:i]U3 q=zy%2?qo[j]H3[j];qm=I q,qm)B qm<-10 U3&x=zy%2?vi[i]:v3[i];x=(x+qm)*.5;}}}Xg zz(){q7.Xv N,{}Vr++a Kc&ja=q7[a]C b=0;b<N;++b)if(p4(Kx)ja.Z3 b)U ql=L 24,S(ja Y8));partial_sort(ja.Zy,ja.Zy+ql,ja.W9,Xd x,S y){Z qo[a][x]-je*vi[x]>qo[a][y]-je*vi[y];});ja.Xc(ql);}v2.Xv(Zn)N*24,0);jd.Xv N,0 Vr++a){jd[a]=(S)q7[a]Y8;Hh(q7[a].Zy,q7[a].W9,v2.Zy+Qu)a*24);}}Zu p8{S qs J[16];T Wq gb J[16][16],x6 J[16];Zx vn(){Y9)Jn<ql;j Jv n=0;Z7<ql Vm if(qs[i][k]>=0&&qs[i][k]!=qs[Vo)gb[Vo Ky=k;x6[Vo=n;}}S p9(S i,S j,T ua Q n=x6[Vo;Z n?gb[Vo[(ua*n)>>8]:j W8 ql=0,qj=Wt ke[16]{};Zx d8(Yc,Y ku E ql
==16 Q bk=0,d9=-1,w2=Ji r6[16]{};Z7<Ug;++k Kc ja=qs[Xn]Kn<16;j++)r6[j]+=ja[j]==V[Vb;}Z6<16;i++E r6[i]>d9)d9=r6[i],bk=i;if(ke[i]<ke[w2])w2=i;}qj=d9*10>=N*9?bk:w2;if(ku<ke[qj])Z;}ke[qj]=ku;U7)qs[Vk]][qj]=Xr(i+1);qj=(qj+1)&15;ql=L ql+1,16);vn();}};A p8 qg;Xh za J,zf J;Xh ub J,xx J,na;Xh gc,v4;Xe gf,yp;Xg j3(V6&zk E N<4)Z;Xe ev J,w3 J;Z6+1<N;++i Q a=Vk],b=Vk+1];ev[i]=sv(Kx Vv(Kx U w4 Yr j=0;j<Xs;j++)w4+=qg.qs[a][j]==b;ub[a]=w4;ev[i]+=gf*(Ud+40*X4)*w4/16.;w3[i]=ev[i];}na=0;ub[V.back()]Yr Zo if(ub[j]<gc)xx[na++]=j;S gg=((Ug)*58)/100;X3(w3,w3+gg,w3+(Ug))H thr=w3[gg]U q8=0;U7 E i+1==N||ev[i]<thr||i-q8+1>=16||!Vn(16)){Yd=q8;k<=i;++k){za[Xn]=i-k+1;zf[Xn]=k-q8+1;}q8=i+1;}}}Xh v5 J,xe=0;Xe yq J;Xg kv(Yc){A pair<Y,S>xa J;S n=0;Z7+1<N;++k Q a=Xn,b=V[Vb H v=sv(Kx Vv(Kx;xa Ky={v-I v,yq[a])-kt*vi[b],a};}xe=I 1,L n,N/10));X3(xa,xa+xe-1,xa+n);Z6<xe;++i)v5[i]=xa[i].V1;}Wk kf(V6&zk,Qy,T qe=0){Zm r0=Vt;Zj b0=Qx(r0 V3,b1=Qx r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)Q x=Q2 b1*Qx N)V3,y;{Yk xb=Yo[v5[((b1 U0)*Qx xe)U0]],msk=-(S)((xe!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yk px=V[x];P Zj cs=L qe?qe:24u,Qx jd[px]);Zm r1=Vt U v6=0;if(qe Hp&&(r1 V3<1073741824u Q v=qg.qs[px][Vn(Xs)U8 y=X7;}X2!cs||Qx(r1 V3<687194767u)y=Q2 Qx r1*Qx N)V3;Yv{Zj k1=1u+Qx(((Zm)Qx r1*cs)V3 U yr=v2[Qu)px*24+Vn((S)k1)];y=Yo[yr&0xFFFF];v6=yr U0 B Ww Zm r2=Vt U r7=(qe||Qx(r2 V3<2576980378u)?L 6,N):N;S j4=1+Q2 Qx r2*Qx r7)V3 Jw lt=x<y;Z5 sd=(r2&1ULL)!=0;if(v6&&((r2>>40)&3ULL))sd=(v6==2)X qe&&((r2>>42)&7ULL)<3ULL Q r8=sd?za[V[y]]:zf[px];j4=r8 W8 a1=sd?x+1:I 0,x-j4+1),b1p=sd?y:x+1,c1=sd?L Ug,y+j4-1):y-1;S b2=sd?L x,y+j4):I y+1,x-j4+1);V7=0;Vj=lt?a1:y;V5=lt?b1p:b2;Va=lt?c1:x;xl(Vc;Ye}if(N>=3&&b1<1073741824u Q p1=Vn(N),d=1+p7(zk),p2=p1+d;if(p2>=N)O V7=1;Vj=p1;Va=p2;V5=-1;wi(Vc;Ye}Zj rl=Qx(Vt V3 U jz=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jz=4+Vn(5)U d=p7(zk),i=Vn(N)Jw fw=(Vt&1ULL)!=0;V7=0;Vj=fw?i:i-d;V5=fw?i+jz:i;Va=fw?i+jz+d-1:i+jz-1;if(Vj<0||V5<=Vj||Va<V5||Va>=N)O xl(Vc;Ye}Vy r9(V6&zk,Qy,S ka,S uc){Zm r=Vt U x=Vn(N),y X(r&7)<2&&xe)x=Yo[v5[Vn(xe)]]U u=V[x]X(r&24)&&Kz)y=Yo[v2[24*u+Vn(1+Vn(L 12,Kz)))]Xu];X2(r&J8 Hp Q v=X6[Vn(Xs)U8 y=X7 We y=Vn(N)X Ww Y0=L x+1,y),c=I x+1,y)U p=1+Vn(ka),q=1+Vn(ka)X(r&192)==0)p=za[V[y]],q=zf[u]X((r>>12)&15)<(T)uc)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q We b=a+p,d=c+q;if(a<0||b>=c||d>N)Kr=d-1;m.j=c;M bl=Vp Q x=Xr(i-1),y=Xr(j-1),v=Xr(i),w=Xr(j)H4(y,w),t=sr(x,w),z=H5);};bl(a,c);bl(b,d);V4=(Yi[d]W0[b])*(Yn[c]W5[a])-(Yn[d]W5[b])*(Yi[c]W0[a]);Ye}Vy ud(Ya Qm;Vu<b Vm R v:xu[Xn])if(X7>=b&&X7<d)O Yd=c;k<d Vm R v:kj[Xn])if(X7>=b&&X7<c)O Ye}Vy w5(Ya Qm;Vu<b Jl+d-b>hi[Xn])O Yd=c;k<d Jl+a-c<lo[Xn])Q9 xr=d-c-(b-a)X xr)Yd=b;k<c Jl+xr<lo[Xn]||k+xr>hi[Xn])O Z ud(Vc;}Xg wk(Yb Qm;S ue J;M p=V.Vi;Hh(p+a,p+b,ue);Hh(p+c,p+d,Ko)W6(p+a+(d-c),p+b,(c-b)*Y1);Hh(ue,Ko,p+d-(b-a));Hh(Ko,Ko+(d-c),p+a);s.ze(a,d-1);}Vy v7(Ya){Z V7==2?w5(Vc:V7==0?vj(Vc:v1(Vc Q0 j5(Yb E V7==2)wk(Vc;X2 V7==0)ux(Vc;Yv wj(Vc;Uq);}Q6 jk(Ya,S w6,Y qf=Un E w6==0)Z-Q7)V4*qw;Xz v=wh(s.G,X4,Q7)m.py*0.001)-qf*Q7)V4*qw-Q7)Qz*2e-6;Z(Wf+V4>qP&&V4>0)?Yl:v;}Xe u0(V6&zk,S w6 Ws fn=Ji nb Yr it=0;it<4000&&nb<600;it++){qu m X!kf(Qg)U3 d=jk(s,m,w6)X d<0&&isfinite(d)){fn+=-d;nb++;}}Z nb?(fn/nb)/0.9:1e-6;}A qc jb;Xe j6=Yl;Xg qp(Yc E Wf>qP)Z;Y f=s.qE(J4 f>j6){j6=f;jb=s;}}Zu qb{J9 qr=1000000;Z5 zt=Zp S qy=0,q1 J={},qO[J7
,zi J;Ym)X1 w7[528]{},w8[528]{},qo[528]{},nd[32],ne[32];Zx nf(Y0,S e){R g=a>>4;g<=(e-1)>>4;g++)nd[g]=ng(*Uw(w7+16*g)),ne[g]=ng(*Uw(w8+16*g))Wd ni(Yc){Km Q&w=zi[Xn];w=Xy w+(qO[k]?2:-1),4,20);}xv(s);Km)q1[Vb=q1[k]+qO[k];qy=q1[N];}Xh qv(S v,Qw){Z I{0,Wa-k,k-U5})Wd kg(Yc,Qw Q v=Xn;w7[k]=Wa-k;w8[k]=k-U5;qo[k]=zi[v];qO[k]=qo[k]*qv(v,k)Wd xv(Yc){Km)kg(s,k);Yd=N;k<528 Vm w7[k]=w8[k]=-9999;R g=0;g<32;g++)nd[g]=ne[g]=-9999;nf(0,N)W8 zg(P Qy)Ja qy?q1[Uh]-q1[Vj]:0 W8 fo(Y0,S e,S sh)P{S z=0;Vu<e Vm{Yk d=I{0,w7[k]-sh,w8[k]+sh}J4 d>8)Z qr;z+=d*qo[k];}Z z W8 v8 Yw,S e)P{A P VH id=Qq,7,8,9,10,11,12,13,14,15};T wl[2][2]={}C r=K4=r?a-b:e-b,z7=r?b:a,to=r?e:b,g0=z7>>4,g1=(to-1)>>4,i0=(z7+15)>>4,i1=to>>4;R h=g0>>4;h<=g1>>4;h++){VH x=(Uw nd)[h]-sh,y=(Uw ne)[h]+sh;x=x>y?x:y;P VH q=id+X9(h*16)X!nj((x>8)&(q>=i0)&(q<i1)))Z qr;wl[r][h]=hc((x>0)&(q>=g0)&(q<=g1));}Xb!(wl[0][0]|wl[0][1]|wl[1][0]|wl[1][1]))Z 0;VH fn{},bad{}C r=K4=r?a-b:e-b,z7=r?b:a,to=r?e:b;R h=0;h<2;h++)for(T f=wl[r][h];f;f&=f-1,f&=f-1){Yk g=h*16+(Uo(f)>>1);P VH k=id+X9(g*16);VH u=(Uw w7)[g]-sh,v=(Uw w8)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=z7)&(k<to)?u:(VH){};bad|=u>8;fn+=u*(Uw qo)[g];}Xb!nj(bad))Z qr;VI t=((VI)fn<<16 U0)+((VI)fn U0)Wr t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}V0<class nk>S xp(Ya,S kw,nk)P{if(zt)Z 0;P Yf=Va,j=m.j,d=c+1;S z;if(V7==2){z=0;Yk t[3][3]={{a,b,d-b},{j,d,a-j},{b,j,d-j-b+a}}Zg M&q:t){Yk x=fo(q[0],q[1],q[2]J4 x==qr)Z x;z+=x;}Z z-kw B V7 Q Vd[c],u=qv(x,c),v=qv(y,a)X I Qe>8)Z qr;Z qo[a]*u+qo[c]*v-qO[a]-qO[c]B w8[a]+c-b+1>8||w7[b]+b-a>8)Z qr;z=v8(a,b,d)Wr z==qr?z:z-kw Wd jl(Ya,S q6 E zt)Z;Yk bn=qy;qy+=q6;Yk a=Vj,c=Va;if(V7==1){kg(s,a);kg(s,c)We Vu<=c;++k)kg(s,k);nf(a,c+1)X qy){Yd=bn?a:0;k<=(bn?c:Ug);++k)q1[Vb=q1[k]+qO[k]X bn&&q6)Yd=c+2;k<=N Vm q1[k]+=q6;}}};Xe gh;A Xz uf=0.253,gi=1.29,u1=1.16;A Xz hd=2.4;Xg w9(Yc,S u Q i=Wn,ql=Wt r=1./(W2)H xa[24],z2=0.002+100.0*X4;S*ja=v2.Vi+24*u;R v:q7[u]Q j=X7,p=Xr(j-1)H uv=sv(Qe Vv(Qe,he=sv(p,v)Vv(p,v)U dv=V8(v,i+(i<j)),du=V8(u,j-(i<j));ll re,rg;if(i<j){ll om=Yi[j]W0[i+1],pm=Yn[j]W5[i+1];re=qR[v]*pm-x5[v]*om;rg=om*x5[u]-pm*qR[u]We{ll om1=Yi[i+1]W0[j+1],pm1=Yn[i+1]W5[j+1],om2=Yi[i]W0[j],pm2=Yn[i]W5[j];re=om1*x5[v]-pm1*qR[v];rg=qR[u]*pm2-x5[u]*om2 Jh gj=z2*L 0.5,0.06*dv)+Xy 0.65*Y(re)Hx)H gk=z2*L 0.5,0.06*du)+Xy 0.65*Y(rg)Hx)U yr=((gj<=gk?2:1)<<16)|v;Y ys=p<0?0:he-v3[p]H zl=uv-gh*bj[X5-kt*ys-(1-kt)*vi[v]*je-L gj,gk)-z2*(0.25*abs(i-j)/N)X p>=0)zl-=yp*z2*(ub[p]/16.0)X v==q7[u].front())zl+=.35*z2;Y z=uv*r,reg=z-(vi[v]+v3[u])*r,di=abs(i+1-j),hf=r*bj[X5 H pu=rg*(r*qw),pv=re*(r*qw)H kx=Xy L pu+.1*du,pv+.1*dv),-1.,3.)H xt=.29*L 8.,.2*L du,dv))-.74*Jj.2*du)-.54*Jj.2*dv)H xy=1.9*z+3.02*reg-1.16*I 0.,reg)-1.18*ys*r-1.37*Jj hf);xy+=xt-.4*L 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q7[u].front());xy-=gi*(p>=0?ub[p]/16.:0.);xy-=u1*(.39*Xy pu,-1.,3.)+.25*Xy pv,-1.,3.)-.24*Xy L pu,pv),-1.,2.)+.71*kx+.51*Xy kx,0.,2.));zl=(1.-uf)*zl*(r*4.9)+uf*xy-hd*(i+1==j)U k=ql++;Ve k&&xa[k-1]<zl){xa[k]=xa[k-1];ja[k]=ja[k-1];--k;}xa[k]=zl;ja[k]=yr;}}Xe jt(Yc Ws fn=Hf;R Vf++v)fn+=abs(Y(qR[v])*Yn[N]-Y(x5[v])*Yi[N])*qw;Z Xy 0.003*N/(fn+0.1),0.45,4.0);}Xh ky J[32],mc[25][32];Xg md(S u,T sh Q cs=L sh,(T)Kz);Z6<32;++i Q h=mc[cs][i];ky[u][i]=cs?v2[u*24+h]:u;}}Xg me(T sh){Z6<=N;Xx qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Ws gl=0,g=Ji j Yr i=1;i<=k;++i)g+=Un/i;Z6<k;++i){gl+=g/k;g-=Un/(i+1);Ve j<32&&(j+.5)<32*gl)mc[k
][j++]=i;}}R u=0;u<N;++u){md(u,sh)C Vf++v)Kb=(Jd);}}Xh mf=2,hg=6,mg=3;Vy gm(V6&zk,Qy){Zm r=Vt U u=U4 Zm(Zj(r))*N)V3 X S(r>>Ks(r U0 Xu)*na)U0];X2(r&3)==0&&xe)u=v5[((r U0 Xu)*xe)U0]U id=0,x=Wn,e=ky[u][(r>>35)&31]U v=e Xu;if(U4 r>>47)&7)<mf Hp){id=((r>>56)*Xs)>>8;v=X6[id]X v<0||Xr(x+1)==v){id=qg.p9(u,id,(r>>4)&255);v=X6[id U8}e=v W8 y=X7 X Ww Z5 xm=x<y;Z5 q9=((e U0)&&((r>>40)&3))?Z5(e U2:Z5(r>>42&1)U j4=1+U4(r>>50 Xu)*hg)>>14)X U4 r>>43)&7)<mg)j4=q9?za[v]:zf[u];{if(q9?(x+S(xm)<Wa-8||x+S(xm)>U5+8):(y-S(xm)<Qd-8||y-S(xm)>Wh+8))O Xb!(e U0)&&mf>S(r>>47&7)Hp Q bo=id;j4=1;if(q9){Ve y+j4<N&&qg.qs[V[y+j4-1]][bo]==V[y+j4])++j4 We{Ve x>=j4&&qg.qs[V[x-j4]][bo]==V[x+1-j4])++j4;}}S z=q9?y+j4:x+1-j4;Y0=Vj=xm?L x+1,I 0,z)):y;S b=V5=xm?(q9?y:x+1):L x,I y+1,z))U c=xm?I y,L N,z)):x+1;Va=c-1;S i=a?V[a-Kg,j=V[b-1],k=Hl-1],qS=V[a],qO=V[b],qM=c==N?N:Hl];Zj g=qd[i][qO]+qd[j][qM]+qd[k][qS],h=Vl[i]+Vl[j]+Vl[k];m.py=S(g&Yu-S(h&Yu;Qz=S(g Xl-S(h Xl;V4=(Yi[c]W0[b])*(Wp)-(Yn[c]W5[b])*(Wo);Ye}Xh kh J[6],xc J,fo;Xe gn,x7;A X1 jf Q8;Yz S kz(Yc,Y0,S c Ue=V[a-1],v=Hl-1],Vd[c]Wr jf[u][y]+jf[v][x]-jf[u][x]-jf[v][y];}Xg ug(Yc,S u Q a=Wn+1,n=0,k[6]X a<N)R z=0;z<Kz;z Jv b=Yo[v2[24*u+z]Xu]U d=abs(b-a)X!b||d<2 Wg v=V[b-1],Vd[b]U qS=V8(x,b)+V8(y,a)U qP=V8(u,b-1)+V8(v,a-1)U g=kz(s,Kx-S(gn*28000*Q7(d)/N+.16*L 9,L qS,qP)))J4 n>=6&&g<=k[5]Wg t=L n,5);Ve t&&k[t-1]<g)k[t]=k[t-1],kh[u][t]=kh[u][t-1],--t;k[t]=g;kh[u][t]=y;n=L 6,n+1);}xc[u]=n;}Vy gp(V6&r,Qy,S ka,S uc Ue=Xi(N),x=Wn+1 X!xc[u]||x>=N)Q9 y=Yo[kh[u][Xi(1+Xi(xc[u]))]]X x>y)Uc(x,y)X!x||x+1>=y)O Y0=0,b=0,c=0,d=Wt qm=-1e99;Jn<fo;j++){Zm w=Ux U i=1+U4(w V3*ka)V3 U k=(w&15)<(T)uc?i:1+U4(w>>8 Xu)*ka)U0)U qS=x-(w&16?i:0),qM=y-(w&16?k:0),qP=qS+i,qO=qM+k X!qS||qS<0||qP>=qM||qO>=N Wg f=w&16?kz(s,qS,qM):kz(s,qP,qO);ll zb=(Yi[qO]W0[qP])*(Yn[qM]W5[qS])-(Yn[qO]W5[qP])*(Yi[qM]W0[qS])H q=f-zb*x7;if(q>qm)qm=q,a=qS,b=qP,c=qM,d=qO,V4=zb B!a)Kr=d-1;m.j=c;M jc=Vp Q x=K0,y=V[j-1],v=Vk],w=V[j]H4(y,w),t=sr(x,w),z=H5);};jc(a,c);jc(b,d);Ye}Xe k2[4096];Xh mh,mi;Vy fan(V6&r,Qy,Xw gq,Y&zm){Zm a=Ux,b=Ux U u=U4 Zm(Zj(a))*N)V3 X S(a>>Ks(a U0 Xu)*na)U0];X2!(a&3)&&xe)u=v5[((a U0 Xu)*xe)U0]U i=Wn+1,e=ky[u][a>>35&31],v=e Xu;if(S(a>>46&7)<mf Hp){v=X6[(a>>56)*Xs>>8 U8 e=v W8 j=X7 X i==j||i-1==j)O Z5 q9=e U0&&(a>>40&3)?Z5(e U2:Z5(a>>42&1)X q9?V8(v,i-(i>j))>8:V8(u,j-(i<=j))>8)Q9 x=i==N?N:Vk],y=!j?N:V[j-1];ll q=Yi[j]W0[i],p=Yn[j]W5[i]H qK=qw*qf*p,qJ=qw*qf*q;S j4=S(a>>43&7)<mg?(q9?za[v]:zf[u]):1+U4(a>>50)*mi)>>14)U mn=i<j?(q9?j+1:0):j+1,mx=i<j?(q9?N:i-1):i-1;if(mn>mx)O Qw=q9?L mx,j+j4):I mn,i-j4);Zj l=Kb,h=Vl[u]+Vl[y];Xz z2=X4*Ud;Y th=1/z3,qm=Ji mj=-1;Qi<mh;t Jv w=k+(q9?t:-t)X w>mx||w<mn)w=q9?mn+t-1:mx-t+1;if(w<mn||w>mx)Y2 S o=w?V[w-Kg,d=w<N?V[w]:N;Zj ge=l+qd[y][d]+qd[o][x],kw=h+Vl[o]U dg=S(ge&Yu-S(kw&Yu,dr=S(ge Xl-S(kw Xl H z8=k2[b&4095]*th;Y z=gq+dg*z2-dr*2e-6-(Yi[w]W0 W1*qK+(Yn[w]W5 W1*qJ+z8;if(z>qm){qm=z;zm=z8;mj=w;m.py=dg;Qz=dr;Y2}b>>=12 B mj<0)O k=mj;Vj=L{i,j,k});Va=I{i,j,k})-1;V5=i+j+k-Vj-Va-1;V4=(Yi[k]W0 W1*p-(Yn[k]W5 W1*q;Ye}Xh uh,v9;Wk hh(Yb,qb&w,Y z8,Kl,RNG&r Q Yx=Uh;Z5 zr=b-a<c-b;if(L b-a,c-b)>4||c-a<3)O Zm wm[8]={}Hi&ja=zr?kd:kl;M jc=Xd v Kc*p=&ja[kk*v]C z=0;z<kk;z++)wm[z]|=p[z];}U l=zr?b:a,h=zr?c:b;Yd=zr?a:b;k<(zr?b:c)Vm jc(Xn)U p J,t J,n=0,f=0;Z5 ml=v9&&Xi(16)<v9;S j7=-1;R d=0;d<h-l;d Jv k=zr?l+d:h-d-1,x=Xn;Z5 mm=wm[x>>6]>>(x&63)&1 X!mm&&ml&&k==j7){mm=true;jc(x)B mm E n>=uh)O
t Ky=x;if(ml&&((zr?za[x]:zf[x])>1))j7=k+(zr?1:-1)We p[a+f++]=x B!n||!f)O if(zr){Hh(V.Zy+a,V.Zy+b,p+a+f);Hh(t,t+n,p+c-n)We{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hh(V.Zy+b,V.Zy+c,p+a+n)W8 dg=0,de=0,xp=-Jy,u=Xr(a-1),v=u;ll po=Yi[a],dc Yr i=a;i<=c;i Jv x=i==c?Xr(c):p[i],y=Xr(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xp-S(k&Xp;de+=S(j U2-S(k U2;u=x;v=y;if(i==c)Y2 S d=V8(x,i)X d>8)O xp+=d*w.zi[x];dc+=(po-Yi[Yo[x]])*x5[x];po+=qR[x]B Wf+dc>qP||dg*Ub-de*2e-6-qf*dc*qw+z8<=qa*xp)O Hh(p+a,p+c,V.Zy+a);s.ze(a,c-1);Wf+=dc;s.Gi+=dg;s.Ei+=de;s.ks();w.jl(s,m,xp);Ye}Xe yt[65536],bp,vo;Xh gs,bq;Wk mo(V6&r,Qy,Xw qa,Y&zm Q a=(xe&&Xi(4)==0)?(Yo[Qs]+1)%N:Xi(N)U jz=L N-a,Xi(16)<bq?za[V[a]]:1+Xi(gs))U b=a+jz,Vd[b-1],fd=0,fe=N-jz;R i=a;i<b;i++Ue=Vk];fd=I fd,Qd-i+a);fe=L fe,Wh-i+a)C v:kj[u])if(X7<a)fd=I fd,X7+1)C U6)if(X7>=b)fe=L fe,X7-jz)B fd>fe)Q9 l=Xr(a-1),h=Xr(b)Hi zl=Vp){Zj z=uw(K1 Wr S(z&Yu*X4*Ud-S(z Xl*2.e-6;}H je=qf*qw*(Wp),br=qf*qw*(Wo)H c0=zl(l,x)+zl(y,h)-zl(l,h)-je*Yi[a]+br*Yn[a];T hj=Ux Xu;Y qN=bp/z3,ss=Ji q4=-1;Y qm=c0+qN*vo*yt[Ux Xu]-L 2.e-3,qa*8);Yd=fd;k<=fe+jz;k++E(k>=a&&k<=b)||(k<a?k:k-jz)<fd||(k<a?k:k-jz)>fe Wg i=Xr(k-1),j=Xr(k)H z=zl(i,x)+zl(y,j)-zl(K1-je*Yi[k]+br*Yn[k]H nx=yt[(hj+k)Xu]*qN;if(z+nx>qm)qm=z+nx,q4=k,ss=nx B q4<0)O Vj=L a,q4);Va=I b,q4)-1;V5=q4<a?a:b;xl(Vc;zm=I 0.,ss);Ye}Xh nm,u2 J[12],nr J;Xg zp(){Wu Q n=Wt p6[12]J5{if(qo[X5<-1e6 U3 x=qo[X5-je*v3[u]U t=L 11,n)X n==12&&x<=p6[11])D Ve t&&x>p6[t-1])p6[t]=p6[t-1],u2[v][t]=u2[v][t-1],t--;p6[t]=x;u2[v][t]=u;n=L 12,n+1);}nr[v]=n;}}Xh k3;Xe jm,zj,k4;Xe yu,mp,mr,z9;A array<ll,3>ms[24];Xh q3;Xh nn,k5;Xe yv;A Vg fp Q8;Xh bt,mt;V0<class qN,class qC>AL Yz Zx swing(qN*qS,S x,S y,S W3,S V1){qN t[528];Yk n=x+y,W=32/sizeof(qN)Hi zm=[](qN*to,P qN*z7,S n,qN jc)AL{S i=0;qC v Zg;i+W<=n;i+=W){Zz&v,z7+i,J8;v+=jc;Zz to+i,&v,32)B i<n E n>=W){Zz&v,z7+n-W,J8;v+=jc;Zz to+n-W,&v,32)We for(;i<n;Xx to[i]=z7[i]+jc;}};zm(t,qS,n,0);zm(qS,t+x,y,W3);zm(qS+y,t,x,V1)Q0 ui(Hv Qy,S q6 E w.zt){j5(Vc;Z;}Yk a=Vj,x=V5-a,y=Uh-V5,n=x+y,e=a+n,q=L x,y)U*p=V.Vi X q<=4){A W7 id=Qq,7};A P VS is=Qq,7}Jw up=x<=y;Yk l=n-q,z7=up?q:-q,W3=up?0:q,c4=a+(up?l:0),hl=up?a:V5;Yk dO=up?S(Yi[a]W0[V5]):S(Yi[e]W0[V5]),dP=up?S(Yn[a]W5[V5]):S(Yn[e]W5[V5])U wn[4];Z7<q Vm wn[k]=p[hl+k]U*P TO=(S*)Yi+1,*P TP=(S*)Yn+1;M xr=Xd o)AL{Yk k=a+W3+o;W7 in=id<l-o;P VS is2=is<X9(l-o)Hi no=Xd*qS,S jc)AL{VI v,w;Zz&v,qS+k+z7,J8;Zz&w,qS+k,J8;v=in?v+jc:w;Zz qS+k,&v,J8;}Hi np=[&](X1*qS,S jc)AL{VS v,w;Zz&v,qS+k+z7,16);Zz&w,qS+k,16);v=is2?v+X9(jc):w;Zz qS+k,&v,16)Wr v;};no(p,0);no(TO,dO);no(TP,dP);np(w.w7,z7);np(w.w8,-z7);np(w.qo,0);}X up)R o=0;o<l;o+=8)xr(o);Yv R o=(l-1)&~7;o>=0;o-=8)xr(o)U uo=TO[c4-1],up2=TP[c4-1];Z7<q Vm{Yk v=wn[k],z=c4+k;P M&f=yh[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.w7[z]=f.e-z;w.w8[z]=z-f.l;w.qo[z]=w.zi[v];}Vu<e Vm Yo[Ur]=k We{S*z=p+a,t J X x<y){Zz t,z,Y1*x)W6(z,z+x,Y1*y);Zz z+y,t,Y1*x)We{Zz t,z+x,Y1*y)W6(z+y,z,Y1*x);Zz z,t,Y1*y);}ll o=Yi[a],r=Yn[a];Vu<e;k Jv v=Ur;M&z=yh[v];X7=k;Yi[Vb=o+=z.o;Yn[Vb=r+=z.p;w.w7[k]=z.e-k;w.w8[k]=k-z.l;w.qo[k]=w.zi[v];}}w.nf(a,e)U bn=Hm;Hm+=q6;if(bn||Hm Q q8=bn?Jk[a]:0;Vu<e;k+=8){VS u,v,c;Zz&u,w.w7+k,16);Zz&v,w.w8+k,16);Zz&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yt(u,VI);Zz w.qO+k,&d,J8;}Vu<e Vm Jk[Vb=q8+=w.qO[k]X Hm E!bn)fill(Jk+1,Jk+a+1,0)X!bn)fill(Jk+e+1,Jk+N+1,q8);X2 q6)Yd=e+1;k<=N Vm Jk[k]+=q6;}Xb Vj)s.uv(
Vj-1);s.uv(Vj+y-1);s.uv(Va);Uq);}Zu vp{S u3 J[16],qj=0;Z5 xx=Zp Zx xz(){W4 Yy(u3[u],16,-1)J5 Qi<Xs;t Jv v=X6[t]X v>=0)u3[v][t]=u;}}Zu nq{S i,j,k;}U gt(Yc,S g,nq*hn,S rh E!xx||Xs<4)Z 0;Yk u=V[g-1],v=V[g]U m=0,l=0,r=0,kw[4],vh[4],t=qj;M nu=Vp,Qw E i<j?(k<i||k>j):(k>j&&k<i))hn[m++]={i,j,k};}X++qj>=Xs)qj=0;M jc=Vp,S t Q a=K0,b=V[j]U h=i-1,k=j+1;h=I 0,i-zf[a]),k=L N,j+za[b]);nu(i,j,k);nu(i,j,h);};constexpr S wo=2;R z=0;z<Xs;z++){t=(t+1==Xs?0:t+1);Y0=u3[v][t],b=X6[t]X a==u||b==v Wg i=a==-1?-1:Yo[a]+1,j=b==-1?-1:Yo[b]X i==-1&&j==-1)D Z5 p=l<wo&&a!=-1&&i!=g+1,q=r<wo&&b!=-1&&j+1!=g;R x=0;x<l;x++)if(kw[x]==a)p=Zp R x=0;x<r;x++)if(vh[x]==b)q=Zp if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nu(g,j,i)X p){kw[l++]=a;jc(i,g,t)B q){vh[r++]=b;jc(g,j,t)B l>=wo&&r>=wo)Y2}Z m;}}zv;Zu Tide{S at=2048;Vg gu[32768]U xz(ll c,ll g,ll e)P{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Z5 mv(Ya,Y wp)Ja Vg(at-gu[xz(Wf+V4,s.Gi+m.py,s.Ei+Qz)])<=32 Wd x0(Yc){gu[xz(Wf,s.Gi,s.Ei)]=++at;}}vk;Xh vq[24][3],bu[24][3];Zu ho{Y zh=0,u4=0,kb,j8,ju,z6=0,rr[Hj,bb[Hj;F rf[Hj,bf[Hj;Zx xv(){zh=0 Wd jl(Yc,Y q2){kb=Ub;j8=W2 H x4 J;X0(v3,N,rr);X0(vi,N,bb);rr[N]=bb[N]=-1e9;Z7<Ug;k++Ue=Xn,v=V[Vb;T e=Vl[u];x4[k]=v3[u]+vi[v]-(e&Yu*kb+(e Vh W8 x=Ug-I 1,N/J8;X3(x4,x4+x,x4+Ug)H h=x4[x]+.035*j8 X!z6)z6=h;Yv z6+=.22*(h-z6);u4=I.03*j8,z6);zh=.855;zh*=Xy.958-q2,0.,.16)*6.25;ju=.70*j8;R u=0;u<=N;u++)rf[u]=F(rr[u]-u4),bf[u]=F(bb[u]);}Z1 F c5(S u,S v,Zj e)P{Y z=rr[u]+bb[v]-(e&Yu*kb+(e Vh;Z F(zh*Xy z-u4,0.,ju));}Z1 Y yw(S x,S y,S z,S qS,S qP,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Ja c5(x,qP,e)+c5(y,qM,f)+c5(z,qS,g)-c5(x,qS,h)-c5(y,qP,i)-c5(z,qM,j);}Z1 Y jc(Ya)P{if(!zh||V7)Z 0.;Yf=Va;S x=a?V[a-Kg,y=V[b-1],z=Hl],qS=V[a],qP=V[b],qM=c+1<N?Hl+Kg;Z yw(x,y,z,qS,qP,qM,qd[x][qP],qd[y][qM],qd[z][qS],Vl[x],Vl[y],Vl[z]);}}z4;Xg uj(Z4){Xz es=29000/(X4*100+Hg);yo=1/es;Y7 sf=Ub*es,rf=2e-6*es,st=z4.zh,li=z4.ju*es;Y9){Y7 a=st?z4.rf[i]*es:0;F b Xj U1 b[j]=st?a+z4.bf[j]*F(es):0;P Zj*q=qd[i]U*o=fm[i];Y7 rs=v3[i]*es;Ka{F v=S(q[j]&Yu*sf-S(q[j]Xl*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;F k=L 32000.f,I 0.f,rs+F(vi[j])*F(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xu)|S(k)<<16;}o[N]=0;}Yy(fm[N],512,0);s.Wb;}Zu bv{Zu Way{T X9 a,b;Hk hp{Way ff[2];};hp gv Q8;Zu yx{X9 i,j,x,y;};yx x0(Ya,S g Q l=Vj,c=V5,h=Uh;S zg=g==l?h:g==c?l:c,gw=g==l?c:g==c?h:l;Y0=V[g-1],b=V[g],x=Xr(zg-1),y=Xr(gw)Wr{(X9)a,(X9)b,(X9)x,(X9)y}Wd yy(yx u E xd)Uc(u.i,u.j),Uc(u.x,u.y)Hi&h=gv[u.i][u.j]U n=2;Qw=0;Ve k<n-1&&(h.ff[k].a!=u.x+2||h.ff[k].b!=u.y+2))k++Zg;k;k--)h.ff[k]=h.ff[k-1];h.ff[0]={(T X9)(u.x+2),(T X9)(u.y+2)}W8 fs(Yc,S g,vp::nq*rh,S tc Q a=V[g-1],b=V[g]Hi&h=xd?gv[b][a]:gv[a][b]U n=2;R v=0;v<n;v++Kc q=h.ff[v]X!q.a)Y2 S x=q.a-2,y=q.b-2;if(xd)Uc(x,y)U i=x<0?0:Yo[x]+1,j=y<0?N:Yo[y]X i==g||j==g)D M jc=Xd p,S q,Qw E p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;if(k==q||k==p)Z;rh[tc++]={p,q,k};}X j<N)jc(g,j,i);X2 i>0)jc(i,g,j);}Z tc;}}jg;J9 MSZ=65536;Zu Memo{Zu Cell{Vg xa,hq;F jv;}gx[MSZ];T hr(Ya){T x=V[Vj]*509+V[V5],y=V[Va]*509+V[V5-1];T z=(Xr(Vj-1)+1)*509+Xr(Uh)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gy;Y6 F mw=1e-5f;Xh jo;Wk ki;J9 gz=5;Wk zw(Hv Qy,Y jv,Kl,S q0){TK(q0==q3?0:4)if(q0==q3)ki=false,jo=8;T xz=gy.hr(Vc;M&ft=gy.gx[xz/(65536/MSZ)U0];P Vg g3=xz;F nv=jv;if(ft.xa==g3&&Vg(vk.at-ft.
hq)<1024&&jv<=ft.jv+.024*z9)Q9 kw=Jy;ms[q0]={Wf,s.Gi,s.Ei}U v=Hs,m,kw,0)X v==w.qr)O TK(6)ui(s,w,m,v);jv-=v*qa;TK(1)S nw[3]={Vj,Vj+Uh-V5,Uh}U g=-1;Y g4=1e5;M yz=Xd k E k<=0||k>=N)Z;S x=V[k-1],y=Xn;Zj e=Vl[x]H z=(e&Yu*Ub-Hg*((e Xl*Ud)-v3[x]-vi[y]X z<g4)g=k,g4=z;}C t=0;t<3;t Jv k=nw[t];yz(k);vq[q0][t]=Xr(k-1);bu[q0][t]=Xr(k);}Yd=q0+1;k<=q3 Vm Jn<3;j Jv x=vq[k][j]X x>=0&&Xr(Yo[x]+1)==bu[k][j])yz(Yo[x]+1)B g>0 Ue=V[g-1],v=V[g]U ju=L Kz,mt)U n=L nm,nr[v])H qm=q0?-zj:0.,my=Wt g5=q0?-zj-mp*z9:0.;Y fu=q0?mr*z9:0.;qu pd,pe;S g6=N,g7=N Jw ny=q0&&!ki;Y k6=0.;S mz=ju+n;S m0=mz?bt:0;__builtin_prefetch(xd?&jg.gv[v][u]:&jg.gv[X5);vp::nq x6[64]U tc=zv.gt(s,g,x6,gz);tc=jg.fs(s,g,x6,tc);Ym)Xh ci[136],cj[136],ck[136]U ns=0;Yk*qK=V.Vi,*qJ=Yo.Vi;P rz*TO=Yi,*TP=Yn;R t=tc;t--;Kc&o=x6[t]X o.i==o.j||o.i==o.j+1)D ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k B m0 Q pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]C z0=0;z0<mz;z0 Jv z=ju==n?(z0>>1)+((z0&1)?ju:0):z0,i=g,j=g;if(z<ju)j=qJ[v2[u*24+z]Xu];Yv i=qJ[u2[v][z-ju]]+1 Jw in=i>j;Yk a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U4 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}R t=0,z=0,j4=1;t<m0;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=I l0[z],k0[z]-j4);ck[ns+1]=L h1[z],k1[z]+j4);ns+=use[z]X++z==mz)z=0,++j4;}}TK(2)R t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Y7 sf=yo,cf=qf*qw,pf=qa,rm=jv;Yk*lk=s.lw,*jn=fm[0];Y7 cw=q0?yu*sf:0,cc=fu;M n0=[](VI x)AL{Z Yt(x,VF);}Hi m1=[Kt,q-(q>0?(VI){}+1:(VI){}))Wr q==0?(VI){}+N:x;}Hi u5=[Kt,q+(q==N))Wr q==N?(VI){}+N:x;};Ym)J6 y4[136],g8[136];A T Wq zy[17];Y7 g4=F(g5)-mw;Qi<ns;t+=8){W7 qG=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),ri=qG<qI?qG:qI,ht=qG+qI-ri,qF=ri<K?ri:K,qO=ht>K?ht:K,qM=qG+qI+K-qF-qO;VI ok=(K!=ri)&(K!=ht)&~((qF==Vj)&(qO==Uh)&(qM==nw[1])J4!w.zt)ok&=(fv(w.w8,qF)+qO-qM<=8)&(fv(w.w7,qM)+qM-qF<=8)X!y5(ok)){zy[t>>3]=0;D}W7 x1=m1(qG),y1=u5(qG),x2=m1(qI),y2=u5(qI),x3=m1(K),y3=u5(K);W7 f1=qx(jn,(x1<<9)+y2),f2=qx(jn,(x2<<9)+y3),f3=qx(jn,(x3<<9)+y1);W7 f=(f1<<16 U0)+(f2<<16 U0)+(f3<<16 U0)-qx(lk,x1)-qx(lk,x2)-qx(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=n0(o U0)*cw;*Yj(g8+t)=cr<cc?cr:(VF){}+cc;W7 po=qx(TO,qG),pp=qx(TP,qG);VF hu=rm+n0(f)*sf-(n0(qx(TO,K)-po)*n0(qx(TP,qI)-pp)-n0(qx(TP,K)-pp)*n0(qx(TO,qI)-po))*cf;if(Hm)hu+=pf*n0(qx(Jk,qO)-qx(Jk,qF));*Yj(y4+t)=hu;zy[t>>3]=y5(ok&(hu>g4));}Zu hv{F xa;S q,p;}u6[136]U nl=0;M m2=Xd q,qu&h)Hz[q],k=ck[q],a=L K1,b=I K1;h.a=L a,k);h.c=I b,k);h.b=a+b+k-h.a-h.c;h.c--;}Hi bw=Xd q,qu&h,Zj*e,Y&k7)Hz[q],k=ck[q],xi=i?qK[i-Kg,yi=i<N?qK[i]:N,xj=j?qK[j-Kg,yj=qK[j],xk=k?qK[k-Kg,yk=k<N?qK[k]:N;P ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zj qS=e[0]+e[1]+e[2],qA=Vl[xi]+Vl[xj]+Vl[xk];h.py=S(qS&Yu-S(qA&Yu;h.pz=S(qS Xl-S(qA Xl;k7=z4.zh?z4.yw(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vl[xi],Vl[xj],Vl[xk]):0.;}Hi pg=[&](P qu&h){array<ll,3>xa{Wf+h.dC,s.Gi+h.py,s.Ei+h.pz}C x=q0;x<=q3;x++)if(ms[x]==xa)Ye O};TK(3)Qi<ns;t+=8)for(T f=zy[t>>3];f;f&=f-1){Yk q=t+Uo(f);qu h;m2(q,h);Yk p=w.zt?0:w.v8(h.a,h.b,h.c+1)X p==w.qr)D Y7 v=y4[q]-pf*p;if(v<=g4)D Yk d=p-w.zg(h)X v>-mw){Zj e[3]H k7;bw(q,h,e,k7)H wp=H6-qa*d;if(wp>0 E pg(h)||vk.mv(s,h,wp)||!qk(s,h))D M bx=jg.x0(s,h,g)X q0&&jo){--jo;if(zw(s,w,h,d*qa,Wx(bx);Ye}}jg.yy(bx);TK(4)ui(s,w,h,d);TK(1)Ye}Xb q0)u6[nl++]={v+g8[q],q,0};}TK(5)R xm=ny?2:1;nl;Q x Yr i=1;i<nl;Xx if(u6[i].xa>u6[x].xa)x=i;P hv l=u6[x
];u6[x]=u6[--nl]X l.xa<=F(-zj))Y2 qu h;m2(l.q,h)U u=qK[h.a],y=qK[h.c]X!l.p&&Vg(nn-fp[u][y])<k5){u6[nl++]={l.xa-F(yv*z9),l.q,1};D Xb!qk(s,h))D Zj e[3]H k7;bw(l.q,h,e,k7)X pg(h)||(pd.b&&h.a==pd.a&&h.b==pd.b&&h.c==pd.c)U3 fx=H6;if(fx<-1e9)D if(!pd.b)pd=h,my=fx,g6=u,g7=y;Yv pe=h,k6=fx X!--xm)Y2 Xb pd.b){bv::yx ff=jg.x0(s,pd,g)X zw(s,w,pd,my,Wx(ff);Ye}fp[g6][g7]=nn;if(pe.b&&!ki){ki=true;bv::yx ff=jg.x0(s,pe,g)X zw(s,w,pe,k6,Wx(ff);Ye}}}}qu n5;n5.a=Vj;n5.c=Va;n5.b=nw[1];n5.dC=-V4;n5.py=-m.py;n5.pz=-Qz;TK(4)ui(s,w,n5,-v);TK(1)ft={g3,Vg(vk.at),nv};O}Zu m3{S pg=0,n J,zo J;Zx jl(Yc){++pg Xk Ue=Xn,v=Xr(k+1)X n[u]&&zo[u]==v)n[u]++;Yv n[u]=1,zo[u]=v;}}Y zh Ys Ja n[a]&&zo[a]==b?Jj Y(n[a])/I pg,1)):0.;}}xn;Zu y6{using bz=Zm;J9 qQ=3841,qL=8192,K=12288,qI=4096;Zu Arc{X9 v,j7;Hk b3{S hw,qs;Y y4;Hk hx{bz xa;S m4;ll u7;bz rj;Hk Map{hx vr[qQ+1]U ql=Ji ja[qL]={};X1 W3[4][qI],qs[4][qQ+1];Zx xv(){ql=0;Us(ja,V9(ja));Us(W3,V9 W3)W8 qj(bz x){T g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Ve ja[g]&&vr[ja[g]].xa!=x)g=(g+1)&(qL-1)Wr g W8 jc(bz x,bz rj=0 Q&i=ja[qj(x)]X!i){i=++ql;vr[i]={x,-1,0,rj}C b=0;b<4;b++Kc&w=W3[b][(rj>>(b*12))&(qI-1)];qs[b][i]=w;w=i;}}Z i;}}m5[2];b3 g9[2][K];Arc m6 J[K];X1 p[qQ]J;bz xa Xj,wv[qQ],g3 J,m7[qQ]U n=Ji size=3840;Y q8=0.283,qs=q8;y6(){RNG r(93979)C z=0;z<512;z++){xa[z]=(Ux&~511ull)|z;if(z<505)g3[z]=Ux&~(bz(qI-1)<<((z&3)*12));}}Zx d8(Yc,Y q2 E q2<qs||n>=size||n>=qQ-1)Z;X0(V.Vi,N,p Ky);qs+=(.985-q8)/size Wd uk(Z4,Y k8,S u8=0,Y qf=1.){X0(V.Vi,N,p[n])U r=n+1-u8;Yy(wv,r,0);Yy(m7,r,0);Map*x=m5,*y=m5+1;b3*u=g9[0],*v=g9[1];x->xv();x->vr[x->jc(0)].m4=0;u[0]={N,-1,0}H kb=X4*Ud;Y qm=1e-12;S end=-1,hy=-1;Y zm=0;M w=[&]Ys{Zj h=qd[a][b]Wr(h&Yu*kb-(h Vh;}U by[qQ]Xk E!(k&3)&&Xf>k8)Y2 y->xv()Kn<r;j Jv v=p[j+u8][k];wv[j]^=xa[v];m7[j]^=g3[v];by[j]=y->jc(wv[j],m7[j])W8 q=Ji bo=Xn,yp=k?V[k-Kg;zm+=w(yp,bo)W0[k]*x5[bo]*qw*qf;R h=1;h<=x->ql;h++){hx&z7=x->vr[h]X z7.m4<0)D R b=0;b<4;b++)R t=y->W3[b][(z7.rj>>(12*b))&(qI-1)];t;t=y->qs[b][t]){bz q6=z7.xa^y->vr[t].xa;S z=q6&511 X(z&3)!=b||z>=N||q6!=xa[z]||lo[z]>k||hi[z]<k U3 fx=-1e30;S arg Yr i=z7.m4;i>=0;i=u[i].qs Ws f=u[i].y4+w(u[i].hw,z)X f>fx)fx=f,arg=i;}fx-=z7.u7*x5[z]*qw*qf;hx&to=y->vr[t];to.u7=z7.u7+qR[z]X q>=K)D m6[k][q]={(X9)z,(X9)arg};v[q]={z,to.m4,fx};to.m4=q;if(t==by[r-1]Q zo=k+1<N?V[Vb:N;Y f=fx-zm+w(z,zo)-w(bo,zo)X f>qm)qm=f,end=k,hy=q;}++q;}Xb!q)Y2 Uc(Qe;Uc(x,y)B end<0)Z;M ph=V;Yd=end;k>=0;k--Kc a=m6[k][hy];hy=a.j7;ph[k]=a.v B zx(ph)&&dy(ph)>s.qE()+1e-12 E jq(ph)<=qP)s.xv(ph),Uy X2 qf<2.5&&Xf<k8)uk(s,k8,u8,qf==1.?1.5:2.5);}}};A y6 fg;Zu Flow{Zm y7 J[8]={};X1 j7 J={},kx J={}U y8=Wt ui=1.,hz=1.,ul=1.,um=-1.;Zx pk(Yc,Y qt Q h0=0,jc=0,ea=0 Xk Ue=Xn,v=k==Ug?N:V[Vb;Zm&ja=y7[u][v/64],h=Jg(v&63);h0+=v!=j7[u];jc+=!(ja&h);ja|=h;ea+=L 12,abs(kx[u]-k));kx[u]=k;j7[u]=v B++y8==1)Z;Y z=h0+.03*N;ui+=.2*Q7(h0)/N-ui);hz+=.2*(jc/z-hz)H m8=Xy ea/(9.*z)-(1.23-.46*qt),-.55,.55);ul=exp(0.5625*m8)H n6=hz;if(um<0&&qt<jm&&qt>=.18&&n6<0.07){um=qt;jm=qt;}}}vl;Zu m9{S n7=12,eb=5;S ec=2048,uc=5;Y wq=.35,q8=.28;Zu ta{ll zb;Y xa;S w0,wp,ed,q6;Hk h2{ta a[16]U n,n9;Zx c4(ta q Q j=n++;Ve j&&a[j-1].xa<q.xa)a[j]=a[j-1],--j;a[j]=q;}Hk fy{qu m;S h3=0,q6=Wt zl=0,xa=0;};Xe cb(Y amp,T ua,S u,Kk amp*yt[((ua^T(u*509+v))*0x9e3779b9u)U0];}Z5 cd(Yc,P qb&w,S h,Kl,Y z8,Y fz,T ua,fy&ph){h2 xm[41],zr[41]U y9[2]={};Xz kb=X4*Ud Jw b4=jp+s.G>=1.;Yk f=V[h-1],t=V[h];T z6=qd[f][t]C
q9=0;q9<2;q9 Jv n=q9?N-h:h;M ce=q9?zr:xm;R vs=0;vs<=L n-1,n7);vs Jv i=q9?h+vs:h-vs;S u=q9?Vk]:K0 X V8(u,h-1+q9)>8)D M&q=ce[y9[q9]];q.n=0;q.n9=u X!vs)q.c4({0,0,h,0,0,0});Yv R jz=1;jz<=L n-vs,eb);jz Jv c=q9?i+jz:i-jz;qu m;Vj=q9?h:c;V5=i;Va=(q9?c:h)-1 X!qk(Vc)Y2 S q6=Hs,m,Jy,0)X q6==w.qr Wg p=c?Hl-Kg,d=c<N?Hl]:N;T kw=qd[p][d]+qd[K0][Vk]];T xy=q9?qd[p][t]+qd[K0][d]:qd[p][Vk]]+qd[f][d]U g=S(xy&Yu-S(kw&Yu,r=S(xy Xl-S(kw Xl;ll b5=(Yi[Uh]W0 W1*(Yn[i]W5[Vj])-(Yn[Uh]W5 W1*(Yi[i]W0[Vj]);q.c4({b5,g*kb-r*.000002-b5*qf*qw-q6*qa,c,g,r,q6})B q.n)++y9[q9];}}R a=0;a<y9[0];a++)R b=0;b<y9[1];b++Kc&x=xm[a]Hi&y=zr[b]U u=x.n9,v=y.n9;if(u==f&&v==t)D T e=Kb U g=S(e&Yu-S(z6&Yu,r=S(e Xl-S(z6 Xl H tb=g*kb-r*.000002+z8;Y td=cb(fz,ua,Qe H k9=Qt;Z6<x.n;Xx{M&l=x.a[i]X b4&&l.xa+y.a[0].xa<k9)Y2 Jn<y.n;j++Kc&z=y.a[j]X b4&&l.xa+z.xa<k9)Y2 qu m;Vj=l.w0;Va=z.w0-1;V5=Wn+1;m.j=X7;m.py=g+l.wp+z.wp;Qz=r+l.ed+z.ed;V4=l.zb+z.zb;S q6=l.q6+z.q6;Y d=Wi-qa*q6;if(d+z8<=0 U3 qy=d+z8+td;if(qy>ph.xa)ph={m,h,q6,d,qy},k9=Qt;}}}Z ph.h3!=0;}Xg b6(Hv fy&ph Kc&m=ph.m;S h=ph.h3;M b=V.Zy X V5<h)rotate(b+Vj,b+V5,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uh);K2;Uq);w.jl(s,m,ph.q6);}Z5 ee(Ul Q h=1+Xi(Ug)X xe&&Xi(8)<uc)h=L Ug,Yo[Qs]+1);fy a;T ua=Ux X!cd(s,w,h,Up,k2[ua&4095]/z3,wq/z3,ua,a))O b6(s,w,a)X!Hm)Uy Ye}};Xg jh(Yc){R a=0;a<N;++a){yq[a]=-1e9;R c:q7[a])yq[a]=I yq[a],sv(a,c)Vv(a,c)-kt*vi[c]);}}Xg cg(Z4,qb&w,T qe){xd=!xd;Uc(qR,x5);Uc(kj,xu);Uc(kl,kd);reverse(p3.Zy,p3.W9);Y9 Q l=lo[i];lo[i]=Ug-hi[i];hi[i]=Ug-l;yh[i]={S(qR W1,Qr};Uc(v3[i],vi W1;xc[i]Yr j=0;j<i;j++){Uc(SR[i*N+j],SR[j*N+i]);Uc(jf[Vo,jf[j]W1;Uc(bj[Vo,bj[j]W1;Uc(qo[Vo,qo[j]W1;Uc(fp[Vo,fp[j]W1;}}Qi<Xs;t Jv a J;Yy(a,N,-1)J5{S v=X6[t]X v>=0)a[v]=u;}W4 X6[t]=a[u];}qg.vn()Hi ef=[&](qc&x){reverse(x.p.Zy,x.p.W9);x.Wb;};Uc(za,zf)X xn.pg){m3 w3{};w3.pg=xn.pg;Yy(w3.zo,N,-1 Vr a Jv b=xn.zo[a]X b>=0)w3.zo[b]=a,w3.n[b]=xn.n[a];}xn=w3 B vl.y8 Q kw J;Yy(kw,N,N Vr a++){kw[vl.j7[a]]=a;vl.kx[a]=Ug-vl.kx[a];}X0(kw,N,vl.j7 Vr a++){vl.y7[a][N/64]&=~(Jg(N%64))C b=0;b<a;b++Kc&x=vl.y7[a][b/64]Hi&y=vl.y7[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jg(b%64),y^=Jg(a%64);}}}ef(s);ef(jb);w.xv(s)Xk)Jk[Vb=Jk[k]+w.qO[k];Z6<fg.n;Xx reverse(fg.p[i],fg.p[i]+N)U b7 J,b8 J;W4{Y0=Qd,b=Wh C v:kj[u])a=I a,X7+1)C U6)b=L b,X7-1);b7[u]=a;b8[u]=b;}Xz yw=.47,dis=.65,zb=.72;W4 Wu)if(qo[X5>-100. Q i=Wn,j=X7;M wa=[&](Y0,Qw,S d Q q4=k-(d<k)H v8=Y((Yi[k]W0[d])*x5[a]-(Yn[k]W5[d])*qR[a])*qw;S j4=I 0,I b7[a]-q4,q4-b8[a]))Wr zb*Xy v8,-.4*z9,2.*z9)+dis*z9*Jj.24*j4);}H hf=L wa(u,j,i),wa(v,i+1,j));qo[X5=sv(Qe*X4-Hg*rv(Qe-.075*bj[X5-yw*(hf+z9*.55*abs(i-j)/N);}js(H7);s.Wb;jb.Wb;jh(s);kv(s);}J9 vt=32,wb=5;Y6 Y wr=.29,te=1.3;Wk h4(Ul Ue=Xi(N)X xe&&Xi(3)==0)u=Qs U Hb(Xi(3)==0&&nr[u]){v=u;u=U9,5))]W8 b=Wn+1,c=X7 X b+2>c)Q9 l=L b,1+Xi(wb)),q=L N-c,1+Xi(wb)J4 Xi(2))l=zf[u]X Xi(2))q=za[v];Y0=b-l,d=c+q;if(a<0||d>N)Q9 fd=I{b+1,Qd-4,Wa-5}),fe=L{c-1,Wh+6,U5+5}J4 fe<fd)O ll qF=Wo,qD=Yi[d]W0[c],qK=Wp,qJ=Yn[d]W5[c]U Vd[d-1],i=a?V[a-Kg,j=d==N?N:V[d],f=V[b],t=Hl-1];T jc=qd[i][f]+qd[t][j]+Kb;T sub=Vl[i]+Vl[u]+Vl[t]+Vl[y]H ue=te/z3;Y qm=0;m9::fy ph;R h=fd;h<=fe;h Jv k=V[h-1],z=V[h];T qS=jc+qd[k][x]+qd[y][z],B0=sub+Vl[k];qu m;Vj=a;V5=b;m.j=c;Va=d-1;m.py=S(qS&Yu-S(B0&Yu;Qz=S(qS Xl-S(B0 Xl;V4=(Yi[h]W0[b])*qK-(Yn[h]W5[b])*qF+(Yn[c]W5[h])*qD-(Yi[c]W0[h])*qJ;Y k6=k2[Ux&4095]*ue;Y rn=m.py*X4*Ud-Qz*2.e-6-V4*qf*qw+k6;if(rn+qa*Jy<=qm)D qu p
=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;S xm=Hs,p,w.zg(p),0)X xm==w.qr Wg zr=Hs,p2,w.zg(p2),0)X zr==w.qr U3 q6=Wi+k6-qa*(xm+zr)X q6<=qm||!qk(s,p)||!qk(s,p2))D qm=q6;ph={m,h,xm+zr,q6,q6}B!ph.h3)O m9::b6(s,w,ph)X!Hm)Uy Ye}Zu Drift{X9 h5[32]J;S at=Wt tf=-1;Y pk(Yc,S n,Y f0,S jr,Y va,Y je Q vu=0,xz=at++%n;Y9 Ue=Vk],v=Xr(i+1);vu+=h5[xz][u]!=v;h5[xz][u]=v B at<=n)Z 1.;Y vv=(vu+.05*N)/(jr+.05*N)H bo=(N*(1.-exp(-va*8192*n*.46/N))+.05*N)/(f0+.05*N)H rel=Xy vv/bo,.35,2.5)X tf<0)tf=rel;tf+=.17*(rel-tf)Wr pow(tf,je);}}tj;Zu Purse{Y c J,p J,eg J,bb J;Zx xy(){X0(v3,N,eg);X0(vi,N,bb);X0(v3,N,c);X0(vi,N,p)Wd tk(){X0(eg,N,v3);X0(bb,N,vi)Wd ch(Yc Ws xr=.05;Y uf=.92;Y kc=.1;R i=1;i<N;i++Ue=K0,v=Vk];T q=Kb H cl=(q&Yu*Ub-(q Vh;Y c6=cl-c[u]-p[v]H d=xr*Xy c6,-z9,z9)H r=.5;c[u]+=r*d+kc*xr*(eg[u]-c[u]);p[v]+=(1.-r)*d+kc*xr*(bb[v]-p[v])Jh y=0;Y9){v3[i]=eg[i]+uf*(c[i]-eg W1+y*.5;vi[i]=bb[i]+uf*(p[i]-bb W1+y*.5;}}}vb;Zu h7{Y vc=-0.9926;Z5 cm(Ya,Y rn,Y z8,Y q2,Xw u9,Z5 h8,P qb&w,Y qa E rn+z8<u9-1.78*z9)O M x4=Hc q=qd[x][y]Ku/z9;};Yf=Uh;Y d0=x4(a-1,b),d1=x4(b-1,c),d2=x4(c-1,a)H h=I{d0,d1,d2}),g=d0+d1+d2-h-L{d0,d1,d2})H q=(rn+z8)/z9;Y xa=(0.37025)*(1.)+(0.1487)*(q2)+(1.2146)*(1./(z3*z9))+(0.09235)*(Jj z8/z9))+(0.4611)*(L 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xy V4*qf*qw/z9,-1.,1.))+(-0.46725)*Q7(q2>=jm))Hi wn=Hc q=Vl[x]Ku/z9;}H p0=wn(a-1,a),p1=wn(b-1,b),p2=wn(c-1,c);xa+=(1.4348)*(I{p0,p1,p2}));xa-=(0.273175)+.9926;Z5 tl=xa>=vc;vc=Xy vc+.0022*(tl-(.72*(.45+q2))*h8),-6.,2.)Wr tl;}}f4;Zu ro{S at J,ya=0,n=0,vq J;qc wm;qb f5;Zx j9(S u E u>=0&&at[u]!=ya)at[u]=ya,vq Ky=u Wd cn(V6&r){++ya;n=0;j9(xe?Qs:Xi(N))U mz=L N,20)C t=0;n<mz&&t<n;t++Ue=vq[t],a=Wn,v=Xr(a+1);j9(v);j9(Xr(a-1))Kn<3;j++E Kz Q y=v2[24*u+Xi(L 6,Kz))]Xu;j9(Xr(Yo[y]-1))B v>=0&&nr[v])j9(U9,6))])B Xs Q y=X6[Xi(Xs)]X y>=0)j9(Xr(Yo[y]-1));}}}Z5 kf(V6&r,Qy Ue=vq[Xi(n)],i=Wn+1,j;if(i<N&&nr[Vk]]&&Xi(2)Q v=Vk];j=i;i=Yo[U9,7))]]+1 We{S Hb(Xs&&Xi(6)==0)v=X6[Xi(Xs)U8 j=X7 B i==j||i==j+1)O Z5 q9=Xi(2)U jz=Xi(2)?1:Xi(2)?1+Xi(5):q9?za[V[j]]:zf[K0]X i<j){Vj=q9?i:I 0,i-jz);V5=q9?j:i;Va=(q9?L j+jz,N):j)-1 We{Vj=j;V5=q9?L i-1,j+jz):I j+1,i-jz);Va=i-1 B V5==Vj||V5>Va)O xl(Vc;Ye}S eh(Ul,Y z5){cn(s,r)U tn=1024;S b9=0,yb=0;wm=s;f5=w;M jf=[&](){Z s.qE()-qa*Hm-(qf-1.)*Wf*qw;}H Q4=jf()H kw=zj;Z7<tn;++k E!(k&255)&&Xf>z5)Y2 Y t=1.78/z3;t*=I.12,1.-Y(k)/tn);qu m X!kf(s,r,m)Wg zg=Jy H xp=Wi H jv=xp+k2[Ux&4095]*t;jv+=z4.jc(Vc X jv+zg*qa<=-.28*z9||!qk(Vc Wg d=Hs,m,zg,0)X d==w.qr)D if(jv>d*qa E vk.mv(s,m,jv-qa*d))D ui(s,w,m,d)We{zj=t*k4;q3=k3 X!zw(s,w,m,jv,Up,q3))D}++b9;Hu X!Hm)qp(s)H q=jf(J4 q>Q4){wm=s;f5=w;yb=b9;Q4=q;}}s=wm;w=f5;zj=kw;if(yb){Hu;}Z!!yb;}}f6;Xe tq=.5;Xg cp(Z4,RNG&zk,Y z5,Y wq=Un,Y mu0=Hf E wq>.5&&N>=50)jj(Un/I Un,jp+s.G));T0_=__builtin_ia32_rdtsc();vb.xy();z4.xv()H vd=.12;Xz ei=0.11,ts=1,tt=0.982,CH=0.059,h9=.058;Yk cq=1,ka=4,uc=6;Xz ct=1.82,wt=.35,sa=0.747;fo=2;gn=.6;Y qq=1./v0;x7=29000/(qq*100+Hg);U7){xc[i]Yr Z0++j)jf[Vo=S(x7*(qq*sv(K1-Hg*rv(K1));}x7*=qw;Xz ej=0.874,mj=1.4,rho=.27,cu=.05;Y tf=-1;S un J;Y9)un[Vk]]=Xr(i+1)U tu=8;Yk ek=256;bp=1.18;vo=1;gs=7;bq=5;if(N>=50)for(Y&d:yt Ws u=(Vn(1048576)+.5)/1048576.;d=-log(-log(u));}yu=.82;mp=.34;mr=.7;z9=W2;k3=12;k4=1.63;bt=30;mt=5;jm=.039;Xz cv=0.76,em=1,f7=1.5;Yk w4=8;yv=.30;k5=3;Xz en=2.52;nm=mt;if(nm&&N>=50)zp()H qt=0;Xz sb=en*1.875,db=.018;Yk eo=7;uh=4;v9=6;mh=4;mi=hg
;Z6<4096;Xx k2[i]=-log((i+.5)/4096.);gc=13;v4=4;mf=2;hg=6;mg=6;gf=1.5;yp=.06;gh=.05 Jw tv=N>=20,qz=wq>0.5;if(qz){Xs=qg.qj=0;Yy(za,N,1);Yy(zf,N,1)Jh z2=0.001+38.0*L 0.01,X4)H T0=tv?z2*(qz?0.38:0.135):wq*u0(s,zk,1)H se=tv?z2*0.055:T0*1e-4;Y z3=Un/T0,sg=Hf;long zo=Wt q8=Xf X wq>.5)q8-=tq/(1-tq)*(z5-q8)H cx=Un/I 1e-9,z5-q8);Uy long zn=0,q5=0;qb xt;qc ep;Y tw=Yl;S er=0 Zg P M&ja:xu)er+=S(ja Y8);P T qe=N<50?0u:(4*er<N?6:13);Yk fq=15-cq;if(qe)me(qe),uj(s);V.reserve(N+16);Z5 jw=Qa&&Wf<=qP;if(jw){Yy(xt.zi,N,4);xt.xv(s);xt.zt=true;W4 if(Qd||Wh!=Ug)xt.zt=Zp}Y pl=Un;S zq=0;Xz et=(Qa)?jt(s):Hf;Y qa=Hf,qf=Un;M jx=[&](){jw=Zp if(!Wm)Z;M p=vz(V)X zx(p)&&jq(p)<=qP)s.xv(p);Yv s=jb;Wm=0;Uy}U pn=0,si=0,eu=Wt vw=.625;Y wc=.385;constexpr Y sj=.92,tx=1.1,ty=.28;constexpr S f8=15;RNG yd(zk.s^0xd6b88aa9476ULL);A m9 cy;RNG tz(zk.s^0xabb195c18ULL)Zg;;q5++E(q5&255)==0 Ws t=Xf;nn=1+k5+S(q5>>10)X t>z5)Y2 Y q2=(t-q8)*cx;qt=q2;k3=q2<.44?12:12;tu=q2<.42?10:11;mf=3+(q2<.45?-1:1)*1;if(Hn>=wc&&q2<.956&&!Qh){wc+=.25;vd=q2;vb.tk();cg(s,xt,qe);zv.xz();vb.xy();tw=-1e20;M t1=[](M ja Q j7 J;Yy(j7,N,-1);Y9)if(ja[i]>=0)j7[ja[i]]=i;X0(j7,N,ja);};t1(un);Z7<L f8,tj.at)Vm t1(tj.h5[k])B Hn>=vd){vd=q2+.052;if(q2>=.12&&q2<.959)z4.jl(s,q2);Yv z4.zh=0.;uj(s)B Hn>.12&&q2<.958&&!Qh){zn+=f6.eh(s,xt,yd,z3,Up,z5)B Hn>=wr&&!(q5&(vt-1)))Jn<I 1,256/vt);j++)zn+=h4(s,xt,zk,z3,Up)X Hn>=cy.q8&&q2<.982&&!(q5&(cy.ec-1))&&cy.ee(s,xt,tz,z3,Up))++zn;if(Qa&&q2>=.08+xn.pg*.15)xn.jl(s)X Qa&&!Qh)vl.pk(s,q2)X Qa E!fg.n&&q2>=fg.qs){vb.tk();jj(X4);js(H7);vb.xy();}fg.d8(s,q2)B Qa&&q2>=vw&&q2<.975&&!Jo){vw+=.085;qc b=jb;Y f=j6;fg.uk(b,z5,I 0,fg.n-960)J4 j6>f+1e-12&&j6-s.qE()+qa*Wm>(qf-1)*(jb.zb-Wf)*qw){s=jb;s.Wb X jw){Wm=0;xt.xv(s);}}Xb N>=20&&Qh==0 E!q5||(q5&Xp==0)jh(s);kv(s)B qe E q2>=.03 E!(q5&4095))vb.ch(s)B Jz)j3(s,zk)X qz&&(q5&4095)==0 Ws f=s.qE()-qa*Wm;if(f>tw){ep=s;tw=f B(q5&(zv.xx?32767:Xp)==0 E zv.xx&&Xs==16 E!(pn%8))qg.qj=12+eu++%4;X2!(pn%2))qg.qj=6+si++%6;Yv qg.qj=pn/2%6;}pn++;qg.d8(ep,tw);zv.xz();tw=Yl;}Xb(q5&511)==0 Ue=U4 q5>>8)%N);w9(s,u);w9(s,(u+1)%N);ug(s,u);ug(s,(u+1)%N);md(u,qe);md((u+1)%N,qe)B qz)qf=Un+wt*et*I Hf,Un-q2/sa);X2 mu0>Hf)qf=Un+mu0*I Hf,Un-1.2*q2)B jw Ws u=q2/tt;if(u>=Un)jx();Yv{if(q5&&!Wm)++zq;if(q5&&Jz){pl=Xy pl*exp(.10*(CH*.18-zq/32.0)),.04,4.0);zq=0 X!xt.zt&&(q5 Xu)==0)xt.ni(s);}qa=z2*.075*.25*pl*pow(2.0/.075,u*u);}Xb tv&&q5&&Jz Ws sm=(zn-zo)/8192.0;Y ew=qe&&qz?h9:0.01;Y va=ct*(qe?1.2:Un)*(qz?0.019:0.003)*pow(ew,q2*(1+ei*(1-q2))*ts)U ps=0;Y9 Q&h=un[Vk]],v=Xr(i+1);ps+=h!=v;h=v Jh f0=N*(1-exp(-mj*va*8192/N))H vv=ps/(f0+.02)X Qa){vv*=vl.ul;if(q2>=ty)vv*=tx*tj.pk(s,f8,f0,ps,va,sj)B tf<0)tf=vv;tf+=(vv-tf)*rho;Y xr=Xy-cu*log(.025+ej*tf+(1-ej)*sm/(va+1e-6)),-.06,.06);sg=Xy sg+xr,-1.8,Un);zo=zn;}z3=Un/(T0*pow(se/T0,q2)*exp(sg));}zj=k4/z3;qu m;Y zm=-1;if(qe&&q5%ek==0 E!mo(Qg,z3,qf,jw?qa:0,zm))D}X2 qe&&(zk.s>>60)<(T)cq E!((zk.s&7)?gp(Qg,ka,uc):r9(Qg,ka,uc)))D}X2 qe&&U4 zk.s>>60))<cq+fq E(S)(zk.s>>48&15)<tu E!fan(Qg,z3,Up*L 10,Wm),zm))D}X2!gm(Qg))D}X2!kf(Qg,qe)U3 d=Wi X jw){d+=z4.jc(Vc U kw=xt.zg(m)H z8=Je;M t2=[&]Q7 u9 E V7||qt<db)Z;Y uq=z8*(en+qt*qt*sb)X qt>=jm+.01&&d+uq<=u9&&U4 zk.s>>34)&15)<w4 E d+uq+f7*z9<=u9&&d+z8+1.78*z9<=u9)Z;M x4=[&]Yw E a<0||b>=N)Z 0.;S Vd[b];Zj e=qd[x][y]Wr Js(e&Yu*Ub+(e Vh;}H rh=I{x4(Vj-1,V5),x4(Va,Vj),x4(V5-1,Uh)});uq=em*uq+cv*rh B f4.cm(s,m,d,z8,qt,z3,qf,u9,d+uq>u9,xt,qa)
&&qk(Vc){q3=qt>=jm?k3:0;Z5 ok_=zw(s,xt,m,d+z8,Up,q3);TK(4)if(ok_){Hu;++zn X!Wm)Uy}}}X d+z8+qa*kw<=0){t2(0);D}M t3=Xd x){Z d+z8<=qa*x;}U q6=xt.xp(s,m,kw,t3)X q6==qb::qr||t3(q6)E!V7&&qt>=db Q z0=V[Vj],z1=V[V5]U pay=xt.zt?0:xt.qo[Vj]*xt.qv(z0,Vj+Uh-V5)+xt.qo[V5]*xt.qv(z1,Vj);t2(qa*(pay-kw));}D}if(vk.mv(s,m,d+z8-qa*q6))D if(!(V7==2?ud(Vc:V7?xw(Vc:qk(Vc)E!V7&&S(zk.s>>50&15)<eo&&hh(s,m,xt,z8,Up,zk)){zn++X!Wm)Uy}D Xb!V7){Z5 ex=Zp if(qt>=jm&&qt<=.953&&d<qa*q6){q3=k3;ex=zw(s,xt,m,qa*q6,Up,q3)B!ex)ui(s,xt,m,q6)We{j5(Vc;xt.jl(s,m,q6);}Hu We{if(d<0&&d+(Je)<=0)D if(!v7(Vc)D j5(Vc;}zn++X!Wm&&(d>0||jw||qf!=Un)&&Wf<=qP)Uy}vb.tk();jx();Uy xe=0;}A Vg ur Q8;Xh jy=0;Q6 dd Yw E a<0||b<0||a>=N||b>=N||!jy)Z Hf;Z L Un,Y(ur[a][b])/jy);}LX Xg t4(Z4,Y){Uy}Xg fh(qc&xf,Wc&vm){qc xg;xg.xv(vm);Z5 t5=xf.zb>qP?xg.zb<xf.zb:xg.zb<=qP&&xg.qE()>xf.qE()+1e-12;if(t5&&zx(vm)){xf=std::move(xg);qp(xf);}}HX AI VF sn(Ut s){VF a[4];Z6<4;Xx a[i]=Yh(s[2*i],s[Jc{0,8,1,9,4,12,5,13})+Yh(s[2*i],s[Jc{2,10,3,11,6,14,7,15});Z6<2;Xx a[i]=Yh(a[2*i],a[Jc{0,1,8,9,4,5,12,13})+Yh(a[2*i],a[Jc{2,3,10,11,6,7,14,15})Wr Yh(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yh(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx f9(F*o,Y7*t,Yk*ix,S n){Z6<n;i+=8)*Yj(o+i)=(VF)qx(t,*(W7*)(ix+i));}AI VF so(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yt(t+200.5f,VI)-200;VF r=(t-Yt(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sp(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Yt((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI F hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI F hm(VF s){F x=s[0]C i=1;i<8;Xx x=I x,s W1 Wr x;}Zu xq{F ey=50;J9 qH=511;Qb W Xj Xj,qC Xj Xj,ve Xj,es Xj,el Xj,fi Xj,qQ[512*J7;F*al,*be,*g,*z6,*tm;Uu df;S KS=0,K=0;Ym)S ra Xj,ca Xj H t6 J,ez J,xs=10,j8=1,zu J,rp J,qN[Hj,qJ[Hj,mu=1,cz=0,t0=Ji e0=0,qj J,k0=-1;Yp>in[Hj,vh[Hj;Zu sq{Y0,b;Uu f,h;};Zl<sq>pr;Uu e1,e2;S t7[Hj;Zx t8(Yk*p){qN[0]=0 Xk)qN[Vb=qN[k]+qR[Ur];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Vb+x5[Ur]Wd ba(Y b){xs=b;Us(W,V9 W);Y7 c=xs*.01,d=-Hg*xs/j8;Y9){Qb x Xj Kn<512;j++)x[j]=-80;Ka x[j]=c*K7)-b;R Z0 j+=8)*Yj(W[i]+j)=so(*Yj(x+j))C j=N;j<512;j++)W[Vo=0;W[i][i]=0;}Z6<512;Xx Jn<512;j++)qC[j][i]=W[Vo;nh=0 Wd bc(Y qn Ws u=100*qn;Ka t6[j]*=j8/u;j8=u Wd q8(Y qn){j8=100*qn;Z7<=N Vm in[k]Ui,vh[k]Ui U1 in[Qf].Z3 j),vh[Jm+1].Z3 j);Yp>fr;K=0 Xk){Vw)fr.Z3 Zt)C Uj E fr.Xq)Zt=K++;Yv Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(Wl*(N+1);df.Xv 5*z+16,0);F*p=df.Vi;p+=(-Qu)p/4)&7;al=p;be=al+z;g=be+z;z6=g+z;tm=z6+z;t7[0]Yr Zo t7[j+1]=t7[j]+(Jm-Qf+8)/8*8;e1.Xv t7[N]+8,0);e2=e1;pr.clear(Vr a++)R b:xu[a])if(hi[a]>=lo[b])pr.Z3{a,b,Uu((hi[a]-lo[a]+8)/8*8,1),Uu((hi[b]-lo[b]+8)/8*8,1)});Yy(t6,N,0.);Yy(zu,N,1.);k0=-1;}F at(Qw,S j)Ja al[k*KS+Ua*be[k*KS+Ua Wd e3(){Xz u=mu*qw/j8;Xe pt[508],pq[508];pt[0]=pq[0]=0 Xk)pt[Vb=pt[k]+qN[k],pq[Vb=pq[k]+qJ[Vb;fill(e2.Zy,e2.W9,0.f)Hi jc=Xd j,P Uu&v){F*x=&e2[t7[j]]V2 Zr<v Y8;i Jx a;Zz&a,&v[i],J8;a=sp(a);VF b;Zz&b,x+i,J8;b+=a;Zz x+i,&b,J8;}}Zg M&e:pr)jc(e.a,e.f),jc(e.b,e.h)U1{S l=Qf,h=Jm+1;rp[j]=u*(Jb*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);ez[j]=t6[j];Y7*x=&e2[t7[j]];F*y=tm+Zt;Yd=l;k<h Vm y[k*KS]=x[k-l];}Qb a0 Xj,a1 Xj,a2 Xj;Yy(a0,512,-1e30f);Yy(a1,512,0.f);Yy(a2,512,0.f);cz=0 Xk){Vw)a0[Ua=-1e30f,a1[Ua=a2[Zt]Yr Uj)if(Kh>1e-3)a0[Ua=xs*(rp[j]+t6[j]),a1[Ua=xs*u
*Jb,a2[Ua=xs*u*qR[j]X k<=k0)D Y7 t=qN[k],q=qJ[Vb;VF x=VF{}-1e30f,*b=Yj(z6+Uv*m=Yj(tm+k*Wl;Jr w=(Yj a0)[i]-(Yj a1)[i]*t-(Yj a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}F c=hm(x);cz+=c;Jr y=b[i]-c;b[i]=so(y<-ey?VF{}-ey:y);}}}Zx ja(S r){f9(qQ+r*KS,qC[ra[r]],ca,K)Wd rq(S c){Qb t Xj;f9(t,W[ca[c]],ra,K)C Vq++)qQ[r*KS+c]=t[r]Jh c2(Xz*l,Y*gr){++e0;Y z=cz;Yk n=K/8,s0=I k0,0)C Z0 j Jx x;Jp x[i]=j+i<N?F(xs*(l[j+i]-ez[j+i])):0.f;*Yj(el+j)=so(x);}Us(es,V9 es);Yy(ra,512,qH);Yy(ca,512,qH)U1 if(Qf<=s0&&Jm>=s0)es[Ua=el[j],Kd=Ke=j;R Vq++)ja(r);Yd=s0;k<N Vm{VF*Hw*G=Yj(g+Uv*b=Yj(z6+Uv*e=Yj es,s{}X k>s0||k0<0 E k>s0)Uf:in[k])es[Ua=el[j];Xo)G[i]=b[i]*e[i]B k==s0){Xo)s+=Hq=k0<0?G[i]:(Yj ve)[i]We{Vw)H0+Zt*KS,0,K*4)C Uj)Kd=j,ja(Zt);Ut qK=Yj(al+(k-1)*KS)C Vq Jx v[8]={};Y7*m=qQ+r*KS;Xo,m Jx p=qK[i];v[0]+=*Yj m*p;v[1]+=Vz+Jq[2]+=Vz+2*Jq[3]+=Vz+3*Jq[4]+=Vz+4*Jq[5]+=Vz+5*Jq[6]+=Vz+6*Jq[7]+=Vz+7*Wl*p;}s+=qS[r/8]=sn(v)*G[r/8];}Vw)K8)C Uj)Ke=j,rq(Zt);}F t=hs(s);z+=log(t);t=1/t;Xo)Hq*=t;}R c=0;c<K;c++)be[(Ug)*KS+c]=ra[c]!=qH;Yd=Ug;k>s0;k--){Uf:in[k])K8)C j:vh[k])Ke=j,rq(Zt);Qb buf Xj;VF*qS=Yj(be+(k-1)*Wl,*x=Yj(be+Uv*G=Yj(g+Uv*y=Yj buf,s{};Xo)y[i]=x[i]*G[i],Hq=VF{}C Vq Jx b=y[r/8]X hs(b)==0)D VF c[8]C q=0;q<8;q++)c[q]=VF{}+b[q];Y7*m=qQ+r*KS;Xo,m+=8)Hq+=*Yj m*c[0]+Vz+Wl*c[1]+Vz+2*Wl*c[2]+Vz+3*Wl*c[3]+Vz+4*Wl*c[4]+Vz+5*Wl*c[5]+Vz+6*Wl*c[6]+Vz+7*Wl*c[7];}Xo)s+=Hq;F t=1/hs(s);Xo)Hq*=t;Uf:in[k])H0+Zt*KS,0,K*4)C j:vh[k])Kd=j,ja(Zt);}Us(fi,V9 fi)U1 gr[j]=Kh>1e-3?-Kh:0,z-=xs*(Kh>1e-3?Kh*l[j]:0);Yd=s0;k<=N;k++E k>s0)Vw)gr[j]+=fi[Ua,fi[Ua=0;if(k==N)Y2 VF*Hw*b=Yj(be+Uv*v=Yj fi,s{};Xo)s+=Hq*b[i];F t=1/hs(s);Xo)b[i]*=t;if(k>k0)Xo)v[i]+=Hq*b[i];}Z z/xs;}J9 qL=12;Y sH[qL]J,yH[qL]J,rH[qL]U nh=Wt uk(S t9,Y su Ws gr J,d J,l2 J,g2 J,f=c2(t6,gr),c6=0;M e4=[&](Xz*a,Xz*b Ws s Yr Zo s+=a[j]*b[j]Wr s;}C it=0;;it++){c6 Yr Zo c6+=fabs(gr[j]J4 c6<su||it>=t9)Y2 Y aa[qL]U m=L nh,qL);X0(gr,N,d)C t=1;t<=m;t Jv h=(nh-t)%qL;aa[h]=e4(sH[h],d)*rH[h]U1 d[j]-=aa[h]*yH[h][j]Jh c=.5/xs;if(m Q h=(nh-1)%qL;c=1/(rH[h]*e4(yH[h],yH[h]));}Ka d[j]*=c;R t=m;t;t--Q h=(nh-t)%qL;Y b=e4(yH[h],d)*rH[h]U1 d[j]+=(aa[h]-b)*sH[h][j]Jh gd=e4(gr,d),mx Yr Zo mx=I mx,fabs(d[j])J4 gd<=0 E!nh)Y2 nh=0;D}Y st=Jj 10/xs/mx),f2=Ji tr=0 Zg;tr<8;tr++,st*=.35){Ka l2[j]=t6[j]-st*d[j];f2=c2(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Y2 Xb tr==8 E!nh)Y2 nh=0;D}S h=nh%qL;Ka sH[h][j]=l2[j]-t6[j],yH[h][j]=g2[j]-gr[j]H sy=e4(sH[h],yH[h]J4 sy>1e-12)rH[h]=1/sy,nh++;X0(l2,N,t6);X0(g2,N,gr);f=f2;}c2(t6,gr)Wr c6 Wd fa(F kc){J6 c[J7,d[J7 U1{F*x=&e1[t7[j]];Y7*a=al+Zt,*b=be+Zt;Yd=Qf;k<=Jm Vm x[k-Qf]=k>k0?a[k*KS]*b[k*KS]:0;}Ho&e:pr){Yk a=e.a,b=e.b;if(zu[b]<=1e-3)D Yk la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Y7 da=1-zu[a]X zu[a]<=1e-3){fill(e.h.Zy,e.h.W9,1.f);D}F t=0,u=0,q=da,v=da;Y7*ma=&e1[t7[a]],*mb=&e1[t7[b]];Z7<=hb-lb Vm t+=c[k]=mb[k]/e.h[k];Z7<=ha-la Vm q+=d[k]=ma[k]/e.f[k];Y7 ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=I ha,hb);k>=la;k--E k<=ha){F&f=e.f[k-la];f+=((ti>0?I 1e-4f,u*ti):1.f)-f)*kc B k>=lb&&k<=hb)u+=c[k-lb];}Yd=L la,lb);k<=hb;k++E k>=lb){F&f=e.h[k-lb];f+=((qi>0?I 1e-4f,v*qi):1.f)-f)*kc B k>=la&&k<=ha)v+=d[k-la];}}}Zx ye(Y kc){Xe o J,p J;Qb a1 Xj={},a2 Xj={}Xk){Vw)a1[Ua=a2[Zt]Yr Uj)a1[Ua=Jb,a2[Ua=qR[j];o[k]=Ur=0;if(k<=k0)D VF x{},y{},*Hw*qP=Yj(be+k*Wl;Jr w=Hq*qP[i];x+=w*(Yj a1)[i];y+=w*(Yj a2)[i];}Ur=hs(x);o[k]=hs(y)Jh t=k0<0?0:t0;Yd=k0+1;k<=N Vm{qN[k]+=(t-qN[k])*kc;if(k<N)t+=o[k];}t=0;Yd=Ug;k>k0;k--){t+=Ur;qJ[k]+=(t-qJ[k])*
kc;}}Y dh(S qD,S t9,Y su,F kc Ws e Yr r=0;r<=qD;r++){e3();e=uk(t9,su)X r<qD)fa(kc),ye(.8);}Z e;}Hk sw{Ki>Zu St{Zm b[WN];F v,c7,qf;S zo;};Y6 F NO=-1e30f;Qb nt Xj,Oc Xj,BT[64][256],LS[513*J7 U LK=0;T Wq P8[256][8];Y7*LP[513];Uu dj;F mb[513];Zl<Zl<T>>un;Uu cs,z6;Zl<T>ci,f5,hk;Uu sk,pw;Zl<array<F,1>>dum;Y occ=.8;F eps=1e-4,wbe=1,e5=1;ll bd=0,e6=0,sx=0,e7=0,rt=Wt qm=-1,dk=0;Yp>dm,x8;Y vf=-1;Y k8=0,rs=0,rw=1e-9;S xo=80,RR=1,RS=5;Y RQ=0;Zl<Wq>bi;Y RT=3,jw=.3,kc=.6;Uu e8,ru;Qb L1 Xj Xj,L2 Xj Xj;Zx xv(){ftz()C m=0;m<256;m Jv n=0;Jp if(m>>i&1)P8[m]Ky=i Zg;n<8;)P8[m]Ky=0;}}Zx vx(P xq&G,S z7){Yk KS=G.KS;e8.Xc(Zn(Wl*(N+2)+8);ru.Xc(e8 Y8);J6 y[J7,z[J7 U1{S l=I Qf,z7-1),h=Jm+1;if(l>=h)D F s=Ji n=0;Yd=h;k>l;k--E k<h)s+=G.at(k,j);F q=L 1.f,I 0.f,s));y[n]=I q,eps);z Ky=I 1-q,eps);}Z6<n;i Jx a;Zz&a,y+Hd);Zz y+i,&a,J8;Zz&a,z+Hd);Zz z+i,&a,J8;}Xo)e8[(h-i)*KS+G.Ua=y[i],ru[(h-i)*KS+G.Ua=z[i];}}Ki>OX Zx eh(xq&G,S W){Yk K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Kv.mu;un.Xv N,{}J4 W>9999){Ho*v:{&cs,&sk,&pw}Kj(10*W)Zg M*v:{&ci,&hk}Kj(10*W);}vx(G,0);{Y7 c=G.xs*.01,d=-Hg*G.xs/G.j8;Y9)Ka L2[j][i]=L1[Vo=c*K7)-F(G.xs);}Q5<Qc>>x9,nx;if(W>9999)Ho*v:{&x9,&nx}Kj(5*W);x9.Xv 1,Qc>{});F qf Yr Zo qf+=Jb;x9[0].qf=qf;x9[0].zo=K;Ym)S ag[J7,ca[J7;Yy(ag,520,Kf);Yy(ca,520,Kf)H x4=.2,q0=30;F e9=0;Z6<512;Xx L1[Kf][i]=L2[Kf][i]=0;Yy(LS+K*LK,K,0.f)H t0=k8>0?Xf:0,dn=0;ll dq=bd;bi.Xv N+1,0)X xo)Yd=0,l=N;k+2<N Vm if(RQ>0?(Ug-k<=RQ*l&&l-(Ug-k)>=5)||l-(Ug-k)>=xo:(k+1)%xo==0)bi[k]=1,l=Ug-k;A Zm pm Xj[WN];Zm qL[WN];Z5 pc Xj;Zu MQ{F sc;T id;};Zl<MQ>mq Xk){Uf:G.vh[k])if(ag[G.Ua==j)ag[G.H1 r=G.Zt;ag[r]=j;Qb t Xj;f9(t,L2[j],ca,K)C c=0;c<K;c++)LS[c*LK+r]=t[c];}R Xm)qL[w]Yr j:G.vh[Vb)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Y7 Ts=G.qN[Vb;P Zn n=x9 Y8;F fb=0;{S c=0 Qj<n;q+=1+n/64)fb+=x9[q].qf,c++;fb/=c B k8>0&&k>40&&!(k&7)&&bd>dq Ws now=Xf,wo=(now-t0-dn)/(bd-dq),xm=k8-now;R i=k;i<N;Xx if(bi[i])xm-=rs/rw*(N-i-1);W=L 45000.,I 3000.,xm/(N-k)/I wo,1e-9)));}F rb=0,bg=0,dl Xj;Y7*be=G.be+k*G.KS,*Kw C Vq Jv j=ag[r];pc[r]=Zp if(j==Kf){nt[r]=NO;Oc[r]=dl[r]=0;D}F w=ly[r]-e5*F(G.xs*(G.t6[j]+G.rp[j]));dl[r]=ln[r]-w;rb+=w;Oc[r]=cc*qR[j];bg=I bg,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jb*Ts-F(qR[j])*Jb+qR[j]*fb)C Xm)pm[r][w]Yr p:kj[j])if(hi[p]>=k E lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=true;Yv nt[r]=NO;}}R g=0;g<n32;g++){F*t=BT[g];t[0]Yr m=1;m<256;m Jv l=Uo(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z6.Xc(n);Yy(mb,K+1,NO);mq Ui;e6+=n Qj<n;q++){Kp[q];P T Wq*y=(P T Wq*)s.b;F a=0,b=0,c=0,d Yr g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];F x=s.v+rb+((a+b)+(c+d))-cc*(s.c7-Ts)*s.qf,dp=fb-s.qf;Zm m Yr Xm)m|=qL[Jt __builtin_expect(m!=0,0)Q nb=0,r Yr Xm){Zm z=qL[Jt z)nb+=__builtin_popcountll(z),r=w*64+Vx(z);}z6[q]=NO;if(nb==1)mq.Z3{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],T(q<<9|r)});D}z6[q]=x;x+=I 0.f,dp*bg)X x>mb[s.zo])mb[s.zo]=x;}F Q4=NO,mk[513]C c=0;c<=K;c++E mb[c]<=NO)D VF x=VF{}+NO;He*nz=(Ut)nt;H2+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q4=I Q4,mb[c]+mk[c]);}Ho&x:mq)Q4=I Q4,x.sc);Xz zu=W/(1-x4);Zn xr=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,W/16)));F f8=-1e20f;if(Q4<=-1e25f){qm=-1;Z;}M fc=[&]Qu q,F th,F*os,T*oi)AL{Kp[q];Y7 bs=z6[q],dp=fb-s.qf,tp=bs+I 0.f,dp*bg);Y7*p=LP[s.zo]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Ut)p+dp*((Ut)p)[1];VI sl=((W7*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(P VX*)s.b;wd=Yh(bb,ix)We Jp wd
[i]=((Yk*)s.b)[ix[i]]U m=y5((VI)(sc>th))&~y5(wd<<(31-(sl&31)));VB pb;Zz&pb,P8[m],8);VI pv=Yt(pb,VI);VF a=Yh(sc,pv);VI b=Yh(sl|S(q<<9),pv);Zz os+o,&a,J8;Zz oi+o,&b,J8;o+=__builtin_popcount(m);}Z o;}C att=0;;att++,q0*=2){Y7 we=n*20<zu||att>4?-1e20f:Q4-q0;dj.Xc(Zn(K+1)*(K+16)*3+64);F*lp=dj.Vi;lp+=(-Qu)lp/4)&7;R c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Y7 w0=we-mb[c];Zu E2{F k;S r;}e[J7 U m=0;He*nz=(Ut)nt;if(mk[c]>w0)H2+nz[i]C z=y5((VI)(y>I w0,-1e25f)));z;z&=z-1 Q r=Uo(z);e[m++]={y[r],i*8+r};}Xb m>24)sort(e,e+m,[](P E2&a,P E2&b){Z a.k>b.k;});Yv R a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}R a=0;a<m;a+=8,lp+=24)Jp{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jp lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 B n*20<zu){q0=60;Y2}pw Ui;J6 os[1024];A T oi[1024]V2 q=xr/2;q<n;q+=xr E z6[q]<=NO Wg m=fc(q,we,os,oi);Z6<m;Xx pw.Z3 os W1;}for(Zn q=xr/2;q<mq Y8;q+=xr)if(mq[q].sc>we)pw.Z3 mq[q].sc);Zn rk=zu/xr;if(pw Y8>rk+1){Ql+rk,Vs;f8=pw[rk];q0=I 4.,1.3*(Q4-f8)+1);Y2 Xb we<=-1e19f){q0=60;Y2}}P Zn cap=2*Zn(zu)+64*(K+16)+1024;if(cs Y8<cap)cs.Xc(cap),ci.Xc(cap);Zn nc=0;M yf=[&]Qu to){pw.Xv cs.Zy,cs.Zy+nc);Ql+to,Vs;f8=pw[to];Zn m=0 V2 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f8;}nc=m;}Qj<n;q++E z6[q]>NO)nc+=fc(q,f8,&cs[nc],&ci[nc]J4 J3);}Ho&x:mq)if(x.sc>f8){cs[nc]=x.sc;ci[nc++]=x.id;if(J3)B nc>1.25*zu+64)yf(zu);e7+=nc X!nc){qm=-1;Z W8 lg=8;Ve(1u<<lg)<nc*2)lg++;f5.Xv 1u<<lg,0);nx.Xc(nc);hk.Xc(nc);sk.Xc(nc);T m=0;Y7 t7=e9;F mx=NO V2 c=0;c<nc;c++){P T id=ci[c],r=id&511;Kp[id>>9];Yk j=ag[r]X pc[r]){Zm z Yr Xm)z|=pm[r][Jt z)D}Qc>&t=nx[m]C Xm)t.b[w]=(s.b[w]|(r>>6==T(w)?1ull<<(r&63):0))&~qL[w];A P Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Ju,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;R Xm)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Ju;T x=h>>(64-lg),tg=h&255;Y7 v=s.v+LS[s.zo*LK+r]-cc*Jb*s.c7-t7;S at=-1 Zg;f5[x];x=(x+1)&((1u<<lg)-1)E(f5[x]&255)!=tg)D T i=(f5[x]>>8)-1;P Qc>&o=nx[i];Z5 e=o.zo==S(r)C Xm)e&=o.b[w]==t.b[w]X e){at=i;Y2}Xb at>=0){sx++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=I mx,v);D}t.v=v;t.c7=s.c7+qR[j];t.qf=s.qf-Jb;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=I mx,v);f5[x]=++m<<8|tg B!m){qm=-1;Z;}x4=.7*x4+.3*L.75,1-Y(m)/nc)X m>1.1*W+64){pw.Xv sk.Zy,sk.Zy+m);Ql+W,Vs;F c=pw[W];T o=0 Zg T Zr<m;Xx if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bd+=m;nx.Xc(m);un[k].Xv hk.Zy,hk.Zy+m);e9=mx;x9.Uc(nx)C j:G.vh[k])if(ca[G.Ua==j)ca[G.H1 c=G.Zt;ca[c]=j;f9(LS+c*LK,L1[j],ag,K)B bi[k]Ws a=Xf;bh<WN>(G,k,x9);a=Xf-a;dn+=a;rs+=a;rw+=N-k-1;}}c3<WN>(x9);}Ki>Zx bh(xq&G,Qw,Zl<Qc>>&x9){Yk K=G.K;Kv.mu,Ts=G.qN[Vb;Y7*Kw,*be=G.be+k*G.KS;J6 dl Xj U rc Xj;Yy(rc,512,-1)U1 if(Qf<=k&&Jm>k)rc[G.Ua=j;R Vq++)dl[r]=rc[r]<0?0:ln[r]-ly[r]+e5*F(G.xs*(G.t6[rc[r]]+G.rp[rc[r]]));Uu sc(x9 Y8);F Q4=NO Qj<x9 Y8;q++Kc&s=x9[q];F x=s.v-cc*(s.c7-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)C e=K5=s.b[e];b;b&=b-1)x+=dl[e*64+Vx(b)];sc[q]=x;Q4=I Q4,x)Jh rx=0;J6 fi Xj;Us(fi,V9 fi);Us(G.ve,V9 G.ve);G.t0=0 Qj<x9 Y8;q++Ws w=jw*(sc[q]-Q4)X w<-12)D w=exp(w)Hi&s=x9[q];rx+=w;G.ve[s.zo]+=w;G.t0+=w*s.c7;R e=K5=s.b[e];b;b&=b-1)fi[e*64+Vx(b)]+=w;}R Vq++)G.ve[r]/=rx;G.t0/=rx;Yy(G.zu,N,1.)U1 if(Jm<=k)G.Kh=0;X2 Qf<=k)G.Kh=I 0.,1-fi[G.Ua/rx);G.k0=k;G.nh=Wt dt=G.t0-G.qN[Vb C m=k+1;m<=N;m++
)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.dh(RR,RS,RT,kc);vx(G,k+1);}Ki>Zx c3(Zl<Qc>>&x9){Yp>id(x9 Y8)V2 Zr<id Y8;Xx id[i]=i;S kp=min<S>(id Y8,60);X3(id.Zy,id.Zy+kp-1,id.W9,[&]Ys{Z x9[a].v>x9[b].v;});qm=vf=-1;R q=0;q<kp;q++){Yp>r(N);T c=id[q];Yd=N;k--;){T x=un[k][c];r[k]=x&511;c=x>>9 Jh g=0,e=0,t=0,co=ji Xk E k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x5[r[k]];t+=qR[r[k]]Jh f=(jp+g)/(jp+100.*(Ug))*100*exp(-co*qw-Hg*e)X f>vf)vf=f,x8=r,dk=g;if(co<=qP&&f>qm)qm=f,dm=r;}}Zx go(xq&G,S W){G.K<=128?eh<2>(G,W):G.K<=256?eh<4>(G,W):eh<8>(G,W);}};Xe KMX=.3;A xq gd;A sw bm;Wk rd(qc&x9,Y k8 Ws warm=tq;tq=0;Yp>p(N);Y9)p[i]=i;sort(p.Zy,p.W9,[]Yw Q x=lo[a]+hi[a],y=lo[b]+hi[b]Wr x<y||(x==y&&a<b);});gd.q8(1/(jp+88.*(Ug))J4 gd.K>(gd.pr.Xq?KMX+.2:KMX)*N)O bm.xv();gd.t8(p.Vi)H Q4=-1;Ht<6;zy++E zy){gd.t8(bm.x8.Vi);gd.k0=-1;Yy(gd.zu,N,1.);gd.bc(1/(jp+bm.dk));}gd.ba(20);gd.dh(zy?3:6,12,8,.6);bm.k8=zy?k8:0;R w=zy?30000:100;;w*=10){bm.go(gd,w)X!bm.x8.Xq||w>3000)Y2 Xb bm.x8.Xq)Y2 if(bm.qm>Q4){Q4=bm.qm;x9.xv(bm.dm);qp(x9)B(zy&&Q4>0)||Xf>k8)Y2 if(bm.qm<0)gd.mu*=1.5;}bm.un Ui X Q4>0)tq=warm;Z Q4>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xz TL=atof(envs("ROUTE_TL","4.75"));RNG zk(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fj();N Uz;L0=zd();qP=zd();Qv.Xc(N);qR.Xc(N);x5.Xc(N);ds.Xc(N);jp=0;Y9){Qv[i]=wu();qR[i]=zd();x5[i]=zd();ds[i]=zd();jp+=Qv[i];ji+=x5[i]*L0+qR[i]*ds[i];}SR.Xv(Zn)N*N,0);{us()V2 Zr<Qu)N*N;Xx{Zj h=(Zj(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(T Q1 35)*1111+h%1111)|((h U0)%1001<<17);}}S qQ Uz;xu.Xv N,{});kj.Xv N,{})C e=0;e<qQ;e++Ue Uz-1,v Uz-1;xu[u].Z3 v);kj[v].Z3 u);}lo.Xc(N);hi.Xc(N);Y9){lo[i]Uz-1;hi[i]Uz-1;}qB=jp+100.0*(Ug);qw=Un/Q7)qP;j2();Y9)yh[i]={S(qR W1,Qr}H wf Yr a=0;a<N;a++Ws m Yr b=0;b<N;b++)m=I m,sv(Kx);wf+=m;}v0=I Un,jp+0.7*wf)J5 Wu)Kb=(Jd);ga=.15;uz();jj(Un/v0);zz();Yp>c8=kr([](S,Kk uu(v);}J4 c8.Xq||!zx(c8)){Zl<Wq>nj(N,0);c8 Ui;fk(nj,0,&c8)B!zx(c8))Z 1;qc x9;x9.xv(c8);qp(x9)X N>=2){rd(x9,TL*.5);{S vg=0;U7)vg+=hi[i]-lo[i];zv.xx=vg>.26*N*N&&qQ<2*N;Y k9=N>=150&&vg>.22*N*N&&qQ<3*N?.95:.95;cp(x9,zk,TL*(N<50?.962:k9),.7);x9=Jo?x9:jb;if(N>=50&&!Jo Ws tm=Xf X fg.n)fg.uk(x9,L TL*.985,tm+TL*0.05));}}qc s=Jo?x9:jb;t4(s,TL*0.994)X!Jo&&Xf<TL){s=jb;t4(s,TL);}}TK(0)Z6<7;Xx printf("%.0f ",CT[i]*1e-6);T hs Yr x:jb.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),j6,hs,vk.at)Wr 0;}
