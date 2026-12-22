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
AI VI qu(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI f6(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned m9(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nl(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}
#define Z for(int
#define Y double
#define S int
#define U return
#define P const
#define B static
#define Zg ;for(
#define M continue;
#define L float
#define C unsigned
#define Zk uint32_t
#define Zl vector
#define Zm uint64_t
#define Zn size_t
#define Zo false;
#define X ;if(
#define Zq j=0;j<N;j++)
#define Zr i=0;i
#define Q [505]
#define Zt qj[j]
#define F s.p
#define W auto
#define Zw memcpy(
#define Zx struct
#define Zy begin()
#define Zz void
#define Z0 inline
#define Z1 u=0;u<N;u++)
#define Z2 push_back(
#define Z3 j=0;j<N;
#define Z4 qc&s
#define Z5 bool
#define O U Zo
#define Z7 Z Zr
#define Z8 Z k=0;k
#define J ){S
#define Ya P Z4,P qw&m
#define Yb Z4,P qw&m
#define Yc P Z4
#define Yd Z k
#define Ye U true;
#define Yf S a=m.a,b=m.b,c
#define Yg __builtin_shuffle
#define H ;Z
#define Yi s.PO
#define Yj s.q2
#define Yk -numeric_limits<Y>::infinity()
#define Yl (VF*)
#define Ym s.PP
#define E ){if(
#define Yo Zl<S
#define Yp else
#define Yq P S
#define Yr (S a,S b)
#define Ys __builtin_convertvector
#define Yt 524287)
#define Yu alignas(32
#define Yv elapsed()
#define Yw =0;Z
#define Yx (S a,S b
#define Yy a=m.a,b=m.b,c
#define Yz break;
#define D ;}if(
#define Y1 sizeof
#define Y2 B Z0
#define Y3 ;fill_n
#define I min(
#define Y5 B constexpr S
#define R ;S
#define V max(
#define Y8 .size()
#define Y9 constexpr
#define Xa [&](S
#define Xb Z7<N;i++
#define Xc resize
#define Xd B Y
#define Xe >>19)
#define Xf r.qh
#define Xg P L
#define Xh ;Z8<N;k++
#define Xi w=0;w<WN;w++
#define Xj B Zz
#define Xk B S
#define Xl [512]
#define Xm F[k]
#define Xn Z7<n;i++
#define Xo 131071)
#define Xp empty()
#define Xq s.at
#define Xr qg.qm
#define Xs .001*s.qn
#define T ;Y
#define Xu assign(
#define Xv clamp(
#define Xw s,m)
#define Xx int16_t
#define Xy second
#define Xz short
#define X0 Y z4,Y qf,Y
#define X1 &65535
#define X2 Yp if(
#define X3 copy_n
#define X4 m.c
#define X5 Yj[v]
#define X6 while(
#define X7 nth_element
#define X8 P Y
#define X9 Y qf,Y qa
#define Va qg.qr[u]
#define Vb IN[IP]
#define Vc m.a
#define Vd F[i]
#define Ve k+1]
#define Vf x=F[a],y=F
#define Vg v=0;v<N;
#define Vh uint16_t
#define Vi Xe*.000002
#define Vj Y1(S)
#define Vk *s.qn-0.002*rv
#define Vl data()
#define Vm s.zp
#define Vn (S)
#define Vo u][v]
#define Vp template
#define Vq zk.qh
#define Vr i][j]
#define Vs Xa i,S j
#define Vt r=0;r<K;r
#define Vu )H a=0;a<N;
#define Vv p9.end(),greater<L>())
#define Vw m.b
#define Vx zk.qr()
#define Vy m.z9
#define Vz ;k++)
#define V0 Z j:vr[k]
#define V1 __builtin_ctzll
#define V2 Y2 Z5
#define V3 *Yl(m
#define V4 .clear()
#define V5 >>32)
#define V6 Zg Zn
#define V7 Z j
#define V8 m.dC
#define V9 Yc,RNG
#define Ua qb::qt
#define Ub Yd=a;k
#define Uc Z7<N;++i
#define Ud {0,1,2,3,4,5,6
#define Ue Zt]
#define Uf qr()
#define Ug N-1
#define Uh )M S
#define Ui swap
#define Uj J u
#define Uk X4+1
#define Ul p[k]
#define Um j:in[k]
#define Un X6 Vb>='0'&&Vb<='9'
#define Uo Z4,qb&w,RNG&r,X0 qa
#define Up Gi+=m.pg;s.Ei+=m.ph
#define Uq s.zd+=V8;s.Up;s.k4(
#define Ur 1.0
#define Us __builtin_ctz
#define Ut qf,qa
#define Uu .001+38*I.01,s.qn)
#define Uv memset
#define Uw ;U
#define Ux P VF*
#define Uy Zl<L>
#define Uz k*KS),
#define U0 i++)
#define U1 qp(s);
#define U2 >>17)
#define U3 S((
#define U4 ;}Yp
#define U5 hi[v]
#define U6 Yj[u]
#define U7 v:xp[u]
#define U8 ]X v<0)O
#define U9 xy(s,m,1
#define Wa yf[v][Xf(I nr[v]
#define Wb )M Y
#define Wc lo[v]
#define Wd zf(0,Ug)
#define We F[i-1]
#define Wf P Yo>
#define Wg s.zd
#define Wh hi[u]
#define Wi s.qn*.001
#define Wj x=F[p1],y=F[p2
#define Wk B Z5
#define Wl O S
#define Wm P VI
#define Wn H Zq
#define Wo xt.qy
#define Wp Yi[b]-Yi[a]
#define Wq Ym[b]-Ym[a]
#define Wr char
#define Ws >>16
#define Wt ){Y
#define Wu 0;Y
#define Wv ;}Zz
#define Ww Z Vg v++
#define Wx =Vn ze()
#define Wy pl[x]+vs[y]
#define Wz (k+1)*G.KS]
#define W0 Ut,q7-1)){kl.we
#define W1 Yr{U(a<0||b<0)
#define W2 P Zk qQ=524287u;m.pg=U3 n1&qQ
#define W3 -Yi
#define W4 (VI)
#define W5 KS)*p;v
#define W6 first
#define W7 Z Z1
#define W8 -Ym
#define W9 ;memmove
#define Qa end()
#define Qb qz&&qe
#define Qc Yu)L
#define Qd St<WN
#define Qe lo[u]
#define Qf }}if(
#define Qg u,v)
#define Qh Z t=0
#define Qi [i])
#define Qj lo[j]
#define Qk V7=0;j
#define Ql s,zk,m
#define Qm Z a=0;a
#define Qn V6 q=0;q
#define Qo J p1=Vc,p2=X4
#define Qp X7(p9.Zy,p9.Zy
#define Qq J Yy=m.j,d=Uk
#define Qr Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qs Xe)-U3 o1 Xe+(o2 Xe+(o3 Xe
#define Qt ph+=U3 t U2+(z U2)-U3 l U2
#define Qu ;}S
#define Qw ps[Xf(xd)]
#define Qx V 0.,p3.xq-tq)-tn-1.e-12
#define Qy (Zn
#define Qz (Zk)
#define Q0 qw&m
#define Q1 m.ph
#define Q2 ;}Y2 Zz
#define Q3 (IN[IP++]-
#define Q4 Vs E i<0||j==N)U 0.;S
#define Q5 1e-12
#define Q6 top
#define Q7 B Zl
#define Q8 Y2 Y
#define Q9 (Y
#define Ja Q Q
#define Jb P{U
#define Jc x8[j]
#define Jd 2*i+1],VI
#define Je ;Z7<K/8;U0{VF
#define Jf S(x8 Qi,Xx(lo Qi,Xx(hi Qi
#define Jg );Q1=U3 n1 Xe+(n2 Xe+(n3
#define Jh sr(Qg&Xo+((sr(Qg U2<<19
#define Ji zm>=0?zm:vc[Vx&4095]/z4
#define Jj )X
#define Jk 1ULL<<
#define Jl S k
#define Jm 0;S
#define Jn I 1.,
#define Jo w.q0
#define Jp Vz if(k
#define Jq hi[j]
#define Jr Vc=a;Vw
#define Js w.xg(s
#define Jt je.p.Xp
#define Ju Z7<8;U0
#define Jv y==x||y==x+1
#define Jw w]&~s.b[w]X
#define Jx 0xD6E8FEB86659FD93ull
#define Jy ==0
#define Jz ++J
#define J0 32)
#define J1 ;}Y
#define J2 ;P Z5
#define J3 +=8){VF
#define J4 w.zh(m)
#define J5 SR[Qy)a*N+b]
#define J6 Ya J Yy=X4,nb=b-a,nd
#define J7 pg+=U3 t&Xo+(z&Xo)-U3
#define J8 nc>2*Zn(zu)+256)yv(zu
#define J9 H Z1
#define Ka ;W
#define Kb Vp<class
#define Kc F[c
#define Kd ){W
#define Ke r.Uf
#define Kf qf*qv
#define Kg ra[Ue
#define Kh ca[Ue
#define Ki xo::qH
#define Kj 1]:N
#define Kk zu[j]
#define Kl KS)*c
#define Km Vp<S WN
#define Kn )v->reserve
#define Ko S v){U
#define Kp Z8<N;++k
#define Kq ul+(b-a)
#define Kr P Qd>&s=jc
#define Ks w=0;w<qS;w++
#define Kt a=0,b=0,c=0
#define Ku 56&15)<pn&&na)u=xx[(
#define Kv &](VI q)AL{VI x=qu(qK
#define Kw Q4 x=Vd,y=F[j];C q
#define Kx Uw(Wy-(q&Yt*Xs+(q Vi
#define Ky Xg cc=G.xs*qv/G.ki*G
#define Kz ly=&e4[Wz,*ln=&rn[Wz
#define K0 520]
#define K1 a,b)
#define K2 [n++]
#define K3 ji[u]
#define K4 i,j)
#define K5 (q6&8191)Jy
#define K6 s.zf(Vc,X4)
#define K7 L(sv(K4)+d*L(rv(K4
#define K8 ++z7){Uc Wt qk=-1e6
#define K9 if(Kh==j)Kh=qH,ri(Zt
#define Ha 0;e<WN;e++)for(Zm b
#define Hb v=0;Un)v=v*10+Q3'0'
#define Hc U3 o1&qQ)+(o2&qQ)+(o3
#define Hd O Vy=2;Jr=b;X4=d-1
#define He J7 l&Xo+(h&Xo);m.Qt
#define Hf v;Zw&v,p,Y1 v)Uw v;
#define Hg v=va[u][Xf(J0]X1;if
#define Hh i,J0;a=si(a)*L(occ
#define Hi Ux l=(Ux)(LS+c*LK),
#define Hj 0.0
#define Hk true
#define Hl .002
#define Hm copy
#define Hn qw m
#define Ho 506]
#define Hp };Zx
#define Hq F[a
#define Hr w.qy
#define Hs for(W
#define Ht &&Xr>=4
#define Hu A[i]
#define Hv pair<S,S
#define Hw Z z7=0;z7
#define Hx vu.x6(s)
#define Hy Z4,qb&w,P
#define Hz A=Yl(al+Uz
#define H0 *qv,-0.5*z3,2.0*z3
#define H1 i=Ug;i>=0;i--Uj=ua
#define H2 if(Kg==j)Kg=qH,Uv(qQ
#define H3 Ue=Ki;V7:G.in[k]J
#define H4 Z7<n8;U0{VF y=l[i]
#define H5 [i]-pl[j]:qo[Vr-vs
#define H6 ;Zk l=sr(x,v),h=sr
#define H7 sr(y,v);m.He+(h U2
#define H8 s);z2();mp(qe);zq(
Zx RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm Uf{s^=s<<13;s^=s>>7;s^=s<<17;U s J1 uni(){U(Uf>>11)*(Ur/9007199254740992.0)Qu qh(S n){U Vn(((Uf V5*(Zm)Qz n)V5;}};B P Wr*envs(P Wr*k,P Wr*d){P Wr*v=getenv(k)Uw v?v:d;}Q7<Wr>IN;B Zn IP=0;Xj fp(){IN.Xc(1<<22);Zn jh=0 Zg;;E jh==IN Y8)IN.Xc(IN Y8*2);Zn r=fread(IN.Vl+jh,1,IN Y8-jh,stdin)X r==0)Yz jh+=r;}IN.Xc(jh);IN.Z2 0);}Xj u1(){X6 Vb&&(Vb==' '||Vb=='\n'||Vb=='\r'||Vb=='\t'||Vb=='\v'||Vb=='\f'))IP++;}B ll ze(){u1();ll Hb)Uw v;}Xd w5(){u1()T Hb)X Vb=='.'){IP++T f=0.1;Un){v+=Q3'0')*f;f*=0.1;}}U v;}Xk N;B ll L0,qP;Q7<Y>Qv;Q7<ll>qR,x8,d4;Q7<Zk>SR;Q7<Yo>>xp,km;B Yo>lo,hi;Xd jt,qA;Y2 Zk sr W1?0u:J5;}Q8 sv W1?Hj:Q9)(J5&0x1FFFFu)*0.001;}Q8 rv W1?Hj:Q9)(J5 U2*0.001;}Q8 wt(Y G){U qA==0?Hj:log(V jt+G,Q5));}Xd qv=Ur;Q8 wu(Y G,Y qn,Y dG E qA==0)U Hj;if(qn>Ur||jt+G+dG<Ur)U wt(G+dG)-wt(G)T x=dG*qn;if(x>=0.05||x<=-0.05)U wt(G+dG)-wt(G)Uw x*(Ur-x*(0.5-x*(Ur/3.0-x*0.25)));}Q8 d5(Y z Wt zc=z>-20.0?z:-20.0;zc=zc<Hj?zc:Hj;int32_t w6=(int32_t)(12102203.0f*(L)zc+1064986823.0f);L r;Zw&r,&w6,Y1 r)T v=z>-20.0?Q9)r:Hj;U z>=Hj?Ur:v;}Wk xu;B ll jm;B ll ju(Wf&p){ll su=0,c=jm;Z a:p){c+=x8[a]*su;su+=qR[a];}U c;}Xj yw(Wf&p,ll&Gi,ll&Ei){Gi=Ei=0;Z8+1<N Vz{Zk v=SR[Qy)Ul*N+p[Ve];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xj d6(Wf&p,Y&G,Y&qH){ll Gi,Ei;yw(p,Gi,Ei);G=(Qr;}Xd d7(Wf&p Wt G,qH;d6(p,G,qH)Uw wt(G)-Q9)ju(p)/Q9)qP-0.002*qH;}Wk zy(Wf&p E(S)p Y8!=N)O Yo>q2(N,-1)Xh E Ul<0||Ul>=N||q2[Ul]!=-1)O q2[Ul]=k;}W7{if(q2[u]<Qe||q2[u]>Wh)O Z U7)if(q2[u]>=q2[v])O}Ye}Zx rp{S o,p;Xx e,l;};B rp yx Q;B Yo>ua;Xk kv=0;Q7<Zm>kw,ko;V2 w7 Yr{U(kw[Qy)a*kv+(b>>6)]>>(b&63))&1ULL;}V2 w8 Yr{P Zm*da=&ko[Qy)a*kv],*ab=&kw[Qy)b*kv]H w=0;w<kv;++w)if(da[w]&ab[w])Ye O}V2 ub Yr{U a!=b&&!w7(K1&&V lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!w8(K1;}CW Xj kd(){Yo>kx(N,0)J9 Z U7)kx[v]++;ua V4;Yo>st;W7 if(!kx[u])st.Z2 u);X6!st.Xp Uj=st.back();st.pop_back();ua.Z2 u)H U7)if(--kx[v]Jy)st.Z2 v)Qu qS=(N+63)/64;kv=qS;Zl<Zm>w9(Qy)N*qS,0),c7(Qy)N*qS,0)H H1[i]H U7){w9[Qy)u*qS+v/64]|=Jk(v%64)H Ks)w9[Qy)u*qS+w]|=w9[Qy)v*qS+w];}}Xb J v=ua[i]H u:km[v]){c7[Qy)v*qS+u/64]|=Jk(u%64)H Ks)c7[Qy)v*qS+w]|=c7[Qy)u*qS+w];}}kw=c7;ko=w9;W yy=[&](P Zl<Zm>&bs,S u){Yo>vr;Z Ks){Zm x=bs[Qy)u*qS+w];X6 x J b=V1(x);vr.Z2 w*64+b);x&=x-1;}}U vr;}H round=0;round<4;round++){Z5 jv=Zo Z H1[i];Yo>d=yy(w9,u)X d.Xp)M Yo>hs;Z v:d)hs.Z2 U5);sort(hs.Zy,hs.Qa)R qk=Wh V6 k=0;k<hs Y8 Vz qk=I qk,hs[k]-Vn(k+1)Jj qk<Wh){Wh=qk;jv=Hk;}}Xb J v=ua[i];Yo>a=yy(c7,v)X a.Xp)M Yo>ls;Z u:a)ls.Z2 Qe);sort(ls.rbegin(),ls.rend())R qk=Wc V6 k=0;k<ls Y8 Vz qk=V qk,ls[k]+Vn(k+1)Jj qk>Wc){Wc=qk;jv=Hk;Qf!jv)Yz}}Wk ft(P Zl<Wr>&ky,S q9,Yo>*vr=nullptr){Yo>kx(N,0)J9 if(!ky[u])Z U7)kx[v]++;Zl<Yo>>u2(N+1);priority_queue<Hv>,Zl<Hv>>,greater<Hv>>>uc;W yz=Xa v,Jl E Wc<=k)uc.push({U5,v});Yp u2[Wc].Z2 v);}J9 if(!ky[u]&&kx[u]Jy)yz(u,q9);Yd=q9;k<N Vz{Z v:u2[k])uc.push({U5,v});u2[k]V4 X uc.Xp)O W[h,v]=uc.Q6();uc.pop(Jj h<k)O if(vr)vr->Z2 v)H w:xp[v])if(--kx[w]Jy)yz(w,k+1);}Ye}Kb mc,class d8>B Yo>v9(mc kz,d8 d9){Yo>k2(N),bq(N),vw;Zl<Wr>ky(N)H Vg++v){k2[v]=km[v]Y8;++bq[U5];}Kp J qm=0,md=k Zg;md<N;++md){qm+=bq[md]X qm>=md-k+1)Yz}S qk=-1,zo=k?vw.back():-1;Y zl=Yk H Vg++v E ky[v]||k2[v]||Wc>k||U5>md||U5<k Wb x=kz(zo,v)X x>zl){qk=v;zl=x;Qf qk<0)U{};vw.Z2 qk);ky[qk]=1;--bq[hi[qk]]H v:xp[qk])--k2[v];d9(qk);}U vw;}B Yo>k3(P function<Y(S,S)>&kz){U v9(kz,[]Vn{});}B Yo>pd(Wf&
fu){Yo>ud(N)Xh)ud[fu[k]]=k;U k3(Xa,Ko-Q9)ud[v];});}Xd pe=Ur;Q8 sw Yr{U sv(K1-0.002*pe*rv(K1;}Xd u3(Ko qR[v]Jy?1e18:Q9)x8[v]/Q9)qR[v];}HX B Zk qd Ja;Zx rq{S v;rq(ll x=0):v(S(x)){}operator ll()Jb v;}Hp qc{Yo>p,q2;rq PO[K0,PP[K0;Zk zp Xl={};ll zd=0,Gi=0,Ei=Wu G=0,qH=0,qn=Ur;Zz k4(){G=(Qr;qn=(jt+G>=Ur)?(Ur/(jt+G)):2.0 Wv xv(Wf&rt){p=rt;q2.Xu N,0);Wd;zd=ju(p);yw(p,Gi,Ei);k4()Wv zf(S a,S c){Ub<=c Vz{q2[Ul]=k;PO[Ve=PO[k]+qR[Ul];PP[Ve=PP[k]+x8[Ul];}Yd=V a-1,0);k<=c Vz u4(k)Wv u4(Jl Uj=Ul;zp[u]=k+1<N?qd[u][p[Ve]:0 J1 qD()Jb wt(G)-Q9)zd*qv-0.002*qH Qu at(Jl)Jb(k<0||k>=N)?-1:Ul;}Hp qw{S z9=0,Kt,pg=0,ph=0,j=0;ll dC=0;};Y2 Zk u5 Yr{U a<0||b<0?0u:qd[a][b]Q2 zz(Yc,Q0 J Yy=X4;S pa=Xq(a-1),x1=Hq],xb=F[b-1],y1=F[b],yc=Kc],nc=Xq(c+1);Zk o1=u5(pa,x1),o2=u5(xb,y1),o3=u5(yc,nc),n1=u5(pa,y1),n2=u5(yc,x1),n3=u5(xb,nc);W2)+(n2&qQ)+(n3&qQ))-Hc&qQ)Jg Qs);ll OA=Wp,PA=Wq,OB=Yi[c+1]W3[b],PB=Ym[c+1]W8[b];V8=OB*PA-OA*PB;}V2 ql(J6=c-b+1;if(nb<=nd){Ub<b Vz Z y:xp[Xm]J q=Yj[y]X q>=b&&q<=c)O}}Yp{Yd=b;k<=c Vz Z x:km[Xm]J q=Yj[x]X q>=a&&q<b)O}}Ye}V2 vt(J6=c-b+1;Ub<b Jp+nd>hi[Xm])O Yd=b;k<=c Jp-nb<lo[Xm])O U ql(Xw Q2 u6(Yb J*p=F.Vl+Vc,x=Vw-Vc,y=Uk-Vw,t Q X x<y){Zw t,p,Vj*x)W9(p,p+x,Vj*y);Zw p+y,t,Vj*x)U4{Zw t,p+x,Vj*y)W9(p+y,p,Vj*x);Zw p,t,Vj*y);}K6 Q2 vx(Yc,Q0 Qo;S Wj],a=Xq(p1-1),b=F[p1+1],c=F[p2-1],d=Xq(p2+1);Zk o1=u5(a,x),o2=u5(x,b),o3=u5(c,y),o4=u5(y,d),n1=u5(a,y),n2=u5(y,b),n3=u5(c,x),n4=u5(x,d);W2)+(n2&qQ)+(n3&qQ)+(n4&qQ))-Hc&qQ)+(o4&qQ)Jg Xe+(n4 Qs+(o4 Xe);ll OM=Yi[p2]W3[p1+1],PM=Ym[p2]W8[p1+1];V8=(qR[y]-qR[x])*PM+qR[y]*x8[x]+OM*x8[x]-qR[x]*x8[y]-OM*x8[y];}V2 xw(Ya Qo,Wj]H z:xp[x]J q=Yj[z]X q>p1&&q<=p2)O}Z z:km[y]J q=Yj[z]X q>=p1&&q<p2)O}Ye}V2 jw(Ya Qo,Wj]X hi[x]<p2||lo[y]>p1)O U xw(Xw Q2 wv(Yb){Ui(F[Vc],F[X4]);K6;}Y2 S ue(RNG&zk E N<=1)U 1;Zm r=Vx;Zk ru=Qz(r V5,rx=Qz r;S lim=(rx<3435973837u)?I Ug,12):(Ug)Uw 1+Vn(((Zm)ru*Qz lim)V5;}Q7<Yo>>q8;B Yo>pk,ji;Xd pl Q,vs Q,qo Ja,jj,u7,k5;Xk q7;Xd br Ja,c8;B ll ne Ja;Xk nf Q,me Q;Xj u8(){W7{S l=0,n=0;ll a Q;Ww)if(u!=v E w7(Qg||U5<=Qe)++l;X2!w7(v,u)&&Wc<Wh)a K2=qR[v]*x8[u]-qR[u]*x8[v];}sort(a,a+n);ll*p=ne[u];p[l]=0;Z8<n;++k)p[l+Ve=p[l+k]+a[k]R x=nf[u]=V l,Qe),y=me[u]=I l+n,Wh);ll z6=*min_element(p+x,p+y+1);Yd=x;k<=y Vz Ul-=z6;}W7 Ww J l=V nf[u],nf[v]-1),r=I me[u],me[v]-1)X l>r){br[Vo=1e5;M}W f=Xa k){U ne[u][k]+ne[v][Ve;};X6 l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yp r=m;}br[Vo=qv*f(l);}}Xj jo(Y t){jj=.72;u7=.55;k5=.48;q7=4;Z u=0;u<N;++u)Z Vg++v)qo[Vo=ub(Qg?sv(Qg*t-Hl*rv(Qg-c8*br[Vo:-1e9;Hw<q7;K8,Xy=qk;Z Z3++j Wt q=z7%2?qo[j]H5[j]X q>qk)Xy=qk,qk=q;X2 q>Xy)Xy=q D qk<-10)qk=0;if(Xy<-10)Xy=qk;Y&x=z7%2?vs[i]:pl[i];x=.55*x+.45*(u7*Xy+(1-u7)*qk);}}}Xj jx(Yc){Hw<2;K8;Z Z3++j E Yj[z7%2?i:j]==1+Yj[z7%2?j:i]Wb q=z7%2?qo[j]H5[j];qk=V q,qk)D qk<-10 Wb&x=z7%2?vs[i]:pl[i];x=(x+qk)*.5;}}}Xj z2(){q8.Xu N,{}Vu++a Kd&jd=q8[a]H b=0;b<N;++b)if(ub(K1)jd.Z2 b)R qm=I 24,S(jd Y8));partial_sort(jd.Zy,jd.Zy+qm,jd.Qa,Xa x,S y){U qo[a][x]-jj*vs[x]>qo[a][y]-jj*vs[y];});jd.Xc(qm);}pk.Xu(Zn)N*24,0);ji.Xu N,0 Vu++a){ji[a]=Vn q8[a]Y8;Hm(q8[a].Zy,q8[a].Qa,pk.Zy+Qy)a*24);}}Zx uf{S qr Q[16];C Wr c9 Q[16][16],x9 Q[16];Zz vy(){Xb)Qk<qm;j Jz n=0;Z8<qm Vz if(qr[i][k]>=0&&qr[i][k]!=qr[Vr)c9[Vr K2=k;x9[Vr=n;}}S ug(S i,S j,C uh J n=x9[Vr;U n?c9[Vr[(uh*n)>>8]:j Qu qm=0,qj=Wu kq[16]{};Zz ng(Yc,Y k6 E qm==16 J bt=0,ni=-1,mf=Jm ry[16]{};Z8<Ug;++k Kd jd=qr[Xm]H j=0;j<16;j++)ry[j]+=jd[j]==F[Ve;}Z7<16;
i++E ry[i]>ni)ni=ry[i],bt=i;if(kq[i]<kq[mf])mf=i;}qj=ni*10>=N*9?bt:mf;if(k6<kq[qj])U;}kq[qj]=k6;Uc)qr[Vd][qj]=Xq(i+1);qj=(qj+1)&15;qm=I qm+1,16);vy();}};B uf qg;Xk zb Q,zg Q;Xk ui Q,xx Q,na;Xk ga,pn;Xd gb,y4;Xj ke(V9&zk E N<4)U;Xd ev Q,mg Q;Z7+1<N;++i J a=Vd,b=F[i+1];ev[i]=sv(K1 Vk(K1 R mh Yw j=0;j<Xr;j++)mh+=qg.qr[a][j]==b;ui[a]=mh;ev[i]+=gb*(.001+40*s.qn)*mh/16.;mg[i]=ev[i];}na=0;ui[F.back()]Yw Zq if(ui[j]<ga)xx[na++]=j;S gc=((Ug)*58)/100;X7(mg,mg+gc,mg+(Ug))T thr=mg[gc]R q9=0;Uc E i+1==N||ev[i]<thr||i-q9+1>=16||!Vq(16)){Yd=q9;k<=i;++k){zb[Xm]=i-k+1;zg[Xm]=k-q9+1;}q9=i+1;}}}Xk ps Q,xd=0;Xd y5 Q;Xj k7(Yc){B pair<Y,S>xq Q;S n=0;Z8+1<N;++k J a=Xm,b=F[Ve T v=sv(K1 Vk(K1;xq K2={v-V v,y5[a])-k5*vs[b],a};}xd=V 1,I n,N/10));X7(xq,xq+xd-1,xq+n);Z7<xd;++i)ps[i]=xq[i].Xy;}Wk kr(V9&zk,Q0,C qe=0){Zm r0=Vx;Zk b0=Qz(r0 V5,b1=Qz r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Vn(((Zm)b1*Qz N)V5,y;{Yq xb=Yj[ps[((b1 Ws)*Qz xd)Ws]],sx=-Vn((xd!=0)&((b1&0xFFFFu)<16384u));x=(xb&sx)|(x&~sx);}Yq px=F[x];P Zk cs=I qe?qe:24u,Qz ji[px]);Zm r1=Vx R pw=0;if(qe Ht&&(r1 V5<1073741824u J v=qg.qr[px][Vq(Xr)U8 y=X5;}X2!cs||Qz(r1 V5<687194767u)y=Vn(((Zm)Qz r1*Qz N)V5;Yp{Zk k1=1u+Qz(((Zm)Qz r1*cs)V5 R y6=pk[Qy)px*24+Vq(Vn k1)];y=Yj[y6&0xFFFF];pw=y6 Ws D Jv)O Zm r2=Vx R rz=(qe||Qz(r2 V5<2576980378u)?I 6,N):N;S kf=1+Vn(((Zm)Qz r2*Qz rz)V5 J2 lt=x<y;Z5 sd=(r2&1ULL)!=0;if(pw&&((r2>>40)&3ULL))sd=(pw==2)X qe&&((r2>>42)&7ULL)<3ULL J r3=sd?zb[F[y]]:zg[px];kf=r3 Qu a1=sd?x+1:V 0,x-kf+1),b1p=sd?y:x+1,c1=sd?I Ug,y+kf-1):y-1;S b2=sd?I x,y+kf):V y+1,x-kf+1);Vy=0;Vc=lt?a1:y;Vw=lt?b1p:b2;X4=lt?c1:x;zz(Xw;Ye}if(N>=3&&b1<1073741824u J p1=Vq(N),d=1+ue(zk),p2=p1+d;if(p2>=N)O Vy=1;Vc=p1;X4=p2;Vw=-1;vx(Xw;Ye}Zk rl=Qz(Vx V5 R jh=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jh=4+Vq(5)R d=ue(zk),i=Vq(N)J2 fw=(Vx&1ULL)!=0;Vy=0;Vc=fw?i:i-d;Vw=fw?i+jh:i;X4=fw?i+jh+d-1:i+jh-1;if(Vc<0||Vw<=Vc||X4<Vw||X4>=N)O zz(Xw;Ye}V2 r4(V9&zk,Q0,S kk,S uj){Zm r=Vx R x=Vq(N),y X(r&7)<2&&xd)x=Yj[ps[Vq(xd)]]R u=F[x]X(r&24)&&K3)y=Yj[pk[24*u+Vq(1+Vq(I 12,K3)))]X1];X2(r&J0 Ht J v=Va[Vq(Xr)U8 y=X5 U4 y=Vq(N)X Jv)Wl a=I x+1,y),c=V x+1,y)R p=1+Vq(kk),q=1+Vq(kk)X(r&192)Jy)p=zb[F[y]],q=zg[u]X((r>>12)&15)<(C)uj)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U4 b=a+p,d=c+q;if(a<0||b>=c||d>N)Hd;m.j=c;W bu=Vs J x=Xq(i-1),y=Xq(j-1),v=Xq(i),w=Xq(j)H6(y,w),t=sr(x,w),z=H7);};bu(a,c);bu(b,d);V8=(Yi[d]W3[b])*(Ym[c]W8[a])-(Ym[d]W8[b])*(Yi[c]W3[a]);Ye}V2 uk(Ya Qq;Ub<b Vz Z v:xp[Xm])if(X5>=b&&X5<d)O Yd=c;k<d Vz Z v:km[Xm])if(X5>=b&&X5<c)O Ye}V2 mi(Ya Qq;Ub<b Jp+d-b>hi[Xm])O Yd=c;k<d Jp+a-c<lo[Xm])Wl xr=d-c-(b-a)X xr)Yd=b;k<c Jp+xr<lo[Xm]||k+xr>hi[Xm])O U uk(Xw;}Xj ww(Yb Qq;S ul Q;W p=F.Vl;Hm(p+a,p+b,ul);Hm(p+c,p+d,Kq)W9(p+a+(d-c),p+b,(c-b)*Vj);Hm(ul,Kq,p+d-(b-a));Hm(Kq,Kq+(d-c),p+a);s.zf(a,d-1);}V2 jy(Ya){U Vy==2?mi(Xw:Vy==0?vt(Xw:jw(Xw Q2 xe(Yb E Vy==2)ww(Xw;X2 Vy==0)u6(Xw;Yp wv(Xw;Uq);}Q8 xy(Ya,S mj,Y qf=Ur E mj==0)U-Q9)V8*qv;X8 v=wu(s.G,s.qn,Q9)m.pg*0.001)-qf*Q9)V8*qv-Q9)Q1*2e-6;U(Wg+V8>qP&&V8>0)?Yk:v;}Xd u9(V9&zk,S mj Wt vz=Jm nj Yw it=0;it<4000&&nj<600;it++){Hn X!kr(Ql)Wb d=xy(s,m,mj)X d<0&&isfinite(d)){vz+=-d;nj++;}}U nj?(vz/nj)/0.9:1e-6;}B qc je;Xd kg=Yk;Xj qp(Yc E Wg>qP)U;Y f=s.qD(Jj f>kg){kg=f;je=s;}}Zx qb{Y5 qx=1000000;Z5 z8=Zo S qy=0,q0 Q={},qO[K0,zj Q;Yu)Xx fv[528]{},fx[528]{},qo[528]{};Zz nk(Yc){Kp J&w=zj[Xm];w=Xv w+(qO[k
]?2:-1),4,20);}xv(s);Kp)q0[Ve=q0[k]+qO[k];qy=q0[N];}Xk qt(S v,Jl){U V{0,Wc-k,k-U5})Wv ks(Yc,Jl J v=Xm;fv[k]=Wc-k;fx[k]=k-U5;qo[k]=zj[v];qO[k]=qo[k]*qt(v,k)Wv xv(Yc){Kp)ks(s,k)Qu zh(P Q0)Jb qy?q0[Uk]-q0[Vc]:0 Qu ya Yx,S e)P{B P VH id=Ud,7,8,9,10,11,12,13,14,15};VH vz{},bad{}Ka yb=[](P Xx*p)AL{VH Hf}H r=0;r<2;r++){P Xz sh=r?a-b:e-b;Yq to=r?e:b;Z i=r?b:a;i<to;i+=16){VH x=yb(fv+i)-sh,y=yb(fx+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<Xz(to-i);bad|=d>8;vz+=d*yb(qo+i)D!nl(bad))U qx D nl(vz))U 0;VI t=(W4 vz<<16 Ws)+(W4 vz Ws)Uw t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=Xz __attribute__((__vector_size__(16)));Kb yd>Z5 fy(S xf,S to,S sh,S&q3,yd&xz)P{if(xf>to)Ye S i=xf;B P qF id=Ud,7};qF vz{},nm{}Ka yb=[](P Xx*p){qF Hf}Zg;i<=to;i+=8){qF x=yb(fv+i)-Xz(sh),y=yb(fx+i)+Xz(sh);qF d=x>y?x:y;d=d>nm?d:nm;if(i+7>to)d&=id<=Xz(to-i);qF jz=d>Xz(8)X __builtin_memcmp(&jz,&nm,Y1 jz))O vz+=d*yb(qo+i);}q3+=vz[0]+vz[1]+vz[2]+vz[3]+vz[4]+vz[5]+vz[6]+vz[7]Uw!xz(q3);}Kb yd>S xg(Ya,S k8,yd xz)P{if(z8)U 0;P Yf=X4;if(Vy==2 J j=m.j,d=c+1,z=-k8 X!fy(a,b-1,d-b,z,xz)||!fy(j,c,a-j,z,xz)||!fy(b,j-1,d-j-b+a,z,xz))U qx;U z D Vy J Vf[c],u=qt(x,c),v=qt(y,a)X V Qg>8)U qx;U qo[a]*u+qo[c]*v-qO[a]-qO[c]D fx[a]+c-b+1>8||fv[b]+b-a>8)U qx;Yq z=ya(a,b,c+1)Uw z==qx?z:z-k8 Wv jp(Ya,S q3 E z8)U;Yq bv=qy;qy+=q3;Yq a=Vc,c=X4;if(Vy==1){ks(s,a);ks(s,c)U4 Ub<=c;++k)ks(s,k)X qy){Yd=bv?a:0;k<=(bv?c:Ug);++k)q0[Ve=q0[k]+qO[k]X bv&&q3)Yd=c+2;k<=N Vz q0[k]+=q3;}}};Xd gf;B X8 um=0.253,gg=1.29,ye=1.16;B X8 r5=2.4;Xj ml(Yc,S u J i=U6,qm=Wu r=1./(Uu)T xq[24],z3=0.002+100.0*s.qn;S*jd=pk.Vl+24*u;Z v:q8[u]J j=X5,p=Xq(j-1)T u4=sv(Qg Vk(Qg,r6=sv(p,v)Vk(p,v)R dv=Ua(v,i+(i<j)),du=Ua(u,j-(i<j));ll e9,rb;if(i<j){ll om=Yi[j]W3[i+1],pm=Ym[j]W8[i+1];e9=qR[v]*pm-x8[v]*om;rb=om*x8[u]-pm*qR[u]U4{ll om1=Yi[i+1]W3[j+1],pm1=Ym[i+1]W8[j+1],om2=Yi[i]W3[j],pm2=Ym[i]W8[j];e9=om1*x8[v]-pm1*qR[v];rb=qR[u]*pm2-x8[u]*om2 J1 gh=z3*I 0.5,0.06*dv)+Xv 0.65*Y(e9)H0)T gi=z3*I 0.5,0.06*du)+Xv 0.65*Y(rb)H0)R y6=((gh<=gi?2:1)<<16)|v;Y y7=p<0?0:r6-pl[p]T zl=u4-gf*br[Vo-k5*y7-(1-k5)*vs[v]*jj-I gh,gi)-z3*(0.25*abs(i-j)/N)X p>=0)zl-=y4*z3*(ui[p]/16.0)X v==q8[u].front())zl+=.35*z3;Y z=u4*r,reg=z-(vs[v]+pl[u])*r,di=abs(i+1-j),r7=r*br[Vo T pu=rb*(r*qv),pv=e9*(r*qv)T k9=Xv I pu+.1*du,pv+.1*dv),-1.,3.)T xt=.29*I 8.,.2*I du,dv))-.74*Jn.2*du)-.54*Jn.2*dv)T x0=1.9*z+3.02*reg-1.16*V 0.,reg)-1.18*y7*r-1.37*Jn r7);x0+=xt-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q8[u].front());x0-=gg*(p>=0?ui[p]/16.:0.);x0-=ye*(.39*Xv pu,-1.,3.)+.25*Xv pv,-1.,3.)-.24*Xv I pu,pv),-1.,2.)+.71*k9+.51*Xv k9,0.,2.));zl=(1.-um)*zl*(r*4.9)+um*x0-r5*(i+1==j)R k=qm++;X6 k&&xq[k-1]<zl){xq[k]=xq[k-1];jd[k]=jd[k-1];--k;}xq[k]=zl;jd[k]=y6;}}Xd j2(Yc Wt vz=Hj;Z Vg++v)vz+=abs(Y(qR[v])*Ym[N]-Y(x8[v])*Yi[N])*qv;U Xv 0.003*N/(vz+0.1),0.45,4.0);}Xk va Q[32],mm[25][32];Xj mo(S u,C sh J cs=I sh,(C)K3);Z7<32;++i J h=mm[cs][i];va[u][i]=cs?pk[u*24+h]:u;}}Xj mp(C sh){Z7<=N;U0 qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Wt gj=0,g=Jm j Yw i=1;i<=k;++i)g+=Ur/i;Z7<k;++i){gj+=g/k;g-=Ur/(i+1);X6 j<32&&(j+.5)<32*gj)mm[k][j++]=i;}}Z u=0;u<N;++u){mo(u,sh)H Vg++v)qd[Vo=(Jh);}}Xk mr=2,r8=6,ms=3;V2 gk(V9&zk,Q0){Zm r=Vx R u=U3 Zm(Zk(r))*N)V5 X S(r>>Ku(r Ws X1)*na)Ws];X2(r&3)Jy&&xd)u=ps[((r Ws X1)*xd)Ws]R id=0,x=U6,e=va[u][(r>>35)&31]R v=e X1;if(U3 r>>47)&7)<mr Ht){id=((r>>56)*Xr)>>8;v=Va[id]X v<0||Xq(x+1)==v){id=qg.ug(u,
id,(r>>4)&255);v=Va[id U8}e=v Qu y=X5 X Jv)O Z5 x4=x<y;Z5 za=((e Ws)&&((r>>40)&3))?Z5(e U2:Z5(r>>42&1)R kf=1+U3(r>>50 X1)*r8)>>14)X U3 r>>43)&7)<ms)kf=za?zb[v]:zg[u];{if(za?(x+S(x4)<Wc-8||x+S(x4)>U5+8):(y-S(x4)<Qe-8||y-S(x4)>Wh+8))O}if(!(e Ws)&&mr>S(r>>47&7)Ht J bw=id;kf=1;if(za){X6 y+kf<N&&qg.qr[F[y+kf-1]][bw]==F[y+kf])++kf U4{X6 x>=kf&&qg.qr[F[x-kf]][bw]==F[x+1-kf])++kf;}}S z=za?y+kf:x+1-kf;S a=Vc=x4?I x+1,V 0,z)):y;S b=Vw=x4?(za?y:x+1):I x,V y+1,z))R c=x4?V y,I N,z)):x+1;X4=c-1;S i=a?Hq-Kj,j=F[b-1],k=Kc-1],A=Hq],qO=F[b],qN=c==N?N:Kc];Zk g=qd[i][qO]+qd[j][qN]+qd[k][A],h=Vm[i]+Vm[j]+Vm[k];m.pg=S(g&Yt-S(h&Yt;Q1=S(g Xe-S(h Xe;V8=(Yi[c]W3[b])*(Wq)-(Ym[c]W8[b])*(Wp);Ye}Xk kt Q[6],xc Q,gl;Xd gm,ja;B Xx jk Ja;Y2 S vb(Yc,S a,S c Uj=Hq-1],v=Kc-1],Vf[c]Uw jk[u][y]+jk[v][x]-jk[u][x]-jk[v][y];}Xj un(Yc,S u J a=U6+1,n=0,k[6]X a<N)Z z=0;z<K3;z Jz b=Yj[pk[24*u+z]X1]R d=abs(b-a)X!b||d<2 Uh v=F[b-1],Vf[b]R A=Ua(x,b)+Ua(y,a)R qP=Ua(u,b-1)+Ua(v,a-1)R g=vb(s,K1-S(gm*28000*Q9(d)/N+.16*I 9,I A,qP)))Jj n>=6&&g<=k[5]Uh t=I n,5);X6 t&&k[t-1]<g)k[t]=k[t-1],kt[u][t]=kt[u][t-1],--t;k[t]=g;kt[u][t]=y;n=I 6,n+1);}xc[u]=n;}V2 gn(V9&r,Q0,S kk,S uj Uj=Xf(N),x=U6+1 X!xc[u]||x>=N)Wl y=Yj[kt[u][Xf(1+Xf(xc[u]))]]X x>y)Ui(x,y)X!x||x+1>=y)Wl Kt,d=Wu qk=-1e99;Qk<gl;j++){Zm w=Ke R i=1+U3(w V5*kk)V5 R k=(w&15)<(C)uj?i:1+U3(w>>8 X1)*kk)Ws)R A=x-(w&16?i:0),qN=y-(w&16?k:0),qP=A+i,qO=qN+k X!A||A<0||qP>=qN||qO>=N Uh f=w&16?vb(s,A,qN):vb(s,qP,qO);ll zd=(Yi[qO]W3[qP])*(Ym[qN]W8[A])-(Ym[qO]W8[qP])*(Yi[qN]W3[A])T q=f-zd*ja;if(q>qk)qk=q,a=A,b=qP,c=qN,d=qO,V8=zd D!a)Hd;m.j=c;W jf=Vs J x=We,y=F[j-1],v=Vd,w=F[j]H6(y,w),t=sr(x,w),z=H7);};jf(a,c);jf(b,d);Ye}Xd vc[4096];Xk mt,mv;V2 fan(V9&r,Q0,X0 gp,Y&zm){Zm a=Ke,b=Ke R u=U3 Zm(Zk(a))*N)V5 X S(a>>Ku(a Ws X1)*na)Ws];X2!(a&3)&&xd)u=ps[((a Ws X1)*xd)Ws]R i=U6+1,e=va[u][a>>35&31],v=e X1;if(S(a>>46&7)<mr Ht){v=Va[(a>>56)*Xr>>8 U8 e=v Qu j=X5 X i==j||i-1==j)O Z5 za=e Ws&&(a>>40&3)?Z5(e U2:Z5(a>>42&1)X za?Ua(v,i-(i>j))>8:Ua(u,j-(i<=j))>8)Wl x=i==N?N:Vd,y=!j?N:F[j-1];ll q=Yi[j]W3[i],p=Ym[j]W8[i]T qK=qv*qf*p,qJ=qv*qf*q;S kf=S(a>>43&7)<ms?(za?zb[v]:zg[u]):1+U3(a>>50)*mv)>>14)R mn=i<j?(za?j+1:0):j+1,mx=i<j?(za?N:i-1):i-1;if(mn>mx)Wl k=za?I mx,j+kf):V mn,i-kf);Zk l=qd[Vo,h=Vm[u]+Vm[y];X8 z3=Wi;Y th=1/z4,qk=Jm mw=-1;Qh;t<mt;t Jz w=k+(za?t:-t)X w>mx||w<mn)w=za?mn+t-1:mx-t+1;if(w<mn||w>mx)Yz S o=w?F[w-Kj,d=w<N?F[w]:N;Zk ge=l+qd[y][d]+qd[o][x],k8=h+Vm[o]R dg=S(ge&Yt-S(k8&Yt,dr=S(ge Xe-S(k8 Xe T xa=vc[b&4095]*th;Y z=gp+dg*z3-dr*2e-6-(Yi[w]W3 Qi*qK+(Ym[w]W8 Qi*qJ+xa;if(z>qk){qk=z;zm=xa;mw=w;m.pg=dg;Q1=dr;Yz}b>>=12 D mw<0)O k=mw;Vc=I{i,j,k});X4=V{i,j,k})-1;Vw=i+j+k-Vc-X4-1;V8=(Yi[k]W3 Qi*p-(Ym[k]W8 Qi*q;Ye}Xk uq,py;Wk r9(Yb,qb&w,Y xa,X9,RNG&r J Yy=Uk;Z5 zt=b-a<c-b;if(I b-a,c-b)>4||c-a<3)O Zm wx[8]={}Ka&jd=zt?ko:kw;W jf=Xa v Kd*p=&jd[kv*v]H z=0;z<kv;z++)wx[z]|=p[z];}R l=zt?b:a,h=zt?c:b;Yd=zt?a:b;k<(zt?b:c)Vz jf(Xm)R p Q,t Q,n=0,f=0;Z5 my=py&&Xf(16)<py;S kh=-1;Z d=0;d<h-l;d Jz k=zt?l+d:h-d-1,x=Xm;Z5 mz=wx[x>>6]>>(x&63)&1 X!mz&&my&&k==kh){mz=Hk;jf(x)D mz E n>=uq)O t K2=x;if(my&&((zt?zb[x]:zg[x])>1))kh=k+(zt?1:-1)U4 p[a+f++]=x D!n||!f)O if(zt){Hm(F.Zy+a,F.Zy+b,p+a+f);Hm(t,t+n,p+c-n)U4{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hm(F.Zy+b,F.Zy+c,p+a+n)Qu dg=0,de=0,xg=-J4,u=Xq(a-1),v=u;ll po=Yi[a],dc Yw i=a;i<=c;i Jz x=i==c?Xq(c):p[i],y=Xq(i);Zk j=sr
(u,x),k=sr(v,y);dg+=S(j&Xo-S(k&Xo;de+=S(j U2-S(k U2;u=x;v=y;if(i==c)Yz S d=Ua(x,i)X d>8)O xg+=d*w.zj[x];dc+=(po-Yi[Yj[x]])*x8[x];po+=qR[x]D Wg+dc>qP||dg*Xs-de*2e-6-qf*dc*qv+xa<=qa*xg)O Hm(p+a,p+c,F.Zy+a);s.zf(a,c-1);Wg+=dc;s.Gi+=dg;s.Ei+=de;s.k4();w.jp(s,m,xg);Ye}Xd y8[65536],bx,v0;Xk gq,bz;Wk m0(V9&r,Q0,X0 qa,Y&zm J a=(xd&&Xf(4)Jy)?(Yj[Qw]+1)%N:Xf(N)R jh=I N-a,Xf(16)<bz?zb[Hq]]:1+Xf(gq))R b=a+jh,Vf[b-1],fj=0,fk=N-jh;Z i=a;i<b;i++Uj=Vd;fj=V fj,Qe-i+a);fk=I fk,Wh-i+a)H v:km[u])if(X5<a)fj=V fj,X5+1)H U7)if(X5>=b)fk=I fk,X5-jh)D fj>fk)Wl l=Xq(a-1),h=Xq(b)Ka zl=Vs){Zk z=u5(K4 Uw S(z&Yt*Wi-S(z Xe*2.e-6;}T jj=Kf*(Wq),b3=Kf*(Wp)T c0=zl(l,x)+zl(y,h)-zl(l,h)-jj*Yi[a]+b3*Ym[a];C hc=Ke X1;Y qM=bx/z4,ss=Jm q2=-1;Y qk=c0+qM*v0*y8[Ke X1]-I 2.e-3,qa*8);Yd=fj;k<=fk+jh;k++E(k>=a&&k<=b)||(k<a?k:k-jh)<fj||(k<a?k:k-jh)>fk Uh i=Xq(k-1),j=Xq(k)T z=zl(i,x)+zl(y,j)-zl(K4-jj*Yi[k]+b3*Ym[k]T nx=y8[(hc+k)X1]*qM;if(z+nx>qk)qk=z+nx,q2=k,ss=nx D q2<0)O Vc=I a,q2);X4=V b,q2)-1;Vw=q2<a?a:b;zz(Xw;zm=V 0.,ss);Ye}Xk nn,yf Q[12],nr Q;Xj zq(){Ww J n=Wu ud[12]J9{if(qo[Vo<-1e6 Wb x=qo[Vo-jj*pl[u]R t=I 11,n)X n==12&&x<=ud[11])M X6 t&&x>ud[t-1])ud[t]=ud[t-1],yf[v][t]=yf[v][t-1],t--;ud[t]=x;yf[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xk vd;Xd jq,zv,ve;Xd y9,m1,m2,z5;B array<ll,3>m3[24];Xk q5;Xk np,vf;Xd wa;B Vh fz Ja;Xk b4,m4;Kb qM,class qF>AL Y2 Zz swing(qM*A,S x,S y,S W6,S Xy){qM t[528];Yq n=x+y,qS=32/Y1(qM)Ka zm=[](qM*to,P qM*xf,S n,qM jf)AL{S i=0;qF v Zg;i+qS<=n;i+=qS){Zw&v,xf+i,J0;v+=jf;Zw to+i,&v,32)D i<n E n>=qS){Zw&v,xf+n-qS,J0;v+=jf;Zw to+n-qS,&v,32)U4 for(;i<n;U0 to[i]=xf[i]+jf;}};zm(t,A,n,0);zm(A,t+x,y,W6);zm(A+y,t,x,Xy)Q2 ur(Hy Q0,S q3 E w.z8){xe(Xw;U;}Yq a=Vc,x=Vw-a,y=Uk-Vw,n=x+y,e=a+n,q=I x,y)R*p=F.Vl X q<=4){B Wm id=Ud,7};B P VS is=Ud,7}J2 up=x<=y;Yq l=n-q,xf=up?q:-q,W6=up?0:q,cz=a+(up?l:0),hd=up?a:Vw;Yq dO=up?S(Yi[a]W3[Vw]):S(Yi[e]W3[Vw]),dP=up?S(Ym[a]W8[Vw]):S(Ym[e]W8[Vw])R wy[4];Z8<q Vz wy[k]=p[hd+k]R*P TO=(S*)Yi+1,*P TP=(S*)Ym+1;W xr=Xa o)AL{Yq k=a+W6+o;Wm in=id<l-o;P VS is2=is<Xz(l-o)Ka nq=Xa*A,S jf)AL{VI v,w;Zw&v,A+k+xf,J0;Zw&w,A+k,J0;v=in?v+jf:w;Zw A+k,&v,J0;}Ka nu=[&](Xx*A,S jf)AL{VS v,w;Zw&v,A+k+xf,16);Zw&w,A+k,16);v=is2?v+Xz(jf):w;Zw A+k,&v,16)Uw v;};nq(p,0);nq(TO,dO);nq(TP,dP);nu(w.fv,xf);nu(w.fx,-xf);nu(w.qo,0);}X up)Z o=0;o<l;o+=8)xr(o);Yp Z o=(l-1)&~7;o>=0;o-=8)xr(o)R uo=TO[cz-1],up2=TP[cz-1];Z8<q Vz{Yq v=wy[k],z=cz+k;P W&f=yx[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fv[z]=f.e-z;w.fx[z]=z-f.l;w.qo[z]=w.zj[v];}Ub<e Vz Yj[Ul]=k U4{S*z=p+a,t Q X x<y){Zw t,z,Vj*x)W9(z,z+x,Vj*y);Zw z+y,t,Vj*x)U4{Zw t,z+x,Vj*y)W9(z+y,z,Vj*x);Zw z,t,Vj*y);}ll o=Yi[a],r=Ym[a];Ub<e;k Jz v=Ul;W&z=yx[v];X5=k;Yi[Ve=o+=z.o;Ym[Ve=r+=z.p;w.fv[k]=z.e-k;w.fx[k]=k-z.l;w.qo[k]=w.zj[v];}}S bv=Hr;Hr+=q3;if(bv||Hr J q9=bv?Jo[a]:0;Ub<e;k+=8){VS u,v,c;Zw&u,w.fv+k,16);Zw&v,w.fx+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Ys(u,VI);Zw w.qO+k,&d,J0;}Ub<e Vz Jo[Ve=q9+=w.qO[k]X Hr E!bv)fill(Jo+1,Jo+a+1,0)X!bv)fill(Jo+e+1,Jo+N+1,q9);X2 q3)Yd=e+1;k<=N Vz Jo[k]+=q3;Qf Vc)s.u4(Vc-1);s.u4(Vc+y-1);s.u4(X4);Uq);}Zx v1{S yg Q[16],qj=0;Z5 xx=Zo Zz x5(){W7 fill_n(yg[u],16,-1)J9 Qh;t<Xr;t Jz v=Va[t]X v>=0)yg[v][t]=u;}}Zx nv{S i,j,k;}R gs(Yc,S g,nv*he,S c2 E!xx||Xr<4)U 0;Yq u=F[g-1],v=F[g]R m=0,l=0,r=0,k8[4],vr[4],t=qj;W nw=Vs,Jl E i<j?(k<i||k>j):(k>j&&k<i))he[m++]={i,j,k};}X++qj>=Xr)qj=0;W jf=Vs,S t J a=We,b=F[j]R
h=i-1,k=j+1;h=V 0,i-zg[a]),k=I N,j+zb[b]);nw(i,j,k);nw(i,j,h);};Y9 S wz=2;Z z=0;z<Xr;z++){t=(t+1==Xr?0:t+1)R a=yg[v][t],b=Va[t]X a==u||b==v Uh i=a==-1?-1:Yj[a]+1,j=b==-1?-1:Yj[b]X i==-1&&j==-1)M Z5 p=l<wz&&a!=-1&&i!=g+1,q=r<wz&&b!=-1&&j+1!=g;Z x=0;x<l;x++)if(k8[x]==a)p=Zo Z x=0;x<r;x++)if(vr[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nw(g,j,i)X p){k8[l++]=a;jf(i,g,t)D q){vr[r++]=b;jf(g,j,t)D l>=wz&&r>=wz)Yz}U m;}}zw;Zx Tide{S at=2048;Vh gt[32768]R x5(ll c,ll g,ll e)P{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Z5 m5(Ya,Y j3)Jb Vh(at-gt[x5(Wg+V8,s.Gi+m.pg,s.Ei+Q1)])<=32 Wv x6(Yc){gt[x5(Wg,s.Gi,s.Ei)]=++at;}}vu;Xk vg[24][3],b5[24][3];Zx hf{Y zi=0,yh=0,j4,ki,j5,z6=0,rr[Ho,bb[Ho;L rf[Ho,bf[Ho;Zz xv(){zi=0 Wv jp(Yc,Y q1){j4=Xs;ki=Uu T x7 Q;X3(pl,N,rr);X3(vs,N,bb);rr[N]=bb[N]=-1e9;Z8<Ug;k++Uj=Xm,v=F[Ve;C e=Vm[u];x7[k]=pl[u]+vs[v]-(e&Yt*j4+(e Vi Qu x=Ug-V 1,N/J0;X7(x7,x7+x,x7+Ug)T h=x7[x]+.035*ki X!z6)z6=h;Yp z6+=.22*(h-z6);yh=V.03*ki,z6);zi=.855;zi*=Xv.958-q1,0.,.16)*6.25;j5=.70*ki;Z u=0;u<=N;u++)rf[u]=L(rr[u]-yh),bf[u]=L(bb[u]);}Z0 L c3(S u,S v,Zk e)P{Y z=rr[u]+bb[v]-(e&Yt*j4+(e Vi;U L(zi*Xv z-yh,0.,j5));}Z0 Y wb(S x,S y,S z,S A,S qP,S qN,Zk e,Zk f,Zk g,Zk h,Zk i,Zk j)Jb c3(x,qP,e)+c3(y,qN,f)+c3(z,A,g)-c3(x,A,h)-c3(y,qP,i)-c3(z,qN,j);}Z0 Y jf(Ya)P{if(!zi||Vy)U 0.;Yf=X4;S x=a?Hq-Kj,y=F[b-1],z=Kc],A=Hq],qP=F[b],qN=c+1<N?Kc+Kj;U wb(x,y,z,A,qP,qN,qd[x][qP],qd[y][qN],qd[z][A],Vm[x],Vm[y],Vm[z]);}}zr;Zx b6{Zx Way{C Xz a,b;Hp hg{Way fl[2];};hg hh Ja;Zx wc{Xz i,j,x,y;};wc x6(Ya,S g J l=Vc,c=Vw,h=Uk;S zh=g==l?h:g==c?l:c,gu=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xq(zh-1),y=Xq(gu)Uw{(Xz)a,(Xz)b,(Xz)x,(Xz)y}Wv we(wc u E xu)Ui(u.i,u.j),Ui(u.x,u.y)Ka&h=hh[u.i][u.j]R n=2;Jl=0;X6 k<n-1&&(h.fl[k].a!=u.x+2||h.fl[k].b!=u.y+2))k++Zg;k;k--)h.fl[k]=h.fl[k-1];h.fl[0]={(C Xz)(u.x+2),(C Xz)(u.y+2)}Qu f0(Yc,S g,v1::nv*c2,S tc J a=F[g-1],b=F[g]Ka&h=xu?hh[b][a]:hh[a][b]R n=2;Z v=0;v<n;v++Kd q=h.fl[v]X!q.a)Yz S x=q.a-2,y=q.b-2;if(xu)Ui(x,y)R i=x<0?0:Yj[x]+1,j=y<0?N:Yj[y]X i==g||j==g)M W jf=Xa p,S q,Jl E p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;if(k==q||k==p)U;c2[tc++]={p,q,k};}X j<N)jf(g,j,i);X2 i>0)jf(i,g,j);}U tc;}}kl;Y5 MSZ=65536;Zx Memo{Zx Cell{Vh xq,hj;L j6;}gv[MSZ];C hl(Ya){C x=F[Vc]*509+F[Vw],y=F[X4]*509+F[Vw-1];C z=(Xq(Vc-1)+1)*509+Xq(Uk)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gw;Xk jr;Wk ku;Y5 gx=5;Wk zx(Hy Q0,Y j6,X9,S q7 E q7==q5)ku=false,jr=8;C x5=gw.hl(Xw;W&f4=gw.gv[x5/(65536/MSZ)Ws];P Vh gy=x5;L ny=j6;if(f4.xq==gy&&Vh(vu.at-f4.hj)<1024&&j6<=f4.j6+.024*z5)Wl k8=J4;m3[q7]={Wg,s.Gi,s.Ei}Ka no=[]Vn{O}R v=Js,m,k8,no)X v==w.qx)O ur(s,w,m,v);j6-=v*qa;S n0[3]={Vc,Vc+Uk-Vw,Uk}R g=-1;Y gz=1e5;W wf=Xa k E k<=0||k>=N)U;S x=F[k-1],y=Xm;Zk e=Vm[x]T z=(e&Yt*Xs-Hl*((e Xe*.001)-pl[x]-vs[y]X z<gz)g=k,gz=z;}H t=0;t<3;t Jz k=n0[t];wf(k);vg[q7][t]=Xq(k-1);b5[q7][t]=Xq(k);}Yd=q7+1;k<=q5 Vz Qk<3;j Jz x=vg[k][j]X x>=0&&Xq(Yj[x]+1)==b5[k][j])wf(Yj[x]+1)D g>0 Uj=F[g-1],v=F[g]R j5=I K3,m4)R n=I nn,nr[v])T qk=q7?-zv:0.,yl=Wu j7=q7?-zv-m1*z5:0.;Y wg=q7?m2*z5:0.;qw us,vh;S g0=N,g1=N J2 pz=q7&&!ku;Y Xy=qk,kj=0.;S ut=j5+n;S m6=ut?b4:0;v1::nv x9[64]R tc=zw.gs(s,g,x9,gx);tc=kl.f0(s,g,x9,tc);Yu)Xk ci[136],cj[136],ck[136]R ns=0;Yq*qK=F.Vl,*qJ=Yj.Vl;P rq*TO=Yi,*TP=Ym;Z t=tc;t--;Kd&o=x9[
t]X o.i==o.j||o.i==o.j+1)M ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k D m6 J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]H z0=0;z0<ut;z0 Jz z=j5==n?(z0>>1)+((z0&1)?j5:0):z0,i=g,j=g;if(z<j5)j=qJ[pk[u*24+z]X1];Yp i=qJ[yf[v][z-j5]]+1 J2 in=i>j;Yq a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U3 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qh,z=0,kf=1;t<m6;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-kf);ck[ns+1]=I h1[z],k1[z]+kf);ns+=use[z]X++z==ut)z=0,++kf;}}Z t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wm qQ=W4{}+524287;Xg sf=Xs,cf=Kf,pf=qa,sc=.72*z5,sl=zr.j4,li=zr.j5,st=zr.zi,rm=j6;Yq*lk=(Yq*)Vm,*jn=(Yq*)qd;W f5=[](VI x)AL{U Ys(x,VF);}Ka m7=[Kv,q-(q>0?W4{}+1:W4{}))Uw q==0?W4{}+N:x;}Ka ym=[Kv,q+(q==N))Uw q==N?W4{}+N:x;}Ka w0=[&](VI x,VI y,VI e)AL{VF z=(VF)qu(zr.rf,x)+(VF)qu(zr.bf,y)-f5(e&qQ)*sl+f5(W4((VU)e Xe)*2e-6f;z=z>0?z:(VF){}Uw z<li?z:(VF){}+li;};Yu)B L wh[136];B C Wr z7[17];{Xg gz=L(j7)-1e-6f;Qh;t<ns;t+=8){Wm qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),rc=qE<qI?qE:qI,hn=qE+qI-rc,qG=rc<K?rc:K,qO=hn>K?hn:K,qN=qE+qI+K-qG-qO;VI ok=(K!=rc)&(K!=hn)&~((qG==Vc)&(qO==Uk)&(qN==n0[1])Jj!w.z8)ok&=(f6(w.fx,qG)+qO-qN<=8)&(f6(w.fv,qN)+qN-qG<=8);Wm x1=m7(qE),y1=ym(qE),x2=m7(qI),y2=ym(qI),x3=m7(K),y3=ym(K);Wm f1=qu(jn,x1*505+y2),f2=qu(jn,x2*505+y3),f3=qu(jn,x3*505+y1);Wm l1=qu(lk,x1),l2=qu(lk,x2),l3=qu(lk,x3);P VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wm po=qu(TO,qE),pp=qu(TP,qE);VF m8=rm+f5(W4(A&(VU)qQ)-W4(qC&(VU)qQ))*sf-f5(W4(A Xe-W4(qC Xe)*2e-6f-(f5(qu(TO,K)-po)*f5(qu(TP,qI)-pp)-f5(qu(TP,K)-pp)*f5(qu(TO,qI)-po))*cf;if(Hr)m8+=pf*f5(qu(Jo,qO)-qu(Jo,qG)Jj st){ok&=m8+sc>gz;m8+=st*(w0(x1,y2,f1)+w0(x2,y3,f2)+w0(x3,y1,f3)-w0(x1,y1,l1)-w0(x2,y2,l2)-w0(x3,y3,l3));}*Yl(wh+t)=m8;z7[t>>3]=m9(ok&(m8>gz));}}Qh;t<ns;t+=8){for(C f=z7[t>>3];f;f&=f-1 E wh[t+Us(f)]<=L(j7)-1e-6f)M Yq q=t+Us(f),i=ci[q],j=cj[q],k=ck[q],a=I K4,b=V K4,qG=I a,k),qO=V b,k),qN=a+b+k-qG-qO;Yq xi=i?qK[i-Kj,yi=i<N?qK[i]:N,xj=j?qK[j-Kj,yj=qK[j],xk=k?qK[k-Kj,yk=k<N?qK[k]:N;P ll po=TO[i],pp=TP[i];qw h;h.a=qG;h.b=qN;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zk e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vm[xi]+Vm[xj]+Vm[xk];h.pg=S(A&Yt-S(qC&Yt;h.ph=S(A Xe-S(qC Xe T m8=j6+h.pg*Xs-.000002*h.ph-h.dC*Kf;S d=w.zh(h)T b7=0;if(zr.zi E m8+qa*d+.72*z5<=j7)M m8+=b7=zr.wb(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vm[xi],Vm[xj],Vm[xk])D m8+qa*d<=j7 Uh p=Js,h,d,Xa z){U m8<=qa*z+j7;}Jj p==w.qx||m8<=qa*p+j7 Wb f7=j6+xy(s,h,1,qf)+b7;Y j3=f7-qa*p;if(j3<=j7)M array<ll,3>xq{Wg+h.dC,s.Gi+h.pg,s.Ei+h.ph}R ix=q7;X6 ix<=q5&&m3[ix]!=xq)ix++X ix<=q5)M if(j3>0 E vu.m5(s,h,j3)||!ql(s,h))M W b8=kl.x6(s,h,g)X q7&&jr){--jr;if(zx(s,w,h,p*qa,W0(b8);Ye}}kl.we(b8);ur(s,w,h,p);Ye}{W n5=Xa x,S y,Zk e E x==N||y==N)U 0.;Y q=Wy Uw q-(e&Yt*Xs+Hl*((e Xe*.001);}T c2=V{n5(xi,yj,e1),n5(xj,yk,e2),n5(xk,yi,e3)});j3+=I wg,y9*c2)X j3<=(pz?Xy:qk)Uh x=qK[qG],y=qK[qO-1]X Vh(np-fz[x][y])<vf)j3-=wa*z5;if(j3<=(pz?Xy:qk)||!ql(s,h))M if(j3>qk E pz)vh=us,Xy=qk,kj=yl;qk=j3;us=h;yl=f7;g0=x;g1=y;}X2 h.a!=us.a||h.b!=us.b||h.c!=us.c){vh=h;Xy=j3;kj=f7;}j7=V j7,(pz?Xy:qk)-wg);}Qf us.b){b6::wc fl=kl.x6(s,us,g)X zx(s,w,us,yl,W0(fl);Ye}fz[g0][g1]=np;if(vh.b&&!ku){ku=Hk;b6::wc fl=kl.x6(s,vh,g)X zx(s,w,vh,kj,W0(fl);Ye}}}}qw n6;n6.a=Vc;n6.c=X4;n6.b=n0[1];n6.dC=-V8;n6.pg=-m.pg;n6.ph=-Q1;ur(s,w,n6,-v);f4={gy,Vh(vu.at),ny};O}Zx ta{S w1=0,n Q,zo Q;Zz jp(Yc){++w1 Xh Uj=Xm,v=Xq(k+1)X n[u]&&zo[u]==v)n[u]++;Yp n[u]
=1,zo[u]=v;}}Y zi Yr Jb n[a]&&zo[a]==b?Jn Y(n[a])/V w1,1)):0.;}}xm;Zx wi{using b9=Zm;Y5 qQ=3841,qL=8192,K=12288,qI=4096;Zx Arc{Xz v,kh;Hp db{S ho,qr;Y wh;Hp hp{b9 xq;S tb;ll yo;b9 rd;Hp Map{hp v2[qQ+1]R qm=Jm jd[qL]={};Xx W6[4][qI],qr[4][qQ+1];Zz xv(){qm=0;Uv(jd,0,Y1(jd));Uv(W6,0,Y1 W6)Qu qj(b9 x){C g=(x*0x9e3779b97f4a7c15ull)>>(64-13);X6 jd[g]&&v2[jd[g]].xq!=x)g=(g+1)&(qL-1)Uw g Qu jf(b9 x,b9 rd=0 J&i=jd[qj(x)]X!i){i=++qm;v2[i]={x,-1,0,rd}H b=0;b<4;b++Kd&w=W6[b][(rd>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}U i;}}td[2];db g3[2][K];Arc te Q[K];Xx p[qQ]Q;b9 xq Xl,w6[qQ],gy Q,tf[qQ]R n=Jm size=3840;Y q9=0.283,qr=q9;wi(){RNG r(93979)H z=0;z<512;z++){xq[z]=(Ke&~511ull)|z;if(z<505)gy[z]=Ke&~(b9(qI-1)<<((z&3)*12));}}Zz ng(Yc,Y q1 E q1<qr||n>=size||n>=qQ-1)U;X3(F.Vl,N,p K2);qr+=(.985-q9)/size Wv uu(Z4,Y jz,S yp=0,Y qf=1.){X3(F.Vl,N,p[n])R r=n+1-yp Y3(w6,r,0)Y3(tf,r,0);Map*x=td,*y=td+1;db*u=g3[0],*v=g3[1];x->xv();x->v2[x->jf(0)].tb=0;u[0]={N,-1,0}T j4=Wi;Y qk=Q5;S end=-1,hq=-1;Y zm=0;W w=[&]Yr{Zk h=qd[a][b]Uw(h&Yt*j4-(h Vi;}R by[qQ]Xh E!(k&3)&&Yv>jz)Yz y->xv()H j=0;j<r;j Jz v=p[j+yp][k];w6[j]^=xq[v];tf[j]^=gy[v];by[j]=y->jf(w6[j],tf[j])Qu q=Jm bw=Xm,y4=k?F[k-Kj;zm+=w(y4,bw)W3[k]*x8[bw]*qv*qf;Z h=1;h<=x->qm;h++){hp&xf=x->v2[h]X xf.tb<0)M Z b=0;b<4;b++)Z t=y->W6[b][(xf.rd>>(12*b))&(qI-1)];t;t=y->qr[b][t]){b9 q3=xf.xq^y->v2[t].xq;S z=q3&511 X(z&3)!=b||z>=N||q3!=xq[z]||lo[z]>k||hi[z]<k Wb f7=-1e30;S arg Yw i=xf.tb;i>=0;i=u[i].qr Wt f=u[i].wh+w(u[i].ho,z)X f>f7)f7=f,arg=i;}f7-=xf.yo*x8[z]*qv*qf;hp&to=y->v2[t];to.yo=xf.yo+qR[z]X q>=K)M te[k][q]={(Xz)z,(Xz)arg};v[q]={z,to.tb,f7};to.tb=q;if(t==by[r-1]J zo=k+1<N?F[Ve:N;Y f=f7-zm+w(z,zo)-w(bw,zo)X f>qk)qk=f,end=k,hq=q;}++q;Qf!q)Yz Ui(Qg;Ui(x,y)D end<0)U;W p3=F;Yd=end;k>=0;k--Kd a=te[k][hq];hq=a.kh;p3[k]=a.v D zy(p3)&&d7(p3)>s.qD()+Q5 E ju(p3)<=qP)s.xv(p3),U1 X2 qf<2.5&&Yv<jz)uu(s,jz,yp,qf==1.?1.5:2.5);}}};B wi fm;Zx Flow{Zm wj Q[8]={};Xx kh Q={},k9 Q={}R wk=Wu ur=1.,hr=1.,uv=1.,uw=-1.;Zz p4(Yc,Y qs J ht=0,jf=0,g4=0 Xh Uj=Xm,v=k==Ug?N:F[Ve;Zm&jd=wj[u][v/64],h=Jk(v&63);ht+=v!=kh[u];jf+=!(jd&h);jd|=h;g4+=I 12,abs(k9[u]-k));k9[u]=k;kh[u]=v D++wk==1)U;Y z=ht+.03*N;ur+=.2*Q9(ht)/N-ur);hr+=.2*(jf/z-hr)T tj=Xv g4/(9.*z)-(1.23-.46*qs),-.55,.55);uv=exp(0.5625*tj)T n7=hr;if(uw<0&&qs<jq&&qs>=.18&&n7<0.07){uw=qs;jq=qs;}}}vv;Zx tk{S yq=1,n9=12,g5=5;S g6=2048,uj=5;Y w2=.35,q9=.28;Zx tl{ll zd;Y xq;S md,j3,g7,q3;Hp hu{tl a[16]R n,cb;Zz cz(tl q J j=n++;X6 j&&a[j-1].xq<q.xq)a[j]=a[j-1],--j;a[j]=q;}Hp f8{Hn;S hv=0,q3=Wu zl=0,xq=0;};Xd cd(Y amp,C uh,S u,Ko amp*y8[((uh^C(u*509+v))*0x9e3779b9u)Ws];}Z5 ce(Yc,P qb&w,S h,X9,Y xa,Y f9,C uh,f8&p3){hu x4[41],zt[41]R wl[2]={};X8 j4=Wi J2 dd=jt+s.G>=1.;Yq f=F[h-1],t=F[h];C z6=qd[f][t]H za=0;za<2;za Jz n=za?N-h:h;W cg=za?zt:x4;Z vi=0;vi<=I n-1,n9);vi Jz i=za?h+vi:h-vi;S u=za?Vd:We X Ua(u,h-1+za)>8||(!vi&&yq==2))M W&q=cg[wl[za]];q.n=0;q.cb=u X!vi)q.cz({0,0,h,0,0,0});Yp Z jh=1;jh<=I n-vi,g5);jh Jz c=za?i+jh:i-jh;Hn;Vc=za?h:c;Vw=i;X4=(za?c:h)-1 X!ql(Xw)Yz S q3=Js,m,J4,[]Vn{O}Jj q3==w.qx Uh p=c?Kc-Kj,d=c<N?Kc]:N;C k8=qd[p][d]+qd[We][Vd];C x0=za?qd[p][t]+qd[We][d]:qd[p][Vd]+qd[f][d]R g=S(x0&Yt-S(k8&Yt,r=S(x0 Xe-S(k8 Xe;ll df=(Yi[Uk]W3 Qi*(Ym[i]W8[Vc])-(Ym[Uk]W8 Qi*(Yi[i]W3[Vc]);q.cz({df,g*j4-r*.000002-df*Kf-q3*qa,c,g,r,q3})D q.n)++wl[za];}}Qm<wl[0];a++)Z b=0;b<wl[1];b++Kd&x=x4[a]Ka&y=zt[b]R u=x.cb,v=y.cb X
(u==f&&v==t)||(yq==3&&u!=f&&v!=t))M C e=qd[Vo R g=S(e&Yt-S(z6&Yt,r=S(e Xe-S(z6 Xe T tn=g*j4-r*.000002+xa;Y tq=cd(f9,uh,Qg T vj=Qx;Z7<x.n;U0{W&l=x.a[i]X dd&&l.xq+y.a[0].xq<vj)Yz Qk<y.n;j++Kd&z=y.a[j]X dd&&l.xq+z.xq<vj)Yz Hn;Vc=l.md;X4=z.md-1;Vw=U6+1;m.j=X5;m.pg=g+l.j3+z.j3;Q1=r+l.g7+z.g7;V8=l.zd+z.zd;S q3=l.q3+z.q3;Y d=U9,qf)-qa*q3;if(d+xa<=0 Wb qy=d+xa+tq;if(qy>p3.xq)p3={m,h,q3,d,qy},vj=Qx;}}}U p3.hv!=0;}Xj dh(Hy f8&p3 Kd&m=p3.m;S h=p3.hv;W b=F.Zy X Vw<h)rotate(b+Vc,b+Vw,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uk);K6;Uq);w.jp(s,m,p3.q3);}Z5 g8(Uo J h=1+Xf(Ug)X xd&&Xf(8)<uj)h=I Ug,Yj[Qw]+1);f8 a;C uh=Ke X!ce(s,w,h,Ut,vc[uh&4095]/z4,w2/z4,uh,a))O dh(s,w,a)X!Hr)U1 Ye}};Xj jl(Yc){Qm<N;++a){y5[a]=-1e9;Z c:q8[a])y5[a]=V y5[a],sv(a,c)Vk(a,c)-k5*vs[c]);}}Xj ch(Z4,qb&w,C qe){xu=!xu;Ui(qR,x8);Ui(km,xp);Ui(kw,ko);reverse(ua.Zy,ua.Qa);Xb J l=lo[i];lo[i]=Ug-hi[i];hi[i]=Ug-l;yx[i]={S(qR Qi,Jf};Ui(pl[i],vs Qi;xc[i]Yw j=0;j<i;j++){Ui(SR[i*N+j],SR[j*N+i]);Ui(jk[Vr,jk[j]Qi;Ui(br[Vr,br[j]Qi;Ui(qo[Vr,qo[j]Qi;Ui(fz[Vr,fz[j]Qi;}}Qh;t<Xr;t Jz a Q Y3(a,N,-1)J9{S v=Va[t]X v>=0)a[v]=u;}W7 Va[t]=a[u];}qg.vy()Ka g9=[&](qc&x){reverse(x.p.Zy,x.p.Qa);x.Wd;};Ui(zb,zg)X xm.w1){ta mg{};mg.w1=xm.w1 Y3(mg.zo,N,-1 Vu a Jz b=xm.zo[a]X b>=0)mg.zo[b]=a,mg.n[b]=xm.n[a];}xm=mg D vv.wk J k8 Q Y3(k8,N,N Vu a++){k8[vv.kh[a]]=a;vv.k9[a]=Ug-vv.k9[a];}X3(k8,N,vv.kh Vu a++){vv.wj[a][N/64]&=~(Jk(N%64))H b=0;b<a;b++Kd&x=vv.wj[a][b/64]Ka&y=vv.wj[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jk(b%64),y^=Jk(a%64);}}}g9(s);g9(je);w.xv(s)Xh)Jo[Ve=Jo[k]+w.qO[k];Z7<fm.n;U0 reverse(fm.p[i],fm.p[i]+N)R dj Q,dk Q;W7{S a=Qe,b=Wh H v:km[u])a=V a,X5+1)H U7)b=I b,X5-1);dj[u]=a;dk[u]=b;}X8 wb=.47,dis=.65,zd=.72;W7 Ww)if(qo[Vo>-100. J i=U6,j=X5;W wm=Xa a,Jl,S d J q2=k-(d<k)T ya=Y((Yi[k]W3[d])*x8[a]-(Ym[k]W8[d])*qR[a])*qv;S kf=V 0,V dj[a]-q2,q2-dk[a]))Uw zd*Xv ya,-.4*z5,2.*z5)+dis*z5*Jn.24*kf);}T r7=I wm(u,j,i),wm(v,i+1,j));qo[Vo=sv(Qg*s.qn-Hl*rv(Qg-.075*br[Vo-wb*(r7+z5*.55*abs(i-j)/N);}jx(H8);s.Wd;je.Wd;jl(s);k7(s);}Y5 v3=32,wn=5;B Y9 Y w3=.29,ts=1.3;Wk hw(Uo Uj=Xf(N)X xd&&Xf(3)Jy)u=Qw R Hg(Xf(3)Jy&&nr[u]){v=u;u=Wa,5))]Qu b=U6+1,c=X5 X b+2>c)Wl l=I b,1+Xf(wn)),q=I N-c,1+Xf(wn)Jj Xf(2))l=zg[u]X Xf(2))q=zb[v]R a=b-l,d=c+q;if(a<0||d>N)Wl fj=V{b+1,Qe-4,Wc-5}),fk=I{c-1,Wh+6,U5+5}Jj fk<fj)O ll qG=Wp,qB=Yi[d]W3[c],qK=Wq,qJ=Ym[d]W8[c]R Vf[d-1],i=a?Hq-Kj,j=d==N?N:F[d],f=F[b],t=Kc-1];C jf=qd[i][f]+qd[t][j]+qd[Vo;C sub=Vm[i]+Vm[u]+Vm[t]+Vm[y]T ul=ts/z4;Y qk=0;tk::f8 p3;Z h=fj;h<=fk;h Jz k=F[h-1],z=F[h];C A=jf+qd[k][x]+qd[y][z],B0=sub+Vm[k];Hn;Jr=b;m.j=c;X4=d-1;m.pg=S(A&Yt-S(B0&Yt;Q1=S(A Xe-S(B0 Xe;V8=(Yi[h]W3[b])*qK-(Ym[h]W8[b])*qG+(Ym[c]W8[h])*qB-(Yi[c]W3[h])*qJ;Y kj=vc[Ke&4095]*ul;Y re=m.pg*Wi-Q1*2.e-6-V8*Kf+kj;if(re+qa*J4<=qk)M qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;W no=[]Vn{O}R x4=Js,p,w.zh(p),no)X x4==w.qx Uh zt=Js,p2,w.zh(p2),no)X zt==w.qx Wb q3=U9,qf)+kj-qa*(x4+zt)X q3<=qk||!ql(s,p)||!ql(s,p2))M qk=q3;p3={m,h,x4+zt,q3,q3}D!p3.hv)O tk::dh(s,w,p3)X!Hr)U1 Ye}Zx Drift{Xz hx[32]Q;S at=Wu tt=-1;Y p4(Yc,S n,Y ba,S jv,Y vk,Y jj J v4=0,x5=at++%n;Xb Uj=Vd,v=Xq(i+1);v4+=hx[x5][u]!=v;hx[x5][u]=v D at<=n)U 1.;Y v5=(v4+.05*N)/(jv+.05*N)T bw=(N*(1.-exp(-vk*8192*n*.46/N))+.05*N)/(ba+.05*N)T rel=Xv v5/bw,.35,2.5)X tt<0)tt=rel;tt+=.17*(rel-tt)Uw pow(tt,jj);}}tu;Zx Purse{Y c Q,p Q,ea Q,bb Q;Zz x0(){X3(pl,N,ea);X3(vs,N,bb);X3(pl,N,c);X3(vs,
N,p)Wv tv(){X3(ea,N,pl);X3(bb,N,vs)Wv cl(Yc Wt xr=.05;Y um=.92;Y kn=.1;Z i=1;i<N;i++Uj=We,v=Vd;C q=qd[Vo T cm=(q&Yt*Xs-(q Vi;Y c4=cm-c[u]-p[v]T d=xr*Xv c4,-z5,z5)T r=.5;c[u]+=r*d+kn*xr*(ea[u]-c[u]);p[v]+=(1.-r)*d+kn*xr*(bb[v]-p[v])J1 y=0;Xb){pl[i]=ea[i]+um*(c[i]-ea Qi+y*.5;vs[i]=bb[i]+um*(p[i]-bb Qi+y*.5;}}}vl;Zx hz{Y vm=-0.9926;Z5 cn(Ya,Y re,Y xa,Y q1,X0 yr,Z5 h0,P qb&w,Y qa E re+xa<yr-1.78*z5)O W x7=Kw=qd[x][y]Kx)/z5;};Yf=Uk;Y d0=x7(a-1,b),d1=x7(b-1,c),d2=x7(c-1,a)T h=V{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})T q=(re+xa)/z5;Y xq=(0.37025)*(1.)+(0.1487)*(q1)+(1.2146)*(1./(z4*z5))+(0.09235)*(Jn xa/z5))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xv V8*Kf/z5,-1.,1.))+(-0.46725)*Q9(q1>=jq))Ka wy=Kw=Vm[x]Kx)/z5;}T p0=wy(a-1,a),p1=wy(b-1,b),p2=wy(c-1,c);xq+=(1.4348)*(V{p0,p1,p2}));xq-=(0.273175)+.9926;Z5 tw=xq>=vm;vm=Xv vm+.0022*(tw-(.72*(.45+q1))*h0),-6.,2.)Uw tw;}}bc;Zx rg{Y5 jg=8;S at Q,ys=0,n=0,vg Q;qc wx;qb bd;Zz js(S u E u>=0&&at[u]!=ys)at[u]=ys,vg K2=u Wv cp(V9&r){++ys;n=0;js(xd&&!(jg&J0?Qw:Xf(N))R ut=I N,jg&1?8:jg&2?55:20)X jg&4 J l=Xv Yj[vg[0]]-Xf(ut),0,N-ut)H j=l;j<l+ut;j++)js(F[j])Uw;}Qh;n<ut&&t<n;t++Uj=vg[t],a=U6,v=Xq(a+1)X jg&8){js(v);js(Xq(a-1));}Qk<3;j++E K3 J y=pk[24*u+Xf(I 6,K3))]X1;js(Xq(Yj[y]-1))D v>=0&&nr[v])js(Wa,6))])D Xr J y=Va[Xf(Xr)]X y>=0)js(Xq(Yj[y]-1));}}}Z5 kr(V9&r,Q0 Uj=vg[Xf(n)],i=U6+1,j;if(i<N&&nr[Vd]&&Xf(2)J v=Vd;j=i;i=Yj[Wa,7))]]+1 U4{S Hg(Xr&&Xf(6)Jy)v=Va[Xf(Xr)U8 j=X5 D i==j||i==j+1)O Z5 za=Xf(2)R jh=Xf(2)?1:Xf(2)?1+Xf(5):za?zb[F[j]]:zg[We]X i<j){Vc=za?i:V 0,i-jh);Vw=za?j:i;X4=(za?I j+jh,N):j)-1 U4{Vc=j;Vw=za?I i-1,j+jh):V j+1,i-jh);X4=i-1 D Vw==Vc||Vw>X4)O zz(Xw;Ye}S fy(Uo,Y q4){cp(s,r)R tx=jg&16?256:jg&64?4096:1024;S wo=0,p5=0;wx=s;bd=w;W jk=[&](){U s.qD()-qa*Hr-(qf-1.)*Wg*qv;}T Q6=jk()T k8=zv;Z8<tx;++k E!(k&255)&&Yv>q4)Yz Y t=(jg&128?.95:jg&256?2.85:1.78)/z4;t*=V.12,1.-Y(k)/tx);Hn X!kr(s,r,m)Uh zh=J4 T xg=U9,qf)T j6=xg+vc[Ke&4095]*t X!(jg&512))j6+=zr.jf(Xw X j6+zh*qa<=-(jg&1024?.6:.28)*z5||!ql(Xw Uh d=Js,m,zh,[]Vn{O}Jj d==w.qx)M if(j6>d*qa E vu.m5(s,m,j6-qa*d))M ur(s,w,m,d)U4{zv=t*ve;q5=vd X!zx(s,w,m,j6,Ut,q5))M}++wo;Hx X!Hr)qp(s)T q=jk(Jj q>Q6){wx=s;bd=w;p5=wo;Q6=q;Qf!(jg&2048)||!wo){s=wx;w=bd U4 p5=wo;zv=k8;if(p5){Hx;}U!!p5;}}j8;Xd ty=.5;Xj cq(Z4,RNG&zk,Y q4,Y w2=Ur,Y mu0=Hj E w2>.5&&N>=50)jo(Ur/V Ur,jt+s.G));vl.x0();zr.xv()T vn=.12;X8 eb=0.11,tz=1,t1=0.982,CH=0.059,h2=.058;Yq yq=1,kk=4,uj=6;X8 cr=1.82,w4=.35,h3=0.747;gl=2;gm=.6;Y qq=1./pe;ja=29000/(qq*100+Hl);Uc){xc[i]Yw Z3++j)jk[Vr=S(ja*(qq*sv(K4-Hl*rv(K4));}ja*=qv;X8 ec=0.874,mw=1.4,rho=.27,ct=.05;Y tt=-1;S ux Q;Xb)ux[Vd]=Xq(i+1)R t2=8;Yq ed=256;bx=1.18;v0=1;gq=7;bz=5;if(N>=50)for(Y&d:y8 Wt u=(Vq(1048576)+.5)/1048576.;d=-log(-log(u));}y9=.82;m1=.34;m2=.7;z5=Uu;vd=12;ve=1.63;b4=30;m4=5;jq=.039;X8 cu=0.76,ee=1,bg=1.5;Yq mh=8;wa=.30;vf=3;X8 ef=2.52;nn=m4;if(nn&&N>=50)zq()T qs=0;X8 h4=ef*1.875,dm=.018;Yq eg=7;uq=4;py=6;mt=4;mv=r8;Z7<4096;U0 vc[i]=-log((i+.5)/4096.);ga=13;pn=4;mr=2;r8=6;ms=6;gb=1.5;y4=.06;gf=.05 J2 t3=N>=20,qz=w2>0.5;if(qz){Xr=qg.qj=0 Y3(zb,N,1)Y3(zg,N,1)J1 z3=0.001+38.0*I 0.01,s.qn)T T0=t3?z3*(qz?0.38:0.135):w2*u9(s,zk,1)T h5=t3?z3*0.055:T0*1e-4;Y z4=Ur/T0,h6=Hj;long zo=Wu q9=Yv X w2>.5)q9-=ty/(1-ty)*(q4-q9)T cv=Ur/V 1e-9,q4-q9);U1 long zn=0,q6=0;qb xt;qc eh;Y t4=Yk;S ei=0 Zg P W&jd:xp)ei+=S(jd Y8);P C qe=N<50?0u:(4*ei<N
?6:13);Yq fq=15-yq;if(qe)mp(qe),s.Wd;F.reserve(N+16);Z5 j9=Qb&&Wg<=qP;if(j9){fill_n(xt.zj,N,4);xt.xv(s);xt.z8=Hk;W7 if(Qe||Wh!=Ug)xt.z8=Zo}Y p6=Ur;S zs=0;X8 ej=(Qb)?j2(s):Hj;Y qa=Hj,qf=Ur;W ka=[&](){j9=Zo if(!Wo)U;W p=pd(F)X zy(p)&&ju(p)<=qP)s.xv(p);Yp s=je;Wo=0;U1}R p7=0,h7=0,ek=Wu v6=.625;Y wp=.385;Y9 Y h8=.92,t5=1.1,t6=.28;Y9 S bh=15;RNG yt(zk.s^0xd6b88aa9476ULL);B tk bi;RNG t7(zk.s^0xabb195c18ULL)Zg;;q6++E(q6&255)Jy Wt t=Yv;np=1+vf+S(q6>>10)X t>q4)Yz Y q1=(t-q9)*cv;qs=q1;vd=q1<.44?12:12;t2=q1<.42?10:11;mr=3+(q1<.45?-1:1)*1;if(j9&&q1>=wp&&q1<.956&&!(q6&16383)){wp+=.25;vn=q1;vl.tv();ch(s,xt,qe);zw.x5();vl.x0();t4=-1e20;W t8=[](W jd J kh Q Y3(kh,N,-1);Xb)if(jd[i]>=0)kh[jd[i]]=i;X3(kh,N,jd);};t8(ux);Z8<I bh,tu.at)Vz t8(tu.hx[k])D j9&&q1>=vn){vn=q1+.052;if(q1>=.12&&q1<.959)zr.jp(s,q1);Yp zr.zi=0. D j9&&j8.jg&&q1>(j8.jg&4096?.58:.12)&&q1<.958&&!(q6&(j8.jg&8192?4095:j8.jg&16384?32767:16383))){zn+=j8.fy(s,xt,yt,z4,Ut,q4)D j9&&q1>=w3&&!(q6&(v3-1)))Qk<V 1,256/v3);j++)zn+=hw(s,xt,zk,z4,Ut)X j9&&bi.yq&&q1>=bi.q9&&q1<.982&&!(q6&(bi.g6-1))&&bi.g8(s,xt,t7,z4,Ut))++zn;if(Qb&&q1>=.08+xm.w1*.15)xm.jp(s)X Qb&&!(q6&16383))vv.p4(s,q1)X Qb E!fm.n&&q1>=fm.qr){vl.tv();jo(s.qn);jx(H8);vl.x0();}fm.ng(s,q1)D Qb&&q1>=v6&&q1<.975&&!Jt){v6+=.085;qc b=je;Y f=kg;fm.uu(b,q4,V 0,fm.n-960)Jj kg>f+Q5&&kg-s.qD()+qa*Wo>(qf-1)*(je.zd-Wg)*qv){s=je;s.Wd X j9){Wo=0;xt.xv(s);}Qf N>=20&&(q6&16383)Jy E!q6||(q6&Xo==0)jl(s);k7(s)D qe E q1>=.03 E!(q6&4095))vl.cl(s)D K5)ke(s,zk)X qz&&(q6&4095)Jy Wt f=s.qD()-qa*Wo;if(f>t4){eh=s;t4=f D(q6&(zw.xx?32767:Xo)Jy E zw.xx&&Xr==16 E!(p7%8))qg.qj=12+ek++%4;X2!(p7%2))qg.qj=6+h7++%6;Yp qg.qj=p7/2%6;}p7++;qg.ng(eh,t4);zw.x5();t4=Yk;Qf(q6&511)Jy Uj=U3 q6>>8)%N);ml(s,u);ml(s,(u+1)%N);un(s,u);un(s,(u+1)%N);mo(u,qe);mo((u+1)%N,qe)D qz)qf=Ur+w4*ej*V Hj,Ur-q1/h3);X2 mu0>Hj)qf=Ur+mu0*V Hj,Ur-1.2*q1)D j9 Wt u=q1/t1;if(u>=Ur)ka();Yp{if(q6&&!Wo)++zs;if(q6&&K5){p6=Xv p6*exp(.10*(CH*.18-zs/32.0)),.04,4.0);zs=0 X!xt.z8&&(q6 X1)Jy)xt.nk(s);}qa=z3*.075*.25*p6*pow(2.0/.075,u*u);Qf t3&&q6&&K5 Wt h9=(zn-zo)/8192.0;Y em=qe&&qz?h2:0.01;Y vk=cr*(qe?1.2:Ur)*(qz?0.019:0.003)*pow(em,q1*(1+eb*(1-q1))*tz)R p8=0;Xb J&h=ux[Vd],v=Xq(i+1);p8+=h!=v;h=v J1 ba=N*(1-exp(-mw*vk*8192/N))T v5=p8/(ba+.02)X Qb){v5*=vv.uv;if(q1>=t6)v5*=t5*tu.p4(s,bh,ba,p8,vk,h8)D tt<0)tt=v5;tt+=(v5-tt)*rho;Y xr=Xv-ct*log(.025+ec*tt+(1-ec)*h9/(vk+1e-6)),-.06,.06);h6=Xv h6+xr,-1.8,Ur);zo=zn;}z4=Ur/(T0*pow(h5/T0,q1)*exp(h6));}zv=ve/z4;Hn;Y zm=-1;if(qe&&q6%ed==0 E!m0(Ql,z4,qf,j9?qa:0,zm))M}X2 qe&&(zk.s>>60)<(C)yq E!((zk.s&7)?gn(Ql,kk,uj):r4(Ql,kk,uj)))M}X2 qe&&U3 zk.s>>60))<yq+fq E Vn(zk.s>>48&15)<t2 E!fan(Ql,z4,Ut*I 10,Wo),zm))M}X2!gk(Ql))M}X2!kr(Ql,qe)Wb d=U9,qf)X j9){d+=zr.jf(Xw R k8=xt.zh(m)T xa=Ji;W t9=[&]Q9 yr E Vy||qs<dm)U;Y uy=xa*(ef+qs*qs*h4)X qs>=jq+.01&&d+uy<=yr&&U3 zk.s>>34)&15)<mh E d+uy+bg*z5<=yr&&d+xa+1.78*z5<=yr)U;W x7=[&]Yx E a<0||b>=N)U 0.;S Vf[b];Zk e=qd[x][y]Uw Wy-(e&Yt*Xs+(e Vi;}T c2=V{x7(Vc-1,Vw),x7(X4,Vc),x7(Vw-1,Uk)});uy=ee*uy+cu*c2 D bc.cn(s,m,d,xa,qs,z4,qf,yr,d+uy>yr,xt,qa)&&ql(Xw){q5=qs>=jq?vd:0;if(zx(s,xt,m,d+xa,Ut,q5)){Hx;++zn X!Wo)U1}}}X d+xa+qa*k8<=0){t9(0);M}W xz=Xa x){U d+xa<=qa*x;}R q3=xt.xg(s,m,k8,xz)X q3==qb::qx||xz(q3)E!Vy&&qs>=dm J z0=F[Vc],z1=F[Vw]R pay=xt.z8?0:xt.qo[Vc]*xt.qt(z0,Vc+Uk-Vw)+xt.qo[Vw]*xt.qt(z1,Vc);t9(qa*(pay-k8));}M}if(vu.m5(s,m,d+xa-qa*q3))M if(!(Vy==2?uk(Xw:Vy?xw
(Xw:ql(Xw)E!Vy&&S(zk.s>>50&15)<eg&&r9(s,m,xt,xa,Ut,zk)){zn++X!Wo)U1}M}if(!Vy){Z5 en=Zo if(qs>=jq&&qs<=.953&&d<qa*q3){q5=vd;en=zx(s,xt,m,qa*q3,Ut,q5)D!en)ur(s,xt,m,q3)U4{xe(Xw;xt.jp(s,m,q3);}Hx U4{if(d<0&&d+(Ji)<=0)M if(!jy(Xw)M xe(Xw;}zn++X!Wo&&(d>0||j9||qf!=Ur)&&Wg<=qP)U1}vl.tv();ka();U1 xd=0;}B Vh uz Ja;Xk kb=0;Q8 dn Yx E a<0||b<0||a>=N||b>=N||!kb)U Hj;U I Ur,Y(uz[a][b])/kb);}LX Xj fa(Z4,Y q4){Yo>v7(N),u0(N);Z5 kc=Hk;X6 kc&&Yv<q4){kc=Zo Qm<N&&Yv<q4;a++)Z jh=1;jh<=4;jh++)Z sa=0;sa<2;sa++)Z d=1;d<N;d++){Hn;Vy=0;if(sa==0){Jr=a+jh;X4=Vw+d-1 U4{Vw=a;X4=a+jh-1;Vc=a-d D Vc<0||X4>=N||Vw>X4)Yz zz(Xw X U9)>Q5&&jy(Xw){xe(Xw;kc=Hk;Qf Yv>=q4)Yz Uc J fs=N,lp=-1;Z v:xp[Vd])fs=I fs,X5)H u:km[Vd])lp=V lp,U6);v7[i]=fs;u0[i]=lp;}Qm+2<N&&Yv<q4;++a J x=Hq],sb=I{Ug,hi[x],v7[a]-1})H c=a+2;c<=sb;++c J y=Kc]X lo[y]>a||u0[c]>=a)M Hn{};Vy=1;Jr=-1;X4=c;vx(Xw X U9)>Q5&&jw(Xw){xe(Xw;kc=Hk;Yz}}}}U1}Xj fn(qc&xh,Wf&vw){qc xl;xl.xv(vw);Z5 fb=xh.zd>qP?xl.zd<xh.zd:xl.zd<=qP&&xl.qD()>xh.qD()+Q5;if(fb&&zy(vw)){xh=std::move(xl);qp(xh);}}HX AI VF se(Ux s){VF a[4];Z7<4;U0 a[i]=Yg(s[2*i],s[Jd{0,8,1,9,4,12,5,13})+Yg(s[2*i],s[Jd{2,10,3,11,6,14,7,15});Z7<2;U0 a[i]=Yg(a[2*i],a[Jd{0,1,8,9,4,5,12,13})+Yg(a[2*i],a[Jd{2,3,10,11,6,7,14,15})Uw Yg(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yg(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zz bj(L*o,Xg*t,Yq*ix,S n){Z7<n;i+=8)*Yl(o+i)=(VF)qu(t,*(Wm*)(ix+i));}AI VF sg(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Ys(t+200.5f,VI)-200;VF r=(t-Ys(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF si(VF x){VI i=W4 x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Ys((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI L hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI L hm(VF s){L x=s[0]H i=1;i<8;U0 x=V x,s[i])Uw x;}Zx xo{L eo=50;Y5 qH=511;Qc qS Xl Xl,qF Xl Xl,vo Xl,es Xl,el Xl,fo Xl,qQ[512*K0;L*al,*be,*g,*z6,*tm;Uy dq;S KS=0,K=0;Yu)S ra Xl,ca Xl T fc Q,ep Q,xs=10,ki=1,zu Q,rh Q,qM[Ho,qJ[Ho,mu=1,cw=0,t0=Jm er=0,qj Q,k0=-1;Yo>in[Ho,vr[Ho;Zx sj{S a,b;Uy f,h;};Zl<sj>pr;Uy et,eu;S fd[Ho;Zz fe(Yq*p){qM[0]=0 Xh)qM[Ve=qM[k]+qR[Ul];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Ve+x8[Ul]Wv bk(Y b){xs=b;Uv(qS,0,Y1 qS);Xg c=xs*.01,d=-Hl*xs/ki;Xb){Qc x Xl H j=0;j<512;j++)x[j]=-80;Z Zq x[j]=c*K7)-b;Z Z3 j+=8)*Yl(qS[i]+j)=sg(*Yl(x+j))H j=N;j<512;j++)qS[Vr=0;qS[i][i]=0;}Z7<512;U0 Qk<512;j++)qF[j][i]=qS[Vr;nh=0 Wv bl(Y qn Wt u=100*qn;Z Zq fc[j]*=ki/u;ki=u Wv q9(Y qn){ki=100*qn;Z8<=N Vz in[k]V4,vr[k]V4 Wn in[Qj].Z2 j),vr[Jq+1].Z2 j);Yo>fr;K=0 Xh){V0)fr.Z2 Zt)H Um E fr.Xp)Zt=K++;Yp Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(KS)*(N+1);dq.Xu 5*z+16,0);L*p=dq.Vl;p+=(-Qy)p/4)&7;al=p;be=al+z;g=be+z;z6=g+z;tm=z6+z;fd[0]Yw Zq fd[j+1]=fd[j]+(Jq-Qj+8)/8*8;et.Xu fd[N]+8,0);eu=et;pr.clear(Vu a++)Z b:xp[a])if(hi[a]>=lo[b])pr.Z2{a,b,Uy((hi[a]-lo[a]+8)/8*8,1),Uy((hi[b]-lo[b]+8)/8*8,1)})Y3(fc,N,0.)Y3(zu,N,1.);k0=-1;}L at(Jl,S j)Jb al[k*KS+Ue*be[k*KS+Ue Wv ew(){X8 u=mu*qv/ki;Xd pt[508],pq[508];pt[0]=pq[0]=0 Xh)pt[Ve=pt[k]+qM[k],pq[Ve=pq[k]+qJ[Ve;fill(eu.Zy,eu.Qa,0.f)Ka jf=Xa j,P Uy&v){L*x=&eu[fd[j]]V6 Zr<v Y8;i J3 a;Zw&a,&v[i],J0;a=si(a);VF b;Zw&b,x+i,J0;b+=a;Zw x+i,&b,J0;}}Zg W&e:pr)jf(e.a,e.f),jf(e.b,e.h)Wn{S l=Qj,h=Jq+1;rh[j]=u*(Jc*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);ep[j]=fc[j];Xg*x=&eu[fd[j]];L*y=tm+Zt;Yd=l;k<h Vz y[k*KS]=x[k-l]
;}Qc a0 Xl,a1 Xl,a2 Xl Y3(a0,512,-1e30f)Y3(a1,512,0.f)Y3(a2,512,0.f);cw=0 Xh){V0)a0[Ue=-1e30f,a1[Ue=a2[Zt]Yw Um)if(Kk>1e-3)a0[Ue=xs*(rh[j]+fc[j]),a1[Ue=xs*u*Jc,a2[Ue=xs*u*qR[j]X k<=k0)M Xg t=qM[k],q=qJ[Ve;VF x=VF{}-1e30f,*b=Yl(z6+Uz*m=Yl(tm+k*KS)Je w=(Yl a0)[i]-(Yl a1)[i]*t-(Yl a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}L c=hm(x);cw+=c Je y=b[i]-c;b[i]=sg(y<-eo?VF{}-eo:y);}}}Zz jd(S r){bj(qQ+r*KS,qF[ra[r]],ca,K)Wv ri(S c){Qc t Xl;bj(t,qS[ca[c]],ra,K)H Vt++)qQ[r*KS+c]=t[r]J1 cx(X8*l,Y*gr){++er;Y z=cw;Yq n=K/8,s0=V k0,0)H Z3 j J3 x;Ju x[i]=j+i<N?L(xs*(l[j+i]-ep[j+i])):0.f;*Yl(el+j)=sg(x);}Uv(es,0,Y1 es)Y3(ra,512,qH)Y3(ca,512,qH)Wn if(Qj<=s0&&Jq>=s0)es[Ue=el[j],Kg=Kh=j;Z Vt++)jd(r);Yd=s0;k<N Vz{VF*Hz*G=Yl(g+Uz*b=Yl(z6+Uz*e=Yl es,s{}X k>s0||k0<0 E k>s0)V7:in[k])es[Ue=el[j];Xn)G[i]=b[i]*e[i]D k==s0){Xn)s+=Hu=k0<0?G[i]:(Yl vo)[i]U4{V0)H2+Zt*KS,0,K*4)H Um)Kg=j,jd(Zt);Ux qK=Yl(al+(k-1)*KS)H Vt J3 v[8]={};Xg*m=qQ+r*KS;Xn,m J3 p=qK[i];v[0]+=*Yl m*p;v[1]+=V3+W5[2]+=V3+2*W5[3]+=V3+3*W5[4]+=V3+4*W5[5]+=V3+5*W5[6]+=V3+6*W5[7]+=V3+7*KS)*p;}s+=A[r/8]=se(v)*G[r/8];}V0)K9)H Um)Kh=j,ri(Zt);}L t=hs(s);z+=log(t);t=1/t;Xn)Hu*=t;}Z c=0;c<K;c++)be[(Ug)*KS+c]=ra[c]!=qH;Yd=Ug;k>s0;k--){V7:in[k])K9)H j:vr[k])Kh=j,ri(Zt);Qc buf Xl;VF*A=Yl(be+(k-1)*KS),*x=Yl(be+Uz*G=Yl(g+Uz*y=Yl buf,s{};Xn)y[i]=x[i]*G[i],Hu=VF{}H Vt J3 b=y[r/8]X hs(b)Jy)M VF c[8]H q=0;q<8;q++)c[q]=VF{}+b[q];Xg*m=qQ+r*KS;Xn,m+=8)Hu+=*Yl m*c[0]+V3+Kl[1]+V3+2*Kl[2]+V3+3*Kl[3]+V3+4*Kl[4]+V3+5*Kl[5]+V3+6*Kl[6]+V3+7*Kl[7];}Xn)s+=Hu;L t=1/hs(s);Xn)Hu*=t;V7:in[k])H2+Zt*KS,0,K*4)H j:vr[k])Kg=j,jd(Zt);}Uv(fo,0,Y1 fo)Wn gr[j]=Kk>1e-3?-Kk:0,z-=xs*(Kk>1e-3?Kk*l[j]:0);Yd=s0;k<=N;k++E k>s0)V0)gr[j]+=fo[Ue,fo[Ue=0;if(k==N)Yz VF*Hz*b=Yl(be+Uz*v=Yl fo,s{};Xn)s+=Hu*b[i];L t=1/hs(s);Xn)b[i]*=t;if(k>k0)Xn)v[i]+=Hu*b[i];}U z/xs;}Y5 qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]R nh=Wu uu(S ff,Y sm Wt gr Q,d Q,l2 Q,g2 Q,f=cx(fc,gr),c4=0;W ex=[&](X8*a,X8*b Wt s Yw Zq s+=a[j]*b[j]Uw s;}H it=0;;it++){c4 Yw Zq c4+=fabs(gr[j]Jj c4<sm||it>=ff)Yz Y aa[qL]R m=I nh,qL);X3(gr,N,d)H t=1;t<=m;t Jz h=(nh-t)%qL;aa[h]=ex(sH[h],d)*rH[h]Wn d[j]-=aa[h]*yH[h][j]J1 c=.5/xs;if(m J h=(nh-1)%qL;c=1/(rH[h]*ex(yH[h],yH[h]));}Z Zq d[j]*=c;Z t=m;t;t--J h=(nh-t)%qL;Y b=ex(yH[h],d)*rH[h]Wn d[j]+=(aa[h]-b)*sH[h][j]J1 gd=ex(gr,d),mx Yw Zq mx=V mx,fabs(d[j])Jj gd<=0 E!nh)Yz nh=0;M}Y st=Jn 10/xs/mx),f2=Jm tr=0 Zg;tr<8;tr++,st*=.35){Z Zq l2[j]=fc[j]-st*d[j];f2=cx(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yz}if(tr==8 E!nh)Yz nh=0;M}S h=nh%qL;Z Zq sH[h][j]=l2[j]-fc[j],yH[h][j]=g2[j]-gr[j]T sy=ex(sH[h],yH[h]Jj sy>Q5)rH[h]=1/sy,nh++;X3(l2,N,fc);X3(g2,N,gr);f=f2;}cx(fc,gr)Uw c4 Wv fg(L kn){B L c[K0,d[K0 Wn{L*x=&et[fd[j]];Xg*a=al+Zt,*b=be+Zt;Yd=Qj;k<=Jq Vz x[k-Qj]=k>k0?a[k*KS]*b[k*KS]:0;}Hs&e:pr){Yq a=e.a,b=e.b;if(zu[b]<=1e-3)M Yq la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xg da=1-zu[a]X zu[a]<=1e-3){fill(e.h.Zy,e.h.Qa,1.f);M}L t=0,u=0,q=da,v=da;Xg*ma=&et[fd[a]],*mb=&et[fd[b]];Z8<=hb-lb Vz t+=c[k]=mb[k]/e.h[k];Z8<=ha-la Vz q+=d[k]=ma[k]/e.f[k];Xg ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--E k<=ha){L&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kn D k>=lb&&k<=hb)u+=c[k-lb];}Yd=I la,lb);k<=hb;k++E k>=lb){L&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kn D k>=la&&k<=ha)v+=d[k-la];}}}Zz yu(Y kn){Xd o Q,p Q;Qc a1 Xl={},a2 Xl={}Xh){V0)a1[Ue=a2[Zt]Yw Um)a1[Ue=Jc,a2[Ue=qR[j];o[k]=Ul=0;if(k<=k0)M VF x{},y{},*Hz*qP=Yl(be+k*KS)Je w=Hu*qP[i];x+=w
*(Yl a1)[i];y+=w*(Yl a2)[i];}Ul=hs(x);o[k]=hs(y)J1 t=k0<0?0:t0;Yd=k0+1;k<=N Vz{qM[k]+=(t-qM[k])*kn;if(k<N)t+=o[k];}t=0;Yd=Ug;k>k0;k--){t+=Ul;qJ[k]+=(t-qJ[k])*kn;}}Y ds(S qB,S ff,Y sm,L kn Wt e Yw r=0;r<=qB;r++){ew();e=uu(ff,sm)X r<qB)fg(kn),yu(.8);}U e;}Hp sn{Km>Zx St{Zm b[WN];L v,c5,qf;S zo;};B Y9 L NO=-1e30f;Qc nt Xl,Oc Xl,BT[64][256],LS[513*K0 R LK=0;C Wr P8[256][8];Xg*LP[513];Uy dw;L mb[513];Zl<Zl<C>>ux;Uy cs,z6;Zl<C>ci,bd,hk;Uy sk,p9;Zl<array<L,1>>dum;Y occ=.8;L eps=1e-4,wbe=1,ey=1;ll bn=0,ez=0,so=0,e0=0,rj=Wu qk=-1,dx=0;Yo>dy,jb;Y vp=-1;Y jz=0,rs=0,rw=1e-9;S xn=80,RR=1,RS=5;Y RQ=0;Zl<Wr>bq;Y RT=3,j9=.3,kn=.6;Uy e4,rn;Qc L1 Xl Xl,L2 Xl Xl;Zz xv(){ftz()H m=0;m<256;m Jz n=0;Ju if(m>>i&1)P8[m]K2=i Zg;n<8;)P8[m]K2=0;}}Zz v8(P xo&G,S xf){Yq KS=G.KS;e4.Xc(Zn(KS)*(N+2)+8);rn.Xc(e4 Y8);B L y[K0,z[K0 Wn{S l=V Qj,xf-1),h=Jq+1;if(l>=h)M L s=Jm n=0;Yd=h;k>l;k--E k<h)s+=G.at(k,j);L q=I 1.f,V 0.f,s));y[n]=V q,eps);z K2=V 1-q,eps);}Z7<n;i J3 a;Zw&a,y+Hh);Zw y+i,&a,J0;Zw&a,z+Hh);Zw z+i,&a,J0;}Xn)e4[(h-i)*KS+G.Ue=y[i],rn[(h-i)*KS+G.Ue=z[i];}}Km>OX Zz fy(xo&G,S qS){Yq K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Ky.mu;ux.Xu N,{}Jj qS>9999){Hs*v:{&cs,&sk,&p9}Kn(10*qS)Zg W*v:{&ci,&hk}Kn(10*qS);}v8(G,0);{Xg c=G.xs*.01,d=-Hl*G.xs/G.ki;Xb)Z Zq L2[j][i]=L1[Vr=c*K7)-L(G.xs);}Q7<Qd>>jc,nx;if(qS>9999)Hs*v:{&jc,&nx}Kn(5*qS);jc.Xu 1,Qd>{});L qf Yw Zq qf+=Jc;jc[0].qf=qf;jc[0].zo=K;Yu)S ag[K0,ca[K0 Y3(ag,520,Ki)Y3(ca,520,Ki)T x7=.2,q7=30;L e5=0;Z7<512;U0 L1[Ki][i]=L2[Ki][i]=0 Y3(LS+K*LK,K,0.f)T t0=jz>0?Yv:0,dz=0;ll d3=bn;bq.Xu N+1,0)X xn)Yd=0,l=N;k+2<N Vz if(RQ>0?(Ug-k<=RQ*l&&l-(Ug-k)>=5)||l-(Ug-k)>=xn:(k+1)%xn==0)bq[k]=1,l=Ug-k;B Zm pm Xl[WN];Zm qL[WN];Z5 pc Xl;Zx MQ{L sc;C id;};Zl<MQ>mq Xh){V7:G.vr[k])if(ag[G.Ue==j)ag[G.H3 r=G.Zt;ag[r]=j;Qc t Xl;bj(t,L2[j],ca,K)H c=0;c<K;c++)LS[c*LK+r]=t[c];}Z Xi)qL[w]Yw j:G.vr[Ve)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xg Ts=G.qM[Ve;P Zn n=jc Y8;L fh=0;{S c=0 Qn<n;q+=1+n/64)fh+=jc[q].qf,c++;fh/=c D jz>0&&k>40&&!(k&7)&&bn>d3 Wt now=Yv,wz=(now-t0-dz)/(bn-d3),x4=jz-now;Z i=k;i<N;U0 if(bq[i])x4-=rs/rw*(N-i-1);qS=I 45000.,V 3000.,x4/(N-k)/V wz,1e-9)));}L e6=0,bo=0,dl Xl;Xg*be=G.be+k*G.KS,*Kz H Vt Jz j=ag[r];pc[r]=Zo if(j==Ki){nt[r]=NO;Oc[r]=dl[r]=0;M}L w=ly[r]-ey*L(G.xs*(G.fc[j]+G.rh[j]));dl[r]=ln[r]-w;e6+=w;Oc[r]=cc*qR[j];bo=V bo,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jc*Ts-L(qR[j])*Jc+qR[j]*fh)H Xi)pm[r][w]Yw p:km[j])if(hi[p]>=k E lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Hk;Yp nt[r]=NO;}}Z g=0;g<n32;g++){L*t=BT[g];t[0]Yw m=1;m<256;m Jz l=Us(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z6.Xc(n)Y3(mb,K+1,NO);mq V4;ez+=n Qn<n;q++){Kr[q];P C Wr*y=(P C Wr*)s.b;L Kt,d Yw g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];L x=s.v+e6+((a+b)+(c+d))-cc*(s.c5-Ts)*s.qf,dp=fh-s.qf;Zm m Yw Xi)m|=qL[Jw __builtin_expect(m!=0,0)J nj=0,r Yw Xi){Zm z=qL[Jw z)nj+=__builtin_popcountll(z),r=w*64+V1(z);}z6[q]=NO;if(nj==1)mq.Z2{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],C(q<<9|r)});M}z6[q]=x;x+=V 0.f,dp*bo)X x>mb[s.zo])mb[s.zo]=x;}L Q6=NO,mk[513]H c=0;c<=K;c++E mb[c]<=NO)M VF x=VF{}+NO;Hi*nz=(Ux)nt;H4+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q6=V Q6,mb[c]+mk[c]);}Hs&x:mq)Q6=V Q6,x.sc);X8 zu=qS/(1-x7);Zn xr=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,qS/16)));L bh=-1e20f;if(Q6<=-1e25f){qk=-1;U;}W fi=[&]Qy q,L th,L*os,C*oi)AL{Kr[q];Xg bs=z6[q],dp=fh-s.qf,tp=bs+V 0.f,dp*bo
);Xg*p=LP[s.zo]R o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Ux)p+dp*((Ux)p)[1];VI sl=((Wm*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(P VX*)s.b;wd=Yg(bb,ix)U4 Ju wd[i]=((Yq*)s.b)[ix[i]]R m=m9(W4(sc>th))&~m9(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Ys(pb,VI);VF a=Yg(sc,pv);VI b=Yg(sl|S(q<<9),pv);Zw os+o,&a,J0;Zw oi+o,&b,J0;o+=__builtin_popcount(m);}U o;}H att=0;;att++,q7*=2){Xg wq=n*20<zu||att>4?-1e20f:Q6-q7;dw.Xc(Zn(K+1)*(K+16)*3+64);L*lp=dw.Vl;lp+=(-Qy)lp/4)&7;Z c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xg md=wq-mb[c];Zx E2{L k;S r;}e[K0 R m=0;Hi*nz=(Ux)nt;if(mk[c]>md)H4+nz[i]H z=m9(W4(y>V md,-1e25f)));z;z&=z-1 J r=Us(z);e[m++]={y[r],i*8+r};Qf m>24)sort(e,e+m,[](P E2&a,P E2&b){U a.k>b.k;});Yp Z a=1;a<m;a++){E2 x=e[a]R b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Qm<m;a+=8,lp+=24)Ju{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Ju lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 D n*20<zu){q7=60;Yz}p9 V4;B L os[1024];B C oi[1024]V6 q=xr/2;q<n;q+=xr E z6[q]<=NO Uh m=fi(q,wq,os,oi);Z7<m;U0 p9.Z2 os Qi;}for(Zn q=xr/2;q<mq Y8;q+=xr)if(mq[q].sc>wq)p9.Z2 mq[q].sc);Zn rk=zu/xr;if(p9 Y8>rk+1){Qp+rk,Vv;bh=p9[rk];q7=V 4.,1.3*(Q6-bh)+1);Yz}if(wq<=-1e19f){q7=60;Yz}}P Zn sp=2*Zn(zu)+64*(K+16)+1024;if(cs Y8<sp)cs.Xc(sp),ci.Xc(sp);Zn nc=0;W yv=[&]Qy to){p9.Xu cs.Zy,cs.Zy+nc);Qp+to,Vv;bh=p9[to];Zn m=0 V6 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bh;}nc=m;}Qn<n;q++E z6[q]>NO)nc+=fi(q,bh,&cs[nc],&ci[nc]Jj J8);}Hs&x:mq)if(x.sc>bh){cs[nc]=x.sc;ci[nc++]=x.id;if(J8)D nc>1.25*zu+64)yv(zu);e0+=nc X!nc){qk=-1;U Qu lg=8;X6(1u<<lg)<nc*2)lg++;bd.Xu 1u<<lg,0);nx.Xc(nc);hk.Xc(nc);sk.Xc(nc);C m=0;Xg fd=e5;L mx=NO V6 c=0;c<nc;c++){P C id=ci[c],r=id&511;Kr[id>>9];Yq j=ag[r]X pc[r]){Zm z Yw Xi)z|=pm[r][Jw z)M}Qd>&t=nx[m]H Xi)t.b[w]=(s.b[w]|(r>>6==C(w)?1ull<<(r&63):0))&~qL[w];B P Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jx,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;Z Xi)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jx;C x=h>>(64-lg),tg=h&255;Xg v=s.v+LS[s.zo*LK+r]-cc*Jc*s.c5-fd;S at=-1 Zg;bd[x];x=(x+1)&((1u<<lg)-1)E(bd[x]&255)!=tg)M C i=(bd[x]>>8)-1;P Qd>&o=nx[i];Z5 e=o.zo==S(r)H Xi)e&=o.b[w]==t.b[w]X e){at=i;Yz Qf at>=0){so++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);M}t.v=v;t.c5=s.c5+qR[j];t.qf=s.qf-Jc;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);bd[x]=++m<<8|tg D!m){qk=-1;U;}x7=.7*x7+.3*I.75,1-Y(m)/nc)X m>1.1*qS+64){p9.Xu sk.Zy,sk.Zy+m);Qp+qS,Vv;L c=p9[qS];C o=0 Zg C Zr<m;U0 if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bn+=m;nx.Xc(m);ux[k].Xu hk.Zy,hk.Zy+m);e5=mx;jc.Ui(nx)H j:G.vr[k])if(ca[G.Ue==j)ca[G.H3 c=G.Zt;ca[c]=j;bj(LS+c*LK,L1[j],ag,K)D bq[k]Wt a=Yv;bp<WN>(G,k,jc);a=Yv-a;dz+=a;rs+=a;rw+=N-k-1;}}cy<WN>(jc);}Km>Zz bp(xo&G,Jl,Zl<Qd>>&jc){Yq K=G.K;Ky.mu,Ts=G.qM[Ve;Xg*Kz,*be=G.be+k*G.KS;B L dl Xl R e7 Xl Y3(e7,512,-1)Wn if(Qj<=k&&Jq>k)e7[G.Ue=j;Z Vt++)dl[r]=e7[r]<0?0:ln[r]-ly[r]+ey*L(G.xs*(G.fc[e7[r]]+G.rh[e7[r]]));Uy sc(jc Y8);L Q6=NO Qn<jc Y8;q++Kd&s=jc[q];L x=s.v-cc*(s.c5-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)H e=Ha=s.b[e];b;b&=b-1)x+=dl[e*64+V1(b)];sc[q]=x;Q6=V Q6,x)J1 ro=0;B L fo Xl;Uv(fo,0,Y1 fo);Uv(G.vo,0,Y1 G.vo);G.t0=0 Qn<jc Y8;q++Wt w=j9*(sc[q]-Q6)X w<-12)M w=exp(w)Ka&s=jc[q];ro+=w;G.vo[s.zo]+=w;G.t0+=w*s.c5;Z e=Ha=s.b[e];b;b&=b-1)fo[e*64+V1
(b)]+=w;}Z Vt++)G.vo[r]/=ro;G.t0/=ro Y3(G.zu,N,1.)Wn if(Jq<=k)G.Kk=0;X2 Qj<=k)G.Kk=V 0.,1-fo[G.Ue/ro);G.k0=k;G.nh=Wu dt=G.t0-G.qM[Ve H m=k+1;m<=N;m++)G.qM[m]+=dt*Y(N-m)/(N-k-1.);G.ds(RR,RS,RT,kn);v8(G,k+1);}Km>Zz cy(Zl<Qd>>&jc){Yo>id(jc Y8)V6 Zr<id Y8;U0 id[i]=i;S kp=min<S>(id Y8,60);X7(id.Zy,id.Zy+kp-1,id.Qa,[&]Yr{U jc[a].v>jc[b].v;});qk=vp=-1;Z q=0;q<kp;q++){Yo>r(N);C c=id[q];Yd=N;k--;){C x=ux[k][c];r[k]=x&511;c=x>>9 J1 g=0,e=0,t=0,co=jm Xh E k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x8[r[k]];t+=qR[r[k]]J1 f=(jt+g)/(jt+100.*(Ug))*100*exp(-co*qv-Hl*e)X f>vp)vp=f,jb=r,dx=g;if(co<=qP&&f>qk)qk=f,dy=r;}}Zz go(xo&G,S qS){G.K<=128?fy<2>(G,qS):G.K<=256?fy<4>(G,qS):fy<8>(G,qS);}};Xd KMX=.3;B xo gd;B sn bm;Wk e8(qc&jc,Y jz Wt sq=ty;ty=0;Yo>p(N);Xb)p[i]=i;sort(p.Zy,p.Qa,[]Yx J x=lo[a]+hi[a],y=lo[b]+hi[b]Uw x<y||(x==y&&a<b);});gd.q9(1/(jt+88.*(Ug))Jj gd.K>(gd.pr.Xp?KMX+.2:KMX)*N)O bm.xv();gd.fe(p.Vl)T Q6=-1;Hw<6;z7++E z7){gd.fe(bm.jb.Vl);gd.k0=-1 Y3(gd.zu,N,1.);gd.bl(1/(jt+bm.dx));}gd.bk(20);gd.ds(z7?3:6,12,8,.6);bm.jz=z7?jz:0;Z w=z7?30000:100;;w*=10){bm.go(gd,w)X!bm.jb.Xp||w>3000)Yz}if(bm.jb.Xp)Yz if(bm.qk>Q6){Q6=bm.qk;jc.xv(bm.dy);qp(jc)D(z7&&Q6>0)||Yv>jz)Yz if(bm.qk<0)gd.mu*=1.5;}bm.ux V4 X Q6>0)ty=sq;U Q6>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X8 TL=atof(envs("ROUTE_TL","4.75"));RNG zk(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fp();N Wx;L0=ze();qP=ze();Qv.Xc(N);qR.Xc(N);x8.Xc(N);d4.Xc(N);jt=0;Xb){Qv[i]=w5();qR[i]=ze();x8[i]=ze();d4[i]=ze();jt+=Qv[i];jm+=x8[i]*L0+qR[i]*d4[i];}SR.Xu(Zn)N*N,0);{u1()V6 Zr<Qy)N*N;U0{Zk h=(Zk(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(C Q3 35)*1111+h%1111)|((h Ws)%1001<<17);}}S qQ Wx;xp.Xu N,{});km.Xu N,{})H e=0;e<qQ;e++Uj Wx-1,v Wx-1;xp[u].Z2 v);km[v].Z2 u);}lo.Xc(N);hi.Xc(N);Xb){lo[i]Wx-1;hi[i]Wx-1;}qA=jt+100.0*(Ug);qv=Ur/Q9)qP;kd();Xb)yx[i]={S(qR Qi,Jf}T wr Yw a=0;a<N;a++Wt m Yw b=0;b<N;b++)m=V m,sv(K1);wr+=m;}pe=V Ur,jt+0.7*wr)J9 Ww)qd[Vo=(Jh);c8=.15;u8();jo(Ur/pe);z2();Yo>c6=k3([](S,Ko u3(v);}Jj c6.Xp||!zy(c6)){Zl<Wr>nl(N,0);c6 V4;ft(nl,0,&c6)D!zy(c6))U 1;qc jc;jc.xv(c6);qp(jc)X N>=2){e8(jc,TL*.5);{S vq=0;Uc)vq+=hi[i]-lo[i];zw.xx=vq>.26*N*N&&qQ<2*N;Y vj=N>=150&&vq>.22*N*N&&qQ<3*N?.95:.95;cq(jc,zk,TL*(N<50?.962:vj),.7);jc=Jt?jc:je;if(N>=50&&!Jt Wt tm=Yv X fm.n)fm.uu(jc,I TL*.985,tm+TL*0.05));}}qc s=Jt?jc:je;fa(s,TL*0.994)X!Jt&&Yv<TL){s=je;fa(s,TL);}}C hs Yw x:je.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),kg,hs,vu.at)Uw 0;}
