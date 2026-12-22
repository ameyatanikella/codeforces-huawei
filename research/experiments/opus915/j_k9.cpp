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
AI VI qu(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI f0(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned m5(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool ng(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
static double FT=0;static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}static double elapsed(){return wallT();}
#define F for(int
#define Y double
#define S int
#define U return
#define T const
#define M static
#define Zg ;for(
#define B continue;
#define L float
#define Zj uint32_t
#define D unsigned
#define Zl vector
#define Zm uint64_t
#define Zn size_t
#define Zo false;
#define X ;if(
#define Zq j=0;j<N;j++)
#define Zr i=0;i
#define Q [505]
#define Zt qj[j]
#define W auto
#define Z s.p
#define Zw memcpy(
#define Zx struct
#define Zy begin()
#define Zz void
#define Z0 j=0;j<N;
#define Z1 inline
#define Z2 push_back(
#define Z3 u=0;u<N;u++)
#define Z4 qc&s
#define Z5 k=0;k<N;k++)
#define O U Zo
#define Z7 F Zr
#define P ){S
#define Z9 T Z4,T qx&m
#define Ya Z4,T qx&m
#define Yb T Z4
#define Yc U true;
#define Yd S a=m.a,b=m.b,c
#define Ye bool
#define Yf __builtin_shuffle
#define Yg s.PO
#define I ;F
#define Yi -numeric_limits<Y>::infinity()
#define Yj (VF*)
#define Yk F k
#define Yl s.PP
#define Ym s.q4
#define Yn T S
#define Yo Zl<S
#define Yp else
#define Yq __builtin_convertvector
#define J ){if(
#define Ys =0;F
#define Yt alignas(32
#define Yu 524287)
#define Yv a=m.a,b=m.b,c
#define Yw (S a,S b)
#define Yx sizeof
#define Yy ;fill_n
#define C ;}if(
#define Y0 (S a,S b
#define Y1 M Z1
#define E min(
#define Y3 elapsed()
#define R ;S
#define V max(
#define Y6 .size()
#define Y7 M constexpr
#define Y8 [&](S
#define Y9 Z7<N;i++
#define Xa break
#define Xb resize
#define Xc M Y
#define Xd M S
#define Xe r.qh
#define Xf T L
#define Xg w=0;w<WN;w++
#define Xh M Zz
#define Xi Z[k]
#define Xj Z7<n;i++
#define Xk 131071)
#define Xl [512]
#define Xm s.at
#define Xn qg.qm
#define Xo .001*s.qn
#define H ;Y
#define Xq assign(
#define Xr clamp(
#define Xs int16_t
#define Xt second
#define Xu Y z3,Y qf,Y
#define Xv &65535
#define Xw empty()
#define Xx >>19)*.000002
#define Xy Yp if(
#define Xz >>17)
#define X0 copy_n
#define X1 nth_element
#define X2 short
#define X3 T Y
#define X4 qg.qr[u]
#define X5 Ym[v]
#define X6 while(
#define X7 IN[IP]
#define X8 m.c
#define X9 k+1]
#define Va s,m)
#define Vb x=Z[a],y=Z
#define Vc Yx(S)
#define Vd *s.qn-0.002*rv
#define Ve data()
#define Vf m.a
#define Vg Z[i
#define Vh s.zp
#define Vi (S)
#define Vj v=0;v<N;
#define Vk k+1
#define Vl template
#define Vm zl.qh
#define Vn u][v]
#define Vo i][j]
#define Vp Y8 i,S j
#define Vq r=0;r<K;r
#define Vr )I a=0;a<N;
#define Vs p4.end(),greater<L>())
#define Vt zl.qr()
#define Vu ;k++)
#define Vv F j:vn[k]
#define Vw __builtin_ctzll
#define Vx Y1 Ye
#define Vy *Yj(m
#define Vz Zg Zn
#define V0 F j
#define V1 >>32)
#define V2 m.dC
#define V3 m.b
#define V4 Yb,RNG
#define V5 m.xh
#define V6 qb::qt
#define V7 I k=0;k
#define V8 {0,1,2,3,4,5,6
#define V9 Zt]
#define Ua )B S
#define Ub swap
#define Uc N-1
#define Ud X8+1
#define Ue p[k]
#define Uf .clear()
#define Ug j:in[k]
#define Uh X6 X7>='0'&&X7<='9'
#define Ui Z4,qb&w,RNG&r,Xu qa
#define Uj Gi+=m.v5;s.Ei+=m.v6
#define Uk 1.0
#define Ul __builtin_ctz
#define Um qf,qa
#define Un .001+38*E.01,s.qn)
#define Uo memset
#define Up ;U
#define Uq s.zb+=V2;s.Uj;s.k2(
#define Ur T VF*
#define Us Zl<L>
#define Ut Yk=a;k
#define Uu k*KS),
#define Uv i++)
#define Uw r.qr()
#define Ux qp(s);
#define Uy M Ye
#define Uz P u
#define U0 S((
#define U1 hi[v]
#define U2 v:xt[u]
#define U3 ]X v<0)O
#define U4 u6[v][Xe(E nr[v]
#define U5 )B Y
#define U6 ;}Yp
#define U7 lo[v]
#define U8 ze(0,Uc)
#define U9 T Yo>
#define Wa s.zb
#define Wb >>19)
#define Wc hi[u]
#define Wd Yk=0;k
#define We s.qn*.001
#define Wf kd(s,m,1,qf)
#define Wg x=Z[p1],y=Z[p2
#define Wh O S
#define Wi T VI
#define Wj I Zq
#define Wk KS)
#define Wl xs.qy
#define Wm Ym[u]
#define Wn lo[j]
#define Wo Yg[b]-Yg[a]
#define Wp Yl[b]-Yl[a]
#define Wq T Zj qQ=0x1FFFFu;m.v5=U0 n1&qQ
#define Wr char
#define Ws ){Y
#define Wt 0;Y
#define Wu ;}Zz
#define Wv =Vi zd()
#define Ww v9[x]+vo[y]
#define Wx Um,q6-1)){kj.y6
#define Wy Yw{U(a<0||b<0)
#define Wz -Yg
#define W1 >>16
#define W2 (VI)
#define W3 first
#define W4 F Z3
#define W5 -Yl
#define W6 ;memmove
#define W7 ;}S
#define W8 end()
#define W9 qz&&qe
#define Qa Yt)L
#define Qb St<WN
#define Qc lo[u]
#define Qd F t=0
#define Qe [i])
#define Qf V0=0;j
#define Qg s,zl,m
#define Qh Z7<N;++i
#define Qi Vz q=0;q
#define Qj P p1=Vf,p2=X8
#define Qk X1(p4.Zy,p4.Zy
#define Ql P Yv=m.j,d=Ud
#define Qm Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qn Xz)-U0 o1 Xz+(o2 Xz+(o3 Xz
#define Qo v6+=U0 t Xz+(z Xz)-U0 l Xz
#define Qp S(x5 Qe,Xs(lo Qe,Xs(hi Qe
#define Qq }}if(
#define Qr hi[j]
#define Qs pe[Xe(z9)]
#define Qt (Vk)*G.KS]
#define Qu V 0.,pn.xp-tj)-tf-1.e-12
#define Qw (Zn
#define Qx (Zj)
#define Qy qx&m
#define Qz m.v6
#define Q0 (IN[IP++]-
#define Q1 Vp J i<0||j==N)U 0.;S
#define Q2 top
#define Q3 M Zl
#define Q4 Y1 Y
#define Q5 (Y
#define Q6 Q Q
#define Q7 ++P
#define Q8 T Ye
#define Q9 T{U
#define Ja u,v)
#define Jb x5[j]
#define Jc 2*i+1],VI
#define Jd zm>=0?zm:va[Vt&4095]/z3
#define Je )X
#define Jf 1ULL<<
#define Jg );Qz=U0 n1 Xz+(n2 Xz+(n3
#define Jh S k
#define Ji if(k
#define Jj 0;S
#define Jk E 1.,
#define Jl w.q0
#define Jm w.xd(s
#define Jn Z7<8;Uv
#define Jo Wk*p;v
#define Jp y==x||y==x+1
#define Jq Z7<K/8;Uv{VF
#define Jr w]&~s.b[w]X
#define Js 0xD6E8FEB86659FD93ull
#define Jt ==0
#define Ju 32)
#define Jv ;}Y
#define Jw +=8){VF
#define Jx w.zg(m)
#define Jy s.ze(Vf,X8);
#define Jz SR[Qw)a*N+b]
#define J0 Z9 P Yv=X8,d6=b-a,d7
#define J1 v5+=U0 t&Xk+(z&Xk)-U0
#define J2 nc>2*Zn(zu)+256)yo(zu
#define J3 ;W
#define J4 S u
#define J5 Y1 Zz
#define J6 Ys Zq
#define J7 Y7 S
#define J8 Vl<class
#define J9 ){W
#define Ka qf*qv
#define Kb ra[V9
#define Kc ca[V9
#define Kd xo::qH
#define Ke 1]:N
#define Kf zu[j]
#define Kg Vl<S WN
#define Kh )v->reserve
#define Ki S v){U
#define Kj Y qf,Y qa
#define Kk ug+(b-a)
#define Kl T Qb>&s=jp
#define Km w=0;w<qS;w++
#define Kn a=0,b=0,c=0
#define Ko O V5=2;Vf=a;V3=b;X8
#define Kp 56&15)<pd&&na)u=ji[(
#define Kq &](VI q)AL{VI x=qu(qK
#define Kr Up(Ww-(q&Yu*Xo+(q Xx
#define Ks Xf cc=G.xr*qv/G.kg*G
#define Kt ly=&et[Qt,*ln=&rc[Qt
#define Ku 520]
#define Kv a,b)
#define Kw [n++]
#define Kx jc[u]
#define Ky Vg-1]
#define Kz i,j)
#define K0 (q5&8191)Jt
#define K1 ++zi){Qh Ws qk=-1e6
#define K2 0;e<WN;e++)for(Zm b
#define K3 v=0;Uh)v=v*10+Q0'0'
#define K4 U0 o1&qQ)+(o2&qQ)+(o3
#define K5 J1 l&Xk+(h&Xk);m.Qo
#define K6 v;Zw&v,p,Yx v)Up v;
#define K7 v=k8[u][Xe(Ju]Xv;if
#define K8 L(sv(Kz)+d*L(rv(Kz
#define K9 if(Kc==j)Kc=qH,e9(Zt
#define Ha Q1 x=Vg],y=Z[j];D
#define Hb i,Ju;a=h5(a)*L(occ
#define Hc Ur l=(Ur)(LS+c*LK),
#define Hd 0.0
#define He .002
#define Hf copy
#define Hg 506]
#define Hh };Zx
#define Hi Z[c
#define Hj w.qy
#define Hk for(W
#define Hl &&Xn>=4
#define Hm A[i]
#define Hn pair<S,S
#define Ho F zi=0;zi
#define Hp ve.x0(s)
#define Hq Z4,qb&w,T
#define Hr A=Yj(al+Uu
#define Hs *qv,-0.5*z2,2.0*z2
#define Ht i=Uc;i>=0;i--Uz=p5
#define Hu if(Kb==j)Kb=qH,Uo(qQ
#define Hv V9=Kd;V0:G.in[k]P
#define Hw Z7<n8;Uv{VF y=l[i]
#define Hx [i]-v9[j]:qo[Vo-vo
#define Hy ;Zj l=sr(x,v),h=sr
#define Hz sr(y,v);m.K5+(h Xz
#define H0 s);zz();mi(qe);zq(
Zx RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm qr(){s^=s<<13;s^=s>>7;s^=s<<17;U s Jv uni(){U(qr()>>11)*(Uk/9007199254740992.0)W7 qh(S n){U Vi(((qr()V1*(Zm)Qx n)V1;}};M T Wr*envs(T Wr*k,T Wr*d){T Wr*v=getenv(k)Up v?v:d;}Q3<Wr>IN;M Zn IP=0;Xh fn(){IN.Xb(1<<22);Zn j8=0 Zg;;J j8==IN Y6)IN.Xb(IN Y6*2);Zn r=fread(IN.Ve+j8,1,IN Y6-j8,stdin)X r==0)Xa;j8+=r;}IN.Xb(j8);IN.Z2 0);}Xh uu(){X6 X7&&(X7==' '||X7=='\n'||X7=='\r'||X7=='\t'||X7=='\v'||X7=='\f'))IP++;}M ll zd(){uu();ll K3)Up v;}Xc w0(){uu()H K3)X X7=='.'){IP++H f=0.1;Uh){v+=Q0'0')*f;f*=0.1;}}U v;}Xd N;M ll L0,qP;Q3<Y>Qv;Q3<ll>qR,x5,dx;Q3<Zj>SR;Q3<Yo>>xt,ks;M Yo>lo,hi;Xc jq,qA;Y1 Zj sr Wy?0u:Jz;}Q4 sv Wy?Hd:Q5)(Jz&0x1FFFFu)*0.001;}Q4 rv Wy?Hd:Q5)(Jz Xz*0.001;}Q4 wm(Y G){U qA==0?Hd:log(V jq+G,1e-12));}Xc qv=Uk;Q4 wn(Y G,Y qn,Y dG J qA==0)U Hd;if(qn>Uk||jq+G+dG<Uk)U wm(G+dG)-wm(G)H x=dG*qn;if(x>=0.05||x<=-0.05)U wm(G+dG)-wm(G)Up x*(Uk-x*(0.5-x*(Uk/3.0-x*0.25)));}Q4 dy(Y z Ws zc=z>-20.0?z:-20.0;zc=zc<Hd?zc:Hd;int32_t w1=(int32_t)(12102203.0f*(L)zc+1064986823.0f);L r;Zw&r,&w1,Yx r)H v=z>-20.0?Q5)r:Hd;U z>=Hd?Uk:v;}Uy xu;M ll jg;M ll jr(U9&p){ll si=0,c=jg;F a:p){c+=x5[a]*si;si+=qR[a];}U c;}Xh yp(U9&p,ll&Gi,ll&Ei){Gi=Ei=0;Yk=0;Vk<N Vu{Zj v=SR[Qw)Ue*N+p[X9];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xh dz(U9&p,Y&G,Y&qH){ll Gi,Ei;yp(p,Gi,Ei);G=(Qm;}Xc d3(U9&p Ws G,qH;dz(p,G,qH)Up wm(G)-Q5)jr(p)/Q5)qP-0.002*qH;}Uy zy(U9&p J(S)p Y6!=N)O Yo>q4(N,-1)I Z5{if(Ue<0||Ue>=N||q4[Ue]!=-1)O q4[Ue]=k;}W4{if(q4[u]<Qc||q4[u]>Wc)O F U2)if(q4[u]>=q4[v])O}Yc}Zx re{S o,p;Xs e,l;};M re yq Q;M Yo>p5;Xd kt=0;Q3<Zm>ku,kl;Vx w2 Yw{U(ku[Qw)a*kt+(b>>6)]>>(b&63))&1ULL;}Vx w3 Yw{T Zm*da=&kl[Qw)a*kt],*ab=&ku[Qw)b*kt]I w=0;w<kt;++w)if(da[w]&ab[w])Yc O}Vx p6 Yw{U a!=b&&!w2(Kv&&V lo[a]+1,lo[b])<=E hi[a]+1,hi[b])&&!w3(Kv;}CW Xh j9(){Yo>kv(N,0)I Z3 F U2)kv[v]++;p5 Uf;Yo>st;W4 if(!kv[u])st.Z2 u);X6!st.Xw Uz=st.back();st.pop_back();p5.Z2 u)I U2)if(--kv[v]Jt)st.Z2 v)W7 qS=(N+63)/64;kt=qS;Zl<Zm>w4(Qw)N*qS,0),c2(Qw)N*qS,0)I Ht[i]I U2){w4[Qw)u*qS+v/64]|=Jf(v%64)I Km)w4[Qw)u*qS+w]|=w4[Qw)v*qS+w];}}Y9 P v=p5[i]I u:ks[v]){c2[Qw)v*qS+u/64]|=Jf(u%64)I Km)c2[Qw)v*qS+w]|=c2[Qw)u*qS+w];}}ku=c2;kl=w4;W yr=[&](T Zl<Zm>&bs,J4){Yo>vn;F Km){Zm x=bs[Qw)u*qS+w];X6 x P b=Vw(x);vn.Z2 w*64+b);x&=x-1;}}U vn;}I round=0;round<4;round++){Ye js=Zo F Ht[i];Yo>d=yr(w4,u)X d.Xw)B Yo>hs;F v:d)hs.Z2 U1);sort(hs.Zy,hs.W8)R qk=Wc Vz k=0;k<hs Y6 Vu qk=E qk,hs[k]-Vi(Vk)Je qk<Wc){Wc=qk;js=true;}}Y9 P v=p5[i];Yo>a=yr(c2,v)X a.Xw)B Yo>ls;F u:a)ls.Z2 Qc);sort(ls.rbegin(),ls.rend())R qk=U7 Vz k=0;k<ls Y6 Vu qk=V qk,ls[k]+Vi(Vk)Je qk>U7){U7=qk;js=true;Qq!js)Xa;}}Uy fo(T Zl<Wr>&kw,S q8,Yo>*vn=nullptr){Yo>kv(N,0)I Z3 if(!kw[u])F U2)kv[v]++;Zl<Yo>>uv(N+1);priority_queue<Hn>,Zl<Hn>>,greater<Hn>>>p7;W ys=Y8 v,Jh J U7<=k)p7.push({U1,v});Yp uv[U7].Z2 v);}I Z3 if(!kw[u]&&kv[u]Jt)ys(u,q8)I k=q8;k<N Vu{F v:uv[k])p7.push({U1,v});uv[k]Uf X p7.Xw)O W[h,v]=p7.Q2();p7.pop(Je h<k)O if(vn)vn->Z2 v)I w:xt[v])if(--kv[w]Jt)ys(w,Vk);}Yc}J8 w5,class d4>M Yo>v2(w5 kx,d4 d5){Yo>ky(N),bl(N),vr;Zl<Wr>kw(N)I Vj++v){ky[v]=ks[v]Y6;++bl[U1];}Wd<N;++k P qm=0,w6=k Zg;w6<N;++w6){qm+=bl[w6]X qm>=w6-Vk)Xa W7 qk=-1,zo=k?vr.back():-1;Y zk=Yi I Vj++v J kw[v]||ky[v]||U7>k||U1>w6||U1<k U5 x=kx(zo,v)X x>zk){qk=v;zk=x;Qq qk<0)U{};vr.Z2 qk);kw[qk]=1;--bl[hi[qk]]I v:xt[qk])--ky[v];d5(qk);}U vr;}M Yo>kz(T function<Y(S,S)>&kx){U
v2(kx,[]Vi{});}M Yo>v3(U9&fp){Yo>p8(N)I Z5 p8[fp[k]]=k;U kz(Y8,Ki-Q5)p8[v];});}Xc v4=Uk;Q4 sj Yw{U sv(Kv-0.002*v4*rv(Kv;}Xc uw(Ki qR[v]Jt?1e18:Q5)x5[v]/Q5)qR[v];}HX M Zj qd Q6;Zx rg{S v;rg(ll x=0):v(S(x)){}operator ll()Q9 v;}Hh qc{Yo>p,q4;rg PO[Ku,PP[Ku;Zj zp Xl={};ll zb=0,Gi=0,Ei=Wt G=0,qH=0,qn=Uk;Zz k2(){G=(Qm;qn=(jq+G>=Uk)?(Uk/(jq+G)):2.0 Wu xv(U9&rh){p=rh;q4.Xq N,0);U8;zb=jr(p);yp(p,Gi,Ei);k2()Wu ze(S a,S c){Ut<=c Vu{q4[Ue]=k;PO[X9=PO[k]+qR[Ue];PP[X9=PP[k]+x5[Ue];}Yk=V a-1,0);k<=c Vu ux(k)Wu ux(Jh Uz=Ue;zp[u]=Vk<N?qd[u][p[X9]:0 Jv qD()Q9 wm(G)-Q5)zb*qv-0.002*qH W7 at(Jh)Q9(k<0||k>=N)?-1:Ue;}Hh qx{S xh=0,Kn,v5=0,v6=0,j=0;ll dC=0;};J5 xl(Yb,Qy P Yv=X8;S pa=Xm(a-1),x1=Z[a],xb=Z[b-1],y1=Z[b],yc=Hi],nc=Xm(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wq)+(n2&qQ)+(n3&qQ))-K4&qQ)Jg Qn);ll OA=Wo,PA=Wp,OB=Yg[c+1]Wz[b],PB=Yl[c+1]W5[b];V2=OB*PA-OA*PB;}Vx ql(J0=c-b+1;if(d6<=d7){Ut<b Vu F y:xt[Xi]P q=Ym[y]X q>=b&&q<=c)O}}Yp{Yk=b;k<=c Vu F x:ks[Xi]P q=Ym[x]X q>=a&&q<b)O}}Yc}Vx vp(J0=c-b+1;Ut<b Vu Ji+d7>hi[Xi])O Yk=b;k<=c Vu Ji-d6<lo[Xi])O U ql(Va;}J5 uy(Ya P*p=Z.Ve+Vf,x=V3-Vf,y=Ud-V3,t Q X x<y){Zw t,p,Vc*x)W6(p,p+x,Vc*y);Zw p+y,t,Vc*x)U6{Zw t,p+x,Vc*y)W6(p+y,p,Vc*x);Zw p,t,Vc*y);}Jy}J5 wo(Yb,Qy Qj;S Wg],a=Xm(p1-1),b=Z[p1+1],c=Z[p2-1],d=Xm(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wq)+(n2&qQ)+(n3&qQ)+(n4&qQ))-K4&qQ)+(o4&qQ)Jg Xz+(n4 Qn+(o4 Xz);ll OM=Yg[p2]Wz[p1+1],PM=Yl[p2]W5[p1+1];V2=(qR[y]-qR[x])*PM+qR[y]*x5[x]+OM*x5[x]-qR[x]*x5[y]-OM*x5[y];}Vx xw(Z9 Qj,Wg]I z:xt[x]P q=Ym[z]X q>p1&&q<=p2)O}F z:ks[y]P q=Ym[z]X q>=p1&&q<p2)O}Yc}Vx v7(Z9 Qj,Wg]X hi[x]<p2||lo[y]>p1)O U xw(Va;}J5 wp(Ya){Ub(Z[Vf],Z[X8]);Jy}Y1 S p9(RNG&zl J N<=1)U 1;Zm r=Vt;Zj ri=Qx(r V1,rj=Qx r;S lim=(rj<3435973837u)?E Uc,12):(Uc)Up 1+Vi(((Zm)ri*Qx lim)V1;}Q3<Yo>>q7;M Yo>v8,jc;Xc v9 Q,vo Q,qo Q6,jd,uz,k3;Xd q6;Xc bn Q6,c3;M ll d8 Q6;Xd d9 Q,w7 Q;Xh u0(){W4{S l=0,n=0;ll a Q;F Vj v++)if(u!=v J w2(Ja||U1<=Qc)++l;Xy!w2(v,u)&&U7<Wc)a Kw=qR[v]*x5[u]-qR[u]*x5[v];}sort(a,a+n);ll*p=d8[u];p[l]=0;Wd<n;++k)p[l+X9=p[l+k]+a[k]R x=d9[u]=V l,Qc),y=w7[u]=E l+n,Wc);ll z6=*min_element(p+x,p+y+1)I k=x;k<=y Vu Ue-=z6;}W4 F Vj v Q7 l=V d9[u],d9[v]-1),r=E w7[u],w7[v]-1)X l>r){bn[Vn=1e5;B}W f=Y8 k){U d8[u][k]+d8[v][X9;};X6 l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yp r=m;}bn[Vn=qv*f(l);}}Xh jh(Y t){jd=.72;uz=.55;k3=.48;q6=4;F u=0;u<N;++u)F Vj++v)qo[Vn=p6(Ja?sv(Ja*t-He*rv(Ja-c3*bn[Vn:-1e9;Ho<q6;K1,Xt=qk;F Z0++j Ws q=zi%2?qo[j]Hx[j]X q>qk)Xt=qk,qk=q;Xy q>Xt)Xt=q C qk<-10)qk=0;if(Xt<-10)Xt=qk;Y&x=zi%2?vo[i]:v9[i];x=.55*x+.45*(uz*Xt+(1-uz)*qk);}}}Xh jt(Yb){Ho<2;K1;F Z0++j J Ym[zi%2?i:j]==1+Ym[zi%2?j:i]U5 q=zi%2?qo[j]Hx[j];qk=V q,qk)C qk<-10 U5&x=zi%2?vo[i]:v9[i];x=(x+qk)*.5;}}}Xh zz(){q7.Xq N,{}Vr++a J9&x9=q7[a]I b=0;b<N;++b)if(p6(Kv)x9.Z2 b)R qm=E 24,S(x9 Y6));partial_sort(x9.Zy,x9.Zy+qm,x9.W8,Y8 x,S y){U qo[a][x]-jd*vo[x]>qo[a][y]-jd*vo[y];});x9.Xb(qm);}v8.Xq(Zn)N*24,0);jc.Xq N,0 Vr++a){jc[a]=Vi q7[a]Y6;Hf(q7[a].Zy,q7[a].W8,v8.Zy+Qw)a*24);}}Zx ua{S qr Q[16];D Wr c4 Q[16][16],x6 Q[16];Zz vs(){Y9)Qf<qm;j Q7 n=0;Wd<qm Vu if(qr[i][k]>=0&&qr[i][k]!=qr[Vo)c4[Vo Kw=k;x6[Vo=n;}}S ub(S i,S j,D uc P n=x6[Vo;U n?c4[Vo[(uc*n)>>8]:j W7 qm=0,qj=Wt km[16]{};Zz nb(Yb,Y k4 J qm==16 P bo=0,nd=-1,w8=Jj rn[16]{}V7<Uc;++k J9 x9=qr[Xi]I j=0;j<16;j++)rn[j]+=x9[j]
==Z[X9;}Z7<16;i++J rn[i]>nd)nd=rn[i],bo=i;if(km[i]<km[w8])w8=i;}qj=nd*10>=N*9?bo:w8;if(k4<km[qj])U;}km[qj]=k4;Qh)qr[Vg]][qj]=Xm(i+1);qj=(qj+1)&15;qm=E qm+1,16);vs();}};M ua qg;Xd za Q,zf Q;Xd ud Q,ji Q,na;Xd c5,pd;Xc c6,yt;Xh ka(V4&zl J N<4)U;Xc ev Q,w9 Q;Z7+1<N;++i P a=Vg],b=Vg+1];ev[i]=sv(Kv Vd(Kv R mc Ys j=0;j<Xn;j++)mc+=qg.qr[a][j]==b;ud[a]=mc;ev[i]+=c6*(.001+40*s.qn)*mc/16.;w9[i]=ev[i];}na=0;ud[Z.back()]J6 if(ud[j]<c5)ji[na++]=j;S c7=((Uc)*58)/100;X1(w9,w9+c7,w9+(Uc))H thr=w9[c7]R q8=0;Qh J i+1==N||ev[i]<thr||i-q8+1>=16||!Vm(16)){Yk=q8;k<=i;++k){za[Xi]=i-Vk;zf[Xi]=k-q8+1;}q8=i+1;}}}Xd pe Q,z9=0;Xc yu Q;Xh k5(Yb){M pair<Y,S>xp Q;S n=0;Yk=0;Vk<N;++k P a=Xi,b=Z[X9 H v=sv(Kv Vd(Kv;xp Kw={v-V v,yu[a])-k3*vo[b],a};}z9=V 1,E n,N/10));X1(xp,xp+z9-1,xp+n);Z7<z9;++i)pe[i]=xp[i].Xt;}Uy kn(V4&zl,Qy,D qe=0){Zm r0=Vt;Zj b0=Qx(r0 V1,b1=Qx r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)P x=Vi(((Zm)b1*Qx N)V1,y;{Yn xb=Ym[pe[((b1 W1)*Qx z9)W1]],sm=-Vi((z9!=0)&((b1&0xFFFFu)<16384u));x=(xb&sm)|(x&~sm);}Yn px=Z[x];T Zj cs=E qe?qe:24u,Qx jc[px]);Zm r1=Vt R pg=0;if(qe Hl&&(r1 V1<1073741824u P v=qg.qr[px][Vm(Xn)U3 y=X5;}Xy!cs||Qx(r1 V1<687194767u)y=Vi(((Zm)Qx r1*Qx N)V1;Yp{Zj k1=1u+Qx(((Zm)Qx r1*cs)V1 R yv=v8[Qw)px*24+Vm(Vi k1)];y=Ym[yv&0xFFFF];pg=yv W1 C Jp)O Zm r2=Vt R ro=(qe||Qx(r2 V1<2576980378u)?E 6,N):N;S kb=1+Vi(((Zm)Qx r2*Qx ro)V1;Q8 lt=x<y;Ye sd=(r2&1ULL)!=0;if(pg&&((r2>>40)&3ULL))sd=(pg==2)X qe&&((r2>>42)&7ULL)<3ULL P rp=sd?za[Z[y]]:zf[px];kb=rp W7 a1=sd?x+1:V 0,x-kb+1),b1p=sd?y:x+1,c1=sd?E Uc,y+kb-1):y-1;S b2=sd?E x,y+kb):V y+1,x-kb+1);V5=0;Vf=lt?a1:y;V3=lt?b1p:b2;X8=lt?c1:x;xl(Va;Yc}if(N>=3&&b1<1073741824u P p1=Vm(N),d=1+p9(zl),p2=p1+d;if(p2>=N)O V5=1;Vf=p1;X8=p2;V3=-1;wo(Va;Yc}Zj rl=Qx(Vt V1 R j8=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)j8=4+Vm(5)R d=p9(zl),i=Vm(N);Q8 fw=(Vt&1ULL)!=0;V5=0;Vf=fw?i:i-d;V3=fw?i+j8:i;X8=fw?i+j8+d-1:i+j8-1;if(Vf<0||V3<=Vf||X8<V3||X8>=N)O xl(Va;Yc}Vx rq(V4&zl,Qy,S ki,S ue){Zm r=Vt R x=Vm(N),y X(r&7)<2&&z9)x=Ym[pe[Vm(z9)]]R u=Z[x]X(r&24)&&Kx)y=Ym[v8[24*u+Vm(1+Vm(E 12,Kx)))]Xv];Xy(r&Ju Hl P v=X4[Vm(Xn)U3 y=X5 U6 y=Vm(N)X Jp)Wh a=E x+1,y),c=V x+1,y)R p=1+Vm(ki),q=1+Vm(ki)X(r&192)Jt)p=za[Z[y]],q=zf[u]X((r>>12)&15)<(D)ue)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U6 b=a+p,d=c+q;if(a<0||b>=c||d>N)Ko=d-1;m.j=c;W bp=Vp P x=Xm(i-1),y=Xm(j-1),v=Xm(i),w=Xm(j)Hy(y,w),t=sr(x,w),z=Hz);};bp(a,c);bp(b,d);V2=(Yg[d]Wz[b])*(Yl[c]W5[a])-(Yl[d]W5[b])*(Yg[c]Wz[a]);Yc}Vx uf(Z9 Ql;Ut<b Vu F v:xt[Xi])if(X5>=b&&X5<d)O Yk=c;k<d Vu F v:ks[Xi])if(X5>=b&&X5<c)O Yc}Vx md(Z9 Ql;Ut<b Vu Ji+d-b>hi[Xi])O Yk=c;k<d Vu Ji+a-c<lo[Xi])Wh xq=d-c-(b-a)X xq)Yk=b;k<c Vu Ji+xq<lo[Xi]||k+xq>hi[Xi])O U uf(Va;}Xh wq(Ya Ql;S ug Q;W p=Z.Ve;Hf(p+a,p+b,ug);Hf(p+c,p+d,Kk)W6(p+a+(d-c),p+b,(c-b)*Vc);Hf(ug,Kk,p+d-(b-a));Hf(Kk,Kk+(d-c),p+a);s.ze(a,d-1);}Vx ph(Z9){U V5==2?md(Va:V5==0?vp(Va:v7(Va;}J5 kc(Ya J V5==2)wq(Va;Xy V5==0)uy(Va;Yp wp(Va;Uq);}Q4 kd(Z9,S me,Y qf=Uk J me==0)U-Q5)V2*qv;X3 v=wn(s.G,s.qn,Q5)m.v5*0.001)-qf*Q5)V2*qv-Q5)Qz*2e-6;U(Wa+V2>qP&&V2>0)?Yi:v;}Xc u1(V4&zl,S me Ws vt=Jj ne Ys it=0;it<4000&&ne<600;it++){qx m X!kn(Qg)U5 d=kd(s,m,me)X d<0&&isfinite(d)){vt+=-d;ne++;}}U ne?(vt/ne)/0.9:1e-6;}M qc ju;Xc ke=Yi;Xh qp(Yb J Wa>qP)U;Y f=s.qD(Je f>ke){ke=f;ju=s;}}Zx qb{J7 qw=1000000;Ye z7=Zo S qy=0,q0 Q={},qO[Ku,zj Q;Yt)Xs fs[528]{},ft[528]{},qo[528]{};Zz nf
(Yb){Wd<N;++k P&w=zj[Xi];w=Xr w+(qO[k]?2:-1),4,20);}xv(s)V7<N;++k)q0[X9=q0[k]+qO[k];qy=q0[N];}Xd qt(S v,Jh){U V{0,U7-k,k-U1})Wu ko(Yb,Jh P v=Xi;fs[k]=U7-k;ft[k]=k-U1;qo[k]=zj[v];qO[k]=qo[k]*qt(v,k)Wu xv(Yb){Wd<N;++k)ko(s,k)W7 zg(T Qy)Q9 qy?q0[Ud]-q0[Vf]:0 W7 u2 Y0,S e)T{M T VH id=V8,7,8,9,10,11,12,13,14,15};VH vt{},sn{}J3 u3=[](T Xs*p)AL{VH K6}I r=0;r<2;r++){T X2 sh=r?a-b:e-b;Yn to=r?e:b;F i=r?b:a;i<to;i+=16){VH x=u3(fs+i)-sh,y=u3(ft+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<X2(to-i);sn|=d>8;vt+=d*u3(qo+i)C!ng(sn))U qw C ng(vt))U 0;VI t=(W2 vt<<16 W1)+(W2 vt W1)Up t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=X2 __attribute__((__vector_size__(16)));J8 u4>Ye fu(S xa,S to,S sh,S&q2,u4&xx)T{if(xa>to)Yc S i=xa;M T qF id=V8,7};qF vt{},ni{}J3 u3=[](T Xs*p){qF K6}Zg;i<=to;i+=8){qF x=u3(fs+i)-X2(sh),y=u3(ft+i)+X2(sh);qF d=x>y?x:y;d=d>ni?d:ni;if(i+7>to)d&=id<=X2(to-i);qF jv=d>X2(8)X __builtin_memcmp(&jv,&ni,Yx jv))O vt+=d*u3(qo+i);}q2+=vt[0]+vt[1]+vt[2]+vt[3]+vt[4]+vt[5]+vt[6]+vt[7]Up!xx(q2);}J8 u4>S xd(Z9,S k6,u4 xx)T{if(z7)U 0;T Yd=X8;if(V5==2 P j=m.j,d=c+1,z=-k6 X!fu(a,b-1,d-b,z,xx)||!fu(j,c,a-j,z,xx)||!fu(b,j-1,d-j-b+a,z,xx))U qw;U z C V5 P Vb[c],u=qt(x,c),v=qt(y,a)X V Ja>8)U qw;U qo[a]*u+qo[c]*v-qO[a]-qO[c]C ft[a]+c-b+1>8||fs[b]+b-a>8)U qw;Yn z=u2(a,b,c+1)Up z==qw?z:z-k6 Wu jj(Z9,S q2 J z7)U;Yn bq=qy;qy+=q2;Yn a=Vf,c=X8;if(V5==1){ko(s,a);ko(s,c)U6 Ut<=c;++k)ko(s,k)X qy){Yk=bq?a:0;k<=(bq?c:Uc);++k)q0[X9=q0[k]+qO[k]X bq&&q2)Yk=c+2;k<=N Vu q0[k]+=q2;}}};Xc c8;M X3 uh=0.253,c9=1.29,u5=1.16;M X3 rt=2.4;Xh mf(Yb,J4 P i=Wm,qm=Wt r=1./(Un)H xp[24],z2=0.002+100.0*s.qn;S*x9=v8.Ve+24*u;F v:q7[u]P j=X5,p=Xm(j-1)H ux=sv(Ja Vd(Ja,ru=sv(p,v)Vd(p,v)R dv=V6(v,i+(i<j)),du=V6(u,j-(i<j));ll ez,e0;if(i<j){ll om=Yg[j]Wz[i+1],pm=Yl[j]W5[i+1];ez=qR[v]*pm-x5[v]*om;e0=om*x5[u]-pm*qR[u]U6{ll om1=Yg[i+1]Wz[j+1],pm1=Yl[i+1]W5[j+1],om2=Yg[i]Wz[j],pm2=Yl[i]W5[j];ez=om1*x5[v]-pm1*qR[v];e0=qR[u]*pm2-x5[u]*om2 Jv ga=z2*E 0.5,0.06*dv)+Xr 0.65*Y(ez)Hs)H gb=z2*E 0.5,0.06*du)+Xr 0.65*Y(e0)Hs)R yv=((ga<=gb?2:1)<<16)|v;Y yw=p<0?0:ru-v9[p]H zk=ux-c8*bn[Vn-k3*yw-(1-k3)*vo[v]*jd-E ga,gb)-z2*(0.25*abs(i-j)/N)X p>=0)zk-=yt*z2*(ud[p]/16.0)X v==q7[u].front())zk+=.35*z2;Y z=ux*r,so=z-(vo[v]+v9[u])*r,di=abs(i+1-j),rx=r*bn[Vn H pu=e0*(r*qv),pv=ez*(r*qv)H k7=Xr E pu+.1*du,pv+.1*dv),-1.,3.)H xs=.29*E 8.,.2*E du,dv))-.74*Jk.2*du)-.54*Jk.2*dv)H xy=1.9*z+3.02*so-1.16*V 0.,so)-1.18*yw*r-1.37*Jk rx);xy+=xs-.4*E 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q7[u].front());xy-=c9*(p>=0?ud[p]/16.:0.);xy-=u5*(.39*Xr pu,-1.,3.)+.25*Xr pv,-1.,3.)-.24*Xr E pu,pv),-1.,2.)+.71*k7+.51*Xr k7,0.,2.));zk=(1.-uh)*zk*(r*4.9)+uh*xy-rt*(i+1==j)R k=qm++;X6 k&&xp[k-1]<zk){xp[k]=xp[k-1];x9[k]=x9[k-1];--k;}xp[k]=zk;x9[k]=yv;}}Xc jw(Yb Ws vt=Hd;F Vj++v)vt+=abs(Y(qR[v])*Yl[N]-Y(x5[v])*Yg[N])*qv;U Xr 0.003*N/(vt+0.1),0.45,4.0);}Xd k8 Q[32],mg[25][32];Xh mh(J4,D sh P cs=E sh,(D)Kx);Z7<32;++i P h=mg[cs][i];k8[u][i]=cs?v8[u*24+h]:u;}}Xh mi(D sh){Z7<=N;Uv qd[i][N]=qd[N][i]=0;Yk=1;k<=24;++k Ws gc=0,g=Jj j Ys i=1;i<=k;++i)g+=Uk/i;Z7<k;++i){gc+=g/k;g-=Uk/(i+1);X6 j<32&&(j+.5)<32*gc)mg[k][j++]=i;}}F u=0;u<N;++u){mh(u,sh)I Vj++v)qd[Vn=(sr(Ja&Xk+((sr(Ja Xz<<19);}}Xd mj=2,ry=6,ml=3;Vx gf(V4&zl,Qy){Zm r=Vt R u=U0 Zm(Zj(r))*N)V1 X S(r>>Kp(r W1 Xv)*na)W1];Xy(r&3)Jt&&z9)u=pe[((r W1 Xv)*z9)W1]R id=0,x=Wm,e=k8[u][(r>>35)&31]R v=e Xv;if(U0 r>>47)&7)<mj Hl)
{id=((r>>56)*Xn)>>8;v=X4[id]X v<0||Xm(x+1)==v){id=qg.ub(u,id,(r>>4)&255);v=X4[id U3}e=v W7 y=X5 X Jp)O Ye xz=x<y;Ye q9=((e W1)&&((r>>40)&3))?Ye(e Xz:Ye(r>>42&1)R kb=1+U0(r>>50 Xv)*ry)>>14)X U0 r>>43)&7)<ml)kb=q9?za[v]:zf[u];{if(q9?(x+S(xz)<U7-8||x+S(xz)>U1+8):(y-S(xz)<Qc-8||y-S(xz)>Wc+8))O}if(!(e W1)&&mj>S(r>>47&7)Hl P br=id;kb=1;if(q9){X6 y+kb<N&&qg.qr[Z[y+kb-1]][br]==Z[y+kb])++kb U6{X6 x>=kb&&qg.qr[Z[x-kb]][br]==Z[x+1-kb])++kb;}}S z=q9?y+kb:x+1-kb;S a=Vf=xz?E x+1,V 0,z)):y;S b=V3=xz?(q9?y:x+1):E x,V y+1,z))R c=xz?V y,E N,z)):x+1;X8=c-1;S i=a?Z[a-Ke,j=Z[b-1],k=Hi-1],A=Z[a],qO=Z[b],qN=c==N?N:Hi];Zj g=qd[i][qO]+qd[j][qN]+qd[k][A],h=Vh[i]+Vh[j]+Vh[k];m.v5=S(g&Yu-S(h&Yu;Qz=S(g Wb-S(h Wb;V2=(Yg[c]Wz[b])*(Wp)-(Yl[c]W5[b])*(Wo);Yc}Xd kq Q[6],xc Q,gg;Xc gh,x7;M Xs je Q6;Y1 S k9(Yb,S a,S c Uz=Z[a-1],v=Hi-1],Vb[c]Up je[u][y]+je[v][x]-je[u][x]-je[v][y];}Xh ui(Yb,J4 P a=Wm+1,n=0,k[6]X a<N)F z=0;z<Kx;z Q7 b=Ym[v8[24*u+z]Xv]R d=abs(b-a)X!b||d<2 Ua v=Z[b-1],Vb[b]R A=V6(x,b)+V6(y,a)R qP=V6(u,b-1)+V6(v,a-1)R g=k9(s,Kv-S(gh*28000*Q5(d)/N+.16*E 9,E A,qP)))Je n>=6&&g<=k[5]Ua t=E n,5);X6 t&&k[t-1]<g)k[t]=k[t-1],kq[u][t]=kq[u][t-1],--t;k[t]=g;kq[u][t]=y;n=E 6,n+1);}xc[u]=n;}Vx gi(V4&r,Qy,S ki,S ue Uz=Xe(N),x=Wm+1 X!xc[u]||x>=N)Wh y=Ym[kq[u][Xe(1+Xe(xc[u]))]]X x>y)Ub(x,y)X!x||x+1>=y)Wh Kn,d=Wt qk=-1e99;Qf<gg;j++){Zm w=Uw R i=1+U0(w V1*ki)V1 R k=(w&15)<(D)ue?i:1+U0(w>>8 Xv)*ki)W1)R A=x-(w&16?i:0),qN=y-(w&16?k:0),qP=A+i,qO=qN+k X!A||A<0||qP>=qN||qO>=N Ua f=w&16?k9(s,A,qN):k9(s,qP,qO);ll zb=(Yg[qO]Wz[qP])*(Yl[qN]W5[A])-(Yl[qO]W5[qP])*(Yg[qN]Wz[A])H q=f-zb*x7;if(q>qk)qk=q,a=A,b=qP,c=qN,d=qO,V2=zb C!a)Ko=d-1;m.j=c;W ja=Vp P x=Ky,y=Z[j-1],v=Vg],w=Z[j]Hy(y,w),t=sr(x,w),z=Hz);};ja(a,c);ja(b,d);Yc}Xc va[4096];Xd mm,mo;Vx fan(V4&r,Qy,Xu gj,Y&zm){Zm a=Uw,b=Uw R u=U0 Zm(Zj(a))*N)V1 X S(a>>Kp(a W1 Xv)*na)W1];Xy!(a&3)&&z9)u=pe[((a W1 Xv)*z9)W1]R i=Wm+1,e=k8[u][a>>35&31],v=e Xv;if(S(a>>46&7)<mj Hl){v=X4[(a>>56)*Xn>>8 U3 e=v W7 j=X5 X i==j||i-1==j)O Ye q9=e W1&&(a>>40&3)?Ye(e Xz:Ye(a>>42&1)X q9?V6(v,i-(i>j))>8:V6(u,j-(i<=j))>8)Wh x=i==N?N:Vg],y=!j?N:Z[j-1];ll q=Yg[j]Wz[i],p=Yl[j]W5[i]H qK=qv*qf*p,qJ=qv*qf*q;S kb=S(a>>43&7)<ml?(q9?za[v]:zf[u]):1+U0(a>>50)*mo)>>14)R mn=i<j?(q9?j+1:0):j+1,mx=i<j?(q9?N:i-1):i-1;if(mn>mx)Wh k=q9?E mx,j+kb):V mn,i-kb);Zj l=qd[Vn,h=Vh[u]+Vh[y];X3 z2=We;Y th=1/z3,qk=Jj mp=-1;Qd;t<mm;t Q7 w=k+(q9?t:-t)X w>mx||w<mn)w=q9?mn+t-1:mx-t+1;if(w<mn||w>mx)Xa;S o=w?Z[w-Ke,d=w<N?Z[w]:N;Zj ge=l+qd[y][d]+qd[o][x],k6=h+Vh[o]R dg=S(ge&Yu-S(k6&Yu,dr=S(ge Wb-S(k6 Wb H z8=va[b&4095]*th;Y z=gj+dg*z2-dr*2e-6-(Yg[w]Wz Qe*qK+(Yl[w]W5 Qe*qJ+z8;if(z>qk){qk=z;zm=z8;mp=w;m.v5=dg;Qz=dr;Xa;}b>>=12 C mp<0)O k=mp;Vf=E{i,j,k});X8=V{i,j,k})-1;V3=i+j+k-Vf-X8-1;V2=(Yg[k]Wz Qe*p-(Yl[k]W5 Qe*q;Yc}Xd uj,pk;Uy rz(Ya,qb&w,Y z8,Kj,RNG&r P Yv=Ud;Ye zt=b-a<c-b;if(E b-a,c-b)>4||c-a<3)O Zm wr[8]={}J3&x9=zt?kl:ku;W ja=Y8 v J9*p=&x9[kt*v]I z=0;z<kt;z++)wr[z]|=p[z];}R l=zt?b:a,h=zt?c:b;Yk=zt?a:b;k<(zt?b:c)Vu ja(Xi)R p Q,t Q,n=0,f=0;Ye mr=pk&&Xe(16)<pk;S kf=-1;F d=0;d<h-l;d Q7 k=zt?l+d:h-d-1,x=Xi;Ye ms=wr[x>>6]>>(x&63)&1 X!ms&&mr&&k==kf){ms=true;ja(x)C ms J n>=uj)O t Kw=x;if(mr&&((zt?za[x]:zf[x])>1))kf=k+(zt?1:-1)U6 p[a+f++]=x C!n||!f)O if(zt){Hf(Z.Zy+a,Z.Zy+b,p+a+f);Hf(t,t+n,p+c-n)U6{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hf(Z.Zy+b,Z.Zy+c,p+a+n)W7 dg=0,de=0,xd=-Jx,u=Xm(a
-1),v=u;ll po=Yg[a],dc Ys i=a;i<=c;i Q7 x=i==c?Xm(c):p[i],y=Xm(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xk-S(k&Xk;de+=S(j Xz-S(k Xz;u=x;v=y;if(i==c)Xa;S d=V6(x,i)X d>8)O xd+=d*w.zj[x];dc+=(po-Yg[Ym[x]])*x5[x];po+=qR[x]C Wa+dc>qP||dg*Xo-de*2e-6-qf*dc*qv+z8<=qa*xd)O Hf(p+a,p+c,Z.Zy+a);s.ze(a,c-1);Wa+=dc;s.Gi+=dg;s.Ei+=de;s.k2();w.jj(s,m,xd);Yc}Xc yx[65536],bt,vu;Xd gk,bu;Uy mt(V4&r,Qy,Xu qa,Y&zm P a=(z9&&Xe(4)Jt)?(Ym[Qs]+1)%N:Xe(N)R j8=E N-a,Xe(16)<bu?za[Z[a]]:1+Xe(gk))R b=a+j8,Vb[b-1],fi=0,fj=N-j8;F i=a;i<b;i++Uz=Vg];fi=V fi,Qc-i+a);fj=E fj,Wc-i+a)I v:ks[u])if(X5<a)fi=V fi,X5+1)I U2)if(X5>=b)fj=E fj,X5-j8)C fi>fj)Wh l=Xm(a-1),h=Xm(b)J3 zk=Vp){Zj z=sr(Kz Up S(z&Xk*We-S(z Xz*2.e-6;}H jd=Ka*(Wp),bv=Ka*(Wo)H c0=zk(l,x)+zk(y,h)-zk(l,h)-jd*Yg[a]+bv*Yl[a];D r3=Uw Xv;Y qM=bt/z3,ss=Jj q4=-1;Y qk=c0+qM*vu*yx[Uw Xv]-E 2.e-3,qa*8)I k=fi;k<=fj+j8;k++J(k>=a&&k<=b)||(k<a?k:k-j8)<fi||(k<a?k:k-j8)>fj Ua i=Xm(k-1),j=Xm(k)H z=zk(i,x)+zk(y,j)-zk(Kz-jd*Yg[k]+bv*Yl[k]H nx=yx[(r3+k)Xv]*qM;if(z+nx>qk)qk=z+nx,q4=k,ss=nx C q4<0)O Vf=E a,q4);X8=V b,q4)-1;V3=q4<a?a:b;xl(Va;zm=V 0.,ss);Yc}Xd nj,u6 Q[12],nr Q;Xh zq(){F Vj v Q7 n=Wt p8[12]I Z3{if(qo[Vn<-1e6 U5 x=qo[Vn-jd*v9[u]R t=E 11,n)X n==12&&x<=p8[11])B X6 t&&x>p8[t-1])p8[t]=p8[t-1],u6[v][t]=u6[v][t-1],t--;p8[t]=x;u6[v][t]=u;n=E 12,n+1);}nr[v]=n;}}Xd vb;Xc jk,zw,vc;Xc yy,mv,mw,z4;M array<ll,3>my[24];Xd q3;Xd nk,vd;Xc yz;Xd fv Q6;Xd bw,mz;J8 qM,class qF>AL J5 sp(qM*A,S x,S y,S W3,S Xt){qM t[528];Yn n=x+y,qS=32/Yx(qM)J3 zm=[](qM*to,T qM*xa,S n,qM ja)AL{S i=0;qF v Zg;i+qS<=n;i+=qS){Zw&v,xa+i,Ju;v+=ja;Zw to+i,&v,32)C i<n J n>=qS){Zw&v,xa+n-qS,Ju;v+=ja;Zw to+n-qS,&v,32)U6 for(;i<n;Uv to[i]=xa[i]+ja;}};zm(t,A,n,0);zm(A,t+x,y,W3);zm(A+y,t,x,Xt);}J5 uk(Hq Qy,S q2 J w.z7){kc(Va;U;}Yn a=Vf,x=V3-a,y=Ud-V3,n=x+y,e=a+n,q=E x,y)R*p=Z.Ve X q<=4){M Wi id=V8,7};M T VS is=V8,7};Q8 up=x<=y;Yn l=n-q,xa=up?q:-q,W3=up?0:q,cu=a+(up?l:0),r4=up?a:V3;Yn dO=up?S(Yg[a]Wz[V3]):S(Yg[e]Wz[V3]),dP=up?S(Yl[a]W5[V3]):S(Yl[e]W5[V3])R wt[4]V7<q Vu wt[k]=p[r4+k]R*T TO=(S*)Yg+1,*T TP=(S*)Yl+1;W xq=Y8 o)AL{Yn k=a+W3+o;Wi in=id<l-o;T VS is2=is<X2(l-o)J3 nl=Y8*A,S ja)AL{VI v,w;Zw&v,A+k+xa,Ju;Zw&w,A+k,Ju;v=in?v+ja:w;Zw A+k,&v,Ju;}J3 nm=[&](Xs*A,S ja)AL{VS v,w;Zw&v,A+k+xa,16);Zw&w,A+k,16);v=is2?v+X2(ja):w;Zw A+k,&v,16)Up v;};nl(p,0);nl(TO,dO);nl(TP,dP);nm(w.fs,xa);nm(w.ft,-xa);nm(w.qo,0);}X up)F o=0;o<l;o+=8)xq(o);Yp F o=(l-1)&~7;o>=0;o-=8)xq(o)R uo=TO[cu-1],up2=TP[cu-1]V7<q Vu{Yn v=wt[k],z=cu+k;T W&f=yq[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fs[z]=f.e-z;w.ft[z]=z-f.l;w.qo[z]=w.zj[v];}Ut<e Vu Ym[Ue]=k U6{S*z=p+a,t Q X x<y){Zw t,z,Vc*x)W6(z,z+x,Vc*y);Zw z+y,t,Vc*x)U6{Zw t,z+x,Vc*y)W6(z+y,z,Vc*x);Zw z,t,Vc*y);}ll o=Yg[a],r=Yl[a]I k=a;k<e;k Q7 v=Ue;W&z=yq[v];X5=k;Yg[X9=o+=z.o;Yl[X9=r+=z.p;w.fs[k]=z.e-k;w.ft[k]=k-z.l;w.qo[k]=w.zj[v];}}S bq=Hj;Hj+=q2;if(bq||Hj P q8=bq?Jl[a]:0;Ut<e;k+=8){VS u,v,c;Zw&u,w.fs+k,16);Zw&v,w.ft+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yq(u,VI);Zw w.qO+k,&d,Ju;}Ut<e Vu Jl[X9=q8+=w.qO[k]X Hj J!bq)fill(Jl+1,Jl+a+1,0)X!bq)fill(Jl+e+1,Jl+N+1,q8);Xy q2)Yk=e+1;k<=N Vu Jl[k]+=q2;Qq Vf)s.ux(Vf-1);s.ux(Vf+y-1);s.ux(X8);Uq);}Zx vv{S u7 Q[16],qj=0;Ye ji=Zo Zz xn(){W4 fill_n(u7[u],16,-1)I Z3 Qd;t<Xn;t Q7 v=X4[t]X v>=0)u7[v][t]=u;}}Zx nn{S i,j,k;}R gl(Yb,S g,nn*r5,S cv J!ji||Xn<4)U 0;Yn u=Z[g-1],v=Z[g]R m=0,l=0,r=0,k6[4],vn[4],t=qj;W np=Vp,Jh J i<j?
(k<i||k>j):(k>j&&k<i))r5[m++]={i,j,k};}X++qj>=Xn)qj=0;W ja=Vp,S t P a=Ky,b=Z[j]R h=i-1,k=j+1;h=V 0,i-zf[a]),k=E N,j+za[b]);np(i,j,k);np(i,j,h);};constexpr S wu=2;F z=0;z<Xn;z++){t=(t+1==Xn?0:t+1)R a=u7[v][t],b=X4[t]X a==u||b==v Ua i=a==-1?-1:Ym[a]+1,j=b==-1?-1:Ym[b]X i==-1&&j==-1)B Ye p=l<wu&&a!=-1&&i!=g+1,q=r<wu&&b!=-1&&j+1!=g;F x=0;x<l;x++)if(k6[x]==a)p=Zo F x=0;x<r;x++)if(vn[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)np(g,j,i)X p){k6[l++]=a;ja(i,g,t)C q){vn[r++]=b;ja(g,j,t)C l>=wu&&r>=wu)Xa;}U m;}}xe;Zx Tide{S at=2048,gm[32768]R xn(ll c,ll g,ll e)T{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Ye m0(Z9,Y jx)Q9 at-gm[xn(Wa+V2,s.Gi+m.v5,s.Ei+Qz)]<=32 Wu x0(Yb){gm[xn(Wa,s.Gi,s.Ei)]=++at;}}ve;Xd vf[24][3],bx[24][3];Zx r6{Y zh=0,u8=0,jy,kg,jz,z6=0,rr[Hg,bb[Hg;L rf[Hg,bf[Hg;Zz xv(){zh=0 Wu jj(Yb,Y q1){jy=Xo;kg=Un H x4 Q;X0(v9,N,rr);X0(vo,N,bb);rr[N]=bb[N]=-1e9;Wd<Uc;k++Uz=Xi,v=Z[X9;D e=Vh[u];x4[k]=v9[u]+vo[v]-(e&Yu*jy+(e Xx W7 x=Uc-V 1,N/Ju;X1(x4,x4+x,x4+Uc)H h=x4[x]+.035*kg X!z6)z6=h;Yp z6+=.22*(h-z6);u8=V.03*kg,z6);zh=.855;zh*=Xr.958-q1,0.,.16)*6.25;jz=.70*kg;F u=0;u<=N;u++)rf[u]=L(rr[u]-u8),bf[u]=L(bb[u]);}Z1 L cw(J4,S v,Zj e)T{Y z=rr[u]+bb[v]-(e&Yu*jy+(e Xx;U L(zh*Xr z-u8,0.,jz));}Z1 Y y4(S x,S y,S z,S A,S qP,S qN,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q9 cw(x,qP,e)+cw(y,qN,f)+cw(z,A,g)-cw(x,A,h)-cw(y,qP,i)-cw(z,qN,j);}Z1 Y ja(Z9)T{if(!zh||V5)U 0.;Yd=X8;S x=a?Z[a-Ke,y=Z[b-1],z=Hi],A=Z[a],qP=Z[b],qN=c+1<N?Hi+Ke;U y4(x,y,z,A,qP,qN,qd[x][qP],qd[y][qN],qd[z][A],Vh[x],Vh[y],Vh[z]);}}zr;Zx bz{Zx Way{X2 a,b;S fx;Hh r7{Way fk[2];};r7 r8 Q6;Zx y5{X2 i,j,x,y;};y5 x0(Z9,S g P l=Vf,c=V3,h=Ud;S zg=g==l?h:g==c?l:c,gn=g==l?c:g==c?h:l;S a=Z[g-1],b=Z[g],x=Xm(zg-1),y=Xm(gn)Up{(X2)a,(X2)b,(X2)x,(X2)y}Wu y6(y5 u J xu)Ub(u.i,u.j),Ub(u.x,u.y)J3&h=r8[u.i][u.j]R n=2;Jh=0;X6 k<n-1&&(h.fk[k].a!=u.x||h.fk[k].b!=u.y))k++Zg;k;k--)h.fk[k]=h.fk[k-1];h.fk[0]={u.x,u.y,ve.at}W7 fy(Yb,S g,vv::nn*cv,S tc P a=Z[g-1],b=Z[g]J3&h=xu?r8[b][a]:r8[a][b]R n=2;F v=0;v<n;v++J9 q=h.fk[v]X!q.fx)Xa;S x=q.a,y=q.b;if(xu)Ub(x,y)R i=x<0?0:Ym[x]+1,j=y<0?N:Ym[y]X i==g||j==g)B W ja=Y8 p,S q,Jh J p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;Ji==q||k==p)U;cv[tc++]={p,q,k};}X j<N)ja(g,j,i);Xy i>0)ja(i,g,j);}U tc;}}kj;Zx Memo{Zx Cell{D xp;S fx;L j2;}gp[65536];D r9(Z9){D x=Z[Vf]*509+Z[V3],y=Z[X8]*509+Z[V3-1];D z=(Xm(Vf-1)+1)*509+Xm(Ud)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gq;Xd jl;Uy kr;J7 gs=5;Uy zx(Hq Qy,Y j2,Kj,S q6 J q6==q3)kr=false,jl=8;D xn=gq.r9(Va;W&m1=gq.gp[xn W1];L nq=j2;if(m1.fx&&m1.xp==xn&&ve.at-m1.fx<1024&&j2<=m1.j2+.024*z4)Wh k6=Jx;my[q6]={Wa,s.Gi,s.Ei}J3 no=[]Vi{O}R v=Jm,m,k6,no)X v==w.qw)O uk(s,w,m,v);j2-=v*qa;S nu[3]={Vf,Vf+Ud-V3,Ud}R g=-1;Y gt=1e5;W y7=Y8 k J k<=0||k>=N)U;S x=Z[k-1],y=Xi;Zj e=Vh[x]H z=(e&Yu*Xo-He*((e Wb*.001)-v9[x]-vo[y]X z<gt)g=k,gt=z;}I t=0;t<3;t Q7 k=nu[t];y7(k);vf[q6][t]=Xm(k-1);bx[q6][t]=Xm(k);}Yk=q6+1;k<=q3 Vu Qf<3;j Q7 x=vf[k][j]X x>=0&&Xm(Ym[x]+1)==bx[k][j])y7(Ym[x]+1)C g>0 Uz=Z[g-1],v=Z[g]R jz=E Kx,mz)R n=E nj,nr[v])H qk=q6?-zw:0.,u9=Wt j3=q6?-zw-mv*z4:0.;Y y8=q6?mw*z4:0.;qx ul,vg;S gu=N,gv=N;Q8 pl=q6&&!kr;Y Xt=qk,kh=0.;S um=jz+n;S m2=um?bw:0;vv::nn x6[64]R tc=xe.gl(s,g,x6,gs);tc=kj.fy(s,g,x6,tc);Yt)Xd ci[136],cj[136],ck[136]R ns=0;Yn*qK=Z.Ve,*qJ=Ym.Ve
;T rg*TO=Yg,*TP=Yl;F t=tc;t--;J9&o=x6[t]X o.i==o.j||o.i==o.j+1)B ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k C m2 P pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],sq[12]I z0=0;z0<um;z0 Q7 z=jz==n?(z0>>1)+((z0&1)?jz:0):z0,i=g,j=g;if(z<jz)j=qJ[v8[u*24+z]Xv];Yp i=qJ[u6[v][z-jz]]+1;Q8 in=i>j;Yn a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;sq[z0]=2*U0 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qd,z=0,kb=1;t<m2;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-kb);ck[ns+1]=E h1[z],k1[z]+kb);ns+=sq[z]X++z==um)z=0,++kb;}}F t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wi qQ=W2{}+524287;Xf sf=Xo,cf=Ka,pf=qa,sc=.72*z4,sl=zr.jy,li=zr.jz,st=zr.zh,rm=j2;Yn*lk=(Yn*)Vh,*jn=(Yn*)qd;W fz=[](VI x)AL{U Yq(x,VF);}J3 m3=[Kq,q-(q>0?W2{}+1:W2{}))Up q==0?W2{}+N:x;}J3 ya=[Kq,q+(q==N))Up q==N?W2{}+N:x;}J3 wv=[&](VI x,VI y,VI e)AL{VF z=(VF)qu(zr.rf,x)+(VF)qu(zr.bf,y)-fz(e&qQ)*sl+fz(W2((VU)e Wb)*2e-6f;z=z>0?z:(VF){}Up z<li?z:(VF){}+li;};Yt)M L y9[136];M D Wr zi[17];{Xf gt=L(j3)-1e-6f;Qd;t<ns;t+=8){Wi qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),e4=qE<qI?qE:qI,hc=qE+qI-e4,qG=e4<K?e4:K,qO=hc>K?hc:K,qN=qE+qI+K-qG-qO;VI ok=(K!=e4)&(K!=hc)&~((qG==Vf)&(qO==Ud)&(qN==nu[1])Je!w.z7)ok&=(f0(w.ft,qG)+qO-qN<=8)&(f0(w.fs,qN)+qN-qG<=8);Wi x1=m3(qE),y1=ya(qE),x2=m3(qI),y2=ya(qI),x3=m3(K),y3=ya(K);Wi f1=qu(jn,x1*505+y2),f2=qu(jn,x2*505+y3),f3=qu(jn,x3*505+y1);Wi l1=qu(lk,x1),l2=qu(lk,x2),l3=qu(lk,x3);T VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wi po=qu(TO,qE),pp=qu(TP,qE);VF m4=rm+fz(W2(A&(VU)qQ)-W2(qC&(VU)qQ))*sf-fz(W2(A Wb-W2(qC Wb)*2e-6f-(fz(qu(TO,K)-po)*fz(qu(TP,qI)-pp)-fz(qu(TP,K)-pp)*fz(qu(TO,qI)-po))*cf;if(Hj)m4+=pf*fz(qu(Jl,qO)-qu(Jl,qG)Je st){ok&=m4+sc>gt;m4+=st*(wv(x1,y2,f1)+wv(x2,y3,f2)+wv(x3,y1,f3)-wv(x1,y1,l1)-wv(x2,y2,l2)-wv(x3,y3,l3));}*Yj(y9+t)=m4;zi[t>>3]=m5(ok&(m4>gt));}}Qd;t<ns;t+=8){for(D f=zi[t>>3];f;f&=f-1 J y9[t+Ul(f)]<=L(j3)-1e-6f)B Yn q=t+Ul(f),i=ci[q],j=cj[q],k=ck[q],a=E Kz,b=V Kz,qG=E a,k),qO=V b,k),qN=a+b+k-qG-qO;Yn xi=i?qK[i-Ke,yi=i<N?qK[i]:N,xj=j?qK[j-Ke,yj=qK[j],xk=k?qK[k-Ke,yk=k<N?qK[k]:N;T ll po=TO[i],pp=TP[i];qx h;h.a=qG;h.b=qN;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vh[xi]+Vh[xj]+Vh[xk];h.v5=S(A&Yu-S(qC&Yu;h.v6=S(A Wb-S(qC Wb H m4=j2+h.v5*Xo-.000002*h.v6-h.dC*Ka;S d=w.zg(h)H b3=0;if(zr.zh J m4+qa*d+.72*z4<=j3)B m4+=b3=zr.y4(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vh[xi],Vh[xj],Vh[xk])C m4+qa*d<=j3 Ua p=Jm,h,d,Y8 z){U m4<=qa*z+j3;}Je p==w.qw||m4<=qa*p+j3 U5 f4=j2+kd(s,h,1,qf)+b3;Y jx=f4-qa*p;if(jx<=j3)B array<ll,3>xp{Wa+h.dC,s.Gi+h.v5,s.Ei+h.v6}R ix=q6;X6 ix<=q3&&my[ix]!=xp)ix++X ix<=q3)B if(jx>0 J ve.m0(s,h,jx)||!ql(s,h))B W b4=kj.x0(s,h,g)X q6&&jl){--jl;if(zx(s,w,h,p*qa,Wx(b4);Yc}}kj.y6(b4);uk(s,w,h,p);Yc}{W nv=Y8 x,S y,Zj e J x==N||y==N)U 0.;Y q=Ww Up q-(e&Yu*Xo+He*((e Wb*.001);}H cv=V{nv(xi,yj,e1),nv(xj,yk,e2),nv(xk,yi,e3)});jx+=E y8,yy*cv)X jx<=(pl?Xt:qk)Ua x=qK[qG],y=qK[qO-1]X nk-fv[x][y]<vd)jx-=yz*z4;if(jx<=(pl?Xt:qk)||!ql(s,h))B if(jx>qk J pl)vg=ul,Xt=qk,kh=u9;qk=jx;ul=h;u9=f4;gu=x;gv=y;}Xy h.a!=ul.a||h.b!=ul.b||h.c!=ul.c){vg=h;Xt=jx;kh=f4;}j3=V j3,(pl?Xt:qk)-y8);}Qq ul.b){bz::y5 fk=kj.x0(s,ul,g)X zx(s,w,ul,u9,Wx(fk);Yc}fv[gu][gv]=nk;if(vg.b&&!kr){kr=true;bz::y5 fk=kj.x0(s,vg,g)X zx(s,w,vg,kh,Wx(fk);Yc}}}}qx nw;nw.a=Vf;nw.c=X8;nw.b=nu[1];nw.dC=-V2;nw.v5=-m.v5;nw.v6=-Qz;uk(s,w,nw,-v);m1={xn,ve.at,nq};O}Zx m6{S ww=0,n Q,zo Q;Zz jj(Yb){++ww;F Z5{J4=Xi,v=Xm(Vk
)X n[u]&&zo[u]==v)n[u]++;Yp n[u]=1,zo[u]=v;}}Y zh Yw Q9 n[a]&&zo[a]==b?Jk Y(n[a])/V ww,1)):0.;}}xm;Zx wa{using b5=Zm;J7 qQ=3841,qL=8192,K=12288,qI=4096;Zx Arc{X2 v,kf;Hh b6{S hd,qr;Y y9;Hh he{b5 xp;S m7;ll yb;b5 e5;Hh Map{he vw[qQ+1]R qm=Jj x9[qL]={};Xs W3[4][qI],qr[4][qQ+1];Zz xv(){qm=0;Uo(x9,0,Yx(x9));Uo(W3,0,Yx W3)W7 qj(b5 x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);X6 x9[g]&&vw[x9[g]].xp!=x)g=(g+1)&(qL-1)Up g W7 ja(b5 x,b5 e5=0 P&i=x9[qj(x)]X!i){i=++qm;vw[i]={x,-1,0,e5}I b=0;b<4;b++J9&w=W3[b][(e5>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}U i;}}m8[2];b6 gw[2][K];Arc m9 Q[K];Xs p[qQ]Q;b5 xp Xl,w1[qQ],su Q,ta[qQ]R n=Jj size=3840;Y q8=0.283,qr=q8;wa(){RNG r(93979)I z=0;z<512;z++){xp[z]=(Uw&~511ull)|z;if(z<505)su[z]=Uw&~(b5(qI-1)<<((z&3)*12));}}Zz nb(Yb,Y q1 J q1<qr||n>=size||n>=qQ-1)U;X0(Z.Ve,N,p Kw);qr+=(.985-q8)/size Wu wb(Z4,Y jv,S yd=0,Y qf=1.){X0(Z.Ve,N,p[n])R r=n+1-yd Yy(w1,r,0)Yy(ta,r,0);Map*x=m8,*y=m8+1;b6*u=gw[0],*v=gw[1];x->xv();x->vw[x->ja(0)].m7=0;u[0]={N,-1,0}H jy=We;Y qk=1e-12;S end=-1,hf=-1;Y zm=0;W w=[&]Yw{Zj h=qd[a][b]Up(h&Yu*jy-(h Xx;}R by[qQ]I Z5{if(!(k&3)&&Y3>jv)Xa;y->xv()I j=0;j<r;j Q7 v=p[j+yd][k];w1[j]^=xp[v];ta[j]^=su[v];by[j]=y->ja(w1[j],ta[j])W7 q=Jj br=Xi,yt=k?Z[k-Ke;zm+=w(yt,br)Wz[k]*x5[br]*qv*qf;F h=1;h<=x->qm;h++){he&xa=x->vw[h]X xa.m7<0)B F b=0;b<4;b++)F t=y->W3[b][(xa.e5>>(12*b))&(qI-1)];t;t=y->qr[b][t]){b5 q2=xa.xp^y->vw[t].xp;S z=q2&511 X(z&3)!=b||z>=N||q2!=xp[z]||lo[z]>k||hi[z]<k U5 f4=-1e30;S sw Ys i=xa.m7;i>=0;i=u[i].qr Ws f=u[i].y9+w(u[i].hd,z)X f>f4)f4=f,sw=i;}f4-=xa.yb*x5[z]*qv*qf;he&to=y->vw[t];to.yb=xa.yb+qR[z]X q>=K)B m9[k][q]={(X2)z,(X2)sw};v[q]={z,to.m7,f4};to.m7=q;if(t==by[r-1]P zo=Vk<N?Z[X9:N;Y f=f4-zm+w(z,zo)-w(br,zo)X f>qk)qk=f,end=k,hf=q;}++q;Qq!q)Xa;Ub(Ja;Ub(x,y)C end<0)U;W pn=Z;Yk=end;k>=0;k--J9 a=m9[k][hf];hf=a.kf;pn[k]=a.v C zy(pn)&&d3(pn)>s.qD()+1e-12 J jr(pn)<=qP)s.xv(pn),Ux Xy qf<2.5&&Y3<jv)wb(s,jv,yd,qf==1.?1.5:2.5);}}};M wa b7;Zx Flow{Zm wc Q[8]={};Xs kf Q={},k7 Q={}R we=Wt uk=1.,hg=1.,un=1.,uq=-1.;Zz ps(Yb,Y qs P hh=0,ja=0,gx Ys Z5{J4=Xi,v=k==Uc?N:Z[X9;Zm&x9=wc[u][v/64],h=Jf(v&63);hh+=v!=kf[u];ja+=!(x9&h);x9|=h;gx+=E 12,abs(k7[u]-k));k7[u]=k;kf[u]=v C++we==1)U;Y z=hh+.03*N;uk+=.2*Q5(hh)/N-uk);hg+=.2*(ja/z-hg)H tb=Xr gx/(9.*z)-(1.23-.46*qs),-.55,.55);un=exp(0.5625*tb)H ny=hg;if(uq<0&&qs<jk&&qs>=.18&&ny<0.07){uq=qs;jk=qs;}}}vq;Zx td{S ye=1,n0=12,gy=5;S gz=2048,ue=5;Y wx=.35,q8=.28;Zx te{ll zb;Y xp;S w6,jx,g0,q2;Hh hj{te a[16]R n,n5;Zz cu(te q P j=n++;X6 j&&a[j-1].xp<q.xp)a[j]=a[j-1],--j;a[j]=q;}Hh f5{qx m;S hl=0,q2=Wt zk=0,xp=0;};Xc n6(Y amp,D uc,J4,Ki amp*yx[((uc^D(u*509+v))*0x9e3779b9u)W1];}Ye n7(Yb,T qb&w,S h,Kj,Y z8,Y f6,D uc,f5&pn){hj xz[41],zt[41]R wf[2]={};X3 jy=We;Q8 b8=jq+s.G>=1.;Yn f=Z[h-1],t=Z[h];D z6=qd[f][t]I q9=0;q9<2;q9 Q7 n=q9?N-h:h;W n9=q9?zt:xz;F vh=0;vh<=E n-1,n0);vh Q7 i=q9?h+vh:h-vh;J4=q9?Vg]:Ky X V6(u,h-1+q9)>8||(!vh&&ye==2))B W&q=n9[wf[q9]];q.n=0;q.n5=u X!vh)q.cu({0,0,h,0,0,0});Yp F j8=1;j8<=E n-vh,gy);j8 Q7 c=q9?i+j8:i-j8;qx m;Vf=q9?h:c;V3=i;X8=(q9?c:h)-1 X!ql(Va)Xa;S q2=Jm,m,Jx,[]Vi{O}Je q2==w.qw Ua p=c?Hi-Ke,d=c<N?Hi]:N;D k6=qd[p][d]+qd[Ky][Vg]];D xy=q9?qd[p][t]+qd[Ky][d]:qd[p][Vg]]+qd[f][d]R g=S(xy&Yu-S(k6&Yu,r=S(xy Wb-S(k6 Wb;ll b9=(Yg[Ud]Wz Qe*(Yl[i]W5[Vf])-(Yl[Ud]W5 Qe*(Yg[i]Wz[Vf]);q.cu({b9,g*jy-r*.000002-b9*Ka-q2*qa,c,g,r,q2})C q.n)++wf[q9];}}F a=0;a<wf[0];a++)F b=0;
b<wf[1];b++J9&x=xz[a]J3&y=zt[b]R u=x.n5,v=y.n5 X(u==f&&v==t)||(ye==3&&u!=f&&v!=t))B D e=qd[Vn R g=S(e&Yu-S(z6&Yu,r=S(e Wb-S(z6 Wb H tf=g*jy-r*.000002+z8;Y tj=n6(f6,uc,Ja H yf=Qu;Z7<x.n;Uv{W&l=x.a[i]X b8&&l.xp+y.a[0].xp<yf)Xa;Qf<y.n;j++J9&z=y.a[j]X b8&&l.xp+z.xp<yf)Xa;qx m;Vf=l.w6;X8=z.w6-1;V3=Wm+1;m.j=X5;m.v5=g+l.jx+z.jx;Qz=r+l.g0+z.g0;V2=l.zb+z.zb;S q2=l.q2+z.q2;Y d=Wf-qa*q2;if(d+z8<=0 U5 qy=d+z8+tj;if(qy>pn.xp)pn={m,h,q2,d,qy},yf=Qu;}}}U pn.hl!=0;}Xh db(Hq f5&pn J9&m=pn.m;S h=pn.hl;W b=Z.Zy X V3<h)rotate(b+Vf,b+V3,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ud);Jy Uq);w.jj(s,m,pn.q2);}Ye g1(Ui P h=1+Xe(Uc)X z9&&Xe(8)<ue)h=E Uc,Ym[Qs]+1);f5 a;D uc=Uw X!n7(s,w,h,Um,va[uc&4095]/z3,wx/z3,uc,a))O db(s,w,a)X!Hj)Ux Yc}};Xh jf(Yb){F a=0;a<N;++a){yu[a]=-1e9;F c:q7[a])yu[a]=V yu[a],sv(a,c)Vd(a,c)-k3*vo[c]);}}Xh cb(Z4,qb&w,D qe){xu=!xu;Ub(qR,x5);Ub(ks,xt);Ub(ku,kl);reverse(p5.Zy,p5.W8);Y9 P l=lo[i];lo[i]=Uc-hi[i];hi[i]=Uc-l;yq[i]={S(qR Qe,Qp};Ub(v9[i],vo Qe;xc[i]Ys j=0;j<i;j++){Ub(SR[i*N+j],SR[j*N+i]);Ub(je[Vo,je[j]Qe;Ub(bn[Vo,bn[j]Qe;Ub(qo[Vo,qo[j]Qe;Ub(fv[Vo,fv[j]Qe;}}Qd;t<Xn;t Q7 a Q Yy(a,N,-1)I Z3{S v=X4[t]X v>=0)a[v]=u;}W4 X4[t]=a[u];}qg.vs()J3 g3=[&](qc&x){reverse(x.p.Zy,x.p.W8);x.U8;};Ub(za,zf)X xm.ww){m6 w9{};w9.ww=xm.ww Yy(w9.zo,N,-1 Vr a Q7 b=xm.zo[a]X b>=0)w9.zo[b]=a,w9.n[b]=xm.n[a];}xm=w9 C vq.we P k6 Q Yy(k6,N,N Vr a++){k6[vq.kf[a]]=a;vq.k7[a]=Uc-vq.k7[a];}X0(k6,N,vq.kf Vr a++){vq.wc[a][N/64]&=~(Jf(N%64))I b=0;b<a;b++J9&x=vq.wc[a][b/64]J3&y=vq.wc[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jf(b%64),y^=Jf(a%64);}}}g3(s);g3(ju);w.xv(s)I Z5 Jl[X9=Jl[k]+w.qO[k];Z7<b7.n;Uv reverse(b7.p[i],b7.p[i]+N)R dd Q,df Q;W4{S a=Qc,b=Wc I v:ks[u])a=V a,X5+1)I U2)b=E b,X5-1);dd[u]=a;df[u]=b;}X3 y4=.47,dis=.65,zb=.72;W4 F Vj v++)if(qo[Vn>-100. P i=Wm,j=X5;W wg=Y8 a,Jh,S d P q4=k-(d<k)H u2=Y((Yg[k]Wz[d])*x5[a]-(Yl[k]W5[d])*qR[a])*qv;S kb=V 0,V dd[a]-q4,q4-df[a]))Up zb*Xr u2,-.4*z4,2.*z4)+dis*z4*Jk.24*kb);}H rx=E wg(u,j,i),wg(v,i+1,j));qo[Vn=sv(Ja*s.qn-He*rv(Ja-.075*bn[Vn-y4*(rx+z4*.55*abs(i-j)/N);}jt(H0);s.U8;ju.U8;jf(s);k5(s);}J7 vx=32,wh=5;Y7 Y wy=.29,tk=1.3;Uy hn(Ui Uz=Xe(N)X z9&&Xe(3)Jt)u=Qs R K7(Xe(3)Jt&&nr[u]){v=u;u=U4,5))]W7 b=Wm+1,c=X5 X b+2>c)Wh l=E b,1+Xe(wh)),q=E N-c,1+Xe(wh)Je Xe(2))l=zf[u]X Xe(2))q=za[v]R a=b-l,d=c+q;if(a<0||d>N)Wh fi=V{b+1,Qc-4,U7-5}),fj=E{c-1,Wc+6,U1+5}Je fj<fi)O ll qG=Wo,qB=Yg[d]Wz[c],qK=Wp,qJ=Yl[d]W5[c]R Vb[d-1],i=a?Z[a-Ke,j=d==N?N:Z[d],f=Z[b],t=Hi-1];D ja=qd[i][f]+qd[t][j]+qd[Vn;D sub=Vh[i]+Vh[u]+Vh[t]+Vh[y]H ug=tk/z3;Y qk=0;td::f5 pn;F h=fi;h<=fj;h Q7 k=Z[h-1],z=Z[h];D A=ja+qd[k][x]+qd[y][z],B0=sub+Vh[k];qx m;Vf=a;V3=b;m.j=c;X8=d-1;m.v5=S(A&Yu-S(B0&Yu;Qz=S(A Wb-S(B0 Wb;V2=(Yg[h]Wz[b])*qK-(Yl[h]W5[b])*qG+(Yl[c]W5[h])*qB-(Yg[c]Wz[h])*qJ;Y kh=va[Uw&4095]*ug;Y e6=m.v5*We-Qz*2.e-6-V2*Ka+kh;if(e6+qa*Jx<=qk)B qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;W no=[]Vi{O}R xz=Jm,p,w.zg(p),no)X xz==w.qw Ua zt=Jm,p2,w.zg(p2),no)X zt==w.qw U5 q2=Wf+kh-qa*(xz+zt)X q2<=qk||!ql(s,p)||!ql(s,p2))B qk=q2;pn={m,h,xz+zt,q2,q2}C!pn.hl)O td::db(s,w,pn)X!Hj)Ux Yc}Zx Drift{X2 ho[32]Q;S at=Wt tl=-1;Y ps(Yb,S n,Y f7,S js,Y vi,Y jd P vy=0,xn=at++%n;Y9 Uz=Vg],v=Xm(i+1);vy+=ho[xn][u]!=v;ho[xn][u]=v C at<=n)U 1.;Y vz=(vy+.05*N)/(js+.05*N)H br=(N*(1.-exp(-vi*8192*n*.46/N))+.05*N)/(f7+.05*N)H rel=Xr vz/br,.35,2.5)X tl<0)tl=rel;tl+=.17*(rel-tl)Up pow(tl,jd);}}tn;Zx Purse{Y c
Q,p Q,g4 Q,bb Q;Zz xy(){X0(v9,N,g4);X0(vo,N,bb);X0(v9,N,c);X0(vo,N,p)Wu tq(){X0(g4,N,v9);X0(bb,N,vo)Wu cd(Yb Ws xq=.05;Y uh=.92;Y kk=.1;F i=1;i<N;i++Uz=Ky,v=Vg];D q=qd[Vn H ce=(q&Yu*Xo-(q Xx;Y cx=ce-c[u]-p[v]H d=xq*Xr cx,-z4,z4)H r=.5;c[u]+=r*d+kk*xq*(g4[u]-c[u]);p[v]+=(1.-r)*d+kk*xq*(bb[v]-p[v])Jv y=0;Y9){v9[i]=g4[i]+uh*(c[i]-g4 Qe+y*.5;vo[i]=bb[i]+uh*(p[i]-bb Qe+y*.5;}}}vj;Zx hq{Y vk=-0.9926;Ye cg(Z9,Y e6,Y z8,Y q1,Xu yg,Ye hr,T qb&w,Y qa J e6+z8<yg-1.78*z4)O W x4=Ha q=qd[x][y]Kr)/z4;};Yd=Ud;Y d0=x4(a-1,b),d1=x4(b-1,c),d2=x4(c-1,a)H h=V{d0,d1,d2}),g=d0+d1+d2-h-E{d0,d1,d2})H q=(e6+z8)/z4;Y xp=(0.37025)*(1.)+(0.1487)*(q1)+(1.2146)*(1./(z3*z4))+(0.09235)*(Jk z8/z4))+(0.4611)*(E 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xr V2*Ka/z4,-1.,1.))+(-0.46725)*Q5(q1>=jk))J3 wt=Ha q=Vh[x]Kr)/z4;}H p0=wt(a-1,a),p1=wt(b-1,b),p2=wt(c-1,c);xp+=(1.4348)*(V{p0,p1,p2}));xp-=(0.273175)+.9926;Ye ts=xp>=vk;vk=Xr vk+.0022*(ts-(.72*(.45+q1))*hr),-6.,2.)Up ts;}}f8;Zx e7{J7 jb=8;S at Q,yh=0,n=0,vf Q;qc wr;qb f9;Zz jm(J4 J u>=0&&at[u]!=yh)at[u]=yh,vf Kw=u Wu ch(V4&r){++yh;n=0;jm(z9&&!(jb&Ju?Qs:Xe(N))R um=E N,jb&1?8:jb&2?55:20)X jb&4 P l=Xr Ym[vf[0]]-Xe(um),0,N-um)I j=l;j<l+um;j++)jm(Z[j])Up;}Qd;n<um&&t<n;t++Uz=vf[t],a=Wm,v=Xm(a+1)X jb&8){jm(v);jm(Xm(a-1));}Qf<3;j++J Kx P y=v8[24*u+Xe(E 6,Kx))]Xv;jm(Xm(Ym[y]-1))C v>=0&&nr[v])jm(U4,6))])C Xn P y=X4[Xe(Xn)]X y>=0)jm(Xm(Ym[y]-1));}}}Ye kn(V4&r,Qy Uz=vf[Xe(n)],i=Wm+1,j;if(i<N&&nr[Vg]]&&Xe(2)P v=Vg];j=i;i=Ym[U4,7))]]+1 U6{S K7(Xn&&Xe(6)Jt)v=X4[Xe(Xn)U3 j=X5 C i==j||i==j+1)O Ye q9=Xe(2)R j8=Xe(2)?1:Xe(2)?1+Xe(5):q9?za[Z[j]]:zf[Ky]X i<j){Vf=q9?i:V 0,i-j8);V3=q9?j:i;X8=(q9?E j+j8,N):j)-1 U6{Vf=j;V3=q9?E i-1,j+j8):V j+1,i-j8);X8=i-1 C V3==Vf||V3>X8)O xl(Va;Yc}S fu(Ui,Y z5){ch(s,r)R tt=jb&16?256:jb&64?4096:1024;S wi=0,pw=0;wr=s;f9=w;W je=[&](){U s.qD()-qa*Hj-(qf-1.)*Wa*qv;}H Q2=je()H k6=zw;Wd<tt;++k J!(k&255)&&Y3>z5)Xa;Y t=(jb&128?.95:jb&256?2.85:1.78)/z3;t*=V.12,1.-Y(k)/tt);qx m X!kn(s,r,m)Ua zg=Jx H xd=Wf H j2=xd+va[Uw&4095]*t X!(jb&512))j2+=zr.ja(Va X j2+zg*qa<=-(jb&1024?.6:.28)*z4||!ql(Va Ua d=Jm,m,zg,[]Vi{O}Je d==w.qw)B if(j2>d*qa J ve.m0(s,m,j2-qa*d))B uk(s,w,m,d)U6{zw=t*vc;q3=vb X!zx(s,w,m,j2,Um,q3))B}++wi;Hp X!Hj)qp(s)H q=je(Je q>Q2){wr=s;f9=w;pw=wi;Q2=q;Qq!(jb&2048)||!wi){s=wr;w=f9 U6 pw=wi;zw=k6;if(pw){Hp;}U!!pw;}}j4;Xc tu=.5;Xh ht(Z4,RNG&zl,Y z5,Y wx=Uk,Y mu0=Hd J wx>.5&&N>=50)jh(Uk/V Uk,jq+s.G));vj.xy();zr.xv()H vl=.12;X3 g5=0.11,tv=1,tw=0.982,CH=0.059,hu=.058;Yn ye=1,ki=4,ue=6;X3 cl=1.82,wz=.35,hv=0.747;gg=2;gh=.6;Y qq=1./v4;x7=29000/(qq*100+He);Qh){xc[i]Ys Z0++j)je[Vo=S(x7*(qq*sv(Kz-He*rv(Kz));}x7*=qv;X3 g6=0.874,mp=1.4,rho=.27,cm=.05;Y tl=-1;S ur Q;Y9)ur[Vg]]=Xm(i+1)R tx=8;Yn g7=256;bt=1.18;vu=1;gk=7;bu=5;if(N>=50)for(Y&d:yx Ws u=(Vm(1048576)+.5)/1048576.;d=-log(-log(u));}yy=.82;mv=.34;mw=.7;z4=Un;vb=12;vc=1.63;bw=30;mz=5;jk=.039;X3 cn=0.76,g8=1,ba=1.5;Yn mc=8;yz=.30;vd=3;X3 g9=2.52;nj=mz;if(nj&&N>=50)zq()H qs=0;X3 hw=g9*1.875,dh=.018;Yn ea=7;uj=4;pk=6;mm=4;mo=ry;Z7<4096;Uv va[i]=-log((i+.5)/4096.);c5=13;pd=4;mj=2;ry=6;ml=6;c6=1.5;yt=.06;c8=.05;Q8 ty=N>=20,qz=wx>0.5;if(qz){Xn=qg.qj=0 Yy(za,N,1)Yy(zf,N,1)Jv z2=0.001+38.0*E 0.01,s.qn)H T0=ty?z2*(qz?0.38:0.135):wx*u1(s,zl,1)H hx=ty?z2*0.055:T0*1e-4;Y z3=Uk/T0,hy=Hd;long zo=Wt q8=Y3 X wx>.5)q8-=tu/(1-tu)*(z5-q8)H cp=Uk/V 1e-9,z5-q8);Ux long zn=0,q5=0;qb xs;qc
eb;Y tz=Yi;S ec=0 Zg T W&x9:xt)ec+=S(x9 Y6);T D qe=N<50?0u:(4*ec<N?6:13);Yn fq=15-ye;if(qe)mi(qe),s.U8;Z.reserve(N+16);Ye jo=W9&&Wa<=qP;if(jo){fill_n(xs.zj,N,4);xs.xv(s);xs.z7=true;W4 if(Qc||Wc!=Uc)xs.z7=Zo}Y py=Uk;S zs=0;X3 ed=(W9)?jw(s):Hd;Y qa=Hd,qf=Uk;W j5=[&](){jo=Zo if(!Wl)U;W p=v3(Z)X zy(p)&&jr(p)<=qP)s.xv(p);Yp s=ju;Wl=0;Ux}R pz=0,hz=0,ee=Wt v0=.625;Y wj=.385;constexpr Y h0=.92,t1=1.1,t2=.28;constexpr S bc=15;RNG yl(zl.s^0xd6b88aa9476ULL);M td bd;RNG t3(zl.s^0xabb195c18ULL)Zg;;q5++J(q5&255)Jt Ws t=Y3;nk=1+vd+S(q5>>10)X t>z5)Xa;Y q1=(t-q8)*cp;qs=q1;vb=q1<.44?12:12;tx=q1<.42?10:11;mj=3+(q1<.45?-1:1)*1;if(jo&&q1>=wj&&q1<.956&&!(q5&16383)){wj+=.25;vl=q1;vj.tq();cb(s,xs,qe);xe.xn();vj.xy();tz=-1e20;W t4=[](W x9 P kf Q Yy(kf,N,-1);Y9)if(x9[i]>=0)kf[x9[i]]=i;X0(kf,N,x9);};t4(ur)V7<E bc,tn.at)Vu t4(tn.ho[k])C jo&&q1>=vl){vl=q1+.052;if(q1>=.12&&q1<.959)zr.jj(s,q1);Yp zr.zh=0. C jo&&j4.jb&&q1>(j4.jb&4096?.58:.12)&&q1<.958&&!(q5&(j4.jb&8192?4095:j4.jb&16384?32767:16383))){zn+=j4.fu(s,xs,yl,z3,Um,z5)C jo&&q1>=wy&&!(q5&(vx-1)))Qf<V 1,256/vx);j++)zn+=hn(s,xs,zl,z3,Um)X jo&&bd.ye&&q1>=bd.q8&&q1<.982&&!(q5&(bd.gz-1))&&bd.g1(s,xs,t3,z3,Um))++zn;if(W9&&q1>=.08+xm.ww*.15)xm.jj(s)X W9&&!(q5&16383))vq.ps(s,q1)X W9 J!b7.n&&q1>=b7.qr){vj.tq();jh(s.qn);jt(H0);vj.xy();}b7.nb(s,q1)C W9&&q1>=v0&&q1<.975&&!ju.p.Xw){v0+=.085;qc b=ju;Y f=ke;b7.wb(b,z5,V 0,b7.n-960)Je ke>f+1e-12&&ke-s.qD()+qa*Wl>(qf-1)*(ju.zb-Wa)*qv){s=ju;s.U8 X jo){Wl=0;xs.xv(s);}Qq N>=20&&(q5&16383)Jt J!q5||(q5&Xk==0)jf(s);k5(s)C qe J q1>=.03 J!(q5&4095))vj.cd(s)C K0)ka(s,zl)X qz&&(q5&4095)Jt Ws f=s.qD()-qa*Wl;if(f>tz){eb=s;tz=f C(q5&(xe.ji?32767:Xk)Jt J xe.ji&&Xn==16 J!(pz%8))qg.qj=12+ee++%4;Xy!(pz%2))qg.qj=6+hz++%6;Yp qg.qj=pz/2%6;}pz++;qg.nb(eb,tz);xe.xn();tz=Yi;Qq(q5&511)Jt Uz=U0 q5>>8)%N);mf(s,u);mf(s,(u+1)%N);ui(s,u);ui(s,(u+1)%N);mh(u,qe);mh((u+1)%N,qe)C qz)qf=Uk+wz*ed*V Hd,Uk-q1/hv);Xy mu0>Hd)qf=Uk+mu0*V Hd,Uk-1.2*q1)C jo Ws u=q1/tw;if(u>=Uk)j5();Yp{if(q5&&!Wl)++zs;if(q5&&K0){py=Xr py*exp(.10*(CH*.18-zs/32.0)),.04,4.0);zs=0 X!xs.z7&&(q5 Xv)Jt)xs.nf(s);}qa=z2*.075*.25*py*pow(2.0/.075,u*u);Qq ty&&q5&&K0 Ws h2=(zn-zo)/8192.0;Y ef=qe&&qz?hu:0.01;Y vi=cl*(qe?1.2:Uk)*(qz?0.019:0.003)*pow(ef,q1*(1+g5*(1-q1))*tv)R p3=0;Y9 P&h=ur[Vg]],v=Xm(i+1);p3+=h!=v;h=v Jv f7=N*(1-exp(-mp*vi*8192/N))H vz=p3/(f7+.02)X W9){vz*=vq.un;if(q1>=t2)vz*=t1*tn.ps(s,bc,f7,p3,vi,h0)C tl<0)tl=vz;tl+=(vz-tl)*rho;Y xq=Xr-cm*log(.025+g6*tl+(1-g6)*h2/(vi+1e-6)),-.06,.06);hy=Xr hy+xq,-1.8,Uk);zo=zn;}z3=Uk/(T0*pow(hx/T0,q1)*exp(hy));}zw=vc/z3;qx m;Y zm=-1;if(qe&&q5%g7==0 J!mt(Qg,z3,qf,jo?qa:0,zm))B}Xy qe&&(zl.s>>60)<(D)ye J!((zl.s&7)?gi(Qg,ki,ue):rq(Qg,ki,ue)))B}Xy qe&&U0 zl.s>>60))<ye+fq J Vi(zl.s>>48&15)<tx J!fan(Qg,z3,Um*E 10,Wl),zm))B}Xy!gf(Qg))B}Xy!kn(Qg,qe)U5 d=Wf X jo){d+=zr.ja(Va R k6=xs.zg(m)H z8=Jd;W t5=[&]Q5 yg J V5||qs<dh)U;Y us=z8*(g9+qs*qs*hw)X qs>=jk+.01&&d+us<=yg&&U0 zl.s>>34)&15)<mc J d+us+ba*z4<=yg&&d+z8+1.78*z4<=yg)U;W x4=[&]Y0 J a<0||b>=N)U 0.;S Vb[b];Zj e=qd[x][y]Up Ww-(e&Yu*Xo+(e Xx;}H cv=V{x4(Vf-1,V3),x4(X8,Vf),x4(V3-1,Ud)});us=g8*us+cn*cv C f8.cg(s,m,d,z8,qs,z3,qf,yg,d+us>yg,xs,qa)&&ql(Va){q3=qs>=jk?vb:0;if(zx(s,xs,m,d+z8,Um,q3)){Hp;++zn X!Wl)Ux}}}X d+z8+qa*k6<=0){t5(0);B}W xx=Y8 x){U d+z8<=qa*x;}R q2=xs.xd(s,m,k6,xx)X q2==qb::qw||xx(q2)J!V5&&qs>=dh P z0=Z[Vf],z1=Z[V3]R pay=xs.z7?0:xs.qo[Vf]*xs.qt(z0,Vf+Ud-
V3)+xs.qo[V3]*xs.qt(z1,Vf);t5(qa*(pay-k6));}B}if(ve.m0(s,m,d+z8-qa*q2))B if(!(V5==2?uf(Va:V5?xw(Va:ql(Va)J!V5&&S(zl.s>>50&15)<ea&&rz(s,m,xs,z8,Um,zl)){zn++X!Wl)Ux}B}if(!V5){Ye eg=Zo if(qs>=jk&&qs<=.953&&d<qa*q2){q3=vb;eg=zx(s,xs,m,qa*q2,Um,q3)C!eg)uk(s,xs,m,q2)U6{kc(Va;xs.jj(s,m,q2);}Hp U6{if(d<0&&d+(Jd)<=0)B if(!ph(Va)B kc(Va;}zn++X!Wl&&(d>0||jo||qf!=Uk)&&Wa<=qP)Ux}vj.tq();j5();Ux z9=0;}M uint16_t ut Q6;Xd j6=0;Q4 dj Y0 J a<0||b<0||a>=N||b>=N||!j6)U Hd;U E Uk,Y(ut[a][b])/j6);}LX Xh t6(Z4,Y){Ux}Xh fl(qc&xf,U9&vr){qc xg;xg.xv(vr);Ye t7=xf.zb>qP?xg.zb<xf.zb:xg.zb<=qP&&xg.qD()>xf.qD()+1e-12;if(t7&&zy(vr)){xf=std::move(xg);qp(xf);}}HX AI VF h3(Ur s){VF a[4];Z7<4;Uv a[i]=Yf(s[2*i],s[Jc{0,8,1,9,4,12,5,13})+Yf(s[2*i],s[Jc{2,10,3,11,6,14,7,15});Z7<2;Uv a[i]=Yf(a[2*i],a[Jc{0,1,8,9,4,5,12,13})+Yf(a[2*i],a[Jc{2,3,10,11,6,7,14,15})Up Yf(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yf(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zz bg(L*o,Xf*t,Yn*ix,S n){Z7<n;i+=8)*Yj(o+i)=(VF)qu(t,*(Wi*)(ix+i));}AI VF h4(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yq(t+200.5f,VI)-200;VF r=(t-Yq(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF h5(VF x){VI i=W2 x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Yq((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI L hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI L hm(VF s){L x=s[0]I i=1;i<8;Uv x=V x,s[i])Up x;}Zx xo{L eh=50;J7 qH=511;Qa qS Xl Xl,qF Xl Xl,vm Xl,es Xl,el Xl,fm Xl,qQ[512*Ku;L*al,*be,*g,*z6,*tm;Us dk;S KS=0,K=0;Yt)S ra Xl,ca Xl H t8 Q,ei Q,xr=10,kg=1,zu Q,e8 Q,qM[Hg,qJ[Hg,mu=1,cq=0,t0=Jj t9=0,qj Q,k0=-1;Yo>in[Hg,vn[Hg;Zx h6{S a,b;Us f,h;};Zl<h6>pr;Us ej,ek;S fa[Hg;Zz fb(Yn*p){qM[0]Ys Z5 qM[X9=qM[k]+qR[Ue];qJ[N]=0;Yk=N;k--;)qJ[k]=qJ[X9+x5[Ue]Wu bh(Y b){xr=b;Uo(qS,0,Yx qS);Xf c=xr*.01,d=-He*xr/kg;Y9){Qa x Xl I j=0;j<512;j++)x[j]=-80;F Zq x[j]=c*K8)-b;F Z0 j+=8)*Yj(qS[i]+j)=h4(*Yj(x+j))I j=N;j<512;j++)qS[Vo=0;qS[i][i]=0;}Z7<512;Uv Qf<512;j++)qF[j][i]=qS[Vo;nh=0 Wu bi(Y qn Ws u=100*qn;F Zq t8[j]*=kg/u;kg=u Wu q8(Y qn){kg=100*qn;Wd<=N Vu in[k]Uf,vn[k]Uf Wj in[Wn].Z2 j),vn[Qr+1].Z2 j);Yo>fr;K Ys Z5{Vv)fr.Z2 Zt)I Ug J fr.Xw)Zt=K++;Yp Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(Wk*(N+1);dk.Xq 5*z+16,0);L*p=dk.Ve;p+=(-Qw)p/4)&7;al=p;be=al+z;g=be+z;z6=g+z;tm=z6+z;fa[0]J6 fa[j+1]=fa[j]+(Qr-Wn+8)/8*8;ej.Xq fa[N]+8,0);ek=ej;pr.clear(Vr a++)F b:xt[a])if(hi[a]>=lo[b])pr.Z2{a,b,Us((hi[a]-lo[a]+8)/8*8,1),Us((hi[b]-lo[b]+8)/8*8,1)})Yy(t8,N,0.)Yy(zu,N,1.);k0=-1;}L at(Jh,S j)Q9 al[k*KS+V9*be[k*KS+V9 Wu em(){X3 u=mu*qv/kg;Xc pt[508],pq[508];pt[0]=pq[0]Ys Z5 pt[X9=pt[k]+qM[k],pq[X9=pq[k]+qJ[X9;fill(ek.Zy,ek.W8,0.f)J3 ja=Y8 j,T Us&v){L*x=&ek[fa[j]]Vz Zr<v Y6;i Jw a;Zw&a,&v[i],Ju;a=h5(a);VF b;Zw&b,x+i,Ju;b+=a;Zw x+i,&b,Ju;}}Zg W&e:pr)ja(e.a,e.f),ja(e.b,e.h)Wj{S l=Wn,h=Qr+1;e8[j]=u*(Jb*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);ei[j]=t8[j];Xf*x=&ek[fa[j]];L*y=tm+Zt;Yk=l;k<h Vu y[k*KS]=x[k-l];}Qa a0 Xl,a1 Xl,a2 Xl Yy(a0,512,-1e30f)Yy(a1,512,0.f)Yy(a2,512,0.f);cq Ys Z5{Vv)a0[V9=-1e30f,a1[V9=a2[Zt]Ys Ug)if(Kf>1e-3)a0[V9=xr*(e8[j]+t8[j]),a1[V9=xr*u*Jb,a2[V9=xr*u*qR[j]X k<=k0)B Xf t=qM[k],q=qJ[X9;VF x=VF{}-1e30f,*b=Yj(z6+Uu*m=Yj(tm+k*Wk;Jq w=(Yj a0)[i]-(Yj a1)[i]*t-(Yj a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}L c=hm(x);cq+=c;Jq y=b[i]-c;b[i]=h4(y<-eh?VF{}-eh:y);}}}Zz x9(S r){bg(qQ+r*KS,qF[ra[r]],ca
,K)Wu e9(S c){Qa t Xl;bg(t,qS[ca[c]],ra,K)I Vq++)qQ[r*KS+c]=t[r]Jv cr(X3*l,Y*gr){++t9;Y z=cq;Yn n=K/8,s0=V k0,0)I Z0 j Jw x;Jn x[i]=j+i<N?L(xr*(l[j+i]-ei[j+i])):0.f;*Yj(el+j)=h4(x);}Uo(es,0,Yx es)Yy(ra,512,qH)Yy(ca,512,qH)Wj if(Wn<=s0&&Qr>=s0)es[V9=el[j],Kb=Kc=j;F Vq++)x9(r)I k=s0;k<N Vu{VF*Hr*G=Yj(g+Uu*b=Yj(z6+Uu*e=Yj es,s{}X k>s0||k0<0 J k>s0)V0:in[k])es[V9=el[j];Xj)G[i]=b[i]*e[i]C k==s0){Xj)s+=Hm=k0<0?G[i]:(Yj vm)[i]U6{Vv)Hu+Zt*KS,0,K*4)I Ug)Kb=j,x9(Zt);Ur qK=Yj(al+(k-1)*KS)I Vq Jw v[8]={};Xf*m=qQ+r*KS;Xj,m Jw p=qK[i];v[0]+=*Yj m*p;v[1]+=Vy+Jo[2]+=Vy+2*Jo[3]+=Vy+3*Jo[4]+=Vy+4*Jo[5]+=Vy+5*Jo[6]+=Vy+6*Jo[7]+=Vy+7*Wk*p;}s+=A[r/8]=h3(v)*G[r/8];}Vv)K9)I Ug)Kc=j,e9(Zt);}L t=hs(s);z+=log(t);t=1/t;Xj)Hm*=t;}F c=0;c<K;c++)be[(Uc)*KS+c]=ra[c]!=qH;Yk=Uc;k>s0;k--){V0:in[k])K9)I j:vn[k])Kc=j,e9(Zt);Qa buf Xl;VF*A=Yj(be+(k-1)*Wk,*x=Yj(be+Uu*G=Yj(g+Uu*y=Yj buf,s{};Xj)y[i]=x[i]*G[i],Hm=VF{}I Vq Jw b=y[r/8]X hs(b)Jt)B VF c[8]I q=0;q<8;q++)c[q]=VF{}+b[q];Xf*m=qQ+r*KS;Xj,m+=8)Hm+=*Yj m*c[0]+Vy+Wk*c[1]+Vy+2*Wk*c[2]+Vy+3*Wk*c[3]+Vy+4*Wk*c[4]+Vy+5*Wk*c[5]+Vy+6*Wk*c[6]+Vy+7*Wk*c[7];}Xj)s+=Hm;L t=1/hs(s);Xj)Hm*=t;V0:in[k])Hu+Zt*KS,0,K*4)I j:vn[k])Kb=j,x9(Zt);}Uo(fm,0,Yx fm)Wj gr[j]=Kf>1e-3?-Kf:0,z-=xr*(Kf>1e-3?Kf*l[j]:0)I k=s0;k<=N;k++J k>s0)Vv)gr[j]+=fm[V9,fm[V9=0;Ji==N)Xa;VF*Hr*b=Yj(be+Uu*v=Yj fm,s{};Xj)s+=Hm*b[i];L t=1/hs(s);Xj)b[i]*=t;Ji>k0)Xj)v[i]+=Hm*b[i];}U z/xr;}J7 qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]R nh=Wt wb(S fc,Y h7 Ws gr Q,d Q,l2 Q,g2 Q,f=cr(t8,gr),cx=0;W en=[&](X3*a,X3*b Ws s J6 s+=a[j]*b[j]Up s;}I it=0;;it++){cx J6 cx+=fabs(gr[j]Je cx<h7||it>=fc)Xa;Y aa[qL]R m=E nh,qL);X0(gr,N,d)I t=1;t<=m;t Q7 h=(nh-t)%qL;aa[h]=en(sH[h],d)*rH[h]Wj d[j]-=aa[h]*yH[h][j]Jv c=.5/xr;if(m P h=(nh-1)%qL;c=1/(rH[h]*en(yH[h],yH[h]));}F Zq d[j]*=c;F t=m;t;t--P h=(nh-t)%qL;Y b=en(yH[h],d)*rH[h]Wj d[j]+=(aa[h]-b)*sH[h][j]Jv gd=en(gr,d),mx J6 mx=V mx,fabs(d[j])Je gd<=0 J!nh)Xa;nh=0;B}Y st=Jk 10/xr/mx),f2=Jj tr=0 Zg;tr<8;tr++,st*=.35){F Zq l2[j]=t8[j]-st*d[j];f2=cr(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Xa C tr==8 J!nh)Xa;nh=0;B}S h=nh%qL;F Zq sH[h][j]=l2[j]-t8[j],yH[h][j]=g2[j]-gr[j]H sy=en(sH[h],yH[h]Je sy>1e-12)rH[h]=1/sy,nh++;X0(l2,N,t8);X0(g2,N,gr);f=f2;}cr(t8,gr)Up cx Wu fd(L kk){M L c[Ku,d[Ku Wj{L*x=&ej[fa[j]];Xf*a=al+Zt,*b=be+Zt;Yk=Wn;k<=Qr Vu x[k-Wn]=k>k0?a[k*KS]*b[k*KS]:0;}Hk&e:pr){Yn a=e.a,b=e.b;if(zu[b]<=1e-3)B Yn la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xf da=1-zu[a]X zu[a]<=1e-3){fill(e.h.Zy,e.h.W8,1.f);B}L t=0,u=0,q=da,v=da;Xf*ma=&ej[fa[a]],*mb=&ej[fa[b]]V7<=hb-lb Vu t+=c[k]=mb[k]/e.h[k]V7<=ha-la Vu q+=d[k]=ma[k]/e.f[k];Xf ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yk=V ha,hb);k>=la;k--J k<=ha){L&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kk C k>=lb&&k<=hb)u+=c[k-lb];}Yk=E la,lb);k<=hb;k++J k>=lb){L&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kk C k>=la&&k<=ha)v+=d[k-la];}}}Zz ym(Y kk){Xc o Q,p Q;Qa a1 Xl={},a2 Xl={}I Z5{Vv)a1[V9=a2[Zt]Ys Ug)a1[V9=Jb,a2[V9=qR[j];o[k]=Ue=0;Ji<=k0)B VF x{},y{},*Hr*qP=Yj(be+k*Wk;Jq w=Hm*qP[i];x+=w*(Yj a1)[i];y+=w*(Yj a2)[i];}Ue=hs(x);o[k]=hs(y)Jv t=k0<0?0:t0;Yk=k0+1;k<=N Vu{qM[k]+=(t-qM[k])*kk;Ji<N)t+=o[k];}t=0;Yk=Uc;k>k0;k--){t+=Ue;qJ[k]+=(t-qJ[k])*kk;}}Y fe(S qB,S fc,Y h7,L kk Ws e Ys r=0;r<=qB;r++){em();e=wb(fc,h7)X r<qB)fd(kk),ym(.8);}U e;}Hh h8{Kg>Zx St{Zm b[WN];L v,cy,qf;S zo;};Y7 L NO=-1e30f;Qa nt Xl,Oc Xl,BT[64][256],LS[513*Ku R LK=0;D Wr P8[256][8];Xf*LP[513];Us dm;L mb[513
];Zl<Zl<D>>ur;Us cs,z6;Zl<D>ci,f9,hk;Us sk,p4;Zl<array<L,1>>dum;Y occ=.8;L eps=1e-4,wbe=1,eo=1;ll ff=0,ep=0,h9=0,er=0,rb=Wt qk=-1,dn=0;Yo>dq,x8;Y j7=-1;Y jv=0,rs=0,rw=1e-9;S zv=80,RR=1,RS=5;Y RQ=0;Zl<Wr>bl;Y RT=3,jo=.3,kk=.6;Us et,rc;Qa L1 Xl Xl,L2 Xl Xl;Zz xv(){ftz()I m=0;m<256;m Q7 n=0;Jn if(m>>i&1)P8[m]Kw=i Zg;n<8;)P8[m]Kw=0;}}Zz v1(T xo&G,S xa){Yn KS=G.KS;et.Xb(Zn(Wk*(N+2)+8);rc.Xb(et Y6);M L y[Ku,z[Ku Wj{S l=V Wn,xa-1),h=Qr+1;if(l>=h)B L s=Jj n=0;Yk=h;k>l;k--J k<h)s+=G.at(k,j);L q=E 1.f,V 0.f,s));y[n]=V q,eps);z Kw=V 1-q,eps);}Z7<n;i Jw a;Zw&a,y+Hb);Zw y+i,&a,Ju;Zw&a,z+Hb);Zw z+i,&a,Ju;}Xj)et[(h-i)*KS+G.V9=y[i],rc[(h-i)*KS+G.V9=z[i];}}Kg>OX Zz fu(xo&G,S qS){Yn K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Ks.mu;ur.Xq N,{}Je qS>9999){Hk*v:{&cs,&sk,&p4}Kh(10*qS)Zg W*v:{&ci,&hk}Kh(10*qS);}v1(G,0);{Xf c=G.xr*.01,d=-He*G.xr/G.kg;Y9)F Zq L2[j][i]=L1[Vo=c*K8)-L(G.xr);}Q3<Qb>>jp,nx;if(qS>9999)Hk*v:{&jp,&nx}Kh(5*qS);jp.Xq 1,Qb>{});L qf J6 qf+=Jb;jp[0].qf=qf;jp[0].zo=K;Yt)S ag[Ku,ca[Ku Yy(ag,520,Kd)Yy(ca,520,Kd)H x4=.2,q6=30;L eu=0;Z7<512;Uv L1[Kd][i]=L2[Kd][i]=0 Yy(LS+K*LK,K,0.f)H t0=jv>0?Y3:0,ds=0;ll dw=ff;bl.Xq N+1,0)X zv)Yk=0,l=N;k+2<N Vu if(RQ>0?(Uc-k<=RQ*l&&l-(Uc-k)>=5)||l-(Uc-k)>=zv:(Vk)%zv==0)bl[k]=1,l=Uc-k;M Zm pm Xl[WN];Zm qL[WN];Ye pc Xl;Zx MQ{L sc;D id;};Zl<MQ>mq;F Z5{V0:G.vn[k])if(ag[G.V9==j)ag[G.Hv r=G.Zt;ag[r]=j;Qa t Xl;bg(t,L2[j],ca,K)I c=0;c<K;c++)LS[c*LK+r]=t[c];}F Xg)qL[w]Ys j:G.vn[X9)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xf Ts=G.qM[X9;T Zn n=jp Y6;L fg=0;{S c=0 Qi<n;q+=1+n/64)fg+=jp[q].qf,c++;fg/=c C jv>0&&k>40&&!(k&7)&&ff>dw Ws now=Y3,wu=(now-t0-ds)/(ff-dw),xz=jv-now;F i=k;i<N;Uv if(bl[i])xz-=rs/rw*(N-i-1);qS=E 45000.,V 3000.,xz/(N-k)/V wu,1e-9)));}L ew=0,bj=0,dl Xl;Xf*be=G.be+k*G.KS,*Kt I Vq Q7 j=ag[r];pc[r]=Zo if(j==Kd){nt[r]=NO;Oc[r]=dl[r]=0;B}L w=ly[r]-eo*L(G.xr*(G.t8[j]+G.e8[j]));dl[r]=ln[r]-w;ew+=w;Oc[r]=cc*qR[j];bj=V bj,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jb*Ts-L(qR[j])*Jb+qR[j]*fg)I Xg)pm[r][w]Ys p:ks[j])if(hi[p]>=k J lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=true;Yp nt[r]=NO;}}F g=0;g<n32;g++){L*t=BT[g];t[0]Ys m=1;m<256;m Q7 l=Ul(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z6.Xb(n)Yy(mb,K+1,NO);mq Uf;ep+=n Qi<n;q++){Kl[q];T D Wr*y=(T D Wr*)s.b;L Kn,d Ys g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];L x=s.v+ew+((a+b)+(c+d))-cc*(s.cy-Ts)*s.qf,dp=fg-s.qf;Zm m Ys Xg)m|=qL[Jr __builtin_expect(m!=0,0)P ne=0,r Ys Xg){Zm z=qL[Jr z)ne+=__builtin_popcountll(z),r=w*64+Vw(z);}z6[q]=NO;if(ne==1)mq.Z2{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],D(q<<9|r)});B}z6[q]=x;x+=V 0.f,dp*bj)X x>mb[s.zo])mb[s.zo]=x;}L Q2=NO,mk[513]I c=0;c<=K;c++J mb[c]<=NO)B VF x=VF{}+NO;Hc*nz=(Ur)nt;Hw+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q2=V Q2,mb[c]+mk[c]);}Hk&x:mq)Q2=V Q2,x.sc);X3 zu=qS/(1-x4);Zn xq=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,qS/16)));L bc=-1e20f;if(Q2<=-1e25f){qk=-1;U;}W fh=[&]Qw q,L th,L*os,D*oi)AL{Kl[q];Xf bs=z6[q],dp=fg-s.qf,tp=bs+V 0.f,dp*bj);Xf*p=LP[s.zo]R o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Ur)p+dp*((Ur)p)[1];VI sl=((Wi*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(T VX*)s.b;wd=Yf(bb,ix)U6 Jn wd[i]=((Yn*)s.b)[ix[i]]R m=m5(W2(sc>th))&~m5(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Yq(pb,VI);VF a=Yf(sc,pv);VI b=Yf(sl|S(q<<9),pv);Zw os+o,&a,Ju;Zw oi+o,&b,Ju;o+=__builtin_popcount(m);}U o;}I att=0;;att++,q6*=2){Xf wk=n*20<zu||att>4?-1e20f:Q2-
q6;dm.Xb(Zn(K+1)*(K+16)*3+64);L*lp=dm.Ve;lp+=(-Qw)lp/4)&7;F c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xf w6=wk-mb[c];Zx E2{L k;S r;}e[Ku R m=0;Hc*nz=(Ur)nt;if(mk[c]>w6)Hw+nz[i]I z=m5(W2(y>V w6,-1e25f)));z;z&=z-1 P r=Ul(z);e[m++]={y[r],i*8+r};Qq m>24)sort(e,e+m,[](T E2&a,T E2&b){U a.k>b.k;});Yp F a=1;a<m;a++){E2 x=e[a]R b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}F a=0;a<m;a+=8,lp+=24)Jn{Ye u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jn lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 C n*20<zu){q6=60;Xa;}p4 Uf;M L os[1024];M D oi[1024]Vz q=xq/2;q<n;q+=xq J z6[q]<=NO Ua m=fh(q,wk,os,oi);Z7<m;Uv p4.Z2 os Qe;}for(Zn q=xq/2;q<mq Y6;q+=xq)if(mq[q].sc>wk)p4.Z2 mq[q].sc);Zn rk=zu/xq;if(p4 Y6>rk+1){Qk+rk,Vs;bc=p4[rk];q6=V 4.,1.3*(Q2-bc)+1);Xa C wk<=-1e19f){q6=60;Xa;}}T Zn sa=2*Zn(zu)+64*(K+16)+1024;if(cs Y6<sa)cs.Xb(sa),ci.Xb(sa);Zn nc=0;W yo=[&]Qw to){p4.Xq cs.Zy,cs.Zy+nc);Qk+to,Vs;bc=p4[to];Zn m=0 Vz c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bc;}nc=m;}Qi<n;q++J z6[q]>NO)nc+=fh(q,bc,&cs[nc],&ci[nc]Je J2);}Hk&x:mq)if(x.sc>bc){cs[nc]=x.sc;ci[nc++]=x.id;if(J2)C nc>1.25*zu+64)yo(zu);er+=nc X!nc){qk=-1;U W7 lg=8;X6(1u<<lg)<nc*2)lg++;f9.Xq 1u<<lg,0);nx.Xb(nc);hk.Xb(nc);sk.Xb(nc);D m=0;Xf fa=eu;L mx=NO Vz c=0;c<nc;c++){T D id=ci[c],r=id&511;Kl[id>>9];Yn j=ag[r]X pc[r]){Zm z Ys Xg)z|=pm[r][Jr z)B}Qb>&t=nx[m]I Xg)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];M T Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Js,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;F Xg)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Js;D x=h>>(64-lg),tg=h&255;Xf v=s.v+LS[s.zo*LK+r]-cc*Jb*s.cy-fa;S at=-1 Zg;f9[x];x=(x+1)&((1u<<lg)-1)J(f9[x]&255)!=tg)B D i=(f9[x]>>8)-1;T Qb>&o=nx[i];Ye e=o.zo==S(r)I Xg)e&=o.b[w]==t.b[w]X e){at=i;Xa;Qq at>=0){h9++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);B}t.v=v;t.cy=s.cy+qR[j];t.qf=s.qf-Jb;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);f9[x]=++m<<8|tg C!m){qk=-1;U;}x4=.7*x4+.3*E.75,1-Y(m)/nc)X m>1.1*qS+64){p4.Xq sk.Zy,sk.Zy+m);Qk+qS,Vs;L c=p4[qS];D o=0 Zg D Zr<m;Uv if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}ff+=m;nx.Xb(m);ur[k].Xq hk.Zy,hk.Zy+m);eu=mx;jp.Ub(nx)I j:G.vn[k])if(ca[G.V9==j)ca[G.Hv c=G.Zt;ca[c]=j;bg(LS+c*LK,L1[j],ag,K)C bl[k]Ws a=Y3;bk<WN>(G,k,jp);a=Y3-a;ds+=a;rs+=a;rw+=N-k-1;}}ct<WN>(jp);}Kg>Zz bk(xo&G,Jh,Zl<Qb>>&jp){Yn K=G.K;Ks.mu,Ts=G.qM[X9;Xf*Kt,*be=G.be+k*G.KS;M L dl Xl R ex Xl Yy(ex,512,-1)Wj if(Wn<=k&&Qr>k)ex[G.V9=j;F Vq++)dl[r]=ex[r]<0?0:ln[r]-ly[r]+eo*L(G.xr*(G.t8[ex[r]]+G.e8[ex[r]]));Us sc(jp Y6);L Q2=NO Qi<jp Y6;q++J9&s=jp[q];L x=s.v-cc*(s.cy-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)I e=K2=s.b[e];b;b&=b-1)x+=dl[e*64+Vw(b)];sc[q]=x;Q2=V Q2,x)Jv rd=0;M L fm Xl;Uo(fm,0,Yx fm);Uo(G.vm,0,Yx G.vm);G.t0=0 Qi<jp Y6;q++Ws w=jo*(sc[q]-Q2)X w<-12)B w=exp(w)J3&s=jp[q];rd+=w;G.vm[s.zo]+=w;G.t0+=w*s.cy;F e=K2=s.b[e];b;b&=b-1)fm[e*64+Vw(b)]+=w;}F Vq++)G.vm[r]/=rd;G.t0/=rd Yy(G.zu,N,1.)Wj if(Qr<=k)G.Kf=0;Xy Wn<=k)G.Kf=V 0.,1-fm[G.V9/rd);G.k0=k;G.nh=Wt dt=G.t0-G.qM[X9 I m=Vk;m<=N;m++)G.qM[m]+=dt*Y(N-m)/(N-k-1.);G.fe(RR,RS,RT,kk);v1(G,Vk);}Kg>Zz ct(Zl<Qb>>&jp){Yo>id(jp Y6)Vz Zr<id Y6;Uv id[i]=i;S kp=min<S>(id Y6,60);X1(id.Zy,id.Zy+kp-1,id.W8,[&]Yw{U jp[a].v>jp[b].v;});qk=j7=-1;F q=0;q<kp;q++){Yo>r(N);D c=id[q]I k=N;k--;
){D x=ur[k][c];r[k]=x&511;c=x>>9 Jv g=0,e=0,t=0,co=jg;F Z5{Ji)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x5[r[k]];t+=qR[r[k]]Jv f=(jq+g)/(jq+100.*(Uc))*100*exp(-co*qv-He*e)X f>j7)j7=f,x8=r,dn=g;if(co<=qP&&f>qk)qk=f,dq=r;}}Zz go(xo&G,S qS){G.K<=128?fu<2>(G,qS):G.K<=256?fu<4>(G,qS):fu<8>(G,qS);}};Xc KMX=.3,BK=140,SF=.8,ONE=0,R0=2,S0=10,T0=8,RE0=600,RR0=1,RS0=5,R1=1,S1=12,T1=8,RE1=125,RR1=1,RS1=5,B0=20,W0=100,sb=.3;Uy DBG=true;M xo gd;M h8 bm;Xd gdK(P m Ys Z5{S c J6 c+=Wn<=k&&Qr>=k;m=V m,c);}U m;}Uy ey(qc&jp,Y jv Ws se=tu;tu=0;Yo>p(N);Y9)p[i]=i;sort(p.Zy,p.W8,[]Y0 P x=lo[a]+hi[a],y=lo[b]+hi[b]Up x<y||(x==y&&a<b);});gd.q8(1/(jq+88.*(Uc))Je gd.K>(gd.pr.Xw?KMX+.2:KMX)*N)O bm.xv();gd.fb(p.Ve)H Q2=-1;Ho<6;zi++J zi){gd.fb(bm.x8.Ve);gd.k0=-1 Yy(gd.zu,N,1.);gd.bi(1/(jq+bm.dn));}Q8 x=gd.K>=BK,sg=zi||(x&&ONE)X x){bm.zv=zi?RE1:RE0;bm.RS=zi?RS1:RS0;bm.RR=zi?RR1:RR0;bm.jo=sb;}gd.bh(20);x?gd.fe(zi?R1:R0,zi?S1:S0,zi?T1:T0,.6):gd.fe(zi?3:6,12,8,.6)X DBG)printf("g t %.3f evals %d;",Y3,gd.t9);bm.jv=sg?jv:0;F w=sg?30000:x?W0:100;;w*=10){bm.go(gd,w)X!bm.x8.Xw||w>3000)Xa C bm.x8.Xw)Xa;if(DBG)printf("pass %d best %.4f free %.4f t %.3f K %d made %lld evals %d;",zi,bm.qk,bm.j7,Y3,gd.K,bm.ff,gd.t9)X bm.qk>Q2){Q2=bm.qk;jp.xv(bm.dq);qp(jp)C(sg&&Q2>0)||Y3>jv)Xa;if(bm.qk<0)gd.mu*=1.5;}bm.ur Uf X Q2>0)tu=se;U Q2>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X3 TL=atof(envs("ROUTE_TL","4.75"));RNG zl(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fn();N Wv;L0=zd();qP=zd();Qv.Xb(N);qR.Xb(N);x5.Xb(N);dx.Xb(N);jq=0;Y9){Qv[i]=w0();qR[i]=zd();x5[i]=zd();dx[i]=zd();jq+=Qv[i];jg+=x5[i]*L0+qR[i]*dx[i];}SR.Xq(Zn)N*N,0);{uu()Vz Zr<Qw)N*N;Uv{Zj h=(Zj(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(D Q0 35)*1111+h%1111)|((h W1)%1001<<17);}}S qQ Wv;xt.Xq N,{});ks.Xq N,{})I e=0;e<qQ;e++Uz Wv-1,v Wv-1;xt[u].Z2 v);ks[v].Z2 u);}lo.Xb(N);hi.Xb(N);Y9){lo[i]Wv-1;hi[i]Wv-1;}qA=jq+100.0*(Uc);qv=Uk/Q5)qP;j9();Y9)yq[i]={S(qR Qe,Qp}H wl Ys a=0;a<N;a++Ws m Ys b=0;b<N;b++)m=V m,sv(Kv);wl+=m;}v4=V Uk,jq+0.7*wl);c3=.15;u0();jh(Uk/v4);zz();Yo>cz=kz([](S,Ki uw(v);}Je cz.Xw||!zy(cz)){Zl<Wr>ng(N,0);cz Uf;fo(ng,0,&cz)C!zy(cz))U 1;qc jp;jp.xv(cz);qp(jp)X N>=2){ey(jp,TL*(gdK()>=BK?SF:.5));{if(N>=50&&!ju.p.Xw Ws tm=Y3;}}qc s=ju.p.Xw?jp:ju;t6(s,TL*0.994)X!ju.p.Xw&&Y3<TL){s=ju;t6(s,TL);}}D hs Ys x:ju.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),ke,hs,ve.at)Up 0;}
