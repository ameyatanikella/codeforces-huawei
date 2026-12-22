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
AI VI qx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI f6(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned we(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nu(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned hh(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int np(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}
#define I for(int
#define Y double
#define S int
#define Z return
#define J const
#define A static
#define Zg ;for(
#define B continue;
#define F float
#define T unsigned
#define Zk uint32_t
#define Zl vector
#define Zm uint64_t
#define Zn size_t
#define Zo false;
#define Zp j=0;j<N;j++)
#define X ;if(
#define Zr i=0;i
#define P [505]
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
#define M Z Zo
#define Z7 I Zr
#define Z8 I k=0;k
#define Q ){S
#define Ya J Z4,J qu&m
#define Yb Z4,J qu&m
#define Yc J Z4
#define Yd I k
#define Ye Z true;
#define Yf S a=m.a,b=m.b,c
#define H ;I
#define Yh __builtin_shuffle
#define Yi s.PO
#define Yj (VF*)
#define Yk J S
#define Yl -numeric_limits<Y>::infinity()
#define Ym alignas(32
#define Yn s.PP
#define Yo s.q4
#define Yp Zl<S
#define E ){if(
#define Yr =0;I
#define Ys else
#define Yt (S a,S b)
#define Yu __builtin_convertvector
#define Yv 524287)
#define Yw (S a,S b
#define Yx A constexpr
#define Yy a=m.a,b=m.b,c
#define Yz fill_n
#define Y0 A Z1
#define Y1 sizeof(S)
#define Y2 break;
#define U ;S
#define L min(
#define D ;}if(
#define Y6 J F
#define Y7 .size()
#define Y8 Z7<N;i++
#define Y9 }if(
#define V max(
#define Xb [&](S
#define Xc resize
#define Xd A Y
#define Xe elapsed()
#define Xf r.qh
#define Xg A Zx
#define Xh A S
#define Xi [512]
#define Xj ;Z8<N;k++
#define Xk >>19)
#define Xl w=0;w<WN;w++
#define Xm short
#define Xn R[k]
#define Xo Z7<n;i++
#define Xp 131071)
#define Xq empty()
#define Xr s.at
#define Xs qg.ql
#define C ;Y
#define Xu &65535
#define Xv assign(
#define Xw clamp(
#define Xx int16_t
#define Xy Y z3,Y qf,Y
#define Xz J Y
#define X0 copy_n
#define X1 Ys if(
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
#define Vg Xk*.000002
#define Vh data()
#define Vi m.a
#define Vj R[i
#define Vk __builtin_ctz
#define Vl s.zt
#define Vm template
#define Vn zk.qh
#define Vo i][j]
#define Vp Xb i,S j
#define Vq r=0;r<K;r
#define Vr )H a=0;a<N;
#define Vs p5.end(),greater<F>())
#define Vt ;k++)
#define Vu zk.qr()
#define Vv sizeof
#define Vw *X3-0.002*rv
#define Vx I j:vm[k]
#define Vy __builtin_ctzll
#define Vz Y0 Z5
#define V0 *Yj(m
#define V1 >>32)
#define V2 second
#define V3 Zg Zn
#define V4 I j
#define V5 m.dC
#define V6 m.b
#define V7 Yc,RNG
#define V8 m.xh
#define V9 qb::qv
#define Ua Yd=a;k
#define Ub {0,1,2,3,4,5,6
#define Uc Zt]
#define Ud qr()
#define Ue .001*X3
#define Uf swap
#define Ug .001
#define Uh Q u
#define Ui N-1
#define Uj X9+1
#define Uk .clear()
#define Ul j:in[k]
#define Um Vd X8>='0'&&X8<='9'
#define Un Z4,qb&w,RNG&r,Xy qa
#define Uo Gi+=m.p6;s.Ei+=m.p7
#define Up 1.0
#define Uq s.zb+=V5;s.Uo;s.kw(
#define Ur qf,qa
#define Us p[k]
#define Ut memset
#define Uu (S)
#define Uv i++)
#define Uw J VF*
#define Ux Zl<F>
#define Uy k*KS),
#define Uz (J VH*)
#define U0 qp(s);
#define U1 >>16
#define U2 H Zp
#define U3 >>17)
#define U4 )B Y
#define U5 S((
#define U6 hi[v]
#define U7 v:xu[u]
#define U8 Z7<N;++i
#define U9 ]X v<0)M
#define Wa u9[v][Xf(L nr[v]
#define Wb ;Z
#define Wc ;}Ys
#define Wd lo[v]
#define We ze(0,Ui)
#define Wf J Yp>
#define Wg ;}Zx
#define Wh s.zb
#define Wi )B S
#define Wj hi[u]
#define Wk jm(s,m,1,qf)
#define Wl x=R[p1],y=R[p2
#define Wm A Z5
#define Wn M S
#define Wo J VI
#define Wp xt.qy
#define Wq Yo[u]
#define Wr Yi[b]-Yi[a]
#define Ws Yn[b]-Yn[a]
#define Wt char
#define Wu ){Y
#define Wv 0;Y
#define Ww I Ve v++
#define Wx =Uu zd()
#define Wy (k+1)*G.KS]
#define Wz Ur,q2-1)){ji.wa
#define W0 Yt{Z(a<0||b<0)
#define W1 J Zk qQ=524287u;m.p6=U5 n1&qQ
#define W2 -Yi
#define W3 KS)*p;v
#define W4 Ug+38*L.01,X3)
#define W5 first
#define W6 I Z2
#define W7 -Yn
#define W8 ;memmove
#define W9 end()
#define Qa qz&&qe
#define Qb Ym)F
#define Qc St<WN
#define Qd lo[u]
#define Qe u,v)
#define Qf [i])
#define Qg lo[j]
#define Qh V4=0;j
#define Qi s,zk,m
#define Qj V3 q=0;q
#define Qk Q p1=Vi,p2=X9
#define Ql X2(p5.Zz,p5.Zz
#define Qm Q Yy=m.j,d=Uj
#define Qn Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qo Xk)-U5 o1 Xk+(o2 Xk+(o3 Xk
#define Qp p7+=U5 t U3+(z U3)-U5 l U3
#define Qq S(x6 Qf,Xx(lo Qf,Xx(hi Qf
#define Qr ;}S
#define Qs v8[Xf(xe)]
#define Qt t=0;t<ns;t+=8)
#define Qu V 0.,ps.xa-ts)-tq-1.e-12
#define Qw (Zn
#define Qx (Zk)
#define Qy qu&m
#define Qz m.p7
#define Q0 ;}Y0 Zx
#define Q1 (IN[IP++]-
#define Q2 Vp E i<0||j==N)Z 0.;S
#define Q3 top
#define Q4 A Zl
#define Q5 Y0 Y
#define Q6 (Y
#define Q7 P P
#define Q8 Yx S
#define Q9 J{Z
#define Ja x6[j]
#define Jb 2*i+1],VI
#define Jc ;Z7<K/8;Uv{VF
#define Jd sr(Qe&Xp+((sr(Qe U3<<19
#define Je zm>=0?zm:k6[Vu&4095]/z3
#define Jf );Qz=U5 n1 Xk+(n2 Xk+(n3
#define Jg 1ULL<<
#define Jh S k
#define Ji ;}Y
#define Jj 0;S
#define Jk L 1.,
#define Jl w.q0
#define Jm Vt if(k
#define Jn hi[j]
#define Jo *(VI*)
#define Jp jc.p.Xq
#define Jq Z7<8;Uv
#define Jr y==x||y==x+1
#define Js v6[x]+vn[y]-
#define Jt w]&~s.b[w]X
#define Ju 0xD6E8FEB86659FD93ull
#define Jv ==0
#define Jw ++Q
#define Jx 32)
#define Jy ;J Z5
#define Jz +=8){VF
#define J0 w.zg(m)
#define J1 SR[Qw)a*N+b]
#define J2 Ya Q Yy=X9,nb=b-a,nd
#define J3 p6+=U5 t&Xp+(z&Xp)-U5
#define J4 nc>2*Zn(zv)+256)yr(zv
#define J5 )X
#define J6 H Z2
#define J7 ;O
#define J8 A F
#define J9 520]
#define Ka I t
#define Kb I Zp
#define Kc Vm<class
#define Kd qd[X4
#define Ke ){O
#define Kf r.Ud
#define Kg ra[Uc
#define Kh ca[Uc
#define Ki xq::qH
#define Kj 1]:N
#define Kk zv[j]
#define Kl KS)*c
#define Km Vm<S WN
#define Kn )v->reserve
#define Ko S v){Z
#define Kp Z8<N;++k
#define Kq uj+(b-a)
#define Kr J Qc>&s=ja
#define Ks w=0;w<W;w++
#define Kt a=0,b=0,c=0
#define Ku M V8=2;Vi=a;V6=b;X9
#define Kv 56&15)<v7&&na)u=xx[(
#define Kw &](VI q)AL{VI x=qx(qJ
#define Kx Wb(Js(q&Yv*Ue+(q Vg)
#define Ky Y6 cc=G.xs*qw/G.kd*G
#define Kz ly=&rg[Wy,*ln=&r4[Wy
#define K0 a,b)
#define K1 [n++]
#define K2 jf[u]
#define K3 Vj-1]
#define K4 i,j)
#define K5 (q5&8191)Jv
#define K6 s.ze(Vi,X9)
#define K7 F(sv(K4)+d*F(rv(K4
#define K8 ++z7){U8 Wu qm=-1e6
#define K9 0;r<2;r++){J Xm sh
#define Ha if(Kh==j)Kh=qH,rz(Zt
#define Hb 0;e<WN;e++)for(Zm b
#define Hc v=0;Um)v=v*10+Q1'0'
#define Hd U5 o1&qQ)+(o2&qQ)+(o3
#define He J3 l&Xp+(h&Xp);m.Qp
#define Hf v=k4[u][Xf(Jx]Xu;if
#define Hg Q2 x=Vj],y=R[j];T
#define Hh i,Jx;a=sx(a)*F(occ
#define Hi Uw l=(Uw)(LS+c*LK),
#define Hj 0.0
#define Hk .002
#define Hl copy
#define Hm 506]
#define Hn };Zw
#define Ho R[c
#define Hp w.qy
#define Hq for(O
#define Hr &&Xs>=4
#define Hs qS[i]
#define Ht pair<S,S
#define Hu w.xp(s
#define Hv I z7=0;z7
#define Hw vp.x4(s)
#define Hx Z4,qb&w,J
#define Hy qS=Yj(al+Uy
#define Hz f&=f-1){Yk
#define H0 *qw,-0.5*z2,2.0*z2
#define H1 i=Ui;i>=0;i--Uh=p8
#define H2 Qt{Wo qF=Jo(ci+t),qK
#define H3 H2=Jo(cj+t),K=Jo(ck
#define H4 AL{Yk i=ci[q],j=cj
#define H5 if(Kg==j)Kg=qH,Ut(qQ
#define H6 Uc=Ki;V4:G.in[k]Q
#define H7 Z7<n8;Uv{VF y=l[i]
#define H8 [i]-v6[j]:qo[Vo-vn
#define H9 ;Zk l=sr(x,v),h=sr
#define La sr(y,v);m.He+(h U3
#define Lb Ka=ns;t&7;t++)ci[t
#define Lc jz+jm(s,h,1,qf)+vc
#define Ld s);zz();mp(qe);zq(
Zw RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm Ud{s^=s<<13;s^=s>>7;s^=s<<17;Z s Ji uni(){Z(Ud>>11)*(Up/9007199254740992.0)Qr qh(S n){Z Uu(((Ud V1*(Zm)Qx n)V1;}};A J Wt*envs(J Wt*k,J Wt*d){J Wt*v=getenv(k)Wb v?v:d;}Q4<Wt>IN;A Zn IP=0;Xg fs(){IN.Xc(1<<22);Zn j6=0 Zg;;E j6==IN Y7)IN.Xc(IN Y7*2);Zn r=fread(IN.Vh+j6,1,IN Y7-j6,stdin)X r==0)Y2 j6+=r;}IN.Xc(j6);IN.Z3 0);}Xg uy(){Vd X8&&(X8==' '||X8=='\n'||X8=='\r'||X8=='\t'||X8=='\v'||X8=='\f'))IP++;}A ll zd(){uy();ll Hc)Wb v;}Xd w3(){uy()C Hc)X X8=='.'){IP++C f=0.1;Um){v+=Q1'0')*f;f*=0.1;}}Z v;}Xh N;A ll L0,qP;Q4<Y>Qv;Q4<ll>qR,x6,d4;Q4<Zk>SR;Q4<Yp>>xu,kn;A Yp>lo,hi;Xd js,qB;Y0 Zk sr W0?0u:J1;}Q5 sv W0?Hj:Q6)(J1&0x1FFFFu)*0.001;}Q5 rv W0?Hj:Q6)(J1 U3*0.001;}Q5 wp(Y G){Z qB==0?Hj:log(V js+G,1e-12));}Xd qw=Up;Q5 wq(Y G,Y qn,Y dG E qB==0)Z Hj;if(qn>Up||js+G+dG<Up)Z wp(G+dG)-wp(G)C x=dG*qn;if(x>=0.05||x<=-0.05)Z wp(G+dG)-wp(G)Wb x*(Up-x*(0.5-x*(Up/3.0-x*0.25)));}Q5 d5(Y z Wu zc=z>-20.0?z:-20.0;zc=zc<Hj?zc:Hj;int32_t w4=(int32_t)(12102203.0f*(F)zc+1064986823.0f);F r;Zy&r,&w4,Vv r)C v=z>-20.0?Q6)r:Hj;Z z>=Hj?Up:v;}Wm xd;A ll jk;A ll jt(Wf&p){ll ctx=0,c=jk;I a:p){c+=x6[a]*ctx;ctx+=qR[a];}Z c;}Xg ys(Wf&p,ll&Gi,ll&Ei){Gi=Ei=0;Z8+1<N Vt{Zk v=SR[Qw)Us*N+p[Va];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xg d6(Wf&p,Y&G,Y&qH){ll Gi,Ei;ys(p,Gi,Ei);G=(Qn;}Xd d7(Wf&p Wu G,qH;d6(p,G,qH)Wb wp(G)-Q6)jt(p)/Q6)qP-0.002*qH;}Wm zy(Wf&p E(S)p Y7!=N)M Yp>q4(N,-1)Xj E Us<0||Us>=N||q4[Us]!=-1)M q4[Us]=k;}W6{if(q4[u]<Qd||q4[u]>Wj)M I U7)if(q4[u]>=q4[v])M}Ye}Zw r6{S o,p;Xx e,l;};A r6 yt P;A Yp>p8;Xh ko=0;Q4<Zm>kq,kh;Vz w5 Yt{Z(kq[Qw)a*ko+(b>>6)]>>(b&63))&1ULL;}Vz w6 Yt{J Zm*da=&kh[Qw)a*ko],*ab=&kq[Qw)b*ko]H w=0;w<ko;++w)if(da[w]&ab[w])Ye M}Vz p9 Yt{Z a!=b&&!w5(K0&&V lo[a]+1,lo[b])<=L hi[a]+1,hi[b])&&!w6(K0;}CW Xg j7(){Yp>kr(N,0)J6 I U7)kr[v]++;p8 Uk;Yp>st;W6 if(!kr[u])st.Z3 u);Vd!st.Xq Uh=st.back();st.pop_back();p8.Z3 u)H U7)if(--kr[v]Jv)st.Z3 v)Qr W=(N+63)/64;ko=W;Zl<Zm>w7(Qw)N*W,0),gi(Qw)N*W,0)H H1[i]H U7){w7[Qw)u*W+v/64]|=Jg(v%64)H Ks)w7[Qw)u*W+w]|=w7[Qw)v*W+w];}}Y8 Q v=p8[i]H u:kn[v]){gi[Qw)v*W+u/64]|=Jg(u%64)H Ks)gi[Qw)v*W+w]|=gi[Qw)u*W+w];}}kq=gi;kh=w7;O yu=[&](J Zl<Zm>&bs,S u){Yp>vm;I Ks){Zm x=bs[Qw)u*W+w];Vd x Q b=Vy(x);vm.Z3 w*64+b);x&=x-1;}}Z vm;}H round=0;round<4;round++){Z5 ju=Zo I H1[i];Yp>d=yu(w7,u)X d.Xq)B Yp>hs;I v:d)hs.Z3 U6);sort(hs.Zz,hs.W9)U qm=Wj V3 k=0;k<hs Y7 Vt qm=L qm,hs[k]-Uu(k+1)J5 qm<Wj){Wj=qm;ju=true;}}Y8 Q v=p8[i];Yp>a=yu(gi,v)X a.Xq)B Yp>ls;I u:a)ls.Z3 Qd);sort(ls.rbegin(),ls.rend())U qm=Wd V3 k=0;k<ls Y7 Vt qm=V qm,ls[k]+Uu(k+1)J5 qm>Wd){Wd=qm;ju=true;}Y9!ju)Y2}}Wm ft(J Zl<Wt>&ks,S q8,Yp>*vm=nullptr){Yp>kr(N,0)J6 if(!ks[u])I U7)kr[v]++;Zl<Yp>>uz(N+1);priority_queue<Ht>,Zl<Ht>>,greater<Ht>>>ua;O yv=Xb v,Jh E Wd<=k)ua.push({U6,v});Ys uz[Wd].Z3 v);}J6 if(!ks[u]&&kr[u]Jv)yv(u,q8);Yd=q8;k<N Vt{I v:uz[k])ua.push({U6,v});uz[k]Uk X ua.Xq)M O[h,v]=ua.Q3();ua.pop(J5 h<k)M if(vm)vm->Z3 v)H w:xu[v])if(--kr[w]Jv)yv(w,k+1);}Ye}Kc w8,class d8>A Yp>v1(w8 kt,d8 d9){Yp>ku(N),bq(N),vr;Zl<Wt>ks(N)H Ve++v){ku[v]=kn[v]Y7;++bq[U6];}Kp Q ql=0,w9=k Zg;w9<N;++w9){ql+=bq[w9]X ql>=w9-k+1)Y2}S qm=-1,zo=k?vr.back():-1;Y zl=Yl H Ve++v E ks[v]||ku[v]||Wd>k||U6>w9||U6<k U4 x=kt(zo,v)X x>zl){qm=v;zl=x;}Y9 qm<0)Z{};vr.Z3 qm);ks[qm]=1;--bq[hi[qm]]H v:xu[qm])--ku[v];d9(qm);}Z vr;}A Yp>kv(J function<Y(S,S)>&kt){Z v1(kt,[]Uu{});}
A Yp>v2(Wf&fu){Yp>ub(N)Xj)ub[fu[k]]=k;Z kv(Xb,Ko-Q6)ub[v];});}Xd v3=Up;Q5 wEdge Yt{Z sv(K0-0.002*v3*rv(K0;}Xd u0(Ko qR[v]Jv?1e18:Q6)x6[v]/Q6)qR[v];}HX A Zk qd Q7;Ym)Xh fv P Xi;J8 yw;Zw r7{S v;r7(ll x=0):v(S(x)){}operator ll()Q9 v;}Hn qc{Yp>p,q4;r7 PO[J9,PP[J9;Zk zt Xi={}U lw Xi={};ll zb=0,Gi=0,Ei=Wv G=0,qH=0,qn=Up;Zx kw(){G=(Qn;qn=(js+G>=Up)?(Up/(js+G)):2.0 Wg xv(Wf&r8){p=r8;q4.Xv N,0);We;zb=jt(p);ys(p,Gi,Ei);kw()Wg ze(S a,S c){Ua<=c Vt{q4[Us]=k;PO[Va=PO[k]+qR[Us];PP[Va=PP[k]+x6[Us];}Yd=V a-1,0);k<=c Vt u1(k)Wg u1(Jh Uh=Us U v=k+1<N?p[Va:N;zt[u]=v<N?Kd:0;lw[u]=Xx(fv[X4)Ji qD()Q9 wp(G)-Q6)zb*qw-0.002*qH Qr at(Jh)Q9(k<0||k>=N)?-1:Us;}Hn qu{S xh=0,Kt,p6=0,p7=0,j=0;ll dC=0;};Y0 Zk u2 Yt{Z a<0||b<0?0u:qd[a][b]Q0 xl(Yc,Qy Q Yy=X9;S pa=Xr(a-1),x1=R[a],xb=R[b-1],y1=R[b],yc=Ho],nc=Xr(c+1);Zk o1=u2(pa,x1),o2=u2(xb,y1),o3=u2(yc,nc),n1=u2(pa,y1),n2=u2(yc,x1),n3=u2(xb,nc);W1)+(n2&qQ)+(n3&qQ))-Hd&qQ)Jf Qo);ll OA=Wr,PA=Ws,OB=Yi[c+1]W2[b],PB=Yn[c+1]W7[b];V5=OB*PA-OA*PB;}Vz qk(J2=c-b+1;if(nb<=nd){Ua<b Vt I y:xu[Xn]Q q=Yo[y]X q>=b&&q<=c)M}}Ys{Yd=b;k<=c Vt I x:kn[Xn]Q q=Yo[x]X q>=a&&q<b)M}}Ye}Vz vo(J2=c-b+1;Ua<b Jm+nd>hi[Xn])M Yd=b;k<=c Jm-nb<lo[Xn])M Z qk(Vb Q0 u3(Yb Q*p=R.Vh+Vi,x=V6-Vi,y=Uj-V6,t P X x<y){Zy t,p,Y1*x)W8(p,p+x,Y1*y);Zy p+y,t,Y1*x)Wc{Zy t,p+x,Y1*y)W8(p+y,p,Y1*x);Zy p,t,Y1*y);}K6 Q0 wr(Yc,Qy Qk;S Wl],a=Xr(p1-1),b=R[p1+1],c=R[p2-1],d=Xr(p2+1);Zk o1=u2(a,x),o2=u2(x,b),o3=u2(c,y),o4=u2(y,d),n1=u2(a,y),n2=u2(y,b),n3=u2(c,x),n4=u2(x,d);W1)+(n2&qQ)+(n3&qQ)+(n4&qQ))-Hd&qQ)+(o4&qQ)Jf Xk+(n4 Qo+(o4 Xk);ll OM=Yi[p2]W2[p1+1],PM=Yn[p2]W7[p1+1];V5=(qR[y]-qR[x])*PM+qR[y]*x6[x]+OM*x6[x]-qR[x]*x6[y]-OM*x6[y];}Vz xw(Ya Qk,Wl]H z:xu[x]Q q=Yo[z]X q>p1&&q<=p2)M}I z:kn[y]Q q=Yo[z]X q>=p1&&q<p2)M}Ye}Vz v4(Ya Qk,Wl]X hi[x]<p2||lo[y]>p1)M Z xw(Vb Q0 wt(Yb){Uf(R[Vi],R[X9]);K6;}Y0 S uc(RNG&zk E N<=1)Z 1;Zm r=Vu;Zk r9=Qx(r V1,hc=Qx r;S lim=(hc<3435973837u)?L Ui,12):(Ui)Wb 1+Uu(((Zm)r9*Qx lim)V1;}Q4<Yp>>q6;A Yp>v5,jf;Xd v6 P,vn P,qo Q7,jg,u4,kx;Xh q2;Xd br Q7,gj;A ll ne Q7;Xh nf P,mc P;Xg u5(){W6{S l=0,n=0;ll a P;Ww)if(u!=v E w5(Qe||U6<=Qd)++l;X1!w5(v,u)&&Wd<Wj)a K1=qR[v]*x6[u]-qR[u]*x6[v];}sort(a,a+n);ll*p=ne[u];p[l]=0;Z8<n;++k)p[l+Va=p[l+k]+a[k]U x=nf[u]=V l,Qd),y=mc[u]=L l+n,Wj);ll z6=*min_element(p+x,p+y+1);Yd=x;k<=y Vt Us-=z6;}W6 Ww Q l=V nf[u],nf[v]-1),r=L mc[u],mc[v]-1)X l>r){br[X4=1e5;B}O f=Xb k){Z ne[u][k]+ne[v][Va;};Vd l<r Q m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Ys r=m;}br[X4=qw*f(l);}}Xg jl(Y t){jg=.72;u4=.55;kx=.48;q2=4;I u=0;u<N;++u)I Ve++v)qo[X4=p9(Qe?sv(Qe*t-Hk*rv(Qe-gj*br[X4:-1e9;Hv<q2;K8,V2=qm;I Z0++j Wu q=z7%2?qo[j]H8[j]X q>qm)V2=qm,qm=q;X1 q>V2)V2=q D qm<-10)qm=0;if(V2<-10)V2=qm;Y&x=z7%2?vn[i]:v6[i];x=.55*x+.45*(u4*V2+(1-u4)*qm);}}}Xg jv(Yc){Hv<2;K8;I Z0++j E Yo[z7%2?i:j]==1+Yo[z7%2?j:i]U4 q=z7%2?qo[j]H8[j];qm=V q,qm)D qm<-10 U4&x=z7%2?vn[i]:v6[i];x=(x+qm)*.5;}}}Xg zz(){q6.Xv N,{}Vr++a Ke&jb=q6[a]H b=0;b<N;++b)if(p9(K0)jb.Z3 b)U ql=L 24,S(jb Y7));partial_sort(jb.Zz,jb.Zz+ql,jb.W9,Xb x,S y){Z qo[a][x]-jg*vn[x]>qo[a][y]-jg*vn[y];});jb.Xc(ql);}v5.Xv(Zn)N*24,0);jf.Xv N,0 Vr++a){jf[a]=Uu q6[a]Y7;Hl(q6[a].Zz,q6[a].W9,v5.Zz+Qw)a*24);}}Zw ud{S qr P[16];T Wt gk P[16][16],x7 P[16];Zx vs(){Y8)Qh<ql;j Jw n=0;Z8<ql Vt if(qr[i][k]>=0&&qr[i][k]!=qr[Vo)gk[Vo K1=k;x7[Vo=n;}}S ue(S i,S j,T uf Q n=x7[Vo;Z n?gk[Vo[(uf*n)>>8]:j Qr ql=0,qj=Wv ki[16]{};Zx ng(Yc,Y ky E ql==16 Q bt=0,ni=-1,md=Jj hd[
16]{};Z8<Ui;++k Ke jb=qr[Xn]H j=0;j<16;j++)hd[j]+=jb[j]==R[Va;}Z7<16;i++E hd[i]>ni)ni=hd[i],bt=i;if(ki[i]<ki[md])md=i;}qj=ni*10>=N*9?bt:md;if(ky<ki[qj])Z;}ki[qj]=ky;U8)qr[Vj]][qj]=Xr(i+1);qj=(qj+1)&15;ql=L ql+1,16);vs();}};A ud qg;Xh za P,zf P;Xh ug P,xx P,na;Xh gl,v7;Xd gm,yx;Xg j8(V7&zk E N<4)Z;Xd ev P,me P;Z7+1<N;++i Q a=Vj],b=Vj+1];ev[i]=sv(K0 Vw(K0 U mf Yr j=0;j<Xs;j++)mf+=qg.qr[a][j]==b;ug[a]=mf;ev[i]+=gm*(Ug+40*X3)*mf/16.;me[i]=ev[i];}na=0;ug[R.back()]Yr Zp if(ug[j]<gl)xx[na++]=j;S gn=((Ui)*58)/100;X2(me,me+gn,me+(Ui))C thr=me[gn]U q8=0;U8 E i+1==N||ev[i]<thr||i-q8+1>=16||!Vn(16)){Yd=q8;k<=i;++k){za[Xn]=i-k+1;zf[Xn]=k-q8+1;}q8=i+1;}}}Xh v8 P,xe=0;Xd yy P;Xg kz(Yc){A pair<Y,S>xa P;S n=0;Z8+1<N;++k Q a=Xn,b=R[Va C v=sv(K0 Vw(K0;xa K1={v-V v,yy[a])-kx*vn[b],a};}xe=V 1,L n,N/10));X2(xa,xa+xe-1,xa+n);Z7<xe;++i)v8[i]=xa[i].V2;}Wm kj(V7&zk,Qy,T qe=0){Zm r0=Vu;Zk b0=Qx(r0 V1,b1=Qx r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)Q x=Uu(((Zm)b1*Qx N)V1,y;{Yk xb=Yo[v8[((b1 U1)*Qx xe)U1]],msk=-Uu((xe!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yk px=R[x];J Zk cs=L qe?qe:24u,Qx jf[px]);Zm r1=Vu U v9=0;if(qe Hr&&(r1 V1<1073741824u Q v=qg.qr[px][Vn(Xs)U9 y=X7;}X1!cs||Qx(r1 V1<687194767u)y=Uu(((Zm)Qx r1*Qx N)V1;Ys{Zk k1=1u+Qx(((Zm)Qx r1*cs)V1 U yz=v5[Qw)px*24+Vn(Uu k1)];y=Yo[yz&0xFFFF];v9=yz U1 D Jr)M Zm r2=Vu U he=(qe||Qx(r2 V1<2576980378u)?L 6,N):N;S j9=1+Uu(((Zm)Qx r2*Qx he)V1 Jy lt=x<y;Z5 sd=(r2&1ULL)!=0;if(v9&&((r2>>40)&3ULL))sd=(v9==2)X qe&&((r2>>42)&7ULL)<3ULL Q hf=sd?za[R[y]]:zf[px];j9=hf Qr a1=sd?x+1:V 0,x-j9+1),b1p=sd?y:x+1,c1=sd?L Ui,y+j9-1):y-1;S b2=sd?L x,y+j9):V y+1,x-j9+1);V8=0;Vi=lt?a1:y;V6=lt?b1p:b2;X9=lt?c1:x;xl(Vb;Ye}if(N>=3&&b1<1073741824u Q p1=Vn(N),d=1+uc(zk),p2=p1+d;if(p2>=N)M V8=1;Vi=p1;X9=p2;V6=-1;wr(Vb;Ye}Zk rl=Qx(Vu V1 U j6=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)j6=4+Vn(5)U d=uc(zk),i=Vn(N)Jy fw=(Vu&1ULL)!=0;V8=0;Vi=fw?i:i-d;V6=fw?i+j6:i;X9=fw?i+j6+d-1:i+j6-1;if(Vi<0||V6<=Vi||X9<V6||X9>=N)M xl(Vb;Ye}Vz hg(V7&zk,Qy,S ke,S uh){Zm r=Vu U x=Vn(N),y X(r&7)<2&&xe)x=Yo[v8[Vn(xe)]]U u=R[x]X(r&24)&&K2)y=Yo[v5[24*u+Vn(1+Vn(L 12,K2)))]Xu];X1(r&Jx Hr Q v=X6[Vn(Xs)U9 y=X7 Wc y=Vn(N)X Jr)Wn a=L x+1,y),c=V x+1,y)U p=1+Vn(ke),q=1+Vn(ke)X(r&192)Jv)p=za[R[y]],q=zf[u]X((r>>12)&15)<(T)uh)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wc b=a+p,d=c+q;if(a<0||b>=c||d>N)Ku=d-1;m.j=c;O bu=Vp Q x=Xr(i-1),y=Xr(j-1),v=Xr(i),w=Xr(j)H9(y,w),t=sr(x,w),z=La);};bu(a,c);bu(b,d);V5=(Yi[d]W2[b])*(Yn[c]W7[a])-(Yn[d]W7[b])*(Yi[c]W2[a]);Ye}Vz ui(Ya Qm;Ua<b Vt I v:xu[Xn])if(X7>=b&&X7<d)M Yd=c;k<d Vt I v:kn[Xn])if(X7>=b&&X7<c)M Ye}Vz mg(Ya Qm;Ua<b Jm+d-b>hi[Xn])M Yd=c;k<d Jm+a-c<lo[Xn])Wn xr=d-c-(b-a)X xr)Yd=b;k<c Jm+xr<lo[Xn]||k+xr>hi[Xn])M Z ui(Vb;}Xg wu(Yb Qm;S uj P;O p=R.Vh;Hl(p+a,p+b,uj);Hl(p+c,p+d,Kq)W8(p+a+(d-c),p+b,(c-b)*Y1);Hl(uj,Kq,p+d-(b-a));Hl(Kq,Kq+(d-c),p+a);s.ze(a,d-1);}Vz pd(Ya){Z V8==2?mg(Vb:V8==0?vo(Vb:v4(Vb Q0 ka(Yb E V8==2)wu(Vb;X1 V8==0)u3(Vb;Ys wt(Vb;Uq);}Q5 jm(Ya,S mh,Y qf=Up E mh==0)Z-Q6)V5*qw;Xz v=wq(s.G,X3,Q6)m.p6*0.001)-qf*Q6)V5*qw-Q6)Qz*2e-6;Z(Wh+V5>qP&&V5>0)?Yl:v;}Xd u6(V7&zk,S mh Wu pe=Jj nj Yr it=0;it<4000&&nj<600;it++){qu m X!kj(Qi)U4 d=jm(s,m,mh)X d<0&&isfinite(d)){pe+=-d;nj++;}}Z nj?(pe/nj)/0.9:1e-6;}A qc jc;Xd kb=Yl;Xg qp(Yc E Wh>qP)Z;Y f=s.qD(J5 f>kb){kb=f;jc=s;}}Zw qb{Q8 qt=1000000;Z5 zu=Zo S qy=0,q0 P={},qO[J9,zi P
;Ym)Xx mi[528]{},mj[528]{},qo[528]{},nk[32],nm[32];Zx nn(S a,S e){I g=a>>4;g<=(e-1)>>4;g++)nk[g]=np(*Uz(mi+16*g)),nm[g]=np(*Uz(mj+16*g))Wg nq(Yc){Kp Q&w=zi[Xn];w=Xw w+(qO[k]?2:-1),4,20);}xv(s);Kp)q0[Va=q0[k]+qO[k];qy=q0[N];}Xh qv(S v,Jh){Z V{0,Wd-k,k-U6})Wg kk(Yc,Jh Q v=Xn;mi[k]=Wd-k;mj[k]=k-U6;qo[k]=zi[v];qO[k]=qo[k]*qv(v,k)Wg xv(Yc){Kp)kk(s,k);Yd=N;k<528 Vt mi[k]=mj[k]=-9999;I g=0;g<32;g++)nk[g]=nm[g]=-9999;nn(0,N)Qr zg(J Qy)Q9 qy?q0[Uj]-q0[Vi]:0 Qr pg Yw,S e)J{A J VH id=Ub,7,8,9,10,11,12,13,14,15};T wv[2][2]={}H r=K9=r?a-b:e-b,zp=r?b:a,to=r?e:b,g0=zp>>4,g1=(to-1)>>4,i0=(zp+15)>>4,i1=to>>4;I h=g0>>4;h<=g1>>4;h++){VH x=(Uz nk)[h]-sh,y=(Uz nm)[h]+sh;x=x>y?x:y;J VH q=id+Xm(h*16)X!nu((x>8)&(q>=i0)&(q<i1)))Z qt;wv[r][h]=hh((x>0)&(q>=g0)&(q<=g1));}Y9!(wv[0][0]|wv[0][1]|wv[1][0]|wv[1][1]))Z 0;VH pe{},bad{}H r=K9=r?a-b:e-b,zp=r?b:a,to=r?e:b;I h=0;h<2;h++)for(T f=wv[r][h];f;f&=f-1,Hz g=h*16+(Vk(f)>>1);J VH k=id+Xm(g*16);VH u=(Uz mi)[g]-sh,v=(Uz mj)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=zp)&(k<to)?u:(VH){};bad|=u>8;pe+=u*(Uz qo)[g];}Y9!nu(bad))Z qt;VI t=((VI)pe<<16 U1)+((VI)pe U1)Wb t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qG=Xm __attribute__((__vector_size__(16)));Kc u7>Z5 fx(S zp,S to,S sh,S&q3,u7&xy)J{if(zp>to)Ye S i=zp;A J qG id=Ub,7};qG pe{},nv{}J7 nw=[](J Xx*p){qG v;Zy&v,p,Vv v)Wb v;}Zg;i<=to;i+=8){qG x=nw(mi+i)-Xm(sh),y=nw(mj+i)+Xm(sh);qG d=x>y?x:y;d=d>nv?d:nv;if(i+7>to)d&=id<=Xm(to-i);qG jw=d>Xm(8)X __builtin_memcmp(&jw,&nv,Vv jw))M pe+=d*nw(qo+i);}q3+=pe[0]+pe[1]+pe[2]+pe[3]+pe[4]+pe[5]+pe[6]+pe[7]Wb!xy(q3);}Kc u7>S xp(Ya,S k2,u7 xy)J{if(zu)Z 0;J Yf=X9;if(V8==2 Q j=m.j,d=c+1,z=-k2 X!fx(a,b-1,d-b,z,xy)||!fx(j,c,a-j,z,xy)||!fx(b,j-1,d-j-b+a,z,xy))Z qt;Z z D V8 Q Vc[c],u=qv(x,c),v=qv(y,a)X V Qe>8)Z qt;Z qo[a]*u+qo[c]*v-qO[a]-qO[c]D mj[a]+c-b+1>8||mi[b]+b-a>8)Z qt;Yk z=pg(a,b,c+1)Wb z==qt?z:z-k2 Wg jo(Ya,S q3 E zu)Z;Yk bv=qy;qy+=q3;Yk a=Vi,c=X9;if(V8==1){kk(s,a);kk(s,c)Wc Ua<=c;++k)kk(s,k);nn(a,c+1)X qy){Yd=bv?a:0;k<=(bv?c:Ui);++k)q0[Va=q0[k]+qO[k]X bv&&q3)Yd=c+2;k<=N Vt q0[k]+=q3;}}};Xd gp;A Xz uk=0.253,gq=1.29,u8=1.16;A Xz hj=2.4;Xg ml(Yc,S u Q i=Wq,ql=Wv r=1./(W4)C xa[24],z2=0.002+100.0*X3;S*jb=v5.Vh+24*u;I v:q6[u]Q j=X7,p=Xr(j-1)C u1=sv(Qe Vw(Qe,hl=sv(p,v)Vw(p,v)U dv=V9(v,i+(i<j)),du=V9(u,j-(i<j));ll ro,rp;if(i<j){ll om=Yi[j]W2[i+1],pm=Yn[j]W7[i+1];ro=qR[v]*pm-x6[v]*om;rp=om*x6[u]-pm*qR[u]Wc{ll om1=Yi[i+1]W2[j+1],pm1=Yn[i+1]W7[j+1],om2=Yi[i]W2[j],pm2=Yn[i]W7[j];ro=om1*x6[v]-pm1*qR[v];rp=qR[u]*pm2-x6[u]*om2 Ji gs=z2*L 0.5,0.06*dv)+Xw 0.65*Y(ro)H0)C gt=z2*L 0.5,0.06*du)+Xw 0.65*Y(rp)H0)U yz=((gs<=gt?2:1)<<16)|v;Y y4=p<0?0:hl-v6[p]C zl=u1-gp*br[X4-kx*y4-(1-kx)*vn[v]*jg-L gs,gt)-z2*(0.25*abs(i-j)/N)X p>=0)zl-=yx*z2*(ug[p]/16.0)X v==q6[u].front())zl+=.35*z2;Y z=u1*r,reg=z-(vn[v]+v6[u])*r,di=abs(i+1-j),hn=r*br[X4 C pu=rp*(r*qw),pv=ro*(r*qw)C k3=Xw L pu+.1*du,pv+.1*dv),-1.,3.)C xt=.29*L 8.,.2*L du,dv))-.74*Jk.2*du)-.54*Jk.2*dv)C xz=1.9*z+3.02*reg-1.16*V 0.,reg)-1.18*y4*r-1.37*Jk hn);xz+=xt-.4*L 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q6[u].front());xz-=gq*(p>=0?ug[p]/16.:0.);xz-=u8*(.39*Xw pu,-1.,3.)+.25*Xw pv,-1.,3.)-.24*Xw L pu,pv),-1.,2.)+.71*k3+.51*Xw k3,0.,2.));zl=(1.-uk)*zl*(r*4.9)+uk*xz-hj*(i+1==j)U k=ql++;Vd k&&xa[k-1]<zl){xa[k]=xa[k-1];jb[k]=jb[k-1];--k;}xa[k]=zl;jb[k]=yz;}}Xd jx(Yc Wu pe=Hj;I Ve++v)pe+=abs(Y(qR[v])*Yn[N]-Y(x6[v])*Yi[N])*qw;Z Xw 0.003*N/(pe+0.1),0.45
,4.0);}Xh k4 P[32],mm[25][32];Xg mo(S u,T sh Q cs=L sh,(T)K2);Z7<32;++i Q h=mm[cs][i];k4[u][i]=cs?v5[u*24+h]:u;}}Xg mp(T sh){Z7<=N;Uv qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Wu gu=0,g=Jj j Yr i=1;i<=k;++i)g+=Up/i;Z7<k;++i){gu+=g/k;g-=Up/(i+1);Vd j<32&&(j+.5)<32*gu)mm[k][j++]=i;}}I u=0;u<N;++u){mo(u,sh)H Ve++v)Kd=(Jd);}}Xh mr=2,ho=6,ms=3;Vz gv(V7&zk,Qy){Zm r=Vu U u=U5 Zm(Zk(r))*N)V1 X S(r>>Kv(r U1 Xu)*na)U1];X1(r&3)Jv&&xe)u=v8[((r U1 Xu)*xe)U1]U id=0,x=Wq,e=k4[u][(r>>35)&31]U v=e Xu;if(U5 r>>47)&7)<mr Hr){id=((r>>56)*Xs)>>8;v=X6[id]X v<0||Xr(x+1)==v){id=qg.ue(u,id,(r>>4)&255);v=X6[id U9}e=v Qr y=X7 X Jr)M Z5 xm=x<y;Z5 q9=((e U1)&&((r>>40)&3))?Z5(e U3:Z5(r>>42&1)U j9=1+U5(r>>50 Xu)*ho)>>14)X U5 r>>43)&7)<ms)j9=q9?za[v]:zf[u];{if(q9?(x+S(xm)<Wd-8||x+S(xm)>U6+8):(y-S(xm)<Qd-8||y-S(xm)>Wj+8))M Y9!(e U1)&&mr>S(r>>47&7)Hr Q bw=id;j9=1;if(q9){Vd y+j9<N&&qg.qr[R[y+j9-1]][bw]==R[y+j9])++j9 Wc{Vd x>=j9&&qg.qr[R[x-j9]][bw]==R[x+1-j9])++j9;}}S z=q9?y+j9:x+1-j9;S a=Vi=xm?L x+1,V 0,z)):y;S b=V6=xm?(q9?y:x+1):L x,V y+1,z))U c=xm?V y,L N,z)):x+1;X9=c-1;S i=a?R[a-Kj,j=R[b-1],k=Ho-1],qS=R[a],qO=R[b],qM=c==N?N:Ho];Zk g=qd[i][qO]+qd[j][qM]+qd[k][qS],h=Vl[i]+Vl[j]+Vl[k];m.p6=S(g&Yv-S(h&Yv;Qz=S(g Xk-S(h Xk;V5=(Yi[c]W2[b])*(Ws)-(Yn[c]W7[b])*(Wr);Ye}Xh kl P[6],xc P,gw;Xd gx,x8;A Xx jh Q7;Y0 S k5(Yc,S a,S c Uh=R[a-1],v=Ho-1],Vc[c]Wb jh[u][y]+jh[v][x]-jh[u][x]-jh[v][y];}Xg ul(Yc,S u Q a=Wq+1,n=0,k[6]X a<N)I z=0;z<K2;z Jw b=Yo[v5[24*u+z]Xu]U d=abs(b-a)X!b||d<2 Wi v=R[b-1],Vc[b]U qS=V9(x,b)+V9(y,a)U qP=V9(u,b-1)+V9(v,a-1)U g=k5(s,K0-S(gx*28000*Q6(d)/N+.16*L 9,L qS,qP)))J5 n>=6&&g<=k[5]Wi t=L n,5);Vd t&&k[t-1]<g)k[t]=k[t-1],kl[u][t]=kl[u][t-1],--t;k[t]=g;kl[u][t]=y;n=L 6,n+1);}xc[u]=n;}Vz gy(V7&r,Qy,S ke,S uh Uh=Xf(N),x=Wq+1 X!xc[u]||x>=N)Wn y=Yo[kl[u][Xf(1+Xf(xc[u]))]]X x>y)Uf(x,y)X!x||x+1>=y)Wn Kt,d=Wv qm=-1e99;Qh<gw;j++){Zm w=Kf U i=1+U5(w V1*ke)V1 U k=(w&15)<(T)uh?i:1+U5(w>>8 Xu)*ke)U1)U qS=x-(w&16?i:0),qM=y-(w&16?k:0),qP=qS+i,qO=qM+k X!qS||qS<0||qP>=qM||qO>=N Wi f=w&16?k5(s,qS,qM):k5(s,qP,qO);ll zb=(Yi[qO]W2[qP])*(Yn[qM]W7[qS])-(Yn[qO]W7[qP])*(Yi[qM]W2[qS])C q=f-zb*x8;if(q>qm)qm=q,a=qS,b=qP,c=qM,d=qO,V5=zb D!a)Ku=d-1;m.j=c;O jd=Vp Q x=K3,y=R[j-1],v=Vj],w=R[j]H9(y,w),t=sr(x,w),z=La);};jd(a,c);jd(b,d);Ye}Xd k6[4096];Xh mt,mv;Vz fan(V7&r,Qy,Xy gz,Y&zm){Zm a=Kf,b=Kf U u=U5 Zm(Zk(a))*N)V1 X S(a>>Kv(a U1 Xu)*na)U1];X1!(a&3)&&xe)u=v8[((a U1 Xu)*xe)U1]U i=Wq+1,e=k4[u][a>>35&31],v=e Xu;if(S(a>>46&7)<mr Hr){v=X6[(a>>56)*Xs>>8 U9 e=v Qr j=X7 X i==j||i-1==j)M Z5 q9=e U1&&(a>>40&3)?Z5(e U3:Z5(a>>42&1)X q9?V9(v,i-(i>j))>8:V9(u,j-(i<=j))>8)Wn x=i==N?N:Vj],y=!j?N:R[j-1];ll q=Yi[j]W2[i],p=Yn[j]W7[i]C qJ=qw*qf*p,qI=qw*qf*q;S j9=S(a>>43&7)<ms?(q9?za[v]:zf[u]):1+U5(a>>50)*mv)>>14)U mn=i<j?(q9?j+1:0):j+1,mx=i<j?(q9?N:i-1):i-1;if(mn>mx)Wn k=q9?L mx,j+j9):V mn,i-j9);Zk l=Kd,h=Vl[u]+Vl[y];Xz z2=X3*Ug;Y th=1/z3,qm=Jj mw=-1;Ka=0;t<mt;t Jw w=k+(q9?t:-t)X w>mx||w<mn)w=q9?mn+t-1:mx-t+1;if(w<mn||w>mx)Y2 S o=w?R[w-Kj,d=w<N?R[w]:N;Zk ge=l+qd[y][d]+qd[o][x],k2=h+Vl[o]U dg=S(ge&Yv-S(k2&Yv,dr=S(ge Xk-S(k2 Xk C z8=k6[b&4095]*th;Y z=gz+dg*z2-dr*2e-6-(Yi[w]W2 Qf*qJ+(Yn[w]W7 Qf*qI+z8;if(z>qm){qm=z;zm=z8;mw=w;m.p6=dg;Qz=dr;Y2}b>>=12 D mw<0)M k=mw;Vi=L{i,j,k});X9=V{i,j,k})-1;V6=i+j+k-Vi-X9-1;V5=(Yi[k]W2 Qf*p-(Yn[k]W7 Qf*q;Ye}Xh um,ph;Wm hp(Yb,qb&w,Y z8,X5,RNG&r Q Yy=Uj;Z5 zs=b-a<c-b;if(L b-a,c-b)>4||c-a<3)M Zm ww[8]={}J7&jb=zs?
kh:kq;O jd=Xb v Ke*p=&jb[ko*v]H z=0;z<ko;z++)ww[z]|=p[z];}U l=zs?b:a,h=zs?c:b;Yd=zs?a:b;k<(zs?b:c)Vt jd(Xn)U p P,t P,n=0,f=0;Z5 my=ph&&Xf(16)<ph;S kc=-1;I d=0;d<h-l;d Jw k=zs?l+d:h-d-1,x=Xn;Z5 mz=ww[x>>6]>>(x&63)&1 X!mz&&my&&k==kc){mz=true;jd(x)D mz E n>=um)M t K1=x;if(my&&((zs?za[x]:zf[x])>1))kc=k+(zs?1:-1)Wc p[a+f++]=x D!n||!f)M if(zs){Hl(R.Zz+a,R.Zz+b,p+a+f);Hl(t,t+n,p+c-n)Wc{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hl(R.Zz+b,R.Zz+c,p+a+n)Qr dg=0,de=0,xp=-J0,u=Xr(a-1),v=u;ll po=Yi[a],dc Yr i=a;i<=c;i Jw x=i==c?Xr(c):p[i],y=Xr(i);Zk j=sr(u,x),k=sr(v,y);dg+=S(j&Xp-S(k&Xp;de+=S(j U3-S(k U3;u=x;v=y;if(i==c)Y2 S d=V9(x,i)X d>8)M xp+=d*w.zi[x];dc+=(po-Yi[Yo[x]])*x6[x];po+=qR[x]D Wh+dc>qP||dg*Ue-de*2e-6-qf*dc*qw+z8<=qa*xp)M Hl(p+a,p+c,R.Zz+a);s.ze(a,c-1);Wh+=dc;s.Gi+=dg;s.Ei+=de;s.kw();w.jo(s,m,xp);Ye}Xd y5[65536],bx,vt;Xh g3,bz;Wm m0(V7&r,Qy,Xy qa,Y&zm Q a=(xe&&Xf(4)Jv)?(Yo[Qs]+1)%N:Xf(N)U j6=L N-a,Xf(16)<bz?za[R[a]]:1+Xf(g3))U b=a+j6,Vc[b-1],fk=0,fl=N-j6;I i=a;i<b;i++Uh=Vj];fk=V fk,Qd-i+a);fl=L fl,Wj-i+a)H v:kn[u])if(X7<a)fk=V fk,X7+1)H U7)if(X7>=b)fl=L fl,X7-j6)D fk>fl)Wn l=Xr(a-1),h=Xr(b)J7 zl=Vp){Zk z=u2(K4 Wb S(z&Yv*X3*Ug-S(z Xk*2.e-6;}C jg=qf*qw*(Ws),b3=qf*qw*(Wr)C c0=zl(l,x)+zl(y,h)-zl(l,h)-jg*Yi[a]+b3*Yn[a];T hq=Kf Xu;Y qN=bx/z3,ss=Jj q4=-1;Y qm=c0+qN*vt*y5[Kf Xu]-L 2.e-3,qa*8);Yd=fk;k<=fl+j6;k++E(k>=a&&k<=b)||(k<a?k:k-j6)<fk||(k<a?k:k-j6)>fl Wi i=Xr(k-1),j=Xr(k)C z=zl(i,x)+zl(y,j)-zl(K4-jg*Yi[k]+b3*Yn[k]C nx=y5[(hq+k)Xu]*qN;if(z+nx>qm)qm=z+nx,q4=k,ss=nx D q4<0)M Vi=L a,q4);X9=V b,q4)-1;V6=q4<a?a:b;xl(Vb;zm=V 0.,ss);Ye}Xh ny,u9 P[12],nr P;Xg zq(){Ww Q n=Wv ub[12]J6{if(qo[X4<-1e6 U4 x=qo[X4-jg*v6[u]U t=L 11,n)X n==12&&x<=ub[11])B Vd t&&x>ub[t-1])ub[t]=ub[t-1],u9[v][t]=u9[v][t-1],t--;ub[t]=x;u9[v][t]=u;n=L 12,n+1);}nr[v]=n;}}Xh k7;Xd jp,zj,k8;Xd y6,m1,m2,z9;A array<ll,3>m3[24];Xh q7;Xh n0,k9;Xd y7;A Vf fy Q7;Xh b4,m4;Kc qN,class qG>AL Y0 Zx swing(qN*qS,S x,S y,S W5,S V2){qN t[528];Yk n=x+y,W=32/Vv(qN)J7 zm=[](qN*to,J qN*zp,S n,qN jd)AL{S i=0;qG v Zg;i+W<=n;i+=W){Zy&v,zp+i,Jx;v+=jd;Zy to+i,&v,32)D i<n E n>=W){Zy&v,zp+n-W,Jx;v+=jd;Zy to+n-W,&v,32)Wc for(;i<n;Uv to[i]=zp[i]+jd;}};zm(t,qS,n,0);zm(qS,t+x,y,W5);zm(qS+y,t,x,V2)Q0 un(Hx Qy,S q3 E w.zu){ka(Vb;Z;}Yk a=Vi,x=V6-a,y=Uj-V6,n=x+y,e=a+n,q=L x,y)U*p=R.Vh X q<=4){A Wo id=Ub,7};A J VS is=Ub,7}Jy up=x<=y;Yk l=n-q,zp=up?q:-q,W5=up?0:q,ga=a+(up?l:0),hr=up?a:V6;Yk dO=up?S(Yi[a]W2[V6]):S(Yi[e]W2[V6]),dP=up?S(Yn[a]W7[V6]):S(Yn[e]W7[V6])U wx[4];Z8<q Vt wx[k]=p[hr+k]U*J TO=(S*)Yi+1,*J TP=(S*)Yn+1;O xr=Xb o)AL{Yk k=a+W5+o;Wo in=id<l-o;J VS is2=is<Xm(l-o)J7 n5=Xb*qS,S jd)AL{VI v,w;Zy&v,qS+k+zp,Jx;Zy&w,qS+k,Jx;v=in?v+jd:w;Zy qS+k,&v,Jx;}J7 n6=[&](Xx*qS,S jd)AL{VS v,w;Zy&v,qS+k+zp,16);Zy&w,qS+k,16);v=is2?v+Xm(jd):w;Zy qS+k,&v,16)Wb v;};n5(p,0);n5(TO,dO);n5(TP,dP);n6(w.mi,zp);n6(w.mj,-zp);n6(w.qo,0);}X up)I o=0;o<l;o+=8)xr(o);Ys I o=(l-1)&~7;o>=0;o-=8)xr(o)U uo=TO[ga-1],up2=TP[ga-1];Z8<q Vt{Yk v=wx[k],z=ga+k;J O&f=yt[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.mi[z]=f.e-z;w.mj[z]=z-f.l;w.qo[z]=w.zi[v];}Ua<e Vt Yo[Us]=k Wc{S*z=p+a,t P X x<y){Zy t,z,Y1*x)W8(z,z+x,Y1*y);Zy z+y,t,Y1*x)Wc{Zy t,z+x,Y1*y)W8(z+y,z,Y1*x);Zy z,t,Y1*y);}ll o=Yi[a],r=Yn[a];Ua<e;k Jw v=Us;O&z=yt[v];X7=k;Yi[Va=o+=z.o;Yn[Va=r+=z.p;w.mi[k]=z.e-k;w.mj[k]=k-z.l;w.qo[k]=w.zi[v];}}w.nn(a,e)U bv=Hp;Hp+=q3;if(bv||Hp Q q8=bv?Jl
[a]:0;Ua<e;k+=8){VS u,v,c;Zy&u,w.mi+k,16);Zy&v,w.mj+k,16);Zy&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yu(u,VI);Zy w.qO+k,&d,Jx;}Ua<e Vt Jl[Va=q8+=w.qO[k]X Hp E!bv)fill(Jl+1,Jl+a+1,0)X!bv)fill(Jl+e+1,Jl+N+1,q8);X1 q3)Yd=e+1;k<=N Vt Jl[k]+=q3;}Y9 Vi)s.u1(Vi-1);s.u1(Vi+y-1);s.u1(X9);Uq);}Zw vu{S ya P[16],qj=0;Z5 xx=Zo Zx x0(){W6 Yz(ya[u],16,-1)J6 Ka=0;t<Xs;t Jw v=X6[t]X v>=0)ya[v][t]=u;}}Zw n7{S i,j,k;}U g4(Yc,S g,n7*ht,S rq E!xx||Xs<4)Z 0;Yk u=R[g-1],v=R[g]U m=0,l=0,r=0,k2[4],vm[4],t=qj;O n9=Vp,Jh E i<j?(k<i||k>j):(k>j&&k<i))ht[m++]={i,j,k};}X++qj>=Xs)qj=0;O jd=Vp,S t Q a=K3,b=R[j]U h=i-1,k=j+1;h=V 0,i-zf[a]),k=L N,j+za[b]);n9(i,j,k);n9(i,j,h);};constexpr S wy=2;I z=0;z<Xs;z++){t=(t+1==Xs?0:t+1)U a=ya[v][t],b=X6[t]X a==u||b==v Wi i=a==-1?-1:Yo[a]+1,j=b==-1?-1:Yo[b]X i==-1&&j==-1)B Z5 p=l<wy&&a!=-1&&i!=g+1,q=r<wy&&b!=-1&&j+1!=g;I x=0;x<l;x++)if(k2[x]==a)p=Zo I x=0;x<r;x++)if(vm[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)n9(g,j,i)X p){k2[l++]=a;jd(i,g,t)D q){vm[r++]=b;jd(g,j,t)D l>=wy&&r>=wy)Y2}Z m;}}zw;Zw Tide{S at=2048;Vf g5[32768]U x0(ll c,ll g,ll e)J{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Z5 m5(Ya,Y wz)Q9 Vf(at-g5[x0(Wh+V5,s.Gi+m.p6,s.Ei+Qz)])<=32 Wg x4(Yc){g5[x0(Wh,s.Gi,s.Ei)]=++at;}}vp;Xh va[24][3],b5[24][3];Zw hu{Y zh=0,yb=0,kf,kd,jy,z6=0,rr[Hm,bb[Hm;F rf[Hm,bf[Hm;Zx xv(){zh=0 Wg jo(Yc,Y q1){kf=Ue;kd=W4 C x5 P;X0(v6,N,rr);X0(vn,N,bb);rr[N]=bb[N]=-1e9;Z8<Ui;k++Uh=Xn,v=R[Va;T e=Vl[u];x5[k]=v6[u]+vn[v]-(e&Yv*kf+(e Vg Qr x=Ui-V 1,N/Jx;X2(x5,x5+x,x5+Ui)C h=x5[x]+.035*kd X!z6)z6=h;Ys z6+=.22*(h-z6);yb=V.03*kd,z6);zh=.855;zh*=Xw.958-q1,0.,.16)*6.25;jy=.70*kd;I u=0;u<=N;u++)rf[u]=F(rr[u]-yb),bf[u]=F(bb[u]);}Z1 F gb(S u,S v,Zk e)J{Y z=rr[u]+bb[v]-(e&Yv*kf+(e Vg;Z F(zh*Xw z-yb,0.,jy));}Z1 Y y8(S x,S y,S z,S qS,S qP,S qM,Zk e,Zk f,Zk g,Zk h,Zk i,Zk j)Q9 gb(x,qP,e)+gb(y,qM,f)+gb(z,qS,g)-gb(x,qS,h)-gb(y,qP,i)-gb(z,qM,j);}Z1 Y jd(Ya)J{if(!zh||V8)Z 0.;Yf=X9;S x=a?R[a-Kj,y=R[b-1],z=Ho],qS=R[a],qP=R[b],qM=c+1<N?Ho+Kj;Z y8(x,y,z,qS,qP,qM,qd[x][qP],qd[y][qM],qd[z][qS],Vl[x],Vl[y],Vl[z]);}}z4;Xg uq(Z4){Xz es=29000/(X3*100+Hk);yw=1/es;Y6 sf=Ue*es,rf=2e-6*es,st=z4.zh,li=z4.jy*es;Y8){Y6 a=st?z4.rf[i]*es:0;F b Xi U2 b[j]=st?a+z4.bf[j]*F(es):0;J Zk*q=qd[i]U*o=fv[i];Y6 rs=v6[i]*es;Kb{F v=S(q[j]&Yv*sf-S(q[j]Xk*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;F k=L 32000.f,V 0.f,rs+F(vn[j])*F(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xu)|S(k)<<16;}o[N]=0;}Yz(fv[N],512,0);s.We;}Zw b6{Zw Way{T Xm a,b;Hn hv{Way fm[2];};hv g6 Q7;Zw y9{Xm i,j,x,y;};y9 x4(Ya,S g Q l=Vi,c=V6,h=Uj;S zg=g==l?h:g==c?l:c,g7=g==l?c:g==c?h:l;S a=R[g-1],b=R[g],x=Xr(zg-1),y=Xr(g7)Wb{(Xm)a,(Xm)b,(Xm)x,(Xm)y}Wg wa(y9 u E xd)Uf(u.i,u.j),Uf(u.x,u.y)J7&h=g6[u.i][u.j]U n=2;Jh=0;Vd k<n-1&&(h.fm[k].a!=u.x+2||h.fm[k].b!=u.y+2))k++Zg;k;k--)h.fm[k]=h.fm[k-1];h.fm[0]={(T Xm)(u.x+2),(T Xm)(u.y+2)}Qr fz(Yc,S g,vu::n7*rq,S tc Q a=R[g-1],b=R[g]J7&h=xd?g6[b][a]:g6[a][b]U n=2;I v=0;v<n;v++Ke q=h.fm[v]X!q.a)Y2 S x=q.a-2,y=q.b-2;if(xd)Uf(x,y)U i=x<0?0:Yo[x]+1,j=y<0?N:Yo[y]X i==g||j==g)B O jd=Xb p,S q,Jh E p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;if(k==q||k==p)Z;rq[tc++]={p,q,k};}X j<N)jd(g,j,i);X1 i>0)jd(i,g,j);}Z tc;}}ji;Q8 MSZ=65536;Zw Memo{Zw Cell{Vf xa,hw;F jz;}g8[MSZ];T hx(Ya){T x=R[Vi]*509+R[V6],y=R[X9]*509+R[V6-1];T z=(
Xr(Vi-1)+1)*509+Xr(Uj)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}g9;Yx F m6=1e-5f;Xh jq;Wm km;Q8 ea=5;Wm zx(Hx Qy,Y jz,X5,S q2 E q2==q7)km=false,jq=8;T x0=g9.hx(Vb;O&f0=g9.g8[x0/(65536/MSZ)U1];J Vf eb=x0;F cb=jz;if(f0.xa==eb&&Vf(vp.at-f0.hw)<1024&&jz<=f0.jz+.024*z9)Wn k2=J0;m3[q2]={Wh,s.Gi,s.Ei}J7 no=[]Uu{M}U v=Hu,m,k2,no)X v==w.qt)M un(s,w,m,v);jz-=v*qa;S cd[3]={Vi,Vi+Uj-V6,Uj}U g=-1;Y ec=1e5;O wb=Xb k E k<=0||k>=N)Z;S x=R[k-1],y=Xn;Zk e=Vl[x]C z=(e&Yv*Ue-Hk*((e Xk*Ug)-v6[x]-vn[y]X z<ec)g=k,ec=z;}H t=0;t<3;t Jw k=cd[t];wb(k);va[q2][t]=Xr(k-1);b5[q2][t]=Xr(k);}Yd=q2+1;k<=q7 Vt Qh<3;j Jw x=va[k][j]X x>=0&&Xr(Yo[x]+1)==b5[k][j])wb(Yo[x]+1)D g>0 Uh=R[g-1],v=R[g]U jy=L K2,m4)U n=L ny,nr[v])C qm=q2?-zj:0.,m7=Wv ed=q2?-zj-m1*z9:0.;Y f4=q2?m2*z9:0.;qu pk,pl;S ee=N,ef=N Jy ce=q2&&!km;Y vb=0.;S ur=jy+n;S m8=ur?b4:0;__builtin_prefetch(xd?&ji.g6[v][u]:&ji.g6[X4);vu::n7 x7[64]U tc=zw.g4(s,g,x7,ea);tc=ji.fz(s,g,x7,tc);Ym)Xh ci[136],cj[136],ck[136]U ns=0;Yk*qJ=R.Vh,*qI=Yo.Vh;J r7*TO=Yi,*TP=Yn;Ka=tc;t--;Ke&o=x7[t]X o.i==o.j||o.i==o.j+1)B ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k D m8 Q pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]H z0=0;z0<ur;z0 Jw z=jy==n?(z0>>1)+((z0&1)?jy:0):z0,i=g,j=g;if(z<jy)j=qI[v5[u*24+z]Xu];Ys i=qI[u9[v][z-jy]]+1 Jy in=i>j;Yk a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U5 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Ka=0,z=0,j9=1;t<m8;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-j9);ck[ns+1]=L h1[z],k1[z]+j9);ns+=use[z]X++z==ur)z=0,++j9;}}Lb]=ck[t]=1,cj[t]=2;Y6 sf=yw,cf=qf*qw,pf=qa,rm=jz;Yk*lk=s.lw,*jn=fv[0];Y6 cw=q2?y6*sf:0,cc=f4;O cg=[](VI x)AL{Z Yu(x,VF);}J7 m9=[Kw,q-(q>0?(VI){}+1:(VI){}))Wb q==0?(VI){}+N:x;}J7 yd=[Kw,q+(q==N))Wb q==N?(VI){}+N:x;};Ym)J8 wc[136],eg[136];A T Wt z7[17];Y6 ec=F(ed)-m6;{S ye Yr H3+t),f5=qF<qK?qF:qK,gc=qF+qK-f5,qE=f5<K?f5:K,qO=gc>K?gc:K,qM=qF+qK+K-qE-qO;VI ok=(K!=f5)&(K!=gc)&~((qE==Vi)&(qO==Uj)&(qM==cd[1])J5!w.zu)ok&=(f6(w.mj,qE)+qO-qM<=8)&(f6(w.mi,qM)+qM-qE<=8)Zg T f=we(ok);f;Hz q=t+Vk(f);Yk x=ci[q],y=cj[q],z=ck[q];ci[ye]=x;cj[ye]=y;ck[ye++]=z;}}ns=ye;Lb]=ck[t]=1,cj[t]=2;}I H3+t),f5=qF<qK?qF:qK,gc=qF+qK-f5,qE=f5<K?f5:K,qO=gc>K?gc:K,ok=K!=f5;Wo x1=m9(qF),y1=yd(qF),x2=m9(qK),y2=yd(qK),x3=m9(K),y3=yd(K);Wo f1=qx(jn,(x1<<9)+y2),f2=qx(jn,(x2<<9)+y3),f3=qx(jn,(x3<<9)+y1);Wo f=(f1<<16 U1)+(f2<<16 U1)+(f3<<16 U1)-qx(lk,x1)-qx(lk,x2)-qx(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=cg(o U1)*cw;*Yj(eg+t)=cr<cc?cr:(VF){}+cc;Wo po=qx(TO,qF),pp=qx(TP,qF);VF hy=rm+cg(f)*sf-(cg(qx(TO,K)-po)*cg(qx(TP,qK)-pp)-cg(qx(TP,K)-pp)*cg(qx(TO,qK)-po))*cf;if(Hp)hy+=pf*cg(qx(Jl,qO)-qx(Jl,qE));*Yj(wc+t)=hy;z7[t>>3]=we(ok&(hy>ec));}Zw hz{F xa;S q,p;}yf[136]U nl=0;O ta=Xb q,qu&h)H4[q],k=ck[q],a=L K4,b=V K4;h.a=L a,k);h.c=V b,k);h.b=a+b+k-h.a-h.c;h.c--;}J7 b7=Xb q,qu&h,Zk*e,Y&vc)H4[q],k=ck[q],xi=i?qJ[i-Kj,yi=i<N?qJ[i]:N,xj=j?qJ[j-Kj,yj=qJ[j],xk=k?qJ[k-Kj,yk=k<N?qJ[k]:N;J ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zk qS=e[0]+e[1]+e[2],qA=Vl[xi]+Vl[xj]+Vl[xk];h.p6=S(qS&Yv-S(qA&Yv;h.p7=S(qS Xk-S(qA Xk;vc=z4.zh?z4.y8(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vl[xi],Vl[xj],Vl[xk]):0.;}J7 pn=[&](J qu&h){array<ll,3>xa{Wh+h.dC,s.Gi+h.p6,s.Ei+h.p7}H x=q2;x<=q7;x++)if(m3[x]==xa)Ye M}H Qt for(T f=z7[t>>3];f;Hz q=t+Vk(f);qu h;ta(q,h);Yk p=w.zu?0:w.pg(h.a,h.b,h.c+1)X p==w.qt)B Y6 v=wc[q]-pf*p;if(v
<=ec)B Yk d=p-w.zg(h)X v>-m6){Zk e[3]C vc;b7(q,h,e,vc)C wz=Lc-qa*d;if(wz>0 E pn(h)||vp.m5(s,h,wz)||!qk(s,h))B O b8=ji.x4(s,h,g)X q2&&jq){--jq;if(zx(s,w,h,d*qa,Wz(b8);Ye}}ji.wa(b8);un(s,w,h,d);Ye}Y9 q2)yf[nl++]={v+eg[q],q,0};}I xm=ce?2:1;nl;Q x Yr i=1;i<nl;Uv if(yf[i].xa>yf[x].xa)x=i;J hz l=yf[x];yf[x]=yf[--nl]X l.xa<=F(-zj))Y2 qu h;ta(l.q,h)U u=qJ[h.a],y=qJ[h.c]X!l.p&&Vf(n0-fy[u][y])<k9){yf[nl++]={l.xa-F(y7*z9),l.q,1};B Y9!qk(s,h))B Zk e[3]C vc;b7(l.q,h,e,vc)X pn(h)||(pk.b&&h.a==pk.a&&h.b==pk.b&&h.c==pk.c)U4 f7=Lc;if(f7<-1e9)B if(!pk.b)pk=h,m7=f7,ee=u,ef=y;Ys pl=h,vb=f7 X!--xm)Y2 Y9 pk.b){b6::y9 fm=ji.x4(s,pk,g)X zx(s,w,pk,m7,Wz(fm);Ye}fy[ee][ef]=n0;if(pl.b&&!km){km=true;b6::y9 fm=ji.x4(s,pl,g)X zx(s,w,pl,vb,Wz(fm);Ye}}}}qu ch;ch.a=Vi;ch.c=X9;ch.b=cd[1];ch.dC=-V5;ch.p6=-m.p6;ch.p7=-Qz;un(s,w,ch,-v);f0={eb,Vf(vp.at),cb};M}Zw tb{S pn=0,n P,zo P;Zx jo(Yc){++pn Xj Uh=Xn,v=Xr(k+1)X n[u]&&zo[u]==v)n[u]++;Ys n[u]=1,zo[u]=v;}}Y zh Yt Q9 n[a]&&zo[a]==b?Jk Y(n[a])/V pn,1)):0.;}}xn;Zw wf{using b9=Zm;Q8 qQ=3841,qL=8192,K=12288,qK=4096;Zw Arc{Xm v,kc;Hn db{S h0,qr;Y wc;Hn h2{b9 xa;S td;ll yg;b9 rt;Hn Map{h2 vv[qQ+1]U ql=Jj jb[qL]={};Xx W5[4][qK],qr[4][qQ+1];Zx xv(){ql=0;Ut(jb,0,Vv(jb));Ut(W5,0,Vv W5)Qr qj(b9 x){T g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vd jb[g]&&vv[jb[g]].xa!=x)g=(g+1)&(qL-1)Wb g Qr jd(b9 x,b9 rt=0 Q&i=jb[qj(x)]X!i){i=++ql;vv[i]={x,-1,0,rt}H b=0;b<4;b++Ke&w=W5[b][(rt>>(b*12))&(qK-1)];qr[b][i]=w;w=i;}}Z i;}}te[2];db eh[2][K];Arc tf P[K];Xx p[qQ]P;b9 xa Xi,w4[qQ],eb P,tj[qQ]U n=Jj size=3840;Y q8=0.283,qr=q8;wf(){RNG r(93979)H z=0;z<512;z++){xa[z]=(Kf&~511ull)|z;if(z<505)eb[z]=Kf&~(b9(qK-1)<<((z&3)*12));}}Zx ng(Yc,Y q1 E q1<qr||n>=size||n>=qQ-1)Z;X0(R.Vh,N,p K1);qr+=(.985-q8)/size Wg us(Z4,Y jw,S yh=0,Y qf=1.){X0(R.Vh,N,p[n])U r=n+1-yh;Yz(w4,r,0);Yz(tj,r,0);Map*x=te,*y=te+1;db*u=eh[0],*v=eh[1];x->xv();x->vv[x->jd(0)].td=0;u[0]={N,-1,0}C kf=X3*Ug;Y qm=1e-12;S end=-1,h3=-1;Y zm=0;O w=[&]Yt{Zk h=qd[a][b]Wb(h&Yv*kf-(h Vg;}U by[qQ]Xj E!(k&3)&&Xe>jw)Y2 y->xv()H j=0;j<r;j Jw v=p[j+yh][k];w4[j]^=xa[v];tj[j]^=eb[v];by[j]=y->jd(w4[j],tj[j])Qr q=Jj bw=Xn,yx=k?R[k-Kj;zm+=w(yx,bw)W2[k]*x6[bw]*qw*qf;I h=1;h<=x->ql;h++){h2&zp=x->vv[h]X zp.td<0)B I b=0;b<4;b++)Ka=y->W5[b][(zp.rt>>(12*b))&(qK-1)];t;t=y->qr[b][t]){b9 q3=zp.xa^y->vv[t].xa;S z=q3&511 X(z&3)!=b||z>=N||q3!=xa[z]||lo[z]>k||hi[z]<k U4 f7=-1e30;S arg Yr i=zp.td;i>=0;i=u[i].qr Wu f=u[i].wc+w(u[i].h0,z)X f>f7)f7=f,arg=i;}f7-=zp.yg*x6[z]*qw*qf;h2&to=y->vv[t];to.yg=zp.yg+qR[z]X q>=K)B tf[k][q]={(Xm)z,(Xm)arg};v[q]={z,to.td,f7};to.td=q;if(t==by[r-1]Q zo=k+1<N?R[Va:N;Y f=f7-zm+w(z,zo)-w(bw,zo)X f>qm)qm=f,end=k,h3=q;}++q;}Y9!q)Y2 Uf(Qe;Uf(x,y)D end<0)Z;O ps=R;Yd=end;k>=0;k--Ke a=tf[k][h3];h3=a.kc;ps[k]=a.v D zy(ps)&&d7(ps)>s.qD()+1e-12 E jt(ps)<=qP)s.xv(ps),U0 X1 qf<2.5&&Xe<jw)us(s,jw,yh,qf==1.?1.5:2.5);}}};A wf fn;Zw Flow{Zm wg P[8]={};Xx kc P={},k3 P={}U wh=Wv un=1.,h4=1.,ut=1.,uu=-1.;Zx pw(Yc,Y qs Q h5=0,jd=0,ei=0 Xj Uh=Xn,v=k==Ui?N:R[Va;Zm&jb=wg[u][v/64],h=Jg(v&63);h5+=v!=kc[u];jd+=!(jb&h);jb|=h;ei+=L 12,abs(k3[u]-k));k3[u]=k;kc[u]=v D++wh==1)Z;Y z=h5+.03*N;un+=.2*Q6(h5)/N-un);h4+=.2*(jd/z-h4)C tk=Xw ei/(9.*z)-(1.23-.46*qs),-.55,.55);ut=exp(0.5625*tk)C cl=h4;if(uu<0&&qs<jp&&qs>=.18&&cl<0.07){uu=qs;jp=qs;}}}vq;Zw tl{S yl=1,cm=12,ej=5;S ek=2048,uh=5;Y w0=.35,q8=.28;Zw tn{ll zb;Y xa;S w9,wz,em,q3;Hn h6{tn a[16]U n,cn;Zx ga
(tn q Q j=n++;Vd j&&a[j-1].xa<q.xa)a[j]=a[j-1],--j;a[j]=q;}Hn f8{qu m;S h7=0,q3=Wv zl=0,xa=0;};Xd cp(Y amp,T uf,S u,Ko amp*y5[((uf^T(u*509+v))*0x9e3779b9u)U1];}Z5 cq(Yc,J qb&w,S h,X5,Y z8,Y f9,T uf,f8&ps){h6 xm[41],zs[41]U wi[2]={};Xz kf=X3*Ug Jy dd=js+s.G>=1.;Yk f=R[h-1],t=R[h];T z6=qd[f][t]H q9=0;q9<2;q9 Jw n=q9?N-h:h;O ct=q9?zs:xm;I vd=0;vd<=L n-1,cm);vd Jw i=q9?h+vd:h-vd;S u=q9?Vj]:K3 X V9(u,h-1+q9)>8||(!vd&&yl==2))B O&q=ct[wi[q9]];q.n=0;q.cn=u X!vd)q.ga({0,0,h,0,0,0});Ys I j6=1;j6<=L n-vd,ej);j6 Jw c=q9?i+j6:i-j6;qu m;Vi=q9?h:c;V6=i;X9=(q9?c:h)-1 X!qk(Vb)Y2 S q3=Hu,m,J0,[]Uu{M}J5 q3==w.qt Wi p=c?Ho-Kj,d=c<N?Ho]:N;T k2=qd[p][d]+qd[K3][Vj]];T xz=q9?qd[p][t]+qd[K3][d]:qd[p][Vj]]+qd[f][d]U g=S(xz&Yv-S(k2&Yv,r=S(xz Xk-S(k2 Xk;ll df=(Yi[Uj]W2 Qf*(Yn[i]W7[Vi])-(Yn[Uj]W7 Qf*(Yi[i]W2[Vi]);q.ga({df,g*kf-r*.000002-df*qf*qw-q3*qa,c,g,r,q3})D q.n)++wi[q9];}}I a=0;a<wi[0];a++)I b=0;b<wi[1];b++Ke&x=xm[a]J7&y=zs[b]U u=x.cn,v=y.cn X(u==f&&v==t)||(yl==3&&u!=f&&v!=t))B T e=Kd U g=S(e&Yv-S(z6&Yv,r=S(e Xk-S(z6 Xk C tq=g*kf-r*.000002+z8;Y ts=cp(f9,uf,Qe C ve=Qu;Z7<x.n;Uv{O&l=x.a[i]X dd&&l.xa+y.a[0].xa<ve)Y2 Qh<y.n;j++Ke&z=y.a[j]X dd&&l.xa+z.xa<ve)Y2 qu m;Vi=l.w9;X9=z.w9-1;V6=Wq+1;m.j=X7;m.p6=g+l.wz+z.wz;Qz=r+l.em+z.em;V5=l.zb+z.zb;S q3=l.q3+z.q3;Y d=Wk-qa*q3;if(d+z8<=0 U4 qy=d+z8+ts;if(qy>ps.xa)ps={m,h,q3,d,qy},ve=Qu;}}}Z ps.h7!=0;}Xg dh(Hx f8&ps Ke&m=ps.m;S h=ps.h7;O b=R.Zz X V6<h)rotate(b+Vi,b+V6,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uj);K6;Uq);w.jo(s,m,ps.q3);}Z5 en(Un Q h=1+Xf(Ui)X xe&&Xf(8)<uh)h=L Ui,Yo[Qs]+1);f8 a;T uf=Kf X!cq(s,w,h,Ur,k6[uf&4095]/z3,w0/z3,uf,a))M dh(s,w,a)X!Hp)U0 Ye}};Xg jj(Yc){I a=0;a<N;++a){yy[a]=-1e9;I c:q6[a])yy[a]=V yy[a],sv(a,c)Vw(a,c)-kx*vn[c]);}}Xg cu(Z4,qb&w,T qe){xd=!xd;Uf(qR,x6);Uf(kn,xu);Uf(kq,kh);reverse(p8.Zz,p8.W9);Y8 Q l=lo[i];lo[i]=Ui-hi[i];hi[i]=Ui-l;yt[i]={S(qR Qf,Qq};Uf(v6[i],vn Qf;xc[i]Yr j=0;j<i;j++){Uf(SR[i*N+j],SR[j*N+i]);Uf(jh[Vo,jh[j]Qf;Uf(br[Vo,br[j]Qf;Uf(qo[Vo,qo[j]Qf;Uf(fy[Vo,fy[j]Qf;}}Ka=0;t<Xs;t Jw a P;Yz(a,N,-1)J6{S v=X6[t]X v>=0)a[v]=u;}W6 X6[t]=a[u];}qg.vs()J7 eo=[&](qc&x){reverse(x.p.Zz,x.p.W9);x.We;};Uf(za,zf)X xn.pn){tb me{};me.pn=xn.pn;Yz(me.zo,N,-1 Vr a Jw b=xn.zo[a]X b>=0)me.zo[b]=a,me.n[b]=xn.n[a];}xn=me D vq.wh Q k2 P;Yz(k2,N,N Vr a++){k2[vq.kc[a]]=a;vq.k3[a]=Ui-vq.k3[a];}X0(k2,N,vq.kc Vr a++){vq.wg[a][N/64]&=~(Jg(N%64))H b=0;b<a;b++Ke&x=vq.wg[a][b/64]J7&y=vq.wg[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jg(b%64),y^=Jg(a%64);}}}eo(s);eo(jc);w.xv(s)Xj)Jl[Va=Jl[k]+w.qO[k];Z7<fn.n;Uv reverse(fn.p[i],fn.p[i]+N)U dj P,dk P;W6{S a=Qd,b=Wj H v:kn[u])a=V a,X7+1)H U7)b=L b,X7-1);dj[u]=a;dk[u]=b;}Xz y8=.47,dis=.65,zb=.72;W6 Ww)if(qo[X4>-100. Q i=Wq,j=X7;O wj=Xb a,Jh,S d Q q4=k-(d<k)C pg=Y((Yi[k]W2[d])*x6[a]-(Yn[k]W7[d])*qR[a])*qw;S j9=V 0,V dj[a]-q4,q4-dk[a]))Wb zb*Xw pg,-.4*z9,2.*z9)+dis*z9*Jk.24*j9);}C hn=L wj(u,j,i),wj(v,i+1,j));qo[X4=sv(Qe*X3-Hk*rv(Qe-.075*br[X4-y8*(hn+z9*.55*abs(i-j)/N);}jv(Ld);s.We;jc.We;jj(s);kz(s);}Q8 vw=32,wk=5;Yx Y w1=.29,tt=1.3;Wm h8(Un Uh=Xf(N)X xe&&Xf(3)Jv)u=Qs U Hf(Xf(3)Jv&&nr[u]){v=u;u=Wa,5))]Qr b=Wq+1,c=X7 X b+2>c)Wn l=L b,1+Xf(wk)),q=L N-c,1+Xf(wk)J5 Xf(2))l=zf[u]X Xf(2))q=za[v]U a=b-l,d=c+q;if(a<0||d>N)Wn fk=V{b+1,Qd-4,Wd-5}),fl=L{c-1,Wj+6,U6+5}J5 fl<fk)M ll qE=Wr,qC=Yi[d]W2[c],qJ=Ws,qI=Yn[d]W7[c]U Vc[d-1],i=a?R[a-Kj,j=d==N?N:R[d],f=R[b],t=Ho-1];T jd=qd[i][f]+qd[t][j
]+Kd;T sub=Vl[i]+Vl[u]+Vl[t]+Vl[y]C uj=tt/z3;Y qm=0;tl::f8 ps;I h=fk;h<=fl;h Jw k=R[h-1],z=R[h];T qS=jd+qd[k][x]+qd[y][z],B0=sub+Vl[k];qu m;Vi=a;V6=b;m.j=c;X9=d-1;m.p6=S(qS&Yv-S(B0&Yv;Qz=S(qS Xk-S(B0 Xk;V5=(Yi[h]W2[b])*qJ-(Yn[h]W7[b])*qE+(Yn[c]W7[h])*qC-(Yi[c]W2[h])*qI;Y vb=k6[Kf&4095]*uj;Y ru=m.p6*X3*Ug-Qz*2.e-6-V5*qf*qw+vb;if(ru+qa*J0<=qm)B qu p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;O no=[]Uu{M}U xm=Hu,p,w.zg(p),no)X xm==w.qt Wi zs=Hu,p2,w.zg(p2),no)X zs==w.qt U4 q3=Wk+vb-qa*(xm+zs)X q3<=qm||!qk(s,p)||!qk(s,p2))B qm=q3;ps={m,h,xm+zs,q3,q3}D!ps.h7)M tl::dh(s,w,ps)X!Hp)U0 Ye}Zw Drift{Xm h9[32]P;S at=Wv tu=-1;Y pw(Yc,S n,Y ba,S ju,Y vf,Y jg Q vx=0,x0=at++%n;Y8 Uh=Vj],v=Xr(i+1);vx+=h9[x0][u]!=v;h9[x0][u]=v D at<=n)Z 1.;Y vy=(vx+.05*N)/(ju+.05*N)C bw=(N*(1.-exp(-vf*8192*n*.46/N))+.05*N)/(ba+.05*N)C rel=Xw vy/bw,.35,2.5)X tu<0)tu=rel;tu+=.17*(rel-tu)Wb pow(tu,jg);}}tv;Zw Purse{Y c P,p P,ep P,bb P;Zx xz(){X0(v6,N,ep);X0(vn,N,bb);X0(v6,N,c);X0(vn,N,p)Wg tw(){X0(ep,N,v6);X0(bb,N,vn)Wg cv(Yc Wu xr=.05;Y uk=.92;Y kg=.1;I i=1;i<N;i++Uh=K3,v=Vj];T q=Kd C cx=(q&Yv*Ue-(q Vg;Y gf=cx-c[u]-p[v]C d=xr*Xw gf,-z9,z9)C r=.5;c[u]+=r*d+kg*xr*(ep[u]-c[u]);p[v]+=(1.-r)*d+kg*xr*(bb[v]-p[v])Ji y=0;Y8){v6[i]=ep[i]+uk*(c[i]-ep Qf+y*.5;vn[i]=bb[i]+uk*(p[i]-bb Qf+y*.5;}}}vg;Zw sb{Y vh=-0.9926;Z5 cy(Ya,Y ru,Y z8,Y q1,Xy ym,Z5 se,J qb&w,Y qa E ru+z8<ym-1.78*z9)M O x5=Hg q=qd[x][y]Kx/z9;};Yf=Uj;Y d0=x5(a-1,b),d1=x5(b-1,c),d2=x5(c-1,a)C h=V{d0,d1,d2}),g=d0+d1+d2-h-L{d0,d1,d2})C q=(ru+z8)/z9;Y xa=(0.37025)*(1.)+(0.1487)*(q1)+(1.2146)*(1./(z3*z9))+(0.09235)*(Jk z8/z9))+(0.4611)*(L 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xw V5*qf*qw/z9,-1.,1.))+(-0.46725)*Q6(q1>=jp))J7 wx=Hg q=Vl[x]Kx/z9;}C p0=wx(a-1,a),p1=wx(b-1,b),p2=wx(c-1,c);xa+=(1.4348)*(V{p0,p1,p2}));xa-=(0.273175)+.9926;Z5 tx=xa>=vh;vh=Xw vh+.0022*(tx-(.72*(.45+q1))*se),-6.,2.)Wb tx;}}bc;Zw rx{Q8 je=8;S at P,yo=0,n=0,va P;qc ww;qb bd;Zx jr(S u E u>=0&&at[u]!=yo)at[u]=yo,va K1=u Wg cz(V7&r){++yo;n=0;jr(xe&&!(je&Jx?Qs:Xf(N))U ur=L N,je&1?8:je&2?55:20)X je&4 Q l=Xw Yo[va[0]]-Xf(ur),0,N-ur)H j=l;j<l+ur;j++)jr(R[j])Wb;}Ka=0;n<ur&&t<n;t++Uh=va[t],a=Wq,v=Xr(a+1)X je&8){jr(v);jr(Xr(a-1));}Qh<3;j++E K2 Q y=v5[24*u+Xf(L 6,K2))]Xu;jr(Xr(Yo[y]-1))D v>=0&&nr[v])jr(Wa,6))])D Xs Q y=X6[Xf(Xs)]X y>=0)jr(Xr(Yo[y]-1));}}}Z5 kj(V7&r,Qy Uh=va[Xf(n)],i=Wq+1,j;if(i<N&&nr[Vj]]&&Xf(2)Q v=Vj];j=i;i=Yo[Wa,7))]]+1 Wc{S Hf(Xs&&Xf(6)Jv)v=X6[Xf(Xs)U9 j=X7 D i==j||i==j+1)M Z5 q9=Xf(2)U j6=Xf(2)?1:Xf(2)?1+Xf(5):q9?za[R[j]]:zf[K3]X i<j){Vi=q9?i:V 0,i-j6);V6=q9?j:i;X9=(q9?L j+j6,N):j)-1 Wc{Vi=j;V6=q9?L i-1,j+j6):V j+1,i-j6);X9=i-1 D V6==Vi||V6>X9)M xl(Vb;Ye}S fx(Un,Y z5){cz(s,r)U ty=je&16?256:je&64?4096:1024;S wl=0,py=0;ww=s;bd=w;O jh=[&](){Z s.qD()-qa*Hp-(qf-1.)*Wh*qw;}C Q3=jh()C k2=zj;Z8<ty;++k E!(k&255)&&Xe>z5)Y2 Y t=(je&128?.95:je&256?2.85:1.78)/z3;t*=V.12,1.-Y(k)/ty);qu m X!kj(s,r,m)Wi zg=J0 C xp=Wk C jz=xp+k6[Kf&4095]*t X!(je&512))jz+=z4.jd(Vb X jz+zg*qa<=-(je&1024?.6:.28)*z9||!qk(Vb Wi d=Hu,m,zg,[]Uu{M}J5 d==w.qt)B if(jz>d*qa E vp.m5(s,m,jz-qa*d))B un(s,w,m,d)Wc{zj=t*k8;q7=k7 X!zx(s,w,m,jz,Ur,q7))B}++wl;Hw X!Hp)qp(s)C q=jh(J5 q>Q3){ww=s;bd=w;py=wl;Q3=q;}Y9!(je&2048)||!wl){s=ww;w=bd Wc py=wl;zj=k2;if(py){Hw;}Z!!py;}}j2;Xd tz=.5;Xg c2(Z4,RNG&zk,Y z5,Y w0=Up,Y mu0=Hj E w0>.5&&N>=50)jl(Up/V Up,js+s.G));vg.xz();z4.xv()C vi=.12;Xz er
=0.11,t1=1,t2=0.982,CH=0.059,sg=.058;Yk yl=1,ke=4,uh=6;Xz c3=1.82,w2=.35,si=0.747;gw=2;gx=.6;Y qq=1./v3;x8=29000/(qq*100+Hk);U8){xc[i]Yr Z0++j)jh[Vo=S(x8*(qq*sv(K4-Hk*rv(K4));}x8*=qw;Xz ye=0.874,mw=1.4,rho=.27,c4=.05;Y tu=-1;S uv P;Y8)uv[Vj]]=Xr(i+1)U t3=8;Yk et=256;bx=1.18;vt=1;g3=7;bz=5;if(N>=50)for(Y&d:y5 Wu u=(Vn(1048576)+.5)/1048576.;d=-log(-log(u));}y6=.82;m1=.34;m2=.7;z9=W4;k7=12;k8=1.63;b4=30;m4=5;jp=.039;Xz c5=0.76,eu=1,bg=1.5;Yk mf=8;y7=.30;k9=3;Xz ew=2.52;ny=m4;if(ny&&N>=50)zq()C qs=0;Xz sj=ew*1.875,dm=.018;Yk ex=7;um=4;ph=6;mt=4;mv=ho;Z7<4096;Uv k6[i]=-log((i+.5)/4096.);gl=13;v7=4;mr=2;ho=6;ms=6;gm=1.5;yx=.06;gp=.05 Jy t4=N>=20,qz=w0>0.5;if(qz){Xs=qg.qj=0;Yz(za,N,1);Yz(zf,N,1)Ji z2=0.001+38.0*L 0.01,X3)C T0=t4?z2*(qz?0.38:0.135):w0*u6(s,zk,1)C sm=t4?z2*0.055:T0*1e-4;Y z3=Up/T0,sn=Hj;long zo=Wv q8=Xe X w0>.5)q8-=tz/(1-tz)*(z5-q8)C c6=Up/V 1e-9,z5-q8);U0 long zn=0,q5=0;qb xt;qc ey;Y t5=Yl;S ez=0 Zg J O&jb:xu)ez+=S(jb Y7);J T qe=N<50?0u:(4*ez<N?6:13);Yk fq=15-yl;if(qe)mp(qe),uq(s);R.reserve(N+16);Z5 j3=Qa&&Wh<=qP;if(j3){Yz(xt.zi,N,4);xt.xv(s);xt.zu=true;W6 if(Qd||Wj!=Ui)xt.zu=Zo}Y pz=Up;S zr=0;Xz e0=(Qa)?jx(s):Hj;Y qa=Hj,qf=Up;O j4=[&](){j3=Zo if(!Wp)Z;O p=v2(R)X zy(p)&&jt(p)<=qP)s.xv(p);Ys s=jc;Wp=0;U0}U p3=0,so=0,e1=Wv vz=.625;Y wm=.385;constexpr Y sp=.92,t6=1.1,t7=.28;constexpr S bh=15;RNG yp(zk.s^0xd6b88aa9476ULL);A tl bi;RNG t8(zk.s^0xabb195c18ULL)Zg;;q5++E(q5&255)Jv Wu t=Xe;n0=1+k9+S(q5>>10)X t>z5)Y2 Y q1=(t-q8)*c6;qs=q1;k7=q1<.44?12:12;t3=q1<.42?10:11;mr=3+(q1<.45?-1:1)*1;if(j3&&q1>=wm&&q1<.956&&!(q5&16383)){wm+=.25;vi=q1;vg.tw();cu(s,xt,qe);zw.x0();vg.xz();t5=-1e20;O t9=[](O jb Q kc P;Yz(kc,N,-1);Y8)if(jb[i]>=0)kc[jb[i]]=i;X0(kc,N,jb);};t9(uv);Z8<L bh,tv.at)Vt t9(tv.h9[k])D j3&&q1>=vi){vi=q1+.052;if(q1>=.12&&q1<.959)z4.jo(s,q1);Ys z4.zh=0.;uq(s)D j3&&j2.je&&q1>(j2.je&4096?.58:.12)&&q1<.958&&!(q5&(j2.je&8192?4095:j2.je&16384?32767:16383))){zn+=j2.fx(s,xt,yp,z3,Ur,z5)D j3&&q1>=w1&&!(q5&(vw-1)))Qh<V 1,256/vw);j++)zn+=h8(s,xt,zk,z3,Ur)X j3&&bi.yl&&q1>=bi.q8&&q1<.982&&!(q5&(bi.ek-1))&&bi.en(s,xt,t8,z3,Ur))++zn;if(Qa&&q1>=.08+xn.pn*.15)xn.jo(s)X Qa&&!(q5&16383))vq.pw(s,q1)X Qa E!fn.n&&q1>=fn.qr){vg.tw();jl(X3);jv(Ld);vg.xz();}fn.ng(s,q1)D Qa&&q1>=vz&&q1<.975&&!Jp){vz+=.085;qc b=jc;Y f=kb;fn.us(b,z5,V 0,fn.n-960)J5 kb>f+1e-12&&kb-s.qD()+qa*Wp>(qf-1)*(jc.zb-Wh)*qw){s=jc;s.We X j3){Wp=0;xt.xv(s);}}Y9 N>=20&&(q5&16383)Jv E!q5||(q5&Xp==0)jj(s);kz(s)D qe E q1>=.03 E!(q5&4095))vg.cv(s)D K5)j8(s,zk)X qz&&(q5&4095)Jv Wu f=s.qD()-qa*Wp;if(f>t5){ey=s;t5=f D(q5&(zw.xx?32767:Xp)Jv E zw.xx&&Xs==16 E!(p3%8))qg.qj=12+e1++%4;X1!(p3%2))qg.qj=6+so++%6;Ys qg.qj=p3/2%6;}p3++;qg.ng(ey,t5);zw.x0();t5=Yl;}Y9(q5&511)Jv Uh=U5 q5>>8)%N);ml(s,u);ml(s,(u+1)%N);ul(s,u);ul(s,(u+1)%N);mo(u,qe);mo((u+1)%N,qe)D qz)qf=Up+w2*e0*V Hj,Up-q1/si);X1 mu0>Hj)qf=Up+mu0*V Hj,Up-1.2*q1)D j3 Wu u=q1/t2;if(u>=Up)j4();Ys{if(q5&&!Wp)++zr;if(q5&&K5){pz=Xw pz*exp(.10*(CH*.18-zr/32.0)),.04,4.0);zr=0 X!xt.zu&&(q5 Xu)Jv)xt.nq(s);}qa=z2*.075*.25*pz*pow(2.0/.075,u*u);}Y9 t4&&q5&&K5 Wu sq=(zn-zo)/8192.0;Y e2=qe&&qz?sg:0.01;Y vf=c3*(qe?1.2:Up)*(qz?0.019:0.003)*pow(e2,q1*(1+er*(1-q1))*t1)U p4=0;Y8 Q&h=uv[Vj]],v=Xr(i+1);p4+=h!=v;h=v Ji ba=N*(1-exp(-mw*vf*8192/N))C vy=p4/(ba+.02)X Qa){vy*=vq.ut;if(q1>=t7)vy*=t6*tv.pw(s,bh,ba,p4,vf,sp)D tu<0)tu=vy;tu+=(vy-tu)*rho;Y xr=Xw-c4*log(.025+ye*tu+(1-ye)*sq/(vf+1e-6)),-.06,.06
);sn=Xw sn+xr,-1.8,Up);zo=zn;}z3=Up/(T0*pow(sm/T0,q1)*exp(sn));}zj=k8/z3;qu m;Y zm=-1;if(qe&&q5%et==0 E!m0(Qi,z3,qf,j3?qa:0,zm))B}X1 qe&&(zk.s>>60)<(T)yl E!((zk.s&7)?gy(Qi,ke,uh):hg(Qi,ke,uh)))B}X1 qe&&U5 zk.s>>60))<yl+fq E Uu(zk.s>>48&15)<t3 E!fan(Qi,z3,Ur*L 10,Wp),zm))B}X1!gv(Qi))B}X1!kj(Qi,qe)U4 d=Wk X j3){d+=z4.jd(Vb U k2=xt.zg(m)C z8=Je;O fa=[&]Q6 ym E V8||qs<dm)Z;Y uw=z8*(ew+qs*qs*sj)X qs>=jp+.01&&d+uw<=ym&&U5 zk.s>>34)&15)<mf E d+uw+bg*z9<=ym&&d+z8+1.78*z9<=ym)Z;O x5=[&]Yw E a<0||b>=N)Z 0.;S Vc[b];Zk e=qd[x][y]Wb Js(e&Yv*Ue+(e Vg;}C rq=V{x5(Vi-1,V6),x5(X9,Vi),x5(V6-1,Uj)});uw=eu*uw+c5*rq D bc.cy(s,m,d,z8,qs,z3,qf,ym,d+uw>ym,xt,qa)&&qk(Vb){q7=qs>=jp?k7:0;if(zx(s,xt,m,d+z8,Ur,q7)){Hw;++zn X!Wp)U0}}}X d+z8+qa*k2<=0){fa(0);B}O xy=Xb x){Z d+z8<=qa*x;}U q3=xt.xp(s,m,k2,xy)X q3==qb::qt||xy(q3)E!V8&&qs>=dm Q z0=R[Vi],z1=R[V6]U pay=xt.zu?0:xt.qo[Vi]*xt.qv(z0,Vi+Uj-V6)+xt.qo[V6]*xt.qv(z1,Vi);fa(qa*(pay-k2));}B}if(vp.m5(s,m,d+z8-qa*q3))B if(!(V8==2?ui(Vb:V8?xw(Vb:qk(Vb)E!V8&&S(zk.s>>50&15)<ex&&hp(s,m,xt,z8,Ur,zk)){zn++X!Wp)U0}B Y9!V8){Z5 e3=Zo if(qs>=jp&&qs<=.953&&d<qa*q3){q7=k7;e3=zx(s,xt,m,qa*q3,Ur,q7)D!e3)un(s,xt,m,q3)Wc{ka(Vb;xt.jo(s,m,q3);}Hw Wc{if(d<0&&d+(Je)<=0)B if(!pd(Vb)B ka(Vb;}zn++X!Wp&&(d>0||j3||qf!=Up)&&Wh<=qP)U0}vg.tw();j4();U0 xe=0;}A Vf ux Q7;Xh j5=0;Q5 dn Yw E a<0||b<0||a>=N||b>=N||!j5)Z Hj;Z L Up,Y(ux[a][b])/j5);}LX Xg fb(Z4,Y){U0}Xg fo(qc&xf,Wf&vr){qc xg;xg.xv(vr);Z5 fc=xf.zb>qP?xg.zb<xf.zb:xg.zb<=qP&&xg.qD()>xf.qD()+1e-12;if(fc&&zy(vr)){xf=std::move(xg);qp(xf);}}HX AI VF su(Uw s){VF a[4];Z7<4;Uv a[i]=Yh(s[2*i],s[Jb{0,8,1,9,4,12,5,13})+Yh(s[2*i],s[Jb{2,10,3,11,6,14,7,15});Z7<2;Uv a[i]=Yh(a[2*i],a[Jb{0,1,8,9,4,5,12,13})+Yh(a[2*i],a[Jb{2,3,10,11,6,7,14,15})Wb Yh(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yh(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx bj(F*o,Y6*t,Yk*ix,S n){Z7<n;i+=8)*Yj(o+i)=(VF)qx(t,*(Wo*)(ix+i));}AI VF sw(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yu(t+200.5f,VI)-200;VF r=(t-Yu(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sx(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Yu((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI F hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI F hm(VF s){F x=s[0]H i=1;i<8;Uv x=V x,s[i])Wb x;}Zw xq{F e4=50;Q8 qH=511;Qb W Xi Xi,qG Xi Xi,vj Xi,es Xi,el Xi,fp Xi,qQ[512*J9;F*al,*be,*g,*z6,*tm;Ux dq;S KS=0,K=0;Ym)S ra Xi,ca Xi C fd P,e5 P,xs=10,kd=1,zv P,ry P,qN[Hm,qI[Hm,mu=1,c7=0,t0=Jj e6=0,qj P,k0=-1;Yp>in[Hm,vm[Hm;Zw sz{S a,b;Ux f,h;};Zl<sz>pr;Ux e7,e8;S fe[Hm;Zx ff(Yk*p){qN[0]=0 Xj)qN[Va=qN[k]+qR[Us];qI[N]=0;Yd=N;k--;)qI[k]=qI[Va+x6[Us]Wg bk(Y b){xs=b;Ut(W,0,Vv W);Y6 c=xs*.01,d=-Hk*xs/kd;Y8){Qb x Xi H j=0;j<512;j++)x[j]=-80;Kb x[j]=c*K7)-b;I Z0 j+=8)*Yj(W[i]+j)=sw(*Yj(x+j))H j=N;j<512;j++)W[Vo=0;W[i][i]=0;}Z7<512;Uv Qh<512;j++)qG[j][i]=W[Vo;nh=0 Wg bl(Y qn Wu u=100*qn;Kb fd[j]*=kd/u;kd=u Wg q8(Y qn){kd=100*qn;Z8<=N Vt in[k]Uk,vm[k]Uk U2 in[Qg].Z3 j),vm[Jn+1].Z3 j);Yp>fr;K=0 Xj){Vx)fr.Z3 Zt)H Ul E fr.Xq)Zt=K++;Ys Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(KS)*(N+1);dq.Xv 5*z+16,0);F*p=dq.Vh;p+=(-Qw)p/4)&7;al=p;be=al+z;g=be+z;z6=g+z;tm=z6+z;fe[0]Yr Zp fe[j+1]=fe[j]+(Jn-Qg+8)/8*8;e7.Xv fe[N]+8,0);e8=e7;pr.clear(Vr a++)I b:xu[a])if(hi[a]>=lo[b])pr.Z3{a,b,Ux((hi[a]
-lo[a]+8)/8*8,1),Ux((hi[b]-lo[b]+8)/8*8,1)});Yz(fd,N,0.);Yz(zv,N,1.);k0=-1;}F at(Jh,S j)Q9 al[k*KS+Uc*be[k*KS+Uc Wg e9(){Xz u=mu*qw/kd;Xd pt[508],pq[508];pt[0]=pq[0]=0 Xj)pt[Va=pt[k]+qN[k],pq[Va=pq[k]+qI[Va;fill(e8.Zz,e8.W9,0.f)J7 jd=Xb j,J Ux&v){F*x=&e8[fe[j]]V3 Zr<v Y7;i Jz a;Zy&a,&v[i],Jx;a=sx(a);VF b;Zy&b,x+i,Jx;b+=a;Zy x+i,&b,Jx;}}Zg O&e:pr)jd(e.a,e.f),jd(e.b,e.h)U2{S l=Qg,h=Jn+1;ry[j]=u*(Ja*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);e5[j]=fd[j];Y6*x=&e8[fe[j]];F*y=tm+Zt;Yd=l;k<h Vt y[k*KS]=x[k-l];}Qb a0 Xi,a1 Xi,a2 Xi;Yz(a0,512,-1e30f);Yz(a1,512,0.f);Yz(a2,512,0.f);c7=0 Xj){Vx)a0[Uc=-1e30f,a1[Uc=a2[Zt]Yr Ul)if(Kk>1e-3)a0[Uc=xs*(ry[j]+fd[j]),a1[Uc=xs*u*Ja,a2[Uc=xs*u*qR[j]X k<=k0)B Y6 t=qN[k],q=qI[Va;VF x=VF{}-1e30f,*b=Yj(z6+Uy*m=Yj(tm+k*KS)Jc w=(Yj a0)[i]-(Yj a1)[i]*t-(Yj a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}F c=hm(x);c7+=c Jc y=b[i]-c;b[i]=sw(y<-e4?VF{}-e4:y);}}}Zx jb(S r){bj(qQ+r*KS,qG[ra[r]],ca,K)Wg rz(S c){Qb t Xi;bj(t,W[ca[c]],ra,K)H Vq++)qQ[r*KS+c]=t[r]Ji c8(Xz*l,Y*gr){++e6;Y z=c7;Yk n=K/8,s0=V k0,0)H Z0 j Jz x;Jq x[i]=j+i<N?F(xs*(l[j+i]-e5[j+i])):0.f;*Yj(el+j)=sw(x);}Ut(es,0,Vv es);Yz(ra,512,qH);Yz(ca,512,qH)U2 if(Qg<=s0&&Jn>=s0)es[Uc=el[j],Kg=Kh=j;I Vq++)jb(r);Yd=s0;k<N Vt{VF*Hy*G=Yj(g+Uy*b=Yj(z6+Uy*e=Yj es,s{}X k>s0||k0<0 E k>s0)V4:in[k])es[Uc=el[j];Xo)G[i]=b[i]*e[i]D k==s0){Xo)s+=Hs=k0<0?G[i]:(Yj vj)[i]Wc{Vx)H5+Zt*KS,0,K*4)H Ul)Kg=j,jb(Zt);Uw qJ=Yj(al+(k-1)*KS)H Vq Jz v[8]={};Y6*m=qQ+r*KS;Xo,m Jz p=qJ[i];v[0]+=*Yj m*p;v[1]+=V0+W3[2]+=V0+2*W3[3]+=V0+3*W3[4]+=V0+4*W3[5]+=V0+5*W3[6]+=V0+6*W3[7]+=V0+7*KS)*p;}s+=qS[r/8]=su(v)*G[r/8];}Vx)Ha)H Ul)Kh=j,rz(Zt);}F t=hs(s);z+=log(t);t=1/t;Xo)Hs*=t;}I c=0;c<K;c++)be[(Ui)*KS+c]=ra[c]!=qH;Yd=Ui;k>s0;k--){V4:in[k])Ha)H j:vm[k])Kh=j,rz(Zt);Qb buf Xi;VF*qS=Yj(be+(k-1)*KS),*x=Yj(be+Uy*G=Yj(g+Uy*y=Yj buf,s{};Xo)y[i]=x[i]*G[i],Hs=VF{}H Vq Jz b=y[r/8]X hs(b)Jv)B VF c[8]H q=0;q<8;q++)c[q]=VF{}+b[q];Y6*m=qQ+r*KS;Xo,m+=8)Hs+=*Yj m*c[0]+V0+Kl[1]+V0+2*Kl[2]+V0+3*Kl[3]+V0+4*Kl[4]+V0+5*Kl[5]+V0+6*Kl[6]+V0+7*Kl[7];}Xo)s+=Hs;F t=1/hs(s);Xo)Hs*=t;V4:in[k])H5+Zt*KS,0,K*4)H j:vm[k])Kg=j,jb(Zt);}Ut(fp,0,Vv fp)U2 gr[j]=Kk>1e-3?-Kk:0,z-=xs*(Kk>1e-3?Kk*l[j]:0);Yd=s0;k<=N;k++E k>s0)Vx)gr[j]+=fp[Uc,fp[Uc=0;if(k==N)Y2 VF*Hy*b=Yj(be+Uy*v=Yj fp,s{};Xo)s+=Hs*b[i];F t=1/hs(s);Xo)b[i]*=t;if(k>k0)Xo)v[i]+=Hs*b[i];}Z z/xs;}Q8 qL=12;Y sH[qL]P,yH[qL]P,rH[qL]U nh=Wv us(S fg,Y tol Wu gr P,d P,l2 P,g2 P,f=c8(fd,gr),gf=0;O rb=[&](Xz*a,Xz*b Wu s Yr Zp s+=a[j]*b[j]Wb s;}H it=0;;it++){gf Yr Zp gf+=fabs(gr[j]J5 gf<tol||it>=fg)Y2 Y aa[qL]U m=L nh,qL);X0(gr,N,d)H t=1;t<=m;t Jw h=(nh-t)%qL;aa[h]=rb(sH[h],d)*rH[h]U2 d[j]-=aa[h]*yH[h][j]Ji c=.5/xs;if(m Q h=(nh-1)%qL;c=1/(rH[h]*rb(yH[h],yH[h]));}Kb d[j]*=c;Ka=m;t;t--Q h=(nh-t)%qL;Y b=rb(yH[h],d)*rH[h]U2 d[j]+=(aa[h]-b)*sH[h][j]Ji gd=rb(gr,d),mx Yr Zp mx=V mx,fabs(d[j])J5 gd<=0 E!nh)Y2 nh=0;B}Y st=Jk 10/xs/mx),f2=Jj tr=0 Zg;tr<8;tr++,st*=.35){Kb l2[j]=fd[j]-st*d[j];f2=c8(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Y2 Y9 tr==8 E!nh)Y2 nh=0;B}S h=nh%qL;Kb sH[h][j]=l2[j]-fd[j],yH[h][j]=g2[j]-gr[j]C sy=rb(sH[h],yH[h]J5 sy>1e-12)rH[h]=1/sy,nh++;X0(l2,N,fd);X0(g2,N,gr);f=f2;}c8(fd,gr)Wb gf Wg fh(F kg){J8 c[J9,d[J9 U2{F*x=&e7[fe[j]];Y6*a=al+Zt,*b=be+Zt;Yd=Qg;k<=Jn Vt x[k-Qg]=k>k0?a[k*KS]*b[k*KS]:0;}Hq&e:pr){Yk a=e.a,b=e.b;if(zv[b]<=1e-3)B Yk la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Y6 da=1-zv[a]X zv[a]<=1e-3){fill(e.h.Zz,e.h.W9,1.f);B}F t=0,u=0,q=da,v=da;Y6*ma=&e7[fe[a]
],*mb=&e7[fe[b]];Z8<=hb-lb Vt t+=c[k]=mb[k]/e.h[k];Z8<=ha-la Vt q+=d[k]=ma[k]/e.f[k];Y6 ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--E k<=ha){F&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kg D k>=lb&&k<=hb)u+=c[k-lb];}Yd=L la,lb);k<=hb;k++E k>=lb){F&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kg D k>=la&&k<=ha)v+=d[k-la];}}}Zx yq(Y kg){Xd o P,p P;Qb a1 Xi={},a2 Xi={}Xj){Vx)a1[Uc=a2[Zt]Yr Ul)a1[Uc=Ja,a2[Uc=qR[j];o[k]=Us=0;if(k<=k0)B VF x{},y{},*Hy*qP=Yj(be+k*KS)Jc w=Hs*qP[i];x+=w*(Yj a1)[i];y+=w*(Yj a2)[i];}Us=hs(x);o[k]=hs(y)Ji t=k0<0?0:t0;Yd=k0+1;k<=N Vt{qN[k]+=(t-qN[k])*kg;if(k<N)t+=o[k];}t=0;Yd=Ui;k>k0;k--){t+=Us;qI[k]+=(t-qI[k])*kg;}}Y ds(S qC,S fg,Y tol,F kg Wu e Yr r=0;r<=qC;r++){e9();e=us(fg,tol)X r<qC)fh(kg),yq(.8);}Z e;}Hn Beam{Km>Zw St{Zm b[WN];F v,gg,qf;S zo;};Yx F NO=-1e30f;Qb nt Xi,Oc Xi,BT[64][256],LS[513*J9 U LK=0;T Wt P8[256][8];Y6*LP[513];Ux dw;F mb[513];Zl<Zl<T>>uv;Ux cs,z6;Zl<T>ci,bd,hk;Ux sk,p5;Zl<array<F,1>>dum;Y occ=.8;F eps=1e-4,wbe=1,rc=1;ll bn=0,rd=0,dups=0,re=0,r3=Wv qm=-1,dx=0;Yp>dy,x9;Y vk=-1;Y jw=0,rs=0,rw=1e-9;S xo=80,RR=1,RS=5;Y RQ=0;Zl<Wt>bq;Y RT=3,j3=.3,kg=.6;Ux rg,r4;Qb L1 Xi Xi,L2 Xi Xi;Zx xv(){ftz()H m=0;m<256;m Jw n=0;Jq if(m>>i&1)P8[m]K1=i Zg;n<8;)P8[m]K1=0;}}Zx v0(J xq&G,S zp){Yk KS=G.KS;rg.Xc(Zn(KS)*(N+2)+8);r4.Xc(rg Y7);J8 y[J9,z[J9 U2{S l=V Qg,zp-1),h=Jn+1;if(l>=h)B F s=Jj n=0;Yd=h;k>l;k--E k<h)s+=G.at(k,j);F q=L 1.f,V 0.f,s));y[n]=V q,eps);z K1=V 1-q,eps);}Z7<n;i Jz a;Zy&a,y+Hh);Zy y+i,&a,Jx;Zy&a,z+Hh);Zy z+i,&a,Jx;}Xo)rg[(h-i)*KS+G.Uc=y[i],r4[(h-i)*KS+G.Uc=z[i];}}Km>OX Zx fx(xq&G,S W){Yk K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Ky.mu;uv.Xv N,{}J5 W>9999){Hq*v:{&cs,&sk,&p5}Kn(10*W)Zg O*v:{&ci,&hk}Kn(10*W);}v0(G,0);{Y6 c=G.xs*.01,d=-Hk*G.xs/G.kd;Y8)Kb L2[j][i]=L1[Vo=c*K7)-F(G.xs);}Q4<Qc>>ja,nx;if(W>9999)Hq*v:{&ja,&nx}Kn(5*W);ja.Xv 1,Qc>{});F qf Yr Zp qf+=Ja;ja[0].qf=qf;ja[0].zo=K;Ym)S ag[J9,ca[J9;Yz(ag,520,Ki);Yz(ca,520,Ki)C x5=.2,q2=30;F rh=0;Z7<512;Uv L1[Ki][i]=L2[Ki][i]=0;Yz(LS+K*LK,K,0.f)C t0=jw>0?Xe:0,dz=0;ll d3=bn;bq.Xv N+1,0)X xo)Yd=0,l=N;k+2<N Vt if(RQ>0?(Ui-k<=RQ*l&&l-(Ui-k)>=5)||l-(Ui-k)>=xo:(k+1)%xo==0)bq[k]=1,l=Ui-k;A Zm pm Xi[WN];Zm qL[WN];Z5 pc Xi;Zw MQ{F sc;T id;};Zl<MQ>mq Xj){V4:G.vm[k])if(ag[G.Uc==j)ag[G.H6 r=G.Zt;ag[r]=j;Qb t Xi;bj(t,L2[j],ca,K)H c=0;c<K;c++)LS[c*LK+r]=t[c];}I Xl)qL[w]Yr j:G.vm[Va)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Y6 Ts=G.qN[Va;J Zn n=ja Y7;F fi=0;{S c=0 Qj<n;q+=1+n/64)fi+=ja[q].qf,c++;fi/=c D jw>0&&k>40&&!(k&7)&&bn>d3 Wu now=Xe,wy=(now-t0-dz)/(bn-d3),xm=jw-now;I i=k;i<N;Uv if(bq[i])xm-=rs/rw*(N-i-1);W=L 45000.,V 3000.,xm/(N-k)/V wy,1e-9)));}F ri=0,bo=0,dl Xi;Y6*be=G.be+k*G.KS,*Kz H Vq Jw j=ag[r];pc[r]=Zo if(j==Ki){nt[r]=NO;Oc[r]=dl[r]=0;B}F w=ly[r]-rc*F(G.xs*(G.fd[j]+G.ry[j]));dl[r]=ln[r]-w;ri+=w;Oc[r]=cc*qR[j];bo=V bo,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Ja*Ts-F(qR[j])*Ja+qR[j]*fi)H Xl)pm[r][w]Yr p:kn[j])if(hi[p]>=k E lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=true;Ys nt[r]=NO;}}I g=0;g<n32;g++){F*t=BT[g];t[0]Yr m=1;m<256;m Jw l=Vk(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z6.Xc(n);Yz(mb,K+1,NO);mq Uk;rd+=n Qj<n;q++){Kr[q];J T Wt*y=(J T Wt*)s.b;F Kt,d Yr g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];F x=s.v+ri+((a+b)+(c+d))-cc*(s.gg-Ts)*s.qf,dp=fi-s.qf;Zm m Yr Xl)m|=qL[Jt __builtin_expect(m!=0,0)Q nj=0,r Yr Xl){Zm z=qL
[Jt z)nj+=__builtin_popcountll(z),r=w*64+Vy(z);}z6[q]=NO;if(nj==1)mq.Z3{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],T(q<<9|r)});B}z6[q]=x;x+=V 0.f,dp*bo)X x>mb[s.zo])mb[s.zo]=x;}F Q3=NO,mk[513]H c=0;c<=K;c++E mb[c]<=NO)B VF x=VF{}+NO;Hi*nz=(Uw)nt;H7+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q3=V Q3,mb[c]+mk[c]);}Hq&x:mq)Q3=V Q3,x.sc);Xz zv=W/(1-x5);Zn xr=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,W/16)));F bh=-1e20f;if(Q3<=-1e25f){qm=-1;Z;}O fj=[&]Qw q,F th,F*os,T*oi)AL{Kr[q];Y6 bs=z6[q],dp=fi-s.qf,tp=bs+V 0.f,dp*bo);Y6*p=LP[s.zo]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uw)p+dp*((Uw)p)[1];VI sl=((Wo*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(J VX*)s.b;wd=Yh(bb,ix)Wc Jq wd[i]=((Yk*)s.b)[ix[i]]U m=we((VI)(sc>th))&~we(wd<<(31-(sl&31)));VB pb;Zy&pb,P8[m],8);VI pv=Yu(pb,VI);VF a=Yh(sc,pv);VI b=Yh(sl|S(q<<9),pv);Zy os+o,&a,Jx;Zy oi+o,&b,Jx;o+=__builtin_popcount(m);}Z o;}H att=0;;att++,q2*=2){Y6 wn=n*20<zv||att>4?-1e20f:Q3-q2;dw.Xc(Zn(K+1)*(K+16)*3+64);F*lp=dw.Vh;lp+=(-Qw)lp/4)&7;I c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Y6 w9=wn-mb[c];Zw E2{F k;S r;}e[J9 U m=0;Hi*nz=(Uw)nt;if(mk[c]>w9)H7+nz[i]H z=we((VI)(y>V w9,-1e25f)));z;z&=z-1 Q r=Vk(z);e[m++]={y[r],i*8+r};}Y9 m>24)sort(e,e+m,[](J E2&a,J E2&b){Z a.k>b.k;});Ys I a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}I a=0;a<m;a+=8,lp+=24)Jq{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jq lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 D n*20<zv){q2=60;Y2}p5 Uk;J8 os[1024];A T oi[1024]V3 q=xr/2;q<n;q+=xr E z6[q]<=NO Wi m=fj(q,wn,os,oi);Z7<m;Uv p5.Z3 os Qf;}for(Zn q=xr/2;q<mq Y7;q+=xr)if(mq[q].sc>wn)p5.Z3 mq[q].sc);Zn rk=zv/xr;if(p5 Y7>rk+1){Ql+rk,Vs;bh=p5[rk];q2=V 4.,1.3*(Q3-bh)+1);Y2 Y9 wn<=-1e19f){q2=60;Y2}}J Zn cap=2*Zn(zv)+64*(K+16)+1024;if(cs Y7<cap)cs.Xc(cap),ci.Xc(cap);Zn nc=0;O yr=[&]Qw to){p5.Xv cs.Zz,cs.Zz+nc);Ql+to,Vs;bh=p5[to];Zn m=0 V3 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bh;}nc=m;}Qj<n;q++E z6[q]>NO)nc+=fj(q,bh,&cs[nc],&ci[nc]J5 J4);}Hq&x:mq)if(x.sc>bh){cs[nc]=x.sc;ci[nc++]=x.id;if(J4)D nc>1.25*zv+64)yr(zv);re+=nc X!nc){qm=-1;Z Qr lg=8;Vd(1u<<lg)<nc*2)lg++;bd.Xv 1u<<lg,0);nx.Xc(nc);hk.Xc(nc);sk.Xc(nc);T m=0;Y6 fe=rh;F mx=NO V3 c=0;c<nc;c++){J T id=ci[c],r=id&511;Kr[id>>9];Yk j=ag[r]X pc[r]){Zm z Yr Xl)z|=pm[r][Jt z)B}Qc>&t=nx[m]H Xl)t.b[w]=(s.b[w]|(r>>6==T(w)?1ull<<(r&63):0))&~qL[w];A J Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Ju,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;I Xl)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Ju;T x=h>>(64-lg),tg=h&255;Y6 v=s.v+LS[s.zo*LK+r]-cc*Ja*s.gg-fe;S at=-1 Zg;bd[x];x=(x+1)&((1u<<lg)-1)E(bd[x]&255)!=tg)B T i=(bd[x]>>8)-1;J Qc>&o=nx[i];Z5 e=o.zo==S(r)H Xl)e&=o.b[w]==t.b[w]X e){at=i;Y2}Y9 at>=0){dups++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);B}t.v=v;t.gg=s.gg+qR[j];t.qf=s.qf-Ja;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);bd[x]=++m<<8|tg D!m){qm=-1;Z;}x5=.7*x5+.3*L.75,1-Y(m)/nc)X m>1.1*W+64){p5.Xv sk.Zz,sk.Zz+m);Ql+W,Vs;F c=p5[W];T o=0 Zg T Zr<m;Uv if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bn+=m;nx.Xc(m);uv[k].Xv hk.Zz,hk.Zz+m);rh=mx;ja.Uf(nx)H j:G.vm[k])if(ca[G.Uc==j)ca[G.H6 c=G.Zt;ca[c]=j;bj(LS+c*LK,L1[j],ag,K)D bq[k]Wu a=Xe;bp<WN>(G,k,ja);a=Xe-a;dz+=a;rs+=a;rw+=N-k-1;}}c9<WN>(ja);}Km>Zx bp(xq&G,Jh,Zl<Qc>>&ja){Yk K=G.K;
Ky.mu,Ts=G.qN[Va;Y6*Kz,*be=G.be+k*G.KS;J8 dl Xi U rj Xi;Yz(rj,512,-1)U2 if(Qg<=k&&Jn>k)rj[G.Uc=j;I Vq++)dl[r]=rj[r]<0?0:ln[r]-ly[r]+rc*F(G.xs*(G.fd[rj[r]]+G.ry[rj[r]]));Ux sc(ja Y7);F Q3=NO Qj<ja Y7;q++Ke&s=ja[q];F x=s.v-cc*(s.gg-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)H e=Hb=s.b[e];b;b&=b-1)x+=dl[e*64+Vy(b)];sc[q]=x;Q3=V Q3,x)Ji r5=0;J8 fp Xi;Ut(fp,0,Vv fp);Ut(G.vj,0,Vv G.vj);G.t0=0 Qj<ja Y7;q++Wu w=j3*(sc[q]-Q3)X w<-12)B w=exp(w)J7&s=ja[q];r5+=w;G.vj[s.zo]+=w;G.t0+=w*s.gg;I e=Hb=s.b[e];b;b&=b-1)fp[e*64+Vy(b)]+=w;}I Vq++)G.vj[r]/=r5;G.t0/=r5;Yz(G.zv,N,1.)U2 if(Jn<=k)G.Kk=0;X1 Qg<=k)G.Kk=V 0.,1-fp[G.Uc/r5);G.k0=k;G.nh=Wv dt=G.t0-G.qN[Va H m=k+1;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.ds(RR,RS,RT,kg);v0(G,k+1);}Km>Zx c9(Zl<Qc>>&ja){Yp>id(ja Y7)V3 Zr<id Y7;Uv id[i]=i;S kp=min<S>(id Y7,60);X2(id.Zz,id.Zz+kp-1,id.W9,[&]Yt{Z ja[a].v>ja[b].v;});qm=vk=-1;I q=0;q<kp;q++){Yp>r(N);T c=id[q];Yd=N;k--;){T x=uv[k][c];r[k]=x&511;c=x>>9 Ji g=0,e=0,t=0,co=jk Xj E k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x6[r[k]];t+=qR[r[k]]Ji f=(js+g)/(js+100.*(Ui))*100*exp(-co*qw-Hk*e)X f>vk)vk=f,x9=r,dx=g;if(co<=qP&&f>qm)qm=f,dy=r;}}Zx go(xq&G,S W){G.K<=128?fx<2>(G,W):G.K<=256?fx<4>(G,W):fx<8>(G,W);}};Xd KMX=.3;A xq gd;A Beam bm;Wm rn(qc&ja,Y jw Wu warm=tz;tz=0;Yp>p(N);Y8)p[i]=i;sort(p.Zz,p.W9,[]Yw Q x=lo[a]+hi[a],y=lo[b]+hi[b]Wb x<y||(x==y&&a<b);});gd.q8(1/(js+88.*(Ui))J5 gd.K>(gd.pr.Xq?KMX+.2:KMX)*N)M bm.xv();gd.ff(p.Vh)C Q3=-1;Hv<6;z7++E z7){gd.ff(bm.x9.Vh);gd.k0=-1;Yz(gd.zv,N,1.);gd.bl(1/(js+bm.dx));}gd.bk(20);gd.ds(z7?3:6,12,8,.6);bm.jw=z7?jw:0;I w=z7?30000:100;;w*=10){bm.go(gd,w)X!bm.x9.Xq||w>3000)Y2 Y9 bm.x9.Xq)Y2 if(bm.qm>Q3){Q3=bm.qm;ja.xv(bm.dy);qp(ja)D(z7&&Q3>0)||Xe>jw)Y2 if(bm.qm<0)gd.mu*=1.5;}bm.uv Uk X Q3>0)tz=warm;Z Q3>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xz TL=atof(envs("ROUTE_TL","4.75"));RNG zk(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fs();N Wx;L0=zd();qP=zd();Qv.Xc(N);qR.Xc(N);x6.Xc(N);d4.Xc(N);js=0;Y8){Qv[i]=w3();qR[i]=zd();x6[i]=zd();d4[i]=zd();js+=Qv[i];jk+=x6[i]*L0+qR[i]*d4[i];}SR.Xv(Zn)N*N,0);{uy()V3 Zr<Qw)N*N;Uv{Zk h=(Zk(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(T Q1 35)*1111+h%1111)|((h U1)%1001<<17);}}S qQ Wx;xu.Xv N,{});kn.Xv N,{})H e=0;e<qQ;e++Uh Wx-1,v Wx-1;xu[u].Z3 v);kn[v].Z3 u);}lo.Xc(N);hi.Xc(N);Y8){lo[i]Wx-1;hi[i]Wx-1;}qB=js+100.0*(Ui);qw=Up/Q6)qP;j7();Y8)yt[i]={S(qR Qf,Qq}C wo Yr a=0;a<N;a++Wu m Yr b=0;b<N;b++)m=V m,sv(K0);wo+=m;}v3=V Up,js+0.7*wo)J6 Ww)Kd=(Jd);gj=.15;u5();jl(Up/v3);zz();Yp>gh=kv([](S,Ko u0(v);}J5 gh.Xq||!zy(gh)){Zl<Wt>nu(N,0);gh Uk;ft(nu,0,&gh)D!zy(gh))Z 1;qc ja;ja.xv(gh);qp(ja)X N>=2){rn(ja,TL*.5);{S vl=0;U8)vl+=hi[i]-lo[i];zw.xx=vl>.26*N*N&&qQ<2*N;Y ve=N>=150&&vl>.22*N*N&&qQ<3*N?.95:.95;c2(ja,zk,TL*(N<50?.962:ve),.7);ja=Jp?ja:jc;if(N>=50&&!Jp Wu tm=Xe X fn.n)fn.us(ja,L TL*.985,tm+TL*0.05));}}qc s=Jp?ja:jc;fb(s,TL*0.994)X!Jp&&Xe<TL){s=jc;fb(s,TL);}}T hs Yr x:jc.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),kb,hs,vp.at)Wb 0;}
