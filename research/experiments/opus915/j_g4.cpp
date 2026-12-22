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
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}
#define I for(int
#define Y double
#define S int
#define Z return
#define J const
#define A static
#define Zg ;for(
#define B continue;
#define R float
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
#define Z5 __builtin_shuffle
#define Z6 I Zr
#define Z7 I k=0;k
#define O Z Zp
#define P ){S
#define Ya J Z4,J qu&m
#define Yb Z4,J qu&m
#define Yc J Z4
#define Yd I k
#define Ye Z true;
#define Yf S a=m.a,b=m.b,c
#define C ;I
#define Yh J S
#define Yi bool
#define Yj s.PO
#define Yk (VF*)
#define Yl -numeric_limits<Y>::infinity()
#define Ym alignas(32
#define Yn s.PP
#define Yo s.q3
#define Yp =0;I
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
#define F min(
#define D ;}if(
#define U ;S
#define Y6 A constexpr
#define Y7 J R
#define Y8 .size()
#define Y9 Z6<N;i++
#define L max(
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
#define Xx clamp(
#define Xy J Y
#define Xz copy_n
#define X0 int16_t
#define X1 Yv if(
#define X2 nth_element
#define X3 s.qn
#define X4 u][v]
#define X5 qg.qs[u]
#define X6 Yo[v]
#define X7 IN[IP]
#define X8 short
#define X9 m.c
#define Va k+1]
#define Vb s,m)
#define Vc x=V[a],y=V
#define Vd while(
#define Ve v=0;v<N;
#define Vf uint16_t
#define Vg Xl*.000002
#define Vh data()
#define Vi m.a
#define Vj V[i
#define Vk __builtin_ctz
#define Vl s.zs
#define Vm ;k++)
#define Vn zk.qh
#define Vo i][j]
#define Vp Xd i,S j
#define Vq r=0;r<K;r
#define Vr )C a=0;a<N;
#define Vs pw.end(),greater<R>())
#define Vt zk.qs()
#define Vu Yd=a;k
#define Vv *X3-0.002*rv
#define Vw I j:vh[k]
#define Vx __builtin_ctzll
#define Vy Yz Yi
#define Vz *Yk(m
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
#define Ub .001*X3
#define Uc swap
#define Ud .001
#define Ue P u
#define Uf I j
#define Ug N-1
#define Uh X9+1
#define Ui .clear()
#define Uj j:in[k]
#define Uk Vd X7>='0'&&X7<='9'
#define Ul Z4,qb&w,RNG&r,Xw qa
#define Um Gi+=m.py;s.Ei+=m.pz
#define Un 1.0
#define Uo qf,qa
#define Up p[k]
#define Uq s.zb+=V4;s.Um;s.ks(
#define Ur memset
#define Us i++)
#define Ut J VF*
#define Uu Zl<R>
#define Uv k*KS),
#define Uw (J VH*)
#define Ux r.qs()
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
#define U9 u2[v][Xi(F nr[v]
#define Wa lo[v]
#define Wb ze(0,Ug)
#define Wc J Yq>
#define Wd ;}Zx
#define We ;}Yv
#define Wf s.zb
#define Wg )B S
#define Wh hi[u]
#define Wi jk(s,m,1,qf)
#define Wj x=V[p1],y=V[p2
#define Wk A Yi
#define Wl J VI
#define Wm xt.qy
#define Wn Yo[u]
#define Wo Yj[b]-Yj[a]
#define Wp Yn[b]-Yn[a]
#define Wq char
#define Wr ;Z
#define Ws ){Y
#define Wt 0;Y
#define Wu I Ve v++
#define Wv (k+1)*G.KS]
#define Ww y==x||y==x+1)O
#define Wx Uo,q2-1)){jg.yz
#define Wy Ys{Z(a<0||b<0)
#define Wz J Zk qQ=524287u;m.py=U4 n1&qQ
#define W0 -Yj
#define W1 [i])
#define W2 KS)*p;v
#define W3 Ud+38*F.01,X3)
#define W4 first
#define W5 I Z2
#define W6 -Yn
#define W7 ;memmove
#define W8 ;}S
#define W9 end()
#define Qa qz&&qe
#define Qb Ym)R
#define Qc St<WN
#define Qd lo[u]
#define Qe u,v)
#define Qf lo[j]
#define Qg s,zk,m
#define Qh (q4&16383)
#define Qi V2 q=0;q
#define Qj P p1=Vi,p2=X9
#define Qk X2(pw.Zy,pw.Zy
#define Ql P Yx=m.j,d=Uh
#define Qm Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qn Xl)-U4 o1 Xl+(o2 Xl+(o3 Xl
#define Qo pz+=U4 t U2+(z U2)-U4 l U2
#define Qp {0,1,2,3,4,5,6
#define Qq S(x5 W1,X0(lo W1,X0(hi W1
#define Qr v5[Xi(xe)]
#define Qs t=0;t<ns;t+=8)
#define Qt L 0.,ph.xa-te)-td-1.e-12
#define Qu (Zn
#define Qw S k
#define Qx (Zk)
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
#define Q8 Q Q
#define Q9 O S
#define Ja J{Z
#define Jb x5[j]
#define Jc 2*i+1],VI
#define Jd ;Z6<K/8;Us{VF
#define Je sr(Qe&Xp+((sr(Qe U2<<19
#define Jf );Qz=U4 n1 Xl+(n2 Xl+(n3
#define Jg zm>=0?zm:k2[Vt&4095]/z2
#define Jh 1ULL<<
#define Ji ;}Y
#define Jj 0;S
#define Jk F 1.,
#define Jl w.q0
#define Jm Vm if(k
#define Jn hi[j]
#define Jo Uf=0;j
#define Jp *(VI*)
#define Jq jb.p.Xq
#define Jr Z6<8;Us
#define Js v3[x]+vi[y]-
#define Jt w]&~s.b[w]X
#define Ju 0xD6E8FEB86659FD93ull
#define Jv ++P
#define Jw ;J Yi
#define Jx +=8){VF
#define Jy w.zg(m)
#define Jz (q4&8191)==0
#define J0 SR[Qu)a*N+b]
#define J1 Ya P Yx=X9,d6=b-a,d7
#define J2 py+=U4 t&Xp+(z&Xp)-U4
#define J3 nc>2*Zn(zu)+256)yg(zu
#define J4 )X
#define J5 C Z2
#define J6 A R
#define J7 520]
#define J8 32)
#define J9 Y6 S
#define Ka I Zo
#define Kb qd[X4
#define Kc ){M
#define Kd ra[Ua
#define Ke ca[Ua
#define Kf xq::qH
#define Kg 1]:N
#define Kh zu[j]
#define Ki KS)*c
#define Kj V0<S WN
#define Kk )v->reserve
#define Kl S v){Z
#define Km Y qf,Y qa
#define Kn Z7<N;++k
#define Ko C j=0;j
#define Kp ue+(b-a)
#define Kq J Qc>&s=x9
#define Kr w=0;w<W;w++
#define Ks O V7=2;Vi=a;V5=b;X9
#define Kt 56&15)<v4&&na)u=xx[(
#define Ku &](VI q)AL{VI x=qx(qJ
#define Kv Wr(Js(q&Yu*Ub+(q Vg)
#define Kw Y7 cc=G.xs*qw/G.j8*G
#define Kx ly=&rb[Wv,*ln=&rx[Wv
#define Ky a,b)
#define Kz [n++]
#define K0 jd[u]
#define K1 Vj-1]
#define K2 i,j)
#define K3 s.ze(Vi,X9)
#define K4 ++z6){U7 Ws qm=-1e6
#define K5 0;r<2;r++){J X8 sh
#define K6 0;e<WN;e++)for(Zm b
#define K7 R(sv(K2)+d*R(rv(K2
#define K8 if(Ke==j)Ke=qH,rt(Zt
#define K9 v=0;Uk)v=v*10+Q1'0'
#define Ha U4 o1&qQ)+(o2&qQ)+(o3
#define Hb J2 l&Xp+(h&Xp);m.Qo
#define Hc v=ky[u][Xi(J8]Xu;if
#define Hd Q3 x=Vj],y=V[j];T
#define He i,J8;a=sp(a)*R(occ
#define Hf Ut l=(Ut)(LS+c*LK),
#define Hg 0.0
#define Hh .002
#define Hi copy
#define Hj ;M
#define Hk I t
#define Hl 506]
#define Hm };Zu
#define Hn V[c
#define Ho w.qy
#define Hp jw&&q1
#define Hq for(M
#define Hr &&Xs>=4
#define Hs qS[i]
#define Ht pair<S,S
#define Hu w.xp(s
#define Hv I z6=0;z6
#define Hw vk.x0(s)
#define Hx Z4,qb&w,J
#define Hy qS=Yk(al+Uv
#define Hz f&=f-1){Yh
#define H0 *qw,-0.5*zz,2.0*zz
#define H1 i=Ug;i>=0;i--Ue=p3
#define H2 Qs{Wl qG=Jp(ci+t),qK
#define H3 H2=Jp(cj+t),K=Jp(ck
#define H4 AL{Yh i=ci[q],j=cj
#define H5 if(Kd==j)Kd=qH,Ur(qQ
#define H6 Ua=Kf;Uf:G.in[k]P
#define H7 Z6<n8;Us{VF y=l[i]
#define H8 [i]-v3[j]:qo[Vo-vi
#define H9 ;Zk l=sr(x,v),h=sr
#define La sr(y,v);m.Hb+(h U2
#define Lb Hk=ns;t&7;t++)ci[t
#define Lc jv+jk(s,h,1,qf)+k7
#define Ld s);zy();mf(qe);zp(
Zu RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm qs(){s^=s<<13;s^=s>>7;s^=s<<17;Z s Ji uni(){Z(qs()>>11)*(Un/9007199254740992.0)W8 qh(S n){Z(S)(((qs()V3*(Zm)Qx n)V3;}};A J Wq*envs(J Wq*k,J Wq*d){J Wq*v=getenv(k)Wr v?v:d;}Q5<Wq>IN;A Zn IP=0;Xg fk(){IN.Xc(1<<22);Zn jz=0 Zg;;E jz==IN Y8)IN.Xc(IN Y8*2);Zn r=fread(IN.Vh+jz,1,IN Y8-jz,stdin)X r==0)Y2 jz+=r;}IN.Xc(jz);IN.Z3 0);}Xg us(){Vd X7&&(X7==' '||X7=='\n'||X7=='\r'||X7=='\t'||X7=='\v'||X7=='\f'))IP++;}A ll zd(){us();ll K9)Wr v;}Xe wv(){us()H K9)X X7=='.'){IP++H f=0.1;Uk){v+=Q1'0')*f;f*=0.1;}}Z v;}Xh N;A ll L0,qP;Q5<Y>Qv;Q5<ll>qR,x5,dx;Q5<Zk>SR;Q5<Yq>>xu,kj;A Yq>lo,hi;Xe jp,qB;Yz Zk sr Wy?0u:J0;}Q6 sv Wy?Hg:Q7)(J0&0x1FFFFu)*0.001;}Q6 rv Wy?Hg:Q7)(J0 U2*0.001;}Q6 wh(Y G){Z qB==0?Hg:log(L jp+G,1e-12));}Xe qw=Un;Q6 wi(Y G,Y qn,Y dG E qB==0)Z Hg;if(qn>Un||jp+G+dG<Un)Z wh(G+dG)-wh(G)H x=dG*qn;if(x>=0.05||x<=-0.05)Z wh(G+dG)-wh(G)Wr x*(Un-x*(0.5-x*(Un/3.0-x*0.25)));}Q6 dy(Y z Ws zc=z>-20.0?z:-20.0;zc=zc<Hg?zc:Hg;int32_t ww=(int32_t)(12102203.0f*(R)zc+1064986823.0f);R r;Zz&r,&ww,sizeof r)H v=z>-20.0?Q7)r:Hg;Z z>=Hg?Un:v;}Wk xd;A ll ji;A ll jq(Wc&p){ll ctx=0,c=ji;I a:p){c+=x5[a]*ctx;ctx+=qR[a];}Z c;}Xg yh(Wc&p,ll&Gi,ll&Ei){Gi=Ei=0;Z7+1<N Vm{Zk v=SR[Qu)Up*N+p[Va];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xg dz(Wc&p,Y&G,Y&qH){ll Gi,Ei;yh(p,Gi,Ei);G=(Qm;}Xe d3(Wc&p Ws G,qH;dz(p,G,qH)Wr wh(G)-Q7)jq(p)/Q7)qP-0.002*qH;}Wk zx(Wc&p E(S)p Y8!=N)O Yq>q3(N,-1)Xk E Up<0||Up>=N||q3[Up]!=-1)O q3[Up]=k;}W5{if(q3[u]<Qd||q3[u]>Wh)O I U6)if(q3[u]>=q3[v])O}Ye}Zu rz{S o,p;X0 e,l;};A rz yl Q;A Yq>p3;Xh kk=0;Q5<Zm>kl,kd;Vy wx Ys{Z(kl[Qu)a*kk+(b>>6)]>>(b&63))&1ULL;}Vy wy Ys{J Zm*da=&kd[Qu)a*kk],*ab=&kl[Qu)b*kk]C w=0;w<kk;++w)if(da[w]&ab[w])Ye O}Vy p4 Ys{Z a!=b&&!wx(Ky&&L lo[a]+1,lo[b])<=F hi[a]+1,hi[b])&&!wy(Ky;}CW Xg j2(){Yq>km(N,0)J5 I U6)km[v]++;p3 Ui;Yq>st;W5 if(!km[u])st.Z3 u);Vd!st.Xq Ue=st.back();st.pop_back();p3.Z3 u)C U6)if(--km[v]==0)st.Z3 v)W8 W=(N+63)/64;kk=W;Zl<Zm>wz(Qu)N*W,0),gc(Qu)N*W,0)C H1[i]C U6){wz[Qu)u*W+v/64]|=Jh(v%64)C Kr)wz[Qu)u*W+w]|=wz[Qu)v*W+w];}}Y9 P v=p3[i]C u:kj[v]){gc[Qu)v*W+u/64]|=Jh(u%64)C Kr)gc[Qu)v*W+w]|=gc[Qu)u*W+w];}}kl=gc;kd=wz;M ym=[&](J Zl<Zm>&bs,S u){Yq>vh;I Kr){Zm x=bs[Qu)u*W+w];Vd x P b=Vx(x);vh.Z3 w*64+b);x&=x-1;}}Z vh;}C round=0;round<4;round++){Yi jr=Zp I H1[i];Yq>d=ym(wz,u)X d.Xq)B Yq>hs;I v:d)hs.Z3 U5);sort(hs.Zy,hs.W9)U qm=Wh V2 k=0;k<hs Y8 Vm qm=F qm,hs[k]-(S)(k+1)J4 qm<Wh){Wh=qm;jr=true;}}Y9 P v=p3[i];Yq>a=ym(gc,v)X a.Xq)B Yq>ls;I u:a)ls.Z3 Qd);sort(ls.rbegin(),ls.rend())U qm=Wa V2 k=0;k<ls Y8 Vm qm=L qm,ls[k]+(S)(k+1)J4 qm>Wa){Wa=qm;jr=true;}Xb!jr)Y2}}Wk fl(J Zl<Wq>&kn,S q8,Yq>*vh=nullptr){Yq>km(N,0)J5 if(!kn[u])I U6)km[v]++;Zl<Yq>>ut(N+1);priority_queue<Ht>,Zl<Ht>>,greater<Ht>>>p5;M yo=Xd v,Qw E Wa<=k)p5.push({U5,v});Yv ut[Wa].Z3 v);}J5 if(!kn[u]&&km[u]==0)yo(u,q8);Yd=q8;k<N Vm{I v:ut[k])p5.push({U5,v});ut[k]Ui X p5.Xq)O M[h,v]=p5.Q4();p5.pop(J4 h<k)O if(vh)vh->Z3 v)C w:xu[v])if(--km[w]==0)yo(w,k+1);}Ye}V0<class w0,class d4>A Yq>vy(w0 ko,d4 d5){Yq>kq(N),bk(N),vm;Zl<Wq>kn(N)C Ve++v){kq[v]=kj[v]Y8;++bk[U5];}Kn P ql=0,w1=k Zg;w1<N;++w1){ql+=bk[w1]X ql>=w1-k+1)Y2}S qm=-1,zo=k?vm.back():-1;Y zl=Yl C Ve++v E kn[v]||kq[v]||Wa>k||U5>w1||U5<k U3 x=ko(zo,v)X x>zl){qm=v;zl=x;}Xb qm<0)Z{};vm.Z3 qm);kn[qm]=1;--bk[hi[qm]]C v:xu[qm])--kq[v];d5(qm);}Z vm;}A Yq>kr(J function<Y(S,S)>
&ko){Z vy(ko,[](S){});}A Yq>vz(Wc&fm){Yq>p6(N)Xk)p6[fm[k]]=k;Z kr(Xd,Kl-Q7)p6[v];});}Xe v0=Un;Q6 wEdge Ys{Z sv(Ky-0.002*v0*rv(Ky;}Xe uu(Kl qR[v]==0?1e18:Q7)x5[v]/Q7)qR[v];}HX A Zk qd Q8;Ym)Xh fn Q Xj;J6 yp;Zu r3{S v;r3(ll x=0):v(S(x)){}operator ll()Ja v;}Hm qc{Yq>p,q3;r3 PO[J7,PP[J7;Zk zs Xj={}U lw Xj={};ll zb=0,Gi=0,Ei=Wt G=0,qH=0,qn=Un;Zx ks(){G=(Qm;qn=(jp+G>=Un)?(Un/(jp+G)):2.0 Wd xv(Wc&r4){p=r4;q3.Xv N,0);Wb;zb=jq(p);yh(p,Gi,Ei);ks()Wd ze(Y0,S c){Vu<=c Vm{q3[Up]=k;PO[Va=PO[k]+qR[Up];PP[Va=PP[k]+x5[Up];}Yd=L a-1,0);k<=c Vm uv(k)Wd uv(Qw Ue=Up U v=k+1<N?p[Va:N;zs[u]=v<N?Kb:0;lw[u]=X0(fn[X4)Ji qE()Ja wh(G)-Q7)zb*qw-0.002*qH W8 at(Qw)Ja(k<0||k>=N)?-1:Up;}Hm qu{S xh=0,a=0,b=0,c=0,py=0,pz=0,j=0;ll dC=0;};Yz Zk uw Ys{Z a<0||b<0?0u:qd[a][b]Q0 xl(Yc,Qy P Yx=X9;S pa=Xr(a-1),x1=V[a],xb=V[b-1],y1=V[b],yc=Hn],nc=Xr(c+1);Zk o1=uw(pa,x1),o2=uw(xb,y1),o3=uw(yc,nc),n1=uw(pa,y1),n2=uw(yc,x1),n3=uw(xb,nc);Wz)+(n2&qQ)+(n3&qQ))-Ha&qQ)Jf Qn);ll OA=Wo,PA=Wp,OB=Yj[c+1]W0[b],PB=Yn[c+1]W6[b];V4=OB*PA-OA*PB;}Vy qk(J1=c-b+1;if(d6<=d7){Vu<b Vm I y:xu[Xn]P q=Yo[y]X q>=b&&q<=c)O}}Yv{Yd=b;k<=c Vm I x:kj[Xn]P q=Yo[x]X q>=a&&q<b)O}}Ye}Vy vj(J1=c-b+1;Vu<b Jm+d7>hi[Xn])O Yd=b;k<=c Jm-d6<lo[Xn])O Z qk(Vb Q0 ux(Yb P*p=V.Vh+Vi,x=V5-Vi,y=Uh-V5,t Q X x<y){Zz t,p,Y1*x)W7(p,p+x,Y1*y);Zz p+y,t,Y1*x)We{Zz t,p+x,Y1*y)W7(p+y,p,Y1*x);Zz p,t,Y1*y);}K3 Q0 wj(Yc,Qy Qj;S Wj],a=Xr(p1-1),b=V[p1+1],c=V[p2-1],d=Xr(p2+1);Zk o1=uw(a,x),o2=uw(x,b),o3=uw(c,y),o4=uw(y,d),n1=uw(a,y),n2=uw(y,b),n3=uw(c,x),n4=uw(x,d);Wz)+(n2&qQ)+(n3&qQ)+(n4&qQ))-Ha&qQ)+(o4&qQ)Jf Xl+(n4 Qn+(o4 Xl);ll OM=Yj[p2]W0[p1+1],PM=Yn[p2]W6[p1+1];V4=(qR[y]-qR[x])*PM+qR[y]*x5[x]+OM*x5[x]-qR[x]*x5[y]-OM*x5[y];}Vy xw(Ya Qj,Wj]C z:xu[x]P q=Yo[z]X q>p1&&q<=p2)O}I z:kj[y]P q=Yo[z]X q>=p1&&q<p2)O}Ye}Vy v1(Ya Qj,Wj]X hi[x]<p2||lo[y]>p1)O Z xw(Vb Q0 wk(Yb){Uc(V[Vi],V[X9]);K3;}Yz S p7(RNG&zk E N<=1)Z 1;Zm r=Vt;Zk r5=Qx(r V3,r6=Qx r;S lim=(r6<3435973837u)?F Ug,12):(Ug)Wr 1+Q2 r5*Qx lim)V3;}Q5<Yq>>q6;A Yq>v2,jd;Xe v3 Q,vi Q,qo Q8,je,uy,kt;Xh q2;Xe bl Q8,gf;A ll d8 Q8;Xh d9 Q,w2 Q;Xg uz(){W5{S l=0,n=0;ll a Q;Wu)if(u!=v E wx(Qe||U5<=Qd)++l;X1!wx(v,u)&&Wa<Wh)a Kz=qR[v]*x5[u]-qR[u]*x5[v];}sort(a,a+n);ll*p=d8[u];p[l]=0;Z7<n;++k)p[l+Va=p[l+k]+a[k]U x=d9[u]=L l,Qd),y=w2[u]=F l+n,Wh);ll z5=*min_element(p+x,p+y+1);Yd=x;k<=y Vm Up-=z5;}W5 Wu P l=L d9[u],d9[v]-1),r=F w2[u],w2[v]-1)X l>r){bl[X4=1e5;B}M f=Xd k){Z d8[u][k]+d8[v][Va;};Vd l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yv r=m;}bl[X4=qw*f(l);}}Xg jj(Y t){je=.72;uy=.55;kt=.48;q2=4;I u=0;u<N;++u)I Ve++v)qo[X4=p4(Qe?sv(Qe*t-Hh*rv(Qe-gf*bl[X4:-1e9;Hv<q2;K4,V1=qm;I Z0++j Ws q=z6%2?qo[j]H8[j]X q>qm)V1=qm,qm=q;X1 q>V1)V1=q D qm<-10)qm=0;if(V1<-10)V1=qm;Y&x=z6%2?vi[i]:v3[i];x=.55*x+.45*(uy*V1+(1-uy)*qm);}}}Xg js(Yc){Hv<2;K4;I Z0++j E Yo[z6%2?i:j]==1+Yo[z6%2?j:i]U3 q=z6%2?qo[j]H8[j];qm=L q,qm)D qm<-10 U3&x=z6%2?vi[i]:v3[i];x=(x+qm)*.5;}}}Xg zy(){q6.Xv N,{}Vr++a Kc&ja=q6[a]C b=0;b<N;++b)if(p4(Ky)ja.Z3 b)U ql=F 24,S(ja Y8));partial_sort(ja.Zy,ja.Zy+ql,ja.W9,Xd x,S y){Z qo[a][x]-je*vi[x]>qo[a][y]-je*vi[y];});ja.Xc(ql);}v2.Xv(Zn)N*24,0);jd.Xv N,0 Vr++a){jd[a]=(S)q6[a]Y8;Hi(q6[a].Zy,q6[a].W9,v2.Zy+Qu)a*24);}}Zu p8{S qs Q[16];T Wq gg Q[16][16],x6 Q[16];Zx vn(){Y9)Jo<ql;j Jv n=0;Z7<ql Vm if(qs[i][k]>=0&&qs[i][k]!=qs[Vo)gg[Vo Kz=k;x6[Vo=n;}}S p9(S i,S j,T ua P n=x6[Vo;Z n?gg[Vo[(ua*n)>>8]:j W8 ql=0,qj=Wt ke[16]{};Zx nb(Yc,Y ku E ql
==16 P bn=0,nd=-1,w3=Jj r7[16]{};Z7<Ug;++k Kc ja=qs[Xn]Ko<16;j++)r7[j]+=ja[j]==V[Va;}Z6<16;i++E r7[i]>nd)nd=r7[i],bn=i;if(ke[i]<ke[w3])w3=i;}qj=nd*10>=N*9?bn:w3;if(ku<ke[qj])Z;}ke[qj]=ku;U7)qs[Vj]][qj]=Xr(i+1);qj=(qj+1)&15;ql=F ql+1,16);vn();}};A p8 qg;Xh za Q,zf Q;Xh ub Q,xx Q,na;Xh gh,v4;Xe gi,yq;Xg j3(V6&zk E N<4)Z;Xe ev Q,w4 Q;Z6+1<N;++i P a=Vj],b=Vj+1];ev[i]=sv(Ky Vv(Ky U w5 Yp j=0;j<Xs;j++)w5+=qg.qs[a][j]==b;ub[a]=w5;ev[i]+=gi*(Ud+40*X3)*w5/16.;w4[i]=ev[i];}na=0;ub[V.back()]Yp Zo if(ub[j]<gh)xx[na++]=j;S gj=((Ug)*58)/100;X2(w4,w4+gj,w4+(Ug))H thr=w4[gj]U q8=0;U7 E i+1==N||ev[i]<thr||i-q8+1>=16||!Vn(16)){Yd=q8;k<=i;++k){za[Xn]=i-k+1;zf[Xn]=k-q8+1;}q8=i+1;}}}Xh v5 Q,xe=0;Xe yr Q;Xg kv(Yc){A pair<Y,S>xa Q;S n=0;Z7+1<N;++k P a=Xn,b=V[Va H v=sv(Ky Vv(Ky;xa Kz={v-L v,yr[a])-kt*vi[b],a};}xe=L 1,F n,N/10));X2(xa,xa+xe-1,xa+n);Z6<xe;++i)v5[i]=xa[i].V1;}Wk kf(V6&zk,Qy,T qe=0){Zm r0=Vt;Zk b0=Qx(r0 V3,b1=Qx r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)P x=Q2 b1*Qx N)V3,y;{Yh xb=Yo[v5[((b1 U0)*Qx xe)U0]],msk=-(S)((xe!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yh px=V[x];J Zk cs=F qe?qe:24u,Qx jd[px]);Zm r1=Vt U v6=0;if(qe Hr&&(r1 V3<1073741824u P v=qg.qs[px][Vn(Xs)U8 y=X6;}X1!cs||Qx(r1 V3<687194767u)y=Q2 Qx r1*Qx N)V3;Yv{Zk k1=1u+Qx(((Zm)Qx r1*cs)V3 U ys=v2[Qu)px*24+Vn((S)k1)];y=Yo[ys&0xFFFF];v6=ys U0 D Ww Zm r2=Vt U r8=(qe||Qx(r2 V3<2576980378u)?F 6,N):N;S j4=1+Q2 Qx r2*Qx r8)V3 Jw lt=x<y;Yi sd=(r2&1ULL)!=0;if(v6&&((r2>>40)&3ULL))sd=(v6==2)X qe&&((r2>>42)&7ULL)<3ULL P r9=sd?za[V[y]]:zf[px];j4=r9 W8 a1=sd?x+1:L 0,x-j4+1),b1p=sd?y:x+1,c1=sd?F Ug,y+j4-1):y-1;S b2=sd?F x,y+j4):L y+1,x-j4+1);V7=0;Vi=lt?a1:y;V5=lt?b1p:b2;X9=lt?c1:x;xl(Vb;Ye}if(N>=3&&b1<1073741824u P p1=Vn(N),d=1+p7(zk),p2=p1+d;if(p2>=N)O V7=1;Vi=p1;X9=p2;V5=-1;wj(Vb;Ye}Zk rl=Qx(Vt V3 U jz=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jz=4+Vn(5)U d=p7(zk),i=Vn(N)Jw fw=(Vt&1ULL)!=0;V7=0;Vi=fw?i:i-d;V5=fw?i+jz:i;X9=fw?i+jz+d-1:i+jz-1;if(Vi<0||V5<=Vi||X9<V5||X9>=N)O xl(Vb;Ye}Vy hc(V6&zk,Qy,S ka,S uc){Zm r=Vt U x=Vn(N),y X(r&7)<2&&xe)x=Yo[v5[Vn(xe)]]U u=V[x]X(r&24)&&K0)y=Yo[v2[24*u+Vn(1+Vn(F 12,K0)))]Xu];X1(r&J8 Hr P v=X5[Vn(Xs)U8 y=X6 We y=Vn(N)X Ww Y0=F x+1,y),c=L x+1,y)U p=1+Vn(ka),q=1+Vn(ka)X(r&192)==0)p=za[V[y]],q=zf[u]X((r>>12)&15)<(T)uc)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q We b=a+p,d=c+q;if(a<0||b>=c||d>N)Ks=d-1;m.j=c;M bo=Vp P x=Xr(i-1),y=Xr(j-1),v=Xr(i),w=Xr(j)H9(y,w),t=sr(x,w),z=La);};bo(a,c);bo(b,d);V4=(Yj[d]W0[b])*(Yn[c]W6[a])-(Yn[d]W6[b])*(Yj[c]W0[a]);Ye}Vy ud(Ya Ql;Vu<b Vm I v:xu[Xn])if(X6>=b&&X6<d)O Yd=c;k<d Vm I v:kj[Xn])if(X6>=b&&X6<c)O Ye}Vy w6(Ya Ql;Vu<b Jm+d-b>hi[Xn])O Yd=c;k<d Jm+a-c<lo[Xn])Q9 xr=d-c-(b-a)X xr)Yd=b;k<c Jm+xr<lo[Xn]||k+xr>hi[Xn])O Z ud(Vb;}Xg wl(Yb Ql;S ue Q;M p=V.Vh;Hi(p+a,p+b,ue);Hi(p+c,p+d,Kp)W7(p+a+(d-c),p+b,(c-b)*Y1);Hi(ue,Kp,p+d-(b-a));Hi(Kp,Kp+(d-c),p+a);s.ze(a,d-1);}Vy v7(Ya){Z V7==2?w6(Vb:V7==0?vj(Vb:v1(Vb Q0 j5(Yb E V7==2)wl(Vb;X1 V7==0)ux(Vb;Yv wk(Vb;Uq);}Q6 jk(Ya,S w7,Y qf=Un E w7==0)Z-Q7)V4*qw;Xy v=wi(s.G,X3,Q7)m.py*0.001)-qf*Q7)V4*qw-Q7)Qz*2e-6;Z(Wf+V4>qP&&V4>0)?Yl:v;}Xe u0(V6&zk,S w7 Ws fo=Jj ne Yp it=0;it<4000&&ne<600;it++){qu m X!kf(Qg)U3 d=jk(s,m,w7)X d<0&&isfinite(d)){fo+=-d;ne++;}}Z ne?(fo/ne)/0.9:1e-6;}A qc jb;Xe j6=Yl;Xg qp(Yc E Wf>qP)Z;Y f=s.qE(J4 f>j6){j6=f;jb=s;}}Zu qb{J9 qr=1000000;Yi zt=Zp S qy=0,q0 Q={},qO[J7
,zi Q;Ym)X0 w8[528]{},w9[528]{},qo[528]{},nf[32],ng[32];Zx ni(Y0,S e){I g=a>>4;g<=(e-1)>>4;g++)nf[g]=nj(*Uw(w8+16*g)),ng[g]=nj(*Uw(w9+16*g))Wd nk(Yc){Kn P&w=zi[Xn];w=Xx w+(qO[k]?2:-1),4,20);}xv(s);Kn)q0[Va=q0[k]+qO[k];qy=q0[N];}Xh qv(S v,Qw){Z L{0,Wa-k,k-U5})Wd kg(Yc,Qw P v=Xn;w8[k]=Wa-k;w9[k]=k-U5;qo[k]=zi[v];qO[k]=qo[k]*qv(v,k)Wd xv(Yc){Kn)kg(s,k);Yd=N;k<528 Vm w8[k]=w9[k]=-9999;I g=0;g<32;g++)nf[g]=ng[g]=-9999;ni(0,N)W8 zg(J Qy)Ja qy?q0[Uh]-q0[Vi]:0 W8 fp(Y0,S e,S sh)J{S z=0;Vu<e Vm{Yh d=L{0,w8[k]-sh,w9[k]+sh}J4 d>8)Z qr;z+=d*qo[k];}Z z W8 v8 Yw,S e)J{A J VH id=Qp,7,8,9,10,11,12,13,14,15};T wm[2][2]={}C r=K5=r?a-b:e-b,z7=r?b:a,to=r?e:b,g0=z7>>4,g1=(to-1)>>4,i0=(z7+15)>>4,i1=to>>4;I h=g0>>4;h<=g1>>4;h++){VH x=(Uw nf)[h]-sh,y=(Uw ng)[h]+sh;x=x>y?x:y;J VH q=id+X8(h*16)X!nm((x>8)&(q>=i0)&(q<i1)))Z qr;wm[r][h]=hd((x>0)&(q>=g0)&(q<=g1));}Xb!(wm[0][0]|wm[0][1]|wm[1][0]|wm[1][1]))Z 0;VH fo{},bad{}C r=K5=r?a-b:e-b,z7=r?b:a,to=r?e:b;I h=0;h<2;h++)for(T f=wm[r][h];f;f&=f-1,Hz g=h*16+(Vk(f)>>1);J VH k=id+X8(g*16);VH u=(Uw w8)[g]-sh,v=(Uw w9)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=z7)&(k<to)?u:(VH){};bad|=u>8;fo+=u*(Uw qo)[g];}Xb!nm(bad))Z qr;VI t=((VI)fo<<16 U0)+((VI)fo U0)Wr t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}V0<class nn>S xp(Ya,S kw,nn)J{if(zt)Z 0;J Yf=X9,j=m.j,d=c+1;S z;if(V7==2){z=0;Yh t[3][3]={{a,b,d-b},{j,d,a-j},{b,j,d-j-b+a}}Zg M&q:t){Yh x=fp(q[0],q[1],q[2]J4 x==qr)Z x;z+=x;}Z z-kw D V7 P Vc[c],u=qv(x,c),v=qv(y,a)X L Qe>8)Z qr;Z qo[a]*u+qo[c]*v-qO[a]-qO[c]D w9[a]+c-b+1>8||w8[b]+b-a>8)Z qr;z=v8(a,b,d)Wr z==qr?z:z-kw Wd jl(Ya,S q5 E zt)Z;Yh bp=qy;qy+=q5;Yh a=Vi,c=X9;if(V7==1){kg(s,a);kg(s,c)We Vu<=c;++k)kg(s,k);ni(a,c+1)X qy){Yd=bp?a:0;k<=(bp?c:Ug);++k)q0[Va=q0[k]+qO[k]X bp&&q5)Yd=c+2;k<=N Vm q0[k]+=q5;}}};Xe gk;A Xy uf=0.253,gl=1.29,u1=1.16;A Xy he=2.4;Xg mc(Yc,S u P i=Wn,ql=Wt r=1./(W3)H xa[24],zz=0.002+100.0*X3;S*ja=v2.Vh+24*u;I v:q6[u]P j=X6,p=Xr(j-1)H uv=sv(Qe Vv(Qe,hf=sv(p,v)Vv(p,v)U dv=V8(v,i+(i<j)),du=V8(u,j-(i<j));ll rh,ri;if(i<j){ll om=Yj[j]W0[i+1],pm=Yn[j]W6[i+1];rh=qR[v]*pm-x5[v]*om;ri=om*x5[u]-pm*qR[u]We{ll om1=Yj[i+1]W0[j+1],pm1=Yn[i+1]W6[j+1],om2=Yj[i]W0[j],pm2=Yn[i]W6[j];rh=om1*x5[v]-pm1*qR[v];ri=qR[u]*pm2-x5[u]*om2 Ji gm=zz*F 0.5,0.06*dv)+Xx 0.65*Y(rh)H0)H gn=zz*F 0.5,0.06*du)+Xx 0.65*Y(ri)H0)U ys=((gm<=gn?2:1)<<16)|v;Y yt=p<0?0:hf-v3[p]H zl=uv-gk*bl[X4-kt*yt-(1-kt)*vi[v]*je-F gm,gn)-zz*(0.25*abs(i-j)/N)X p>=0)zl-=yq*zz*(ub[p]/16.0)X v==q6[u].front())zl+=.35*zz;Y z=uv*r,reg=z-(vi[v]+v3[u])*r,di=abs(i+1-j),hg=r*bl[X4 H pu=ri*(r*qw),pv=rh*(r*qw)H kx=Xx F pu+.1*du,pv+.1*dv),-1.,3.)H xt=.29*F 8.,.2*F du,dv))-.74*Jk.2*du)-.54*Jk.2*dv)H xy=1.9*z+3.02*reg-1.16*L 0.,reg)-1.18*yt*r-1.37*Jk hg);xy+=xt-.4*F 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q6[u].front());xy-=gl*(p>=0?ub[p]/16.:0.);xy-=u1*(.39*Xx pu,-1.,3.)+.25*Xx pv,-1.,3.)-.24*Xx F pu,pv),-1.,2.)+.71*kx+.51*Xx kx,0.,2.));zl=(1.-uf)*zl*(r*4.9)+uf*xy-he*(i+1==j)U k=ql++;Vd k&&xa[k-1]<zl){xa[k]=xa[k-1];ja[k]=ja[k-1];--k;}xa[k]=zl;ja[k]=ys;}}Xe jt(Yc Ws fo=Hg;I Ve++v)fo+=abs(Y(qR[v])*Yn[N]-Y(x5[v])*Yj[N])*qw;Z Xx 0.003*N/(fo+0.1),0.45,4.0);}Xh ky Q[32],md[25][32];Xg me(S u,T sh P cs=F sh,(T)K0);Z6<32;++i P h=md[cs][i];ky[u][i]=cs?v2[u*24+h]:u;}}Xg mf(T sh){Z6<=N;Us qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Ws gp=0,g=Jj j Yp i=1;i<=k;++i)g+=Un/i;Z6<k;++i){gp+=g/k;g-=Un/(i+1);Vd j<32&&(j+.5)<32*gp)md[k][j++]=i
;}}I u=0;u<N;++u){me(u,sh)C Ve++v)Kb=(Je);}}Xh mg=2,hh=6,mh=3;Vy gq(V6&zk,Qy){Zm r=Vt U u=U4 Zm(Zk(r))*N)V3 X S(r>>Kt(r U0 Xu)*na)U0];X1(r&3)==0&&xe)u=v5[((r U0 Xu)*xe)U0]U id=0,x=Wn,e=ky[u][(r>>35)&31]U v=e Xu;if(U4 r>>47)&7)<mg Hr){id=((r>>56)*Xs)>>8;v=X5[id]X v<0||Xr(x+1)==v){id=qg.p9(u,id,(r>>4)&255);v=X5[id U8}e=v W8 y=X6 X Ww Yi xm=x<y;Yi q9=((e U0)&&((r>>40)&3))?Yi(e U2:Yi(r>>42&1)U j4=1+U4(r>>50 Xu)*hh)>>14)X U4 r>>43)&7)<mh)j4=q9?za[v]:zf[u];{if(q9?(x+S(xm)<Wa-8||x+S(xm)>U5+8):(y-S(xm)<Qd-8||y-S(xm)>Wh+8))O Xb!(e U0)&&mg>S(r>>47&7)Hr P bq=id;j4=1;if(q9){Vd y+j4<N&&qg.qs[V[y+j4-1]][bq]==V[y+j4])++j4 We{Vd x>=j4&&qg.qs[V[x-j4]][bq]==V[x+1-j4])++j4;}}S z=q9?y+j4:x+1-j4;Y0=Vi=xm?F x+1,L 0,z)):y;S b=V5=xm?(q9?y:x+1):F x,L y+1,z))U c=xm?L y,F N,z)):x+1;X9=c-1;S i=a?V[a-Kg,j=V[b-1],k=Hn-1],qS=V[a],qO=V[b],qM=c==N?N:Hn];Zk g=qd[i][qO]+qd[j][qM]+qd[k][qS],h=Vl[i]+Vl[j]+Vl[k];m.py=S(g&Yu-S(h&Yu;Qz=S(g Xl-S(h Xl;V4=(Yj[c]W0[b])*(Wp)-(Yn[c]W6[b])*(Wo);Ye}Xh kh Q[6],xc Q,fp;Xe gs,x7;A X0 jf Q8;Yz S kz(Yc,Y0,S c Ue=V[a-1],v=Hn-1],Vc[c]Wr jf[u][y]+jf[v][x]-jf[u][x]-jf[v][y];}Xg ug(Yc,S u P a=Wn+1,n=0,k[6]X a<N)I z=0;z<K0;z Jv b=Yo[v2[24*u+z]Xu]U d=abs(b-a)X!b||d<2 Wg v=V[b-1],Vc[b]U qS=V8(x,b)+V8(y,a)U qP=V8(u,b-1)+V8(v,a-1)U g=kz(s,Ky-S(gs*28000*Q7(d)/N+.16*F 9,F qS,qP)))J4 n>=6&&g<=k[5]Wg t=F n,5);Vd t&&k[t-1]<g)k[t]=k[t-1],kh[u][t]=kh[u][t-1],--t;k[t]=g;kh[u][t]=y;n=F 6,n+1);}xc[u]=n;}Vy gt(V6&r,Qy,S ka,S uc Ue=Xi(N),x=Wn+1 X!xc[u]||x>=N)Q9 y=Yo[kh[u][Xi(1+Xi(xc[u]))]]X x>y)Uc(x,y)X!x||x+1>=y)O Y0=0,b=0,c=0,d=Wt qm=-1e99;Jo<fp;j++){Zm w=Ux U i=1+U4(w V3*ka)V3 U k=(w&15)<(T)uc?i:1+U4(w>>8 Xu)*ka)U0)U qS=x-(w&16?i:0),qM=y-(w&16?k:0),qP=qS+i,qO=qM+k X!qS||qS<0||qP>=qM||qO>=N Wg f=w&16?kz(s,qS,qM):kz(s,qP,qO);ll zb=(Yj[qO]W0[qP])*(Yn[qM]W6[qS])-(Yn[qO]W6[qP])*(Yj[qM]W0[qS])H q=f-zb*x7;if(q>qm)qm=q,a=qS,b=qP,c=qM,d=qO,V4=zb D!a)Ks=d-1;m.j=c;M jc=Vp P x=K1,y=V[j-1],v=Vj],w=V[j]H9(y,w),t=sr(x,w),z=La);};jc(a,c);jc(b,d);Ye}Xe k2[4096];Xh mi,mj;Vy fan(V6&r,Qy,Xw gu,Y&zm){Zm a=Ux,b=Ux U u=U4 Zm(Zk(a))*N)V3 X S(a>>Kt(a U0 Xu)*na)U0];X1!(a&3)&&xe)u=v5[((a U0 Xu)*xe)U0]U i=Wn+1,e=ky[u][a>>35&31],v=e Xu;if(S(a>>46&7)<mg Hr){v=X5[(a>>56)*Xs>>8 U8 e=v W8 j=X6 X i==j||i-1==j)O Yi q9=e U0&&(a>>40&3)?Yi(e U2:Yi(a>>42&1)X q9?V8(v,i-(i>j))>8:V8(u,j-(i<=j))>8)Q9 x=i==N?N:Vj],y=!j?N:V[j-1];ll q=Yj[j]W0[i],p=Yn[j]W6[i]H qJ=qw*qf*p,qI=qw*qf*q;S j4=S(a>>43&7)<mh?(q9?za[v]:zf[u]):1+U4(a>>50)*mj)>>14)U mn=i<j?(q9?j+1:0):j+1,mx=i<j?(q9?N:i-1):i-1;if(mn>mx)O Qw=q9?F mx,j+j4):L mn,i-j4);Zk l=Kb,h=Vl[u]+Vl[y];Xy zz=X3*Ud;Y th=1/z2,qm=Jj ml=-1;Hk=0;t<mi;t Jv w=k+(q9?t:-t)X w>mx||w<mn)w=q9?mn+t-1:mx-t+1;if(w<mn||w>mx)Y2 S o=w?V[w-Kg,d=w<N?V[w]:N;Zk ge=l+qd[y][d]+qd[o][x],kw=h+Vl[o]U dg=S(ge&Yu-S(kw&Yu,dr=S(ge Xl-S(kw Xl H z8=k2[b&4095]*th;Y z=gu+dg*zz-dr*2e-6-(Yj[w]W0 W1*qJ+(Yn[w]W6 W1*qI+z8;if(z>qm){qm=z;zm=z8;ml=w;m.py=dg;Qz=dr;Y2}b>>=12 D ml<0)O k=ml;Vi=F{i,j,k});X9=L{i,j,k})-1;V5=i+j+k-Vi-X9-1;V4=(Yj[k]W0 W1*p-(Yn[k]W6 W1*q;Ye}Xh uh,v9;Wk hj(Yb,qb&w,Y z8,Km,RNG&r P Yx=Uh;Yi zr=b-a<c-b;if(F b-a,c-b)>4||c-a<3)O Zm wn[8]={}Hj&ja=zr?kd:kl;M jc=Xd v Kc*p=&ja[kk*v]C z=0;z<kk;z++)wn[z]|=p[z];}U l=zr?b:a,h=zr?c:b;Yd=zr?a:b;k<(zr?b:c)Vm jc(Xn)U p Q,t Q,n=0,f=0;Yi mm=v9&&Xi(16)<v9;S j7=-1;I d=0;d<h-l;d Jv k=zr?l+d:h-d-1,x=Xn;Yi mo=wn[x>>6]>>(x&63)&1 X!mo&&mm&&k==j7){mo=true;jc(x)D mo E n>=uh)O t Kz
=x;if(mm&&((zr?za[x]:zf[x])>1))j7=k+(zr?1:-1)We p[a+f++]=x D!n||!f)O if(zr){Hi(V.Zy+a,V.Zy+b,p+a+f);Hi(t,t+n,p+c-n)We{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hi(V.Zy+b,V.Zy+c,p+a+n)W8 dg=0,de=0,xp=-Jy,u=Xr(a-1),v=u;ll po=Yj[a],dc Yp i=a;i<=c;i Jv x=i==c?Xr(c):p[i],y=Xr(i);Zk j=sr(u,x),k=sr(v,y);dg+=S(j&Xp-S(k&Xp;de+=S(j U2-S(k U2;u=x;v=y;if(i==c)Y2 S d=V8(x,i)X d>8)O xp+=d*w.zi[x];dc+=(po-Yj[Yo[x]])*x5[x];po+=qR[x]D Wf+dc>qP||dg*Ub-de*2e-6-qf*dc*qw+z8<=qa*xp)O Hi(p+a,p+c,V.Zy+a);s.ze(a,c-1);Wf+=dc;s.Gi+=dg;s.Ei+=de;s.ks();w.jl(s,m,xp);Ye}Xe yu[65536],br,vo;Xh gv,bt;Wk mp(V6&r,Qy,Xw qa,Y&zm P a=(xe&&Xi(4)==0)?(Yo[Qr]+1)%N:Xi(N)U jz=F N-a,Xi(16)<bt?za[V[a]]:1+Xi(gv))U b=a+jz,Vc[b-1],fe=0,ff=N-jz;I i=a;i<b;i++Ue=Vj];fe=L fe,Qd-i+a);ff=F ff,Wh-i+a)C v:kj[u])if(X6<a)fe=L fe,X6+1)C U6)if(X6>=b)ff=F ff,X6-jz)D fe>ff)Q9 l=Xr(a-1),h=Xr(b)Hj zl=Vp){Zk z=uw(K2 Wr S(z&Yu*X3*Ud-S(z Xl*2.e-6;}H je=qf*qw*(Wp),bu=qf*qw*(Wo)H c0=zl(l,x)+zl(y,h)-zl(l,h)-je*Yj[a]+bu*Yn[a];T hl=Ux Xu;Y qN=br/z2,ss=Jj q3=-1;Y qm=c0+qN*vo*yu[Ux Xu]-F 2.e-3,qa*8);Yd=fe;k<=ff+jz;k++E(k>=a&&k<=b)||(k<a?k:k-jz)<fe||(k<a?k:k-jz)>ff Wg i=Xr(k-1),j=Xr(k)H z=zl(i,x)+zl(y,j)-zl(K2-je*Yj[k]+bu*Yn[k]H nx=yu[(hl+k)Xu]*qN;if(z+nx>qm)qm=z+nx,q3=k,ss=nx D q3<0)O Vi=F a,q3);X9=L b,q3)-1;V5=q3<a?a:b;xl(Vb;zm=L 0.,ss);Ye}Xh no,u2 Q[12],nr Q;Xg zp(){Wu P n=Wt p6[12]J5{if(qo[X4<-1e6 U3 x=qo[X4-je*v3[u]U t=F 11,n)X n==12&&x<=p6[11])B Vd t&&x>p6[t-1])p6[t]=p6[t-1],u2[v][t]=u2[v][t-1],t--;p6[t]=x;u2[v][t]=u;n=F 12,n+1);}nr[v]=n;}}Xh k3;Xe jm,zj,k4;Xe yv,mr,ms,z9;A array<ll,3>mt[24];Xh q7;Xh np,k5;Xe yw;A Vf fs Q8;Xh bv,mv;V0<class qN,class qC>AL Yz Zx swing(qN*qS,S x,S y,S W4,S V1){qN t[528];Yh n=x+y,W=32/sizeof(qN)Hj zm=[](qN*to,J qN*z7,S n,qN jc)AL{S i=0;qC v Zg;i+W<=n;i+=W){Zz&v,z7+i,J8;v+=jc;Zz to+i,&v,32)D i<n E n>=W){Zz&v,z7+n-W,J8;v+=jc;Zz to+n-W,&v,32)We for(;i<n;Us to[i]=z7[i]+jc;}};zm(t,qS,n,0);zm(qS,t+x,y,W4);zm(qS+y,t,x,V1)Q0 ui(Hx Qy,S q5 E w.zt){j5(Vb;Z;}Yh a=Vi,x=V5-a,y=Uh-V5,n=x+y,e=a+n,q=F x,y)U*p=V.Vh X q<=4){A Wl id=Qp,7};A J VS is=Qp,7}Jw up=x<=y;Yh l=n-q,z7=up?q:-q,W4=up?0:q,c6=a+(up?l:0),hn=up?a:V5;Yh dO=up?S(Yj[a]W0[V5]):S(Yj[e]W0[V5]),dP=up?S(Yn[a]W6[V5]):S(Yn[e]W6[V5])U wo[4];Z7<q Vm wo[k]=p[hn+k]U*J TO=(S*)Yj+1,*J TP=(S*)Yn+1;M xr=Xd o)AL{Yh k=a+W4+o;Wl in=id<l-o;J VS is2=is<X8(l-o)Hj nq=Xd*qS,S jc)AL{VI v,w;Zz&v,qS+k+z7,J8;Zz&w,qS+k,J8;v=in?v+jc:w;Zz qS+k,&v,J8;}Hj nu=[&](X0*qS,S jc)AL{VS v,w;Zz&v,qS+k+z7,16);Zz&w,qS+k,16);v=is2?v+X8(jc):w;Zz qS+k,&v,16)Wr v;};nq(p,0);nq(TO,dO);nq(TP,dP);nu(w.w8,z7);nu(w.w9,-z7);nu(w.qo,0);}X up)I o=0;o<l;o+=8)xr(o);Yv I o=(l-1)&~7;o>=0;o-=8)xr(o)U uo=TO[c6-1],up2=TP[c6-1];Z7<q Vm{Yh v=wo[k],z=c6+k;J M&f=yl[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.w8[z]=f.e-z;w.w9[z]=z-f.l;w.qo[z]=w.zi[v];}Vu<e Vm Yo[Up]=k We{S*z=p+a,t Q X x<y){Zz t,z,Y1*x)W7(z,z+x,Y1*y);Zz z+y,t,Y1*x)We{Zz t,z+x,Y1*y)W7(z+y,z,Y1*x);Zz z,t,Y1*y);}ll o=Yj[a],r=Yn[a];Vu<e;k Jv v=Up;M&z=yl[v];X6=k;Yj[Va=o+=z.o;Yn[Va=r+=z.p;w.w8[k]=z.e-k;w.w9[k]=k-z.l;w.qo[k]=w.zi[v];}}w.ni(a,e)U bp=Ho;Ho+=q5;if(bp||Ho P q8=bp?Jl[a]:0;Vu<e;k+=8){VS u,v,c;Zz&u,w.w8+k,16);Zz&v,w.w9+k,16);Zz&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yt(u,VI);Zz w.qO+k,&d,J8;}Vu<e Vm Jl[Va=q8+=w.qO[k]X Ho E!bp)fill(Jl+1,Jl+a+1,0)X!bp)fill(Jl+e+1,Jl+N+1,q8);X1 q5)Yd=e+1;k<=N Vm Jl[k]+=q5;}Xb Vi)s.uv(Vi-1
);s.uv(Vi+y-1);s.uv(X9);Uq);}Zu vp{S u3 Q[16],qj=0;Yi xx=Zp Zx xz(){W5 Yy(u3[u],16,-1)J5 Hk=0;t<Xs;t Jv v=X5[t]X v>=0)u3[v][t]=u;}}Zu nv{S i,j,k;}U gw(Yc,S g,nv*ho,S rj E!xx||Xs<4)Z 0;Yh u=V[g-1],v=V[g]U m=0,l=0,r=0,kw[4],vh[4],t=qj;M nw=Vp,Qw E i<j?(k<i||k>j):(k>j&&k<i))ho[m++]={i,j,k};}X++qj>=Xs)qj=0;M jc=Vp,S t P a=K1,b=V[j]U h=i-1,k=j+1;h=L 0,i-zf[a]),k=F N,j+za[b]);nw(i,j,k);nw(i,j,h);};constexpr S wp=2;I z=0;z<Xs;z++){t=(t+1==Xs?0:t+1);Y0=u3[v][t],b=X5[t]X a==u||b==v Wg i=a==-1?-1:Yo[a]+1,j=b==-1?-1:Yo[b]X i==-1&&j==-1)B Yi p=l<wp&&a!=-1&&i!=g+1,q=r<wp&&b!=-1&&j+1!=g;I x=0;x<l;x++)if(kw[x]==a)p=Zp I x=0;x<r;x++)if(vh[x]==b)q=Zp if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nw(g,j,i)X p){kw[l++]=a;jc(i,g,t)D q){vh[r++]=b;jc(g,j,t)D l>=wp&&r>=wp)Y2}Z m;}}zv;Zu Tide{S at=2048;Vf gx[32768]U xz(ll c,ll g,ll e)J{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Yi mw(Ya,Y wq)Ja Vf(at-gx[xz(Wf+V4,s.Gi+m.py,s.Ei+Qz)])<=32 Wd x0(Yc){gx[xz(Wf,s.Gi,s.Ei)]=++at;}}vk;Xh vq[24][3],bw[24][3];Zu hp{Y zh=0,u4=0,kb,j8,ju,z5=0,rr[Hl,bb[Hl;R rf[Hl,bf[Hl;Zx xv(){zh=0 Wd jl(Yc,Y q1){kb=Ub;j8=W3 H x4 Q;Xz(v3,N,rr);Xz(vi,N,bb);rr[N]=bb[N]=-1e9;Z7<Ug;k++Ue=Xn,v=V[Va;T e=Vl[u];x4[k]=v3[u]+vi[v]-(e&Yu*kb+(e Vg W8 x=Ug-L 1,N/J8;X2(x4,x4+x,x4+Ug)H h=x4[x]+.035*j8 X!z5)z5=h;Yv z5+=.22*(h-z5);u4=L.03*j8,z5);zh=.855;zh*=Xx.958-q1,0.,.16)*6.25;ju=.70*j8;I u=0;u<=N;u++)rf[u]=R(rr[u]-u4),bf[u]=R(bb[u]);}Z1 R c7(S u,S v,Zk e)J{Y z=rr[u]+bb[v]-(e&Yu*kb+(e Vg;Z R(zh*Xx z-u4,0.,ju));}Z1 Y yx(S x,S y,S z,S qS,S qP,S qM,Zk e,Zk f,Zk g,Zk h,Zk i,Zk j)Ja c7(x,qP,e)+c7(y,qM,f)+c7(z,qS,g)-c7(x,qS,h)-c7(y,qP,i)-c7(z,qM,j);}Z1 Y jc(Ya)J{if(!zh||V7)Z 0.;Yf=X9;S x=a?V[a-Kg,y=V[b-1],z=Hn],qS=V[a],qP=V[b],qM=c+1<N?Hn+Kg;Z yx(x,y,z,qS,qP,qM,qd[x][qP],qd[y][qM],qd[z][qS],Vl[x],Vl[y],Vl[z]);}}z3;Xg uj(Z4){Xy es=29000/(X3*100+Hh);yp=1/es;Y7 sf=Ub*es,rf=2e-6*es,st=z3.zh,li=z3.ju*es;Y9){Y7 a=st?z3.rf[i]*es:0;R b Xj U1 b[j]=st?a+z3.bf[j]*R(es):0;J Zk*q=qd[i]U*o=fn[i];Y7 rs=v3[i]*es;Ka{R v=S(q[j]&Yu*sf-S(q[j]Xl*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;R k=F 32000.f,L 0.f,rs+R(vi[j])*R(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xu)|S(k)<<16;}o[N]=0;}Yy(fn[N],512,0);s.Wb;}Zu bx{Zu Way{T X8 a,b;Hm hq{Way fg[2];};hq gy Q8;Zu yy{X8 i,j,x,y;};yy x0(Ya,S g P l=Vi,c=V5,h=Uh;S zg=g==l?h:g==c?l:c,gz=g==l?c:g==c?h:l;Y0=V[g-1],b=V[g],x=Xr(zg-1),y=Xr(gz)Wr{(X8)a,(X8)b,(X8)x,(X8)y}Wd yz(yy u E xd)Uc(u.i,u.j),Uc(u.x,u.y)Hj&h=gy[u.i][u.j]U n=2;Qw=0;Vd k<n-1&&(h.fg[k].a!=u.x+2||h.fg[k].b!=u.y+2))k++Zg;k;k--)h.fg[k]=h.fg[k-1];h.fg[0]={(T X8)(u.x+2),(T X8)(u.y+2)}W8 ft(Yc,S g,vp::nv*rj,S tc P a=V[g-1],b=V[g]Hj&h=xd?gy[b][a]:gy[a][b]U n=2;I v=0;v<n;v++Kc q=h.fg[v]X!q.a)Y2 S x=q.a-2,y=q.b-2;if(xd)Uc(x,y)U i=x<0?0:Yo[x]+1,j=y<0?N:Yo[y]X i==g||j==g)B M jc=Xd p,S q,Qw E p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;if(k==q||k==p)Z;rj[tc++]={p,q,k};}X j<N)jc(g,j,i);X1 i>0)jc(i,g,j);}Z tc;}}jg;J9 MSZ=65536;Zu Memo{Zu Cell{Vf xa,hr;R jv;}g3[MSZ];T ht(Ya){T x=V[Vi]*509+V[V5],y=V[X9]*509+V[V5-1];T z=(Xr(Vi-1)+1)*509+Xr(Uh)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}g4;Y6 R my=1e-5f;Xh jo;Wk ki;J9 g5=5;Wk zw(Hx Qy,Y jv,Km,S q2 E q2==q7)ki=false,jo=8;T xz=g4.ht(Vb;M&fu=g4.g3[xz/(65536/MSZ)U0];J Vf g6=xz;R ny=jv;if(fu.xa==g6&&Vf(vk.at-fu.hr)<1024&&jv<=fu
.jv+.024*z9)Q9 kw=Jy;mt[q2]={Wf,s.Gi,s.Ei}U v=Hu,m,kw,0)X v==w.qr)O ui(s,w,m,v);jv-=v*qa;S n0[3]={Vi,Vi+Uh-V5,Uh}U g=-1;Y g7=1e5;M y4=Xd k E k<=0||k>=N)Z;S x=V[k-1],y=Xn;Zk e=Vl[x]H z=(e&Yu*Ub-Hh*((e Xl*Ud)-v3[x]-vi[y]X z<g7)g=k,g7=z;}C t=0;t<3;t Jv k=n0[t];y4(k);vq[q2][t]=Xr(k-1);bw[q2][t]=Xr(k);}Yd=q2+1;k<=q7 Vm Jo<3;j Jv x=vq[k][j]X x>=0&&Xr(Yo[x]+1)==bw[k][j])y4(Yo[x]+1)D g>0 Ue=V[g-1],v=V[g]U ju=F K0,mv)U n=F no,nr[v])H qm=q2?-zj:0.,mz=Wt g8=q2?-zj-mr*z9:0.;Y fv=q2?ms*z9:0.;qu pd,pe;S g9=N,ea=N Jw n5=q2&&!ki;Y k6=0.;S m0=ju+n;S m1=m0?bv:0;__builtin_prefetch(xd?&jg.gy[v][u]:&jg.gy[X4);vp::nv x6[64]U tc=zv.gw(s,g,x6,g5);tc=jg.ft(s,g,x6,tc);Ym)Xh ci[136],cj[136],ck[136]U ns=0;Yh*qJ=V.Vh,*qI=Yo.Vh;J r3*TO=Yj,*TP=Yn;Hk=tc;t--;Kc&o=x6[t]X o.i==o.j||o.i==o.j+1)B ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k D m1 P pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]C z0=0;z0<m0;z0 Jv z=ju==n?(z0>>1)+((z0&1)?ju:0):z0,i=g,j=g;if(z<ju)j=qI[v2[u*24+z]Xu];Yv i=qI[u2[v][z-ju]]+1 Jw in=i>j;Yh a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U4 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Hk=0,z=0,j4=1;t<m1;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=L l0[z],k0[z]-j4);ck[ns+1]=F h1[z],k1[z]+j4);ns+=use[z]X++z==m0)z=0,++j4;}}Lb]=ck[t]=1,cj[t]=2;Y7 sf=yp,cf=qf*qw,pf=qa,rm=jv;Yh*lk=s.lw,*jn=fn[0];Y7 cw=q2?yv*sf:0,cc=fv;M n6=[](VI x)AL{Z Yt(x,VF);}Hj m2=[Ku,q-(q>0?(VI){}+1:(VI){}))Wr q==0?(VI){}+N:x;}Hj u5=[Ku,q+(q==N))Wr q==N?(VI){}+N:x;};Ym)J6 y5[136],eb[136];A T Wq z6[17];Y7 g7=R(g8)-my;{S u6 Yp H3+t),fx=qG<qK?qG:qK,c8=qG+qK-fx,qF=fx<K?fx:K,qO=c8>K?c8:K,qM=qG+qK+K-qF-qO;VI ok=(K!=fx)&(K!=c8)&~((qF==Vi)&(qO==Uh)&(qM==n0[1])J4!w.zt)ok&=(fy(w.w9,qF)+qO-qM<=8)&(fy(w.w8,qM)+qM-qF<=8)Zg T f=y6(ok);f;Hz q=t+Vk(f);Yh x=ci[q],y=cj[q],z=ck[q];ci[u6]=x;cj[u6]=y;ck[u6++]=z;}}ns=u6;Lb]=ck[t]=1,cj[t]=2;}I H3+t),fx=qG<qK?qG:qK,c8=qG+qK-fx,qF=fx<K?fx:K,qO=c8>K?c8:K,ok=K!=fx;Wl x1=m2(qG),y1=u5(qG),x2=m2(qK),y2=u5(qK),x3=m2(K),y3=u5(K);Wl f1=qx(jn,(x1<<9)+y2),f2=qx(jn,(x2<<9)+y3),f3=qx(jn,(x3<<9)+y1);Wl f=(f1<<16 U0)+(f2<<16 U0)+(f3<<16 U0)-qx(lk,x1)-qx(lk,x2)-qx(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=n6(o U0)*cw;*Yk(eb+t)=cr<cc?cr:(VF){}+cc;Wl po=qx(TO,qG),pp=qx(TP,qG);VF hu=rm+n6(f)*sf-(n6(qx(TO,K)-po)*n6(qx(TP,qK)-pp)-n6(qx(TP,K)-pp)*n6(qx(TO,qK)-po))*cf;if(Ho)hu+=pf*n6(qx(Jl,qO)-qx(Jl,qF));*Yk(y5+t)=hu;z6[t>>3]=y6(ok&(hu>g7));}Zu hv{R xa;S q,p;}u7[136]U nl=0;M m3=Xd q,qu&h)H4[q],k=ck[q],a=F K2,b=L K2;h.a=F a,k);h.c=L b,k);h.b=a+b+k-h.a-h.c;h.c--;}Hj bz=Xd q,qu&h,Zk*e,Y&k7)H4[q],k=ck[q],xi=i?qJ[i-Kg,yi=i<N?qJ[i]:N,xj=j?qJ[j-Kg,yj=qJ[j],xk=k?qJ[k-Kg,yk=k<N?qJ[k]:N;J ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zk qS=e[0]+e[1]+e[2],qA=Vl[xi]+Vl[xj]+Vl[xk];h.py=S(qS&Yu-S(qA&Yu;h.pz=S(qS Xl-S(qA Xl;k7=z3.zh?z3.yx(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vl[xi],Vl[xj],Vl[xk]):0.;}Hj pg=[&](J qu&h){array<ll,3>xa{Wf+h.dC,s.Gi+h.py,s.Ei+h.pz}C x=q2;x<=q7;x++)if(mt[x]==xa)Ye O}C Qs for(T f=z6[t>>3];f;Hz q=t+Vk(f);qu h;m3(q,h);Yh p=w.zt?0:w.v8(h.a,h.b,h.c+1)X p==w.qr)B Y7 v=y5[q]-pf*p;if(v<=g7)B Yh d=p-w.zg(h)X v>-my){Zk e[3]H k7;bz(q,h,e,k7)H wq=Lc-qa*d;if(wq>0 E pg(h)||vk.mw(s,h,wq)||!qk(s,h))B M b3=jg.x0(s,h,g)X q2&&jo){--jo;if(zw(s,w,h,d*qa,Wx(b3);Ye}}jg.yz(b3);ui(s,w,h,d);Ye}Xb q2)u7[nl++]={v+eb[q],q,0};}I xm=n5?2:1;nl;P x Yp i=1;i<nl;Us if(u7[i].xa>u7[
x].xa)x=i;J hv l=u7[x];u7[x]=u7[--nl]X l.xa<=R(-zj))Y2 qu h;m3(l.q,h)U u=qJ[h.a],y=qJ[h.c]X!l.p&&Vf(np-fs[u][y])<k5){u7[nl++]={l.xa-R(yw*z9),l.q,1};B Xb!qk(s,h))B Zk e[3]H k7;bz(l.q,h,e,k7)X pg(h)||(pd.b&&h.a==pd.a&&h.b==pd.b&&h.c==pd.c)U3 fz=Lc;if(fz<-1e9)B if(!pd.b)pd=h,mz=fz,g9=u,ea=y;Yv pe=h,k6=fz X!--xm)Y2 Xb pd.b){bx::yy fg=jg.x0(s,pd,g)X zw(s,w,pd,mz,Wx(fg);Ye}fs[g9][ea]=np;if(pe.b&&!ki){ki=true;bx::yy fg=jg.x0(s,pe,g)X zw(s,w,pe,k6,Wx(fg);Ye}}}}qu n7;n7.a=Vi;n7.c=X9;n7.b=n0[1];n7.dC=-V4;n7.py=-m.py;n7.pz=-Qz;ui(s,w,n7,-v);fu={g6,Vf(vk.at),ny};O}Zu m4{S pg=0,n Q,zo Q;Zx jl(Yc){++pg Xk Ue=Xn,v=Xr(k+1)X n[u]&&zo[u]==v)n[u]++;Yv n[u]=1,zo[u]=v;}}Y zh Ys Ja n[a]&&zo[a]==b?Jk Y(n[a])/L pg,1)):0.;}}xn;Zu y7{using b4=Zm;J9 qQ=3841,qL=8192,K=12288,qK=4096;Zu Arc{X8 v,j7;Hm b5{S hw,qs;Y y5;Hm hx{b4 xa;S m5;ll u8;b4 rn;Hm Map{hx vr[qQ+1]U ql=Jj ja[qL]={};X0 W4[4][qK],qs[4][qQ+1];Zx xv(){ql=0;Ur(ja,V9(ja));Ur(W4,V9 W4)W8 qj(b4 x){T g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vd ja[g]&&vr[ja[g]].xa!=x)g=(g+1)&(qL-1)Wr g W8 jc(b4 x,b4 rn=0 P&i=ja[qj(x)]X!i){i=++ql;vr[i]={x,-1,0,rn}C b=0;b<4;b++Kc&w=W4[b][(rn>>(b*12))&(qK-1)];qs[b][i]=w;w=i;}}Z i;}}m6[2];b5 ec[2][K];Arc m7 Q[K];X0 p[qQ]Q;b4 xa Xj,ww[qQ],g6 Q,m8[qQ]U n=Jj size=3840;Y q8=0.283,qs=q8;y7(){RNG r(93979)C z=0;z<512;z++){xa[z]=(Ux&~511ull)|z;if(z<505)g6[z]=Ux&~(b4(qK-1)<<((z&3)*12));}}Zx nb(Yc,Y q1 E q1<qs||n>=size||n>=qQ-1)Z;Xz(V.Vh,N,p Kz);qs+=(.985-q8)/size Wd uk(Z4,Y k8,S u9=0,Y qf=1.){Xz(V.Vh,N,p[n])U r=n+1-u9;Yy(ww,r,0);Yy(m8,r,0);Map*x=m6,*y=m6+1;b5*u=ec[0],*v=ec[1];x->xv();x->vr[x->jc(0)].m5=0;u[0]={N,-1,0}H kb=X3*Ud;Y qm=1e-12;S end=-1,hy=-1;Y zm=0;M w=[&]Ys{Zk h=qd[a][b]Wr(h&Yu*kb-(h Vg;}U by[qQ]Xk E!(k&3)&&Xf>k8)Y2 y->xv()Ko<r;j Jv v=p[j+u9][k];ww[j]^=xa[v];m8[j]^=g6[v];by[j]=y->jc(ww[j],m8[j])W8 q=Jj bq=Xn,yq=k?V[k-Kg;zm+=w(yq,bq)W0[k]*x5[bq]*qw*qf;I h=1;h<=x->ql;h++){hx&z7=x->vr[h]X z7.m5<0)B I b=0;b<4;b++)Hk=y->W4[b][(z7.rn>>(12*b))&(qK-1)];t;t=y->qs[b][t]){b4 q5=z7.xa^y->vr[t].xa;S z=q5&511 X(z&3)!=b||z>=N||q5!=xa[z]||lo[z]>k||hi[z]<k U3 fz=-1e30;S arg Yp i=z7.m5;i>=0;i=u[i].qs Ws f=u[i].y5+w(u[i].hw,z)X f>fz)fz=f,arg=i;}fz-=z7.u8*x5[z]*qw*qf;hx&to=y->vr[t];to.u8=z7.u8+qR[z]X q>=K)B m7[k][q]={(X8)z,(X8)arg};v[q]={z,to.m5,fz};to.m5=q;if(t==by[r-1]P zo=k+1<N?V[Va:N;Y f=fz-zm+w(z,zo)-w(bq,zo)X f>qm)qm=f,end=k,hy=q;}++q;}Xb!q)Y2 Uc(Qe;Uc(x,y)D end<0)Z;M ph=V;Yd=end;k>=0;k--Kc a=m7[k][hy];hy=a.j7;ph[k]=a.v D zx(ph)&&d3(ph)>s.qE()+1e-12 E jq(ph)<=qP)s.xv(ph),Uy X1 qf<2.5&&Xf<k8)uk(s,k8,u9,qf==1.?1.5:2.5);}}};A y7 fh;Zu Flow{Zm y8 Q[8]={};X0 j7 Q={},kx Q={}U y9=Wt ui=1.,hz=1.,ul=1.,um=-1.;Zx pk(Yc,Y qt P h0=0,jc=0,ed=0 Xk Ue=Xn,v=k==Ug?N:V[Va;Zm&ja=y8[u][v/64],h=Jh(v&63);h0+=v!=j7[u];jc+=!(ja&h);ja|=h;ed+=F 12,abs(kx[u]-k));kx[u]=k;j7[u]=v D++y9==1)Z;Y z=h0+.03*N;ui+=.2*Q7(h0)/N-ui);hz+=.2*(jc/z-hz)H m9=Xx ed/(9.*z)-(1.23-.46*qt),-.55,.55);ul=exp(0.5625*m9)H n9=hz;if(um<0&&qt<jm&&qt>=.18&&n9<0.07){um=qt;jm=qt;}}}vl;Zu ta{S cb=12,ee=5;S ef=2048,uc=5;Y wr=.35,q8=.28;Zu tb{ll zb;Y xa;S w1,wq,eg,q5;Hm h2{tb a[16]U n,cd;Zx c6(tb q P j=n++;Vd j&&a[j-1].xa<q.xa)a[j]=a[j-1],--j;a[j]=q;}Hm f0{qu m;S h3=0,q5=Wt zl=0,xa=0;};Xe ce(Y amp,T ua,S u,Kl amp*yu[((ua^T(u*509+v))*0x9e3779b9u)U0];}Yi cg(Yc,J qb&w,S h,Km,Y z8,Y f4,T ua,f0&ph){h2 xm[41],zr[41]U wa[2]={};Xy kb=X3*Ud Jw b6=jp+s.G>=1.;Yh f=V[h-1],t=V[h];T z5
=qd[f][t]C q9=0;q9<2;q9 Jv n=q9?N-h:h;M ch=q9?zr:xm;I vs=0;vs<=F n-1,cb);vs Jv i=q9?h+vs:h-vs;S u=q9?Vj]:K1 X V8(u,h-1+q9)>8)B M&q=ch[wa[q9]];q.n=0;q.cd=u X!vs)q.c6({0,0,h,0,0,0});Yv I jz=1;jz<=F n-vs,ee);jz Jv c=q9?i+jz:i-jz;qu m;Vi=q9?h:c;V5=i;X9=(q9?c:h)-1 X!qk(Vb)Y2 S q5=Hu,m,Jy,0)X q5==w.qr Wg p=c?Hn-Kg,d=c<N?Hn]:N;T kw=qd[p][d]+qd[K1][Vj]];T xy=q9?qd[p][t]+qd[K1][d]:qd[p][Vj]]+qd[f][d]U g=S(xy&Yu-S(kw&Yu,r=S(xy Xl-S(kw Xl;ll b7=(Yj[Uh]W0 W1*(Yn[i]W6[Vi])-(Yn[Uh]W6 W1*(Yj[i]W0[Vi]);q.c6({b7,g*kb-r*.000002-b7*qf*qw-q5*qa,c,g,r,q5})D q.n)++wa[q9];}}I a=0;a<wa[0];a++)I b=0;b<wa[1];b++Kc&x=xm[a]Hj&y=zr[b]U u=x.cd,v=y.cd;if(u==f&&v==t)B T e=Kb U g=S(e&Yu-S(z5&Yu,r=S(e Xl-S(z5 Xl H td=g*kb-r*.000002+z8;Y te=ce(f4,ua,Qe H k9=Qt;Z6<x.n;Us{M&l=x.a[i]X b6&&l.xa+y.a[0].xa<k9)Y2 Jo<y.n;j++Kc&z=y.a[j]X b6&&l.xa+z.xa<k9)Y2 qu m;Vi=l.w1;X9=z.w1-1;V5=Wn+1;m.j=X6;m.py=g+l.wq+z.wq;Qz=r+l.eg+z.eg;V4=l.zb+z.zb;S q5=l.q5+z.q5;Y d=Wi-qa*q5;if(d+z8<=0 U3 qy=d+z8+te;if(qy>ph.xa)ph={m,h,q5,d,qy},k9=Qt;}}}Z ph.h3!=0;}Xg b8(Hx f0&ph Kc&m=ph.m;S h=ph.h3;M b=V.Zy X V5<h)rotate(b+Vi,b+V5,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uh);K3;Uq);w.jl(s,m,ph.q5);}Yi eh(Ul P h=1+Xi(Ug)X xe&&Xi(8)<uc)h=F Ug,Yo[Qr]+1);f0 a;T ua=Ux X!cg(s,w,h,Uo,k2[ua&4095]/z2,wr/z2,ua,a))O b8(s,w,a)X!Ho)Uy Ye}};Xg jh(Yc){I a=0;a<N;++a){yr[a]=-1e9;I c:q6[a])yr[a]=L yr[a],sv(a,c)Vv(a,c)-kt*vi[c]);}}Xg cl(Z4,qb&w,T qe){xd=!xd;Uc(qR,x5);Uc(kj,xu);Uc(kl,kd);reverse(p3.Zy,p3.W9);Y9 P l=lo[i];lo[i]=Ug-hi[i];hi[i]=Ug-l;yl[i]={S(qR W1,Qq};Uc(v3[i],vi W1;xc[i]Yp j=0;j<i;j++){Uc(SR[i*N+j],SR[j*N+i]);Uc(jf[Vo,jf[j]W1;Uc(bl[Vo,bl[j]W1;Uc(qo[Vo,qo[j]W1;Uc(fs[Vo,fs[j]W1;}}Hk=0;t<Xs;t Jv a Q;Yy(a,N,-1)J5{S v=X5[t]X v>=0)a[v]=u;}W5 X5[t]=a[u];}qg.vn()Hj ei=[&](qc&x){reverse(x.p.Zy,x.p.W9);x.Wb;};Uc(za,zf)X xn.pg){m4 w4{};w4.pg=xn.pg;Yy(w4.zo,N,-1 Vr a Jv b=xn.zo[a]X b>=0)w4.zo[b]=a,w4.n[b]=xn.n[a];}xn=w4 D vl.y9 P kw Q;Yy(kw,N,N Vr a++){kw[vl.j7[a]]=a;vl.kx[a]=Ug-vl.kx[a];}Xz(kw,N,vl.j7 Vr a++){vl.y8[a][N/64]&=~(Jh(N%64))C b=0;b<a;b++Kc&x=vl.y8[a][b/64]Hj&y=vl.y8[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jh(b%64),y^=Jh(a%64);}}}ei(s);ei(jb);w.xv(s)Xk)Jl[Va=Jl[k]+w.qO[k];Z6<fh.n;Us reverse(fh.p[i],fh.p[i]+N)U b9 Q,db Q;W5{Y0=Qd,b=Wh C v:kj[u])a=L a,X6+1)C U6)b=F b,X6-1);b9[u]=a;db[u]=b;}Xy yx=.47,dis=.65,zb=.72;W5 Wu)if(qo[X4>-100. P i=Wn,j=X6;M wb=[&](Y0,Qw,S d P q3=k-(d<k)H v8=Y((Yj[k]W0[d])*x5[a]-(Yn[k]W6[d])*qR[a])*qw;S j4=L 0,L b9[a]-q3,q3-db[a]))Wr zb*Xx v8,-.4*z9,2.*z9)+dis*z9*Jk.24*j4);}H hg=F wb(u,j,i),wb(v,i+1,j));qo[X4=sv(Qe*X3-Hh*rv(Qe-.075*bl[X4-yx*(hg+z9*.55*abs(i-j)/N);}js(Ld);s.Wb;jb.Wb;jh(s);kv(s);}J9 vt=32,wc=5;Y6 Y wt=.29,tf=1.3;Wk h4(Ul Ue=Xi(N)X xe&&Xi(3)==0)u=Qr U Hc(Xi(3)==0&&nr[u]){v=u;u=U9,5))]W8 b=Wn+1,c=X6 X b+2>c)Q9 l=F b,1+Xi(wc)),q=F N-c,1+Xi(wc)J4 Xi(2))l=zf[u]X Xi(2))q=za[v];Y0=b-l,d=c+q;if(a<0||d>N)Q9 fe=L{b+1,Qd-4,Wa-5}),ff=F{c-1,Wh+6,U5+5}J4 ff<fe)O ll qF=Wo,qD=Yj[d]W0[c],qJ=Wp,qI=Yn[d]W6[c]U Vc[d-1],i=a?V[a-Kg,j=d==N?N:V[d],f=V[b],t=Hn-1];T jc=qd[i][f]+qd[t][j]+Kb;T sub=Vl[i]+Vl[u]+Vl[t]+Vl[y]H ue=tf/z2;Y qm=0;ta::f0 ph;I h=fe;h<=ff;h Jv k=V[h-1],z=V[h];T qS=jc+qd[k][x]+qd[y][z],B0=sub+Vl[k];qu m;Vi=a;V5=b;m.j=c;X9=d-1;m.py=S(qS&Yu-S(B0&Yu;Qz=S(qS Xl-S(B0 Xl;V4=(Yj[h]W0[b])*qJ-(Yn[h]W6[b])*qF+(Yn[c]W6[h])*qD-(Yj[c]W0[h])*qI;Y k6=k2[Ux&4095]*ue;Y ro=m.py*X3*Ud-Qz*2.e-6-V4*qf*qw+k6;if(ro+qa
*Jy<=qm)B qu p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;S xm=Hu,p,w.zg(p),0)X xm==w.qr Wg zr=Hu,p2,w.zg(p2),0)X zr==w.qr U3 q5=Wi+k6-qa*(xm+zr)X q5<=qm||!qk(s,p)||!qk(s,p2))B qm=q5;ph={m,h,xm+zr,q5,q5}D!ph.h3)O ta::b8(s,w,ph)X!Ho)Uy Ye}Zu Drift{X8 h5[32]Q;S at=Wt tj=-1;Y pk(Yc,S n,Y f5,S jr,Y va,Y je P vu=0,xz=at++%n;Y9 Ue=Vj],v=Xr(i+1);vu+=h5[xz][u]!=v;h5[xz][u]=v D at<=n)Z 1.;Y vv=(vu+.05*N)/(jr+.05*N)H bq=(N*(1.-exp(-va*8192*n*.46/N))+.05*N)/(f5+.05*N)H rel=Xx vv/bq,.35,2.5)X tj<0)tj=rel;tj+=.17*(rel-tj)Wr pow(tj,je);}}tk;Zu Purse{Y c Q,p Q,ej Q,bb Q;Zx xy(){Xz(v3,N,ej);Xz(vi,N,bb);Xz(v3,N,c);Xz(vi,N,p)Wd tl(){Xz(ej,N,v3);Xz(bb,N,vi)Wd cm(Yc Ws xr=.05;Y uf=.92;Y kc=.1;I i=1;i<N;i++Ue=K1,v=Vj];T q=Kb H cn=(q&Yu*Ub-(q Vg;Y c9=cn-c[u]-p[v]H d=xr*Xx c9,-z9,z9)H r=.5;c[u]+=r*d+kc*xr*(ej[u]-c[u]);p[v]+=(1.-r)*d+kc*xr*(bb[v]-p[v])Ji y=0;Y9){v3[i]=ej[i]+uf*(c[i]-ej W1+y*.5;vi[i]=bb[i]+uf*(p[i]-bb W1+y*.5;}}}vb;Zu h7{Y vc=-0.9926;Yi cp(Ya,Y ro,Y z8,Y q1,Xw ya,Yi h8,J qb&w,Y qa E ro+z8<ya-1.78*z9)O M x4=Hd q=qd[x][y]Kv/z9;};Yf=Uh;Y d0=x4(a-1,b),d1=x4(b-1,c),d2=x4(c-1,a)H h=L{d0,d1,d2}),g=d0+d1+d2-h-F{d0,d1,d2})H q=(ro+z8)/z9;Y xa=(0.37025)*(1.)+(0.1487)*(q1)+(1.2146)*(1./(z2*z9))+(0.09235)*(Jk z8/z9))+(0.4611)*(F 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xx V4*qf*qw/z9,-1.,1.))+(-0.46725)*Q7(q1>=jm))Hj wo=Hd q=Vl[x]Kv/z9;}H p0=wo(a-1,a),p1=wo(b-1,b),p2=wo(c-1,c);xa+=(1.4348)*(L{p0,p1,p2}));xa-=(0.273175)+.9926;Yi tn=xa>=vc;vc=Xx vc+.0022*(tn-(.72*(.45+q1))*h8),-6.,2.)Wr tn;}}f6;Zu rp{S at Q,yb=0,n=0,vq Q;qc wn;qb f7;Zx j9(S u E u>=0&&at[u]!=yb)at[u]=yb,vq Kz=u Wd cq(V6&r){++yb;n=0;j9(xe?Qr:Xi(N))U m0=F N,20)C t=0;n<m0&&t<n;t++Ue=vq[t],a=Wn,v=Xr(a+1);j9(v);j9(Xr(a-1))Ko<3;j++E K0 P y=v2[24*u+Xi(F 6,K0))]Xu;j9(Xr(Yo[y]-1))D v>=0&&nr[v])j9(U9,6))])D Xs P y=X5[Xi(Xs)]X y>=0)j9(Xr(Yo[y]-1));}}}Yi kf(V6&r,Qy Ue=vq[Xi(n)],i=Wn+1,j;if(i<N&&nr[Vj]]&&Xi(2)P v=Vj];j=i;i=Yo[U9,7))]]+1 We{S Hc(Xs&&Xi(6)==0)v=X5[Xi(Xs)U8 j=X6 D i==j||i==j+1)O Yi q9=Xi(2)U jz=Xi(2)?1:Xi(2)?1+Xi(5):q9?za[V[j]]:zf[K1]X i<j){Vi=q9?i:L 0,i-jz);V5=q9?j:i;X9=(q9?F j+jz,N):j)-1 We{Vi=j;V5=q9?F i-1,j+jz):L j+1,i-jz);X9=i-1 D V5==Vi||V5>X9)O xl(Vb;Ye}S ek(Ul,Y z4){cq(s,r)U tq=1024;S dd=0,yd=0;wn=s;f7=w;M jf=[&](){Z s.qE()-qa*Ho-(qf-1.)*Wf*qw;}H Q4=jf()H kw=zj;Z7<tq;++k E!(k&255)&&Xf>z4)Y2 Y t=1.78/z2;t*=L.12,1.-Y(k)/tq);qu m X!kf(s,r,m)Wg zg=Jy H xp=Wi H jv=xp+k2[Ux&4095]*t;jv+=z3.jc(Vb X jv+zg*qa<=-.28*z9||!qk(Vb Wg d=Hu,m,zg,0)X d==w.qr)B if(jv>d*qa E vk.mw(s,m,jv-qa*d))B ui(s,w,m,d)We{zj=t*k4;q7=k3 X!zw(s,w,m,jv,Uo,q7))B}++dd;Hw X!Ho)qp(s)H q=jf(J4 q>Q4){wn=s;f7=w;yd=dd;Q4=q;}}s=wn;w=f7;zj=kw;if(yd){Hw;}Z!!yd;}}f8;Xe ts=.5;Xg ct(Z4,RNG&zk,Y z4,Y wr=Un,Y mu0=Hg E wr>.5&&N>=50)jj(Un/L Un,jp+s.G));vb.xy();z3.xv()H vd=.12;Xy em=0.11,tt=1,tu=0.982,CH=0.059,h9=.058;Yh cu=1,ka=4,uc=6;Xy cv=1.82,wu=.35,sa=0.747;fp=2;gs=.6;Y qq=1./v0;x7=29000/(qq*100+Hh);U7){xc[i]Yp Z0++j)jf[Vo=S(x7*(qq*sv(K2-Hh*rv(K2));}x7*=qw;Xy u6=0.874,ml=1.4,rho=.27,cx=.05;Y tj=-1;S un Q;Y9)un[Vj]]=Xr(i+1)U tv=8;Yh en=256;br=1.18;vo=1;gv=7;bt=5;if(N>=50)for(Y&d:yu Ws u=(Vn(1048576)+.5)/1048576.;d=-log(-log(u));}yv=.82;mr=.34;ms=.7;z9=W3;k3=12;k4=1.63;bv=30;mv=5;jm=.039;Xy cy=0.76,eo=1,f9=1.5;Yh w5=8;yw=.30;k5=3;Xy ep=2.52;no=mv;if(no&&N>=50)zp()H qt=0;Xy sb=ep*1.875,df=.018;Yh er=7;uh=4;v9=6;mi=4;mj=hh;Z6<4096;Us
k2[i]=-log((i+.5)/4096.);gh=13;v4=4;mg=2;hh=6;mh=6;gi=1.5;yq=.06;gk=.05 Jw tw=N>=20,qz=wr>0.5;if(qz){Xs=qg.qj=0;Yy(za,N,1);Yy(zf,N,1)Ji zz=0.001+38.0*F 0.01,X3)H T0=tw?zz*(qz?0.38:0.135):wr*u0(s,zk,1)H se=tw?zz*0.055:T0*1e-4;Y z2=Un/T0,sg=Hg;long zo=Wt q8=Xf X wr>.5)q8-=ts/(1-ts)*(z4-q8)H cz=Un/L 1e-9,z4-q8);Uy long zn=0,q4=0;qb xt;qc et;Y tx=Yl;S eu=0 Zg J M&ja:xu)eu+=S(ja Y8);J T qe=N<50?0u:(4*eu<N?6:13);Yh fq=15-cu;if(qe)mf(qe),uj(s);V.reserve(N+16);Yi jw=Qa&&Wf<=qP;if(jw){Yy(xt.zi,N,4);xt.xv(s);xt.zt=true;W5 if(Qd||Wh!=Ug)xt.zt=Zp}Y pl=Un;S zq=0;Xy ew=(Qa)?jt(s):Hg;Y qa=Hg,qf=Un;M jx=[&](){jw=Zp if(!Wm)Z;M p=vz(V)X zx(p)&&jq(p)<=qP)s.xv(p);Yv s=jb;Wm=0;Uy}U pn=0,si=0,ex=Wt vw=.625;Y we=.385;constexpr Y sj=.92,ty=1.1,tz=.28;constexpr S ba=15;RNG ye(zk.s^0xd6b88aa9476ULL);A ta c2;RNG t1(zk.s^0xabb195c18ULL)Zg;;q4++E(q4&255)==0 Ws t=Xf;np=1+k5+S(q4>>10)X t>z4)Y2 Y q1=(t-q8)*cz;qt=q1;k3=q1<.44?12:12;tv=q1<.42?10:11;mg=3+(q1<.45?-1:1)*1;if(Hp>=we&&q1<.956&&!Qh){we+=.25;vd=q1;vb.tl();cl(s,xt,qe);zv.xz();vb.xy();tx=-1e20;M t2=[](M ja P j7 Q;Yy(j7,N,-1);Y9)if(ja[i]>=0)j7[ja[i]]=i;Xz(j7,N,ja);};t2(un);Z7<F ba,tk.at)Vm t2(tk.h5[k])D Hp>=vd){vd=q1+.052;if(q1>=.12&&q1<.959)z3.jl(s,q1);Yv z3.zh=0.;uj(s)D Hp>.12&&q1<.958&&!Qh){zn+=f8.ek(s,xt,ye,z2,Uo,z4)D Hp>=wt&&!(q4&(vt-1)))Jo<L 1,256/vt);j++)zn+=h4(s,xt,zk,z2,Uo)X Hp>=c2.q8&&q1<.982&&!(q4&(c2.ef-1))&&c2.eh(s,xt,t1,z2,Uo))++zn;if(Qa&&q1>=.08+xn.pg*.15)xn.jl(s)X Qa&&!Qh)vl.pk(s,q1)X Qa E!fh.n&&q1>=fh.qs){vb.tl();jj(X3);js(Ld);vb.xy();}fh.nb(s,q1)D Qa&&q1>=vw&&q1<.975&&!Jq){vw+=.085;qc b=jb;Y f=j6;fh.uk(b,z4,L 0,fh.n-960)J4 j6>f+1e-12&&j6-s.qE()+qa*Wm>(qf-1)*(jb.zb-Wf)*qw){s=jb;s.Wb X jw){Wm=0;xt.xv(s);}}Xb N>=20&&Qh==0 E!q4||(q4&Xp==0)jh(s);kv(s)D qe E q1>=.03 E!(q4&4095))vb.cm(s)D Jz)j3(s,zk)X qz&&(q4&4095)==0 Ws f=s.qE()-qa*Wm;if(f>tx){et=s;tx=f D(q4&(zv.xx?32767:Xp)==0 E zv.xx&&Xs==16 E!(pn%8))qg.qj=12+ex++%4;X1!(pn%2))qg.qj=6+si++%6;Yv qg.qj=pn/2%6;}pn++;qg.nb(et,tx);zv.xz();tx=Yl;}Xb(q4&511)==0 Ue=U4 q4>>8)%N);mc(s,u);mc(s,(u+1)%N);ug(s,u);ug(s,(u+1)%N);me(u,qe);me((u+1)%N,qe)D qz)qf=Un+wu*ew*L Hg,Un-q1/sa);X1 mu0>Hg)qf=Un+mu0*L Hg,Un-1.2*q1)D jw Ws u=q1/tu;if(u>=Un)jx();Yv{if(q4&&!Wm)++zq;if(q4&&Jz){pl=Xx pl*exp(.10*(CH*.18-zq/32.0)),.04,4.0);zq=0 X!xt.zt&&(q4 Xu)==0)xt.nk(s);}qa=zz*.075*.25*pl*pow(2.0/.075,u*u);}Xb tw&&q4&&Jz Ws sm=(zn-zo)/8192.0;Y ey=qe&&qz?h9:0.01;Y va=cv*(qe?1.2:Un)*(qz?0.019:0.003)*pow(ey,q1*(1+em*(1-q1))*tt)U ps=0;Y9 P&h=un[Vj]],v=Xr(i+1);ps+=h!=v;h=v Ji f5=N*(1-exp(-ml*va*8192/N))H vv=ps/(f5+.02)X Qa){vv*=vl.ul;if(q1>=tz)vv*=ty*tk.pk(s,ba,f5,ps,va,sj)D tj<0)tj=vv;tj+=(vv-tj)*rho;Y xr=Xx-cx*log(.025+u6*tj+(1-u6)*sm/(va+1e-6)),-.06,.06);sg=Xx sg+xr,-1.8,Un);zo=zn;}z2=Un/(T0*pow(se/T0,q1)*exp(sg));}zj=k4/z2;qu m;Y zm=-1;if(qe&&q4%en==0 E!mp(Qg,z2,qf,jw?qa:0,zm))B}X1 qe&&(zk.s>>60)<(T)cu E!((zk.s&7)?gt(Qg,ka,uc):hc(Qg,ka,uc)))B}X1 qe&&U4 zk.s>>60))<cu+fq E(S)(zk.s>>48&15)<tv E!fan(Qg,z2,Uo*F 10,Wm),zm))B}X1!gq(Qg))B}X1!kf(Qg,qe)U3 d=Wi X jw){d+=z3.jc(Vb U kw=xt.zg(m)H z8=Jg;M t3=[&]Q7 ya E V7||qt<df)Z;Y uq=z8*(ep+qt*qt*sb)X qt>=jm+.01&&d+uq<=ya&&U4 zk.s>>34)&15)<w5 E d+uq+f9*z9<=ya&&d+z8+1.78*z9<=ya)Z;M x4=[&]Yw E a<0||b>=N)Z 0.;S Vc[b];Zk e=qd[x][y]Wr Js(e&Yu*Ub+(e Vg;}H rj=L{x4(Vi-1,V5),x4(X9,Vi),x4(V5-1,Uh)});uq=eo*uq+cy*rj D f6.cp(s,m,d,z8,qt,z2,qf,ya,d+uq>ya,xt,qa)&&qk(Vb){q7=
qt>=jm?k3:0;if(zw(s,xt,m,d+z8,Uo,q7)){Hw;++zn X!Wm)Uy}}}X d+z8+qa*kw<=0){t3(0);B}M t4=Xd x){Z d+z8<=qa*x;}U q5=xt.xp(s,m,kw,t4)X q5==qb::qr||t4(q5)E!V7&&qt>=df P z0=V[Vi],z1=V[V5]U pay=xt.zt?0:xt.qo[Vi]*xt.qv(z0,Vi+Uh-V5)+xt.qo[V5]*xt.qv(z1,Vi);t3(qa*(pay-kw));}B}if(vk.mw(s,m,d+z8-qa*q5))B if(!(V7==2?ud(Vb:V7?xw(Vb:qk(Vb)E!V7&&S(zk.s>>50&15)<er&&hj(s,m,xt,z8,Uo,zk)){zn++X!Wm)Uy}B Xb!V7){Yi ez=Zp if(qt>=jm&&qt<=.953&&d<qa*q5){q7=k3;ez=zw(s,xt,m,qa*q5,Uo,q7)D!ez)ui(s,xt,m,q5)We{j5(Vb;xt.jl(s,m,q5);}Hw We{if(d<0&&d+(Jg)<=0)B if(!v7(Vb)B j5(Vb;}zn++X!Wm&&(d>0||jw||qf!=Un)&&Wf<=qP)Uy}vb.tl();jx();Uy xe=0;}A Vf ur Q8;Xh jy=0;Q6 dh Yw E a<0||b<0||a>=N||b>=N||!jy)Z Hg;Z F Un,Y(ur[a][b])/jy);}LX Xg t5(Z4,Y){Uy}Xg fi(qc&xf,Wc&vm){qc xg;xg.xv(vm);Yi t6=xf.zb>qP?xg.zb<xf.zb:xg.zb<=qP&&xg.qE()>xf.qE()+1e-12;if(t6&&zx(vm)){xf=std::move(xg);qp(xf);}}HX AI VF sn(Ut s){VF a[4];Z6<4;Us a[i]=Z5(s[2*i],s[Jc{0,8,1,9,4,12,5,13})+Z5(s[2*i],s[Jc{2,10,3,11,6,14,7,15});Z6<2;Us a[i]=Z5(a[2*i],a[Jc{0,1,8,9,4,5,12,13})+Z5(a[2*i],a[Jc{2,3,10,11,6,7,14,15})Wr Z5(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Z5(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx bc(R*o,Y7*t,Yh*ix,S n){Z6<n;i+=8)*Yk(o+i)=(VF)qx(t,*(Wl*)(ix+i));}AI VF so(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yt(t+200.5f,VI)-200;VF r=(t-Yt(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sp(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Yt((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI R hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI R hm(VF s){R x=s[0]C i=1;i<8;Us x=L x,s W1 Wr x;}Zu xq{R e0=50;J9 qH=511;Qb W Xj Xj,qC Xj Xj,ve Xj,es Xj,el Xj,fj Xj,qQ[512*J7;R*al,*be,*g,*z5,*tm;Uu dj;S KS=0,K=0;Ym)S ra Xj,ca Xj H t7 Q,e1 Q,xs=10,j8=1,zu Q,rq Q,qN[Hl,qI[Hl,mu=1,c3=0,t0=Jj e2=0,qj Q,k0=-1;Yq>in[Hl,vh[Hl;Zu sq{Y0,b;Uu f,h;};Zl<sq>pr;Uu e3,e4;S t8[Hl;Zx t9(Yh*p){qN[0]=0 Xk)qN[Va=qN[k]+qR[Up];qI[N]=0;Yd=N;k--;)qI[k]=qI[Va+x5[Up]Wd bd(Y b){xs=b;Ur(W,V9 W);Y7 c=xs*.01,d=-Hh*xs/j8;Y9){Qb x Xj Ko<512;j++)x[j]=-80;Ka x[j]=c*K7)-b;I Z0 j+=8)*Yk(W[i]+j)=so(*Yk(x+j))C j=N;j<512;j++)W[Vo=0;W[i][i]=0;}Z6<512;Us Jo<512;j++)qC[j][i]=W[Vo;nh=0 Wd bg(Y qn Ws u=100*qn;Ka t7[j]*=j8/u;j8=u Wd q8(Y qn){j8=100*qn;Z7<=N Vm in[k]Ui,vh[k]Ui U1 in[Qf].Z3 j),vh[Jn+1].Z3 j);Yq>fr;K=0 Xk){Vw)fr.Z3 Zt)C Uj E fr.Xq)Zt=K++;Yv Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(KS)*(N+1);dj.Xv 5*z+16,0);R*p=dj.Vh;p+=(-Qu)p/4)&7;al=p;be=al+z;g=be+z;z5=g+z;tm=z5+z;t8[0]Yp Zo t8[j+1]=t8[j]+(Jn-Qf+8)/8*8;e3.Xv t8[N]+8,0);e4=e3;pr.clear(Vr a++)I b:xu[a])if(hi[a]>=lo[b])pr.Z3{a,b,Uu((hi[a]-lo[a]+8)/8*8,1),Uu((hi[b]-lo[b]+8)/8*8,1)});Yy(t7,N,0.);Yy(zu,N,1.);k0=-1;}R at(Qw,S j)Ja al[k*KS+Ua*be[k*KS+Ua Wd e5(){Xy u=mu*qw/j8;Xe pt[508],pq[508];pt[0]=pq[0]=0 Xk)pt[Va=pt[k]+qN[k],pq[Va=pq[k]+qI[Va;fill(e4.Zy,e4.W9,0.f)Hj jc=Xd j,J Uu&v){R*x=&e4[t8[j]]V2 Zr<v Y8;i Jx a;Zz&a,&v[i],J8;a=sp(a);VF b;Zz&b,x+i,J8;b+=a;Zz x+i,&b,J8;}}Zg M&e:pr)jc(e.a,e.f),jc(e.b,e.h)U1{S l=Qf,h=Jn+1;rq[j]=u*(Jb*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);e1[j]=t7[j];Y7*x=&e4[t8[j]];R*y=tm+Zt;Yd=l;k<h Vm y[k*KS]=x[k-l];}Qb a0 Xj,a1 Xj,a2 Xj;Yy(a0,512,-1e30f);Yy(a1,512,0.f);Yy(a2,512,0.f);c3=0 Xk){Vw)a0[Ua=-1e30f,a1[Ua=a2[Zt]Yp Uj)if(Kh>1e-3)a0[Ua=xs*(rq[j]+t7[j]),a1[Ua=xs*u*Jb,a2[Ua=xs*u*qR[j]X k<=k0
)B Y7 t=qN[k],q=qI[Va;VF x=VF{}-1e30f,*b=Yk(z5+Uv*m=Yk(tm+k*KS)Jd w=(Yk a0)[i]-(Yk a1)[i]*t-(Yk a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}R c=hm(x);c3+=c Jd y=b[i]-c;b[i]=so(y<-e0?VF{}-e0:y);}}}Zx ja(S r){bc(qQ+r*KS,qC[ra[r]],ca,K)Wd rt(S c){Qb t Xj;bc(t,W[ca[c]],ra,K)C Vq++)qQ[r*KS+c]=t[r]Ji c4(Xy*l,Y*gr){++e2;Y z=c3;Yh n=K/8,s0=L k0,0)C Z0 j Jx x;Jr x[i]=j+i<N?R(xs*(l[j+i]-e1[j+i])):0.f;*Yk(el+j)=so(x);}Ur(es,V9 es);Yy(ra,512,qH);Yy(ca,512,qH)U1 if(Qf<=s0&&Jn>=s0)es[Ua=el[j],Kd=Ke=j;I Vq++)ja(r);Yd=s0;k<N Vm{VF*Hy*G=Yk(g+Uv*b=Yk(z5+Uv*e=Yk es,s{}X k>s0||k0<0 E k>s0)Uf:in[k])es[Ua=el[j];Xo)G[i]=b[i]*e[i]D k==s0){Xo)s+=Hs=k0<0?G[i]:(Yk ve)[i]We{Vw)H5+Zt*KS,0,K*4)C Uj)Kd=j,ja(Zt);Ut qJ=Yk(al+(k-1)*KS)C Vq Jx v[8]={};Y7*m=qQ+r*KS;Xo,m Jx p=qJ[i];v[0]+=*Yk m*p;v[1]+=Vz+W2[2]+=Vz+2*W2[3]+=Vz+3*W2[4]+=Vz+4*W2[5]+=Vz+5*W2[6]+=Vz+6*W2[7]+=Vz+7*KS)*p;}s+=qS[r/8]=sn(v)*G[r/8];}Vw)K8)C Uj)Ke=j,rt(Zt);}R t=hs(s);z+=log(t);t=1/t;Xo)Hs*=t;}I c=0;c<K;c++)be[(Ug)*KS+c]=ra[c]!=qH;Yd=Ug;k>s0;k--){Uf:in[k])K8)C j:vh[k])Ke=j,rt(Zt);Qb buf Xj;VF*qS=Yk(be+(k-1)*KS),*x=Yk(be+Uv*G=Yk(g+Uv*y=Yk buf,s{};Xo)y[i]=x[i]*G[i],Hs=VF{}C Vq Jx b=y[r/8]X hs(b)==0)B VF c[8]C q=0;q<8;q++)c[q]=VF{}+b[q];Y7*m=qQ+r*KS;Xo,m+=8)Hs+=*Yk m*c[0]+Vz+Ki[1]+Vz+2*Ki[2]+Vz+3*Ki[3]+Vz+4*Ki[4]+Vz+5*Ki[5]+Vz+6*Ki[6]+Vz+7*Ki[7];}Xo)s+=Hs;R t=1/hs(s);Xo)Hs*=t;Uf:in[k])H5+Zt*KS,0,K*4)C j:vh[k])Kd=j,ja(Zt);}Ur(fj,V9 fj)U1 gr[j]=Kh>1e-3?-Kh:0,z-=xs*(Kh>1e-3?Kh*l[j]:0);Yd=s0;k<=N;k++E k>s0)Vw)gr[j]+=fj[Ua,fj[Ua=0;if(k==N)Y2 VF*Hy*b=Yk(be+Uv*v=Yk fj,s{};Xo)s+=Hs*b[i];R t=1/hs(s);Xo)b[i]*=t;if(k>k0)Xo)v[i]+=Hs*b[i];}Z z/xs;}J9 qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]U nh=Wt uk(S fa,Y su Ws gr Q,d Q,l2 Q,g2 Q,f=c4(t7,gr),c9=0;M e6=[&](Xy*a,Xy*b Ws s Yp Zo s+=a[j]*b[j]Wr s;}C it=0;;it++){c9 Yp Zo c9+=fabs(gr[j]J4 c9<su||it>=fa)Y2 Y aa[qL]U m=F nh,qL);Xz(gr,N,d)C t=1;t<=m;t Jv h=(nh-t)%qL;aa[h]=e6(sH[h],d)*rH[h]U1 d[j]-=aa[h]*yH[h][j]Ji c=.5/xs;if(m P h=(nh-1)%qL;c=1/(rH[h]*e6(yH[h],yH[h]));}Ka d[j]*=c;Hk=m;t;t--P h=(nh-t)%qL;Y b=e6(yH[h],d)*rH[h]U1 d[j]+=(aa[h]-b)*sH[h][j]Ji gd=e6(gr,d),mx Yp Zo mx=L mx,fabs(d[j])J4 gd<=0 E!nh)Y2 nh=0;B}Y st=Jk 10/xs/mx),f2=Jj tr=0 Zg;tr<8;tr++,st*=.35){Ka l2[j]=t7[j]-st*d[j];f2=c4(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Y2 Xb tr==8 E!nh)Y2 nh=0;B}S h=nh%qL;Ka sH[h][j]=l2[j]-t7[j],yH[h][j]=g2[j]-gr[j]H sy=e6(sH[h],yH[h]J4 sy>1e-12)rH[h]=1/sy,nh++;Xz(l2,N,t7);Xz(g2,N,gr);f=f2;}c4(t7,gr)Wr c9 Wd fb(R kc){J6 c[J7,d[J7 U1{R*x=&e3[t8[j]];Y7*a=al+Zt,*b=be+Zt;Yd=Qf;k<=Jn Vm x[k-Qf]=k>k0?a[k*KS]*b[k*KS]:0;}Hq&e:pr){Yh a=e.a,b=e.b;if(zu[b]<=1e-3)B Yh la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Y7 da=1-zu[a]X zu[a]<=1e-3){fill(e.h.Zy,e.h.W9,1.f);B}R t=0,u=0,q=da,v=da;Y7*ma=&e3[t8[a]],*mb=&e3[t8[b]];Z7<=hb-lb Vm t+=c[k]=mb[k]/e.h[k];Z7<=ha-la Vm q+=d[k]=ma[k]/e.f[k];Y7 ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=L ha,hb);k>=la;k--E k<=ha){R&f=e.f[k-la];f+=((ti>0?L 1e-4f,u*ti):1.f)-f)*kc D k>=lb&&k<=hb)u+=c[k-lb];}Yd=F la,lb);k<=hb;k++E k>=lb){R&f=e.h[k-lb];f+=((qi>0?L 1e-4f,v*qi):1.f)-f)*kc D k>=la&&k<=ha)v+=d[k-la];}}}Zx yf(Y kc){Xe o Q,p Q;Qb a1 Xj={},a2 Xj={}Xk){Vw)a1[Ua=a2[Zt]Yp Uj)a1[Ua=Jb,a2[Ua=qR[j];o[k]=Up=0;if(k<=k0)B VF x{},y{},*Hy*qP=Yk(be+k*KS)Jd w=Hs*qP[i];x+=w*(Yk a1)[i];y+=w*(Yk a2)[i];}Up=hs(x);o[k]=hs(y)Ji t=k0<0?0:t0;Yd=k0+1;k<=N Vm{qN[k]+=(t-qN[k])*kc;if(k<N)t+=o[k];}t=0;Yd=Ug;k>k0;k--){t+=Up;qI[k]+=(t-qI[k])*kc;}}Y dk(S qD,S fa,Y su,R kc Ws e Yp
r=0;r<=qD;r++){e5();e=uk(fa,su)X r<qD)fb(kc),yf(.8);}Z e;}Hm sw{Kj>Zu St{Zm b[WN];R v,ga,qf;S zo;};Y6 R NO=-1e30f;Qb nt Xj,Oc Xj,BT[64][256],LS[513*J7 U LK=0;T Wq P8[256][8];Y7*LP[513];Uu dm;R mb[513];Zl<Zl<T>>un;Uu cs,z5;Zl<T>ci,f7,hk;Uu sk,pw;Zl<array<R,1>>dum;Y occ=.8;R eps=1e-4,wbe=1,e7=1;ll bh=0,e8=0,sx=0,e9=0,ru=Wt qm=-1,dn=0;Yq>dq,x8;Y vf=-1;Y k8=0,rs=0,rw=1e-9;S xo=80,RR=1,RS=5;Y RQ=0;Zl<Wq>bk;Y RT=3,jw=.3,kc=.6;Uu rb,rx;Qb L1 Xj Xj,L2 Xj Xj;Zx xv(){ftz()C m=0;m<256;m Jv n=0;Jr if(m>>i&1)P8[m]Kz=i Zg;n<8;)P8[m]Kz=0;}}Zx vx(J xq&G,S z7){Yh KS=G.KS;rb.Xc(Zn(KS)*(N+2)+8);rx.Xc(rb Y8);J6 y[J7,z[J7 U1{S l=L Qf,z7-1),h=Jn+1;if(l>=h)B R s=Jj n=0;Yd=h;k>l;k--E k<h)s+=G.at(k,j);R q=F 1.f,L 0.f,s));y[n]=L q,eps);z Kz=L 1-q,eps);}Z6<n;i Jx a;Zz&a,y+He);Zz y+i,&a,J8;Zz&a,z+He);Zz z+i,&a,J8;}Xo)rb[(h-i)*KS+G.Ua=y[i],rx[(h-i)*KS+G.Ua=z[i];}}Kj>OX Zx ek(xq&G,S W){Yh K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Kw.mu;un.Xv N,{}J4 W>9999){Hq*v:{&cs,&sk,&pw}Kk(10*W)Zg M*v:{&ci,&hk}Kk(10*W);}vx(G,0);{Y7 c=G.xs*.01,d=-Hh*G.xs/G.j8;Y9)Ka L2[j][i]=L1[Vo=c*K7)-R(G.xs);}Q5<Qc>>x9,nx;if(W>9999)Hq*v:{&x9,&nx}Kk(5*W);x9.Xv 1,Qc>{});R qf Yp Zo qf+=Jb;x9[0].qf=qf;x9[0].zo=K;Ym)S ag[J7,ca[J7;Yy(ag,520,Kf);Yy(ca,520,Kf)H x4=.2,q2=30;R rc=0;Z6<512;Us L1[Kf][i]=L2[Kf][i]=0;Yy(LS+K*LK,K,0.f)H t0=k8>0?Xf:0,ds=0;ll dw=bh;bk.Xv N+1,0)X xo)Yd=0,l=N;k+2<N Vm if(RQ>0?(Ug-k<=RQ*l&&l-(Ug-k)>=5)||l-(Ug-k)>=xo:(k+1)%xo==0)bk[k]=1,l=Ug-k;A Zm pm Xj[WN];Zm qL[WN];Yi pc Xj;Zu MQ{R sc;T id;};Zl<MQ>mq Xk){Uf:G.vh[k])if(ag[G.Ua==j)ag[G.H6 r=G.Zt;ag[r]=j;Qb t Xj;bc(t,L2[j],ca,K)C c=0;c<K;c++)LS[c*LK+r]=t[c];}I Xm)qL[w]Yp j:G.vh[Va)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Y7 Ts=G.qN[Va;J Zn n=x9 Y8;R fc=0;{S c=0 Qi<n;q+=1+n/64)fc+=x9[q].qf,c++;fc/=c D k8>0&&k>40&&!(k&7)&&bh>dw Ws now=Xf,wp=(now-t0-ds)/(bh-dw),xm=k8-now;I i=k;i<N;Us if(bk[i])xm-=rs/rw*(N-i-1);W=F 45000.,L 3000.,xm/(N-k)/L wp,1e-9)));}R rd=0,bi=0,dl Xj;Y7*be=G.be+k*G.KS,*Kx C Vq Jv j=ag[r];pc[r]=Zp if(j==Kf){nt[r]=NO;Oc[r]=dl[r]=0;B}R w=ly[r]-e7*R(G.xs*(G.t7[j]+G.rq[j]));dl[r]=ln[r]-w;rd+=w;Oc[r]=cc*qR[j];bi=L bi,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jb*Ts-R(qR[j])*Jb+qR[j]*fc)C Xm)pm[r][w]Yp p:kj[j])if(hi[p]>=k E lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=true;Yv nt[r]=NO;}}I g=0;g<n32;g++){R*t=BT[g];t[0]Yp m=1;m<256;m Jv l=Vk(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z5.Xc(n);Yy(mb,K+1,NO);mq Ui;e8+=n Qi<n;q++){Kq[q];J T Wq*y=(J T Wq*)s.b;R a=0,b=0,c=0,d Yp g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];R x=s.v+rd+((a+b)+(c+d))-cc*(s.ga-Ts)*s.qf,dp=fc-s.qf;Zm m Yp Xm)m|=qL[Jt __builtin_expect(m!=0,0)P ne=0,r Yp Xm){Zm z=qL[Jt z)ne+=__builtin_popcountll(z),r=w*64+Vx(z);}z5[q]=NO;if(ne==1)mq.Z3{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],T(q<<9|r)});B}z5[q]=x;x+=L 0.f,dp*bi)X x>mb[s.zo])mb[s.zo]=x;}R Q4=NO,mk[513]C c=0;c<=K;c++E mb[c]<=NO)B VF x=VF{}+NO;Hf*nz=(Ut)nt;H7+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q4=L Q4,mb[c]+mk[c]);}Hq&x:mq)Q4=L Q4,x.sc);Xy zu=W/(1-x4);Zn xr=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,W/16)));R ba=-1e20f;if(Q4<=-1e25f){qm=-1;Z;}M fd=[&]Qu q,R th,R*os,T*oi)AL{Kq[q];Y7 bs=z5[q],dp=fc-s.qf,tp=bs+L 0.f,dp*bi);Y7*p=LP[s.zo]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Ut)p+dp*((Ut)p)[1];VI sl=((Wl*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(J VX*)s.b;wd=Z5(bb,ix)We Jr wd[i]=((Yh*)s.b)[ix[i]]U m=y6((VI)(sc>th
))&~y6(wd<<(31-(sl&31)));VB pb;Zz&pb,P8[m],8);VI pv=Yt(pb,VI);VF a=Z5(sc,pv);VI b=Z5(sl|S(q<<9),pv);Zz os+o,&a,J8;Zz oi+o,&b,J8;o+=__builtin_popcount(m);}Z o;}C att=0;;att++,q2*=2){Y7 wf=n*20<zu||att>4?-1e20f:Q4-q2;dm.Xc(Zn(K+1)*(K+16)*3+64);R*lp=dm.Vh;lp+=(-Qu)lp/4)&7;I c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Y7 w1=wf-mb[c];Zu E2{R k;S r;}e[J7 U m=0;Hf*nz=(Ut)nt;if(mk[c]>w1)H7+nz[i]C z=y6((VI)(y>L w1,-1e25f)));z;z&=z-1 P r=Vk(z);e[m++]={y[r],i*8+r};}Xb m>24)sort(e,e+m,[](J E2&a,J E2&b){Z a.k>b.k;});Yv I a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}I a=0;a<m;a+=8,lp+=24)Jr{Yi u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jr lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 D n*20<zu){q2=60;Y2}pw Ui;J6 os[1024];A T oi[1024]V2 q=xr/2;q<n;q+=xr E z5[q]<=NO Wg m=fd(q,wf,os,oi);Z6<m;Us pw.Z3 os W1;}for(Zn q=xr/2;q<mq Y8;q+=xr)if(mq[q].sc>wf)pw.Z3 mq[q].sc);Zn rk=zu/xr;if(pw Y8>rk+1){Qk+rk,Vs;ba=pw[rk];q2=L 4.,1.3*(Q4-ba)+1);Y2 Xb wf<=-1e19f){q2=60;Y2}}J Zn cap=2*Zn(zu)+64*(K+16)+1024;if(cs Y8<cap)cs.Xc(cap),ci.Xc(cap);Zn nc=0;M yg=[&]Qu to){pw.Xv cs.Zy,cs.Zy+nc);Qk+to,Vs;ba=pw[to];Zn m=0 V2 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>ba;}nc=m;}Qi<n;q++E z5[q]>NO)nc+=fd(q,ba,&cs[nc],&ci[nc]J4 J3);}Hq&x:mq)if(x.sc>ba){cs[nc]=x.sc;ci[nc++]=x.id;if(J3)D nc>1.25*zu+64)yg(zu);e9+=nc X!nc){qm=-1;Z W8 lg=8;Vd(1u<<lg)<nc*2)lg++;f7.Xv 1u<<lg,0);nx.Xc(nc);hk.Xc(nc);sk.Xc(nc);T m=0;Y7 t8=rc;R mx=NO V2 c=0;c<nc;c++){J T id=ci[c],r=id&511;Kq[id>>9];Yh j=ag[r]X pc[r]){Zm z Yp Xm)z|=pm[r][Jt z)B}Qc>&t=nx[m]C Xm)t.b[w]=(s.b[w]|(r>>6==T(w)?1ull<<(r&63):0))&~qL[w];A J Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Ju,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;I Xm)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Ju;T x=h>>(64-lg),tg=h&255;Y7 v=s.v+LS[s.zo*LK+r]-cc*Jb*s.ga-t8;S at=-1 Zg;f7[x];x=(x+1)&((1u<<lg)-1)E(f7[x]&255)!=tg)B T i=(f7[x]>>8)-1;J Qc>&o=nx[i];Yi e=o.zo==S(r)C Xm)e&=o.b[w]==t.b[w]X e){at=i;Y2}Xb at>=0){sx++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=L mx,v);B}t.v=v;t.ga=s.ga+qR[j];t.qf=s.qf-Jb;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=L mx,v);f7[x]=++m<<8|tg D!m){qm=-1;Z;}x4=.7*x4+.3*F.75,1-Y(m)/nc)X m>1.1*W+64){pw.Xv sk.Zy,sk.Zy+m);Qk+W,Vs;R c=pw[W];T o=0 Zg T Zr<m;Us if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bh+=m;nx.Xc(m);un[k].Xv hk.Zy,hk.Zy+m);rc=mx;x9.Uc(nx)C j:G.vh[k])if(ca[G.Ua==j)ca[G.H6 c=G.Zt;ca[c]=j;bc(LS+c*LK,L1[j],ag,K)D bk[k]Ws a=Xf;bj<WN>(G,k,x9);a=Xf-a;ds+=a;rs+=a;rw+=N-k-1;}}c5<WN>(x9);}Kj>Zx bj(xq&G,Qw,Zl<Qc>>&x9){Yh K=G.K;Kw.mu,Ts=G.qN[Va;Y7*Kx,*be=G.be+k*G.KS;J6 dl Xj U re Xj;Yy(re,512,-1)U1 if(Qf<=k&&Jn>k)re[G.Ua=j;I Vq++)dl[r]=re[r]<0?0:ln[r]-ly[r]+e7*R(G.xs*(G.t7[re[r]]+G.rq[re[r]]));Uu sc(x9 Y8);R Q4=NO Qi<x9 Y8;q++Kc&s=x9[q];R x=s.v-cc*(s.ga-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)C e=K6=s.b[e];b;b&=b-1)x+=dl[e*64+Vx(b)];sc[q]=x;Q4=L Q4,x)Ji ry=0;J6 fj Xj;Ur(fj,V9 fj);Ur(G.ve,V9 G.ve);G.t0=0 Qi<x9 Y8;q++Ws w=jw*(sc[q]-Q4)X w<-12)B w=exp(w)Hj&s=x9[q];ry+=w;G.ve[s.zo]+=w;G.t0+=w*s.ga;I e=K6=s.b[e];b;b&=b-1)fj[e*64+Vx(b)]+=w;}I Vq++)G.ve[r]/=ry;G.t0/=ry;Yy(G.zu,N,1.)U1 if(Jn<=k)G.Kh=0;X1 Qf<=k)G.Kh=L 0.,1-fj[G.Ua/ry);G.k0=k;G.nh=Wt dt=G.t0-G.qN[Va C m=k+1;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.dk(RR,RS
,RT,kc);vx(G,k+1);}Kj>Zx c5(Zl<Qc>>&x9){Yq>id(x9 Y8)V2 Zr<id Y8;Us id[i]=i;S kp=min<S>(id Y8,60);X2(id.Zy,id.Zy+kp-1,id.W9,[&]Ys{Z x9[a].v>x9[b].v;});qm=vf=-1;I q=0;q<kp;q++){Yq>r(N);T c=id[q];Yd=N;k--;){T x=un[k][c];r[k]=x&511;c=x>>9 Ji g=0,e=0,t=0,co=ji Xk E k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x5[r[k]];t+=qR[r[k]]Ji f=(jp+g)/(jp+100.*(Ug))*100*exp(-co*qw-Hh*e)X f>vf)vf=f,x8=r,dn=g;if(co<=qP&&f>qm)qm=f,dq=r;}}Zx go(xq&G,S W){G.K<=128?ek<2>(G,W):G.K<=256?ek<4>(G,W):ek<8>(G,W);}};Xe KMX=.3;A xq gd;A sw bm;Wk rg(qc&x9,Y k8 Ws warm=ts;ts=0;Yq>p(N);Y9)p[i]=i;sort(p.Zy,p.W9,[]Yw P x=lo[a]+hi[a],y=lo[b]+hi[b]Wr x<y||(x==y&&a<b);});gd.q8(1/(jp+88.*(Ug))J4 gd.K>(gd.pr.Xq?KMX+.2:KMX)*N)O bm.xv();gd.t9(p.Vh)H Q4=-1;Hv<6;z6++E z6){gd.t9(bm.x8.Vh);gd.k0=-1;Yy(gd.zu,N,1.);gd.bg(1/(jp+bm.dn));}gd.bd(20);gd.dk(z6?3:6,12,8,.6);bm.k8=z6?k8:0;I w=z6?30000:100;;w*=10){bm.go(gd,w)X!bm.x8.Xq||w>3000)Y2 Xb bm.x8.Xq)Y2 if(bm.qm>Q4){Q4=bm.qm;x9.xv(bm.dq);qp(x9)D(z6&&Q4>0)||Xf>k8)Y2 if(bm.qm<0)gd.mu*=1.5;}bm.un Ui X Q4>0)ts=warm;Z Q4>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xy TL=atof(envs("ROUTE_TL","4.75"));RNG zk(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fk();N Uz;L0=zd();qP=zd();Qv.Xc(N);qR.Xc(N);x5.Xc(N);dx.Xc(N);jp=0;Y9){Qv[i]=wv();qR[i]=zd();x5[i]=zd();dx[i]=zd();jp+=Qv[i];ji+=x5[i]*L0+qR[i]*dx[i];}SR.Xv(Zn)N*N,0);{us()V2 Zr<Qu)N*N;Us{Zk h=(Zk(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(T Q1 35)*1111+h%1111)|((h U0)%1001<<17);}}S qQ Uz;xu.Xv N,{});kj.Xv N,{})C e=0;e<qQ;e++Ue Uz-1,v Uz-1;xu[u].Z3 v);kj[v].Z3 u);}lo.Xc(N);hi.Xc(N);Y9){lo[i]Uz-1;hi[i]Uz-1;}qB=jp+100.0*(Ug);qw=Un/Q7)qP;j2();Y9)yl[i]={S(qR W1,Qq}H wg Yp a=0;a<N;a++Ws m Yp b=0;b<N;b++)m=L m,sv(Ky);wg+=m;}v0=L Un,jp+0.7*wg)J5 Wu)Kb=(Je);gf=.15;uz();jj(Un/v0);zy();Yq>gb=kr([](S,Kl uu(v);}J4 gb.Xq||!zx(gb)){Zl<Wq>nm(N,0);gb Ui;fl(nm,0,&gb)D!zx(gb))Z 1;qc x9;x9.xv(gb);qp(x9)X N>=2){rg(x9,TL*.5);{S vg=0;U7)vg+=hi[i]-lo[i];zv.xx=vg>.26*N*N&&qQ<2*N;Y k9=N>=150&&vg>.22*N*N&&qQ<3*N?.95:.95;ct(x9,zk,TL*(N<50?.962:k9),.7);x9=Jq?x9:jb;if(N>=50&&!Jq Ws tm=Xf X fh.n)fh.uk(x9,F TL*.985,tm+TL*0.05));}}qc s=Jq?x9:jb;t5(s,TL*0.994)X!Jq&&Xf<TL){s=jb;t5(s,TL);}}T hs Yp x:jb.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),j6,hs,vk.at)Wr 0;}
