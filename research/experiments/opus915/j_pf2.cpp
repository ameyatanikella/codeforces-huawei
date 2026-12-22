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
AI VI qx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI f0(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned wc(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nn(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned hf(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int nk(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}static unsigned long long CT[8],T0_;
#define TK(i) {auto q_=__builtin_ia32_rdtsc();CT[i]+=q_-T0_;T0_=q_;}
#define L for(int
#define Y double
#define S int
#define U return
#define P const
#define A static
#define Zg ;for(
#define B continue;
#define F float
#define Zj uint32_t
#define T unsigned
#define Zl vector
#define Zm uint64_t
#define Zn size_t
#define Zo false;
#define Zp j=0;j<N;j++)
#define X ;if(
#define Zr i=0;i
#define Q [505]
#define Zt qj[j]
#define O auto
#define R s.p
#define Zw struct
#define Zx void
#define Zy memcpy(
#define Zz begin()
#define Z0 j=0;j<N;
#define Z1 inline
#define Z2 u=0;u<N;u++)
#define Z3 push_back(
#define Z4 qc&s
#define Z5 bool
#define M U Zo
#define Z7 L Zr
#define Z8 L k=0;k
#define E ){S
#define Ya P Z4,P qt&m
#define Yb Z4,P qt&m
#define Yc P Z4
#define Yd L k
#define Ye U true;
#define Yf S a=m.a,b=m.b,c
#define C ;L
#define Yh __builtin_shuffle
#define Yi s.PO
#define Yj (VF*)
#define Yk -numeric_limits<Y>::infinity()
#define Yl P S
#define Ym alignas(32
#define Yn s.PP
#define Yo s.q5
#define Yp Zl<S
#define J ){if(
#define Yr else
#define Ys (S a,S b)
#define Yt __builtin_convertvector
#define Yu 524287)
#define Yv =0;L
#define Yw (S a,S b
#define Yx A constexpr
#define Yy a=m.a,b=m.b,c
#define Yz fill_n
#define Y0 A Z1
#define Y1 sizeof(S)
#define Y2 break;
#define Z ;S
#define D ;}if(
#define I min(
#define Y6 P F
#define Y7 .size()
#define Y8 Z7<N;i++
#define Y9 }if(
#define V max(
#define Xb [&](S
#define Xc resize
#define Xd A Y
#define Xe elapsed()
#define Xf r.qh
#define Xg short
#define Xh A Zx
#define Xi A S
#define Xj [512]
#define Xk ;Z8<N;k++
#define Xl >>19)
#define Xm w=0;w<WN;w++
#define Xn R[k]
#define Xo Z7<n;i++
#define Xp 131071)
#define Xq empty()
#define Xr s.at
#define Xs qg.ql
#define H ;Y
#define Xu &65535
#define Xv assign(
#define Xw clamp(
#define Xx int16_t
#define Xy Y z4,Y qf,Y
#define Xz P Y
#define X0 copy_n
#define X1 Yr if(
#define X2 nth_element
#define X3 s.qn
#define X4 u][v]
#define X5 Y qf,Y qa
#define X6 qg.qr[u]
#define X7 Yo[v]
#define X8 IN[IP]
#define X9 m.c
#define Va k+1]
#define Vb s,m)
#define Vc x=R[a],y=R
#define Vd while(
#define Ve v=0;v<N;
#define Vf uint16_t
#define Vg Xl*.000002
#define Vh data()
#define Vi m.a
#define Vj R[i
#define Vk s.zs
#define Vl template
#define Vm zk.qh
#define Vn i][j]
#define Vo Xb i,S j
#define Vp r=0;r<K;r
#define Vq )C a=0;a<N;
#define Vr p5.end(),greater<F>())
#define Vs ;k++)
#define Vt zk.qr()
#define Vu sizeof
#define Vv *X3-0.002*rv
#define Vw L j:vm[k]
#define Vx __builtin_ctzll
#define Vy Y0 Z5
#define Vz *Yj(m
#define V0 second
#define V1 Zg Zn
#define V2 L j
#define V3 >>32)
#define V4 m.dC
#define V5 m.b
#define V6 Yc,RNG
#define V7 m.xh
#define V8 qb::qu
#define V9 Yd=a;k
#define Ua {0,1,2,3,4,5,6
#define Ub Zt]
#define Uc .001*X3
#define Ud swap
#define Ue .001
#define Uf E u
#define Ug N-1
#define Uh X9+1
#define Ui .clear()
#define Uj j:in[k]
#define Uk Vd X8>='0'&&X8<='9'
#define Ul Z4,qb&w,RNG&r,Xy qa
#define Um Gi+=m.p6;s.Ei+=m.p7
#define Un 1.0
#define Uo __builtin_ctz
#define Up i++)
#define Uq s.zb+=V4;s.Um;s.kw(
#define Ur qf,qa
#define Us p[k]
#define Ut memset
#define Uu (S)
#define Uv P VF*
#define Uw Zl<F>
#define Ux k*KS),
#define Uy (P VH*)
#define Uz r.qr()
#define U0 qp(s);
#define U1 >>16
#define U2 C Zp
#define U3 >>17)
#define U4 )B Y
#define U5 S((
#define U6 hi[v]
#define U7 v:xu[u]
#define U8 Z7<N;++i
#define U9 ]X v<0)M
#define Wa u9[v][Xf(I nr[v]
#define Wb ;U
#define Wc ;}Yr
#define Wd lo[v]
#define We ze(0,Ug)
#define Wf P Yp>
#define Wg ;}Zx
#define Wh s.zb
#define Wi )B S
#define Wj hi[u]
#define Wk jm(s,m,1,qf)
#define Wl x=R[p1],y=R[p2
#define Wm A Z5
#define Wn M S
#define Wo xt.qy
#define Wp Yo[u]
#define Wq Yi[b]-Yi[a]
#define Wr Yn[b]-Yn[a]
#define Ws char
#define Wt ){Y
#define Wu 0;Y
#define Wv L Ve v++
#define Ww =Uu zd()
#define Wx (k+1)*G.KS]
#define Wy Ur,q0-1)){ji.y9
#define Wz Ys{U(a<0||b<0)
#define W0 P Zj qQ=524287u;m.p6=U5 n1&qQ
#define W1 -Yi
#define W2 KS)*p;v
#define W3 Ue+38*I.01,X3)
#define W4 first
#define W5 L Z2
#define W6 -Yn
#define W7 ;memmove
#define W8 P VI
#define W9 end()
#define Qa qz&&qe
#define Qb Ym)F
#define Qc St<WN
#define Qd lo[u]
#define Qe u,v)
#define Qf L t=0
#define Qg [i])
#define Qh lo[j]
#define Qi V2=0;j
#define Qj s,zk,m
#define Qk V1 q=0;q
#define Ql E p1=Vi,p2=X9
#define Qm X2(p5.Zz,p5.Zz
#define Qn E Yy=m.j,d=Uh
#define Qo Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qp Xl)-U5 o1 Xl+(o2 Xl+(o3 Xl
#define Qq p7+=U5 t U3+(z U3)-U5 l U3
#define Qr S(x6 Qg,Xx(lo Qg,Xx(hi Qg
#define Qs ;}S
#define Qt v9[Xf(xe)]
#define Qu V 0.,ps.xa-tn)-tl-1.e-12
#define Qw (Zn
#define Qx (Zj)
#define Qy qt&m
#define Qz m.p7
#define Q0 ;}Y0 Zx
#define Q1 (IN[IP++]-
#define Q2 Vo J i<0||j==N)U 0.;S
#define Q3 top
#define Q4 A Zl
#define Q5 Y0 Y
#define Q6 (Y
#define Q7 Q Q
#define Q8 Yx S
#define Q9 P{U
#define Ja x6[j]
#define Jb 2*i+1],VI
#define Jc ;Z7<K/8;Up{VF
#define Jd sr(Qe&Xp+((sr(Qe U3<<19
#define Je zm>=0?zm:k6[Vt&4095]/z4
#define Jf );Qz=U5 n1 Xl+(n2 Xl+(n3
#define Jg 1ULL<<
#define Jh S k
#define Ji ;}Y
#define Jj 0;S
#define Jk I 1.,
#define Jl w.q1
#define Jm Vs if(k
#define Jn hi[j]
#define Jo jc.p.Xq
#define Jp Z7<8;Up
#define Jq y==x||y==x+1
#define Jr v7[x]+vn[y]-
#define Js w]&~s.b[w]X
#define Jt 0xD6E8FEB86659FD93ull
#define Ju ==0
#define Jv ++E
#define Jw 32)
#define Jx ;P Z5
#define Jy +=8){VF
#define Jz w.zg(m)
#define J0 SR[Qw)a*N+b]
#define J1 Ya E Yy=X9,d7=b-a,d8
#define J2 p6+=U5 t&Xp+(z&Xp)-U5
#define J3 nc>2*Zn(zu)+256)yq(zu
#define J4 )X
#define J5 C Z2
#define J6 ;O
#define J7 A F
#define J8 520]
#define J9 L Zp
#define Ka Vl<class
#define Kb qd[X4
#define Kc ){O
#define Kd ra[Ub
#define Ke ca[Ub
#define Kf xq::qH
#define Kg 1]:N
#define Kh zu[j]
#define Ki KS)*c
#define Kj Vl<S WN
#define Kk )v->reserve
#define Kl S v){U
#define Km Z8<N;++k
#define Kn uj+(b-a)
#define Ko P Qc>&s=ja
#define Kp w=0;w<W;w++
#define Kq a=0,b=0,c=0
#define Kr M V7=2;Vi=a;V5=b;X9
#define Ks 56&15)<v8&&na)u=xx[(
#define Kt &](VI q)AL{VI x=qx(qK
#define Ku Wb(Jr(q&Yu*Uc+(q Vg)
#define Kv Y6 cc=G.xs*qw/G.kd*G
#define Kw ly=&rc[Wx,*ln=&rz[Wx
#define Kx a,b)
#define Ky [n++]
#define Kz jf[u]
#define K0 Vj-1]
#define K1 i,j)
#define K2 (q6&8191)Ju
#define K3 s.ze(Vi,X9)
#define K4 ++zy){U8 Wt qm=-1e6
#define K5 0;e<WN;e++)for(Zm b
#define K6 v=0;Uk)v=v*10+Q1'0'
#define K7 F(sv(K1)+d*F(rv(K1
#define K8 if(Ke==j)Ke=qH,rx(Zt
#define K9 U5 o1&qQ)+(o2&qQ)+(o3
#define Ha J2 l&Xp+(h&Xp);m.Qq
#define Hb v=k4[u][Xf(Jw]Xu;if
#define Hc Q2 x=Vj],y=R[j];T
#define Hd i,Jw;a=sw(a)*F(occ
#define He Uv l=(Uv)(LS+c*LK),
#define Hf 0.0
#define Hg .002
#define Hh copy
#define Hi 506]
#define Hj };Zw
#define Hk R[c
#define Hl w.qy
#define Hm for(O
#define Hn &&Xs>=4
#define Ho qS[i]
#define Hp pair<S,S
#define Hq w.xp(s
#define Hr L zy=0;zy
#define Hs vp.x4(s)
#define Ht Z4,qb&w,P
#define Hu qS=Yj(al+Ux
#define Hv *qw,-0.5*z3,2.0*z3
#define Hw i=Ug;i>=0;i--Uf=p8
#define Hx AL{Yl i=ci[q],j=cj
#define Hy if(Kd==j)Kd=qH,Ut(qQ
#define Hz Ub=Kf;V2:G.in[k]E
#define H0 Z7<n8;Up{VF y=l[i]
#define H1 [i]-v7[j]:qo[Vn-vn
#define H2 ;Zj l=sr(x,v),h=sr
#define H3 sr(y,v);m.Ha+(h U3
#define H4 jz+jm(s,h,1,qf)+vc
#define H5 s);zz();mm(qe);zp(
Zw RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm qr(){s^=s<<13;s^=s>>7;s^=s<<17;U s Ji uni(){U(qr()>>11)*(Un/9007199254740992.0)Qs qh(S n){U Uu(((qr()V3*(Zm)Qx n)V3;}};A P Ws*envs(P Ws*k,P Ws*d){P Ws*v=getenv(k)Wb v?v:d;}Q4<Ws>IN;A Zn IP=0;Xh fo(){IN.Xc(1<<22);Zn j6=0 Zg;;J j6==IN Y7)IN.Xc(IN Y7*2);Zn r=fread(IN.Vh+j6,1,IN Y7-j6,stdin)X r==0)Y2 j6+=r;}IN.Xc(j6);IN.Z3 0);}Xh uy(){Vd X8&&(X8==' '||X8=='\n'||X8=='\r'||X8=='\t'||X8=='\v'||X8=='\f'))IP++;}A ll zd(){uy();ll K6)Wb v;}Xd w1(){uy()H K6)X X8=='.'){IP++H f=0.1;Uk){v+=Q1'0')*f;f*=0.1;}}U v;}Xi N;A ll L0,qP;Q4<Y>Qv;Q4<ll>qR,x6,dy;Q4<Zj>SR;Q4<Yp>>xu,kn;A Yp>lo,hi;Xd js,qB;Y0 Zj sr Wz?0u:J0;}Q5 sv Wz?Hf:Q6)(J0&0x1FFFFu)*0.001;}Q5 rv Wz?Hf:Q6)(J0 U3*0.001;}Q5 wo(Y G){U qB==0?Hf:log(V js+G,1e-12));}Xd qw=Un;Q5 wp(Y G,Y qn,Y dG J qB==0)U Hf;if(qn>Un||js+G+dG<Un)U wo(G+dG)-wo(G)H x=dG*qn;if(x>=0.05||x<=-0.05)U wo(G+dG)-wo(G)Wb x*(Un-x*(0.5-x*(Un/3.0-x*0.25)));}Q5 dz(Y z Wt zc=z>-20.0?z:-20.0;zc=zc<Hf?zc:Hf;int32_t w2=(int32_t)(12102203.0f*(F)zc+1064986823.0f);F r;Zy&r,&w2,Vu r)H v=z>-20.0?Q6)r:Hf;U z>=Hf?Un:v;}Wm xd;A ll jk;A ll jt(Wf&p){ll ctx=0,c=jk;L a:p){c+=x6[a]*ctx;ctx+=qR[a];}U c;}Xh yr(Wf&p,ll&Gi,ll&Ei){Gi=Ei=0;Z8+1<N Vs{Zj v=SR[Qw)Us*N+p[Va];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xh d3(Wf&p,Y&G,Y&qH){ll Gi,Ei;yr(p,Gi,Ei);G=(Qo;}Xd d4(Wf&p Wt G,qH;d3(p,G,qH)Wb wo(G)-Q6)jt(p)/Q6)qP-0.002*qH;}Wm zx(Wf&p J(S)p Y7!=N)M Yp>q5(N,-1)Xk J Us<0||Us>=N||q5[Us]!=-1)M q5[Us]=k;}W5{if(q5[u]<Qd||q5[u]>Wj)M L U7)if(q5[u]>=q5[v])M}Ye}Zw r4{S o,p;Xx e,l;};A r4 ys Q;A Yp>p8;Xi ko=0;Q4<Zm>kq,kh;Vy w3 Ys{U(kq[Qw)a*ko+(b>>6)]>>(b&63))&1ULL;}Vy w4 Ys{P Zm*da=&kh[Qw)a*ko],*ab=&kq[Qw)b*ko]C w=0;w<ko;++w)if(da[w]&ab[w])Ye M}Vy p9 Ys{U a!=b&&!w3(Kx&&V lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!w4(Kx;}CW Xh j7(){Yp>kr(N,0)J5 L U7)kr[v]++;p8 Ui;Yp>st;W5 if(!kr[u])st.Z3 u);Vd!st.Xq Uf=st.back();st.pop_back();p8.Z3 u)C U7)if(--kr[v]Ju)st.Z3 v)Qs W=(N+63)/64;ko=W;Zl<Zm>w5(Qw)N*W,0),gc(Qw)N*W,0)C Hw[i]C U7){w5[Qw)u*W+v/64]|=Jg(v%64)C Kp)w5[Qw)u*W+w]|=w5[Qw)v*W+w];}}Y8 E v=p8[i]C u:kn[v]){gc[Qw)v*W+u/64]|=Jg(u%64)C Kp)gc[Qw)v*W+w]|=gc[Qw)u*W+w];}}kq=gc;kh=w5;O yt=[&](P Zl<Zm>&bs,S u){Yp>vm;L Kp){Zm x=bs[Qw)u*W+w];Vd x E b=Vx(x);vm.Z3 w*64+b);x&=x-1;}}U vm;}C round=0;round<4;round++){Z5 ju=Zo L Hw[i];Yp>d=yt(w5,u)X d.Xq)B Yp>hs;L v:d)hs.Z3 U6);sort(hs.Zz,hs.W9)Z qm=Wj V1 k=0;k<hs Y7 Vs qm=I qm,hs[k]-Uu(k+1)J4 qm<Wj){Wj=qm;ju=true;}}Y8 E v=p8[i];Yp>a=yt(gc,v)X a.Xq)B Yp>ls;L u:a)ls.Z3 Qd);sort(ls.rbegin(),ls.rend())Z qm=Wd V1 k=0;k<ls Y7 Vs qm=V qm,ls[k]+Uu(k+1)J4 qm>Wd){Wd=qm;ju=true;}Y9!ju)Y2}}Wm fp(P Zl<Ws>&ks,S q8,Yp>*vm=nullptr){Yp>kr(N,0)J5 if(!ks[u])L U7)kr[v]++;Zl<Yp>>uz(N+1);priority_queue<Hp>,Zl<Hp>>,greater<Hp>>>ua;O yu=Xb v,Jh J Wd<=k)ua.push({U6,v});Yr uz[Wd].Z3 v);}J5 if(!ks[u]&&kr[u]Ju)yu(u,q8);Yd=q8;k<N Vs{L v:uz[k])ua.push({U6,v});uz[k]Ui X ua.Xq)M O[h,v]=ua.Q3();ua.pop(J4 h<k)M if(vm)vm->Z3 v)C w:xu[v])if(--kr[w]Ju)yu(w,k+1);}Ye}Ka w6,class d5>A Yp>v2(w6 kt,d5 d6){Yp>ku(N),bn(N),vr;Zl<Ws>ks(N)C Ve++v){ku[v]=kn[v]Y7;++bn[U6];}Km E ql=0,w7=k Zg;w7<N;++w7){ql+=bn[w7]X ql>=w7-k+1)Y2}S qm=-1,zo=k?vr.back():-1;Y zl=Yk C Ve++v J ks[v]||ku[v]||Wd>k||U6>w7||U6<k U4 x=kt(zo,v)X x>zl){qm=v;zl=x;}Y9 qm<0)U{};vr.Z3 qm);ks[qm]=1;--bn[hi[qm]]C v:xu[qm])--ku[v];d6(qm);}U vr;}A Yp>kv(P function<Y(S,S)>&kt){U v2(kt,[]Uu
{});}A Yp>v3(Wf&fs){Yp>ub(N)Xk)ub[fs[k]]=k;U kv(Xb,Kl-Q6)ub[v];});}Xd v4=Un;Q5 wEdge Ys{U sv(Kx-0.002*v4*rv(Kx;}Xd u0(Kl qR[v]Ju?1e18:Q6)x6[v]/Q6)qR[v];}HX A Zj qd Q7;Ym)Xi ft Q Xj;J7 yv;Zw r5{S v;r5(ll x=0):v(S(x)){}operator ll()Q9 v;}Hj qc{Yp>p,q5;r5 PO[J8,PP[J8;Zj zs Xj={}Z lw Xj={};ll zb=0,Gi=0,Ei=Wu G=0,qH=0,qn=Un;Zx kw(){G=(Qo;qn=(js+G>=Un)?(Un/(js+G)):2.0 Wg xv(Wf&r6){p=r6;q5.Xv N,0);We;zb=jt(p);yr(p,Gi,Ei);kw()Wg ze(S a,S c){V9<=c Vs{q5[Us]=k;PO[Va=PO[k]+qR[Us];PP[Va=PP[k]+x6[Us];}Yd=V a-1,0);k<=c Vs u1(k)Wg u1(Jh Uf=Us Z v=k+1<N?p[Va:N;zs[u]=v<N?Kb:0;lw[u]=Xx(ft[X4)Ji qD()Q9 wo(G)-Q6)zb*qw-0.002*qH Qs at(Jh)Q9(k<0||k>=N)?-1:Us;}Hj qt{S xh=0,Kq,p6=0,p7=0,j=0;ll dC=0;};Y0 Zj u2 Ys{U a<0||b<0?0u:qd[a][b]Q0 xl(Yc,Qy E Yy=X9;S pa=Xr(a-1),x1=R[a],xb=R[b-1],y1=R[b],yc=Hk],nc=Xr(c+1);Zj o1=u2(pa,x1),o2=u2(xb,y1),o3=u2(yc,nc),n1=u2(pa,y1),n2=u2(yc,x1),n3=u2(xb,nc);W0)+(n2&qQ)+(n3&qQ))-K9&qQ)Jf Qp);ll OA=Wq,PA=Wr,OB=Yi[c+1]W1[b],PB=Yn[c+1]W6[b];V4=OB*PA-OA*PB;}Vy qk(J1=c-b+1;if(d7<=d8){V9<b Vs L y:xu[Xn]E q=Yo[y]X q>=b&&q<=c)M}}Yr{Yd=b;k<=c Vs L x:kn[Xn]E q=Yo[x]X q>=a&&q<b)M}}Ye}Vy vo(J1=c-b+1;V9<b Jm+d8>hi[Xn])M Yd=b;k<=c Jm-d7<lo[Xn])M U qk(Vb Q0 u3(Yb E*p=R.Vh+Vi,x=V5-Vi,y=Uh-V5,t Q X x<y){Zy t,p,Y1*x)W7(p,p+x,Y1*y);Zy p+y,t,Y1*x)Wc{Zy t,p+x,Y1*y)W7(p+y,p,Y1*x);Zy p,t,Y1*y);}K3 Q0 wq(Yc,Qy Ql;S Wl],a=Xr(p1-1),b=R[p1+1],c=R[p2-1],d=Xr(p2+1);Zj o1=u2(a,x),o2=u2(x,b),o3=u2(c,y),o4=u2(y,d),n1=u2(a,y),n2=u2(y,b),n3=u2(c,x),n4=u2(x,d);W0)+(n2&qQ)+(n3&qQ)+(n4&qQ))-K9&qQ)+(o4&qQ)Jf Xl+(n4 Qp+(o4 Xl);ll OM=Yi[p2]W1[p1+1],PM=Yn[p2]W6[p1+1];V4=(qR[y]-qR[x])*PM+qR[y]*x6[x]+OM*x6[x]-qR[x]*x6[y]-OM*x6[y];}Vy xw(Ya Ql,Wl]C z:xu[x]E q=Yo[z]X q>p1&&q<=p2)M}L z:kn[y]E q=Yo[z]X q>=p1&&q<p2)M}Ye}Vy v5(Ya Ql,Wl]X hi[x]<p2||lo[y]>p1)M U xw(Vb Q0 wr(Yb){Ud(R[Vi],R[X9]);K3;}Y0 S uc(RNG&zk J N<=1)U 1;Zm r=Vt;Zj r7=Qx(r V3,r8=Qx r;S lim=(r8<3435973837u)?I Ug,12):(Ug)Wb 1+Uu(((Zm)r7*Qx lim)V3;}Q4<Yp>>q7;A Yp>v6,jf;Xd v7 Q,vn Q,qo Q7,jg,u4,kx;Xi q0;Xd bo Q7,gf;A ll d9 Q7;Xi nb Q,w8 Q;Xh u5(){W5{S l=0,n=0;ll a Q;Wv)if(u!=v J w3(Qe||U6<=Qd)++l;X1!w3(v,u)&&Wd<Wj)a Ky=qR[v]*x6[u]-qR[u]*x6[v];}sort(a,a+n);ll*p=d9[u];p[l]=0;Z8<n;++k)p[l+Va=p[l+k]+a[k]Z x=nb[u]=V l,Qd),y=w8[u]=I l+n,Wj);ll z7=*min_element(p+x,p+y+1);Yd=x;k<=y Vs Us-=z7;}W5 Wv E l=V nb[u],nb[v]-1),r=I w8[u],w8[v]-1)X l>r){bo[X4=1e5;B}O f=Xb k){U d9[u][k]+d9[v][Va;};Vd l<r E m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yr r=m;}bo[X4=qw*f(l);}}Xh jl(Y t){jg=.72;u4=.55;kx=.48;q0=4;L u=0;u<N;++u)L Ve++v)qo[X4=p9(Qe?sv(Qe*t-Hg*rv(Qe-gf*bo[X4:-1e9;Hr<q0;K4,V0=qm;L Z0++j Wt q=zy%2?qo[j]H1[j]X q>qm)V0=qm,qm=q;X1 q>V0)V0=q D qm<-10)qm=0;if(V0<-10)V0=qm;Y&x=zy%2?vn[i]:v7[i];x=.55*x+.45*(u4*V0+(1-u4)*qm);}}}Xh jv(Yc){Hr<2;K4;L Z0++j J Yo[zy%2?i:j]==1+Yo[zy%2?j:i]U4 q=zy%2?qo[j]H1[j];qm=V q,qm)D qm<-10 U4&x=zy%2?vn[i]:v7[i];x=(x+qm)*.5;}}}Xh zz(){q7.Xv N,{}Vq++a Kc&jb=q7[a]C b=0;b<N;++b)if(p9(Kx)jb.Z3 b)Z ql=I 24,S(jb Y7));partial_sort(jb.Zz,jb.Zz+ql,jb.W9,Xb x,S y){U qo[a][x]-jg*vn[x]>qo[a][y]-jg*vn[y];});jb.Xc(ql);}v6.Xv(Zn)N*24,0);jf.Xv N,0 Vq++a){jf[a]=Uu q7[a]Y7;Hh(q7[a].Zz,q7[a].W9,v6.Zz+Qw)a*24);}}Zw ud{S qr Q[16];T Ws gg Q[16][16],x7 Q[16];Zx vs(){Y8)Qi<ql;j Jv n=0;Z8<ql Vs if(qr[i][k]>=0&&qr[i][k]!=qr[Vn)gg[Vn Ky=k;x7[Vn=n;}}S ue(S i,S j,T uf E n=x7[Vn;U n?gg[Vn[(uf*n)>>8]:j Qs ql=0,qj=Wu ki[16]{};Zx nd(Yc,Y ky J ql==16 E bp=0,ne=-1,w9=Jj
r9[16]{};Z8<Ug;++k Kc jb=qr[Xn]C j=0;j<16;j++)r9[j]+=jb[j]==R[Va;}Z7<16;i++J r9[i]>ne)ne=r9[i],bp=i;if(ki[i]<ki[w9])w9=i;}qj=ne*10>=N*9?bp:w9;if(ky<ki[qj])U;}ki[qj]=ky;U8)qr[Vj]][qj]=Xr(i+1);qj=(qj+1)&15;ql=I ql+1,16);vs();}};A ud qg;Xi za Q,zf Q;Xi ug Q,xx Q,na;Xi gh,v8;Xd gi,yw;Xh j8(V6&zk J N<4)U;Xd ev Q,mc Q;Z7+1<N;++i E a=Vj],b=Vj+1];ev[i]=sv(Kx Vv(Kx Z md Yv j=0;j<Xs;j++)md+=qg.qr[a][j]==b;ug[a]=md;ev[i]+=gi*(Ue+40*X3)*md/16.;mc[i]=ev[i];}na=0;ug[R.back()]Yv Zp if(ug[j]<gh)xx[na++]=j;S gj=((Ug)*58)/100;X2(mc,mc+gj,mc+(Ug))H thr=mc[gj]Z q8=0;U8 J i+1==N||ev[i]<thr||i-q8+1>=16||!Vm(16)){Yd=q8;k<=i;++k){za[Xn]=i-k+1;zf[Xn]=k-q8+1;}q8=i+1;}}}Xi v9 Q,xe=0;Xd yx Q;Xh kz(Yc){A pair<Y,S>xa Q;S n=0;Z8+1<N;++k E a=Xn,b=R[Va H v=sv(Kx Vv(Kx;xa Ky={v-V v,yx[a])-kx*vn[b],a};}xe=V 1,I n,N/10));X2(xa,xa+xe-1,xa+n);Z7<xe;++i)v9[i]=xa[i].V0;}Wm kj(V6&zk,Qy,T qe=0){Zm r0=Vt;Zj b0=Qx(r0 V3,b1=Qx r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)E x=Uu(((Zm)b1*Qx N)V3,y;{Yl xb=Yo[v9[((b1 U1)*Qx xe)U1]],msk=-Uu((xe!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yl px=R[x];P Zj cs=I qe?qe:24u,Qx jf[px]);Zm r1=Vt Z pd=0;if(qe Hn&&(r1 V3<1073741824u E v=qg.qr[px][Vm(Xs)U9 y=X7;}X1!cs||Qx(r1 V3<687194767u)y=Uu(((Zm)Qx r1*Qx N)V3;Yr{Zj k1=1u+Qx(((Zm)Qx r1*cs)V3 Z yy=v6[Qw)px*24+Vm(Uu k1)];y=Yo[yy&0xFFFF];pd=yy U1 D Jq)M Zm r2=Vt Z hc=(qe||Qx(r2 V3<2576980378u)?I 6,N):N;S j9=1+Uu(((Zm)Qx r2*Qx hc)V3 Jx lt=x<y;Z5 sd=(r2&1ULL)!=0;if(pd&&((r2>>40)&3ULL))sd=(pd==2)X qe&&((r2>>42)&7ULL)<3ULL E hd=sd?za[R[y]]:zf[px];j9=hd Qs a1=sd?x+1:V 0,x-j9+1),b1p=sd?y:x+1,c1=sd?I Ug,y+j9-1):y-1;S b2=sd?I x,y+j9):V y+1,x-j9+1);V7=0;Vi=lt?a1:y;V5=lt?b1p:b2;X9=lt?c1:x;xl(Vb;Ye}if(N>=3&&b1<1073741824u E p1=Vm(N),d=1+uc(zk),p2=p1+d;if(p2>=N)M V7=1;Vi=p1;X9=p2;V5=-1;wq(Vb;Ye}Zj rl=Qx(Vt V3 Z j6=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)j6=4+Vm(5)Z d=uc(zk),i=Vm(N)Jx fw=(Vt&1ULL)!=0;V7=0;Vi=fw?i:i-d;V5=fw?i+j6:i;X9=fw?i+j6+d-1:i+j6-1;if(Vi<0||V5<=Vi||X9<V5||X9>=N)M xl(Vb;Ye}Vy he(V6&zk,Qy,S ke,S uh){Zm r=Vt Z x=Vm(N),y X(r&7)<2&&xe)x=Yo[v9[Vm(xe)]]Z u=R[x]X(r&24)&&Kz)y=Yo[v6[24*u+Vm(1+Vm(I 12,Kz)))]Xu];X1(r&Jw Hn E v=X6[Vm(Xs)U9 y=X7 Wc y=Vm(N)X Jq)Wn a=I x+1,y),c=V x+1,y)Z p=1+Vm(ke),q=1+Vm(ke)X(r&192)Ju)p=za[R[y]],q=zf[u]X((r>>12)&15)<(T)uh)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wc b=a+p,d=c+q;if(a<0||b>=c||d>N)Kr=d-1;m.j=c;O bq=Vo E x=Xr(i-1),y=Xr(j-1),v=Xr(i),w=Xr(j)H2(y,w),t=sr(x,w),z=H3);};bq(a,c);bq(b,d);V4=(Yi[d]W1[b])*(Yn[c]W6[a])-(Yn[d]W6[b])*(Yi[c]W1[a]);Ye}Vy ui(Ya Qn;V9<b Vs L v:xu[Xn])if(X7>=b&&X7<d)M Yd=c;k<d Vs L v:kn[Xn])if(X7>=b&&X7<c)M Ye}Vy me(Ya Qn;V9<b Jm+d-b>hi[Xn])M Yd=c;k<d Jm+a-c<lo[Xn])Wn xr=d-c-(b-a)X xr)Yd=b;k<c Jm+xr<lo[Xn]||k+xr>hi[Xn])M U ui(Vb;}Xh wt(Yb Qn;S uj Q;O p=R.Vh;Hh(p+a,p+b,uj);Hh(p+c,p+d,Kn)W7(p+a+(d-c),p+b,(c-b)*Y1);Hh(uj,Kn,p+d-(b-a));Hh(Kn,Kn+(d-c),p+a);s.ze(a,d-1);}Vy pe(Ya){U V7==2?me(Vb:V7==0?vo(Vb:v5(Vb Q0 ka(Yb J V7==2)wt(Vb;X1 V7==0)u3(Vb;Yr wr(Vb;Uq);}Q5 jm(Ya,S mf,Y qf=Un J mf==0)U-Q6)V4*qw;Xz v=wp(s.G,X3,Q6)m.p6*0.001)-qf*Q6)V4*qw-Q6)Qz*2e-6;U(Wh+V4>qP&&V4>0)?Yk:v;}Xd u6(V6&zk,S mf Wt vt=Jj nf Yv it=0;it<4000&&nf<600;it++){qt m X!kj(Qj)U4 d=jm(s,m,mf)X d<0&&isfinite(d)){vt+=-d;nf++;}}U nf?(vt/nf)/0.9:1e-6;}A qc jc;Xd kb=Yk;Xh qp(Yc J Wh>qP)U;Y f=s.qD(J4 f>kb){kb=f;jc=s;}}Zw qb{Q8 qv=1000000;Z5 zt=Zo S qy=0,q1 Q={},qO[J8,zi
Q;Ym)Xx mg[528]{},mh[528]{},qo[528]{},ng[32],ni[32];Zx nj(S a,S e){L g=a>>4;g<=(e-1)>>4;g++)ng[g]=nk(*Uy(mg+16*g)),ni[g]=nk(*Uy(mh+16*g))Wg nm(Yc){Km E&w=zi[Xn];w=Xw w+(qO[k]?2:-1),4,20);}xv(s);Km)q1[Va=q1[k]+qO[k];qy=q1[N];}Xi qu(S v,Jh){U V{0,Wd-k,k-U6})Wg kk(Yc,Jh E v=Xn;mg[k]=Wd-k;mh[k]=k-U6;qo[k]=zi[v];qO[k]=qo[k]*qu(v,k)Wg xv(Yc){Km)kk(s,k);Yd=N;k<528 Vs mg[k]=mh[k]=-9999;L g=0;g<32;g++)ng[g]=ni[g]=-9999;nj(0,N)Qs zg(P Qy)Q9 qy?q1[Uh]-q1[Vi]:0 Qs pg Yw,S e)P{A P VH id=Ua,7,8,9,10,11,12,13,14,15};VH vt{},bad{}C r=0;r<2;r++){P Xg sh=r?a-b:e-b;Yl z2=r?b:a,to=r?e:b;P Xg g0=z2>>4,g1=(to-1)>>4;L h=g0>>4;h<=g1>>4;h++){P VH x=(Uy ng)[h]-sh,y=(Uy ni)[h]+sh,q=id+Xg(h*16)Zg T f=hf(((x>0)|(y>0))&(q>=g0)&(q<=g1));f;f&=f-1,f&=f-1){Yl g=h*16+(Uo(f)>>1);P VH k=id+Xg(g*16);VH u=(Uy mg)[g]-sh,v=(Uy mh)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=Xg(z2))&(k<Xg(to))?u:(VH){};bad|=u>8;vt+=u*(Uy qo)[g];}Y9!nn(bad))U qv D nn(vt))U 0;VI t=((VI)vt<<16 U1)+((VI)vt U1)Wb t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qG=Xg __attribute__((__vector_size__(16)));Ka u7>Z5 fu(S z2,S to,S sh,S&q3,u7&xy)P{if(z2>to)Ye S i=z2;A P qG id=Ua,7};qG vt{},np{}J6 nq=[](P Xx*p){qG v;Zy&v,p,Vu v)Wb v;}Zg;i<=to;i+=8){qG x=nq(mg+i)-Xg(sh),y=nq(mh+i)+Xg(sh);qG d=x>y?x:y;d=d>np?d:np;if(i+7>to)d&=id<=Xg(to-i);qG jw=d>Xg(8)X __builtin_memcmp(&jw,&np,Vu jw))M vt+=d*nq(qo+i);}q3+=vt[0]+vt[1]+vt[2]+vt[3]+vt[4]+vt[5]+vt[6]+vt[7]Wb!xy(q3);}Ka u7>S xp(Ya,S k2,u7 xy)P{if(zt)U 0;P Yf=X9;if(V7==2 E j=m.j,d=c+1,z=-k2 X!fu(a,b-1,d-b,z,xy)||!fu(j,c,a-j,z,xy)||!fu(b,j-1,d-j-b+a,z,xy))U qv;U z D V7 E Vc[c],u=qu(x,c),v=qu(y,a)X V Qe>8)U qv;U qo[a]*u+qo[c]*v-qO[a]-qO[c]D mh[a]+c-b+1>8||mg[b]+b-a>8)U qv;Yl z=pg(a,b,c+1)Wb z==qv?z:z-k2 Wg jo(Ya,S q3 J zt)U;Yl br=qy;qy+=q3;Yl a=Vi,c=X9;if(V7==1){kk(s,a);kk(s,c)Wc V9<=c;++k)kk(s,k);nj(a,c+1)X qy){Yd=br?a:0;k<=(br?c:Ug);++k)q1[Va=q1[k]+qO[k]X br&&q3)Yd=c+2;k<=N Vs q1[k]+=q3;}}};Xd gk;A Xz uk=0.253,gl=1.29,u8=1.16;A Xz hg=2.4;Xh mi(Yc,S u E i=Wp,ql=Wu r=1./(W3)H xa[24],z3=0.002+100.0*X3;S*jb=v6.Vh+24*u;L v:q7[u]E j=X7,p=Xr(j-1)H u1=sv(Qe Vv(Qe,hh=sv(p,v)Vv(p,v)Z dv=V8(v,i+(i<j)),du=V8(u,j-(i<j));ll ri,rj;if(i<j){ll om=Yi[j]W1[i+1],pm=Yn[j]W6[i+1];ri=qR[v]*pm-x6[v]*om;rj=om*x6[u]-pm*qR[u]Wc{ll om1=Yi[i+1]W1[j+1],pm1=Yn[i+1]W6[j+1],om2=Yi[i]W1[j],pm2=Yn[i]W6[j];ri=om1*x6[v]-pm1*qR[v];rj=qR[u]*pm2-x6[u]*om2 Ji gm=z3*I 0.5,0.06*dv)+Xw 0.65*Y(ri)Hv)H gn=z3*I 0.5,0.06*du)+Xw 0.65*Y(rj)Hv)Z yy=((gm<=gn?2:1)<<16)|v;Y yz=p<0?0:hh-v7[p]H zl=u1-gk*bo[X4-kx*yz-(1-kx)*vn[v]*jg-I gm,gn)-z3*(0.25*abs(i-j)/N)X p>=0)zl-=yw*z3*(ug[p]/16.0)X v==q7[u].front())zl+=.35*z3;Y z=u1*r,reg=z-(vn[v]+v7[u])*r,di=abs(i+1-j),hj=r*bo[X4 H pu=rj*(r*qw),pv=ri*(r*qw)H k3=Xw I pu+.1*du,pv+.1*dv),-1.,3.)H xt=.29*I 8.,.2*I du,dv))-.74*Jk.2*du)-.54*Jk.2*dv)H xz=1.9*z+3.02*reg-1.16*V 0.,reg)-1.18*yz*r-1.37*Jk hj);xz+=xt-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q7[u].front());xz-=gl*(p>=0?ug[p]/16.:0.);xz-=u8*(.39*Xw pu,-1.,3.)+.25*Xw pv,-1.,3.)-.24*Xw I pu,pv),-1.,2.)+.71*k3+.51*Xw k3,0.,2.));zl=(1.-uk)*zl*(r*4.9)+uk*xz-hg*(i+1==j)Z k=ql++;Vd k&&xa[k-1]<zl){xa[k]=xa[k-1];jb[k]=jb[k-1];--k;}xa[k]=zl;jb[k]=yy;}}Xd jx(Yc Wt vt=Hf;L Ve++v)vt+=abs(Y(qR[v])*Yn[N]-Y(x6[v])*Yi[N])*qw;U Xw 0.003*N/(vt+0.1),0.45,4.0);}Xi k4 Q[32],mj[25][32];Xh ml(S u,T sh E cs=I sh,(T)Kz);Z7<32;++i E h=mj[cs][i];k4[u][i]=cs?v6[u*24+h]:u;}}Xh mm(T sh
){Z7<=N;Up qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Wt gp=0,g=Jj j Yv i=1;i<=k;++i)g+=Un/i;Z7<k;++i){gp+=g/k;g-=Un/(i+1);Vd j<32&&(j+.5)<32*gp)mj[k][j++]=i;}}L u=0;u<N;++u){ml(u,sh)C Ve++v)Kb=(Jd);}}Xi mo=2,hl=6,mp=3;Vy gq(V6&zk,Qy){Zm r=Vt Z u=U5 Zm(Zj(r))*N)V3 X S(r>>Ks(r U1 Xu)*na)U1];X1(r&3)Ju&&xe)u=v9[((r U1 Xu)*xe)U1]Z id=0,x=Wp,e=k4[u][(r>>35)&31]Z v=e Xu;if(U5 r>>47)&7)<mo Hn){id=((r>>56)*Xs)>>8;v=X6[id]X v<0||Xr(x+1)==v){id=qg.ue(u,id,(r>>4)&255);v=X6[id U9}e=v Qs y=X7 X Jq)M Z5 xm=x<y;Z5 q9=((e U1)&&((r>>40)&3))?Z5(e U3:Z5(r>>42&1)Z j9=1+U5(r>>50 Xu)*hl)>>14)X U5 r>>43)&7)<mp)j9=q9?za[v]:zf[u];{if(q9?(x+S(xm)<Wd-8||x+S(xm)>U6+8):(y-S(xm)<Qd-8||y-S(xm)>Wj+8))M Y9!(e U1)&&mo>S(r>>47&7)Hn E bt=id;j9=1;if(q9){Vd y+j9<N&&qg.qr[R[y+j9-1]][bt]==R[y+j9])++j9 Wc{Vd x>=j9&&qg.qr[R[x-j9]][bt]==R[x+1-j9])++j9;}}S z=q9?y+j9:x+1-j9;S a=Vi=xm?I x+1,V 0,z)):y;S b=V5=xm?(q9?y:x+1):I x,V y+1,z))Z c=xm?V y,I N,z)):x+1;X9=c-1;S i=a?R[a-Kg,j=R[b-1],k=Hk-1],qS=R[a],qO=R[b],qM=c==N?N:Hk];Zj g=qd[i][qO]+qd[j][qM]+qd[k][qS],h=Vk[i]+Vk[j]+Vk[k];m.p6=S(g&Yu-S(h&Yu;Qz=S(g Xl-S(h Xl;V4=(Yi[c]W1[b])*(Wr)-(Yn[c]W6[b])*(Wq);Ye}Xi kl Q[6],xc Q,gs;Xd gt,x8;A Xx jh Q7;Y0 S k5(Yc,S a,S c Uf=R[a-1],v=Hk-1],Vc[c]Wb jh[u][y]+jh[v][x]-jh[u][x]-jh[v][y];}Xh ul(Yc,S u E a=Wp+1,n=0,k[6]X a<N)L z=0;z<Kz;z Jv b=Yo[v6[24*u+z]Xu]Z d=abs(b-a)X!b||d<2 Wi v=R[b-1],Vc[b]Z qS=V8(x,b)+V8(y,a)Z qP=V8(u,b-1)+V8(v,a-1)Z g=k5(s,Kx-S(gt*28000*Q6(d)/N+.16*I 9,I qS,qP)))J4 n>=6&&g<=k[5]Wi t=I n,5);Vd t&&k[t-1]<g)k[t]=k[t-1],kl[u][t]=kl[u][t-1],--t;k[t]=g;kl[u][t]=y;n=I 6,n+1);}xc[u]=n;}Vy gu(V6&r,Qy,S ke,S uh Uf=Xf(N),x=Wp+1 X!xc[u]||x>=N)Wn y=Yo[kl[u][Xf(1+Xf(xc[u]))]]X x>y)Ud(x,y)X!x||x+1>=y)Wn Kq,d=Wu qm=-1e99;Qi<gs;j++){Zm w=Uz Z i=1+U5(w V3*ke)V3 Z k=(w&15)<(T)uh?i:1+U5(w>>8 Xu)*ke)U1)Z qS=x-(w&16?i:0),qM=y-(w&16?k:0),qP=qS+i,qO=qM+k X!qS||qS<0||qP>=qM||qO>=N Wi f=w&16?k5(s,qS,qM):k5(s,qP,qO);ll zb=(Yi[qO]W1[qP])*(Yn[qM]W6[qS])-(Yn[qO]W6[qP])*(Yi[qM]W1[qS])H q=f-zb*x8;if(q>qm)qm=q,a=qS,b=qP,c=qM,d=qO,V4=zb D!a)Kr=d-1;m.j=c;O jd=Vo E x=K0,y=R[j-1],v=Vj],w=R[j]H2(y,w),t=sr(x,w),z=H3);};jd(a,c);jd(b,d);Ye}Xd k6[4096];Xi mr,ms;Vy fan(V6&r,Qy,Xy gv,Y&zm){Zm a=Uz,b=Uz Z u=U5 Zm(Zj(a))*N)V3 X S(a>>Ks(a U1 Xu)*na)U1];X1!(a&3)&&xe)u=v9[((a U1 Xu)*xe)U1]Z i=Wp+1,e=k4[u][a>>35&31],v=e Xu;if(S(a>>46&7)<mo Hn){v=X6[(a>>56)*Xs>>8 U9 e=v Qs j=X7 X i==j||i-1==j)M Z5 q9=e U1&&(a>>40&3)?Z5(e U3:Z5(a>>42&1)X q9?V8(v,i-(i>j))>8:V8(u,j-(i<=j))>8)Wn x=i==N?N:Vj],y=!j?N:R[j-1];ll q=Yi[j]W1[i],p=Yn[j]W6[i]H qK=qw*qf*p,qJ=qw*qf*q;S j9=S(a>>43&7)<mp?(q9?za[v]:zf[u]):1+U5(a>>50)*ms)>>14)Z mn=i<j?(q9?j+1:0):j+1,mx=i<j?(q9?N:i-1):i-1;if(mn>mx)Wn k=q9?I mx,j+j9):V mn,i-j9);Zj l=Kb,h=Vk[u]+Vk[y];Xz z3=X3*Ue;Y th=1/z4,qm=Jj mt=-1;Qf;t<mr;t Jv w=k+(q9?t:-t)X w>mx||w<mn)w=q9?mn+t-1:mx-t+1;if(w<mn||w>mx)Y2 S o=w?R[w-Kg,d=w<N?R[w]:N;Zj ge=l+qd[y][d]+qd[o][x],k2=h+Vk[o]Z dg=S(ge&Yu-S(k2&Yu,dr=S(ge Xl-S(k2 Xl H z8=k6[b&4095]*th;Y z=gv+dg*z3-dr*2e-6-(Yi[w]W1 Qg*qK+(Yn[w]W6 Qg*qJ+z8;if(z>qm){qm=z;zm=z8;mt=w;m.p6=dg;Qz=dr;Y2}b>>=12 D mt<0)M k=mt;Vi=I{i,j,k});X9=V{i,j,k})-1;V5=i+j+k-Vi-X9-1;V4=(Yi[k]W1 Qg*p-(Yn[k]W6 Qg*q;Ye}Xi um,ph;Wm hn(Yb,qb&w,Y z8,X5,RNG&r E Yy=Uh;Z5 zr=b-a<c-b;if(I b-a,c-b)>4||c-a<3)M Zm wu[8]={}J6&jb=zr?kh:kq;O jd=Xb v Kc*p=&jb[ko*v]C z=0;z<ko;z++)wu[z]|=p[z];}Z l=zr?b:a,h=zr?c:b;Yd=zr?a:b;k<(zr?b:c)Vs jd(Xn)Z p Q,t Q,n=0,f=0;Z5
mv=ph&&Xf(16)<ph;S kc=-1;L d=0;d<h-l;d Jv k=zr?l+d:h-d-1,x=Xn;Z5 mw=wu[x>>6]>>(x&63)&1 X!mw&&mv&&k==kc){mw=true;jd(x)D mw J n>=um)M t Ky=x;if(mv&&((zr?za[x]:zf[x])>1))kc=k+(zr?1:-1)Wc p[a+f++]=x D!n||!f)M if(zr){Hh(R.Zz+a,R.Zz+b,p+a+f);Hh(t,t+n,p+c-n)Wc{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hh(R.Zz+b,R.Zz+c,p+a+n)Qs dg=0,de=0,xp=-Jz,u=Xr(a-1),v=u;ll po=Yi[a],dc Yv i=a;i<=c;i Jv x=i==c?Xr(c):p[i],y=Xr(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xp-S(k&Xp;de+=S(j U3-S(k U3;u=x;v=y;if(i==c)Y2 S d=V8(x,i)X d>8)M xp+=d*w.zi[x];dc+=(po-Yi[Yo[x]])*x6[x];po+=qR[x]D Wh+dc>qP||dg*Uc-de*2e-6-qf*dc*qw+z8<=qa*xp)M Hh(p+a,p+c,R.Zz+a);s.ze(a,c-1);Wh+=dc;s.Gi+=dg;s.Ei+=de;s.kw();w.jo(s,m,xp);Ye}Xd y4[65536],bu,vu;Xi gw,bv;Wm my(V6&r,Qy,Xy qa,Y&zm E a=(xe&&Xf(4)Ju)?(Yo[Qt]+1)%N:Xf(N)Z j6=I N-a,Xf(16)<bv?za[R[a]]:1+Xf(gw))Z b=a+j6,Vc[b-1],fi=0,fj=N-j6;L i=a;i<b;i++Uf=Vj];fi=V fi,Qd-i+a);fj=I fj,Wj-i+a)C v:kn[u])if(X7<a)fi=V fi,X7+1)C U7)if(X7>=b)fj=I fj,X7-j6)D fi>fj)Wn l=Xr(a-1),h=Xr(b)J6 zl=Vo){Zj z=u2(K1 Wb S(z&Yu*X3*Ue-S(z Xl*2.e-6;}H jg=qf*qw*(Wr),bw=qf*qw*(Wq)H c0=zl(l,x)+zl(y,h)-zl(l,h)-jg*Yi[a]+bw*Yn[a];T ho=Uz Xu;Y qN=bu/z4,ss=Jj q5=-1;Y qm=c0+qN*vu*y4[Uz Xu]-I 2.e-3,qa*8);Yd=fi;k<=fj+j6;k++J(k>=a&&k<=b)||(k<a?k:k-j6)<fi||(k<a?k:k-j6)>fj Wi i=Xr(k-1),j=Xr(k)H z=zl(i,x)+zl(y,j)-zl(K1-jg*Yi[k]+bw*Yn[k]H nx=y4[(ho+k)Xu]*qN;if(z+nx>qm)qm=z+nx,q5=k,ss=nx D q5<0)M Vi=I a,q5);X9=V b,q5)-1;V5=q5<a?a:b;xl(Vb;zm=V 0.,ss);Ye}Xi nu,u9 Q[12],nr Q;Xh zp(){Wv E n=Wu ub[12]J5{if(qo[X4<-1e6 U4 x=qo[X4-jg*v7[u]Z t=I 11,n)X n==12&&x<=ub[11])B Vd t&&x>ub[t-1])ub[t]=ub[t-1],u9[v][t]=u9[v][t-1],t--;ub[t]=x;u9[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xi k7;Xd jp,zj,k8;Xd y5,mz,m0,z9;A array<ll,3>m1[24];Xi q4;Xi nv,k9;Xd y6;A Vf fv Q7;Xi bx,m2;Ka qN,class qG>AL Y0 Zx swing(qN*qS,S x,S y,S W4,S V0){qN t[528];Yl n=x+y,W=32/Vu(qN)J6 zm=[](qN*to,P qN*z2,S n,qN jd)AL{S i=0;qG v Zg;i+W<=n;i+=W){Zy&v,z2+i,Jw;v+=jd;Zy to+i,&v,32)D i<n J n>=W){Zy&v,z2+n-W,Jw;v+=jd;Zy to+n-W,&v,32)Wc for(;i<n;Up to[i]=z2[i]+jd;}};zm(t,qS,n,0);zm(qS,t+x,y,W4);zm(qS+y,t,x,V0)Q0 un(Ht Qy,S q3 J w.zt){ka(Vb;U;}Yl a=Vi,x=V5-a,y=Uh-V5,n=x+y,e=a+n,q=I x,y)Z*p=R.Vh X q<=4){A W8 id=Ua,7};A P VS is=Ua,7}Jx up=x<=y;Yl l=n-q,z2=up?q:-q,W4=up?0:q,c7=a+(up?l:0),hp=up?a:V5;Yl dO=up?S(Yi[a]W1[V5]):S(Yi[e]W1[V5]),dP=up?S(Yn[a]W6[V5]):S(Yn[e]W6[V5])Z wv[4];Z8<q Vs wv[k]=p[hp+k]Z*P TO=(S*)Yi+1,*P TP=(S*)Yn+1;O xr=Xb o)AL{Yl k=a+W4+o;W8 in=id<l-o;P VS is2=is<Xg(l-o)J6 nw=Xb*qS,S jd)AL{VI v,w;Zy&v,qS+k+z2,Jw;Zy&w,qS+k,Jw;v=in?v+jd:w;Zy qS+k,&v,Jw;}J6 ny=[&](Xx*qS,S jd)AL{VS v,w;Zy&v,qS+k+z2,16);Zy&w,qS+k,16);v=is2?v+Xg(jd):w;Zy qS+k,&v,16)Wb v;};nw(p,0);nw(TO,dO);nw(TP,dP);ny(w.mg,z2);ny(w.mh,-z2);ny(w.qo,0);}X up)L o=0;o<l;o+=8)xr(o);Yr L o=(l-1)&~7;o>=0;o-=8)xr(o)Z uo=TO[c7-1],up2=TP[c7-1];Z8<q Vs{Yl v=wv[k],z=c7+k;P O&f=ys[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.mg[z]=f.e-z;w.mh[z]=z-f.l;w.qo[z]=w.zi[v];}V9<e Vs Yo[Us]=k Wc{S*z=p+a,t Q X x<y){Zy t,z,Y1*x)W7(z,z+x,Y1*y);Zy z+y,t,Y1*x)Wc{Zy t,z+x,Y1*y)W7(z+y,z,Y1*x);Zy z,t,Y1*y);}ll o=Yi[a],r=Yn[a];V9<e;k Jv v=Us;O&z=ys[v];X7=k;Yi[Va=o+=z.o;Yn[Va=r+=z.p;w.mg[k]=z.e-k;w.mh[k]=k-z.l;w.qo[k]=w.zi[v];}}w.nj(a,e)Z br=Hl;Hl+=q3;if(br||Hl E q8=br?Jl[a]:0;V9<e;k+=8){VS u,v,c;Zy&u,w.mg+k,16);Zy&v,w.mh+k,16);Zy&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yt(u,VI);Zy w.qO+k,&d,Jw;}
V9<e Vs Jl[Va=q8+=w.qO[k]X Hl J!br)fill(Jl+1,Jl+a+1,0)X!br)fill(Jl+e+1,Jl+N+1,q8);X1 q3)Yd=e+1;k<=N Vs Jl[k]+=q3;}Y9 Vi)s.u1(Vi-1);s.u1(Vi+y-1);s.u1(X9);Uq);}Zw vv{S ya Q[16],qj=0;Z5 xx=Zo Zx x0(){W5 Yz(ya[u],16,-1)J5 Qf;t<Xs;t Jv v=X6[t]X v>=0)ya[v][t]=u;}}Zw n0{S i,j,k;}Z gx(Yc,S g,n0*hq,S rn J!xx||Xs<4)U 0;Yl u=R[g-1],v=R[g]Z m=0,l=0,r=0,k2[4],vm[4],t=qj;O n5=Vo,Jh J i<j?(k<i||k>j):(k>j&&k<i))hq[m++]={i,j,k};}X++qj>=Xs)qj=0;O jd=Vo,S t E a=K0,b=R[j]Z h=i-1,k=j+1;h=V 0,i-zf[a]),k=I N,j+za[b]);n5(i,j,k);n5(i,j,h);};constexpr S ww=2;L z=0;z<Xs;z++){t=(t+1==Xs?0:t+1)Z a=ya[v][t],b=X6[t]X a==u||b==v Wi i=a==-1?-1:Yo[a]+1,j=b==-1?-1:Yo[b]X i==-1&&j==-1)B Z5 p=l<ww&&a!=-1&&i!=g+1,q=r<ww&&b!=-1&&j+1!=g;L x=0;x<l;x++)if(k2[x]==a)p=Zo L x=0;x<r;x++)if(vm[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)n5(g,j,i)X p){k2[l++]=a;jd(i,g,t)D q){vm[r++]=b;jd(g,j,t)D l>=ww&&r>=ww)Y2}U m;}}zv;Zw Tide{S at=2048;Vf gy[32768]Z x0(ll c,ll g,ll e)P{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Z5 m3(Ya,Y wx)Q9 Vf(at-gy[x0(Wh+V4,s.Gi+m.p6,s.Ei+Qz)])<=32 Wg x4(Yc){gy[x0(Wh,s.Gi,s.Ei)]=++at;}}vp;Xi va[24][3],bz[24][3];Zw hr{Y zh=0,yb=0,kf,kd,jy,z7=0,rr[Hi,bb[Hi;F rf[Hi,bf[Hi;Zx xv(){zh=0 Wg jo(Yc,Y q2){kf=Uc;kd=W3 H x5 Q;X0(v7,N,rr);X0(vn,N,bb);rr[N]=bb[N]=-1e9;Z8<Ug;k++Uf=Xn,v=R[Va;T e=Vk[u];x5[k]=v7[u]+vn[v]-(e&Yu*kf+(e Vg Qs x=Ug-V 1,N/Jw;X2(x5,x5+x,x5+Ug)H h=x5[x]+.035*kd X!z7)z7=h;Yr z7+=.22*(h-z7);yb=V.03*kd,z7);zh=.855;zh*=Xw.958-q2,0.,.16)*6.25;jy=.70*kd;L u=0;u<=N;u++)rf[u]=F(rr[u]-yb),bf[u]=F(bb[u]);}Z1 F c8(S u,S v,Zj e)P{Y z=rr[u]+bb[v]-(e&Yu*kf+(e Vg;U F(zh*Xw z-yb,0.,jy));}Z1 Y y7(S x,S y,S z,S qS,S qP,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q9 c8(x,qP,e)+c8(y,qM,f)+c8(z,qS,g)-c8(x,qS,h)-c8(y,qP,i)-c8(z,qM,j);}Z1 Y jd(Ya)P{if(!zh||V7)U 0.;Yf=X9;S x=a?R[a-Kg,y=R[b-1],z=Hk],qS=R[a],qP=R[b],qM=c+1<N?Hk+Kg;U y7(x,y,z,qS,qP,qM,qd[x][qP],qd[y][qM],qd[z][qS],Vk[x],Vk[y],Vk[z]);}}z5;Xh uq(Z4){Xz es=29000/(X3*100+Hg);yv=1/es;Y6 sf=Uc*es,rf=2e-6*es,st=z5.zh,li=z5.jy*es;Y8){Y6 a=st?z5.rf[i]*es:0;F b Xj U2 b[j]=st?a+z5.bf[j]*F(es):0;P Zj*q=qd[i]Z*o=ft[i];Y6 rs=v7[i]*es;J9{F v=S(q[j]&Yu*sf-S(q[j]Xl*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;F k=I 32000.f,V 0.f,rs+F(vn[j])*F(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xu)|S(k)<<16;}o[N]=0;}Yz(ft[N],512,0);s.We;}Zw b3{Zw Way{T Xg a,b;Hj ht{Way fk[2];};ht gz Q7;Zw y8{Xg i,j,x,y;};y8 x4(Ya,S g E l=Vi,c=V5,h=Uh;S zg=g==l?h:g==c?l:c,g3=g==l?c:g==c?h:l;S a=R[g-1],b=R[g],x=Xr(zg-1),y=Xr(g3)Wb{(Xg)a,(Xg)b,(Xg)x,(Xg)y}Wg y9(y8 u J xd)Ud(u.i,u.j),Ud(u.x,u.y)J6&h=gz[u.i][u.j]Z n=2;Jh=0;Vd k<n-1&&(h.fk[k].a!=u.x+2||h.fk[k].b!=u.y+2))k++Zg;k;k--)h.fk[k]=h.fk[k-1];h.fk[0]={(T Xg)(u.x+2),(T Xg)(u.y+2)}Qs fx(Yc,S g,vv::n0*rn,S tc E a=R[g-1],b=R[g]J6&h=xd?gz[b][a]:gz[a][b]Z n=2;L v=0;v<n;v++Kc q=h.fk[v]X!q.a)Y2 S x=q.a-2,y=q.b-2;if(xd)Ud(x,y)Z i=x<0?0:Yo[x]+1,j=y<0?N:Yo[y]X i==g||j==g)B O jd=Xb p,S q,Jh J p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;if(k==q||k==p)U;rn[tc++]={p,q,k};}X j<N)jd(g,j,i);X1 i>0)jd(i,g,j);}U tc;}}ji;Q8 MSZ=65536;Zw Memo{Zw Cell{Vf xa,hu;F jz;}g4[MSZ];T hv(Ya){T x=R[Vi]*509+R[V5],y=R[X9]*509+R[V5-1];T z=(Xr(Vi-1)+1)*509+Xr(Uh)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}g5;Yx F m4=1e-5f;Xi jq;Wm km;Q8 g6=5;Wm zw(Ht Qy,Y jz,X5,S q0
){TK(q0==q4?0:4)if(q0==q4)km=false,jq=8;T x0=g5.hv(Vb;O&fy=g5.g4[x0/(65536/MSZ)U1];P Vf g7=x0;F n6=jz;if(fy.xa==g7&&Vf(vp.at-fy.hu)<1024&&jz<=fy.jz+.024*z9)Wn k2=Jz;m1[q0]={Wh,s.Gi,s.Ei}J6 no=[]Uu{M}Z v=Hq,m,k2,no)X v==w.qv)M TK(6)un(s,w,m,v);jz-=v*qa;TK(1)S n7[3]={Vi,Vi+Uh-V5,Uh}Z g=-1;Y g8=1e5;O wa=Xb k J k<=0||k>=N)U;S x=R[k-1],y=Xn;Zj e=Vk[x]H z=(e&Yu*Uc-Hg*((e Xl*Ue)-v7[x]-vn[y]X z<g8)g=k,g8=z;}C t=0;t<3;t Jv k=n7[t];wa(k);va[q0][t]=Xr(k-1);bz[q0][t]=Xr(k);}Yd=q0+1;k<=q4 Vs Qi<3;j Jv x=va[k][j]X x>=0&&Xr(Yo[x]+1)==bz[k][j])wa(Yo[x]+1)D g>0 Uf=R[g-1],v=R[g]Z jy=I Kz,m2)Z n=I nu,nr[v])H qm=q0?-zj:0.,m5=Wu g9=q0?-zj-mz*z9:0.;Y fz=q0?m0*z9:0.;qt pk,pl;S ea=N,eb=N Jx n9=q0&&!km;Y vb=0.;S ur=jy+n;S m6=ur?bx:0;__builtin_prefetch(xd?&ji.gz[v][u]:&ji.gz[X4);vv::n0 x7[64]Z tc=zv.gx(s,g,x7,g6);tc=ji.fx(s,g,x7,tc);Ym)Xi ci[136],cj[136],ck[136]Z ns=0;Yl*qK=R.Vh,*qJ=Yo.Vh;P r5*TO=Yi,*TP=Yn;L t=tc;t--;Kc&o=x7[t]X o.i==o.j||o.i==o.j+1)B ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k D m6 E pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]C z0=0;z0<ur;z0 Jv z=jy==n?(z0>>1)+((z0&1)?jy:0):z0,i=g,j=g;if(z<jy)j=qJ[v6[u*24+z]Xu];Yr i=qJ[u9[v][z-jy]]+1 Jx in=i>j;Yl a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U5 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qf,z=0,j9=1;t<m6;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-j9);ck[ns+1]=I h1[z],k1[z]+j9);ns+=use[z]X++z==ur)z=0,++j9;}}TK(2)L t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Y6 sf=yv,cf=qf*qw,pf=qa,rm=jz;Yl*lk=s.lw,*jn=ft[0];Y6 cw=q0?y5*sf:0,cc=fz;O cb=[](VI x)AL{U Yt(x,VF);}J6 m7=[Kt,q-(q>0?(VI){}+1:(VI){}))Wb q==0?(VI){}+N:x;}J6 yd=[Kt,q+(q==N))Wb q==N?(VI){}+N:x;};Ym)J7 wb[136],ec[136];A T Ws zy[17];Y6 g8=F(g9)-m4;Qf;t<ns;t+=8){W8 qF=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),ro=qF<qI?qF:qI,hw=qF+qI-ro,qE=ro<K?ro:K,qO=hw>K?hw:K,qM=qF+qI+K-qE-qO;VI ok=(K!=ro)&(K!=hw)&~((qE==Vi)&(qO==Uh)&(qM==n7[1])J4!w.zt)ok&=(f0(w.mh,qE)+qO-qM<=8)&(f0(w.mg,qM)+qM-qE<=8)X!wc(ok)){zy[t>>3]=0;B}W8 x1=m7(qF),y1=yd(qF),x2=m7(qI),y2=yd(qI),x3=m7(K),y3=yd(K);W8 f1=qx(jn,(x1<<9)+y2),f2=qx(jn,(x2<<9)+y3),f3=qx(jn,(x3<<9)+y1);W8 f=(f1<<16 U1)+(f2<<16 U1)+(f3<<16 U1)-qx(lk,x1)-qx(lk,x2)-qx(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=cb(o U1)*cw;*Yj(ec+t)=cr<cc?cr:(VF){}+cc;W8 po=qx(TO,qF),pp=qx(TP,qF);VF hx=rm+cb(f)*sf-(cb(qx(TO,K)-po)*cb(qx(TP,qI)-pp)-cb(qx(TP,K)-pp)*cb(qx(TO,qI)-po))*cf;if(Hl)hx+=pf*cb(qx(Jl,qO)-qx(Jl,qE));*Yj(wb+t)=hx;zy[t>>3]=wc(ok&(hx>g8));}Zw hy{F xa;S q,p;}ye[136]Z nl=0;O m8=Xb q,qt&h)Hx[q],k=ck[q],a=I K1,b=V K1;h.a=I a,k);h.c=V b,k);h.b=a+b+k-h.a-h.c;h.c--;}J6 b4=Xb q,qt&h,Zj*e,Y&vc)Hx[q],k=ck[q],xi=i?qK[i-Kg,yi=i<N?qK[i]:N,xj=j?qK[j-Kg,yj=qK[j],xk=k?qK[k-Kg,yk=k<N?qK[k]:N;P ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zj qS=e[0]+e[1]+e[2],qA=Vk[xi]+Vk[xj]+Vk[xk];h.p6=S(qS&Yu-S(qA&Yu;h.p7=S(qS Xl-S(qA Xl;vc=z5.zh?z5.y7(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vk[xi],Vk[xj],Vk[xk]):0.;}J6 pn=[&](P qt&h){array<ll,3>xa{Wh+h.dC,s.Gi+h.p6,s.Ei+h.p7}C x=q0;x<=q4;x++)if(m1[x]==xa)Ye M};TK(3)Qf;t<ns;t+=8)for(T f=zy[t>>3];f;f&=f-1){Yl q=t+Uo(f);qt h;m8(q,h);Yl p=w.zt?0:w.pg(h.a,h.b,h.c+1)X p==w.qv)B Y6 v=wb[q]-pf*p;if(v<=g8)B Yl d=p-w.zg(h)X v>-m4){Zj e[3]H vc;b4(q,h,e,vc)H wx=H4-qa*d;if(wx>0 J pn(h)||vp.m3(s,h,wx)||!qk(s,h))B O b5=ji.x4(s,h,g)X q0&&jq){--jq;if(zw(s,w,h,d*qa,Wy(b5);
Ye}}ji.y9(b5);TK(4)un(s,w,h,d);TK(1)Ye}Y9 q0)ye[nl++]={v+ec[q],q,0};}TK(5)L xm=n9?2:1;nl;E x Yv i=1;i<nl;Up if(ye[i].xa>ye[x].xa)x=i;P hy l=ye[x];ye[x]=ye[--nl]X l.xa<=F(-zj))Y2 qt h;m8(l.q,h)Z u=qK[h.a],y=qK[h.c]X!l.p&&Vf(nv-fv[u][y])<k9){ye[nl++]={l.xa-F(y6*z9),l.q,1};B Y9!qk(s,h))B Zj e[3]H vc;b4(l.q,h,e,vc)X pn(h)||(pk.b&&h.a==pk.a&&h.b==pk.b&&h.c==pk.c)U4 f4=H4;if(f4<-1e9)B if(!pk.b)pk=h,m5=f4,ea=u,eb=y;Yr pl=h,vb=f4 X!--xm)Y2 Y9 pk.b){b3::y8 fk=ji.x4(s,pk,g)X zw(s,w,pk,m5,Wy(fk);Ye}fv[ea][eb]=nv;if(pl.b&&!km){km=true;b3::y8 fk=ji.x4(s,pl,g)X zw(s,w,pl,vb,Wy(fk);Ye}}}}qt cd;cd.a=Vi;cd.c=X9;cd.b=n7[1];cd.dC=-V4;cd.p6=-m.p6;cd.p7=-Qz;TK(4)un(s,w,cd,-v);TK(1)fy={g7,Vf(vp.at),n6};M}Zw m9{S pn=0,n Q,zo Q;Zx jo(Yc){++pn Xk Uf=Xn,v=Xr(k+1)X n[u]&&zo[u]==v)n[u]++;Yr n[u]=1,zo[u]=v;}}Y zh Ys Q9 n[a]&&zo[a]==b?Jk Y(n[a])/V pn,1)):0.;}}xn;Zw we{using b6=Zm;Q8 qQ=3841,qL=8192,K=12288,qI=4096;Zw Arc{Xg v,kc;Hj b7{S hz,qr;Y wb;Hj h0{b6 xa;S ta;ll yf;b6 rp;Hj Map{h0 vw[qQ+1]Z ql=Jj jb[qL]={};Xx W4[4][qI],qr[4][qQ+1];Zx xv(){ql=0;Ut(jb,0,Vu(jb));Ut(W4,0,Vu W4)Qs qj(b6 x){T g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vd jb[g]&&vw[jb[g]].xa!=x)g=(g+1)&(qL-1)Wb g Qs jd(b6 x,b6 rp=0 E&i=jb[qj(x)]X!i){i=++ql;vw[i]={x,-1,0,rp}C b=0;b<4;b++Kc&w=W4[b][(rp>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}U i;}}tb[2];b7 ed[2][K];Arc td Q[K];Xx p[qQ]Q;b6 xa Xj,w2[qQ],g7 Q,te[qQ]Z n=Jj size=3840;Y q8=0.283,qr=q8;we(){RNG r(93979)C z=0;z<512;z++){xa[z]=(Uz&~511ull)|z;if(z<505)g7[z]=Uz&~(b6(qI-1)<<((z&3)*12));}}Zx nd(Yc,Y q2 J q2<qr||n>=size||n>=qQ-1)U;X0(R.Vh,N,p Ky);qr+=(.985-q8)/size Wg us(Z4,Y jw,S yg=0,Y qf=1.){X0(R.Vh,N,p[n])Z r=n+1-yg;Yz(w2,r,0);Yz(te,r,0);Map*x=tb,*y=tb+1;b7*u=ed[0],*v=ed[1];x->xv();x->vw[x->jd(0)].ta=0;u[0]={N,-1,0}H kf=X3*Ue;Y qm=1e-12;S end=-1,h2=-1;Y zm=0;O w=[&]Ys{Zj h=qd[a][b]Wb(h&Yu*kf-(h Vg;}Z by[qQ]Xk J!(k&3)&&Xe>jw)Y2 y->xv()C j=0;j<r;j Jv v=p[j+yg][k];w2[j]^=xa[v];te[j]^=g7[v];by[j]=y->jd(w2[j],te[j])Qs q=Jj bt=Xn,yw=k?R[k-Kg;zm+=w(yw,bt)W1[k]*x6[bt]*qw*qf;L h=1;h<=x->ql;h++){h0&z2=x->vw[h]X z2.ta<0)B L b=0;b<4;b++)L t=y->W4[b][(z2.rp>>(12*b))&(qI-1)];t;t=y->qr[b][t]){b6 q3=z2.xa^y->vw[t].xa;S z=q3&511 X(z&3)!=b||z>=N||q3!=xa[z]||lo[z]>k||hi[z]<k U4 f4=-1e30;S arg Yv i=z2.ta;i>=0;i=u[i].qr Wt f=u[i].wb+w(u[i].hz,z)X f>f4)f4=f,arg=i;}f4-=z2.yf*x6[z]*qw*qf;h0&to=y->vw[t];to.yf=z2.yf+qR[z]X q>=K)B td[k][q]={(Xg)z,(Xg)arg};v[q]={z,to.ta,f4};to.ta=q;if(t==by[r-1]E zo=k+1<N?R[Va:N;Y f=f4-zm+w(z,zo)-w(bt,zo)X f>qm)qm=f,end=k,h2=q;}++q;}Y9!q)Y2 Ud(Qe;Ud(x,y)D end<0)U;O ps=R;Yd=end;k>=0;k--Kc a=td[k][h2];h2=a.kc;ps[k]=a.v D zx(ps)&&d4(ps)>s.qD()+1e-12 J jt(ps)<=qP)s.xv(ps),U0 X1 qf<2.5&&Xe<jw)us(s,jw,yg,qf==1.?1.5:2.5);}}};A we fl;Zw Flow{Zm wf Q[8]={};Xx kc Q={},k3 Q={}Z wg=Wu un=1.,h3=1.,ut=1.,uu=-1.;Zx pw(Yc,Y qs E h4=0,jd=0,ee=0 Xk Uf=Xn,v=k==Ug?N:R[Va;Zm&jb=wf[u][v/64],h=Jg(v&63);h4+=v!=kc[u];jd+=!(jb&h);jb|=h;ee+=I 12,abs(k3[u]-k));k3[u]=k;kc[u]=v D++wg==1)U;Y z=h4+.03*N;un+=.2*Q6(h4)/N-un);h3+=.2*(jd/z-h3)H tf=Xw ee/(9.*z)-(1.23-.46*qs),-.55,.55);ut=exp(0.5625*tf)H ce=h3;if(uu<0&&qs<jp&&qs>=.18&&ce<0.07){uu=qs;jp=qs;}}}vq;Zw tj{S yh=1,cg=12,ef=5;S eg=2048,uh=5;Y wy=.35,q8=.28;Zw tk{ll zb;Y xa;S w7,wx,eh,q3;Hj h5{tk a[16]Z n,ch;Zx c7(tk q E j=n++;Vd j&&a[j-1].xa<q.xa)a[j]=a[j-1],--j;a[j]=q;}Hj f5{qt m;S h6=0,q3=Wu zl=0,xa=0;};Xd cl(Y amp,T uf,S u,Kl amp*y4[((uf^T(u*509+v)
)*0x9e3779b9u)U1];}Z5 cm(Yc,P qb&w,S h,X5,Y z8,Y f6,T uf,f5&ps){h5 xm[41],zr[41]Z wh[2]={};Xz kf=X3*Ue Jx b8=js+s.G>=1.;Yl f=R[h-1],t=R[h];T z7=qd[f][t]C q9=0;q9<2;q9 Jv n=q9?N-h:h;O cn=q9?zr:xm;L vd=0;vd<=I n-1,cg);vd Jv i=q9?h+vd:h-vd;S u=q9?Vj]:K0 X V8(u,h-1+q9)>8||(!vd&&yh==2))B O&q=cn[wh[q9]];q.n=0;q.ch=u X!vd)q.c7({0,0,h,0,0,0});Yr L j6=1;j6<=I n-vd,ef);j6 Jv c=q9?i+j6:i-j6;qt m;Vi=q9?h:c;V5=i;X9=(q9?c:h)-1 X!qk(Vb)Y2 S q3=Hq,m,Jz,[]Uu{M}J4 q3==w.qv Wi p=c?Hk-Kg,d=c<N?Hk]:N;T k2=qd[p][d]+qd[K0][Vj]];T xz=q9?qd[p][t]+qd[K0][d]:qd[p][Vj]]+qd[f][d]Z g=S(xz&Yu-S(k2&Yu,r=S(xz Xl-S(k2 Xl;ll b9=(Yi[Uh]W1 Qg*(Yn[i]W6[Vi])-(Yn[Uh]W6 Qg*(Yi[i]W1[Vi]);q.c7({b9,g*kf-r*.000002-b9*qf*qw-q3*qa,c,g,r,q3})D q.n)++wh[q9];}}L a=0;a<wh[0];a++)L b=0;b<wh[1];b++Kc&x=xm[a]J6&y=zr[b]Z u=x.ch,v=y.ch X(u==f&&v==t)||(yh==3&&u!=f&&v!=t))B T e=Kb Z g=S(e&Yu-S(z7&Yu,r=S(e Xl-S(z7 Xl H tl=g*kf-r*.000002+z8;Y tn=cl(f6,uf,Qe H ve=Qu;Z7<x.n;Up{O&l=x.a[i]X b8&&l.xa+y.a[0].xa<ve)Y2 Qi<y.n;j++Kc&z=y.a[j]X b8&&l.xa+z.xa<ve)Y2 qt m;Vi=l.w7;X9=z.w7-1;V5=Wp+1;m.j=X7;m.p6=g+l.wx+z.wx;Qz=r+l.eh+z.eh;V4=l.zb+z.zb;S q3=l.q3+z.q3;Y d=Wk-qa*q3;if(d+z8<=0 U4 qy=d+z8+tn;if(qy>ps.xa)ps={m,h,q3,d,qy},ve=Qu;}}}U ps.h6!=0;}Xh db(Ht f5&ps Kc&m=ps.m;S h=ps.h6;O b=R.Zz X V5<h)rotate(b+Vi,b+V5,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uh);K3;Uq);w.jo(s,m,ps.q3);}Z5 ei(Ul E h=1+Xf(Ug)X xe&&Xf(8)<uh)h=I Ug,Yo[Qt]+1);f5 a;T uf=Uz X!cm(s,w,h,Ur,k6[uf&4095]/z4,wy/z4,uf,a))M db(s,w,a)X!Hl)U0 Ye}};Xh jj(Yc){L a=0;a<N;++a){yx[a]=-1e9;L c:q7[a])yx[a]=V yx[a],sv(a,c)Vv(a,c)-kx*vn[c]);}}Xh cp(Z4,qb&w,T qe){xd=!xd;Ud(qR,x6);Ud(kn,xu);Ud(kq,kh);reverse(p8.Zz,p8.W9);Y8 E l=lo[i];lo[i]=Ug-hi[i];hi[i]=Ug-l;ys[i]={S(qR Qg,Qr};Ud(v7[i],vn Qg;xc[i]Yv j=0;j<i;j++){Ud(SR[i*N+j],SR[j*N+i]);Ud(jh[Vn,jh[j]Qg;Ud(bo[Vn,bo[j]Qg;Ud(qo[Vn,qo[j]Qg;Ud(fv[Vn,fv[j]Qg;}}Qf;t<Xs;t Jv a Q;Yz(a,N,-1)J5{S v=X6[t]X v>=0)a[v]=u;}W5 X6[t]=a[u];}qg.vs()J6 ej=[&](qc&x){reverse(x.p.Zz,x.p.W9);x.We;};Ud(za,zf)X xn.pn){m9 mc{};mc.pn=xn.pn;Yz(mc.zo,N,-1 Vq a Jv b=xn.zo[a]X b>=0)mc.zo[b]=a,mc.n[b]=xn.n[a];}xn=mc D vq.wg E k2 Q;Yz(k2,N,N Vq a++){k2[vq.kc[a]]=a;vq.k3[a]=Ug-vq.k3[a];}X0(k2,N,vq.kc Vq a++){vq.wf[a][N/64]&=~(Jg(N%64))C b=0;b<a;b++Kc&x=vq.wf[a][b/64]J6&y=vq.wf[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jg(b%64),y^=Jg(a%64);}}}ej(s);ej(jc);w.xv(s)Xk)Jl[Va=Jl[k]+w.qO[k];Z7<fl.n;Up reverse(fl.p[i],fl.p[i]+N)Z dd Q,df Q;W5{S a=Qd,b=Wj C v:kn[u])a=V a,X7+1)C U7)b=I b,X7-1);dd[u]=a;df[u]=b;}Xz y7=.47,dis=.65,zb=.72;W5 Wv)if(qo[X4>-100. E i=Wp,j=X7;O wi=Xb a,Jh,S d E q5=k-(d<k)H pg=Y((Yi[k]W1[d])*x6[a]-(Yn[k]W6[d])*qR[a])*qw;S j9=V 0,V dd[a]-q5,q5-df[a]))Wb zb*Xw pg,-.4*z9,2.*z9)+dis*z9*Jk.24*j9);}H hj=I wi(u,j,i),wi(v,i+1,j));qo[X4=sv(Qe*X3-Hg*rv(Qe-.075*bo[X4-y7*(hj+z9*.55*abs(i-j)/N);}jv(H5);s.We;jc.We;jj(s);kz(s);}Q8 vx=32,wj=5;Yx Y wz=.29,tq=1.3;Wm h7(Ul Uf=Xf(N)X xe&&Xf(3)Ju)u=Qt Z Hb(Xf(3)Ju&&nr[u]){v=u;u=Wa,5))]Qs b=Wp+1,c=X7 X b+2>c)Wn l=I b,1+Xf(wj)),q=I N-c,1+Xf(wj)J4 Xf(2))l=zf[u]X Xf(2))q=za[v]Z a=b-l,d=c+q;if(a<0||d>N)Wn fi=V{b+1,Qd-4,Wd-5}),fj=I{c-1,Wj+6,U6+5}J4 fj<fi)M ll qE=Wq,qC=Yi[d]W1[c],qK=Wr,qJ=Yn[d]W6[c]Z Vc[d-1],i=a?R[a-Kg,j=d==N?N:R[d],f=R[b],t=Hk-1];T jd=qd[i][f]+qd[t][j]+Kb;T sub=Vk[i]+Vk[u]+Vk[t]+Vk[y]H uj=tq/z4;Y qm=0;tj::f5 ps;L h=fi;h<=fj;h Jv k=R[h-1],z=R[h];T qS=jd+qd[k][x]+qd[y][z],B0=sub+Vk[k];qt m;Vi=
a;V5=b;m.j=c;X9=d-1;m.p6=S(qS&Yu-S(B0&Yu;Qz=S(qS Xl-S(B0 Xl;V4=(Yi[h]W1[b])*qK-(Yn[h]W6[b])*qE+(Yn[c]W6[h])*qC-(Yi[c]W1[h])*qJ;Y vb=k6[Uz&4095]*uj;Y rq=m.p6*X3*Ue-Qz*2.e-6-V4*qf*qw+vb;if(rq+qa*Jz<=qm)B qt p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;O no=[]Uu{M}Z xm=Hq,p,w.zg(p),no)X xm==w.qv Wi zr=Hq,p2,w.zg(p2),no)X zr==w.qv U4 q3=Wk+vb-qa*(xm+zr)X q3<=qm||!qk(s,p)||!qk(s,p2))B qm=q3;ps={m,h,xm+zr,q3,q3}D!ps.h6)M tj::db(s,w,ps)X!Hl)U0 Ye}Zw Drift{Xg h8[32]Q;S at=Wu ts=-1;Y pw(Yc,S n,Y f7,S ju,Y vf,Y jg E vy=0,x0=at++%n;Y8 Uf=Vj],v=Xr(i+1);vy+=h8[x0][u]!=v;h8[x0][u]=v D at<=n)U 1.;Y vz=(vy+.05*N)/(ju+.05*N)H bt=(N*(1.-exp(-vf*8192*n*.46/N))+.05*N)/(f7+.05*N)H rel=Xw vz/bt,.35,2.5)X ts<0)ts=rel;ts+=.17*(rel-ts)Wb pow(ts,jg);}}tt;Zw Purse{Y c Q,p Q,ek Q,bb Q;Zx xz(){X0(v7,N,ek);X0(vn,N,bb);X0(v7,N,c);X0(vn,N,p)Wg tu(){X0(ek,N,v7);X0(bb,N,vn)Wg cq(Yc Wt xr=.05;Y uk=.92;Y kg=.1;L i=1;i<N;i++Uf=K0,v=Vj];T q=Kb H ct=(q&Yu*Uc-(q Vg;Y c9=ct-c[u]-p[v]H d=xr*Xw c9,-z9,z9)H r=.5;c[u]+=r*d+kg*xr*(ek[u]-c[u]);p[v]+=(1.-r)*d+kg*xr*(bb[v]-p[v])Ji y=0;Y8){v7[i]=ek[i]+uk*(c[i]-ek Qg+y*.5;vn[i]=bb[i]+uk*(p[i]-bb Qg+y*.5;}}}vg;Zw sa{Y vh=-0.9926;Z5 cu(Ya,Y rq,Y z8,Y q2,Xy yl,Z5 sb,P qb&w,Y qa J rq+z8<yl-1.78*z9)M O x5=Hc q=qd[x][y]Ku/z9;};Yf=Uh;Y d0=x5(a-1,b),d1=x5(b-1,c),d2=x5(c-1,a)H h=V{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})H q=(rq+z8)/z9;Y xa=(0.37025)*(1.)+(0.1487)*(q2)+(1.2146)*(1./(z4*z9))+(0.09235)*(Jk z8/z9))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xw V4*qf*qw/z9,-1.,1.))+(-0.46725)*Q6(q2>=jp))J6 wv=Hc q=Vk[x]Ku/z9;}H p0=wv(a-1,a),p1=wv(b-1,b),p2=wv(c-1,c);xa+=(1.4348)*(V{p0,p1,p2}));xa-=(0.273175)+.9926;Z5 tv=xa>=vh;vh=Xw vh+.0022*(tv-(.72*(.45+q2))*sb),-6.,2.)Wb tv;}}f8;Zw rt{Q8 je=8;S at Q,ym=0,n=0,va Q;qc wu;qb f9;Zx jr(S u J u>=0&&at[u]!=ym)at[u]=ym,va Ky=u Wg cv(V6&r){++ym;n=0;jr(xe&&!(je&Jw?Qt:Xf(N))Z ur=I N,je&1?8:je&2?55:20)X je&4 E l=Xw Yo[va[0]]-Xf(ur),0,N-ur)C j=l;j<l+ur;j++)jr(R[j])Wb;}Qf;n<ur&&t<n;t++Uf=va[t],a=Wp,v=Xr(a+1)X je&8){jr(v);jr(Xr(a-1));}Qi<3;j++J Kz E y=v6[24*u+Xf(I 6,Kz))]Xu;jr(Xr(Yo[y]-1))D v>=0&&nr[v])jr(Wa,6))])D Xs E y=X6[Xf(Xs)]X y>=0)jr(Xr(Yo[y]-1));}}}Z5 kj(V6&r,Qy Uf=va[Xf(n)],i=Wp+1,j;if(i<N&&nr[Vj]]&&Xf(2)E v=Vj];j=i;i=Yo[Wa,7))]]+1 Wc{S Hb(Xs&&Xf(6)Ju)v=X6[Xf(Xs)U9 j=X7 D i==j||i==j+1)M Z5 q9=Xf(2)Z j6=Xf(2)?1:Xf(2)?1+Xf(5):q9?za[R[j]]:zf[K0]X i<j){Vi=q9?i:V 0,i-j6);V5=q9?j:i;X9=(q9?I j+j6,N):j)-1 Wc{Vi=j;V5=q9?I i-1,j+j6):V j+1,i-j6);X9=i-1 D V5==Vi||V5>X9)M xl(Vb;Ye}S fu(Ul,Y z6){cv(s,r)Z tw=je&16?256:je&64?4096:1024;S wk=0,py=0;wu=s;f9=w;O jh=[&](){U s.qD()-qa*Hl-(qf-1.)*Wh*qw;}H Q3=jh()H k2=zj;Z8<tw;++k J!(k&255)&&Xe>z6)Y2 Y t=(je&128?.95:je&256?2.85:1.78)/z4;t*=V.12,1.-Y(k)/tw);qt m X!kj(s,r,m)Wi zg=Jz H xp=Wk H jz=xp+k6[Uz&4095]*t X!(je&512))jz+=z5.jd(Vb X jz+zg*qa<=-(je&1024?.6:.28)*z9||!qk(Vb Wi d=Hq,m,zg,[]Uu{M}J4 d==w.qv)B if(jz>d*qa J vp.m3(s,m,jz-qa*d))B un(s,w,m,d)Wc{zj=t*k8;q4=k7 X!zw(s,w,m,jz,Ur,q4))B}++wk;Hs X!Hl)qp(s)H q=jh(J4 q>Q3){wu=s;f9=w;py=wk;Q3=q;}Y9!(je&2048)||!wk){s=wu;w=f9 Wc py=wk;zj=k2;if(py){Hs;}U!!py;}}j2;Xd tx=.5;Xh cx(Z4,RNG&zk,Y z6,Y wy=Un,Y mu0=Hf J wy>.5&&N>=50)jl(Un/V Un,js+s.G));T0_=__builtin_ia32_rdtsc();vg.xz();z5.xv()H vi=.12;Xz em=0.11,ty=1,tz=0.982,CH=0.059,se=.058;Yl yh=1,ke=4,uh=6;Xz cy=1.82,w0=.35,sg=0.747;gs=2;gt=.6;Y qq=1./v4;x8=29000/(qq*100+Hg
);U8){xc[i]Yv Z0++j)jh[Vn=S(x8*(qq*sv(K1-Hg*rv(K1));}x8*=qw;Xz en=0.874,mt=1.4,rho=.27,cz=.05;Y ts=-1;S uv Q;Y8)uv[Vj]]=Xr(i+1)Z t1=8;Yl eo=256;bu=1.18;vu=1;gw=7;bv=5;if(N>=50)for(Y&d:y4 Wt u=(Vm(1048576)+.5)/1048576.;d=-log(-log(u));}y5=.82;mz=.34;m0=.7;z9=W3;k7=12;k8=1.63;bx=30;m2=5;jp=.039;Xz c2=0.76,ep=1,ba=1.5;Yl md=8;y6=.30;k9=3;Xz er=2.52;nu=m2;if(nu&&N>=50)zp()H qs=0;Xz si=er*1.875,dh=.018;Yl et=7;um=4;ph=6;mr=4;ms=hl;Z7<4096;Up k6[i]=-log((i+.5)/4096.);gh=13;v8=4;mo=2;hl=6;mp=6;gi=1.5;yw=.06;gk=.05 Jx t2=N>=20,qz=wy>0.5;if(qz){Xs=qg.qj=0;Yz(za,N,1);Yz(zf,N,1)Ji z3=0.001+38.0*I 0.01,X3)H T0=t2?z3*(qz?0.38:0.135):wy*u6(s,zk,1)H sj=t2?z3*0.055:T0*1e-4;Y z4=Un/T0,sm=Hf;long zo=Wu q8=Xe X wy>.5)q8-=tx/(1-tx)*(z6-q8)H c3=Un/V 1e-9,z6-q8);U0 long zn=0,q6=0;qb xt;qc eu;Y t3=Yk;S ew=0 Zg P O&jb:xu)ew+=S(jb Y7);P T qe=N<50?0u:(4*ew<N?6:13);Yl fq=15-yh;if(qe)mm(qe),uq(s);R.reserve(N+16);Z5 j3=Qa&&Wh<=qP;if(j3){Yz(xt.zi,N,4);xt.xv(s);xt.zt=true;W5 if(Qd||Wj!=Ug)xt.zt=Zo}Y pz=Un;S zq=0;Xz ex=(Qa)?jx(s):Hf;Y qa=Hf,qf=Un;O j4=[&](){j3=Zo if(!Wo)U;O p=v3(R)X zx(p)&&jt(p)<=qP)s.xv(p);Yr s=jc;Wo=0;U0}Z p3=0,sn=0,ey=Wu v0=.625;Y wl=.385;constexpr Y so=.92,t4=1.1,t5=.28;constexpr S bc=15;RNG yo(zk.s^0xd6b88aa9476ULL);A tj bd;RNG t6(zk.s^0xabb195c18ULL)Zg;;q6++J(q6&255)Ju Wt t=Xe;nv=1+k9+S(q6>>10)X t>z6)Y2 Y q2=(t-q8)*c3;qs=q2;k7=q2<.44?12:12;t1=q2<.42?10:11;mo=3+(q2<.45?-1:1)*1;if(j3&&q2>=wl&&q2<.956&&!(q6&16383)){wl+=.25;vi=q2;vg.tu();cp(s,xt,qe);zv.x0();vg.xz();t3=-1e20;O t7=[](O jb E kc Q;Yz(kc,N,-1);Y8)if(jb[i]>=0)kc[jb[i]]=i;X0(kc,N,jb);};t7(uv);Z8<I bc,tt.at)Vs t7(tt.h8[k])D j3&&q2>=vi){vi=q2+.052;if(q2>=.12&&q2<.959)z5.jo(s,q2);Yr z5.zh=0.;uq(s)D j3&&j2.je&&q2>(j2.je&4096?.58:.12)&&q2<.958&&!(q6&(j2.je&8192?4095:j2.je&16384?32767:16383))){zn+=j2.fu(s,xt,yo,z4,Ur,z6)D j3&&q2>=wz&&!(q6&(vx-1)))Qi<V 1,256/vx);j++)zn+=h7(s,xt,zk,z4,Ur)X j3&&bd.yh&&q2>=bd.q8&&q2<.982&&!(q6&(bd.eg-1))&&bd.ei(s,xt,t6,z4,Ur))++zn;if(Qa&&q2>=.08+xn.pn*.15)xn.jo(s)X Qa&&!(q6&16383))vq.pw(s,q2)X Qa J!fl.n&&q2>=fl.qr){vg.tu();jl(X3);jv(H5);vg.xz();}fl.nd(s,q2)D Qa&&q2>=v0&&q2<.975&&!Jo){v0+=.085;qc b=jc;Y f=kb;fl.us(b,z6,V 0,fl.n-960)J4 kb>f+1e-12&&kb-s.qD()+qa*Wo>(qf-1)*(jc.zb-Wh)*qw){s=jc;s.We X j3){Wo=0;xt.xv(s);}}Y9 N>=20&&(q6&16383)Ju J!q6||(q6&Xp==0)jj(s);kz(s)D qe J q2>=.03 J!(q6&4095))vg.cq(s)D K2)j8(s,zk)X qz&&(q6&4095)Ju Wt f=s.qD()-qa*Wo;if(f>t3){eu=s;t3=f D(q6&(zv.xx?32767:Xp)Ju J zv.xx&&Xs==16 J!(p3%8))qg.qj=12+ey++%4;X1!(p3%2))qg.qj=6+sn++%6;Yr qg.qj=p3/2%6;}p3++;qg.nd(eu,t3);zv.x0();t3=Yk;}Y9(q6&511)Ju Uf=U5 q6>>8)%N);mi(s,u);mi(s,(u+1)%N);ul(s,u);ul(s,(u+1)%N);ml(u,qe);ml((u+1)%N,qe)D qz)qf=Un+w0*ex*V Hf,Un-q2/sg);X1 mu0>Hf)qf=Un+mu0*V Hf,Un-1.2*q2)D j3 Wt u=q2/tz;if(u>=Un)j4();Yr{if(q6&&!Wo)++zq;if(q6&&K2){pz=Xw pz*exp(.10*(CH*.18-zq/32.0)),.04,4.0);zq=0 X!xt.zt&&(q6 Xu)Ju)xt.nm(s);}qa=z3*.075*.25*pz*pow(2.0/.075,u*u);}Y9 t2&&q6&&K2 Wt sp=(zn-zo)/8192.0;Y ez=qe&&qz?se:0.01;Y vf=cy*(qe?1.2:Un)*(qz?0.019:0.003)*pow(ez,q2*(1+em*(1-q2))*ty)Z p4=0;Y8 E&h=uv[Vj]],v=Xr(i+1);p4+=h!=v;h=v Ji f7=N*(1-exp(-mt*vf*8192/N))H vz=p4/(f7+.02)X Qa){vz*=vq.ut;if(q2>=t5)vz*=t4*tt.pw(s,bc,f7,p4,vf,so)D ts<0)ts=vz;ts+=(vz-ts)*rho;Y xr=Xw-cz*log(.025+en*ts+(1-en)*sp/(vf+1e-6)),-.06,.06);sm=Xw sm+xr,-1.8,Un);zo=zn;}z4=Un/(T0*pow(sj/T0,q2)*exp(sm));}zj=k8/z4;qt m;Y zm=-1;if(qe&&q6%eo==0 J!my(Qj,z4,qf,j3?qa:0
,zm))B}X1 qe&&(zk.s>>60)<(T)yh J!((zk.s&7)?gu(Qj,ke,uh):he(Qj,ke,uh)))B}X1 qe&&U5 zk.s>>60))<yh+fq J Uu(zk.s>>48&15)<t1 J!fan(Qj,z4,Ur*I 10,Wo),zm))B}X1!gq(Qj))B}X1!kj(Qj,qe)U4 d=Wk X j3){d+=z5.jd(Vb Z k2=xt.zg(m)H z8=Je;O t8=[&]Q6 yl J V7||qs<dh)U;Y uw=z8*(er+qs*qs*si)X qs>=jp+.01&&d+uw<=yl&&U5 zk.s>>34)&15)<md J d+uw+ba*z9<=yl&&d+z8+1.78*z9<=yl)U;O x5=[&]Yw J a<0||b>=N)U 0.;S Vc[b];Zj e=qd[x][y]Wb Jr(e&Yu*Uc+(e Vg;}H rn=V{x5(Vi-1,V5),x5(X9,Vi),x5(V5-1,Uh)});uw=ep*uw+c2*rn D f8.cu(s,m,d,z8,qs,z4,qf,yl,d+uw>yl,xt,qa)&&qk(Vb){q4=qs>=jp?k7:0;Z5 ok_=zw(s,xt,m,d+z8,Ur,q4);TK(4)if(ok_){Hs;++zn X!Wo)U0}}}X d+z8+qa*k2<=0){t8(0);B}O xy=Xb x){U d+z8<=qa*x;}Z q3=xt.xp(s,m,k2,xy)X q3==qb::qv||xy(q3)J!V7&&qs>=dh E z0=R[Vi],z1=R[V5]Z pay=xt.zt?0:xt.qo[Vi]*xt.qu(z0,Vi+Uh-V5)+xt.qo[V5]*xt.qu(z1,Vi);t8(qa*(pay-k2));}B}if(vp.m3(s,m,d+z8-qa*q3))B if(!(V7==2?ui(Vb:V7?xw(Vb:qk(Vb)J!V7&&S(zk.s>>50&15)<et&&hn(s,m,xt,z8,Ur,zk)){zn++X!Wo)U0}B Y9!V7){Z5 e0=Zo if(qs>=jp&&qs<=.953&&d<qa*q3){q4=k7;e0=zw(s,xt,m,qa*q3,Ur,q4)D!e0)un(s,xt,m,q3)Wc{ka(Vb;xt.jo(s,m,q3);}Hs Wc{if(d<0&&d+(Je)<=0)B if(!pe(Vb)B ka(Vb;}zn++X!Wo&&(d>0||j3||qf!=Un)&&Wh<=qP)U0}vg.tu();j4();U0 xe=0;}A Vf ux Q7;Xi j5=0;Q5 dj Yw J a<0||b<0||a>=N||b>=N||!j5)U Hf;U I Un,Y(ux[a][b])/j5);}LX Xh t9(Z4,Y){U0}Xh fm(qc&xf,Wf&vr){qc xg;xg.xv(vr);Z5 fa=xf.zb>qP?xg.zb<xf.zb:xg.zb<=qP&&xg.qD()>xf.qD()+1e-12;if(fa&&zx(vr)){xf=std::move(xg);qp(xf);}}HX AI VF sq(Uv s){VF a[4];Z7<4;Up a[i]=Yh(s[2*i],s[Jb{0,8,1,9,4,12,5,13})+Yh(s[2*i],s[Jb{2,10,3,11,6,14,7,15});Z7<2;Up a[i]=Yh(a[2*i],a[Jb{0,1,8,9,4,5,12,13})+Yh(a[2*i],a[Jb{2,3,10,11,6,7,14,15})Wb Yh(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yh(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx bg(F*o,Y6*t,Yl*ix,S n){Z7<n;i+=8)*Yj(o+i)=(VF)qx(t,*(W8*)(ix+i));}AI VF su(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yt(t+200.5f,VI)-200;VF r=(t-Yt(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sw(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Yt((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI F hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI F hm(VF s){F x=s[0]C i=1;i<8;Up x=V x,s[i])Wb x;}Zw xq{F e1=50;Q8 qH=511;Qb W Xj Xj,qG Xj Xj,vj Xj,es Xj,el Xj,fn Xj,qQ[512*J8;F*al,*be,*g,*z7,*tm;Uw dk;S KS=0,K=0;Ym)S ra Xj,ca Xj H fb Q,e2 Q,xs=10,kd=1,zu Q,ru Q,qN[Hi,qJ[Hi,mu=1,c4=0,t0=Jj e3=0,qj Q,k0=-1;Yp>in[Hi,vm[Hi;Zw sx{S a,b;Uw f,h;};Zl<sx>pr;Uw e4,e5;S fc[Hi;Zx fd(Yl*p){qN[0]=0 Xk)qN[Va=qN[k]+qR[Us];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Va+x6[Us]Wg bh(Y b){xs=b;Ut(W,0,Vu W);Y6 c=xs*.01,d=-Hg*xs/kd;Y8){Qb x Xj C j=0;j<512;j++)x[j]=-80;J9 x[j]=c*K7)-b;L Z0 j+=8)*Yj(W[i]+j)=su(*Yj(x+j))C j=N;j<512;j++)W[Vn=0;W[i][i]=0;}Z7<512;Up Qi<512;j++)qG[j][i]=W[Vn;nh=0 Wg bi(Y qn Wt u=100*qn;J9 fb[j]*=kd/u;kd=u Wg q8(Y qn){kd=100*qn;Z8<=N Vs in[k]Ui,vm[k]Ui U2 in[Qh].Z3 j),vm[Jn+1].Z3 j);Yp>fr;K=0 Xk){Vw)fr.Z3 Zt)C Uj J fr.Xq)Zt=K++;Yr Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(KS)*(N+1);dk.Xv 5*z+16,0);F*p=dk.Vh;p+=(-Qw)p/4)&7;al=p;be=al+z;g=be+z;z7=g+z;tm=z7+z;fc[0]Yv Zp fc[j+1]=fc[j]+(Jn-Qh+8)/8*8;e4.Xv fc[N]+8,0);e5=e4;pr.clear(Vq a++)L b:xu[a])if(hi[a]>=lo[b])pr.Z3{a,b,Uw((hi[a]-lo[a]+8)/8*8,1),Uw((hi[b]-lo[b]+8)/8*8,1)});Yz(fb,N,0.);Yz(zu,N,1.);k0=-1;}F at(Jh,S j)Q9 al[k*KS+Ub*be[k
*KS+Ub Wg e6(){Xz u=mu*qw/kd;Xd pt[508],pq[508];pt[0]=pq[0]=0 Xk)pt[Va=pt[k]+qN[k],pq[Va=pq[k]+qJ[Va;fill(e5.Zz,e5.W9,0.f)J6 jd=Xb j,P Uw&v){F*x=&e5[fc[j]]V1 Zr<v Y7;i Jy a;Zy&a,&v[i],Jw;a=sw(a);VF b;Zy&b,x+i,Jw;b+=a;Zy x+i,&b,Jw;}}Zg O&e:pr)jd(e.a,e.f),jd(e.b,e.h)U2{S l=Qh,h=Jn+1;ru[j]=u*(Ja*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);e2[j]=fb[j];Y6*x=&e5[fc[j]];F*y=tm+Zt;Yd=l;k<h Vs y[k*KS]=x[k-l];}Qb a0 Xj,a1 Xj,a2 Xj;Yz(a0,512,-1e30f);Yz(a1,512,0.f);Yz(a2,512,0.f);c4=0 Xk){Vw)a0[Ub=-1e30f,a1[Ub=a2[Zt]Yv Uj)if(Kh>1e-3)a0[Ub=xs*(ru[j]+fb[j]),a1[Ub=xs*u*Ja,a2[Ub=xs*u*qR[j]X k<=k0)B Y6 t=qN[k],q=qJ[Va;VF x=VF{}-1e30f,*b=Yj(z7+Ux*m=Yj(tm+k*KS)Jc w=(Yj a0)[i]-(Yj a1)[i]*t-(Yj a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}F c=hm(x);c4+=c Jc y=b[i]-c;b[i]=su(y<-e1?VF{}-e1:y);}}}Zx jb(S r){bg(qQ+r*KS,qG[ra[r]],ca,K)Wg rx(S c){Qb t Xj;bg(t,W[ca[c]],ra,K)C Vp++)qQ[r*KS+c]=t[r]Ji c5(Xz*l,Y*gr){++e3;Y z=c4;Yl n=K/8,s0=V k0,0)C Z0 j Jy x;Jp x[i]=j+i<N?F(xs*(l[j+i]-e2[j+i])):0.f;*Yj(el+j)=su(x);}Ut(es,0,Vu es);Yz(ra,512,qH);Yz(ca,512,qH)U2 if(Qh<=s0&&Jn>=s0)es[Ub=el[j],Kd=Ke=j;L Vp++)jb(r);Yd=s0;k<N Vs{VF*Hu*G=Yj(g+Ux*b=Yj(z7+Ux*e=Yj es,s{}X k>s0||k0<0 J k>s0)V2:in[k])es[Ub=el[j];Xo)G[i]=b[i]*e[i]D k==s0){Xo)s+=Ho=k0<0?G[i]:(Yj vj)[i]Wc{Vw)Hy+Zt*KS,0,K*4)C Uj)Kd=j,jb(Zt);Uv qK=Yj(al+(k-1)*KS)C Vp Jy v[8]={};Y6*m=qQ+r*KS;Xo,m Jy p=qK[i];v[0]+=*Yj m*p;v[1]+=Vz+W2[2]+=Vz+2*W2[3]+=Vz+3*W2[4]+=Vz+4*W2[5]+=Vz+5*W2[6]+=Vz+6*W2[7]+=Vz+7*KS)*p;}s+=qS[r/8]=sq(v)*G[r/8];}Vw)K8)C Uj)Ke=j,rx(Zt);}F t=hs(s);z+=log(t);t=1/t;Xo)Ho*=t;}L c=0;c<K;c++)be[(Ug)*KS+c]=ra[c]!=qH;Yd=Ug;k>s0;k--){V2:in[k])K8)C j:vm[k])Ke=j,rx(Zt);Qb buf Xj;VF*qS=Yj(be+(k-1)*KS),*x=Yj(be+Ux*G=Yj(g+Ux*y=Yj buf,s{};Xo)y[i]=x[i]*G[i],Ho=VF{}C Vp Jy b=y[r/8]X hs(b)Ju)B VF c[8]C q=0;q<8;q++)c[q]=VF{}+b[q];Y6*m=qQ+r*KS;Xo,m+=8)Ho+=*Yj m*c[0]+Vz+Ki[1]+Vz+2*Ki[2]+Vz+3*Ki[3]+Vz+4*Ki[4]+Vz+5*Ki[5]+Vz+6*Ki[6]+Vz+7*Ki[7];}Xo)s+=Ho;F t=1/hs(s);Xo)Ho*=t;V2:in[k])Hy+Zt*KS,0,K*4)C j:vm[k])Kd=j,jb(Zt);}Ut(fn,0,Vu fn)U2 gr[j]=Kh>1e-3?-Kh:0,z-=xs*(Kh>1e-3?Kh*l[j]:0);Yd=s0;k<=N;k++J k>s0)Vw)gr[j]+=fn[Ub,fn[Ub=0;if(k==N)Y2 VF*Hu*b=Yj(be+Ux*v=Yj fn,s{};Xo)s+=Ho*b[i];F t=1/hs(s);Xo)b[i]*=t;if(k>k0)Xo)v[i]+=Ho*b[i];}U z/xs;}Q8 qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]Z nh=Wu us(S fe,Y sz Wt gr Q,d Q,l2 Q,g2 Q,f=c5(fb,gr),c9=0;O e7=[&](Xz*a,Xz*b Wt s Yv Zp s+=a[j]*b[j]Wb s;}C it=0;;it++){c9 Yv Zp c9+=fabs(gr[j]J4 c9<sz||it>=fe)Y2 Y aa[qL]Z m=I nh,qL);X0(gr,N,d)C t=1;t<=m;t Jv h=(nh-t)%qL;aa[h]=e7(sH[h],d)*rH[h]U2 d[j]-=aa[h]*yH[h][j]Ji c=.5/xs;if(m E h=(nh-1)%qL;c=1/(rH[h]*e7(yH[h],yH[h]));}J9 d[j]*=c;L t=m;t;t--E h=(nh-t)%qL;Y b=e7(yH[h],d)*rH[h]U2 d[j]+=(aa[h]-b)*sH[h][j]Ji gd=e7(gr,d),mx Yv Zp mx=V mx,fabs(d[j])J4 gd<=0 J!nh)Y2 nh=0;B}Y st=Jk 10/xs/mx),f2=Jj tr=0 Zg;tr<8;tr++,st*=.35){J9 l2[j]=fb[j]-st*d[j];f2=c5(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Y2 Y9 tr==8 J!nh)Y2 nh=0;B}S h=nh%qL;J9 sH[h][j]=l2[j]-fb[j],yH[h][j]=g2[j]-gr[j]H sy=e7(sH[h],yH[h]J4 sy>1e-12)rH[h]=1/sy,nh++;X0(l2,N,fb);X0(g2,N,gr);f=f2;}c5(fb,gr)Wb c9 Wg ff(F kg){J7 c[J8,d[J8 U2{F*x=&e4[fc[j]];Y6*a=al+Zt,*b=be+Zt;Yd=Qh;k<=Jn Vs x[k-Qh]=k>k0?a[k*KS]*b[k*KS]:0;}Hm&e:pr){Yl a=e.a,b=e.b;if(zu[b]<=1e-3)B Yl la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Y6 da=1-zu[a]X zu[a]<=1e-3){fill(e.h.Zz,e.h.W9,1.f);B}F t=0,u=0,q=da,v=da;Y6*ma=&e4[fc[a]],*mb=&e4[fc[b]];Z8<=hb-lb Vs t+=c[k]=mb[k]/e.h[k];Z8<=ha-la Vs q+=d[k]=ma[k]/e.f[k];Y6 ti=t>1e-9f?1/t:0,qi=
q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--J k<=ha){F&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kg D k>=lb&&k<=hb)u+=c[k-lb];}Yd=I la,lb);k<=hb;k++J k>=lb){F&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kg D k>=la&&k<=ha)v+=d[k-la];}}}Zx yp(Y kg){Xd o Q,p Q;Qb a1 Xj={},a2 Xj={}Xk){Vw)a1[Ub=a2[Zt]Yv Uj)a1[Ub=Ja,a2[Ub=qR[j];o[k]=Us=0;if(k<=k0)B VF x{},y{},*Hu*qP=Yj(be+k*KS)Jc w=Ho*qP[i];x+=w*(Yj a1)[i];y+=w*(Yj a2)[i];}Us=hs(x);o[k]=hs(y)Ji t=k0<0?0:t0;Yd=k0+1;k<=N Vs{qN[k]+=(t-qN[k])*kg;if(k<N)t+=o[k];}t=0;Yd=Ug;k>k0;k--){t+=Us;qJ[k]+=(t-qJ[k])*kg;}}Y dm(S qC,S fe,Y sz,F kg Wt e Yv r=0;r<=qC;r++){e6();e=us(fe,sz)X r<qC)ff(kg),yp(.8);}U e;}Hj Beam{Kj>Zw St{Zm b[WN];F v,ga,qf;S zo;};Yx F NO=-1e30f;Qb nt Xj,Oc Xj,BT[64][256],LS[513*J8 Z LK=0;T Ws P8[256][8];Y6*LP[513];Uw dn;F mb[513];Zl<Zl<T>>uv;Uw cs,z7;Zl<T>ci,f9,hk;Uw sk,p5;Zl<array<F,1>>dum;Y occ=.8;F eps=1e-4,wbe=1,e8=1;ll bj=0,e9=0,dups=0,rb=0,ry=Wu qm=-1,dq=0;Yp>ds,x9;Y vk=-1;Y jw=0,rs=0,rw=1e-9;S xo=80,RR=1,RS=5;Y RQ=0;Zl<Ws>bn;Y RT=3,j3=.3,kg=.6;Uw rc,rz;Qb L1 Xj Xj,L2 Xj Xj;Zx xv(){ftz()C m=0;m<256;m Jv n=0;Jp if(m>>i&1)P8[m]Ky=i Zg;n<8;)P8[m]Ky=0;}}Zx v1(P xq&G,S z2){Yl KS=G.KS;rc.Xc(Zn(KS)*(N+2)+8);rz.Xc(rc Y7);J7 y[J8,z[J8 U2{S l=V Qh,z2-1),h=Jn+1;if(l>=h)B F s=Jj n=0;Yd=h;k>l;k--J k<h)s+=G.at(k,j);F q=I 1.f,V 0.f,s));y[n]=V q,eps);z Ky=V 1-q,eps);}Z7<n;i Jy a;Zy&a,y+Hd);Zy y+i,&a,Jw;Zy&a,z+Hd);Zy z+i,&a,Jw;}Xo)rc[(h-i)*KS+G.Ub=y[i],rz[(h-i)*KS+G.Ub=z[i];}}Kj>OX Zx fu(xq&G,S W){Yl K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Kv.mu;uv.Xv N,{}J4 W>9999){Hm*v:{&cs,&sk,&p5}Kk(10*W)Zg O*v:{&ci,&hk}Kk(10*W);}v1(G,0);{Y6 c=G.xs*.01,d=-Hg*G.xs/G.kd;Y8)J9 L2[j][i]=L1[Vn=c*K7)-F(G.xs);}Q4<Qc>>ja,nx;if(W>9999)Hm*v:{&ja,&nx}Kk(5*W);ja.Xv 1,Qc>{});F qf Yv Zp qf+=Ja;ja[0].qf=qf;ja[0].zo=K;Ym)S ag[J8,ca[J8;Yz(ag,520,Kf);Yz(ca,520,Kf)H x5=.2,q0=30;F rd=0;Z7<512;Up L1[Kf][i]=L2[Kf][i]=0;Yz(LS+K*LK,K,0.f)H t0=jw>0?Xe:0,dw=0;ll dx=bj;bn.Xv N+1,0)X xo)Yd=0,l=N;k+2<N Vs if(RQ>0?(Ug-k<=RQ*l&&l-(Ug-k)>=5)||l-(Ug-k)>=xo:(k+1)%xo==0)bn[k]=1,l=Ug-k;A Zm pm Xj[WN];Zm qL[WN];Z5 pc Xj;Zw MQ{F sc;T id;};Zl<MQ>mq Xk){V2:G.vm[k])if(ag[G.Ub==j)ag[G.Hz r=G.Zt;ag[r]=j;Qb t Xj;bg(t,L2[j],ca,K)C c=0;c<K;c++)LS[c*LK+r]=t[c];}L Xm)qL[w]Yv j:G.vm[Va)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Y6 Ts=G.qN[Va;P Zn n=ja Y7;F fg=0;{S c=0 Qk<n;q+=1+n/64)fg+=ja[q].qf,c++;fg/=c D jw>0&&k>40&&!(k&7)&&bj>dx Wt now=Xe,ww=(now-t0-dw)/(bj-dx),xm=jw-now;L i=k;i<N;Up if(bn[i])xm-=rs/rw*(N-i-1);W=I 45000.,V 3000.,xm/(N-k)/V ww,1e-9)));}F re=0,bk=0,dl Xj;Y6*be=G.be+k*G.KS,*Kw C Vp Jv j=ag[r];pc[r]=Zo if(j==Kf){nt[r]=NO;Oc[r]=dl[r]=0;B}F w=ly[r]-e8*F(G.xs*(G.fb[j]+G.ru[j]));dl[r]=ln[r]-w;re+=w;Oc[r]=cc*qR[j];bk=V bk,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Ja*Ts-F(qR[j])*Ja+qR[j]*fg)C Xm)pm[r][w]Yv p:kn[j])if(hi[p]>=k J lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=true;Yr nt[r]=NO;}}L g=0;g<n32;g++){F*t=BT[g];t[0]Yv m=1;m<256;m Jv l=Uo(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z7.Xc(n);Yz(mb,K+1,NO);mq Ui;e9+=n Qk<n;q++){Ko[q];P T Ws*y=(P T Ws*)s.b;F Kq,d Yv g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];F x=s.v+re+((a+b)+(c+d))-cc*(s.ga-Ts)*s.qf,dp=fg-s.qf;Zm m Yv Xm)m|=qL[Js __builtin_expect(m!=0,0)E nf=0,r Yv Xm){Zm z=qL[Js z)nf+=__builtin_popcountll(z),r=w*64+Vx(z);}z7[q]=NO;if(nf==1)mq.Z3{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],T(q<<9
|r)});B}z7[q]=x;x+=V 0.f,dp*bk)X x>mb[s.zo])mb[s.zo]=x;}F Q3=NO,mk[513]C c=0;c<=K;c++J mb[c]<=NO)B VF x=VF{}+NO;He*nz=(Uv)nt;H0+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q3=V Q3,mb[c]+mk[c]);}Hm&x:mq)Q3=V Q3,x.sc);Xz zu=W/(1-x5);Zn xr=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,W/16)));F bc=-1e20f;if(Q3<=-1e25f){qm=-1;U;}O fh=[&]Qw q,F th,F*os,T*oi)AL{Ko[q];Y6 bs=z7[q],dp=fg-s.qf,tp=bs+V 0.f,dp*bk);Y6*p=LP[s.zo]Z o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uv)p+dp*((Uv)p)[1];VI sl=((W8*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(P VX*)s.b;wd=Yh(bb,ix)Wc Jp wd[i]=((Yl*)s.b)[ix[i]]Z m=wc((VI)(sc>th))&~wc(wd<<(31-(sl&31)));VB pb;Zy&pb,P8[m],8);VI pv=Yt(pb,VI);VF a=Yh(sc,pv);VI b=Yh(sl|S(q<<9),pv);Zy os+o,&a,Jw;Zy oi+o,&b,Jw;o+=__builtin_popcount(m);}U o;}C att=0;;att++,q0*=2){Y6 wm=n*20<zu||att>4?-1e20f:Q3-q0;dn.Xc(Zn(K+1)*(K+16)*3+64);F*lp=dn.Vh;lp+=(-Qw)lp/4)&7;L c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Y6 w7=wm-mb[c];Zw E2{F k;S r;}e[J8 Z m=0;He*nz=(Uv)nt;if(mk[c]>w7)H0+nz[i]C z=wc((VI)(y>V w7,-1e25f)));z;z&=z-1 E r=Uo(z);e[m++]={y[r],i*8+r};}Y9 m>24)sort(e,e+m,[](P E2&a,P E2&b){U a.k>b.k;});Yr L a=1;a<m;a++){E2 x=e[a]Z b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}L a=0;a<m;a+=8,lp+=24)Jp{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jp lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 D n*20<zu){q0=60;Y2}p5 Ui;J7 os[1024];A T oi[1024]V1 q=xr/2;q<n;q+=xr J z7[q]<=NO Wi m=fh(q,wm,os,oi);Z7<m;Up p5.Z3 os Qg;}for(Zn q=xr/2;q<mq Y7;q+=xr)if(mq[q].sc>wm)p5.Z3 mq[q].sc);Zn rk=zu/xr;if(p5 Y7>rk+1){Qm+rk,Vr;bc=p5[rk];q0=V 4.,1.3*(Q3-bc)+1);Y2 Y9 wm<=-1e19f){q0=60;Y2}}P Zn cap=2*Zn(zu)+64*(K+16)+1024;if(cs Y7<cap)cs.Xc(cap),ci.Xc(cap);Zn nc=0;O yq=[&]Qw to){p5.Xv cs.Zz,cs.Zz+nc);Qm+to,Vr;bc=p5[to];Zn m=0 V1 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bc;}nc=m;}Qk<n;q++J z7[q]>NO)nc+=fh(q,bc,&cs[nc],&ci[nc]J4 J3);}Hm&x:mq)if(x.sc>bc){cs[nc]=x.sc;ci[nc++]=x.id;if(J3)D nc>1.25*zu+64)yq(zu);rb+=nc X!nc){qm=-1;U Qs lg=8;Vd(1u<<lg)<nc*2)lg++;f9.Xv 1u<<lg,0);nx.Xc(nc);hk.Xc(nc);sk.Xc(nc);T m=0;Y6 fc=rd;F mx=NO V1 c=0;c<nc;c++){P T id=ci[c],r=id&511;Ko[id>>9];Yl j=ag[r]X pc[r]){Zm z Yv Xm)z|=pm[r][Js z)B}Qc>&t=nx[m]C Xm)t.b[w]=(s.b[w]|(r>>6==T(w)?1ull<<(r&63):0))&~qL[w];A P Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jt,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;L Xm)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jt;T x=h>>(64-lg),tg=h&255;Y6 v=s.v+LS[s.zo*LK+r]-cc*Ja*s.ga-fc;S at=-1 Zg;f9[x];x=(x+1)&((1u<<lg)-1)J(f9[x]&255)!=tg)B T i=(f9[x]>>8)-1;P Qc>&o=nx[i];Z5 e=o.zo==S(r)C Xm)e&=o.b[w]==t.b[w]X e){at=i;Y2}Y9 at>=0){dups++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);B}t.v=v;t.ga=s.ga+qR[j];t.qf=s.qf-Ja;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);f9[x]=++m<<8|tg D!m){qm=-1;U;}x5=.7*x5+.3*I.75,1-Y(m)/nc)X m>1.1*W+64){p5.Xv sk.Zz,sk.Zz+m);Qm+W,Vr;F c=p5[W];T o=0 Zg T Zr<m;Up if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bj+=m;nx.Xc(m);uv[k].Xv hk.Zz,hk.Zz+m);rd=mx;ja.Ud(nx)C j:G.vm[k])if(ca[G.Ub==j)ca[G.Hz c=G.Zt;ca[c]=j;bg(LS+c*LK,L1[j],ag,K)D bn[k]Wt a=Xe;bl<WN>(G,k,ja);a=Xe-a;dw+=a;rs+=a;rw+=N-k-1;}}c6<WN>(ja);}Kj>Zx bl(xq&G,Jh,Zl<Qc>>&ja){Yl K=G.K;Kv.mu,Ts=G.qN[Va;Y6*Kw,*be=G.be+k*G.KS;J7 dl Xj Z rg Xj;Yz(rg,512,-1)U2 if(Qh<=k&&Jn>k)rg[G.Ub=j;L Vp++)dl[r]
=rg[r]<0?0:ln[r]-ly[r]+e8*F(G.xs*(G.fb[rg[r]]+G.ru[rg[r]]));Uw sc(ja Y7);F Q3=NO Qk<ja Y7;q++Kc&s=ja[q];F x=s.v-cc*(s.ga-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)C e=K5=s.b[e];b;b&=b-1)x+=dl[e*64+Vx(b)];sc[q]=x;Q3=V Q3,x)Ji r3=0;J7 fn Xj;Ut(fn,0,Vu fn);Ut(G.vj,0,Vu G.vj);G.t0=0 Qk<ja Y7;q++Wt w=j3*(sc[q]-Q3)X w<-12)B w=exp(w)J6&s=ja[q];r3+=w;G.vj[s.zo]+=w;G.t0+=w*s.ga;L e=K5=s.b[e];b;b&=b-1)fn[e*64+Vx(b)]+=w;}L Vp++)G.vj[r]/=r3;G.t0/=r3;Yz(G.zu,N,1.)U2 if(Jn<=k)G.Kh=0;X1 Qh<=k)G.Kh=V 0.,1-fn[G.Ub/r3);G.k0=k;G.nh=Wu dt=G.t0-G.qN[Va C m=k+1;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.dm(RR,RS,RT,kg);v1(G,k+1);}Kj>Zx c6(Zl<Qc>>&ja){Yp>id(ja Y7)V1 Zr<id Y7;Up id[i]=i;S kp=min<S>(id Y7,60);X2(id.Zz,id.Zz+kp-1,id.W9,[&]Ys{U ja[a].v>ja[b].v;});qm=vk=-1;L q=0;q<kp;q++){Yp>r(N);T c=id[q];Yd=N;k--;){T x=uv[k][c];r[k]=x&511;c=x>>9 Ji g=0,e=0,t=0,co=jk Xk J k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x6[r[k]];t+=qR[r[k]]Ji f=(js+g)/(js+100.*(Ug))*100*exp(-co*qw-Hg*e)X f>vk)vk=f,x9=r,dq=g;if(co<=qP&&f>qm)qm=f,ds=r;}}Zx go(xq&G,S W){G.K<=128?fu<2>(G,W):G.K<=256?fu<4>(G,W):fu<8>(G,W);}};Xd KMX=.3;A xq gd;A Beam bm;Wm rh(qc&ja,Y jw Wt warm=tx;tx=0;Yp>p(N);Y8)p[i]=i;sort(p.Zz,p.W9,[]Yw E x=lo[a]+hi[a],y=lo[b]+hi[b]Wb x<y||(x==y&&a<b);});gd.q8(1/(js+88.*(Ug))J4 gd.K>(gd.pr.Xq?KMX+.2:KMX)*N)M bm.xv();gd.fd(p.Vh)H Q3=-1;Hr<6;zy++J zy){gd.fd(bm.x9.Vh);gd.k0=-1;Yz(gd.zu,N,1.);gd.bi(1/(js+bm.dq));}gd.bh(20);gd.dm(zy?3:6,12,8,.6);bm.jw=zy?jw:0;L w=zy?30000:100;;w*=10){bm.go(gd,w)X!bm.x9.Xq||w>3000)Y2 Y9 bm.x9.Xq)Y2 if(bm.qm>Q3){Q3=bm.qm;ja.xv(bm.ds);qp(ja)D(zy&&Q3>0)||Xe>jw)Y2 if(bm.qm<0)gd.mu*=1.5;}bm.uv Ui X Q3>0)tx=warm;U Q3>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xz TL=atof(envs("ROUTE_TL","4.75"));RNG zk(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fo();N Ww;L0=zd();qP=zd();Qv.Xc(N);qR.Xc(N);x6.Xc(N);dy.Xc(N);js=0;Y8){Qv[i]=w1();qR[i]=zd();x6[i]=zd();dy[i]=zd();js+=Qv[i];jk+=x6[i]*L0+qR[i]*dy[i];}SR.Xv(Zn)N*N,0);{uy()V1 Zr<Qw)N*N;Up{Zj h=(Zj(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(T Q1 35)*1111+h%1111)|((h U1)%1001<<17);}}S qQ Ww;xu.Xv N,{});kn.Xv N,{})C e=0;e<qQ;e++Uf Ww-1,v Ww-1;xu[u].Z3 v);kn[v].Z3 u);}lo.Xc(N);hi.Xc(N);Y8){lo[i]Ww-1;hi[i]Ww-1;}qB=js+100.0*(Ug);qw=Un/Q6)qP;j7();Y8)ys[i]={S(qR Qg,Qr}H wn Yv a=0;a<N;a++Wt m Yv b=0;b<N;b++)m=V m,sv(Kx);wn+=m;}v4=V Un,js+0.7*wn)J5 Wv)Kb=(Jd);gf=.15;u5();jl(Un/v4);zz();Yp>gb=kv([](S,Kl u0(v);}J4 gb.Xq||!zx(gb)){Zl<Ws>nn(N,0);gb Ui;fp(nn,0,&gb)D!zx(gb))U 1;qc ja;ja.xv(gb);qp(ja)X N>=2){rh(ja,TL*.5);{S vl=0;U8)vl+=hi[i]-lo[i];zv.xx=vl>.26*N*N&&qQ<2*N;Y ve=N>=150&&vl>.22*N*N&&qQ<3*N?.95:.95;cx(ja,zk,TL*(N<50?.962:ve),.7);ja=Jo?ja:jc;if(N>=50&&!Jo Wt tm=Xe X fl.n)fl.us(ja,I TL*.985,tm+TL*0.05));}}qc s=Jo?ja:jc;t9(s,TL*0.994)X!Jo&&Xe<TL){s=jc;t9(s,TL);}}TK(0)Z7<7;Up printf("%.0f ",CT[i]*1e-6);T hs Yv x:jc.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),kb,hs,vp.at)Wb 0;}
