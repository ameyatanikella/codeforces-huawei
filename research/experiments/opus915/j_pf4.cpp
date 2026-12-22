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
AI VI qx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fy(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned y6(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nm(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned hd(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int nj(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}static unsigned long long CT[8],T0_;
#define TK(i) {auto q_=__builtin_ia32_rdtsc();CT[i]+=q_-T0_;T0_=q_;}
#define R for(int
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
#define Zo j=0;j<N;j++)
#define Zp false;
#define X ;if(
#define Zr i=0;i
#define Q [505]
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
#define P ){S
#define Ya J Z4,J qu&m
#define Yb Z4,J qu&m
#define Yc J Z4
#define Yd R k
#define Ye Z true;
#define Yf S a=m.a,b=m.b,c
#define C ;R
#define Yh J S
#define Yi __builtin_shuffle
#define Yj s.PO
#define Yk (VF*)
#define Yl -numeric_limits<Y>::infinity()
#define Ym alignas(32
#define Yn s.PP
#define Yo s.q4
#define Yp =0;R
#define Yq Zl<S
#define E ){if(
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
#define D ;}if(
#define U ;S
#define Y6 A constexpr
#define Y7 J F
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
#define Xw Y z2,Y qf,Y
#define Xx i++)
#define Xy clamp(
#define Xz J Y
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
#define Vl __builtin_ctz
#define Vm s.zs
#define Vn ;k++)
#define Vo zk.qh
#define Vp i][j]
#define Vq Xd i,S j
#define Vr r=0;r<K;r
#define Vs )C a=0;a<N;
#define Vt pw.end(),greater<F>())
#define Vu zk.qs()
#define Vv Yd=a;k
#define Vw *X4-0.002*rv
#define Vx R j:vh[k]
#define Vy __builtin_ctzll
#define Vz Yz Z5
#define V0 *Yk(m
#define V1 >>32)
#define V2 template
#define V3 second
#define V4 Zg Zn
#define V5 m.dC
#define V6 m.b
#define V7 Yc,RNG
#define V8 m.xh
#define V9 qb::qv
#define Ua 0,sizeof
#define Ub Zt]
#define Uc qs()
#define Ud .001*X4
#define Ue swap
#define Uf .001
#define Ug P u
#define Uh R j
#define Ui N-1
#define Uj Va+1
#define Uk .clear()
#define Ul j:in[k]
#define Um Ve X8>='0'&&X8<='9'
#define Un Z4,qb&w,RNG&r,Xw qa
#define Uo Gi+=m.py;s.Ei+=m.pz
#define Up 1.0
#define Uq s.zb+=V5;s.Uo;s.ks(
#define Ur qf,qa
#define Us p[k]
#define Ut memset
#define Uu J VF*
#define Uv Zl<F>
#define Uw k*KS),
#define Ux (J VH*)
#define Uy qp(s);
#define Uz =(S)zd()
#define U0 >>16
#define U1 C Zo
#define U2 >>17)
#define U3 )B Y
#define U4 S((
#define U5 hi[v]
#define U6 v:xu[u]
#define U7 Z6<N;++i
#define U8 ]X v<0)O
#define U9 u2[v][Xi(L nr[v]
#define Wa lo[v]
#define Wb ze(0,Ui)
#define Wc J Yq>
#define Wd ;}Zx
#define We ;}Yv
#define Wf s.zb
#define Wg )B S
#define Wh hi[u]
#define Wi jk(s,m,1,qf)
#define Wj x=V[p1],y=V[p2
#define Wk A Z5
#define Wl J VI
#define Wm xt.qy
#define Wn Yo[u]
#define Wo Yj[b]-Yj[a]
#define Wp Yn[b]-Yn[a]
#define Wq char
#define Wr ;Z
#define Ws ){Y
#define Wt 0;Y
#define Wu R Vf v++
#define Wv (k+1)*G.KS]
#define Ww y==x||y==x+1)O
#define Wx Ur,q0-1)){jg.yz
#define Wy Ys{Z(a<0||b<0)
#define Wz J Zk qQ=524287u;m.py=U4 n1&qQ
#define W0 -Yj
#define W1 [i])
#define W2 KS)*p;v
#define W3 Uf+38*L.01,X4)
#define W4 first
#define W5 R Z2
#define W6 -Yn
#define W7 ;memmove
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
#define Qj V4 q=0;q
#define Qk P p1=Vj,p2=Va
#define Ql X3(pw.Zy,pw.Zy
#define Qm P Yx=m.j,d=Uj
#define Qn Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qo Xl)-U4 o1 Xl+(o2 Xl+(o3 Xl
#define Qp pz+=U4 t U2+(z U2)-U4 l U2
#define Qq {0,1,2,3,4,5,6
#define Qr S(x5 W1,X1(lo W1,X1(hi W1
#define Qs v5[Xi(xe)]
#define Qt I 0.,ph.xa-te)-td-1.e-12
#define Qu (Zn
#define Qw S k
#define Qx (Zk)
#define Qy qu&m
#define Qz m.pz
#define Q0 ;}Yz Zx
#define Q1 (IN[IP++]-
#define Q2 (S)(((Zm)
#define Q3 Vq E i<0||j==N)Z 0.;S
#define Q4 top
#define Q5 A Zl
#define Q6 Yz Y
#define Q7 (Y
#define Q8 Q Q
#define Q9 O S
#define Ja J{Z
#define Jb x5[j]
#define Jc 2*i+1],VI
#define Jd ;Z6<K/8;Xx{VF
#define Je sr(Qe&Xp+((sr(Qe U2<<19
#define Jf );Qz=U4 n1 Xl+(n2 Xl+(n3
#define Jg zm>=0?zm:k2[Vu&4095]/z2
#define Jh 1ULL<<
#define Ji ;}Y
#define Jj 0;S
#define Jk L 1.,
#define Jl w.q1
#define Jm Vn if(k
#define Jn hi[j]
#define Jo Uh=0;j
#define Jp *(VI*)
#define Jq jb.p.Xq
#define Jr Z6<8;Xx
#define Js v3[x]+vi[y]-
#define Jt w]&~s.b[w]X
#define Ju 0xD6E8FEB86659FD93ull
#define Jv ++P
#define Jw ;J Z5
#define Jx +=8){VF
#define Jy w.zg(m)
#define Jz (q5&8191)==0
#define J0 SR[Qu)a*N+b]
#define J1 Ya P Yx=Va,d6=b-a,d7
#define J2 py+=U4 t&Xp+(z&Xp)-U4
#define J3 nc>2*Zn(zu)+256)yg(zu
#define J4 )X
#define J5 C Z2
#define J6 A F
#define J7 520]
#define J8 32)
#define J9 Y6 S
#define Ka R Zo
#define Kb qd[X5
#define Kc ){M
#define Kd r.Uc
#define Ke ra[Ub
#define Kf ca[Ub
#define Kg xq::qH
#define Kh 1]:N
#define Ki zu[j]
#define Kj KS)*c
#define Kk V2<S WN
#define Kl )v->reserve
#define Km S v){Z
#define Kn Y qf,Y qa
#define Ko Z7<N;++k
#define Kp C j=0;j
#define Kq ue+(b-a)
#define Kr J Qc>&s=x9
#define Ks w=0;w<W;w++
#define Kt O V8=2;Vj=a;V6=b;Va
#define Ku 56&15)<v4&&na)u=xx[(
#define Kv &](VI q)AL{VI x=qx(qJ
#define Kw Wr(Js(q&Yu*Ud+(q Vh)
#define Kx Y7 cc=G.xs*qw/G.j8*G
#define Ky ly=&rb[Wv,*ln=&rx[Wv
#define Kz a,b)
#define K0 [n++]
#define K1 jd[u]
#define K2 Vk-1]
#define K3 i,j)
#define K4 s.ze(Vj,Va)
#define K5 ++z6){U7 Ws qm=-1e6
#define K6 0;r<2;r++){J X9 sh
#define K7 F(sv(K3)+d*F(rv(K3
#define K8 ns;t+=8){Wl qG=Jp(ci
#define K9 if(Kf==j)Kf=qH,rt(Zt
#define Ha 0;e<WN;e++)for(Zm b
#define Hb v=0;Um)v=v*10+Q1'0'
#define Hc U4 o1&qQ)+(o2&qQ)+(o3
#define Hd J2 l&Xp+(h&Xp);m.Qp
#define He v=ky[u][Xi(J8]Xu;if
#define Hf Q3 x=Vk],y=V[j];T
#define Hg i,J8;a=sp(a)*F(occ
#define Hh Uu l=(Uu)(LS+c*LK),
#define Hi 0.0
#define Hj .002
#define Hk copy
#define Hl ;M
#define Hm 506]
#define Hn };Zu
#define Ho V[c
#define Hp w.qy
#define Hq jw&&q2
#define Hr for(M
#define Hs &&Xs>=4
#define Ht qS[i]
#define Hu pair<S,S
#define Hv w.xp(s
#define Hw R z6=0;z6
#define Hx vk.x0(s)
#define Hy Z4,qb&w,J
#define Hz qS=Yk(al+Uw
#define H0 f&=f-1){Yh
#define H1 *qw,-0.5*zz,2.0*zz
#define H2 i=Ui;i>=0;i--Ug=p3
#define H3 R t=ns;t&7;t++)ci
#define H4 AL{Yh i=ci[q],j=cj
#define H5 if(Ke==j)Ke=qH,Ut(qQ
#define H6 Ub=Kg;Uh:G.in[k]P
#define H7 Z6<n8;Xx{VF y=l[i]
#define H8 [i]-v3[j]:qo[Vp-vi
#define H9 ;Zk l=sr(x,v),h=sr
#define La sr(y,v);m.Hd+(h U2
#define Lb qK=Jp(cj+t),K=Jp(ck
#define Lc jv+jk(s,h,1,qf)+k7
#define Ld s);zy();mf(qe);zp(
Zu RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm Uc{s^=s<<13;s^=s>>7;s^=s<<17;Z s Ji uni(){Z(Uc>>11)*(Up/9007199254740992.0)W8 qh(S n){Z(S)(((Uc V1*(Zm)Qx n)V1;}};A J Wq*envs(J Wq*k,J Wq*d){J Wq*v=getenv(k)Wr v?v:d;}Q5<Wq>IN;A Zn IP=0;Xg fk(){IN.Xc(1<<22);Zn jz=0 Zg;;E jz==IN Y8)IN.Xc(IN Y8*2);Zn r=fread(IN.Vi+jz,1,IN Y8-jz,stdin)X r==0)Y2 jz+=r;}IN.Xc(jz);IN.Z3 0);}Xg us(){Ve X8&&(X8==' '||X8=='\n'||X8=='\r'||X8=='\t'||X8=='\v'||X8=='\f'))IP++;}A ll zd(){us();ll Hb)Wr v;}Xe wv(){us()H Hb)X X8=='.'){IP++H f=0.1;Um){v+=Q1'0')*f;f*=0.1;}}Z v;}Xh N;A ll L0,qP;Q5<Y>Qv;Q5<ll>qR,x5,dx;Q5<Zk>SR;Q5<Yq>>xu,kj;A Yq>lo,hi;Xe jp,qB;Yz Zk sr Wy?0u:J0;}Q6 sv Wy?Hi:Q7)(J0&0x1FFFFu)*0.001;}Q6 rv Wy?Hi:Q7)(J0 U2*0.001;}Q6 wh(Y G){Z qB==0?Hi:log(I jp+G,1e-12));}Xe qw=Up;Q6 wi(Y G,Y qn,Y dG E qB==0)Z Hi;if(qn>Up||jp+G+dG<Up)Z wh(G+dG)-wh(G)H x=dG*qn;if(x>=0.05||x<=-0.05)Z wh(G+dG)-wh(G)Wr x*(Up-x*(0.5-x*(Up/3.0-x*0.25)));}Q6 dy(Y z Ws zc=z>-20.0?z:-20.0;zc=zc<Hi?zc:Hi;int32_t ww=(int32_t)(12102203.0f*(F)zc+1064986823.0f);F r;Zz&r,&ww,sizeof r)H v=z>-20.0?Q7)r:Hi;Z z>=Hi?Up:v;}Wk xd;A ll ji;A ll jq(Wc&p){ll ctx=0,c=ji;R a:p){c+=x5[a]*ctx;ctx+=qR[a];}Z c;}Xg yh(Wc&p,ll&Gi,ll&Ei){Gi=Ei=0;Z7+1<N Vn{Zk v=SR[Qu)Us*N+p[Vb];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xg dz(Wc&p,Y&G,Y&qH){ll Gi,Ei;yh(p,Gi,Ei);G=(Qn;}Xe d3(Wc&p Ws G,qH;dz(p,G,qH)Wr wh(G)-Q7)jq(p)/Q7)qP-0.002*qH;}Wk zx(Wc&p E(S)p Y8!=N)O Yq>q4(N,-1)Xk E Us<0||Us>=N||q4[Us]!=-1)O q4[Us]=k;}W5{if(q4[u]<Qd||q4[u]>Wh)O R U6)if(q4[u]>=q4[v])O}Ye}Zu rz{S o,p;X1 e,l;};A rz yl Q;A Yq>p3;Xh kk=0;Q5<Zm>kl,kd;Vz wx Ys{Z(kl[Qu)a*kk+(b>>6)]>>(b&63))&1ULL;}Vz wy Ys{J Zm*da=&kd[Qu)a*kk],*ab=&kl[Qu)b*kk]C w=0;w<kk;++w)if(da[w]&ab[w])Ye O}Vz p4 Ys{Z a!=b&&!wx(Kz&&I lo[a]+1,lo[b])<=L hi[a]+1,hi[b])&&!wy(Kz;}CW Xg j2(){Yq>km(N,0)J5 R U6)km[v]++;p3 Uk;Yq>st;W5 if(!km[u])st.Z3 u);Ve!st.Xq Ug=st.back();st.pop_back();p3.Z3 u)C U6)if(--km[v]==0)st.Z3 v)W8 W=(N+63)/64;kk=W;Zl<Zm>wz(Qu)N*W,0),gc(Qu)N*W,0)C H2[i]C U6){wz[Qu)u*W+v/64]|=Jh(v%64)C Ks)wz[Qu)u*W+w]|=wz[Qu)v*W+w];}}Y9 P v=p3[i]C u:kj[v]){gc[Qu)v*W+u/64]|=Jh(u%64)C Ks)gc[Qu)v*W+w]|=gc[Qu)u*W+w];}}kl=gc;kd=wz;M ym=[&](J Zl<Zm>&bs,S u){Yq>vh;R Ks){Zm x=bs[Qu)u*W+w];Ve x P b=Vy(x);vh.Z3 w*64+b);x&=x-1;}}Z vh;}C round=0;round<4;round++){Z5 jr=Zp R H2[i];Yq>d=ym(wz,u)X d.Xq)B Yq>hs;R v:d)hs.Z3 U5);sort(hs.Zy,hs.W9)U qm=Wh V4 k=0;k<hs Y8 Vn qm=L qm,hs[k]-(S)(k+1)J4 qm<Wh){Wh=qm;jr=true;}}Y9 P v=p3[i];Yq>a=ym(gc,v)X a.Xq)B Yq>ls;R u:a)ls.Z3 Qd);sort(ls.rbegin(),ls.rend())U qm=Wa V4 k=0;k<ls Y8 Vn qm=I qm,ls[k]+(S)(k+1)J4 qm>Wa){Wa=qm;jr=true;}Xb!jr)Y2}}Wk fl(J Zl<Wq>&kn,S q8,Yq>*vh=nullptr){Yq>km(N,0)J5 if(!kn[u])R U6)km[v]++;Zl<Yq>>ut(N+1);priority_queue<Hu>,Zl<Hu>>,greater<Hu>>>p5;M yo=Xd v,Qw E Wa<=k)p5.push({U5,v});Yv ut[Wa].Z3 v);}J5 if(!kn[u]&&km[u]==0)yo(u,q8);Yd=q8;k<N Vn{R v:ut[k])p5.push({U5,v});ut[k]Uk X p5.Xq)O M[h,v]=p5.Q4();p5.pop(J4 h<k)O if(vh)vh->Z3 v)C w:xu[v])if(--km[w]==0)yo(w,k+1);}Ye}V2<class w0,class d4>A Yq>vy(w0 ko,d4 d5){Yq>kq(N),bk(N),vm;Zl<Wq>kn(N)C Vf++v){kq[v]=kj[v]Y8;++bk[U5];}Ko P ql=0,w1=k Zg;w1<N;++w1){ql+=bk[w1]X ql>=w1-k+1)Y2}S qm=-1,zo=k?vm.back():-1;Y zl=Yl C Vf++v E kn[v]||kq[v]||Wa>k||U5>w1||U5<k U3 x=ko(zo,v)X x>zl){qm=v;zl=x;}Xb qm<0)Z{};vm.Z3 qm);kn[qm]=1;--bk[hi[qm]]C v:xu[qm])--kq[v];d5(qm);}Z vm;}A Yq>kr(J function<Y(S,S)>&ko){
Z vy(ko,[](S){});}A Yq>vz(Wc&fm){Yq>p6(N)Xk)p6[fm[k]]=k;Z kr(Xd,Km-Q7)p6[v];});}Xe v0=Up;Q6 wEdge Ys{Z sv(Kz-0.002*v0*rv(Kz;}Xe uu(Km qR[v]==0?1e18:Q7)x5[v]/Q7)qR[v];}HX A Zk qd Q8;Ym)Xh fn Q Xj;J6 yp;Zu r3{S v;r3(ll x=0):v(S(x)){}operator ll()Ja v;}Hn qc{Yq>p,q4;r3 PO[J7,PP[J7;Zk zs Xj={}U lw Xj={};ll zb=0,Gi=0,Ei=Wt G=0,qH=0,qn=Up;Zx ks(){G=(Qn;qn=(jp+G>=Up)?(Up/(jp+G)):2.0 Wd xv(Wc&r4){p=r4;q4.Xv N,0);Wb;zb=jq(p);yh(p,Gi,Ei);ks()Wd ze(Y0,S c){Vv<=c Vn{q4[Us]=k;PO[Vb=PO[k]+qR[Us];PP[Vb=PP[k]+x5[Us];}Yd=I a-1,0);k<=c Vn uv(k)Wd uv(Qw Ug=Us U v=k+1<N?p[Vb:N;zs[u]=v<N?Kb:0;lw[u]=X1(fn[X5)Ji qE()Ja wh(G)-Q7)zb*qw-0.002*qH W8 at(Qw)Ja(k<0||k>=N)?-1:Us;}Hn qu{S xh=0,a=0,b=0,c=0,py=0,pz=0,j=0;ll dC=0;};Yz Zk uw Ys{Z a<0||b<0?0u:qd[a][b]Q0 xl(Yc,Qy P Yx=Va;S pa=Xr(a-1),x1=V[a],xb=V[b-1],y1=V[b],yc=Ho],nc=Xr(c+1);Zk o1=uw(pa,x1),o2=uw(xb,y1),o3=uw(yc,nc),n1=uw(pa,y1),n2=uw(yc,x1),n3=uw(xb,nc);Wz)+(n2&qQ)+(n3&qQ))-Hc&qQ)Jf Qo);ll OA=Wo,PA=Wp,OB=Yj[c+1]W0[b],PB=Yn[c+1]W6[b];V5=OB*PA-OA*PB;}Vz qk(J1=c-b+1;if(d6<=d7){Vv<b Vn R y:xu[Xn]P q=Yo[y]X q>=b&&q<=c)O}}Yv{Yd=b;k<=c Vn R x:kj[Xn]P q=Yo[x]X q>=a&&q<b)O}}Ye}Vz vj(J1=c-b+1;Vv<b Jm+d7>hi[Xn])O Yd=b;k<=c Jm-d6<lo[Xn])O Z qk(Vc Q0 ux(Yb P*p=V.Vi+Vj,x=V6-Vj,y=Uj-V6,t Q X x<y){Zz t,p,Y1*x)W7(p,p+x,Y1*y);Zz p+y,t,Y1*x)We{Zz t,p+x,Y1*y)W7(p+y,p,Y1*x);Zz p,t,Y1*y);}K4 Q0 wj(Yc,Qy Qk;S Wj],a=Xr(p1-1),b=V[p1+1],c=V[p2-1],d=Xr(p2+1);Zk o1=uw(a,x),o2=uw(x,b),o3=uw(c,y),o4=uw(y,d),n1=uw(a,y),n2=uw(y,b),n3=uw(c,x),n4=uw(x,d);Wz)+(n2&qQ)+(n3&qQ)+(n4&qQ))-Hc&qQ)+(o4&qQ)Jf Xl+(n4 Qo+(o4 Xl);ll OM=Yj[p2]W0[p1+1],PM=Yn[p2]W6[p1+1];V5=(qR[y]-qR[x])*PM+qR[y]*x5[x]+OM*x5[x]-qR[x]*x5[y]-OM*x5[y];}Vz xw(Ya Qk,Wj]C z:xu[x]P q=Yo[z]X q>p1&&q<=p2)O}R z:kj[y]P q=Yo[z]X q>=p1&&q<p2)O}Ye}Vz v1(Ya Qk,Wj]X hi[x]<p2||lo[y]>p1)O Z xw(Vc Q0 wk(Yb){Ue(V[Vj],V[Va]);K4;}Yz S p7(RNG&zk E N<=1)Z 1;Zm r=Vu;Zk r5=Qx(r V1,r6=Qx r;S lim=(r6<3435973837u)?L Ui,12):(Ui)Wr 1+Q2 r5*Qx lim)V1;}Q5<Yq>>q7;A Yq>v2,jd;Xe v3 Q,vi Q,qo Q8,je,uy,kt;Xh q0;Xe bl Q8,gf;A ll d8 Q8;Xh d9 Q,w2 Q;Xg uz(){W5{S l=0,n=0;ll a Q;Wu)if(u!=v E wx(Qe||U5<=Qd)++l;X2!wx(v,u)&&Wa<Wh)a K0=qR[v]*x5[u]-qR[u]*x5[v];}sort(a,a+n);ll*p=d8[u];p[l]=0;Z7<n;++k)p[l+Vb=p[l+k]+a[k]U x=d9[u]=I l,Qd),y=w2[u]=L l+n,Wh);ll z5=*min_element(p+x,p+y+1);Yd=x;k<=y Vn Us-=z5;}W5 Wu P l=I d9[u],d9[v]-1),r=L w2[u],w2[v]-1)X l>r){bl[X5=1e5;B}M f=Xd k){Z d8[u][k]+d8[v][Vb;};Ve l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yv r=m;}bl[X5=qw*f(l);}}Xg jj(Y t){je=.72;uy=.55;kt=.48;q0=4;R u=0;u<N;++u)R Vf++v)qo[X5=p4(Qe?sv(Qe*t-Hj*rv(Qe-gf*bl[X5:-1e9;Hw<q0;K5,V3=qm;R Z0++j Ws q=z6%2?qo[j]H8[j]X q>qm)V3=qm,qm=q;X2 q>V3)V3=q D qm<-10)qm=0;if(V3<-10)V3=qm;Y&x=z6%2?vi[i]:v3[i];x=.55*x+.45*(uy*V3+(1-uy)*qm);}}}Xg js(Yc){Hw<2;K5;R Z0++j E Yo[z6%2?i:j]==1+Yo[z6%2?j:i]U3 q=z6%2?qo[j]H8[j];qm=I q,qm)D qm<-10 U3&x=z6%2?vi[i]:v3[i];x=(x+qm)*.5;}}}Xg zy(){q7.Xv N,{}Vs++a Kc&ja=q7[a]C b=0;b<N;++b)if(p4(Kz)ja.Z3 b)U ql=L 24,S(ja Y8));partial_sort(ja.Zy,ja.Zy+ql,ja.W9,Xd x,S y){Z qo[a][x]-je*vi[x]>qo[a][y]-je*vi[y];});ja.Xc(ql);}v2.Xv(Zn)N*24,0);jd.Xv N,0 Vs++a){jd[a]=(S)q7[a]Y8;Hk(q7[a].Zy,q7[a].W9,v2.Zy+Qu)a*24);}}Zu p8{S qs Q[16];T Wq gg Q[16][16],x6 Q[16];Zx vn(){Y9)Jo<ql;j Jv n=0;Z7<ql Vn if(qs[i][k]>=0&&qs[i][k]!=qs[Vp)gg[Vp K0=k;x6[Vp=n;}}S p9(S i,S j,T ua P n=x6[Vp;Z n?gg[Vp[(ua*n)>>8]:j W8 ql=0,qj=Wt ke[16]{};Zx nb(Yc,Y ku E ql==16
P bn=0,nd=-1,w3=Jj r7[16]{};Z7<Ui;++k Kc ja=qs[Xn]Kp<16;j++)r7[j]+=ja[j]==V[Vb;}Z6<16;i++E r7[i]>nd)nd=r7[i],bn=i;if(ke[i]<ke[w3])w3=i;}qj=nd*10>=N*9?bn:w3;if(ku<ke[qj])Z;}ke[qj]=ku;U7)qs[Vk]][qj]=Xr(i+1);qj=(qj+1)&15;ql=L ql+1,16);vn();}};A p8 qg;Xh za Q,zf Q;Xh ub Q,xx Q,na;Xh gh,v4;Xe gi,yq;Xg j3(V7&zk E N<4)Z;Xe ev Q,w4 Q;Z6+1<N;++i P a=Vk],b=Vk+1];ev[i]=sv(Kz Vw(Kz U w5 Yp j=0;j<Xs;j++)w5+=qg.qs[a][j]==b;ub[a]=w5;ev[i]+=gi*(Uf+40*X4)*w5/16.;w4[i]=ev[i];}na=0;ub[V.back()]Yp Zo if(ub[j]<gh)xx[na++]=j;S gj=((Ui)*58)/100;X3(w4,w4+gj,w4+(Ui))H thr=w4[gj]U q8=0;U7 E i+1==N||ev[i]<thr||i-q8+1>=16||!Vo(16)){Yd=q8;k<=i;++k){za[Xn]=i-k+1;zf[Xn]=k-q8+1;}q8=i+1;}}}Xh v5 Q,xe=0;Xe yr Q;Xg kv(Yc){A pair<Y,S>xa Q;S n=0;Z7+1<N;++k P a=Xn,b=V[Vb H v=sv(Kz Vw(Kz;xa K0={v-I v,yr[a])-kt*vi[b],a};}xe=I 1,L n,N/10));X3(xa,xa+xe-1,xa+n);Z6<xe;++i)v5[i]=xa[i].V3;}Wk kf(V7&zk,Qy,T qe=0){Zm r0=Vu;Zk b0=Qx(r0 V1,b1=Qx r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)P x=Q2 b1*Qx N)V1,y;{Yh xb=Yo[v5[((b1 U0)*Qx xe)U0]],msk=-(S)((xe!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yh px=V[x];J Zk cs=L qe?qe:24u,Qx jd[px]);Zm r1=Vu U v6=0;if(qe Hs&&(r1 V1<1073741824u P v=qg.qs[px][Vo(Xs)U8 y=X7;}X2!cs||Qx(r1 V1<687194767u)y=Q2 Qx r1*Qx N)V1;Yv{Zk k1=1u+Qx(((Zm)Qx r1*cs)V1 U ys=v2[Qu)px*24+Vo((S)k1)];y=Yo[ys&0xFFFF];v6=ys U0 D Ww Zm r2=Vu U r8=(qe||Qx(r2 V1<2576980378u)?L 6,N):N;S j4=1+Q2 Qx r2*Qx r8)V1 Jw lt=x<y;Z5 sd=(r2&1ULL)!=0;if(v6&&((r2>>40)&3ULL))sd=(v6==2)X qe&&((r2>>42)&7ULL)<3ULL P r9=sd?za[V[y]]:zf[px];j4=r9 W8 a1=sd?x+1:I 0,x-j4+1),b1p=sd?y:x+1,c1=sd?L Ui,y+j4-1):y-1;S b2=sd?L x,y+j4):I y+1,x-j4+1);V8=0;Vj=lt?a1:y;V6=lt?b1p:b2;Va=lt?c1:x;xl(Vc;Ye}if(N>=3&&b1<1073741824u P p1=Vo(N),d=1+p7(zk),p2=p1+d;if(p2>=N)O V8=1;Vj=p1;Va=p2;V6=-1;wj(Vc;Ye}Zk rl=Qx(Vu V1 U jz=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jz=4+Vo(5)U d=p7(zk),i=Vo(N)Jw fw=(Vu&1ULL)!=0;V8=0;Vj=fw?i:i-d;V6=fw?i+jz:i;Va=fw?i+jz+d-1:i+jz-1;if(Vj<0||V6<=Vj||Va<V6||Va>=N)O xl(Vc;Ye}Vz hc(V7&zk,Qy,S ka,S uc){Zm r=Vu U x=Vo(N),y X(r&7)<2&&xe)x=Yo[v5[Vo(xe)]]U u=V[x]X(r&24)&&K1)y=Yo[v2[24*u+Vo(1+Vo(L 12,K1)))]Xu];X2(r&J8 Hs P v=X6[Vo(Xs)U8 y=X7 We y=Vo(N)X Ww Y0=L x+1,y),c=I x+1,y)U p=1+Vo(ka),q=1+Vo(ka)X(r&192)==0)p=za[V[y]],q=zf[u]X((r>>12)&15)<(T)uc)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q We b=a+p,d=c+q;if(a<0||b>=c||d>N)Kt=d-1;m.j=c;M bo=Vq P x=Xr(i-1),y=Xr(j-1),v=Xr(i),w=Xr(j)H9(y,w),t=sr(x,w),z=La);};bo(a,c);bo(b,d);V5=(Yj[d]W0[b])*(Yn[c]W6[a])-(Yn[d]W6[b])*(Yj[c]W0[a]);Ye}Vz ud(Ya Qm;Vv<b Vn R v:xu[Xn])if(X7>=b&&X7<d)O Yd=c;k<d Vn R v:kj[Xn])if(X7>=b&&X7<c)O Ye}Vz w6(Ya Qm;Vv<b Jm+d-b>hi[Xn])O Yd=c;k<d Jm+a-c<lo[Xn])Q9 xr=d-c-(b-a)X xr)Yd=b;k<c Jm+xr<lo[Xn]||k+xr>hi[Xn])O Z ud(Vc;}Xg wl(Yb Qm;S ue Q;M p=V.Vi;Hk(p+a,p+b,ue);Hk(p+c,p+d,Kq)W7(p+a+(d-c),p+b,(c-b)*Y1);Hk(ue,Kq,p+d-(b-a));Hk(Kq,Kq+(d-c),p+a);s.ze(a,d-1);}Vz v7(Ya){Z V8==2?w6(Vc:V8==0?vj(Vc:v1(Vc Q0 j5(Yb E V8==2)wl(Vc;X2 V8==0)ux(Vc;Yv wk(Vc;Uq);}Q6 jk(Ya,S w7,Y qf=Up E w7==0)Z-Q7)V5*qw;Xz v=wi(s.G,X4,Q7)m.py*0.001)-qf*Q7)V5*qw-Q7)Qz*2e-6;Z(Wf+V5>qP&&V5>0)?Yl:v;}Xe u0(V7&zk,S w7 Ws fo=Jj ne Yp it=0;it<4000&&ne<600;it++){qu m X!kf(Qg)U3 d=jk(s,m,w7)X d<0&&isfinite(d)){fo+=-d;ne++;}}Z ne?(fo/ne)/0.9:1e-6;}A qc jb;Xe j6=Yl;Xg qp(Yc E Wf>qP)Z;Y f=s.qE(J4 f>j6){j6=f;jb=s;}}Zu qb{J9 qr=1000000;Z5 zt=Zp S qy=0,q1 Q={},qO[J7,zi Q
;Ym)X1 w8[528]{},w9[528]{},qo[528]{},nf[32],ng[32];Zx ni(Y0,S e){R g=a>>4;g<=(e-1)>>4;g++)nf[g]=nj(*Ux(w8+16*g)),ng[g]=nj(*Ux(w9+16*g))Wd nk(Yc){Ko P&w=zi[Xn];w=Xy w+(qO[k]?2:-1),4,20);}xv(s);Ko)q1[Vb=q1[k]+qO[k];qy=q1[N];}Xh qv(S v,Qw){Z I{0,Wa-k,k-U5})Wd kg(Yc,Qw P v=Xn;w8[k]=Wa-k;w9[k]=k-U5;qo[k]=zi[v];qO[k]=qo[k]*qv(v,k)Wd xv(Yc){Ko)kg(s,k);Yd=N;k<528 Vn w8[k]=w9[k]=-9999;R g=0;g<32;g++)nf[g]=ng[g]=-9999;ni(0,N)W8 zg(J Qy)Ja qy?q1[Uj]-q1[Vj]:0 W8 fp(Y0,S e,S sh)J{S z=0;Vv<e Vn{Yh d=I{0,w8[k]-sh,w9[k]+sh}J4 d>8)Z qr;z+=d*qo[k];}Z z W8 v8 Yw,S e)J{A J VH id=Qq,7,8,9,10,11,12,13,14,15};T wm[2][2]={}C r=K6=r?a-b:e-b,z7=r?b:a,to=r?e:b,g0=z7>>4,g1=(to-1)>>4,i0=(z7+15)>>4,i1=to>>4;R h=g0>>4;h<=g1>>4;h++){VH x=(Ux nf)[h]-sh,y=(Ux ng)[h]+sh;x=x>y?x:y;J VH q=id+X9(h*16)X!nm((x>8)&(q>=i0)&(q<i1)))Z qr;wm[r][h]=hd((x>0)&(q>=g0)&(q<=g1));}Xb!(wm[0][0]|wm[0][1]|wm[1][0]|wm[1][1]))Z 0;VH fo{},bad{}C r=K6=r?a-b:e-b,z7=r?b:a,to=r?e:b;R h=0;h<2;h++)for(T f=wm[r][h];f;f&=f-1,H0 g=h*16+(Vl(f)>>1);J VH k=id+X9(g*16);VH u=(Ux w8)[g]-sh,v=(Ux w9)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=z7)&(k<to)?u:(VH){};bad|=u>8;fo+=u*(Ux qo)[g];}Xb!nm(bad))Z qr;VI t=((VI)fo<<16 U0)+((VI)fo U0)Wr t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}V2<class nn>S xp(Ya,S kw,nn)J{if(zt)Z 0;J Yf=Va,j=m.j,d=c+1;S z;if(V8==2){z=0;Yh t[3][3]={{a,b,d-b},{j,d,a-j},{b,j,d-j-b+a}}Zg M&q:t){Yh x=fp(q[0],q[1],q[2]J4 x==qr)Z x;z+=x;}Z z-kw D V8 P Vd[c],u=qv(x,c),v=qv(y,a)X I Qe>8)Z qr;Z qo[a]*u+qo[c]*v-qO[a]-qO[c]D w9[a]+c-b+1>8||w8[b]+b-a>8)Z qr;z=v8(a,b,d)Wr z==qr?z:z-kw Wd jl(Ya,S q6 E zt)Z;Yh bp=qy;qy+=q6;Yh a=Vj,c=Va;if(V8==1){kg(s,a);kg(s,c)We Vv<=c;++k)kg(s,k);ni(a,c+1)X qy){Yd=bp?a:0;k<=(bp?c:Ui);++k)q1[Vb=q1[k]+qO[k]X bp&&q6)Yd=c+2;k<=N Vn q1[k]+=q6;}}};Xe gk;A Xz uf=0.253,gl=1.29,u1=1.16;A Xz he=2.4;Xg mc(Yc,S u P i=Wn,ql=Wt r=1./(W3)H xa[24],zz=0.002+100.0*X4;S*ja=v2.Vi+24*u;R v:q7[u]P j=X7,p=Xr(j-1)H uv=sv(Qe Vw(Qe,hf=sv(p,v)Vw(p,v)U dv=V9(v,i+(i<j)),du=V9(u,j-(i<j));ll rh,ri;if(i<j){ll om=Yj[j]W0[i+1],pm=Yn[j]W6[i+1];rh=qR[v]*pm-x5[v]*om;ri=om*x5[u]-pm*qR[u]We{ll om1=Yj[i+1]W0[j+1],pm1=Yn[i+1]W6[j+1],om2=Yj[i]W0[j],pm2=Yn[i]W6[j];rh=om1*x5[v]-pm1*qR[v];ri=qR[u]*pm2-x5[u]*om2 Ji gm=zz*L 0.5,0.06*dv)+Xy 0.65*Y(rh)H1)H gn=zz*L 0.5,0.06*du)+Xy 0.65*Y(ri)H1)U ys=((gm<=gn?2:1)<<16)|v;Y yt=p<0?0:hf-v3[p]H zl=uv-gk*bl[X5-kt*yt-(1-kt)*vi[v]*je-L gm,gn)-zz*(0.25*abs(i-j)/N)X p>=0)zl-=yq*zz*(ub[p]/16.0)X v==q7[u].front())zl+=.35*zz;Y z=uv*r,reg=z-(vi[v]+v3[u])*r,di=abs(i+1-j),hg=r*bl[X5 H pu=ri*(r*qw),pv=rh*(r*qw)H kx=Xy L pu+.1*du,pv+.1*dv),-1.,3.)H xt=.29*L 8.,.2*L du,dv))-.74*Jk.2*du)-.54*Jk.2*dv)H xy=1.9*z+3.02*reg-1.16*I 0.,reg)-1.18*yt*r-1.37*Jk hg);xy+=xt-.4*L 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q7[u].front());xy-=gl*(p>=0?ub[p]/16.:0.);xy-=u1*(.39*Xy pu,-1.,3.)+.25*Xy pv,-1.,3.)-.24*Xy L pu,pv),-1.,2.)+.71*kx+.51*Xy kx,0.,2.));zl=(1.-uf)*zl*(r*4.9)+uf*xy-he*(i+1==j)U k=ql++;Ve k&&xa[k-1]<zl){xa[k]=xa[k-1];ja[k]=ja[k-1];--k;}xa[k]=zl;ja[k]=ys;}}Xe jt(Yc Ws fo=Hi;R Vf++v)fo+=abs(Y(qR[v])*Yn[N]-Y(x5[v])*Yj[N])*qw;Z Xy 0.003*N/(fo+0.1),0.45,4.0);}Xh ky Q[32],md[25][32];Xg me(S u,T sh P cs=L sh,(T)K1);Z6<32;++i P h=md[cs][i];ky[u][i]=cs?v2[u*24+h]:u;}}Xg mf(T sh){Z6<=N;Xx qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Ws gp=0,g=Jj j Yp i=1;i<=k;++i)g+=Up/i;Z6<k;++i){gp+=g/k;g-=Up/(i+1);Ve j<32&&(j+.5)<32*gp)md[k][j++]=i;}}R u
=0;u<N;++u){me(u,sh)C Vf++v)Kb=(Je);}}Xh mg=2,hh=6,mh=3;Vz gq(V7&zk,Qy){Zm r=Vu U u=U4 Zm(Zk(r))*N)V1 X S(r>>Ku(r U0 Xu)*na)U0];X2(r&3)==0&&xe)u=v5[((r U0 Xu)*xe)U0]U id=0,x=Wn,e=ky[u][(r>>35)&31]U v=e Xu;if(U4 r>>47)&7)<mg Hs){id=((r>>56)*Xs)>>8;v=X6[id]X v<0||Xr(x+1)==v){id=qg.p9(u,id,(r>>4)&255);v=X6[id U8}e=v W8 y=X7 X Ww Z5 xm=x<y;Z5 q9=((e U0)&&((r>>40)&3))?Z5(e U2:Z5(r>>42&1)U j4=1+U4(r>>50 Xu)*hh)>>14)X U4 r>>43)&7)<mh)j4=q9?za[v]:zf[u];{if(q9?(x+S(xm)<Wa-8||x+S(xm)>U5+8):(y-S(xm)<Qd-8||y-S(xm)>Wh+8))O Xb!(e U0)&&mg>S(r>>47&7)Hs P bq=id;j4=1;if(q9){Ve y+j4<N&&qg.qs[V[y+j4-1]][bq]==V[y+j4])++j4 We{Ve x>=j4&&qg.qs[V[x-j4]][bq]==V[x+1-j4])++j4;}}S z=q9?y+j4:x+1-j4;Y0=Vj=xm?L x+1,I 0,z)):y;S b=V6=xm?(q9?y:x+1):L x,I y+1,z))U c=xm?I y,L N,z)):x+1;Va=c-1;S i=a?V[a-Kh,j=V[b-1],k=Ho-1],qS=V[a],qO=V[b],qM=c==N?N:Ho];Zk g=qd[i][qO]+qd[j][qM]+qd[k][qS],h=Vm[i]+Vm[j]+Vm[k];m.py=S(g&Yu-S(h&Yu;Qz=S(g Xl-S(h Xl;V5=(Yj[c]W0[b])*(Wp)-(Yn[c]W6[b])*(Wo);Ye}Xh kh Q[6],xc Q,fp;Xe gs,x7;A X1 jf Q8;Yz S kz(Yc,Y0,S c Ug=V[a-1],v=Ho-1],Vd[c]Wr jf[u][y]+jf[v][x]-jf[u][x]-jf[v][y];}Xg ug(Yc,S u P a=Wn+1,n=0,k[6]X a<N)R z=0;z<K1;z Jv b=Yo[v2[24*u+z]Xu]U d=abs(b-a)X!b||d<2 Wg v=V[b-1],Vd[b]U qS=V9(x,b)+V9(y,a)U qP=V9(u,b-1)+V9(v,a-1)U g=kz(s,Kz-S(gs*28000*Q7(d)/N+.16*L 9,L qS,qP)))J4 n>=6&&g<=k[5]Wg t=L n,5);Ve t&&k[t-1]<g)k[t]=k[t-1],kh[u][t]=kh[u][t-1],--t;k[t]=g;kh[u][t]=y;n=L 6,n+1);}xc[u]=n;}Vz gt(V7&r,Qy,S ka,S uc Ug=Xi(N),x=Wn+1 X!xc[u]||x>=N)Q9 y=Yo[kh[u][Xi(1+Xi(xc[u]))]]X x>y)Ue(x,y)X!x||x+1>=y)O Y0=0,b=0,c=0,d=Wt qm=-1e99;Jo<fp;j++){Zm w=Kd U i=1+U4(w V1*ka)V1 U k=(w&15)<(T)uc?i:1+U4(w>>8 Xu)*ka)U0)U qS=x-(w&16?i:0),qM=y-(w&16?k:0),qP=qS+i,qO=qM+k X!qS||qS<0||qP>=qM||qO>=N Wg f=w&16?kz(s,qS,qM):kz(s,qP,qO);ll zb=(Yj[qO]W0[qP])*(Yn[qM]W6[qS])-(Yn[qO]W6[qP])*(Yj[qM]W0[qS])H q=f-zb*x7;if(q>qm)qm=q,a=qS,b=qP,c=qM,d=qO,V5=zb D!a)Kt=d-1;m.j=c;M jc=Vq P x=K2,y=V[j-1],v=Vk],w=V[j]H9(y,w),t=sr(x,w),z=La);};jc(a,c);jc(b,d);Ye}Xe k2[4096];Xh mi,mj;Vz fan(V7&r,Qy,Xw gu,Y&zm){Zm a=Kd,b=Kd U u=U4 Zm(Zk(a))*N)V1 X S(a>>Ku(a U0 Xu)*na)U0];X2!(a&3)&&xe)u=v5[((a U0 Xu)*xe)U0]U i=Wn+1,e=ky[u][a>>35&31],v=e Xu;if(S(a>>46&7)<mg Hs){v=X6[(a>>56)*Xs>>8 U8 e=v W8 j=X7 X i==j||i-1==j)O Z5 q9=e U0&&(a>>40&3)?Z5(e U2:Z5(a>>42&1)X q9?V9(v,i-(i>j))>8:V9(u,j-(i<=j))>8)Q9 x=i==N?N:Vk],y=!j?N:V[j-1];ll q=Yj[j]W0[i],p=Yn[j]W6[i]H qJ=qw*qf*p,qI=qw*qf*q;S j4=S(a>>43&7)<mh?(q9?za[v]:zf[u]):1+U4(a>>50)*mj)>>14)U mn=i<j?(q9?j+1:0):j+1,mx=i<j?(q9?N:i-1):i-1;if(mn>mx)O Qw=q9?L mx,j+j4):I mn,i-j4);Zk l=Kb,h=Vm[u]+Vm[y];Xz zz=X4*Uf;Y th=1/z2,qm=Jj ml=-1;Qi<mi;t Jv w=k+(q9?t:-t)X w>mx||w<mn)w=q9?mn+t-1:mx-t+1;if(w<mn||w>mx)Y2 S o=w?V[w-Kh,d=w<N?V[w]:N;Zk ge=l+qd[y][d]+qd[o][x],kw=h+Vm[o]U dg=S(ge&Yu-S(kw&Yu,dr=S(ge Xl-S(kw Xl H z8=k2[b&4095]*th;Y z=gu+dg*zz-dr*2e-6-(Yj[w]W0 W1*qJ+(Yn[w]W6 W1*qI+z8;if(z>qm){qm=z;zm=z8;ml=w;m.py=dg;Qz=dr;Y2}b>>=12 D ml<0)O k=ml;Vj=L{i,j,k});Va=I{i,j,k})-1;V6=i+j+k-Vj-Va-1;V5=(Yj[k]W0 W1*p-(Yn[k]W6 W1*q;Ye}Xh uh,v9;Wk hj(Yb,qb&w,Y z8,Kn,RNG&r P Yx=Uj;Z5 zr=b-a<c-b;if(L b-a,c-b)>4||c-a<3)O Zm wn[8]={}Hl&ja=zr?kd:kl;M jc=Xd v Kc*p=&ja[kk*v]C z=0;z<kk;z++)wn[z]|=p[z];}U l=zr?b:a,h=zr?c:b;Yd=zr?a:b;k<(zr?b:c)Vn jc(Xn)U p Q,t Q,n=0,f=0;Z5 mm=v9&&Xi(16)<v9;S j7=-1;R d=0;d<h-l;d Jv k=zr?l+d:h-d-1,x=Xn;Z5 mo=wn[x>>6]>>(x&63)&1 X!mo&&mm&&k==j7){mo=true;jc(x)D mo E n>=uh)O t K0=x;if(mm&&
((zr?za[x]:zf[x])>1))j7=k+(zr?1:-1)We p[a+f++]=x D!n||!f)O if(zr){Hk(V.Zy+a,V.Zy+b,p+a+f);Hk(t,t+n,p+c-n)We{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hk(V.Zy+b,V.Zy+c,p+a+n)W8 dg=0,de=0,xp=-Jy,u=Xr(a-1),v=u;ll po=Yj[a],dc Yp i=a;i<=c;i Jv x=i==c?Xr(c):p[i],y=Xr(i);Zk j=sr(u,x),k=sr(v,y);dg+=S(j&Xp-S(k&Xp;de+=S(j U2-S(k U2;u=x;v=y;if(i==c)Y2 S d=V9(x,i)X d>8)O xp+=d*w.zi[x];dc+=(po-Yj[Yo[x]])*x5[x];po+=qR[x]D Wf+dc>qP||dg*Ud-de*2e-6-qf*dc*qw+z8<=qa*xp)O Hk(p+a,p+c,V.Zy+a);s.ze(a,c-1);Wf+=dc;s.Gi+=dg;s.Ei+=de;s.ks();w.jl(s,m,xp);Ye}Xe yu[65536],br,vo;Xh gv,bt;Wk mp(V7&r,Qy,Xw qa,Y&zm P a=(xe&&Xi(4)==0)?(Yo[Qs]+1)%N:Xi(N)U jz=L N-a,Xi(16)<bt?za[V[a]]:1+Xi(gv))U b=a+jz,Vd[b-1],fe=0,ff=N-jz;R i=a;i<b;i++Ug=Vk];fe=I fe,Qd-i+a);ff=L ff,Wh-i+a)C v:kj[u])if(X7<a)fe=I fe,X7+1)C U6)if(X7>=b)ff=L ff,X7-jz)D fe>ff)Q9 l=Xr(a-1),h=Xr(b)Hl zl=Vq){Zk z=uw(K3 Wr S(z&Yu*X4*Uf-S(z Xl*2.e-6;}H je=qf*qw*(Wp),bu=qf*qw*(Wo)H c0=zl(l,x)+zl(y,h)-zl(l,h)-je*Yj[a]+bu*Yn[a];T hl=Kd Xu;Y qN=br/z2,ss=Jj q4=-1;Y qm=c0+qN*vo*yu[Kd Xu]-L 2.e-3,qa*8);Yd=fe;k<=ff+jz;k++E(k>=a&&k<=b)||(k<a?k:k-jz)<fe||(k<a?k:k-jz)>ff Wg i=Xr(k-1),j=Xr(k)H z=zl(i,x)+zl(y,j)-zl(K3-je*Yj[k]+bu*Yn[k]H nx=yu[(hl+k)Xu]*qN;if(z+nx>qm)qm=z+nx,q4=k,ss=nx D q4<0)O Vj=L a,q4);Va=I b,q4)-1;V6=q4<a?a:b;xl(Vc;zm=I 0.,ss);Ye}Xh no,u2 Q[12],nr Q;Xg zp(){Wu P n=Wt p6[12]J5{if(qo[X5<-1e6 U3 x=qo[X5-je*v3[u]U t=L 11,n)X n==12&&x<=p6[11])B Ve t&&x>p6[t-1])p6[t]=p6[t-1],u2[v][t]=u2[v][t-1],t--;p6[t]=x;u2[v][t]=u;n=L 12,n+1);}nr[v]=n;}}Xh k3;Xe jm,zj,k4;Xe yv,mr,ms,z9;A array<ll,3>mt[24];Xh q3;Xh np,k5;Xe yw;A Vg fs Q8;Xh bv,mv;V2<class qN,class qC>AL Yz Zx swing(qN*qS,S x,S y,S W4,S V3){qN t[528];Yh n=x+y,W=32/sizeof(qN)Hl zm=[](qN*to,J qN*z7,S n,qN jc)AL{S i=0;qC v Zg;i+W<=n;i+=W){Zz&v,z7+i,J8;v+=jc;Zz to+i,&v,32)D i<n E n>=W){Zz&v,z7+n-W,J8;v+=jc;Zz to+n-W,&v,32)We for(;i<n;Xx to[i]=z7[i]+jc;}};zm(t,qS,n,0);zm(qS,t+x,y,W4);zm(qS+y,t,x,V3)Q0 ui(Hy Qy,S q6 E w.zt){j5(Vc;Z;}Yh a=Vj,x=V6-a,y=Uj-V6,n=x+y,e=a+n,q=L x,y)U*p=V.Vi X q<=4){A Wl id=Qq,7};A J VS is=Qq,7}Jw up=x<=y;Yh l=n-q,z7=up?q:-q,W4=up?0:q,c6=a+(up?l:0),hn=up?a:V6;Yh dO=up?S(Yj[a]W0[V6]):S(Yj[e]W0[V6]),dP=up?S(Yn[a]W6[V6]):S(Yn[e]W6[V6])U wo[4];Z7<q Vn wo[k]=p[hn+k]U*J TO=(S*)Yj+1,*J TP=(S*)Yn+1;M xr=Xd o)AL{Yh k=a+W4+o;Wl in=id<l-o;J VS is2=is<X9(l-o)Hl nq=Xd*qS,S jc)AL{VI v,w;Zz&v,qS+k+z7,J8;Zz&w,qS+k,J8;v=in?v+jc:w;Zz qS+k,&v,J8;}Hl nu=[&](X1*qS,S jc)AL{VS v,w;Zz&v,qS+k+z7,16);Zz&w,qS+k,16);v=is2?v+X9(jc):w;Zz qS+k,&v,16)Wr v;};nq(p,0);nq(TO,dO);nq(TP,dP);nu(w.w8,z7);nu(w.w9,-z7);nu(w.qo,0);}X up)R o=0;o<l;o+=8)xr(o);Yv R o=(l-1)&~7;o>=0;o-=8)xr(o)U uo=TO[c6-1],up2=TP[c6-1];Z7<q Vn{Yh v=wo[k],z=c6+k;J M&f=yl[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.w8[z]=f.e-z;w.w9[z]=z-f.l;w.qo[z]=w.zi[v];}Vv<e Vn Yo[Us]=k We{S*z=p+a,t Q X x<y){Zz t,z,Y1*x)W7(z,z+x,Y1*y);Zz z+y,t,Y1*x)We{Zz t,z+x,Y1*y)W7(z+y,z,Y1*x);Zz z,t,Y1*y);}ll o=Yj[a],r=Yn[a];Vv<e;k Jv v=Us;M&z=yl[v];X7=k;Yj[Vb=o+=z.o;Yn[Vb=r+=z.p;w.w8[k]=z.e-k;w.w9[k]=k-z.l;w.qo[k]=w.zi[v];}}w.ni(a,e)U bp=Hp;Hp+=q6;if(bp||Hp P q8=bp?Jl[a]:0;Vv<e;k+=8){VS u,v,c;Zz&u,w.w8+k,16);Zz&v,w.w9+k,16);Zz&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yt(u,VI);Zz w.qO+k,&d,J8;}Vv<e Vn Jl[Vb=q8+=w.qO[k]X Hp E!bp)fill(Jl+1,Jl+a+1,0)X!bp)fill(Jl+e+1,Jl+N+1,q8);X2 q6)Yd=e+1;k<=N Vn Jl[k]+=q6;}Xb Vj)s.uv(Vj-1);s.uv(Vj+
y-1);s.uv(Va);Uq);}Zu vp{S u3 Q[16],qj=0;Z5 xx=Zp Zx xz(){W5 Yy(u3[u],16,-1)J5 Qi<Xs;t Jv v=X6[t]X v>=0)u3[v][t]=u;}}Zu nv{S i,j,k;}U gw(Yc,S g,nv*ho,S rj E!xx||Xs<4)Z 0;Yh u=V[g-1],v=V[g]U m=0,l=0,r=0,kw[4],vh[4],t=qj;M nw=Vq,Qw E i<j?(k<i||k>j):(k>j&&k<i))ho[m++]={i,j,k};}X++qj>=Xs)qj=0;M jc=Vq,S t P a=K2,b=V[j]U h=i-1,k=j+1;h=I 0,i-zf[a]),k=L N,j+za[b]);nw(i,j,k);nw(i,j,h);};constexpr S wp=2;R z=0;z<Xs;z++){t=(t+1==Xs?0:t+1);Y0=u3[v][t],b=X6[t]X a==u||b==v Wg i=a==-1?-1:Yo[a]+1,j=b==-1?-1:Yo[b]X i==-1&&j==-1)B Z5 p=l<wp&&a!=-1&&i!=g+1,q=r<wp&&b!=-1&&j+1!=g;R x=0;x<l;x++)if(kw[x]==a)p=Zp R x=0;x<r;x++)if(vh[x]==b)q=Zp if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nw(g,j,i)X p){kw[l++]=a;jc(i,g,t)D q){vh[r++]=b;jc(g,j,t)D l>=wp&&r>=wp)Y2}Z m;}}zv;Zu Tide{S at=2048;Vg gx[32768]U xz(ll c,ll g,ll e)J{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Z5 mw(Ya,Y wq)Ja Vg(at-gx[xz(Wf+V5,s.Gi+m.py,s.Ei+Qz)])<=32 Wd x0(Yc){gx[xz(Wf,s.Gi,s.Ei)]=++at;}}vk;Xh vq[24][3],bw[24][3];Zu hp{Y zh=0,u4=0,kb,j8,ju,z5=0,rr[Hm,bb[Hm;F rf[Hm,bf[Hm;Zx xv(){zh=0 Wd jl(Yc,Y q2){kb=Ud;j8=W3 H x4 Q;X0(v3,N,rr);X0(vi,N,bb);rr[N]=bb[N]=-1e9;Z7<Ui;k++Ug=Xn,v=V[Vb;T e=Vm[u];x4[k]=v3[u]+vi[v]-(e&Yu*kb+(e Vh W8 x=Ui-I 1,N/J8;X3(x4,x4+x,x4+Ui)H h=x4[x]+.035*j8 X!z5)z5=h;Yv z5+=.22*(h-z5);u4=I.03*j8,z5);zh=.855;zh*=Xy.958-q2,0.,.16)*6.25;ju=.70*j8;R u=0;u<=N;u++)rf[u]=F(rr[u]-u4),bf[u]=F(bb[u]);}Z1 F c7(S u,S v,Zk e)J{Y z=rr[u]+bb[v]-(e&Yu*kb+(e Vh;Z F(zh*Xy z-u4,0.,ju));}Z1 Y yx(S x,S y,S z,S qS,S qP,S qM,Zk e,Zk f,Zk g,Zk h,Zk i,Zk j)Ja c7(x,qP,e)+c7(y,qM,f)+c7(z,qS,g)-c7(x,qS,h)-c7(y,qP,i)-c7(z,qM,j);}Z1 Y jc(Ya)J{if(!zh||V8)Z 0.;Yf=Va;S x=a?V[a-Kh,y=V[b-1],z=Ho],qS=V[a],qP=V[b],qM=c+1<N?Ho+Kh;Z yx(x,y,z,qS,qP,qM,qd[x][qP],qd[y][qM],qd[z][qS],Vm[x],Vm[y],Vm[z]);}}z3;Xg uj(Z4){Xz es=29000/(X4*100+Hj);yp=1/es;Y7 sf=Ud*es,rf=2e-6*es,st=z3.zh,li=z3.ju*es;Y9){Y7 a=st?z3.rf[i]*es:0;F b Xj U1 b[j]=st?a+z3.bf[j]*F(es):0;J Zk*q=qd[i]U*o=fn[i];Y7 rs=v3[i]*es;Ka{F v=S(q[j]&Yu*sf-S(q[j]Xl*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;F k=L 32000.f,I 0.f,rs+F(vi[j])*F(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xu)|S(k)<<16;}o[N]=0;}Yy(fn[N],512,0);s.Wb;}Zu bx{Zu Way{T X9 a,b;Hn hq{Way fg[2];};hq gy Q8;Zu yy{X9 i,j,x,y;};yy x0(Ya,S g P l=Vj,c=V6,h=Uj;S zg=g==l?h:g==c?l:c,gz=g==l?c:g==c?h:l;Y0=V[g-1],b=V[g],x=Xr(zg-1),y=Xr(gz)Wr{(X9)a,(X9)b,(X9)x,(X9)y}Wd yz(yy u E xd)Ue(u.i,u.j),Ue(u.x,u.y)Hl&h=gy[u.i][u.j]U n=2;Qw=0;Ve k<n-1&&(h.fg[k].a!=u.x+2||h.fg[k].b!=u.y+2))k++Zg;k;k--)h.fg[k]=h.fg[k-1];h.fg[0]={(T X9)(u.x+2),(T X9)(u.y+2)}W8 ft(Yc,S g,vp::nv*rj,S tc P a=V[g-1],b=V[g]Hl&h=xd?gy[b][a]:gy[a][b]U n=2;R v=0;v<n;v++Kc q=h.fg[v]X!q.a)Y2 S x=q.a-2,y=q.b-2;if(xd)Ue(x,y)U i=x<0?0:Yo[x]+1,j=y<0?N:Yo[y]X i==g||j==g)B M jc=Xd p,S q,Qw E p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;if(k==q||k==p)Z;rj[tc++]={p,q,k};}X j<N)jc(g,j,i);X2 i>0)jc(i,g,j);}Z tc;}}jg;J9 MSZ=65536;Zu Memo{Zu Cell{Vg xa,hr;F jv;}g3[MSZ];T ht(Ya){T x=V[Vj]*509+V[V6],y=V[Va]*509+V[V6-1];T z=(Xr(Vj-1)+1)*509+Xr(Uj)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}g4;Y6 F my=1e-5f;Xh jo;Wk ki;J9 g5=5;Wk zw(Hy Qy,Y jv,Kn,S q0){TK(q0==q3?0:4)if(q0==q3)ki=false,jo=8;T xz=g4.ht(Vc;M&fu=g4.g3[xz/(65536/MSZ)U0];J Vg g6=xz;F ny=jv;if(fu.xa==g6&&Vg(vk.at-fu.hr)<1024&&jv<=
fu.jv+.024*z9)Q9 kw=Jy;mt[q0]={Wf,s.Gi,s.Ei}U v=Hv,m,kw,0)X v==w.qr)O TK(6)ui(s,w,m,v);jv-=v*qa;TK(1)S n0[3]={Vj,Vj+Uj-V6,Uj}U g=-1;Y g7=1e5;M y4=Xd k E k<=0||k>=N)Z;S x=V[k-1],y=Xn;Zk e=Vm[x]H z=(e&Yu*Ud-Hj*((e Xl*Uf)-v3[x]-vi[y]X z<g7)g=k,g7=z;}C t=0;t<3;t Jv k=n0[t];y4(k);vq[q0][t]=Xr(k-1);bw[q0][t]=Xr(k);}Yd=q0+1;k<=q3 Vn Jo<3;j Jv x=vq[k][j]X x>=0&&Xr(Yo[x]+1)==bw[k][j])y4(Yo[x]+1)D g>0 Ug=V[g-1],v=V[g]U ju=L K1,mv)U n=L no,nr[v])H qm=q0?-zj:0.,mz=Wt g8=q0?-zj-mr*z9:0.;Y fv=q0?ms*z9:0.;qu pd,pe;S g9=N,ea=N Jw n5=q0&&!ki;Y k6=0.;S m0=ju+n;S m1=m0?bv:0;__builtin_prefetch(xd?&jg.gy[v][u]:&jg.gy[X5);vp::nv x6[64]U tc=zv.gw(s,g,x6,g5);tc=jg.ft(s,g,x6,tc);Ym)Xh ci[136],cj[136],ck[136]U ns=0;Yh*qJ=V.Vi,*qI=Yo.Vi;J r3*TO=Yj,*TP=Yn;R t=tc;t--;Kc&o=x6[t]X o.i==o.j||o.i==o.j+1)B ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k D m1 P pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]C z0=0;z0<m0;z0 Jv z=ju==n?(z0>>1)+((z0&1)?ju:0):z0,i=g,j=g;if(z<ju)j=qI[v2[u*24+z]Xu];Yv i=qI[u2[v][z-ju]]+1 Jw in=i>j;Yh a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U4 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}R t=0,z=0,j4=1;t<m1;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=I l0[z],k0[z]-j4);ck[ns+1]=L h1[z],k1[z]+j4);ns+=use[z]X++z==m0)z=0,++j4;}}TK(2)H3[t]=ck[t]=1,cj[t]=2;Y7 sf=yp,cf=qf*qw,pf=qa,rm=jv;Yh*lk=s.lw,*jn=fn[0];Y7 cw=q0?yv*sf:0,cc=fv;M n6=[](VI x)AL{Z Yt(x,VF);}Hl m2=[Kv,q-(q>0?(VI){}+1:(VI){}))Wr q==0?(VI){}+N:x;}Hl u5=[Kv,q+(q==N))Wr q==N?(VI){}+N:x;};Ym)J6 y5[136],eb[136];A T Wq z6[17];Y7 g7=F(g8)-my;{S u6 Yp t=0;t<K8+t),Lb+t),fx=qG<qK?qG:qK,c8=qG+qK-fx,qF=fx<K?fx:K,qO=c8>K?c8:K,qM=qG+qK+K-qF-qO;VI ok=(K!=fx)&(K!=c8)&~((qF==Vj)&(qO==Uj)&(qM==n0[1])J4!w.zt)ok&=(fy(w.w9,qF)+qO-qM<=8)&(fy(w.w8,qM)+qM-qF<=8)Zg T f=y6(ok);f;H0 q=t+Vl(f);Yh x=ci[q],y=cj[q],z=ck[q];ci[u6]=x;cj[u6]=y;ck[u6++]=z;}}ns=u6;H3[t]=ck[t]=1,cj[t]=2;}Qi<K8+t),Lb+t),fx=qG<qK?qG:qK,c8=qG+qK-fx,qF=fx<K?fx:K,qO=c8>K?c8:K,ok=K!=fx;Wl x1=m2(qG),y1=u5(qG),x2=m2(qK),y2=u5(qK),x3=m2(K),y3=u5(K);Wl f1=qx(jn,(x1<<9)+y2),f2=qx(jn,(x2<<9)+y3),f3=qx(jn,(x3<<9)+y1);Wl f=(f1<<16 U0)+(f2<<16 U0)+(f3<<16 U0)-qx(lk,x1)-qx(lk,x2)-qx(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=n6(o U0)*cw;*Yk(eb+t)=cr<cc?cr:(VF){}+cc;Wl po=qx(TO,qG),pp=qx(TP,qG);VF hu=rm+n6(f)*sf-(n6(qx(TO,K)-po)*n6(qx(TP,qK)-pp)-n6(qx(TP,K)-pp)*n6(qx(TO,qK)-po))*cf;if(Hp)hu+=pf*n6(qx(Jl,qO)-qx(Jl,qF));*Yk(y5+t)=hu;z6[t>>3]=y6(ok&(hu>g7));}Zu hv{F xa;S q,p;}u7[136]U nl=0;M m3=Xd q,qu&h)H4[q],k=ck[q],a=L K3,b=I K3;h.a=L a,k);h.c=I b,k);h.b=a+b+k-h.a-h.c;h.c--;}Hl bz=Xd q,qu&h,Zk*e,Y&k7)H4[q],k=ck[q],xi=i?qJ[i-Kh,yi=i<N?qJ[i]:N,xj=j?qJ[j-Kh,yj=qJ[j],xk=k?qJ[k-Kh,yk=k<N?qJ[k]:N;J ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zk qS=e[0]+e[1]+e[2],qA=Vm[xi]+Vm[xj]+Vm[xk];h.py=S(qS&Yu-S(qA&Yu;h.pz=S(qS Xl-S(qA Xl;k7=z3.zh?z3.yx(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vm[xi],Vm[xj],Vm[xk]):0.;}Hl pg=[&](J qu&h){array<ll,3>xa{Wf+h.dC,s.Gi+h.py,s.Ei+h.pz}C x=q0;x<=q3;x++)if(mt[x]==xa)Ye O};TK(3)Qi<ns;t+=8)for(T f=z6[t>>3];f;H0 q=t+Vl(f);qu h;m3(q,h);Yh p=w.zt?0:w.v8(h.a,h.b,h.c+1)X p==w.qr)B Y7 v=y5[q]-pf*p;if(v<=g7)B Yh d=p-w.zg(h)X v>-my){Zk e[3]H k7;bz(q,h,e,k7)H wq=Lc-qa*d;if(wq>0 E pg(h)||vk.mw(s,h,wq)||!qk(s,h))B M b3=jg.x0(s,h,g)X q0&&jo){--jo;if(zw(s,w,h,d*qa,Wx(b3);Ye}}jg.yz(b3);TK(4)ui(s,w,h,d);TK(1)Ye}Xb q0)u7[nl++]={v
+eb[q],q,0};}TK(5)R xm=n5?2:1;nl;P x Yp i=1;i<nl;Xx if(u7[i].xa>u7[x].xa)x=i;J hv l=u7[x];u7[x]=u7[--nl]X l.xa<=F(-zj))Y2 qu h;m3(l.q,h)U u=qJ[h.a],y=qJ[h.c]X!l.p&&Vg(np-fs[u][y])<k5){u7[nl++]={l.xa-F(yw*z9),l.q,1};B Xb!qk(s,h))B Zk e[3]H k7;bz(l.q,h,e,k7)X pg(h)||(pd.b&&h.a==pd.a&&h.b==pd.b&&h.c==pd.c)U3 fz=Lc;if(fz<-1e9)B if(!pd.b)pd=h,mz=fz,g9=u,ea=y;Yv pe=h,k6=fz X!--xm)Y2 Xb pd.b){bx::yy fg=jg.x0(s,pd,g)X zw(s,w,pd,mz,Wx(fg);Ye}fs[g9][ea]=np;if(pe.b&&!ki){ki=true;bx::yy fg=jg.x0(s,pe,g)X zw(s,w,pe,k6,Wx(fg);Ye}}}}qu n7;n7.a=Vj;n7.c=Va;n7.b=n0[1];n7.dC=-V5;n7.py=-m.py;n7.pz=-Qz;TK(4)ui(s,w,n7,-v);TK(1)fu={g6,Vg(vk.at),ny};O}Zu m4{S pg=0,n Q,zo Q;Zx jl(Yc){++pg Xk Ug=Xn,v=Xr(k+1)X n[u]&&zo[u]==v)n[u]++;Yv n[u]=1,zo[u]=v;}}Y zh Ys Ja n[a]&&zo[a]==b?Jk Y(n[a])/I pg,1)):0.;}}xn;Zu y7{using b4=Zm;J9 qQ=3841,qL=8192,K=12288,qK=4096;Zu Arc{X9 v,j7;Hn b5{S hw,qs;Y y5;Hn hx{b4 xa;S m5;ll u8;b4 rn;Hn Map{hx vr[qQ+1]U ql=Jj ja[qL]={};X1 W4[4][qK],qs[4][qQ+1];Zx xv(){ql=0;Ut(ja,Ua(ja));Ut(W4,Ua W4)W8 qj(b4 x){T g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Ve ja[g]&&vr[ja[g]].xa!=x)g=(g+1)&(qL-1)Wr g W8 jc(b4 x,b4 rn=0 P&i=ja[qj(x)]X!i){i=++ql;vr[i]={x,-1,0,rn}C b=0;b<4;b++Kc&w=W4[b][(rn>>(b*12))&(qK-1)];qs[b][i]=w;w=i;}}Z i;}}m6[2];b5 ec[2][K];Arc m7 Q[K];X1 p[qQ]Q;b4 xa Xj,ww[qQ],g6 Q,m8[qQ]U n=Jj size=3840;Y q8=0.283,qs=q8;y7(){RNG r(93979)C z=0;z<512;z++){xa[z]=(Kd&~511ull)|z;if(z<505)g6[z]=Kd&~(b4(qK-1)<<((z&3)*12));}}Zx nb(Yc,Y q2 E q2<qs||n>=size||n>=qQ-1)Z;X0(V.Vi,N,p K0);qs+=(.985-q8)/size Wd uk(Z4,Y k8,S u9=0,Y qf=1.){X0(V.Vi,N,p[n])U r=n+1-u9;Yy(ww,r,0);Yy(m8,r,0);Map*x=m6,*y=m6+1;b5*u=ec[0],*v=ec[1];x->xv();x->vr[x->jc(0)].m5=0;u[0]={N,-1,0}H kb=X4*Uf;Y qm=1e-12;S end=-1,hy=-1;Y zm=0;M w=[&]Ys{Zk h=qd[a][b]Wr(h&Yu*kb-(h Vh;}U by[qQ]Xk E!(k&3)&&Xf>k8)Y2 y->xv()Kp<r;j Jv v=p[j+u9][k];ww[j]^=xa[v];m8[j]^=g6[v];by[j]=y->jc(ww[j],m8[j])W8 q=Jj bq=Xn,yq=k?V[k-Kh;zm+=w(yq,bq)W0[k]*x5[bq]*qw*qf;R h=1;h<=x->ql;h++){hx&z7=x->vr[h]X z7.m5<0)B R b=0;b<4;b++)R t=y->W4[b][(z7.rn>>(12*b))&(qK-1)];t;t=y->qs[b][t]){b4 q6=z7.xa^y->vr[t].xa;S z=q6&511 X(z&3)!=b||z>=N||q6!=xa[z]||lo[z]>k||hi[z]<k U3 fz=-1e30;S arg Yp i=z7.m5;i>=0;i=u[i].qs Ws f=u[i].y5+w(u[i].hw,z)X f>fz)fz=f,arg=i;}fz-=z7.u8*x5[z]*qw*qf;hx&to=y->vr[t];to.u8=z7.u8+qR[z]X q>=K)B m7[k][q]={(X9)z,(X9)arg};v[q]={z,to.m5,fz};to.m5=q;if(t==by[r-1]P zo=k+1<N?V[Vb:N;Y f=fz-zm+w(z,zo)-w(bq,zo)X f>qm)qm=f,end=k,hy=q;}++q;}Xb!q)Y2 Ue(Qe;Ue(x,y)D end<0)Z;M ph=V;Yd=end;k>=0;k--Kc a=m7[k][hy];hy=a.j7;ph[k]=a.v D zx(ph)&&d3(ph)>s.qE()+1e-12 E jq(ph)<=qP)s.xv(ph),Uy X2 qf<2.5&&Xf<k8)uk(s,k8,u9,qf==1.?1.5:2.5);}}};A y7 fh;Zu Flow{Zm y8 Q[8]={};X1 j7 Q={},kx Q={}U y9=Wt ui=1.,hz=1.,ul=1.,um=-1.;Zx pk(Yc,Y qt P h0=0,jc=0,ed=0 Xk Ug=Xn,v=k==Ui?N:V[Vb;Zm&ja=y8[u][v/64],h=Jh(v&63);h0+=v!=j7[u];jc+=!(ja&h);ja|=h;ed+=L 12,abs(kx[u]-k));kx[u]=k;j7[u]=v D++y9==1)Z;Y z=h0+.03*N;ui+=.2*Q7(h0)/N-ui);hz+=.2*(jc/z-hz)H m9=Xy ed/(9.*z)-(1.23-.46*qt),-.55,.55);ul=exp(0.5625*m9)H n9=hz;if(um<0&&qt<jm&&qt>=.18&&n9<0.07){um=qt;jm=qt;}}}vl;Zu ta{S cb=12,ee=5;S ef=2048,uc=5;Y wr=.35,q8=.28;Zu tb{ll zb;Y xa;S w1,wq,eg,q6;Hn h2{tb a[16]U n,cd;Zx c6(tb q P j=n++;Ve j&&a[j-1].xa<q.xa)a[j]=a[j-1],--j;a[j]=q;}Hn f0{qu m;S h3=0,q6=Wt zl=0,xa=0;};Xe ce(Y amp,T ua,S u,Km amp*yu[((ua^T(u*509+v))*0x9e3779b9u)U0];}Z5 cg(Yc,J qb&w,S h,Kn,Y z8,Y f4,T ua,f0&ph){h2
xm[41],zr[41]U wa[2]={};Xz kb=X4*Uf Jw b6=jp+s.G>=1.;Yh f=V[h-1],t=V[h];T z5=qd[f][t]C q9=0;q9<2;q9 Jv n=q9?N-h:h;M ch=q9?zr:xm;R vs=0;vs<=L n-1,cb);vs Jv i=q9?h+vs:h-vs;S u=q9?Vk]:K2 X V9(u,h-1+q9)>8)B M&q=ch[wa[q9]];q.n=0;q.cd=u X!vs)q.c6({0,0,h,0,0,0});Yv R jz=1;jz<=L n-vs,ee);jz Jv c=q9?i+jz:i-jz;qu m;Vj=q9?h:c;V6=i;Va=(q9?c:h)-1 X!qk(Vc)Y2 S q6=Hv,m,Jy,0)X q6==w.qr Wg p=c?Ho-Kh,d=c<N?Ho]:N;T kw=qd[p][d]+qd[K2][Vk]];T xy=q9?qd[p][t]+qd[K2][d]:qd[p][Vk]]+qd[f][d]U g=S(xy&Yu-S(kw&Yu,r=S(xy Xl-S(kw Xl;ll b7=(Yj[Uj]W0 W1*(Yn[i]W6[Vj])-(Yn[Uj]W6 W1*(Yj[i]W0[Vj]);q.c6({b7,g*kb-r*.000002-b7*qf*qw-q6*qa,c,g,r,q6})D q.n)++wa[q9];}}R a=0;a<wa[0];a++)R b=0;b<wa[1];b++Kc&x=xm[a]Hl&y=zr[b]U u=x.cd,v=y.cd;if(u==f&&v==t)B T e=Kb U g=S(e&Yu-S(z5&Yu,r=S(e Xl-S(z5 Xl H td=g*kb-r*.000002+z8;Y te=ce(f4,ua,Qe H k9=Qt;Z6<x.n;Xx{M&l=x.a[i]X b6&&l.xa+y.a[0].xa<k9)Y2 Jo<y.n;j++Kc&z=y.a[j]X b6&&l.xa+z.xa<k9)Y2 qu m;Vj=l.w1;Va=z.w1-1;V6=Wn+1;m.j=X7;m.py=g+l.wq+z.wq;Qz=r+l.eg+z.eg;V5=l.zb+z.zb;S q6=l.q6+z.q6;Y d=Wi-qa*q6;if(d+z8<=0 U3 qy=d+z8+te;if(qy>ph.xa)ph={m,h,q6,d,qy},k9=Qt;}}}Z ph.h3!=0;}Xg b8(Hy f0&ph Kc&m=ph.m;S h=ph.h3;M b=V.Zy X V6<h)rotate(b+Vj,b+V6,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uj);K4;Uq);w.jl(s,m,ph.q6);}Z5 eh(Un P h=1+Xi(Ui)X xe&&Xi(8)<uc)h=L Ui,Yo[Qs]+1);f0 a;T ua=Kd X!cg(s,w,h,Ur,k2[ua&4095]/z2,wr/z2,ua,a))O b8(s,w,a)X!Hp)Uy Ye}};Xg jh(Yc){R a=0;a<N;++a){yr[a]=-1e9;R c:q7[a])yr[a]=I yr[a],sv(a,c)Vw(a,c)-kt*vi[c]);}}Xg cl(Z4,qb&w,T qe){xd=!xd;Ue(qR,x5);Ue(kj,xu);Ue(kl,kd);reverse(p3.Zy,p3.W9);Y9 P l=lo[i];lo[i]=Ui-hi[i];hi[i]=Ui-l;yl[i]={S(qR W1,Qr};Ue(v3[i],vi W1;xc[i]Yp j=0;j<i;j++){Ue(SR[i*N+j],SR[j*N+i]);Ue(jf[Vp,jf[j]W1;Ue(bl[Vp,bl[j]W1;Ue(qo[Vp,qo[j]W1;Ue(fs[Vp,fs[j]W1;}}Qi<Xs;t Jv a Q;Yy(a,N,-1)J5{S v=X6[t]X v>=0)a[v]=u;}W5 X6[t]=a[u];}qg.vn()Hl ei=[&](qc&x){reverse(x.p.Zy,x.p.W9);x.Wb;};Ue(za,zf)X xn.pg){m4 w4{};w4.pg=xn.pg;Yy(w4.zo,N,-1 Vs a Jv b=xn.zo[a]X b>=0)w4.zo[b]=a,w4.n[b]=xn.n[a];}xn=w4 D vl.y9 P kw Q;Yy(kw,N,N Vs a++){kw[vl.j7[a]]=a;vl.kx[a]=Ui-vl.kx[a];}X0(kw,N,vl.j7 Vs a++){vl.y8[a][N/64]&=~(Jh(N%64))C b=0;b<a;b++Kc&x=vl.y8[a][b/64]Hl&y=vl.y8[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jh(b%64),y^=Jh(a%64);}}}ei(s);ei(jb);w.xv(s)Xk)Jl[Vb=Jl[k]+w.qO[k];Z6<fh.n;Xx reverse(fh.p[i],fh.p[i]+N)U b9 Q,db Q;W5{Y0=Qd,b=Wh C v:kj[u])a=I a,X7+1)C U6)b=L b,X7-1);b9[u]=a;db[u]=b;}Xz yx=.47,dis=.65,zb=.72;W5 Wu)if(qo[X5>-100. P i=Wn,j=X7;M wb=[&](Y0,Qw,S d P q4=k-(d<k)H v8=Y((Yj[k]W0[d])*x5[a]-(Yn[k]W6[d])*qR[a])*qw;S j4=I 0,I b9[a]-q4,q4-db[a]))Wr zb*Xy v8,-.4*z9,2.*z9)+dis*z9*Jk.24*j4);}H hg=L wb(u,j,i),wb(v,i+1,j));qo[X5=sv(Qe*X4-Hj*rv(Qe-.075*bl[X5-yx*(hg+z9*.55*abs(i-j)/N);}js(Ld);s.Wb;jb.Wb;jh(s);kv(s);}J9 vt=32,wc=5;Y6 Y wt=.29,tf=1.3;Wk h4(Un Ug=Xi(N)X xe&&Xi(3)==0)u=Qs U He(Xi(3)==0&&nr[u]){v=u;u=U9,5))]W8 b=Wn+1,c=X7 X b+2>c)Q9 l=L b,1+Xi(wc)),q=L N-c,1+Xi(wc)J4 Xi(2))l=zf[u]X Xi(2))q=za[v];Y0=b-l,d=c+q;if(a<0||d>N)Q9 fe=I{b+1,Qd-4,Wa-5}),ff=L{c-1,Wh+6,U5+5}J4 ff<fe)O ll qF=Wo,qD=Yj[d]W0[c],qJ=Wp,qI=Yn[d]W6[c]U Vd[d-1],i=a?V[a-Kh,j=d==N?N:V[d],f=V[b],t=Ho-1];T jc=qd[i][f]+qd[t][j]+Kb;T sub=Vm[i]+Vm[u]+Vm[t]+Vm[y]H ue=tf/z2;Y qm=0;ta::f0 ph;R h=fe;h<=ff;h Jv k=V[h-1],z=V[h];T qS=jc+qd[k][x]+qd[y][z],B0=sub+Vm[k];qu m;Vj=a;V6=b;m.j=c;Va=d-1;m.py=S(qS&Yu-S(B0&Yu;Qz=S(qS Xl-S(B0 Xl;V5=(Yj[h]W0[b])*qJ-(Yn[h]W6[b])*qF+(Yn[c]W6[h])*qD-(Yj[c
]W0[h])*qI;Y k6=k2[Kd&4095]*ue;Y ro=m.py*X4*Uf-Qz*2.e-6-V5*qf*qw+k6;if(ro+qa*Jy<=qm)B qu p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;S xm=Hv,p,w.zg(p),0)X xm==w.qr Wg zr=Hv,p2,w.zg(p2),0)X zr==w.qr U3 q6=Wi+k6-qa*(xm+zr)X q6<=qm||!qk(s,p)||!qk(s,p2))B qm=q6;ph={m,h,xm+zr,q6,q6}D!ph.h3)O ta::b8(s,w,ph)X!Hp)Uy Ye}Zu Drift{X9 h5[32]Q;S at=Wt tj=-1;Y pk(Yc,S n,Y f5,S jr,Y va,Y je P vu=0,xz=at++%n;Y9 Ug=Vk],v=Xr(i+1);vu+=h5[xz][u]!=v;h5[xz][u]=v D at<=n)Z 1.;Y vv=(vu+.05*N)/(jr+.05*N)H bq=(N*(1.-exp(-va*8192*n*.46/N))+.05*N)/(f5+.05*N)H rel=Xy vv/bq,.35,2.5)X tj<0)tj=rel;tj+=.17*(rel-tj)Wr pow(tj,je);}}tk;Zu Purse{Y c Q,p Q,ej Q,bb Q;Zx xy(){X0(v3,N,ej);X0(vi,N,bb);X0(v3,N,c);X0(vi,N,p)Wd tl(){X0(ej,N,v3);X0(bb,N,vi)Wd cm(Yc Ws xr=.05;Y uf=.92;Y kc=.1;R i=1;i<N;i++Ug=K2,v=Vk];T q=Kb H cn=(q&Yu*Ud-(q Vh;Y c9=cn-c[u]-p[v]H d=xr*Xy c9,-z9,z9)H r=.5;c[u]+=r*d+kc*xr*(ej[u]-c[u]);p[v]+=(1.-r)*d+kc*xr*(bb[v]-p[v])Ji y=0;Y9){v3[i]=ej[i]+uf*(c[i]-ej W1+y*.5;vi[i]=bb[i]+uf*(p[i]-bb W1+y*.5;}}}vb;Zu h7{Y vc=-0.9926;Z5 cp(Ya,Y ro,Y z8,Y q2,Xw ya,Z5 h8,J qb&w,Y qa E ro+z8<ya-1.78*z9)O M x4=Hf q=qd[x][y]Kw/z9;};Yf=Uj;Y d0=x4(a-1,b),d1=x4(b-1,c),d2=x4(c-1,a)H h=I{d0,d1,d2}),g=d0+d1+d2-h-L{d0,d1,d2})H q=(ro+z8)/z9;Y xa=(0.37025)*(1.)+(0.1487)*(q2)+(1.2146)*(1./(z2*z9))+(0.09235)*(Jk z8/z9))+(0.4611)*(L 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xy V5*qf*qw/z9,-1.,1.))+(-0.46725)*Q7(q2>=jm))Hl wo=Hf q=Vm[x]Kw/z9;}H p0=wo(a-1,a),p1=wo(b-1,b),p2=wo(c-1,c);xa+=(1.4348)*(I{p0,p1,p2}));xa-=(0.273175)+.9926;Z5 tn=xa>=vc;vc=Xy vc+.0022*(tn-(.72*(.45+q2))*h8),-6.,2.)Wr tn;}}f6;Zu rp{S at Q,yb=0,n=0,vq Q;qc wn;qb f7;Zx j9(S u E u>=0&&at[u]!=yb)at[u]=yb,vq K0=u Wd cq(V7&r){++yb;n=0;j9(xe?Qs:Xi(N))U m0=L N,20)C t=0;n<m0&&t<n;t++Ug=vq[t],a=Wn,v=Xr(a+1);j9(v);j9(Xr(a-1))Kp<3;j++E K1 P y=v2[24*u+Xi(L 6,K1))]Xu;j9(Xr(Yo[y]-1))D v>=0&&nr[v])j9(U9,6))])D Xs P y=X6[Xi(Xs)]X y>=0)j9(Xr(Yo[y]-1));}}}Z5 kf(V7&r,Qy Ug=vq[Xi(n)],i=Wn+1,j;if(i<N&&nr[Vk]]&&Xi(2)P v=Vk];j=i;i=Yo[U9,7))]]+1 We{S He(Xs&&Xi(6)==0)v=X6[Xi(Xs)U8 j=X7 D i==j||i==j+1)O Z5 q9=Xi(2)U jz=Xi(2)?1:Xi(2)?1+Xi(5):q9?za[V[j]]:zf[K2]X i<j){Vj=q9?i:I 0,i-jz);V6=q9?j:i;Va=(q9?L j+jz,N):j)-1 We{Vj=j;V6=q9?L i-1,j+jz):I j+1,i-jz);Va=i-1 D V6==Vj||V6>Va)O xl(Vc;Ye}S ek(Un,Y z4){cq(s,r)U tq=1024;S dd=0,yd=0;wn=s;f7=w;M jf=[&](){Z s.qE()-qa*Hp-(qf-1.)*Wf*qw;}H Q4=jf()H kw=zj;Z7<tq;++k E!(k&255)&&Xf>z4)Y2 Y t=1.78/z2;t*=I.12,1.-Y(k)/tq);qu m X!kf(s,r,m)Wg zg=Jy H xp=Wi H jv=xp+k2[Kd&4095]*t;jv+=z3.jc(Vc X jv+zg*qa<=-.28*z9||!qk(Vc Wg d=Hv,m,zg,0)X d==w.qr)B if(jv>d*qa E vk.mw(s,m,jv-qa*d))B ui(s,w,m,d)We{zj=t*k4;q3=k3 X!zw(s,w,m,jv,Ur,q3))B}++dd;Hx X!Hp)qp(s)H q=jf(J4 q>Q4){wn=s;f7=w;yd=dd;Q4=q;}}s=wn;w=f7;zj=kw;if(yd){Hx;}Z!!yd;}}f8;Xe ts=.5;Xg ct(Z4,RNG&zk,Y z4,Y wr=Up,Y mu0=Hi E wr>.5&&N>=50)jj(Up/I Up,jp+s.G));T0_=__builtin_ia32_rdtsc();vb.xy();z3.xv()H vd=.12;Xz em=0.11,tt=1,tu=0.982,CH=0.059,h9=.058;Yh cu=1,ka=4,uc=6;Xz cv=1.82,wu=.35,sa=0.747;fp=2;gs=.6;Y qq=1./v0;x7=29000/(qq*100+Hj);U7){xc[i]Yp Z0++j)jf[Vp=S(x7*(qq*sv(K3-Hj*rv(K3));}x7*=qw;Xz u6=0.874,ml=1.4,rho=.27,cx=.05;Y tj=-1;S un Q;Y9)un[Vk]]=Xr(i+1)U tv=8;Yh en=256;br=1.18;vo=1;gv=7;bt=5;if(N>=50)for(Y&d:yu Ws u=(Vo(1048576)+.5)/1048576.;d=-log(-log(u));}yv=.82;mr=.34;ms=.7;z9=W3;k3=12;k4=1.63;bv=30;mv=5;jm=.039;Xz cy=0.76,eo=1,f9=1.5;Yh w5=8;yw=.30;k5=3;
Xz ep=2.52;no=mv;if(no&&N>=50)zp()H qt=0;Xz sb=ep*1.875,df=.018;Yh er=7;uh=4;v9=6;mi=4;mj=hh;Z6<4096;Xx k2[i]=-log((i+.5)/4096.);gh=13;v4=4;mg=2;hh=6;mh=6;gi=1.5;yq=.06;gk=.05 Jw tw=N>=20,qz=wr>0.5;if(qz){Xs=qg.qj=0;Yy(za,N,1);Yy(zf,N,1)Ji zz=0.001+38.0*L 0.01,X4)H T0=tw?zz*(qz?0.38:0.135):wr*u0(s,zk,1)H se=tw?zz*0.055:T0*1e-4;Y z2=Up/T0,sg=Hi;long zo=Wt q8=Xf X wr>.5)q8-=ts/(1-ts)*(z4-q8)H cz=Up/I 1e-9,z4-q8);Uy long zn=0,q5=0;qb xt;qc et;Y tx=Yl;S eu=0 Zg J M&ja:xu)eu+=S(ja Y8);J T qe=N<50?0u:(4*eu<N?6:13);Yh fq=15-cu;if(qe)mf(qe),uj(s);V.reserve(N+16);Z5 jw=Qa&&Wf<=qP;if(jw){Yy(xt.zi,N,4);xt.xv(s);xt.zt=true;W5 if(Qd||Wh!=Ui)xt.zt=Zp}Y pl=Up;S zq=0;Xz ew=(Qa)?jt(s):Hi;Y qa=Hi,qf=Up;M jx=[&](){jw=Zp if(!Wm)Z;M p=vz(V)X zx(p)&&jq(p)<=qP)s.xv(p);Yv s=jb;Wm=0;Uy}U pn=0,si=0,ex=Wt vw=.625;Y we=.385;constexpr Y sj=.92,ty=1.1,tz=.28;constexpr S ba=15;RNG ye(zk.s^0xd6b88aa9476ULL);A ta c2;RNG t1(zk.s^0xabb195c18ULL)Zg;;q5++E(q5&255)==0 Ws t=Xf;np=1+k5+S(q5>>10)X t>z4)Y2 Y q2=(t-q8)*cz;qt=q2;k3=q2<.44?12:12;tv=q2<.42?10:11;mg=3+(q2<.45?-1:1)*1;if(Hq>=we&&q2<.956&&!Qh){we+=.25;vd=q2;vb.tl();cl(s,xt,qe);zv.xz();vb.xy();tx=-1e20;M t2=[](M ja P j7 Q;Yy(j7,N,-1);Y9)if(ja[i]>=0)j7[ja[i]]=i;X0(j7,N,ja);};t2(un);Z7<L ba,tk.at)Vn t2(tk.h5[k])D Hq>=vd){vd=q2+.052;if(q2>=.12&&q2<.959)z3.jl(s,q2);Yv z3.zh=0.;uj(s)D Hq>.12&&q2<.958&&!Qh){zn+=f8.ek(s,xt,ye,z2,Ur,z4)D Hq>=wt&&!(q5&(vt-1)))Jo<I 1,256/vt);j++)zn+=h4(s,xt,zk,z2,Ur)X Hq>=c2.q8&&q2<.982&&!(q5&(c2.ef-1))&&c2.eh(s,xt,t1,z2,Ur))++zn;if(Qa&&q2>=.08+xn.pg*.15)xn.jl(s)X Qa&&!Qh)vl.pk(s,q2)X Qa E!fh.n&&q2>=fh.qs){vb.tl();jj(X4);js(Ld);vb.xy();}fh.nb(s,q2)D Qa&&q2>=vw&&q2<.975&&!Jq){vw+=.085;qc b=jb;Y f=j6;fh.uk(b,z4,I 0,fh.n-960)J4 j6>f+1e-12&&j6-s.qE()+qa*Wm>(qf-1)*(jb.zb-Wf)*qw){s=jb;s.Wb X jw){Wm=0;xt.xv(s);}}Xb N>=20&&Qh==0 E!q5||(q5&Xp==0)jh(s);kv(s)D qe E q2>=.03 E!(q5&4095))vb.cm(s)D Jz)j3(s,zk)X qz&&(q5&4095)==0 Ws f=s.qE()-qa*Wm;if(f>tx){et=s;tx=f D(q5&(zv.xx?32767:Xp)==0 E zv.xx&&Xs==16 E!(pn%8))qg.qj=12+ex++%4;X2!(pn%2))qg.qj=6+si++%6;Yv qg.qj=pn/2%6;}pn++;qg.nb(et,tx);zv.xz();tx=Yl;}Xb(q5&511)==0 Ug=U4 q5>>8)%N);mc(s,u);mc(s,(u+1)%N);ug(s,u);ug(s,(u+1)%N);me(u,qe);me((u+1)%N,qe)D qz)qf=Up+wu*ew*I Hi,Up-q2/sa);X2 mu0>Hi)qf=Up+mu0*I Hi,Up-1.2*q2)D jw Ws u=q2/tu;if(u>=Up)jx();Yv{if(q5&&!Wm)++zq;if(q5&&Jz){pl=Xy pl*exp(.10*(CH*.18-zq/32.0)),.04,4.0);zq=0 X!xt.zt&&(q5 Xu)==0)xt.nk(s);}qa=zz*.075*.25*pl*pow(2.0/.075,u*u);}Xb tw&&q5&&Jz Ws sm=(zn-zo)/8192.0;Y ey=qe&&qz?h9:0.01;Y va=cv*(qe?1.2:Up)*(qz?0.019:0.003)*pow(ey,q2*(1+em*(1-q2))*tt)U ps=0;Y9 P&h=un[Vk]],v=Xr(i+1);ps+=h!=v;h=v Ji f5=N*(1-exp(-ml*va*8192/N))H vv=ps/(f5+.02)X Qa){vv*=vl.ul;if(q2>=tz)vv*=ty*tk.pk(s,ba,f5,ps,va,sj)D tj<0)tj=vv;tj+=(vv-tj)*rho;Y xr=Xy-cx*log(.025+u6*tj+(1-u6)*sm/(va+1e-6)),-.06,.06);sg=Xy sg+xr,-1.8,Up);zo=zn;}z2=Up/(T0*pow(se/T0,q2)*exp(sg));}zj=k4/z2;qu m;Y zm=-1;if(qe&&q5%en==0 E!mp(Qg,z2,qf,jw?qa:0,zm))B}X2 qe&&(zk.s>>60)<(T)cu E!((zk.s&7)?gt(Qg,ka,uc):hc(Qg,ka,uc)))B}X2 qe&&U4 zk.s>>60))<cu+fq E(S)(zk.s>>48&15)<tv E!fan(Qg,z2,Ur*L 10,Wm),zm))B}X2!gq(Qg))B}X2!kf(Qg,qe)U3 d=Wi X jw){d+=z3.jc(Vc U kw=xt.zg(m)H z8=Jg;M t3=[&]Q7 ya E V8||qt<df)Z;Y uq=z8*(ep+qt*qt*sb)X qt>=jm+.01&&d+uq<=ya&&U4 zk.s>>34)&15)<w5 E d+uq+f9*z9<=ya&&d+z8+1.78*z9<=ya)Z;M x4=[&]Yw E a<0||b>=N)Z 0.;S Vd[b];Zk e=qd[x][y]Wr Js(e&Yu*Ud+(e Vh;}H rj=I{x4
(Vj-1,V6),x4(Va,Vj),x4(V6-1,Uj)});uq=eo*uq+cy*rj D f6.cp(s,m,d,z8,qt,z2,qf,ya,d+uq>ya,xt,qa)&&qk(Vc){q3=qt>=jm?k3:0;Z5 ok_=zw(s,xt,m,d+z8,Ur,q3);TK(4)if(ok_){Hx;++zn X!Wm)Uy}}}X d+z8+qa*kw<=0){t3(0);B}M t4=Xd x){Z d+z8<=qa*x;}U q6=xt.xp(s,m,kw,t4)X q6==qb::qr||t4(q6)E!V8&&qt>=df P z0=V[Vj],z1=V[V6]U pay=xt.zt?0:xt.qo[Vj]*xt.qv(z0,Vj+Uj-V6)+xt.qo[V6]*xt.qv(z1,Vj);t3(qa*(pay-kw));}B}if(vk.mw(s,m,d+z8-qa*q6))B if(!(V8==2?ud(Vc:V8?xw(Vc:qk(Vc)E!V8&&S(zk.s>>50&15)<er&&hj(s,m,xt,z8,Ur,zk)){zn++X!Wm)Uy}B Xb!V8){Z5 ez=Zp if(qt>=jm&&qt<=.953&&d<qa*q6){q3=k3;ez=zw(s,xt,m,qa*q6,Ur,q3)D!ez)ui(s,xt,m,q6)We{j5(Vc;xt.jl(s,m,q6);}Hx We{if(d<0&&d+(Jg)<=0)B if(!v7(Vc)B j5(Vc;}zn++X!Wm&&(d>0||jw||qf!=Up)&&Wf<=qP)Uy}vb.tl();jx();Uy xe=0;}A Vg ur Q8;Xh jy=0;Q6 dh Yw E a<0||b<0||a>=N||b>=N||!jy)Z Hi;Z L Up,Y(ur[a][b])/jy);}LX Xg t5(Z4,Y){Uy}Xg fi(qc&xf,Wc&vm){qc xg;xg.xv(vm);Z5 t6=xf.zb>qP?xg.zb<xf.zb:xg.zb<=qP&&xg.qE()>xf.qE()+1e-12;if(t6&&zx(vm)){xf=std::move(xg);qp(xf);}}HX AI VF sn(Uu s){VF a[4];Z6<4;Xx a[i]=Yi(s[2*i],s[Jc{0,8,1,9,4,12,5,13})+Yi(s[2*i],s[Jc{2,10,3,11,6,14,7,15});Z6<2;Xx a[i]=Yi(a[2*i],a[Jc{0,1,8,9,4,5,12,13})+Yi(a[2*i],a[Jc{2,3,10,11,6,7,14,15})Wr Yi(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yi(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx bc(F*o,Y7*t,Yh*ix,S n){Z6<n;i+=8)*Yk(o+i)=(VF)qx(t,*(Wl*)(ix+i));}AI VF so(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yt(t+200.5f,VI)-200;VF r=(t-Yt(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sp(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Yt((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI F hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI F hm(VF s){F x=s[0]C i=1;i<8;Xx x=I x,s W1 Wr x;}Zu xq{F e0=50;J9 qH=511;Qb W Xj Xj,qC Xj Xj,ve Xj,es Xj,el Xj,fj Xj,qQ[512*J7;F*al,*be,*g,*z5,*tm;Uv dj;S KS=0,K=0;Ym)S ra Xj,ca Xj H t7 Q,e1 Q,xs=10,j8=1,zu Q,rq Q,qN[Hm,qI[Hm,mu=1,c3=0,t0=Jj e2=0,qj Q,k0=-1;Yq>in[Hm,vh[Hm;Zu sq{Y0,b;Uv f,h;};Zl<sq>pr;Uv e3,e4;S t8[Hm;Zx t9(Yh*p){qN[0]=0 Xk)qN[Vb=qN[k]+qR[Us];qI[N]=0;Yd=N;k--;)qI[k]=qI[Vb+x5[Us]Wd bd(Y b){xs=b;Ut(W,Ua W);Y7 c=xs*.01,d=-Hj*xs/j8;Y9){Qb x Xj Kp<512;j++)x[j]=-80;Ka x[j]=c*K7)-b;R Z0 j+=8)*Yk(W[i]+j)=so(*Yk(x+j))C j=N;j<512;j++)W[Vp=0;W[i][i]=0;}Z6<512;Xx Jo<512;j++)qC[j][i]=W[Vp;nh=0 Wd bg(Y qn Ws u=100*qn;Ka t7[j]*=j8/u;j8=u Wd q8(Y qn){j8=100*qn;Z7<=N Vn in[k]Uk,vh[k]Uk U1 in[Qf].Z3 j),vh[Jn+1].Z3 j);Yq>fr;K=0 Xk){Vx)fr.Z3 Zt)C Ul E fr.Xq)Zt=K++;Yv Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(KS)*(N+1);dj.Xv 5*z+16,0);F*p=dj.Vi;p+=(-Qu)p/4)&7;al=p;be=al+z;g=be+z;z5=g+z;tm=z5+z;t8[0]Yp Zo t8[j+1]=t8[j]+(Jn-Qf+8)/8*8;e3.Xv t8[N]+8,0);e4=e3;pr.clear(Vs a++)R b:xu[a])if(hi[a]>=lo[b])pr.Z3{a,b,Uv((hi[a]-lo[a]+8)/8*8,1),Uv((hi[b]-lo[b]+8)/8*8,1)});Yy(t7,N,0.);Yy(zu,N,1.);k0=-1;}F at(Qw,S j)Ja al[k*KS+Ub*be[k*KS+Ub Wd e5(){Xz u=mu*qw/j8;Xe pt[508],pq[508];pt[0]=pq[0]=0 Xk)pt[Vb=pt[k]+qN[k],pq[Vb=pq[k]+qI[Vb;fill(e4.Zy,e4.W9,0.f)Hl jc=Xd j,J Uv&v){F*x=&e4[t8[j]]V4 Zr<v Y8;i Jx a;Zz&a,&v[i],J8;a=sp(a);VF b;Zz&b,x+i,J8;b+=a;Zz x+i,&b,J8;}}Zg M&e:pr)jc(e.a,e.f),jc(e.b,e.h)U1{S l=Qf,h=Jn+1;rq[j]=u*(Jb*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);e1[j]=t7[j];Y7*x=&e4[t8[j]];F*y=tm+Zt;Yd=l;k<h Vn y[k*KS]=x[k-l];}Qb a0 Xj,a1 Xj,a2 Xj;Yy(a0,512,-1e30f);Yy(a1,512,0.f);Yy(a2,512
,0.f);c3=0 Xk){Vx)a0[Ub=-1e30f,a1[Ub=a2[Zt]Yp Ul)if(Ki>1e-3)a0[Ub=xs*(rq[j]+t7[j]),a1[Ub=xs*u*Jb,a2[Ub=xs*u*qR[j]X k<=k0)B Y7 t=qN[k],q=qI[Vb;VF x=VF{}-1e30f,*b=Yk(z5+Uw*m=Yk(tm+k*KS)Jd w=(Yk a0)[i]-(Yk a1)[i]*t-(Yk a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}F c=hm(x);c3+=c Jd y=b[i]-c;b[i]=so(y<-e0?VF{}-e0:y);}}}Zx ja(S r){bc(qQ+r*KS,qC[ra[r]],ca,K)Wd rt(S c){Qb t Xj;bc(t,W[ca[c]],ra,K)C Vr++)qQ[r*KS+c]=t[r]Ji c4(Xz*l,Y*gr){++e2;Y z=c3;Yh n=K/8,s0=I k0,0)C Z0 j Jx x;Jr x[i]=j+i<N?F(xs*(l[j+i]-e1[j+i])):0.f;*Yk(el+j)=so(x);}Ut(es,Ua es);Yy(ra,512,qH);Yy(ca,512,qH)U1 if(Qf<=s0&&Jn>=s0)es[Ub=el[j],Ke=Kf=j;R Vr++)ja(r);Yd=s0;k<N Vn{VF*Hz*G=Yk(g+Uw*b=Yk(z5+Uw*e=Yk es,s{}X k>s0||k0<0 E k>s0)Uh:in[k])es[Ub=el[j];Xo)G[i]=b[i]*e[i]D k==s0){Xo)s+=Ht=k0<0?G[i]:(Yk ve)[i]We{Vx)H5+Zt*KS,0,K*4)C Ul)Ke=j,ja(Zt);Uu qJ=Yk(al+(k-1)*KS)C Vr Jx v[8]={};Y7*m=qQ+r*KS;Xo,m Jx p=qJ[i];v[0]+=*Yk m*p;v[1]+=V0+W2[2]+=V0+2*W2[3]+=V0+3*W2[4]+=V0+4*W2[5]+=V0+5*W2[6]+=V0+6*W2[7]+=V0+7*KS)*p;}s+=qS[r/8]=sn(v)*G[r/8];}Vx)K9)C Ul)Kf=j,rt(Zt);}F t=hs(s);z+=log(t);t=1/t;Xo)Ht*=t;}R c=0;c<K;c++)be[(Ui)*KS+c]=ra[c]!=qH;Yd=Ui;k>s0;k--){Uh:in[k])K9)C j:vh[k])Kf=j,rt(Zt);Qb buf Xj;VF*qS=Yk(be+(k-1)*KS),*x=Yk(be+Uw*G=Yk(g+Uw*y=Yk buf,s{};Xo)y[i]=x[i]*G[i],Ht=VF{}C Vr Jx b=y[r/8]X hs(b)==0)B VF c[8]C q=0;q<8;q++)c[q]=VF{}+b[q];Y7*m=qQ+r*KS;Xo,m+=8)Ht+=*Yk m*c[0]+V0+Kj[1]+V0+2*Kj[2]+V0+3*Kj[3]+V0+4*Kj[4]+V0+5*Kj[5]+V0+6*Kj[6]+V0+7*Kj[7];}Xo)s+=Ht;F t=1/hs(s);Xo)Ht*=t;Uh:in[k])H5+Zt*KS,0,K*4)C j:vh[k])Ke=j,ja(Zt);}Ut(fj,Ua fj)U1 gr[j]=Ki>1e-3?-Ki:0,z-=xs*(Ki>1e-3?Ki*l[j]:0);Yd=s0;k<=N;k++E k>s0)Vx)gr[j]+=fj[Ub,fj[Ub=0;if(k==N)Y2 VF*Hz*b=Yk(be+Uw*v=Yk fj,s{};Xo)s+=Ht*b[i];F t=1/hs(s);Xo)b[i]*=t;if(k>k0)Xo)v[i]+=Ht*b[i];}Z z/xs;}J9 qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]U nh=Wt uk(S fa,Y su Ws gr Q,d Q,l2 Q,g2 Q,f=c4(t7,gr),c9=0;M e6=[&](Xz*a,Xz*b Ws s Yp Zo s+=a[j]*b[j]Wr s;}C it=0;;it++){c9 Yp Zo c9+=fabs(gr[j]J4 c9<su||it>=fa)Y2 Y aa[qL]U m=L nh,qL);X0(gr,N,d)C t=1;t<=m;t Jv h=(nh-t)%qL;aa[h]=e6(sH[h],d)*rH[h]U1 d[j]-=aa[h]*yH[h][j]Ji c=.5/xs;if(m P h=(nh-1)%qL;c=1/(rH[h]*e6(yH[h],yH[h]));}Ka d[j]*=c;R t=m;t;t--P h=(nh-t)%qL;Y b=e6(yH[h],d)*rH[h]U1 d[j]+=(aa[h]-b)*sH[h][j]Ji gd=e6(gr,d),mx Yp Zo mx=I mx,fabs(d[j])J4 gd<=0 E!nh)Y2 nh=0;B}Y st=Jk 10/xs/mx),f2=Jj tr=0 Zg;tr<8;tr++,st*=.35){Ka l2[j]=t7[j]-st*d[j];f2=c4(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Y2 Xb tr==8 E!nh)Y2 nh=0;B}S h=nh%qL;Ka sH[h][j]=l2[j]-t7[j],yH[h][j]=g2[j]-gr[j]H sy=e6(sH[h],yH[h]J4 sy>1e-12)rH[h]=1/sy,nh++;X0(l2,N,t7);X0(g2,N,gr);f=f2;}c4(t7,gr)Wr c9 Wd fb(F kc){J6 c[J7,d[J7 U1{F*x=&e3[t8[j]];Y7*a=al+Zt,*b=be+Zt;Yd=Qf;k<=Jn Vn x[k-Qf]=k>k0?a[k*KS]*b[k*KS]:0;}Hr&e:pr){Yh a=e.a,b=e.b;if(zu[b]<=1e-3)B Yh la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Y7 da=1-zu[a]X zu[a]<=1e-3){fill(e.h.Zy,e.h.W9,1.f);B}F t=0,u=0,q=da,v=da;Y7*ma=&e3[t8[a]],*mb=&e3[t8[b]];Z7<=hb-lb Vn t+=c[k]=mb[k]/e.h[k];Z7<=ha-la Vn q+=d[k]=ma[k]/e.f[k];Y7 ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=I ha,hb);k>=la;k--E k<=ha){F&f=e.f[k-la];f+=((ti>0?I 1e-4f,u*ti):1.f)-f)*kc D k>=lb&&k<=hb)u+=c[k-lb];}Yd=L la,lb);k<=hb;k++E k>=lb){F&f=e.h[k-lb];f+=((qi>0?I 1e-4f,v*qi):1.f)-f)*kc D k>=la&&k<=ha)v+=d[k-la];}}}Zx yf(Y kc){Xe o Q,p Q;Qb a1 Xj={},a2 Xj={}Xk){Vx)a1[Ub=a2[Zt]Yp Ul)a1[Ub=Jb,a2[Ub=qR[j];o[k]=Us=0;if(k<=k0)B VF x{},y{},*Hz*qP=Yk(be+k*KS)Jd w=Ht*qP[i];x+=w*(Yk a1)[i];y+=w*(Yk a2)[i];}Us=hs(x);o[k]=hs(y)Ji t=k0<0?0:t0;Yd=k0+1;k<=
N Vn{qN[k]+=(t-qN[k])*kc;if(k<N)t+=o[k];}t=0;Yd=Ui;k>k0;k--){t+=Us;qI[k]+=(t-qI[k])*kc;}}Y dk(S qD,S fa,Y su,F kc Ws e Yp r=0;r<=qD;r++){e5();e=uk(fa,su)X r<qD)fb(kc),yf(.8);}Z e;}Hn sw{Kk>Zu St{Zm b[WN];F v,ga,qf;S zo;};Y6 F NO=-1e30f;Qb nt Xj,Oc Xj,BT[64][256],LS[513*J7 U LK=0;T Wq P8[256][8];Y7*LP[513];Uv dm;F mb[513];Zl<Zl<T>>un;Uv cs,z5;Zl<T>ci,f7,hk;Uv sk,pw;Zl<array<F,1>>dum;Y occ=.8;F eps=1e-4,wbe=1,e7=1;ll bh=0,e8=0,sx=0,e9=0,ru=Wt qm=-1,dn=0;Yq>dq,x8;Y vf=-1;Y k8=0,rs=0,rw=1e-9;S xo=80,RR=1,RS=5;Y RQ=0;Zl<Wq>bk;Y RT=3,jw=.3,kc=.6;Uv rb,rx;Qb L1 Xj Xj,L2 Xj Xj;Zx xv(){ftz()C m=0;m<256;m Jv n=0;Jr if(m>>i&1)P8[m]K0=i Zg;n<8;)P8[m]K0=0;}}Zx vx(J xq&G,S z7){Yh KS=G.KS;rb.Xc(Zn(KS)*(N+2)+8);rx.Xc(rb Y8);J6 y[J7,z[J7 U1{S l=I Qf,z7-1),h=Jn+1;if(l>=h)B F s=Jj n=0;Yd=h;k>l;k--E k<h)s+=G.at(k,j);F q=L 1.f,I 0.f,s));y[n]=I q,eps);z K0=I 1-q,eps);}Z6<n;i Jx a;Zz&a,y+Hg);Zz y+i,&a,J8;Zz&a,z+Hg);Zz z+i,&a,J8;}Xo)rb[(h-i)*KS+G.Ub=y[i],rx[(h-i)*KS+G.Ub=z[i];}}Kk>OX Zx ek(xq&G,S W){Yh K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Kx.mu;un.Xv N,{}J4 W>9999){Hr*v:{&cs,&sk,&pw}Kl(10*W)Zg M*v:{&ci,&hk}Kl(10*W);}vx(G,0);{Y7 c=G.xs*.01,d=-Hj*G.xs/G.j8;Y9)Ka L2[j][i]=L1[Vp=c*K7)-F(G.xs);}Q5<Qc>>x9,nx;if(W>9999)Hr*v:{&x9,&nx}Kl(5*W);x9.Xv 1,Qc>{});F qf Yp Zo qf+=Jb;x9[0].qf=qf;x9[0].zo=K;Ym)S ag[J7,ca[J7;Yy(ag,520,Kg);Yy(ca,520,Kg)H x4=.2,q0=30;F rc=0;Z6<512;Xx L1[Kg][i]=L2[Kg][i]=0;Yy(LS+K*LK,K,0.f)H t0=k8>0?Xf:0,ds=0;ll dw=bh;bk.Xv N+1,0)X xo)Yd=0,l=N;k+2<N Vn if(RQ>0?(Ui-k<=RQ*l&&l-(Ui-k)>=5)||l-(Ui-k)>=xo:(k+1)%xo==0)bk[k]=1,l=Ui-k;A Zm pm Xj[WN];Zm qL[WN];Z5 pc Xj;Zu MQ{F sc;T id;};Zl<MQ>mq Xk){Uh:G.vh[k])if(ag[G.Ub==j)ag[G.H6 r=G.Zt;ag[r]=j;Qb t Xj;bc(t,L2[j],ca,K)C c=0;c<K;c++)LS[c*LK+r]=t[c];}R Xm)qL[w]Yp j:G.vh[Vb)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Y7 Ts=G.qN[Vb;J Zn n=x9 Y8;F fc=0;{S c=0 Qj<n;q+=1+n/64)fc+=x9[q].qf,c++;fc/=c D k8>0&&k>40&&!(k&7)&&bh>dw Ws now=Xf,wp=(now-t0-ds)/(bh-dw),xm=k8-now;R i=k;i<N;Xx if(bk[i])xm-=rs/rw*(N-i-1);W=L 45000.,I 3000.,xm/(N-k)/I wp,1e-9)));}F rd=0,bi=0,dl Xj;Y7*be=G.be+k*G.KS,*Ky C Vr Jv j=ag[r];pc[r]=Zp if(j==Kg){nt[r]=NO;Oc[r]=dl[r]=0;B}F w=ly[r]-e7*F(G.xs*(G.t7[j]+G.rq[j]));dl[r]=ln[r]-w;rd+=w;Oc[r]=cc*qR[j];bi=I bi,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jb*Ts-F(qR[j])*Jb+qR[j]*fc)C Xm)pm[r][w]Yp p:kj[j])if(hi[p]>=k E lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=true;Yv nt[r]=NO;}}R g=0;g<n32;g++){F*t=BT[g];t[0]Yp m=1;m<256;m Jv l=Vl(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z5.Xc(n);Yy(mb,K+1,NO);mq Uk;e8+=n Qj<n;q++){Kr[q];J T Wq*y=(J T Wq*)s.b;F a=0,b=0,c=0,d Yp g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];F x=s.v+rd+((a+b)+(c+d))-cc*(s.ga-Ts)*s.qf,dp=fc-s.qf;Zm m Yp Xm)m|=qL[Jt __builtin_expect(m!=0,0)P ne=0,r Yp Xm){Zm z=qL[Jt z)ne+=__builtin_popcountll(z),r=w*64+Vy(z);}z5[q]=NO;if(ne==1)mq.Z3{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],T(q<<9|r)});B}z5[q]=x;x+=I 0.f,dp*bi)X x>mb[s.zo])mb[s.zo]=x;}F Q4=NO,mk[513]C c=0;c<=K;c++E mb[c]<=NO)B VF x=VF{}+NO;Hh*nz=(Uu)nt;H7+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q4=I Q4,mb[c]+mk[c]);}Hr&x:mq)Q4=I Q4,x.sc);Xz zu=W/(1-x4);Zn xr=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,W/16)));F ba=-1e20f;if(Q4<=-1e25f){qm=-1;Z;}M fd=[&]Qu q,F th,F*os,T*oi)AL{Kr[q];Y7 bs=z5[q],dp=fc-s.qf,tp=bs+I 0.f,dp*bi);Y7*p=LP[s.zo]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uu)p+dp*((Uu)p)
[1];VI sl=((Wl*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(J VX*)s.b;wd=Yi(bb,ix)We Jr wd[i]=((Yh*)s.b)[ix[i]]U m=y6((VI)(sc>th))&~y6(wd<<(31-(sl&31)));VB pb;Zz&pb,P8[m],8);VI pv=Yt(pb,VI);VF a=Yi(sc,pv);VI b=Yi(sl|S(q<<9),pv);Zz os+o,&a,J8;Zz oi+o,&b,J8;o+=__builtin_popcount(m);}Z o;}C att=0;;att++,q0*=2){Y7 wf=n*20<zu||att>4?-1e20f:Q4-q0;dm.Xc(Zn(K+1)*(K+16)*3+64);F*lp=dm.Vi;lp+=(-Qu)lp/4)&7;R c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Y7 w1=wf-mb[c];Zu E2{F k;S r;}e[J7 U m=0;Hh*nz=(Uu)nt;if(mk[c]>w1)H7+nz[i]C z=y6((VI)(y>I w1,-1e25f)));z;z&=z-1 P r=Vl(z);e[m++]={y[r],i*8+r};}Xb m>24)sort(e,e+m,[](J E2&a,J E2&b){Z a.k>b.k;});Yv R a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}R a=0;a<m;a+=8,lp+=24)Jr{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jr lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 D n*20<zu){q0=60;Y2}pw Uk;J6 os[1024];A T oi[1024]V4 q=xr/2;q<n;q+=xr E z5[q]<=NO Wg m=fd(q,wf,os,oi);Z6<m;Xx pw.Z3 os W1;}for(Zn q=xr/2;q<mq Y8;q+=xr)if(mq[q].sc>wf)pw.Z3 mq[q].sc);Zn rk=zu/xr;if(pw Y8>rk+1){Ql+rk,Vt;ba=pw[rk];q0=I 4.,1.3*(Q4-ba)+1);Y2 Xb wf<=-1e19f){q0=60;Y2}}J Zn cap=2*Zn(zu)+64*(K+16)+1024;if(cs Y8<cap)cs.Xc(cap),ci.Xc(cap);Zn nc=0;M yg=[&]Qu to){pw.Xv cs.Zy,cs.Zy+nc);Ql+to,Vt;ba=pw[to];Zn m=0 V4 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>ba;}nc=m;}Qj<n;q++E z5[q]>NO)nc+=fd(q,ba,&cs[nc],&ci[nc]J4 J3);}Hr&x:mq)if(x.sc>ba){cs[nc]=x.sc;ci[nc++]=x.id;if(J3)D nc>1.25*zu+64)yg(zu);e9+=nc X!nc){qm=-1;Z W8 lg=8;Ve(1u<<lg)<nc*2)lg++;f7.Xv 1u<<lg,0);nx.Xc(nc);hk.Xc(nc);sk.Xc(nc);T m=0;Y7 t8=rc;F mx=NO V4 c=0;c<nc;c++){J T id=ci[c],r=id&511;Kr[id>>9];Yh j=ag[r]X pc[r]){Zm z Yp Xm)z|=pm[r][Jt z)B}Qc>&t=nx[m]C Xm)t.b[w]=(s.b[w]|(r>>6==T(w)?1ull<<(r&63):0))&~qL[w];A J Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Ju,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;R Xm)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Ju;T x=h>>(64-lg),tg=h&255;Y7 v=s.v+LS[s.zo*LK+r]-cc*Jb*s.ga-t8;S at=-1 Zg;f7[x];x=(x+1)&((1u<<lg)-1)E(f7[x]&255)!=tg)B T i=(f7[x]>>8)-1;J Qc>&o=nx[i];Z5 e=o.zo==S(r)C Xm)e&=o.b[w]==t.b[w]X e){at=i;Y2}Xb at>=0){sx++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=I mx,v);B}t.v=v;t.ga=s.ga+qR[j];t.qf=s.qf-Jb;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=I mx,v);f7[x]=++m<<8|tg D!m){qm=-1;Z;}x4=.7*x4+.3*L.75,1-Y(m)/nc)X m>1.1*W+64){pw.Xv sk.Zy,sk.Zy+m);Ql+W,Vt;F c=pw[W];T o=0 Zg T Zr<m;Xx if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bh+=m;nx.Xc(m);un[k].Xv hk.Zy,hk.Zy+m);rc=mx;x9.Ue(nx)C j:G.vh[k])if(ca[G.Ub==j)ca[G.H6 c=G.Zt;ca[c]=j;bc(LS+c*LK,L1[j],ag,K)D bk[k]Ws a=Xf;bj<WN>(G,k,x9);a=Xf-a;ds+=a;rs+=a;rw+=N-k-1;}}c5<WN>(x9);}Kk>Zx bj(xq&G,Qw,Zl<Qc>>&x9){Yh K=G.K;Kx.mu,Ts=G.qN[Vb;Y7*Ky,*be=G.be+k*G.KS;J6 dl Xj U re Xj;Yy(re,512,-1)U1 if(Qf<=k&&Jn>k)re[G.Ub=j;R Vr++)dl[r]=re[r]<0?0:ln[r]-ly[r]+e7*F(G.xs*(G.t7[re[r]]+G.rq[re[r]]));Uv sc(x9 Y8);F Q4=NO Qj<x9 Y8;q++Kc&s=x9[q];F x=s.v-cc*(s.ga-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)C e=Ha=s.b[e];b;b&=b-1)x+=dl[e*64+Vy(b)];sc[q]=x;Q4=I Q4,x)Ji ry=0;J6 fj Xj;Ut(fj,Ua fj);Ut(G.ve,Ua G.ve);G.t0=0 Qj<x9 Y8;q++Ws w=jw*(sc[q]-Q4)X w<-12)B w=exp(w)Hl&s=x9[q];ry+=w;G.ve[s.zo]+=w;G.t0+=w*s.ga;R e=Ha=s.b[e];b;b&=b-1)fj[e*64+Vy(b)]+=w;}R Vr++)G.ve[r]/=ry;G.t0/=ry;Yy(G.zu,N,1.)U1 if(Jn<=k)G.Ki
=0;X2 Qf<=k)G.Ki=I 0.,1-fj[G.Ub/ry);G.k0=k;G.nh=Wt dt=G.t0-G.qN[Vb C m=k+1;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.dk(RR,RS,RT,kc);vx(G,k+1);}Kk>Zx c5(Zl<Qc>>&x9){Yq>id(x9 Y8)V4 Zr<id Y8;Xx id[i]=i;S kp=min<S>(id Y8,60);X3(id.Zy,id.Zy+kp-1,id.W9,[&]Ys{Z x9[a].v>x9[b].v;});qm=vf=-1;R q=0;q<kp;q++){Yq>r(N);T c=id[q];Yd=N;k--;){T x=un[k][c];r[k]=x&511;c=x>>9 Ji g=0,e=0,t=0,co=ji Xk E k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x5[r[k]];t+=qR[r[k]]Ji f=(jp+g)/(jp+100.*(Ui))*100*exp(-co*qw-Hj*e)X f>vf)vf=f,x8=r,dn=g;if(co<=qP&&f>qm)qm=f,dq=r;}}Zx go(xq&G,S W){G.K<=128?ek<2>(G,W):G.K<=256?ek<4>(G,W):ek<8>(G,W);}};Xe KMX=.3;A xq gd;A sw bm;Wk rg(qc&x9,Y k8 Ws warm=ts;ts=0;Yq>p(N);Y9)p[i]=i;sort(p.Zy,p.W9,[]Yw P x=lo[a]+hi[a],y=lo[b]+hi[b]Wr x<y||(x==y&&a<b);});gd.q8(1/(jp+88.*(Ui))J4 gd.K>(gd.pr.Xq?KMX+.2:KMX)*N)O bm.xv();gd.t9(p.Vi)H Q4=-1;Hw<6;z6++E z6){gd.t9(bm.x8.Vi);gd.k0=-1;Yy(gd.zu,N,1.);gd.bg(1/(jp+bm.dn));}gd.bd(20);gd.dk(z6?3:6,12,8,.6);bm.k8=z6?k8:0;R w=z6?30000:100;;w*=10){bm.go(gd,w)X!bm.x8.Xq||w>3000)Y2 Xb bm.x8.Xq)Y2 if(bm.qm>Q4){Q4=bm.qm;x9.xv(bm.dq);qp(x9)D(z6&&Q4>0)||Xf>k8)Y2 if(bm.qm<0)gd.mu*=1.5;}bm.un Uk X Q4>0)ts=warm;Z Q4>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xz TL=atof(envs("ROUTE_TL","4.75"));RNG zk(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fk();N Uz;L0=zd();qP=zd();Qv.Xc(N);qR.Xc(N);x5.Xc(N);dx.Xc(N);jp=0;Y9){Qv[i]=wv();qR[i]=zd();x5[i]=zd();dx[i]=zd();jp+=Qv[i];ji+=x5[i]*L0+qR[i]*dx[i];}SR.Xv(Zn)N*N,0);{us()V4 Zr<Qu)N*N;Xx{Zk h=(Zk(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(T Q1 35)*1111+h%1111)|((h U0)%1001<<17);}}S qQ Uz;xu.Xv N,{});kj.Xv N,{})C e=0;e<qQ;e++Ug Uz-1,v Uz-1;xu[u].Z3 v);kj[v].Z3 u);}lo.Xc(N);hi.Xc(N);Y9){lo[i]Uz-1;hi[i]Uz-1;}qB=jp+100.0*(Ui);qw=Up/Q7)qP;j2();Y9)yl[i]={S(qR W1,Qr}H wg Yp a=0;a<N;a++Ws m Yp b=0;b<N;b++)m=I m,sv(Kz);wg+=m;}v0=I Up,jp+0.7*wg)J5 Wu)Kb=(Je);gf=.15;uz();jj(Up/v0);zy();Yq>gb=kr([](S,Km uu(v);}J4 gb.Xq||!zx(gb)){Zl<Wq>nm(N,0);gb Uk;fl(nm,0,&gb)D!zx(gb))Z 1;qc x9;x9.xv(gb);qp(x9)X N>=2){rg(x9,TL*.5);{S vg=0;U7)vg+=hi[i]-lo[i];zv.xx=vg>.26*N*N&&qQ<2*N;Y k9=N>=150&&vg>.22*N*N&&qQ<3*N?.95:.95;ct(x9,zk,TL*(N<50?.962:k9),.7);x9=Jq?x9:jb;if(N>=50&&!Jq Ws tm=Xf X fh.n)fh.uk(x9,L TL*.985,tm+TL*0.05));}}qc s=Jq?x9:jb;t5(s,TL*0.994)X!Jq&&Xf<TL){s=jb;t5(s,TL);}}TK(0)Z6<7;Xx printf("%.0f ",CT[i]*1e-6);T hs Yp x:jb.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),j6,hs,vk.at)Wr 0;}
