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
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}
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
#define D unsigned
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
#define C ;}if(
#define Y1 break;
#define Y2 sizeof
#define Y3 fill_n
#define Y4 O Z1
#define I min(
#define U ;S
#define V max(
#define Y8 .size()
#define Y9 Z7<N;i++
#define Xa [&](S
#define Xb P E
#define Xc resize
#define Xd int16_t
#define Xe O Y
#define Xf r.qh
#define Xg O Zy
#define Xh >>19)
#define Xi [512]
#define Xj ;Z8<N;k++
#define Xk w=0;w<WN;w++
#define Xl O S
#define Xm F[k]
#define Xn Z7<n;i++
#define Xo 131071)
#define Xp empty()
#define Xq s.at
#define Xr short
#define Xs qg.qm
#define Xt .001*s.qn
#define T ;Y
#define Xv assign(
#define Xw clamp(
#define Xx s,m)
#define Xy second
#define Xz Y z4,Y qf,Y
#define X0 &65535
#define X1 Yr if(
#define X2 P Y
#define X3 copy_n
#define X4 m.c
#define X5 Yj[v]
#define X6 while(
#define X7 nth_element
#define X8 u][v]
#define X9 Y qf,Y qa
#define Va qg.qr[u]
#define Vb IN[IP]
#define W m.a
#define Vd F[i]
#define Ve k+1]
#define Vf x=F[a],y=F
#define Vg v=0;v<N;
#define Vh uint16_t
#define Vi Xh*.000002
#define Vj Y2(S)
#define Vk *s.qn-0.002*rv
#define Vl data()
#define Vm (S)
#define Vn s.zs
#define Vo template
#define Vp zk.qh
#define Vq i][j]
#define Vr Xa i,S j
#define Vs r=0;r<K;r
#define Vt )H a=0;a<N;
#define Vu ua.end(),greater<E>())
#define Vv m.b
#define Vw zk.qr()
#define Vx m.z9
#define Vy ;k++)
#define Vz R j:vs[k]
#define V0 __builtin_ctzll
#define V1 Y4 Z5
#define V2 *Yl(m
#define V3 >>32)
#define V4 Zg Zn
#define V5 R j
#define V6 m.dC
#define V7 Yc,RNG
#define V8 qb::qt
#define V9 Yd=a;k
#define Ua Z7<N;++i
#define Ub {0,1,2,3,4,5,6
#define Uc Zt]
#define Ud qr()
#define Ue N-1
#define Uf )B S
#define Ug swap
#define Uh J u
#define Ui X4+1
#define Uj .clear()
#define Uk j:in[k]
#define Ul X6 Vb>='0'&&Vb<='9'
#define Um Z4,qb&w,RNG&r,Xz qa
#define Un Gi+=m.ph;s.Ei+=m.pk
#define Uo 1.0
#define Up __builtin_ctz
#define Uq s.zd+=V6;s.Un;s.k5(
#define Ur H Zp
#define Us qf,qa
#define Ut p[k]
#define Uu .001+38*I.01,s.qn)
#define Uv memset
#define Uw P VF*
#define Ux Zl<E>
#define Uy k*KS),
#define Uz ;Z
#define U0 i++)
#define U1 qp(s);
#define U2 >>17)
#define U3 S((
#define U4 ;}Yr
#define U5 hi[v]
#define U6 Yj[u]
#define U7 v:xq[u]
#define U8 ]X v<0)M
#define U9 xy(s,m,1
#define Wa yh[v][Xf(I nr[v]
#define Wb )B Y
#define Wc lo[v]
#define Wd zf(0,Ue)
#define We F[i-1]
#define Wf P Yp>
#define Wg s.qn
#define Wh s.zd
#define Wi hi[u]
#define Wj x=F[p1],y=F[p2
#define Wk O Z5
#define Wl M S
#define Wm xu.qx
#define Wn Yi[b]-Yi[a]
#define Wo Yn[b]-Yn[a]
#define Wp char
#define Wq >>16
#define Wr ){Y
#define Ws 0;Y
#define Wt ;}Zy
#define Wu R Vg v++
#define Wv =Vm ze()
#define Ww pn[x]+vt[y]
#define Wx (k+1)*G.KS]
#define Wy Us,q6-1)){jl.wh
#define Wz Ys{Z(a<0||b<0)
#define W0 P Zj qQ=524287u;m.ph=U3 n1&qQ
#define W1 -Yi
#define W2 KS)*p;v
#define W3 first
#define W4 R Z2
#define W5 -Yn
#define W6 ;memmove
#define W7 end()
#define W8 qy&&qe
#define W9 Ym)E
#define Qa St<WN
#define Qb lo[u]
#define Qc }}if(
#define Qd u,v)
#define Qe R t=0
#define Qf [i])
#define Qg lo[j]
#define Qh V5=0;j
#define Qi s,zk,m
#define Qj R a=0;a
#define Qk V4 q=0;q
#define Ql J p1=W,p2=X4
#define Qm X7(ua.Zz,ua.Zz
#define Qn J Yz=m.j,d=Ui
#define Qo Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qp Xh)-U3 o1 Xh+(o2 Xh+(o3 Xh
#define Qq pk+=U3 t U2+(z U2)-U3 l U2
#define Qr S(x8 Qf,Xd(lo Qf,Xd(hi Qf
#define Qs ;}S
#define Qt pw[Xf(xe)]
#define Qu V 0.,p4.xr-tt)-ts-1.e-12
#define Qw (Zn
#define Qx (Zj)
#define Qy qv&m
#define Qz m.pk
#define Q0 ;}Y4 Zy
#define Q1 (IN[IP++]-
#define Q2 Vr L i<0||j==N)Z 0.;S
#define Q3 1e-12
#define Q4 top
#define Q5 O Zl
#define Q6 Y4 Y
#define Q7 (Y
#define Q8 Q Q
#define Q9 Yy S
#define Ja P VI
#define Jb P{Z
#define Jc x8[j]
#define Jd 2*i+1],VI
#define Je ;Z7<K/8;U0{VF
#define Jf );Qz=U3 n1 Xh+(n2 Xh+(n3
#define Jg sr(Qd&Xo+((sr(Qd U2<<19
#define Jh zm>=0?zm:vd[Vw&4095]/z4
#define Ji 1ULL<<
#define Jj S k
#define Jk 0;S
#define Jl I 1.,
#define Jm Wg*.001
#define Jn w.qz
#define Jo Vy if(k
#define Jp hi[j]
#define Jq W=a;Vv
#define Jr w.xh(s
#define Js je.p.Xp
#define Jt Z7<8;U0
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
#define J5 SR[Qw)a*N+b]
#define J6 Ya J Yz=X4,nb=b-a,nd
#define J7 ph+=U3 t&Xo+(z&Xo)-U3
#define J8 nc>2*Zn(zt)+256)yx(zt
#define J9 .002
#define Ka H Z2
#define Kb ;A
#define Kc O E
#define Kd 520]
#define Ke Vo<class
#define Kf qd[X8
#define Kg F[c
#define Kh ){A
#define Ki r.Ud
#define Kj qf*qu
#define Kk ra[Uc
#define Kl ca[Uc
#define Km xp::qH
#define Kn 1]:N
#define Ko zt[j]
#define Kp KS)*c
#define Kq Vo<S WN
#define Kr )v->reserve
#define Ks S v){Z
#define Kt Z8<N;++k
#define Ku um+(b-a)
#define Kv P Qa>&s=jc
#define Kw w=0;w<qT;w++
#define Kx a=0,b=0,c=0
#define Ky 56&15)<ps&&na)u=xx[(
#define Kz &](VI q)AL{VI x=q8(qK
#define K0 Q2 x=Vd,y=F[j];D q
#define K1 Uz(Ww-(q&Yq*Xt+(q Vi
#define K2 Xb cc=G.xt*qu/G.ki*G
#define K3 ly=&e5[Wx,*ln=&rp[Wx
#define K4 a,b)
#define K5 [n++]
#define K6 ji[u]
#define K7 i,j)
#define K8 (q5&8191)Jy
#define K9 s.zf(W,X4)
#define Ha ++zz){Ua Wr qk=-1e6
#define Hb if(Kl==j)Kl=qH,rn(Zt
#define Hc 0;e<WN;e++)for(Zm b
#define Hd v=0;Ul)v=v*10+Q1'0'
#define He U3 o1&qQ)+(o2&qQ)+(o3
#define Hf M Vx=2;Jq=b;X4=d-1
#define Hg J7 l&Xo+(h&Xo);m.Qq
#define Hh v;Zw&v,p,Y2 v)Uz v;
#define Hi v=vb[u][Xf(J0]X0;if
#define Hj i,J0;a=sj(a)*E(occ
#define Hk Uw l=(Uw)(LS+c*LK),
#define Hl 0.0
#define Hm true
#define Hn copy
#define Ho qv m
#define Hp 506]
#define Hq };Zx
#define Hr F[a
#define Hs w.qx
#define Ht for(A
#define Hu &&Xs>=4
#define Hv qS[i]
#define Hw pair<S,S
#define Hx R zz=0;zz
#define Hy vv.x6(s)
#define Hz Z4,qb&w,P
#define H0 qS=Yl(al+Uy
#define H1 *qu,-0.5*z3,2.0*z3
#define H2 i=Ue;i>=0;i--Uh=ub
#define H3 E(sv(K7)+d*E(rv(K7
#define H4 if(Kk==j)Kk=qH,Uv(qQ
#define H5 Uc=Km;V5:G.in[k]J
#define H6 Z7<n8;U0{VF y=l[i]
#define H7 [i]-pn[j]:qo[Vq-vt
#define H8 ;Zj l=sr(x,v),h=sr
#define H9 sr(y,v);m.Hg+(h U2
#define La s);z2();mt(qe);zp(
Zx RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm Ud{s^=s<<13;s^=s>>7;s^=s<<17;Z s J1 uni(){Z(Ud>>11)*(Uo/9007199254740992.0)Qs qh(S n){Z Vm(((Ud V3*(Zm)Qx n)V3;}};O P Wp*envs(P Wp*k,P Wp*d){P Wp*v=getenv(k)Uz v?v:d;}Q5<Wp>IN;O Zn IP=0;Xg fu(){IN.Xc(1<<22);Zn jh=0 Zg;;L jh==IN Y8)IN.Xc(IN Y8*2);Zn r=fread(IN.Vl+jh,1,IN Y8-jh,stdin)X r==0)Y1 jh+=r;}IN.Xc(jh);IN.Z3 0);}Xg u3(){X6 Vb&&(Vb==' '||Vb=='\n'||Vb=='\r'||Vb=='\t'||Vb=='\v'||Vb=='\f'))IP++;}O ll ze(){u3();ll Hd)Uz v;}Xe w8(){u3()T Hd)X Vb=='.'){IP++T f=0.1;Ul){v+=Q1'0')*f;f*=0.1;}}Z v;}Xl N;O ll L0,qP;Q5<Y>Qv;Q5<ll>qR,x8,d4;Q5<Zj>SR;Q5<Yp>>xq,km;O Yp>lo,hi;Xe ju,qB;Y4 Zj sr Wz?0u:J5;}Q6 sv Wz?Hl:Q7)(J5&0x1FFFFu)*0.001;}Q6 rv Wz?Hl:Q7)(J5 U2*0.001;}Q6 wx(Y G){Z qB==0?Hl:log(V ju+G,Q3));}Xe qu=Uo;Q6 wy(Y G,Y qn,Y dG L qB==0)Z Hl;if(qn>Uo||ju+G+dG<Uo)Z wx(G+dG)-wx(G)T x=dG*qn;if(x>=0.05||x<=-0.05)Z wx(G+dG)-wx(G)Uz x*(Uo-x*(0.5-x*(Uo/3.0-x*0.25)));}Q6 d5(Y z Wr zc=z>-20.0?z:-20.0;zc=zc<Hl?zc:Hl;int32_t w9=(int32_t)(12102203.0f*(E)zc+1064986823.0f);E r;Zw&r,&w9,Y2 r)T v=z>-20.0?Q7)r:Hl;Z z>=Hl?Uo:v;}Wk xd;O ll jo;O ll jv(Wf&p){ll ctx=0,c=jo;R a:p){c+=x8[a]*ctx;ctx+=qR[a];}Z c;}Xg yy(Wf&p,ll&Gi,ll&Ei){Gi=Ei=0;Z8+1<N Vy{Zj v=SR[Qw)Ut*N+p[Ve];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xg d6(Wf&p,Y&G,Y&qH){ll Gi,Ei;yy(p,Gi,Ei);G=(Qo;}Xe d7(Wf&p Wr G,qH;d6(p,G,qH)Uz wx(G)-Q7)jv(p)/Q7)qP-0.002*qH;}Wk zx(Wf&p L(S)p Y8!=N)M Yp>q1(N,-1)Xj L Ut<0||Ut>=N||q1[Ut]!=-1)M q1[Ut]=k;}W4{if(q1[u]<Qb||q1[u]>Wi)M R U7)if(q1[u]>=q1[v])M}Ye}Zx rt{S o,p;Xd e,l;};O rt yz Q;O Yp>ub;Xl kw=0;Q5<Zm>kx,ko;V1 mc Ys{Z(kx[Qw)a*kw+(b>>6)]>>(b&63))&1ULL;}V1 md Ys{P Zm*da=&ko[Qw)a*kw],*ab=&kx[Qw)b*kw]H w=0;w<kw;++w)if(da[w]&ab[w])Ye M}V1 uc Ys{Z a!=b&&!mc(K4&&V lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!md(K4;}CW Xg kd(){Yp>ky(N,0)Ka R U7)ky[v]++;ub Uj;Yp>st;W4 if(!ky[u])st.Z3 u);X6!st.Xp Uh=st.back();st.pop_back();ub.Z3 u)H U7)if(--ky[v]Jy)st.Z3 v)Qs qT=(N+63)/64;kw=qT;Zl<Zm>me(Qw)N*qT,0),c8(Qw)N*qT,0)H H2[i]H U7){me[Qw)u*qT+v/64]|=Ji(v%64)H Kw)me[Qw)u*qT+w]|=me[Qw)v*qT+w];}}Y9 J v=ub[i]H u:km[v]){c8[Qw)v*qT+u/64]|=Ji(u%64)H Kw)c8[Qw)v*qT+w]|=c8[Qw)u*qT+w];}}kx=c8;ko=me;A y4=[&](P Zl<Zm>&bs,S u){Yp>vs;R Kw){Zm x=bs[Qw)u*qT+w];X6 x J b=V0(x);vs.Z3 w*64+b);x&=x-1;}}Z vs;}H round=0;round<4;round++){Z5 jw=Zo R H2[i];Yp>d=y4(me,u)X d.Xp)B Yp>hs;R v:d)hs.Z3 U5);sort(hs.Zz,hs.W7)U qk=Wi V4 k=0;k<hs Y8 Vy qk=I qk,hs[k]-Vm(k+1)Jx qk<Wi){Wi=qk;jw=Hm;}}Y9 J v=ub[i];Yp>a=y4(c8,v)X a.Xp)B Yp>ls;R u:a)ls.Z3 Qb);sort(ls.rbegin(),ls.rend())U qk=Wc V4 k=0;k<ls Y8 Vy qk=V qk,ls[k]+Vm(k+1)Jx qk>Wc){Wc=qk;jw=Hm;Qc!jw)Y1}}Wk fv(P Zl<Wp>&kz,S q9,Yp>*vs=nullptr){Yp>ky(N,0)Ka if(!kz[u])R U7)ky[v]++;Zl<Yp>>u4(N+1);priority_queue<Hw>,Zl<Hw>>,greater<Hw>>>ud;A y5=Xa v,Jj L Wc<=k)ud.push({U5,v});Yr u4[Wc].Z3 v);}Ka if(!kz[u]&&ky[u]Jy)y5(u,q9);Yd=q9;k<N Vy{R v:u4[k])ud.push({U5,v});u4[k]Uj X ud.Xp)M A[h,v]=ud.Q4();ud.pop(Jx h<k)M if(vs)vs->Z3 v)H w:xq[v])if(--ky[w]Jy)y5(w,k+1);}Ye}Ke mf,class d8>O Yp>pd(mf k2,d8 d9){Yp>k3(N),bq(N),vx;Zl<Wp>kz(N)H Vg++v){k3[v]=km[v]Y8;++bq[U5];}Kt J qm=0,mg=k Zg;mg<N;++mg){qm+=bq[mg]X qm>=mg-k+1)Y1}S qk=-1,zo=k?vx.back():-1;Y zl=Yk H Vg++v L kz[v]||k3[v]||Wc>k||U5>mg||U5<k Wb x=k2(zo,v)X x>zl){qk=v;zl=x;Qc qk<0)Z{};vx.Z3 qk);kz[qk]=1;--bq[hi[qk]]H v:xq[qk])--k3[v];d9(qk);}Z vx;}O Yp>k4(P function<Y(S,S)>&k2){Z pd(k2,[]Vm{});}O Yp>pe(
Wf&fx){Yp>ue(N)Xj)ue[fx[k]]=k;Z k4(Xa,Ks-Q7)ue[v];});}Xe pg=Uo;Q6 wEdge Ys{Z sv(K4-0.002*pg*rv(K4;}Xe u5(Ks qR[v]Jy?1e18:Q7)x8[v]/Q7)qR[v];}HX O Zj qd Q8;Ym)O Xd fy Q Xi;Kc y6;Zx ru{S v;ru(ll x=0):v(S(x)){}operator ll()Jb v;}Hq qc{Yp>p,q1;ru PO[Kd,PP[Kd;Zj zs Xi={}U lw Xi={};ll zd=0,Gi=0,Ei=Ws G=0,qH=0,qn=Uo;Zy k5(){G=(Qo;qn=(ju+G>=Uo)?(Uo/(ju+G)):2.0 Wt xv(Wf&rx){p=rx;q1.Xv N,0);Wd;zd=jv(p);yy(p,Gi,Ei);k5()Wt zf(S a,S c){V9<=c Vy{q1[Ut]=k;PO[Ve=PO[k]+qR[Ut];PP[Ve=PP[k]+x8[Ut];}Yd=V a-1,0);k<=c Vy u6(k)Wt u6(Jj Uh=Ut U v=k+1<N?p[Ve:N;zs[u]=v<N?Kf:0;lw[u]=fy[X8 J1 qD()Jb wx(G)-Q7)zd*qu-0.002*qH Qs at(Jj)Jb(k<0||k>=N)?-1:Ut;}Hq qv{S z9=0,Kx,ph=0,pk=0,j=0;ll dC=0;};Y4 Zj u7 Ys{Z a<0||b<0?0u:qd[a][b]Q0 zy(Yc,Qy J Yz=X4;S pa=Xq(a-1),x1=Hr],xb=F[b-1],y1=F[b],yc=Kg],nc=Xq(c+1);Zj o1=u7(pa,x1),o2=u7(xb,y1),o3=u7(yc,nc),n1=u7(pa,y1),n2=u7(yc,x1),n3=u7(xb,nc);W0)+(n2&qQ)+(n3&qQ))-He&qQ)Jf Qp);ll OA=Wn,PA=Wo,OB=Yi[c+1]W1[b],PB=Yn[c+1]W5[b];V6=OB*PA-OA*PB;}V1 ql(J6=c-b+1;if(nb<=nd){V9<b Vy R y:xq[Xm]J q=Yj[y]X q>=b&&q<=c)M}}Yr{Yd=b;k<=c Vy R x:km[Xm]J q=Yj[x]X q>=a&&q<b)M}}Ye}V1 vu(J6=c-b+1;V9<b Jo+nd>hi[Xm])M Yd=b;k<=c Jo-nb<lo[Xm])M Z ql(Xx Q0 u8(Yb J*p=F.Vl+W,x=Vv-W,y=Ui-Vv,t Q X x<y){Zw t,p,Vj*x)W6(p,p+x,Vj*y);Zw p+y,t,Vj*x)U4{Zw t,p+x,Vj*y)W6(p+y,p,Vj*x);Zw p,t,Vj*y);}K9 Q0 vy(Yc,Qy Ql;S Wj],a=Xq(p1-1),b=F[p1+1],c=F[p2-1],d=Xq(p2+1);Zj o1=u7(a,x),o2=u7(x,b),o3=u7(c,y),o4=u7(y,d),n1=u7(a,y),n2=u7(y,b),n3=u7(c,x),n4=u7(x,d);W0)+(n2&qQ)+(n3&qQ)+(n4&qQ))-He&qQ)+(o4&qQ)Jf Xh+(n4 Qp+(o4 Xh);ll OM=Yi[p2]W1[p1+1],PM=Yn[p2]W5[p1+1];V6=(qR[y]-qR[x])*PM+qR[y]*x8[x]+OM*x8[x]-qR[x]*x8[y]-OM*x8[y];}V1 xw(Ya Ql,Wj]H z:xq[x]J q=Yj[z]X q>p1&&q<=p2)M}R z:km[y]J q=Yj[z]X q>=p1&&q<p2)M}Ye}V1 jx(Ya Ql,Wj]X hi[x]<p2||lo[y]>p1)M Z xw(Xx Q0 wz(Yb){Ug(F[W],F[X4]);K9;}Y4 S uf(RNG&zk L N<=1)Z 1;Zm r=Vw;Zj ry=Qx(r V3,rz=Qx r;S lim=(rz<3435973837u)?I Ue,12):(Ue)Uz 1+Vm(((Zm)ry*Qx lim)V3;}Q5<Yp>>q7;O Yp>pl,ji;Xe pn Q,vt Q,qo Q8,jj,u9,k6;Xl q6;Xe br Q8,c9;O ll ne Q8;Xl nf Q,mh Q;Xg ya(){W4{S l=0,n=0;ll a Q;Wu)if(u!=v L mc(Qd||U5<=Qb)++l;X1!mc(v,u)&&Wc<Wi)a K5=qR[v]*x8[u]-qR[u]*x8[v];}sort(a,a+n);ll*p=ne[u];p[l]=0;Z8<n;++k)p[l+Ve=p[l+k]+a[k]U x=nf[u]=V l,Qb),y=mh[u]=I l+n,Wi);ll z6=*min_element(p+x,p+y+1);Yd=x;k<=y Vy Ut-=z6;}W4 Wu J l=V nf[u],nf[v]-1),r=I mh[u],mh[v]-1)X l>r){br[X8=1e5;B}A f=Xa k){Z ne[u][k]+ne[v][Ve;};X6 l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yr r=m;}br[X8=qu*f(l);}}Xg jp(Y t){jj=.72;u9=.55;k6=.48;q6=4;R u=0;u<N;++u)R Vg++v)qo[X8=uc(Qd?sv(Qd*t-J9*rv(Qd-c9*br[X8:-1e9;Hx<q6;Ha,Xy=qk;R Z0++j Wr q=zz%2?qo[j]H7[j]X q>qk)Xy=qk,qk=q;X1 q>Xy)Xy=q C qk<-10)qk=0;if(Xy<-10)Xy=qk;Y&x=zz%2?vt[i]:pn[i];x=.55*x+.45*(u9*Xy+(1-u9)*qk);}}}Xg jy(Yc){Hx<2;Ha;R Z0++j L Yj[zz%2?i:j]==1+Yj[zz%2?j:i]Wb q=zz%2?qo[j]H7[j];qk=V q,qk)C qk<-10 Wb&x=zz%2?vt[i]:pn[i];x=(x+qk)*.5;}}}Xg z2(){q7.Xv N,{}Vt++a Kh&jd=q7[a]H b=0;b<N;++b)if(uc(K4)jd.Z3 b)U qm=I 24,S(jd Y8));partial_sort(jd.Zz,jd.Zz+qm,jd.W7,Xa x,S y){Z qo[a][x]-jj*vt[x]>qo[a][y]-jj*vt[y];});jd.Xc(qm);}pl.Xv(Zn)N*24,0);ji.Xv N,0 Vt++a){ji[a]=Vm q7[a]Y8;Hn(q7[a].Zz,q7[a].W7,pl.Zz+Qw)a*24);}}Zx ug{S qr Q[16];D Wp ga Q[16][16],x9 Q[16];Zy vz(){Y9)Qh<qm;j Jz n=0;Z8<qm Vy if(qr[i][k]>=0&&qr[i][k]!=qr[Vq)ga[Vq K5=k;x9[Vq=n;}}S uh(S i,S j,D ui J n=x9[Vq;Z n?ga[Vq[(ui*n)>>8]:j Qs qm=0,qj=Ws kq[16]{};Zy ng(Yc,Y k7 L qm==16 J bt=0,ni=-1,mi=Jk r3[16]{};Z8<Ue
;++k Kh jd=qr[Xm]H j=0;j<16;j++)r3[j]+=jd[j]==F[Ve;}Z7<16;i++L r3[i]>ni)ni=r3[i],bt=i;if(kq[i]<kq[mi])mi=i;}qj=ni*10>=N*9?bt:mi;if(k7<kq[qj])Z;}kq[qj]=k7;Ua)qr[Vd][qj]=Xq(i+1);qj=(qj+1)&15;qm=I qm+1,16);vz();}};O ug qg;Xl zb Q,zg Q;Xl uj Q,xx Q,na;Xl gb,ps;Xe gc,y7;Xg ke(V7&zk L N<4)Z;Xe ev Q,mj Q;Z7+1<N;++i J a=Vd,b=F[i+1];ev[i]=sv(K4 Vk(K4 U ml Yv j=0;j<Xs;j++)ml+=qg.qr[a][j]==b;uj[a]=ml;ev[i]+=gc*(.001+40*Wg)*ml/16.;mj[i]=ev[i];}na=0;uj[F.back()]Yv Zp if(uj[j]<gb)xx[na++]=j;S gf=((Ue)*58)/100;X7(mj,mj+gf,mj+(Ue))T thr=mj[gf]U q9=0;Ua L i+1==N||ev[i]<thr||i-q9+1>=16||!Vp(16)){Yd=q9;k<=i;++k){zb[Xm]=i-k+1;zg[Xm]=k-q9+1;}q9=i+1;}}}Xl pw Q,xe=0;Xe y8 Q;Xg k8(Yc){O pair<Y,S>xr Q;S n=0;Z8+1<N;++k J a=Xm,b=F[Ve T v=sv(K4 Vk(K4;xr K5={v-V v,y8[a])-k6*vt[b],a};}xe=V 1,I n,N/10));X7(xr,xr+xe-1,xr+n);Z7<xe;++i)pw[i]=xr[i].Xy;}Wk kr(V7&zk,Qy,D qe=0){Zm r0=Vw;Zj b0=Qx(r0 V3,b1=Qx r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Vm(((Zm)b1*Qx N)V3,y;{Yw xb=Yj[pw[((b1 Wq)*Qx xe)Wq]],msk=-Vm((xe!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yw px=F[x];P Zj cs=I qe?qe:24u,Qx ji[px]);Zm r1=Vw U py=0;if(qe Hu&&(r1 V3<1073741824u J v=qg.qr[px][Vp(Xs)U8 y=X5;}X1!cs||Qx(r1 V3<687194767u)y=Vm(((Zm)Qx r1*Qx N)V3;Yr{Zj k1=1u+Qx(((Zm)Qx r1*cs)V3 U y9=pl[Qw)px*24+Vp(Vm k1)];y=Yj[y9&0xFFFF];py=y9 Wq C Ju)M Zm r2=Vw U r4=(qe||Qx(r2 V3<2576980378u)?I 6,N):N;S kf=1+Vm(((Zm)Qx r2*Qx r4)V3 J2 lt=x<y;Z5 sd=(r2&1ULL)!=0;if(py&&((r2>>40)&3ULL))sd=(py==2)X qe&&((r2>>42)&7ULL)<3ULL J r5=sd?zb[F[y]]:zg[px];kf=r5 Qs a1=sd?x+1:V 0,x-kf+1),b1p=sd?y:x+1,c1=sd?I Ue,y+kf-1):y-1;S b2=sd?I x,y+kf):V y+1,x-kf+1);Vx=0;W=lt?a1:y;Vv=lt?b1p:b2;X4=lt?c1:x;zy(Xx;Ye}if(N>=3&&b1<1073741824u J p1=Vp(N),d=1+uf(zk),p2=p1+d;if(p2>=N)M Vx=1;W=p1;X4=p2;Vv=-1;vy(Xx;Ye}Zj rl=Qx(Vw V3 U jh=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jh=4+Vp(5)U d=uf(zk),i=Vp(N)J2 fw=(Vw&1ULL)!=0;Vx=0;W=fw?i:i-d;Vv=fw?i+jh:i;X4=fw?i+jh+d-1:i+jh-1;if(W<0||Vv<=W||X4<Vv||X4>=N)M zy(Xx;Ye}V1 r6(V7&zk,Qy,S kk,S uk){Zm r=Vw U x=Vp(N),y X(r&7)<2&&xe)x=Yj[pw[Vp(xe)]]U u=F[x]X(r&24)&&K6)y=Yj[pl[24*u+Vp(1+Vp(I 12,K6)))]X0];X1(r&J0 Hu J v=Va[Vp(Xs)U8 y=X5 U4 y=Vp(N)X Ju)Wl a=I x+1,y),c=V x+1,y)U p=1+Vp(kk),q=1+Vp(kk)X(r&192)Jy)p=zb[F[y]],q=zg[u]X((r>>12)&15)<(D)uk)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U4 b=a+p,d=c+q;if(a<0||b>=c||d>N)Hf;m.j=c;A bu=Vr J x=Xq(i-1),y=Xq(j-1),v=Xq(i),w=Xq(j)H8(y,w),t=sr(x,w),z=H9);};bu(a,c);bu(b,d);V6=(Yi[d]W1[b])*(Yn[c]W5[a])-(Yn[d]W5[b])*(Yi[c]W1[a]);Ye}V1 ul(Ya Qn;V9<b Vy R v:xq[Xm])if(X5>=b&&X5<d)M Yd=c;k<d Vy R v:km[Xm])if(X5>=b&&X5<c)M Ye}V1 mm(Ya Qn;V9<b Jo+d-b>hi[Xm])M Yd=c;k<d Jo+a-c<lo[Xm])Wl xs=d-c-(b-a)X xs)Yd=b;k<c Jo+xs<lo[Xm]||k+xs>hi[Xm])M Z ul(Xx;}Xg w0(Yb Qn;S um Q;A p=F.Vl;Hn(p+a,p+b,um);Hn(p+c,p+d,Ku)W6(p+a+(d-c),p+b,(c-b)*Vj);Hn(um,Ku,p+d-(b-a));Hn(Ku,Ku+(d-c),p+a);s.zf(a,d-1);}V1 jz(Ya){Z Vx==2?mm(Xx:Vx==0?vu(Xx:jx(Xx Q0 xf(Yb L Vx==2)w0(Xx;X1 Vx==0)u8(Xx;Yr wz(Xx;Uq);}Q6 xy(Ya,S mo,Y qf=Uo L mo==0)Z-Q7)V6*qu;X2 v=wy(s.G,Wg,Q7)m.ph*0.001)-qf*Q7)V6*qu-Q7)Qz*2e-6;Z(Wh+V6>qP&&V6>0)?Yk:v;}Xe yb(V7&zk,S mo Wr v0=Jk nj Yv it=0;it<4000&&nj<600;it++){Ho X!kr(Qi)Wb d=xy(s,m,mo)X d<0&&isfinite(d)){v0+=-d;nj++;}}Z nj?(v0/nj)/0.9:1e-6;}O qc je;Xe kg=Yk;Xg qp(Yc L Wh>qP)Z;Y f=s.qD(Jx f>kg){kg=f;je=s;}}Zx qb{Q9 qw=1000000;Z5 z8=Zo S qx=0,qz Q={},qO[Kd,zj Q;Ym)Xd fz[528]
{},f0[528]{},qo[528]{};Zy nk(Yc){Kt J&w=zj[Xm];w=Xw w+(qO[k]?2:-1),4,20);}xv(s);Kt)qz[Ve=qz[k]+qO[k];qx=qz[N];}Xl qt(S v,Jj){Z V{0,Wc-k,k-U5})Wt ks(Yc,Jj J v=Xm;fz[k]=Wc-k;f0[k]=k-U5;qo[k]=zj[v];qO[k]=qo[k]*qt(v,k)Wt xv(Yc){Kt)ks(s,k)Qs zh(P Qy)Jb qx?qz[Ui]-qz[W]:0 Qs yd Yx,S e)P{O P VH id=Ub,7,8,9,10,11,12,13,14,15};VH v0{},bad{}Kb ye=[](P Xd*p)AL{VH Hh}H r=0;r<2;r++){P Xr sh=r?a-b:e-b;Yw to=r?e:b;R i=r?b:a;i<to;i+=16){VH x=ye(fz+i)-sh,y=ye(f0+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<Xr(to-i);bad|=d>8;v0+=d*ye(qo+i)C!nl(bad))Z qw C nl(v0))Z 0;VI t=((VI)v0<<16 Wq)+((VI)v0 Wq)Uz t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=Xr __attribute__((__vector_size__(16)));Ke yf>Z5 f1(S xg,S to,S sh,S&q2,yf&xz)P{if(xg>to)Ye S i=xg;O P qF id=Ub,7};qF v0{},nm{}Kb ye=[](P Xd*p){qF Hh}Zg;i<=to;i+=8){qF x=ye(fz+i)-Xr(sh),y=ye(f0+i)+Xr(sh);qF d=x>y?x:y;d=d>nm?d:nm;if(i+7>to)d&=id<=Xr(to-i);qF j2=d>Xr(8)X __builtin_memcmp(&j2,&nm,Y2 j2))M v0+=d*ye(qo+i);}q2+=v0[0]+v0[1]+v0[2]+v0[3]+v0[4]+v0[5]+v0[6]+v0[7]Uz!xz(q2);}Ke yf>S xh(Ya,S k9,yf xz)P{if(z8)Z 0;P Yf=X4;if(Vx==2 J j=m.j,d=c+1,z=-k9 X!f1(a,b-1,d-b,z,xz)||!f1(j,c,a-j,z,xz)||!f1(b,j-1,d-j-b+a,z,xz))Z qw;Z z C Vx J Vf[c],u=qt(x,c),v=qt(y,a)X V Qd>8)Z qw;Z qo[a]*u+qo[c]*v-qO[a]-qO[c]C f0[a]+c-b+1>8||fz[b]+b-a>8)Z qw;Yw z=yd(a,b,c+1)Uz z==qw?z:z-k9 Wt jq(Ya,S q2 L z8)Z;Yw bv=qx;qx+=q2;Yw a=W,c=X4;if(Vx==1){ks(s,a);ks(s,c)U4 V9<=c;++k)ks(s,k)X qx){Yd=bv?a:0;k<=(bv?c:Ue);++k)qz[Ve=qz[k]+qO[k]X bv&&q2)Yd=c+2;k<=N Vy qz[k]+=q2;}}};Xe gg;O X2 un=0.253,gh=1.29,yg=1.16;O X2 r7=2.4;Xg mp(Yc,S u J i=U6,qm=Ws r=1./(Uu)T xr[24],z3=0.002+100.0*Wg;S*jd=pl.Vl+24*u;R v:q7[u]J j=X5,p=Xq(j-1)T u6=sv(Qd Vk(Qd,r8=sv(p,v)Vk(p,v)U dv=V8(v,i+(i<j)),du=V8(u,j-(i<j));ll rb,rc;if(i<j){ll om=Yi[j]W1[i+1],pm=Yn[j]W5[i+1];rb=qR[v]*pm-x8[v]*om;rc=om*x8[u]-pm*qR[u]U4{ll om1=Yi[i+1]W1[j+1],pm1=Yn[i+1]W5[j+1],om2=Yi[i]W1[j],pm2=Yn[i]W5[j];rb=om1*x8[v]-pm1*qR[v];rc=qR[u]*pm2-x8[u]*om2 J1 gi=z3*I 0.5,0.06*dv)+Xw 0.65*Y(rb)H1)T gj=z3*I 0.5,0.06*du)+Xw 0.65*Y(rc)H1)U y9=((gi<=gj?2:1)<<16)|v;Y wa=p<0?0:r8-pn[p]T zl=u6-gg*br[X8-k6*wa-(1-k6)*vt[v]*jj-I gi,gj)-z3*(0.25*abs(i-j)/N)X p>=0)zl-=y7*z3*(uj[p]/16.0)X v==q7[u].front())zl+=.35*z3;Y z=u6*r,reg=z-(vt[v]+pn[u])*r,di=abs(i+1-j),r9=r*br[X8 T pu=rc*(r*qu),pv=rb*(r*qu)T va=Xw I pu+.1*du,pv+.1*dv),-1.,3.)T xu=.29*I 8.,.2*I du,dv))-.74*Jl.2*du)-.54*Jl.2*dv)T x0=1.9*z+3.02*reg-1.16*V 0.,reg)-1.18*wa*r-1.37*Jl r9);x0+=xu-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q7[u].front());x0-=gh*(p>=0?uj[p]/16.:0.);x0-=yg*(.39*Xw pu,-1.,3.)+.25*Xw pv,-1.,3.)-.24*Xw I pu,pv),-1.,2.)+.71*va+.51*Xw va,0.,2.));zl=(1.-un)*zl*(r*4.9)+un*x0-r7*(i+1==j)U k=qm++;X6 k&&xr[k-1]<zl){xr[k]=xr[k-1];jd[k]=jd[k-1];--k;}xr[k]=zl;jd[k]=y9;}}Xe j3(Yc Wr v0=Hl;R Vg++v)v0+=abs(Y(qR[v])*Yn[N]-Y(x8[v])*Yi[N])*qu;Z Xw 0.003*N/(v0+0.1),0.45,4.0);}Xl vb Q[32],mr[25][32];Xg ms(S u,D sh J cs=I sh,(D)K6);Z7<32;++i J h=mr[cs][i];vb[u][i]=cs?pl[u*24+h]:u;}}Xg mt(D sh){Z7<=N;U0 qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Wr gk=0,g=Jk j Yv i=1;i<=k;++i)g+=Uo/i;Z7<k;++i){gk+=g/k;g-=Uo/(i+1);X6 j<32&&(j+.5)<32*gk)mr[k][j++]=i;}}R u=0;u<N;++u){ms(u,sh)H Vg++v)Kf=(Jg);}}Xl mv=2,hc=6,mw=3;V1 gl(V7&zk,Qy){Zm r=Vw U u=U3 Zm(Zj(r))*N)V3 X S(r>>Ky(r Wq X0)*na)Wq];X1(r&3)Jy&&xe)u=pw[((r Wq X0)*xe)Wq]U id=0,x=U6,e=vb[u][(r>>35)&31]U v=e X0;if(U3 r>>47)&7)<mv Hu){id
=((r>>56)*Xs)>>8;v=Va[id]X v<0||Xq(x+1)==v){id=qg.uh(u,id,(r>>4)&255);v=Va[id U8}e=v Qs y=X5 X Ju)M Z5 x4=x<y;Z5 za=((e Wq)&&((r>>40)&3))?Z5(e U2:Z5(r>>42&1)U kf=1+U3(r>>50 X0)*hc)>>14)X U3 r>>43)&7)<mw)kf=za?zb[v]:zg[u];{if(za?(x+S(x4)<Wc-8||x+S(x4)>U5+8):(y-S(x4)<Qb-8||y-S(x4)>Wi+8))M}if(!(e Wq)&&mv>S(r>>47&7)Hu J bw=id;kf=1;if(za){X6 y+kf<N&&qg.qr[F[y+kf-1]][bw]==F[y+kf])++kf U4{X6 x>=kf&&qg.qr[F[x-kf]][bw]==F[x+1-kf])++kf;}}S z=za?y+kf:x+1-kf;S a=W=x4?I x+1,V 0,z)):y;S b=Vv=x4?(za?y:x+1):I x,V y+1,z))U c=x4?V y,I N,z)):x+1;X4=c-1;S i=a?Hr-Kn,j=F[b-1],k=Kg-1],qS=Hr],qO=F[b],qN=c==N?N:Kg];Zj g=qd[i][qO]+qd[j][qN]+qd[k][qS],h=Vn[i]+Vn[j]+Vn[k];m.ph=S(g&Yq-S(h&Yq;Qz=S(g Xh-S(h Xh;V6=(Yi[c]W1[b])*(Wo)-(Yn[c]W5[b])*(Wn);Ye}Xl kt Q[6],xc Q,gm;Xe gn,ja;O Xd jk Q8;Y4 S vc(Yc,S a,S c Uh=Hr-1],v=Kg-1],Vf[c]Uz jk[u][y]+jk[v][x]-jk[u][x]-jk[v][y];}Xg uq(Yc,S u J a=U6+1,n=0,k[6]X a<N)R z=0;z<K6;z Jz b=Yj[pl[24*u+z]X0]U d=abs(b-a)X!b||d<2 Uf v=F[b-1],Vf[b]U qS=V8(x,b)+V8(y,a)U qP=V8(u,b-1)+V8(v,a-1)U g=vc(s,K4-S(gn*28000*Q7(d)/N+.16*I 9,I qS,qP)))Jx n>=6&&g<=k[5]Uf t=I n,5);X6 t&&k[t-1]<g)k[t]=k[t-1],kt[u][t]=kt[u][t-1],--t;k[t]=g;kt[u][t]=y;n=I 6,n+1);}xc[u]=n;}V1 gp(V7&r,Qy,S kk,S uk Uh=Xf(N),x=U6+1 X!xc[u]||x>=N)Wl y=Yj[kt[u][Xf(1+Xf(xc[u]))]]X x>y)Ug(x,y)X!x||x+1>=y)Wl Kx,d=Ws qk=-1e99;Qh<gm;j++){Zm w=Ki U i=1+U3(w V3*kk)V3 U k=(w&15)<(D)uk?i:1+U3(w>>8 X0)*kk)Wq)U qS=x-(w&16?i:0),qN=y-(w&16?k:0),qP=qS+i,qO=qN+k X!qS||qS<0||qP>=qN||qO>=N Uf f=w&16?vc(s,qS,qN):vc(s,qP,qO);ll zd=(Yi[qO]W1[qP])*(Yn[qN]W5[qS])-(Yn[qO]W5[qP])*(Yi[qN]W1[qS])T q=f-zd*ja;if(q>qk)qk=q,a=qS,b=qP,c=qN,d=qO,V6=zd C!a)Hf;m.j=c;A jf=Vr J x=We,y=F[j-1],v=Vd,w=F[j]H8(y,w),t=sr(x,w),z=H9);};jf(a,c);jf(b,d);Ye}Xe vd[4096];Xl my,mz;V1 fan(V7&r,Qy,Xz gq,Y&zm){Zm a=Ki,b=Ki U u=U3 Zm(Zj(a))*N)V3 X S(a>>Ky(a Wq X0)*na)Wq];X1!(a&3)&&xe)u=pw[((a Wq X0)*xe)Wq]U i=U6+1,e=vb[u][a>>35&31],v=e X0;if(S(a>>46&7)<mv Hu){v=Va[(a>>56)*Xs>>8 U8 e=v Qs j=X5 X i==j||i-1==j)M Z5 za=e Wq&&(a>>40&3)?Z5(e U2:Z5(a>>42&1)X za?V8(v,i-(i>j))>8:V8(u,j-(i<=j))>8)Wl x=i==N?N:Vd,y=!j?N:F[j-1];ll q=Yi[j]W1[i],p=Yn[j]W5[i]T qK=qu*qf*p,qJ=qu*qf*q;S kf=S(a>>43&7)<mw?(za?zb[v]:zg[u]):1+U3(a>>50)*mz)>>14)U mn=i<j?(za?j+1:0):j+1,mx=i<j?(za?N:i-1):i-1;if(mn>mx)Wl k=za?I mx,j+kf):V mn,i-kf);Zj l=Kf,h=Vn[u]+Vn[y];X2 z3=Jm;Y th=1/z4,qk=Jk m0=-1;Qe;t<my;t Jz w=k+(za?t:-t)X w>mx||w<mn)w=za?mn+t-1:mx-t+1;if(w<mn||w>mx)Y1 S o=w?F[w-Kn,d=w<N?F[w]:N;Zj ge=l+qd[y][d]+qd[o][x],k9=h+Vn[o]U dg=S(ge&Yq-S(k9&Yq,dr=S(ge Xh-S(k9 Xh T xa=vd[b&4095]*th;Y z=gq+dg*z3-dr*2e-6-(Yi[w]W1 Qf*qK+(Yn[w]W5 Qf*qJ+xa;if(z>qk){qk=z;zm=xa;m0=w;m.ph=dg;Qz=dr;Y1}b>>=12 C m0<0)M k=m0;W=I{i,j,k});X4=V{i,j,k})-1;Vv=i+j+k-W-X4-1;V6=(Yi[k]W1 Qf*p-(Yn[k]W5 Qf*q;Ye}Xl ur,pz;Wk hd(Yb,qb&w,Y xa,X9,RNG&r J Yz=Ui;Z5 zr=b-a<c-b;if(I b-a,c-b)>4||c-a<3)M Zm w1[8]={}Kb&jd=zr?ko:kx;A jf=Xa v Kh*p=&jd[kw*v]H z=0;z<kw;z++)w1[z]|=p[z];}U l=zr?b:a,h=zr?c:b;Yd=zr?a:b;k<(zr?b:c)Vy jf(Xm)U p Q,t Q,n=0,f=0;Z5 m1=pz&&Xf(16)<pz;S kh=-1;R d=0;d<h-l;d Jz k=zr?l+d:h-d-1,x=Xm;Z5 m2=w1[x>>6]>>(x&63)&1 X!m2&&m1&&k==kh){m2=Hm;jf(x)C m2 L n>=ur)M t K5=x;if(m1&&((zr?zb[x]:zg[x])>1))kh=k+(zr?1:-1)U4 p[a+f++]=x C!n||!f)M if(zr){Hn(F.Zz+a,F.Zz+b,p+a+f);Hn(t,t+n,p+c-n)U4{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hn(F.Zz+b,F.Zz+c,p+a+n)Qs dg=0,de=0,xh=-J4,u=Xq(a-1),v=u;ll po=Yi[a]
,dc Yv i=a;i<=c;i Jz x=i==c?Xq(c):p[i],y=Xq(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xo-S(k&Xo;de+=S(j U2-S(k U2;u=x;v=y;if(i==c)Y1 S d=V8(x,i)X d>8)M xh+=d*w.zj[x];dc+=(po-Yi[Yj[x]])*x8[x];po+=qR[x]C Wh+dc>qP||dg*Xt-de*2e-6-qf*dc*qu+xa<=qa*xh)M Hn(p+a,p+c,F.Zz+a);s.zf(a,c-1);Wh+=dc;s.Gi+=dg;s.Ei+=de;s.k5();w.jq(s,m,xh);Ye}Xe wb[65536],bx,v1;Xl gs,bz;Wk m3(V7&r,Qy,Xz qa,Y&zm J a=(xe&&Xf(4)Jy)?(Yj[Qt]+1)%N:Xf(N)U jh=I N-a,Xf(16)<bz?zb[Hr]]:1+Xf(gs))U b=a+jh,Vf[b-1],fl=0,fm=N-jh;R i=a;i<b;i++Uh=Vd;fl=V fl,Qb-i+a);fm=I fm,Wi-i+a)H v:km[u])if(X5<a)fl=V fl,X5+1)H U7)if(X5>=b)fm=I fm,X5-jh)C fl>fm)Wl l=Xq(a-1),h=Xq(b)Kb zl=Vr){Zj z=u7(K7 Uz S(z&Yq*Jm-S(z Xh*2.e-6;}T jj=Kj*(Wo),b3=Kj*(Wn)T c0=zl(l,x)+zl(y,h)-zl(l,h)-jj*Yi[a]+b3*Yn[a];D he=Ki X0;Y qM=bx/z4,ss=Jk q1=-1;Y qk=c0+qM*v1*wb[Ki X0]-I 2.e-3,qa*8);Yd=fl;k<=fm+jh;k++L(k>=a&&k<=b)||(k<a?k:k-jh)<fl||(k<a?k:k-jh)>fm Uf i=Xq(k-1),j=Xq(k)T z=zl(i,x)+zl(y,j)-zl(K7-jj*Yi[k]+b3*Yn[k]T nx=wb[(he+k)X0]*qM;if(z+nx>qk)qk=z+nx,q1=k,ss=nx C q1<0)M W=I a,q1);X4=V b,q1)-1;Vv=q1<a?a:b;zy(Xx;zm=V 0.,ss);Ye}Xl nn,yh Q[12],nr Q;Xg zp(){Wu J n=Ws ue[12]Ka{if(qo[X8<-1e6 Wb x=qo[X8-jj*pn[u]U t=I 11,n)X n==12&&x<=ue[11])B X6 t&&x>ue[t-1])ue[t]=ue[t-1],yh[v][t]=yh[v][t-1],t--;ue[t]=x;yh[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xl ve;Xe jr,zu,vf;Xe wc,m4,m5,z7;O array<ll,3>m6[24];Xl q4;Xl np,vg;Xe we;O Vh f3 Q8;Xl b4,m7;Ke qM,class qF>AL Y4 Zy swing(qM*qS,S x,S y,S W3,S Xy){qM t[528];Yw n=x+y,qT=32/Y2(qM)Kb zm=[](qM*to,P qM*xg,S n,qM jf)AL{S i=0;qF v Zg;i+qT<=n;i+=qT){Zw&v,xg+i,J0;v+=jf;Zw to+i,&v,32)C i<n L n>=qT){Zw&v,xg+n-qT,J0;v+=jf;Zw to+n-qT,&v,32)U4 for(;i<n;U0 to[i]=xg[i]+jf;}};zm(t,qS,n,0);zm(qS,t+x,y,W3);zm(qS+y,t,x,Xy)Q0 us(Hz Qy,S q2 L w.z8){xf(Xx;Z;}Yw a=W,x=Vv-a,y=Ui-Vv,n=x+y,e=a+n,q=I x,y)U*p=F.Vl X q<=4){O Ja id=Ub,7};O P VS is=Ub,7}J2 up=x<=y;Yw l=n-q,xg=up?q:-q,W3=up?0:q,cz=a+(up?l:0),hf=up?a:Vv;Yw dO=up?S(Yi[a]W1[Vv]):S(Yi[e]W1[Vv]),dP=up?S(Yn[a]W5[Vv]):S(Yn[e]W5[Vv])U w2[4];Z8<q Vy w2[k]=p[hf+k]U*P TO=(S*)Yi+1,*P TP=(S*)Yn+1;A xs=Xa o)AL{Yw k=a+W3+o;Ja in=id<l-o;P VS is2=is<Xr(l-o)Kb nq=Xa*qS,S jf)AL{VI v,w;Zw&v,qS+k+xg,J0;Zw&w,qS+k,J0;v=in?v+jf:w;Zw qS+k,&v,J0;}Kb nu=[&](Xd*qS,S jf)AL{VS v,w;Zw&v,qS+k+xg,16);Zw&w,qS+k,16);v=is2?v+Xr(jf):w;Zw qS+k,&v,16)Uz v;};nq(p,0);nq(TO,dO);nq(TP,dP);nu(w.fz,xg);nu(w.f0,-xg);nu(w.qo,0);}X up)R o=0;o<l;o+=8)xs(o);Yr R o=(l-1)&~7;o>=0;o-=8)xs(o)U uo=TO[cz-1],up2=TP[cz-1];Z8<q Vy{Yw v=w2[k],z=cz+k;P A&f=yz[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fz[z]=f.e-z;w.f0[z]=z-f.l;w.qo[z]=w.zj[v];}V9<e Vy Yj[Ut]=k U4{S*z=p+a,t Q X x<y){Zw t,z,Vj*x)W6(z,z+x,Vj*y);Zw z+y,t,Vj*x)U4{Zw t,z+x,Vj*y)W6(z+y,z,Vj*x);Zw z,t,Vj*y);}ll o=Yi[a],r=Yn[a];V9<e;k Jz v=Ut;A&z=yz[v];X5=k;Yi[Ve=o+=z.o;Yn[Ve=r+=z.p;w.fz[k]=z.e-k;w.f0[k]=k-z.l;w.qo[k]=w.zj[v];}}S bv=Hs;Hs+=q2;if(bv||Hs J q9=bv?Jn[a]:0;V9<e;k+=8){VS u,v,c;Zw&u,w.fz+k,16);Zw&v,w.f0+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yt(u,VI);Zw w.qO+k,&d,J0;}V9<e Vy Jn[Ve=q9+=w.qO[k]X Hs L!bv)fill(Jn+1,Jn+a+1,0)X!bv)fill(Jn+e+1,Jn+N+1,q9);X1 q2)Yd=e+1;k<=N Vy Jn[k]+=q2;Qc W)s.u6(W-1);s.u6(W+y-1);s.u6(X4);Uq);}Zx v2{S yl Q[16],qj=0;Z5 xx=Zo Zy x5(){W4 Y3(yl[u],16,-1)Ka Qe;t<Xs;t Jz v=Va[t]X v>=0)yl[v][t]=u;}}Zx nv{S i,j,k;}U gt(Yc,S g,nv*hg,S c2 L!xx||Xs<4)Z 0;Yw u=F[g-1],v=F[g]U m=0,l=0,r=0,k9[4],vs[4],t=qj;A nw=Vr,Jj L i<j?(k<i||k>j):(k>j&&k<i))hg[m++]={i,j,
k};}X++qj>=Xs)qj=0;A jf=Vr,S t J a=We,b=F[j]U h=i-1,k=j+1;h=V 0,i-zg[a]),k=I N,j+zb[b]);nw(i,j,k);nw(i,j,h);};constexpr S w3=2;R z=0;z<Xs;z++){t=(t+1==Xs?0:t+1)U a=yl[v][t],b=Va[t]X a==u||b==v Uf i=a==-1?-1:Yj[a]+1,j=b==-1?-1:Yj[b]X i==-1&&j==-1)B Z5 p=l<w3&&a!=-1&&i!=g+1,q=r<w3&&b!=-1&&j+1!=g;R x=0;x<l;x++)if(k9[x]==a)p=Zo R x=0;x<r;x++)if(vs[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nw(g,j,i)X p){k9[l++]=a;jf(i,g,t)C q){vs[r++]=b;jf(g,j,t)C l>=w3&&r>=w3)Y1}Z m;}}zv;Zx Tide{S at=2048;Vh gu[32768]U x5(ll c,ll g,ll e)P{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Z5 m8(Ya,Y j4)Jb Vh(at-gu[x5(Wh+V6,s.Gi+m.ph,s.Ei+Qz)])<=32 Wt x6(Yc){gu[x5(Wh,s.Gi,s.Ei)]=++at;}}vv;Xl vh[24][3],b5[24][3];Zx hh{Y zi=0,ym=0,kl,ki,j5,z6=0,rr[Hp,bb[Hp;E rf[Hp,bf[Hp;Zy xv(){zi=0 Wt jq(Yc,Y q0){kl=Xt;ki=Uu T x7 Q;X3(pn,N,rr);X3(vt,N,bb);rr[N]=bb[N]=-1e9;Z8<Ue;k++Uh=Xm,v=F[Ve;D e=Vn[u];x7[k]=pn[u]+vt[v]-(e&Yq*kl+(e Vi Qs x=Ue-V 1,N/J0;X7(x7,x7+x,x7+Ue)T h=x7[x]+.035*ki X!z6)z6=h;Yr z6+=.22*(h-z6);ym=V.03*ki,z6);zi=.855;zi*=Xw.958-q0,0.,.16)*6.25;j5=.70*ki;R u=0;u<=N;u++)rf[u]=E(rr[u]-ym),bf[u]=E(bb[u]);}Z1 E c3(S u,S v,Zj e)P{Y z=rr[u]+bb[v]-(e&Yq*kl+(e Vi;Z E(zi*Xw z-ym,0.,j5));}Z1 Y wf(S x,S y,S z,S qS,S qP,S qN,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Jb c3(x,qP,e)+c3(y,qN,f)+c3(z,qS,g)-c3(x,qS,h)-c3(y,qP,i)-c3(z,qN,j);}Z1 Y jf(Ya)P{if(!zi||Vx)Z 0.;Yf=X4;S x=a?Hr-Kn,y=F[b-1],z=Kg],qS=Hr],qP=F[b],qN=c+1<N?Kg+Kn;Z wf(x,y,z,qS,qP,qN,qd[x][qP],qd[y][qN],qd[z][qS],Vn[x],Vn[y],Vn[z]);}}z5;Xg ut(Z4){X2 es=29000/(Wg*100+J9);y6=1/es;Xb sf=Xt*es,rf=2e-6*es,st=z5.zi,li=z5.j5*es;Y9){Xb a=st?z5.rf[i]*es:0;E b Xi Ur b[j]=st?a+z5.bf[j]*E(es):0;P Zj*q=qd[i];Xd*o=fy[i]Ur{E v=S(q[j]&Yq*sf-S(q[j]Xh*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;o[j]=Xr(S(v+st*z+4e4f+.5f)-40000);}o[N]=0;}Y3(fy[N],512,0);s.Wd;}Zx b6{Zx Way{D Xr a,b;Hq hj{Way fn[2];};hj gv Q8;Zx wg{Xr i,j,x,y;};wg x6(Ya,S g J l=W,c=Vv,h=Ui;S zh=g==l?h:g==c?l:c,gw=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xq(zh-1),y=Xq(gw)Uz{(Xr)a,(Xr)b,(Xr)x,(Xr)y}Wt wh(wg u L xd)Ug(u.i,u.j),Ug(u.x,u.y)Kb&h=gv[u.i][u.j]U n=2;Jj=0;X6 k<n-1&&(h.fn[k].a!=u.x+2||h.fn[k].b!=u.y+2))k++Zg;k;k--)h.fn[k]=h.fn[k-1];h.fn[0]={(D Xr)(u.x+2),(D Xr)(u.y+2)}Qs f4(Yc,S g,v2::nv*c2,S tc J a=F[g-1],b=F[g]Kb&h=xd?gv[b][a]:gv[a][b]U n=2;R v=0;v<n;v++Kh q=h.fn[v]X!q.a)Y1 S x=q.a-2,y=q.b-2;if(xd)Ug(x,y)U i=x<0?0:Yj[x]+1,j=y<0?N:Yj[y]X i==g||j==g)B A jf=Xa p,S q,Jj L p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;if(k==q||k==p)Z;c2[tc++]={p,q,k};}X j<N)jf(g,j,i);X1 i>0)jf(i,g,j);}Z tc;}}jl;Q9 MSZ=65536;Zx Memo{Zx Cell{Vh xr,hl;E j6;}gx[MSZ];D hn(Ya){D x=F[W]*509+F[Vv],y=F[X4]*509+F[Vv-1];D z=(Xq(W-1)+1)*509+Xq(Ui)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gy;Yy E m9=1e-5f;Xl js;Wk ku;Q9 gz=5;Wk zw(Hz Qy,Y j6,X9,S q6 L q6==q4)ku=false,js=8;D x5=gy.hn(Xx;A&f5=gy.gx[x5/(65536/MSZ)Wq];P Vh g0=x5;E ny=j6;if(f5.xr==g0&&Vh(vv.at-f5.hl)<1024&&j6<=f5.j6+.024*z7)Wl k9=J4;m6[q6]={Wh,s.Gi,s.Ei}Kb no=[]Vm{M}U v=Jr,m,k9,no)X v==w.qw)M us(s,w,m,v);j6-=v*qa;S n0[3]={W,W+Ui-Vv,Ui}U g=-1;Y rd=1e5;A wi=Xa k L k<=0||k>=N)Z;S x=F[k-1],y=Xm;Zj e=Vn[x]T z=(e&Yq*Xt-J9*((e Xh*.001)-pn[x]-vt[y]X z<rd)g=k,rd=z;}H t=0;t<3;t Jz k=n0[t];wi(k);vh[q6][t]=Xq(k-1);b5[q6][t]=Xq(k);}Yd=q6+1;k<=q4 Vy Qh<3;j Jz x=vh[k][j]X x>=
0&&Xq(Yj[x]+1)==b5[k][j])wi(Yj[x]+1)C g>0 Uh=F[g-1],v=F[g]U j5=I K6,m7)U n=I nn,nr[v])T qk=q6?-zu:0.,yo=Ws j7=q6?-zu-m4*z7:0.;Y wj=q6?m5*z7:0.;qv uu,vi;S g1=N,g3=N J2 p3=q6&&!ku;Y Xy=qk,kj=0.;S uv=j5+n;S ta=uv?b4:0;__builtin_prefetch(xd?&jl.gv[v][u]:&jl.gv[X8);v2::nv x9[64]U tc=zv.gt(s,g,x9,gz);tc=jl.f4(s,g,x9,tc);Ym)Xl ci[136],cj[136],ck[136]U ns=0;Yw*qK=F.Vl,*qJ=Yj.Vl;P ru*TO=Yi,*TP=Yn;R t=tc;t--;Kh&o=x9[t]X o.i==o.j||o.i==o.j+1)B ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k C ta J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]H z0=0;z0<uv;z0 Jz z=j5==n?(z0>>1)+((z0&1)?j5:0):z0,i=g,j=g;if(z<j5)j=qJ[pl[u*24+z]X0];Yr i=qJ[yh[v][z-j5]]+1 J2 in=i>j;Yw a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U3 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qe,z=0,kf=1;t<ta;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-kf);ck[ns+1]=I h1[z],k1[z]+kf);ns+=use[z]X++z==uv)z=0,++kf;}}R t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Xb sf=y6,cf=Kj,pf=qa,rm=j6;Yw*lk=s.lw;P Xd*jn=fy[0]Kb c4=[](VI x)AL{Z Yt(x,VF);}Kb tb=[Kz,q-(q>0?(VI){}+1:(VI){}))Uz q==0?(VI){}+N:x;}Kb yp=[Kz,q+(q==N))Uz q==N?(VI){}+N:x;};Ym)Kc wk[136];O D Wp zz[17];Xb rd=E(j7)-m9;Qe;t<ns;t+=8){Ja qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),re=qE<qI?qE:qI,ho=qE+qI-re,qG=re<K?re:K,qO=ho>K?ho:K,qN=qE+qI+K-qG-qO;VI ok=(K!=re)&(K!=ho)&~((qG==W)&(qO==Ui)&(qN==n0[1])Jx!w.z8)ok&=(kv(w.f0,qG)+qO-qN<=8)&(kv(w.fz,qN)+qN-qG<=8)X!wl(ok)){zz[t>>3]=0;B}Ja x1=tb(qE),y1=yp(qE),x2=tb(qI),y2=yp(qI),x3=tb(K),y3=yp(K);Ja f=kv(jn,(x1<<9)+y2)+kv(jn,(x2<<9)+y3)+kv(jn,(x3<<9)+y1)-q8(lk,x1)-q8(lk,x2)-q8(lk,x3);Ja po=q8(TO,qE),pp=q8(TP,qE);VF f6=rm+c4(f)*sf-(c4(q8(TO,K)-po)*c4(q8(TP,qI)-pp)-c4(q8(TP,K)-pp)*c4(q8(TO,qI)-po))*cf;if(Hs)f6+=pf*c4(q8(Jn,qO)-q8(Jn,qG));*Yl(wk+t)=f6;zz[t>>3]=wl(ok&(f6>rd));}Qe;t<ns;t+=8){for(D f=zz[t>>3];f;f&=f-1 L wk[t+Up(f)]<=E(j7)-m9)B Yw q=t+Up(f),i=ci[q],j=cj[q],k=ck[q],a=I K7,b=V K7,qG=I a,k),qO=V b,k),qN=a+b+k-qG-qO;Yw xi=i?qK[i-Kn,yi=i<N?qK[i]:N,xj=j?qK[j-Kn,yj=qK[j],xk=k?qK[k-Kn,yk=k<N?qK[k]:N;P ll po=TO[i],pp=TP[i];qv h;h.a=qG;h.b=qN;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],qS=e1+e2+e3,qA=Vn[xi]+Vn[xj]+Vn[xk];h.ph=S(qS&Yq-S(qA&Yq;h.pk=S(qS Xh-S(qA Xh T f6=j6+h.ph*Xt-.000002*h.pk-h.dC*Kj;S d=w.zh(h)T b7=0;if(z5.zi L f6+qa*d+.72*z7<=j7)B f6+=b7=z5.wf(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vn[xi],Vn[xj],Vn[xk])C f6+qa*d<=j7 Uf p=Jr,h,d,Xa z){Z f6<=qa*z+j7;}Jx p==w.qw||f6<=qa*p+j7 Wb f7=j6+xy(s,h,1,qf)+b7;Y j4=f7-qa*p;if(j4<=j7)B array<ll,3>xr{Wh+h.dC,s.Gi+h.ph,s.Ei+h.pk}U ix=q6;X6 ix<=q4&&m6[ix]!=xr)ix++X ix<=q4)B if(j4>0 L vv.m8(s,h,j4)||!ql(s,h))B A b8=jl.x6(s,h,g)X q6&&js){--js;if(zw(s,w,h,p*qa,Wy(b8);Ye}}jl.wh(b8);us(s,w,h,p);Ye}{A n5=Xa x,S y,Zj e L x==N||y==N)Z 0.;Y q=Ww Uz q-(e&Yq*Xt+J9*((e Xh*.001);}T c2=V{n5(xi,yj,e1),n5(xj,yk,e2),n5(xk,yi,e3)});j4+=I wj,wc*c2)X j4<=(p3?Xy:qk)Uf x=qK[qG],y=qK[qO-1]X Vh(np-f3[x][y])<vg)j4-=we*z7;if(j4<=(p3?Xy:qk)||!ql(s,h))B if(j4>qk L p3)vi=uu,Xy=qk,kj=yo;qk=j4;uu=h;yo=f7;g1=x;g3=y;}X1 h.a!=uu.a||h.b!=uu.b||h.c!=uu.c){vi=h;Xy=j4;kj=f7;}j7=V j7,(p3?Xy:qk)-wj);}Qc uu.b){b6::wg fn=jl.x6(s,uu,g)X zw(s,w,uu,yo,Wy(fn);Ye}f3[g1][g3]=np;if(vi.b&&!ku){ku=Hm;b6::wg fn=jl.x6(s,vi,g)X zw(s,w,vi,kj,Wy(fn);Ye}}}}qv n6;n6.a=W;n6.c=X4;n6.b=n0[1];n6.dC=-V6;n6.ph=-m.ph;n6.pk=-Qz;us(s,w,n6,-v);f5={g0,Vh(vv.at),ny};M}Zx td{S w4=0,n Q,zo Q;Zy jq(Yc){++w4 Xj
Uh=Xm,v=Xq(k+1)X n[u]&&zo[u]==v)n[u]++;Yr n[u]=1,zo[u]=v;}}Y zi Ys Jb n[a]&&zo[a]==b?Jl Y(n[a])/V w4,1)):0.;}}xn;Zx wm{using b9=Zm;Q9 qQ=3841,qL=8192,K=12288,qI=4096;Zx Arc{Xr v,kh;Hq db{S hp,qr;Y wk;Hq hq{b9 xr;S te;ll yq;b9 rg;Hq Map{hq v3[qQ+1]U qm=Jk jd[qL]={};Xd W3[4][qI],qr[4][qQ+1];Zy xv(){qm=0;Uv(jd,0,Y2(jd));Uv(W3,0,Y2 W3)Qs qj(b9 x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);X6 jd[g]&&v3[jd[g]].xr!=x)g=(g+1)&(qL-1)Uz g Qs jf(b9 x,b9 rg=0 J&i=jd[qj(x)]X!i){i=++qm;v3[i]={x,-1,0,rg}H b=0;b<4;b++Kh&w=W3[b][(rg>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}Z i;}}tf[2];db g4[2][K];Arc tj Q[K];Xd p[qQ]Q;b9 xr Xi,w9[qQ],g0 Q,tk[qQ]U n=Jk size=3840;Y q9=0.283,qr=q9;wm(){RNG r(93979)H z=0;z<512;z++){xr[z]=(Ki&~511ull)|z;if(z<505)g0[z]=Ki&~(b9(qI-1)<<((z&3)*12));}}Zy ng(Yc,Y q0 L q0<qr||n>=size||n>=qQ-1)Z;X3(F.Vl,N,p K5);qr+=(.985-q9)/size Wt uw(Z4,Y j2,S yr=0,Y qf=1.){X3(F.Vl,N,p[n])U r=n+1-yr;Y3(w9,r,0);Y3(tk,r,0);Map*x=tf,*y=tf+1;db*u=g4[0],*v=g4[1];x->xv();x->v3[x->jf(0)].te=0;u[0]={N,-1,0}T kl=Jm;Y qk=Q3;S end=-1,hr=-1;Y zm=0;A w=[&]Ys{Zj h=qd[a][b]Uz(h&Yq*kl-(h Vi;}U by[qQ]Xj L!(k&3)&&Yu>j2)Y1 y->xv()H j=0;j<r;j Jz v=p[j+yr][k];w9[j]^=xr[v];tk[j]^=g0[v];by[j]=y->jf(w9[j],tk[j])Qs q=Jk bw=Xm,y7=k?F[k-Kn;zm+=w(y7,bw)W1[k]*x8[bw]*qu*qf;R h=1;h<=x->qm;h++){hq&xg=x->v3[h]X xg.te<0)B R b=0;b<4;b++)R t=y->W3[b][(xg.rg>>(12*b))&(qI-1)];t;t=y->qr[b][t]){b9 q2=xg.xr^y->v3[t].xr;S z=q2&511 X(z&3)!=b||z>=N||q2!=xr[z]||lo[z]>k||hi[z]<k Wb f7=-1e30;S arg Yv i=xg.te;i>=0;i=u[i].qr Wr f=u[i].wk+w(u[i].hp,z)X f>f7)f7=f,arg=i;}f7-=xg.yq*x8[z]*qu*qf;hq&to=y->v3[t];to.yq=xg.yq+qR[z]X q>=K)B tj[k][q]={(Xr)z,(Xr)arg};v[q]={z,to.te,f7};to.te=q;if(t==by[r-1]J zo=k+1<N?F[Ve:N;Y f=f7-zm+w(z,zo)-w(bw,zo)X f>qk)qk=f,end=k,hr=q;}++q;Qc!q)Y1 Ug(Qd;Ug(x,y)C end<0)Z;A p4=F;Yd=end;k>=0;k--Kh a=tj[k][hr];hr=a.kh;p4[k]=a.v C zx(p4)&&d7(p4)>s.qD()+Q3 L jv(p4)<=qP)s.xv(p4),U1 X1 qf<2.5&&Yu<j2)uw(s,j2,yr,qf==1.?1.5:2.5);}}};O wm fo;Zx Flow{Zm wn Q[8]={};Xd kh Q={},va Q={}U wo=Ws us=1.,ht=1.,ux=1.,uy=-1.;Zy p5(Yc,Y qs J hu=0,jf=0,g5=0 Xj Uh=Xm,v=k==Ue?N:F[Ve;Zm&jd=wn[u][v/64],h=Ji(v&63);hu+=v!=kh[u];jf+=!(jd&h);jd|=h;g5+=I 12,abs(va[u]-k));va[u]=k;kh[u]=v C++wo==1)Z;Y z=hu+.03*N;us+=.2*Q7(hu)/N-us);ht+=.2*(jf/z-ht)T tl=Xw g5/(9.*z)-(1.23-.46*qs),-.55,.55);ux=exp(0.5625*tl)T n7=ht;if(uy<0&&qs<jr&&qs>=.18&&n7<0.07){uy=qs;jr=qs;}}}vw;Zx tn{S ys=1,n9=12,g6=5;S g7=2048,uk=5;Y w5=.35,q9=.28;Zx tq{ll zd;Y xr;S mg,j4,g8,q2;Hq hv{tq a[16]U n,cb;Zy cz(tq q J j=n++;X6 j&&a[j-1].xr<q.xr)a[j]=a[j-1],--j;a[j]=q;}Hq f8{Ho;S hw=0,q2=Ws zl=0,xr=0;};Xe cd(Y amp,D ui,S u,Ks amp*wb[((ui^D(u*509+v))*0x9e3779b9u)Wq];}Z5 ce(Yc,P qb&w,S h,X9,Y xa,Y f9,D ui,f8&p4){hv x4[41],zr[41]U wp[2]={};X2 kl=Jm J2 dd=ju+s.G>=1.;Yw f=F[h-1],t=F[h];D z6=qd[f][t]H za=0;za<2;za Jz n=za?N-h:h;A cg=za?zr:x4;R vj=0;vj<=I n-1,n9);vj Jz i=za?h+vj:h-vj;S u=za?Vd:We X V8(u,h-1+za)>8||(!vj&&ys==2))B A&q=cg[wp[za]];q.n=0;q.cb=u X!vj)q.cz({0,0,h,0,0,0});Yr R jh=1;jh<=I n-vj,g6);jh Jz c=za?i+jh:i-jh;Ho;W=za?h:c;Vv=i;X4=(za?c:h)-1 X!ql(Xx)Y1 S q2=Jr,m,J4,[]Vm{M}Jx q2==w.qw Uf p=c?Kg-Kn,d=c<N?Kg]:N;D k9=qd[p][d]+qd[We][Vd];D x0=za?qd[p][t]+qd[We][d]:qd[p][Vd]+qd[f][d]U g=S(x0&Yq-S(k9&Yq,r=S(x0 Xh-S(k9 Xh;ll df=(Yi[Ui]W1 Qf*(Yn[i]W5[W])-(Yn[Ui]W5 Qf*(Yi[i]W1[W]);q.cz({df,g*kl-r*.000002-df*Kj-q2*qa,c,g,r,q2})C q.n)++wp[za];}}Qj<wp[0];a++)R b=0;b
<wp[1];b++Kh&x=x4[a]Kb&y=zr[b]U u=x.cb,v=y.cb X(u==f&&v==t)||(ys==3&&u!=f&&v!=t))B D e=Kf U g=S(e&Yq-S(z6&Yq,r=S(e Xh-S(z6 Xh T ts=g*kl-r*.000002+xa;Y tt=cd(f9,ui,Qd T vk=Qu;Z7<x.n;U0{A&l=x.a[i]X dd&&l.xr+y.a[0].xr<vk)Y1 Qh<y.n;j++Kh&z=y.a[j]X dd&&l.xr+z.xr<vk)Y1 Ho;W=l.mg;X4=z.mg-1;Vv=U6+1;m.j=X5;m.ph=g+l.j4+z.j4;Qz=r+l.g8+z.g8;V6=l.zd+z.zd;S q2=l.q2+z.q2;Y d=U9,qf)-qa*q2;if(d+xa<=0 Wb qx=d+xa+tt;if(qx>p4.xr)p4={m,h,q2,d,qx},vk=Qu;}}}Z p4.hw!=0;}Xg dh(Hz f8&p4 Kh&m=p4.m;S h=p4.hw;A b=F.Zz X Vv<h)rotate(b+W,b+Vv,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ui);K9;Uq);w.jq(s,m,p4.q2);}Z5 g9(Um J h=1+Xf(Ue)X xe&&Xf(8)<uk)h=I Ue,Yj[Qt]+1);f8 a;D ui=Ki X!ce(s,w,h,Us,vd[ui&4095]/z4,w5/z4,ui,a))M dh(s,w,a)X!Hs)U1 Ye}};Xg jm(Yc){Qj<N;++a){y8[a]=-1e9;R c:q7[a])y8[a]=V y8[a],sv(a,c)Vk(a,c)-k6*vt[c]);}}Xg ch(Z4,qb&w,D qe){xd=!xd;Ug(qR,x8);Ug(km,xq);Ug(kx,ko);reverse(ub.Zz,ub.W7);Y9 J l=lo[i];lo[i]=Ue-hi[i];hi[i]=Ue-l;yz[i]={S(qR Qf,Qr};Ug(pn[i],vt Qf;xc[i]Yv j=0;j<i;j++){Ug(SR[i*N+j],SR[j*N+i]);Ug(jk[Vq,jk[j]Qf;Ug(br[Vq,br[j]Qf;Ug(qo[Vq,qo[j]Qf;Ug(f3[Vq,f3[j]Qf;}}Qe;t<Xs;t Jz a Q;Y3(a,N,-1)Ka{S v=Va[t]X v>=0)a[v]=u;}W4 Va[t]=a[u];}qg.vz()Kb ea=[&](qc&x){reverse(x.p.Zz,x.p.W7);x.Wd;};Ug(zb,zg)X xn.w4){td mj{};mj.w4=xn.w4;Y3(mj.zo,N,-1 Vt a Jz b=xn.zo[a]X b>=0)mj.zo[b]=a,mj.n[b]=xn.n[a];}xn=mj C vw.wo J k9 Q;Y3(k9,N,N Vt a++){k9[vw.kh[a]]=a;vw.va[a]=Ue-vw.va[a];}X3(k9,N,vw.kh Vt a++){vw.wn[a][N/64]&=~(Ji(N%64))H b=0;b<a;b++Kh&x=vw.wn[a][b/64]Kb&y=vw.wn[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Ji(b%64),y^=Ji(a%64);}}}ea(s);ea(je);w.xv(s)Xj)Jn[Ve=Jn[k]+w.qO[k];Z7<fo.n;U0 reverse(fo.p[i],fo.p[i]+N)U dj Q,dk Q;W4{S a=Qb,b=Wi H v:km[u])a=V a,X5+1)H U7)b=I b,X5-1);dj[u]=a;dk[u]=b;}X2 wf=.47,dis=.65,zd=.72;W4 Wu)if(qo[X8>-100. J i=U6,j=X5;A wq=Xa a,Jj,S d J q1=k-(d<k)T yd=Y((Yi[k]W1[d])*x8[a]-(Yn[k]W5[d])*qR[a])*qu;S kf=V 0,V dj[a]-q1,q1-dk[a]))Uz zd*Xw yd,-.4*z7,2.*z7)+dis*z7*Jl.24*kf);}T r9=I wq(u,j,i),wq(v,i+1,j));qo[X8=sv(Qd*Wg-J9*rv(Qd-.075*br[X8-wf*(r9+z7*.55*abs(i-j)/N);}jy(La);s.Wd;je.Wd;jm(s);k8(s);}Q9 v4=32,wr=5;Yy Y w6=.29,tu=1.3;Wk hx(Um Uh=Xf(N)X xe&&Xf(3)Jy)u=Qt U Hi(Xf(3)Jy&&nr[u]){v=u;u=Wa,5))]Qs b=U6+1,c=X5 X b+2>c)Wl l=I b,1+Xf(wr)),q=I N-c,1+Xf(wr)Jx Xf(2))l=zg[u]X Xf(2))q=zb[v]U a=b-l,d=c+q;if(a<0||d>N)Wl fl=V{b+1,Qb-4,Wc-5}),fm=I{c-1,Wi+6,U5+5}Jx fm<fl)M ll qG=Wn,qC=Yi[d]W1[c],qK=Wo,qJ=Yn[d]W5[c]U Vf[d-1],i=a?Hr-Kn,j=d==N?N:F[d],f=F[b],t=Kg-1];D jf=qd[i][f]+qd[t][j]+Kf;D sub=Vn[i]+Vn[u]+Vn[t]+Vn[y]T um=tu/z4;Y qk=0;tn::f8 p4;R h=fl;h<=fm;h Jz k=F[h-1],z=F[h];D qS=jf+qd[k][x]+qd[y][z],B0=sub+Vn[k];Ho;Jq=b;m.j=c;X4=d-1;m.ph=S(qS&Yq-S(B0&Yq;Qz=S(qS Xh-S(B0 Xh;V6=(Yi[h]W1[b])*qK-(Yn[h]W5[b])*qG+(Yn[c]W5[h])*qC-(Yi[c]W1[h])*qJ;Y kj=vd[Ki&4095]*um;Y rh=m.ph*Jm-Qz*2.e-6-V6*Kj+kj;if(rh+qa*J4<=qk)B qv p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;A no=[]Vm{M}U x4=Jr,p,w.zh(p),no)X x4==w.qw Uf zr=Jr,p2,w.zh(p2),no)X zr==w.qw Wb q2=U9,qf)+kj-qa*(x4+zr)X q2<=qk||!ql(s,p)||!ql(s,p2))B qk=q2;p4={m,h,x4+zr,q2,q2}C!p4.hw)M tn::dh(s,w,p4)X!Hs)U1 Ye}Zx Drift{Xr hy[32]Q;S at=Ws tv=-1;Y p5(Yc,S n,Y ba,S jw,Y vl,Y jj J v5=0,x5=at++%n;Y9 Uh=Vd,v=Xq(i+1);v5+=hy[x5][u]!=v;hy[x5][u]=v C at<=n)Z 1.;Y v6=(v5+.05*N)/(jw+.05*N)T bw=(N*(1.-exp(-vl*8192*n*.46/N))+.05*N)/(ba+.05*N)T rel=Xw v6/bw,.35,2.5)X tv<0)tv=rel;tv+=.17*(rel-tv)Uz pow(tv,jj);}}tw;Zx Purse{Y c Q,p Q,eb Q,bb Q;Zy x0(){X3(
pn,N,eb);X3(vt,N,bb);X3(pn,N,c);X3(vt,N,p)Wt tx(){X3(eb,N,pn);X3(bb,N,vt)Wt cl(Yc Wr xs=.05;Y un=.92;Y kn=.1;R i=1;i<N;i++Uh=We,v=Vd;D q=Kf T cm=(q&Yq*Xt-(q Vi;Y c5=cm-c[u]-p[v]T d=xs*Xw c5,-z7,z7)T r=.5;c[u]+=r*d+kn*xs*(eb[u]-c[u]);p[v]+=(1.-r)*d+kn*xs*(bb[v]-p[v])J1 y=0;Y9){pn[i]=eb[i]+un*(c[i]-eb Qf+y*.5;vt[i]=bb[i]+un*(p[i]-bb Qf+y*.5;}}}vm;Zx h0{Y vn=-0.9926;Z5 cn(Ya,Y rh,Y xa,Y q0,Xz yt,Z5 h2,P qb&w,Y qa L rh+xa<yt-1.78*z7)M A x7=K0=qd[x][y]K1)/z7;};Yf=Ui;Y d0=x7(a-1,b),d1=x7(b-1,c),d2=x7(c-1,a)T h=V{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})T q=(rh+xa)/z7;Y xr=(0.37025)*(1.)+(0.1487)*(q0)+(1.2146)*(1./(z4*z7))+(0.09235)*(Jl xa/z7))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xw V6*Kj/z7,-1.,1.))+(-0.46725)*Q7(q0>=jr))Kb w2=K0=Vn[x]K1)/z7;}T p0=w2(a-1,a),p1=w2(b-1,b),p2=w2(c-1,c);xr+=(1.4348)*(V{p0,p1,p2}));xr-=(0.273175)+.9926;Z5 ty=xr>=vn;vn=Xw vn+.0022*(ty-(.72*(.45+q0))*h2),-6.,2.)Uz ty;}}bc;Zx ri{Q9 jg=8;S at Q,yu=0,n=0,vh Q;qc w1;qb bd;Zy jt(S u L u>=0&&at[u]!=yu)at[u]=yu,vh K5=u Wt cp(V7&r){++yu;n=0;jt(xe&&!(jg&J0?Qt:Xf(N))U uv=I N,jg&1?8:jg&2?55:20)X jg&4 J l=Xw Yj[vh[0]]-Xf(uv),0,N-uv)H j=l;j<l+uv;j++)jt(F[j])Uz;}Qe;n<uv&&t<n;t++Uh=vh[t],a=U6,v=Xq(a+1)X jg&8){jt(v);jt(Xq(a-1));}Qh<3;j++L K6 J y=pl[24*u+Xf(I 6,K6))]X0;jt(Xq(Yj[y]-1))C v>=0&&nr[v])jt(Wa,6))])C Xs J y=Va[Xf(Xs)]X y>=0)jt(Xq(Yj[y]-1));}}}Z5 kr(V7&r,Qy Uh=vh[Xf(n)],i=U6+1,j;if(i<N&&nr[Vd]&&Xf(2)J v=Vd;j=i;i=Yj[Wa,7))]]+1 U4{S Hi(Xs&&Xf(6)Jy)v=Va[Xf(Xs)U8 j=X5 C i==j||i==j+1)M Z5 za=Xf(2)U jh=Xf(2)?1:Xf(2)?1+Xf(5):za?zb[F[j]]:zg[We]X i<j){W=za?i:V 0,i-jh);Vv=za?j:i;X4=(za?I j+jh,N):j)-1 U4{W=j;Vv=za?I i-1,j+jh):V j+1,i-jh);X4=i-1 C Vv==W||Vv>X4)M zy(Xx;Ye}S f1(Um,Y q3){cp(s,r)U tz=jg&16?256:jg&64?4096:1024;S wt=0,p6=0;w1=s;bd=w;A jk=[&](){Z s.qD()-qa*Hs-(qf-1.)*Wh*qu;}T Q4=jk()T k9=zu;Z8<tz;++k L!(k&255)&&Yu>q3)Y1 Y t=(jg&128?.95:jg&256?2.85:1.78)/z4;t*=V.12,1.-Y(k)/tz);Ho X!kr(s,r,m)Uf zh=J4 T xh=U9,qf)T j6=xh+vd[Ki&4095]*t X!(jg&512))j6+=z5.jf(Xx X j6+zh*qa<=-(jg&1024?.6:.28)*z7||!ql(Xx Uf d=Jr,m,zh,[]Vm{M}Jx d==w.qw)B if(j6>d*qa L vv.m8(s,m,j6-qa*d))B us(s,w,m,d)U4{zu=t*vf;q4=ve X!zw(s,w,m,j6,Us,q4))B}++wt;Hy X!Hs)qp(s)T q=jk(Jx q>Q4){w1=s;bd=w;p6=wt;Q4=q;Qc!(jg&2048)||!wt){s=w1;w=bd U4 p6=wt;zu=k9;if(p6){Hy;}Z!!p6;}}j8;Xe t1=.5;Xg cq(Z4,RNG&zk,Y q3,Y w5=Uo,Y mu0=Hl L w5>.5&&N>=50)jp(Uo/V Uo,ju+s.G));vm.x0();z5.xv()T vo=.12;X2 ec=0.11,t2=1,t3=0.982,CH=0.059,h3=.058;Yw ys=1,kk=4,uk=6;X2 cr=1.82,w7=.35,h4=0.747;gm=2;gn=.6;Y qq=1./pg;ja=29000/(qq*100+J9);Ua){xc[i]Yv Z0++j)jk[Vq=S(ja*(qq*sv(K7-J9*rv(K7));}ja*=qu;X2 ed=0.874,m0=1.4,rho=.27,ct=.05;Y tv=-1;S uz Q;Y9)uz[Vd]=Xq(i+1)U t4=8;Yw ee=256;bx=1.18;v1=1;gs=7;bz=5;if(N>=50)for(Y&d:wb Wr u=(Vp(1048576)+.5)/1048576.;d=-log(-log(u));}wc=.82;m4=.34;m5=.7;z7=Uu;ve=12;vf=1.63;b4=30;m7=5;jr=.039;X2 cu=0.76,ef=1,bg=1.5;Yw ml=8;we=.30;vg=3;X2 eg=2.52;nn=m7;if(nn&&N>=50)zp()T qs=0;X2 h5=eg*1.875,dm=.018;Yw eh=7;ur=4;pz=6;my=4;mz=hc;Z7<4096;U0 vd[i]=-log((i+.5)/4096.);gb=13;ps=4;mv=2;hc=6;mw=6;gc=1.5;y7=.06;gg=.05 J2 t5=N>=20,qy=w5>0.5;if(qy){Xs=qg.qj=0;Y3(zb,N,1);Y3(zg,N,1)J1 z3=0.001+38.0*I 0.01,Wg)T T0=t5?z3*(qy?0.38:0.135):w5*yb(s,zk,1)T h6=t5?z3*0.055:T0*1e-4;Y z4=Uo/T0,h7=Hl;long zo=Ws q9=Yu X w5>.5)q9-=t1/(1-t1)*(q3-q9)T cv=Uo/V 1e-9,q3-q9);U1 long zn=0,q5=0;qb xu;qc ei;Y t6=Yk;S ej=0 Zg P A&jd:xq)ej+=
S(jd Y8);P D qe=N<50?0u:(4*ej<N?6:13);Yw fq=15-ys;if(qe)mt(qe),ut(s);F.reserve(N+16);Z5 j9=W8&&Wh<=qP;if(j9){Y3(xu.zj,N,4);xu.xv(s);xu.z8=Hm;W4 if(Qb||Wi!=Ue)xu.z8=Zo}Y p7=Uo;S zq=0;X2 ek=(W8)?j3(s):Hl;Y qa=Hl,qf=Uo;A ka=[&](){j9=Zo if(!Wm)Z;A p=pe(F)X zx(p)&&jv(p)<=qP)s.xv(p);Yr s=je;Wm=0;U1}U p8=0,h8=0,em=Ws v7=.625;Y wu=.385;constexpr Y h9=.92,t7=1.1,t8=.28;constexpr S bh=15;RNG yv(zk.s^0xd6b88aa9476ULL);O tn bi;RNG t9(zk.s^0xabb195c18ULL)Zg;;q5++L(q5&255)Jy Wr t=Yu;np=1+vg+S(q5>>10)X t>q3)Y1 Y q0=(t-q9)*cv;qs=q0;ve=q0<.44?12:12;t4=q0<.42?10:11;mv=3+(q0<.45?-1:1)*1;if(j9&&q0>=wu&&q0<.956&&!(q5&16383)){wu+=.25;vo=q0;vm.tx();ch(s,xu,qe);zv.x5();vm.x0();t6=-1e20;A fa=[](A jd J kh Q;Y3(kh,N,-1);Y9)if(jd[i]>=0)kh[jd[i]]=i;X3(kh,N,jd);};fa(uz);Z8<I bh,tw.at)Vy fa(tw.hy[k])C j9&&q0>=vo){vo=q0+.052;if(q0>=.12&&q0<.959)z5.jq(s,q0);Yr z5.zi=0.;ut(s)C j9&&j8.jg&&q0>(j8.jg&4096?.58:.12)&&q0<.958&&!(q5&(j8.jg&8192?4095:j8.jg&16384?32767:16383))){zn+=j8.f1(s,xu,yv,z4,Us,q3)C j9&&q0>=w6&&!(q5&(v4-1)))Qh<V 1,256/v4);j++)zn+=hx(s,xu,zk,z4,Us)X j9&&bi.ys&&q0>=bi.q9&&q0<.982&&!(q5&(bi.g7-1))&&bi.g9(s,xu,t9,z4,Us))++zn;if(W8&&q0>=.08+xn.w4*.15)xn.jq(s)X W8&&!(q5&16383))vw.p5(s,q0)X W8 L!fo.n&&q0>=fo.qr){vm.tx();jp(Wg);jy(La);vm.x0();}fo.ng(s,q0)C W8&&q0>=v7&&q0<.975&&!Js){v7+=.085;qc b=je;Y f=kg;fo.uw(b,q3,V 0,fo.n-960)Jx kg>f+Q3&&kg-s.qD()+qa*Wm>(qf-1)*(je.zd-Wh)*qu){s=je;s.Wd X j9){Wm=0;xu.xv(s);}Qc N>=20&&(q5&16383)Jy L!q5||(q5&Xo==0)jm(s);k8(s)C qe L q0>=.03 L!(q5&4095))vm.cl(s)C K8)ke(s,zk)X qy&&(q5&4095)Jy Wr f=s.qD()-qa*Wm;if(f>t6){ei=s;t6=f C(q5&(zv.xx?32767:Xo)Jy L zv.xx&&Xs==16 L!(p8%8))qg.qj=12+em++%4;X1!(p8%2))qg.qj=6+h8++%6;Yr qg.qj=p8/2%6;}p8++;qg.ng(ei,t6);zv.x5();t6=Yk;Qc(q5&511)Jy Uh=U3 q5>>8)%N);mp(s,u);mp(s,(u+1)%N);uq(s,u);uq(s,(u+1)%N);ms(u,qe);ms((u+1)%N,qe)C qy)qf=Uo+w7*ek*V Hl,Uo-q0/h4);X1 mu0>Hl)qf=Uo+mu0*V Hl,Uo-1.2*q0)C j9 Wr u=q0/t3;if(u>=Uo)ka();Yr{if(q5&&!Wm)++zq;if(q5&&K8){p7=Xw p7*exp(.10*(CH*.18-zq/32.0)),.04,4.0);zq=0 X!xu.z8&&(q5 X0)Jy)xu.nk(s);}qa=z3*.075*.25*p7*pow(2.0/.075,u*u);Qc t5&&q5&&K8 Wr sa=(zn-zo)/8192.0;Y en=qe&&qy?h3:0.01;Y vl=cr*(qe?1.2:Uo)*(qy?0.019:0.003)*pow(en,q0*(1+ec*(1-q0))*t2)U p9=0;Y9 J&h=uz[Vd],v=Xq(i+1);p9+=h!=v;h=v J1 ba=N*(1-exp(-m0*vl*8192/N))T v6=p9/(ba+.02)X W8){v6*=vw.ux;if(q0>=t8)v6*=t7*tw.p5(s,bh,ba,p9,vl,h9)C tv<0)tv=v6;tv+=(v6-tv)*rho;Y xs=Xw-ct*log(.025+ed*tv+(1-ed)*sa/(vl+1e-6)),-.06,.06);h7=Xw h7+xs,-1.8,Uo);zo=zn;}z4=Uo/(T0*pow(h6/T0,q0)*exp(h7));}zu=vf/z4;Ho;Y zm=-1;if(qe&&q5%ee==0 L!m3(Qi,z4,qf,j9?qa:0,zm))B}X1 qe&&(zk.s>>60)<(D)ys L!((zk.s&7)?gp(Qi,kk,uk):r6(Qi,kk,uk)))B}X1 qe&&U3 zk.s>>60))<ys+fq L Vm(zk.s>>48&15)<t4 L!fan(Qi,z4,Us*I 10,Wm),zm))B}X1!gl(Qi))B}X1!kr(Qi,qe)Wb d=U9,qf)X j9){d+=z5.jf(Xx U k9=xu.zh(m)T xa=Jh;A fb=[&]Q7 yt L Vx||qs<dm)Z;Y u0=xa*(eg+qs*qs*h5)X qs>=jr+.01&&d+u0<=yt&&U3 zk.s>>34)&15)<ml L d+u0+bg*z7<=yt&&d+xa+1.78*z7<=yt)Z;A x7=[&]Yx L a<0||b>=N)Z 0.;S Vf[b];Zj e=qd[x][y]Uz Ww-(e&Yq*Xt+(e Vi;}T c2=V{x7(W-1,Vv),x7(X4,W),x7(Vv-1,Ui)});u0=ef*u0+cu*c2 C bc.cn(s,m,d,xa,qs,z4,qf,yt,d+u0>yt,xu,qa)&&ql(Xx){q4=qs>=jr?ve:0;if(zw(s,xu,m,d+xa,Us,q4)){Hy;++zn X!Wm)U1}}}X d+xa+qa*k9<=0){fb(0);B}A xz=Xa x){Z d+xa<=qa*x;}U q2=xu.xh(s,m,k9,xz)X q2==qb::qw||xz(q2)L!Vx&&qs>=dm J z0=F[W],z1=F[Vv]U pay=xu.z8?0:xu.qo[W]*xu.qt(z0,W+Ui-Vv)+xu.qo[Vv]*xu.qt(z1,W);fb(qa*(pay-k9));}B}if
(vv.m8(s,m,d+xa-qa*q2))B if(!(Vx==2?ul(Xx:Vx?xw(Xx:ql(Xx)L!Vx&&S(zk.s>>50&15)<eh&&hd(s,m,xu,xa,Us,zk)){zn++X!Wm)U1}B}if(!Vx){Z5 eo=Zo if(qs>=jr&&qs<=.953&&d<qa*q2){q4=ve;eo=zw(s,xu,m,qa*q2,Us,q4)C!eo)us(s,xu,m,q2)U4{xf(Xx;xu.jq(s,m,q2);}Hy U4{if(d<0&&d+(Jh)<=0)B if(!jz(Xx)B xf(Xx;}zn++X!Wm&&(d>0||j9||qf!=Uo)&&Wh<=qP)U1}vm.tx();ka();U1 xe=0;}O Vh u1 Q8;Xl kb=0;Q6 dn Yx L a<0||b<0||a>=N||b>=N||!kb)Z Hl;Z I Uo,Y(u1[a][b])/kb);}LX Xg fc(Z4,Y q3){Yp>v8(N),u2(N);Z5 kc=Hm;X6 kc&&Yu<q3){kc=Zo Qj<N&&Yu<q3;a++)R jh=1;jh<=4;jh++)R sb=0;sb<2;sb++)R d=1;d<N;d++){Ho;Vx=0;if(sb==0){Jq=a+jh;X4=Vv+d-1 U4{Vv=a;X4=a+jh-1;W=a-d C W<0||X4>=N||Vv>X4)Y1 zy(Xx X U9)>Q3&&jz(Xx){xf(Xx;kc=Hm;Qc Yu>=q3)Y1 Ua J fs=N,lp=-1;R v:xq[Vd])fs=I fs,X5)H u:km[Vd])lp=V lp,U6);v8[i]=fs;u2[i]=lp;}Qj+2<N&&Yu<q3;++a J x=Hr],se=I{Ue,hi[x],v8[a]-1})H c=a+2;c<=se;++c J y=Kg]X lo[y]>a||u2[c]>=a)B Ho{};Vx=1;Jq=-1;X4=c;vy(Xx X U9)>Q3&&jx(Xx){xf(Xx;kc=Hm;Y1}}}}U1}Xg fp(qc&xl,Wf&vx){qc xm;xm.xv(vx);Z5 fd=xl.zd>qP?xm.zd<xl.zd:xm.zd<=qP&&xm.qD()>xl.qD()+Q3;if(fd&&zx(vx)){xl=std::move(xm);qp(xl);}}HX AI VF sg(Uw s){VF a[4];Z7<4;U0 a[i]=Yh(s[2*i],s[Jd{0,8,1,9,4,12,5,13})+Yh(s[2*i],s[Jd{2,10,3,11,6,14,7,15});Z7<2;U0 a[i]=Yh(a[2*i],a[Jd{0,1,8,9,4,5,12,13})+Yh(a[2*i],a[Jd{2,3,10,11,6,7,14,15})Uz Yh(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yh(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zy bj(E*o,Xb*t,Yw*ix,S n){Z7<n;i+=8)*Yl(o+i)=(VF)q8(t,*(Ja*)(ix+i));}AI VF si(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yt(t+200.5f,VI)-200;VF r=(t-Yt(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sj(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Yt((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI E hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI E hm(VF s){E x=s[0]H i=1;i<8;U0 x=V x,s[i])Uz x;}Zx xp{E ep=50;Q9 qH=511;W9 qT Xi Xi,qF Xi Xi,vp Xi,es Xi,el Xi,ft Xi,qQ[512*Kd;E*al,*be,*g,*z6,*tm;Ux dq;S KS=0,K=0;Ym)S ra Xi,ca Xi T fe Q,er Q,xt=10,ki=1,zt Q,rj Q,qM[Hp,qJ[Hp,mu=1,cw=0,t0=Jk et=0,qj Q,k0=-1;Yp>in[Hp,vs[Hp;Zx sm{S a,b;Ux f,h;};Zl<sm>pr;Ux eu,ew;S ff[Hp;Zy fg(Yw*p){qM[0]=0 Xj)qM[Ve=qM[k]+qR[Ut];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Ve+x8[Ut]Wt bk(Y b){xt=b;Uv(qT,0,Y2 qT);Xb c=xt*.01,d=-J9*xt/ki;Y9){W9 x Xi H j=0;j<512;j++)x[j]=-80;R Zp x[j]=c*H3)-b;R Z0 j+=8)*Yl(qT[i]+j)=si(*Yl(x+j))H j=N;j<512;j++)qT[Vq=0;qT[i][i]=0;}Z7<512;U0 Qh<512;j++)qF[j][i]=qT[Vq;nh=0 Wt bl(Y qn Wr u=100*qn;R Zp fe[j]*=ki/u;ki=u Wt q9(Y qn){ki=100*qn;Z8<=N Vy in[k]Uj,vs[k]Uj Ur in[Qg].Z3 j),vs[Jp+1].Z3 j);Yp>fr;K=0 Xj){Vz)fr.Z3 Zt)H Uk L fr.Xp)Zt=K++;Yr Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(KS)*(N+1);dq.Xv 5*z+16,0);E*p=dq.Vl;p+=(-Qw)p/4)&7;al=p;be=al+z;g=be+z;z6=g+z;tm=z6+z;ff[0]Yv Zp ff[j+1]=ff[j]+(Jp-Qg+8)/8*8;eu.Xv ff[N]+8,0);ew=eu;pr.clear(Vt a++)R b:xq[a])if(hi[a]>=lo[b])pr.Z3{a,b,Ux((hi[a]-lo[a]+8)/8*8,1),Ux((hi[b]-lo[b]+8)/8*8,1)});Y3(fe,N,0.);Y3(zt,N,1.);k0=-1;}E at(Jj,S j)Jb al[k*KS+Uc*be[k*KS+Uc Wt ex(){X2 u=mu*qu/ki;Xe pt[508],pq[508];pt[0]=pq[0]=0 Xj)pt[Ve=pt[k]+qM[k],pq[Ve=pq[k]+qJ[Ve;fill(ew.Zz,ew.W7,0.f)Kb jf=Xa j,P Ux&v){E*x=&ew[ff[j]]V4 Zr<v Y8;i J3 a;Zw&a,&v[i],J0;a=sj(a);VF b;Zw&b,x+i,J0;b+=a;Zw x+i,&b,J0;}}Zg A&e:pr)jf(e.a,e.f),jf(e.b,e.h)Ur{S l=Qg,h=Jp+1;rj[j]=u*(Jc*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);er[j]=fe[j];Xb
*x=&ew[ff[j]];E*y=tm+Zt;Yd=l;k<h Vy y[k*KS]=x[k-l];}W9 a0 Xi,a1 Xi,a2 Xi;Y3(a0,512,-1e30f);Y3(a1,512,0.f);Y3(a2,512,0.f);cw=0 Xj){Vz)a0[Uc=-1e30f,a1[Uc=a2[Zt]Yv Uk)if(Ko>1e-3)a0[Uc=xt*(rj[j]+fe[j]),a1[Uc=xt*u*Jc,a2[Uc=xt*u*qR[j]X k<=k0)B Xb t=qM[k],q=qJ[Ve;VF x=VF{}-1e30f,*b=Yl(z6+Uy*m=Yl(tm+k*KS)Je w=(Yl a0)[i]-(Yl a1)[i]*t-(Yl a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}E c=hm(x);cw+=c Je y=b[i]-c;b[i]=si(y<-ep?VF{}-ep:y);}}}Zy jd(S r){bj(qQ+r*KS,qF[ra[r]],ca,K)Wt rn(S c){W9 t Xi;bj(t,qT[ca[c]],ra,K)H Vs++)qQ[r*KS+c]=t[r]J1 cx(X2*l,Y*gr){++et;Y z=cw;Yw n=K/8,s0=V k0,0)H Z0 j J3 x;Jt x[i]=j+i<N?E(xt*(l[j+i]-er[j+i])):0.f;*Yl(el+j)=si(x);}Uv(es,0,Y2 es);Y3(ra,512,qH);Y3(ca,512,qH)Ur if(Qg<=s0&&Jp>=s0)es[Uc=el[j],Kk=Kl=j;R Vs++)jd(r);Yd=s0;k<N Vy{VF*H0*G=Yl(g+Uy*b=Yl(z6+Uy*e=Yl es,s{}X k>s0||k0<0 L k>s0)V5:in[k])es[Uc=el[j];Xn)G[i]=b[i]*e[i]C k==s0){Xn)s+=Hv=k0<0?G[i]:(Yl vp)[i]U4{Vz)H4+Zt*KS,0,K*4)H Uk)Kk=j,jd(Zt);Uw qK=Yl(al+(k-1)*KS)H Vs J3 v[8]={};Xb*m=qQ+r*KS;Xn,m J3 p=qK[i];v[0]+=*Yl m*p;v[1]+=V2+W2[2]+=V2+2*W2[3]+=V2+3*W2[4]+=V2+4*W2[5]+=V2+5*W2[6]+=V2+6*W2[7]+=V2+7*KS)*p;}s+=qS[r/8]=sg(v)*G[r/8];}Vz)Hb)H Uk)Kl=j,rn(Zt);}E t=hs(s);z+=log(t);t=1/t;Xn)Hv*=t;}R c=0;c<K;c++)be[(Ue)*KS+c]=ra[c]!=qH;Yd=Ue;k>s0;k--){V5:in[k])Hb)H j:vs[k])Kl=j,rn(Zt);W9 buf Xi;VF*qS=Yl(be+(k-1)*KS),*x=Yl(be+Uy*G=Yl(g+Uy*y=Yl buf,s{};Xn)y[i]=x[i]*G[i],Hv=VF{}H Vs J3 b=y[r/8]X hs(b)Jy)B VF c[8]H q=0;q<8;q++)c[q]=VF{}+b[q];Xb*m=qQ+r*KS;Xn,m+=8)Hv+=*Yl m*c[0]+V2+Kp[1]+V2+2*Kp[2]+V2+3*Kp[3]+V2+4*Kp[4]+V2+5*Kp[5]+V2+6*Kp[6]+V2+7*Kp[7];}Xn)s+=Hv;E t=1/hs(s);Xn)Hv*=t;V5:in[k])H4+Zt*KS,0,K*4)H j:vs[k])Kk=j,jd(Zt);}Uv(ft,0,Y2 ft)Ur gr[j]=Ko>1e-3?-Ko:0,z-=xt*(Ko>1e-3?Ko*l[j]:0);Yd=s0;k<=N;k++L k>s0)Vz)gr[j]+=ft[Uc,ft[Uc=0;if(k==N)Y1 VF*H0*b=Yl(be+Uy*v=Yl ft,s{};Xn)s+=Hv*b[i];E t=1/hs(s);Xn)b[i]*=t;if(k>k0)Xn)v[i]+=Hv*b[i];}Z z/xt;}Q9 qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]U nh=Ws uw(S fh,Y sn Wr gr Q,d Q,l2 Q,g2 Q,f=cx(fe,gr),c5=0;A ey=[&](X2*a,X2*b Wr s Yv Zp s+=a[j]*b[j]Uz s;}H it=0;;it++){c5 Yv Zp c5+=fabs(gr[j]Jx c5<sn||it>=fh)Y1 Y aa[qL]U m=I nh,qL);X3(gr,N,d)H t=1;t<=m;t Jz h=(nh-t)%qL;aa[h]=ey(sH[h],d)*rH[h]Ur d[j]-=aa[h]*yH[h][j]J1 c=.5/xt;if(m J h=(nh-1)%qL;c=1/(rH[h]*ey(yH[h],yH[h]));}R Zp d[j]*=c;R t=m;t;t--J h=(nh-t)%qL;Y b=ey(yH[h],d)*rH[h]Ur d[j]+=(aa[h]-b)*sH[h][j]J1 gd=ey(gr,d),mx Yv Zp mx=V mx,fabs(d[j])Jx gd<=0 L!nh)Y1 nh=0;B}Y st=Jl 10/xt/mx),f2=Jk tr=0 Zg;tr<8;tr++,st*=.35){R Zp l2[j]=fe[j]-st*d[j];f2=cx(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))break C tr==8 L!nh)Y1 nh=0;B}S h=nh%qL;R Zp sH[h][j]=l2[j]-fe[j],yH[h][j]=g2[j]-gr[j]T sy=ey(sH[h],yH[h]Jx sy>Q3)rH[h]=1/sy,nh++;X3(l2,N,fe);X3(g2,N,gr);f=f2;}cx(fe,gr)Uz c5 Wt fi(E kn){Kc c[Kd,d[Kd Ur{E*x=&eu[ff[j]];Xb*a=al+Zt,*b=be+Zt;Yd=Qg;k<=Jp Vy x[k-Qg]=k>k0?a[k*KS]*b[k*KS]:0;}Ht&e:pr){Yw a=e.a,b=e.b;if(zt[b]<=1e-3)B Yw la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xb da=1-zt[a]X zt[a]<=1e-3){fill(e.h.Zz,e.h.W7,1.f);B}E t=0,u=0,q=da,v=da;Xb*ma=&eu[ff[a]],*mb=&eu[ff[b]];Z8<=hb-lb Vy t+=c[k]=mb[k]/e.h[k];Z8<=ha-la Vy q+=d[k]=ma[k]/e.f[k];Xb ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--L k<=ha){E&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kn C k>=lb&&k<=hb)u+=c[k-lb];}Yd=I la,lb);k<=hb;k++L k>=lb){E&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kn C k>=la&&k<=ha)v+=d[k-la];}}}Zy yw(Y kn){Xe o Q,p Q;W9 a1 Xi={},a2 Xi={}Xj){Vz)a1[Uc=a2[Zt]Yv Uk)a1[Uc=Jc,a2[Uc=qR[j];o[k]=Ut=0;if
(k<=k0)B VF x{},y{},*H0*qP=Yl(be+k*KS)Je w=Hv*qP[i];x+=w*(Yl a1)[i];y+=w*(Yl a2)[i];}Ut=hs(x);o[k]=hs(y)J1 t=k0<0?0:t0;Yd=k0+1;k<=N Vy{qM[k]+=(t-qM[k])*kn;if(k<N)t+=o[k];}t=0;Yd=Ue;k>k0;k--){t+=Ut;qJ[k]+=(t-qJ[k])*kn;}}Y ds(S qC,S fh,Y sn,E kn Wr e Yv r=0;r<=qC;r++){ex();e=uw(fh,sn)X r<qC)fi(kn),yw(.8);}Z e;}Hq so{Kq>Zx St{Zm b[WN];E v,c6,qf;S zo;};Yy E NO=-1e30f;W9 nt Xi,Oc Xi,BT[64][256],LS[513*Kd U LK=0;D Wp P8[256][8];Xb*LP[513];Ux dw;E mb[513];Zl<Zl<D>>uz;Ux cs,z6;Zl<D>ci,bd,hk;Ux sk,ua;Zl<array<E,1>>dum;Y occ=.8;E eps=1e-4,wbe=1,ez=1;ll bn=0,e0=0,sp=0,e4=0,ro=Ws qk=-1,dx=0;Yp>dy,jb;Y vq=-1;Y j2=0,rs=0,rw=1e-9;S xo=80,RR=1,RS=5;Y RQ=0;Zl<Wp>bq;Y RT=3,j9=.3,kn=.6;Ux e5,rp;W9 L1 Xi Xi,L2 Xi Xi;Zy xv(){ftz()H m=0;m<256;m Jz n=0;Jt if(m>>i&1)P8[m]K5=i Zg;n<8;)P8[m]K5=0;}}Zy v9(P xp&G,S xg){Yw KS=G.KS;e5.Xc(Zn(KS)*(N+2)+8);rp.Xc(e5 Y8);Kc y[Kd,z[Kd Ur{S l=V Qg,xg-1),h=Jp+1;if(l>=h)B E s=Jk n=0;Yd=h;k>l;k--L k<h)s+=G.at(k,j);E q=I 1.f,V 0.f,s));y[n]=V q,eps);z K5=V 1-q,eps);}Z7<n;i J3 a;Zw&a,y+Hj);Zw y+i,&a,J0;Zw&a,z+Hj);Zw z+i,&a,J0;}Xn)e5[(h-i)*KS+G.Uc=y[i],rp[(h-i)*KS+G.Uc=z[i];}}Kq>OX Zy f1(xp&G,S qT){Yw K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K2.mu;uz.Xv N,{}Jx qT>9999){Ht*v:{&cs,&sk,&ua}Kr(10*qT)Zg A*v:{&ci,&hk}Kr(10*qT);}v9(G,0);{Xb c=G.xt*.01,d=-J9*G.xt/G.ki;Y9)R Zp L2[j][i]=L1[Vq=c*H3)-E(G.xt);}Q5<Qa>>jc,nx;if(qT>9999)Ht*v:{&jc,&nx}Kr(5*qT);jc.Xv 1,Qa>{});E qf Yv Zp qf+=Jc;jc[0].qf=qf;jc[0].zo=K;Ym)S ag[Kd,ca[Kd;Y3(ag,520,Km);Y3(ca,520,Km)T x7=.2,q6=30;E e6=0;Z7<512;U0 L1[Km][i]=L2[Km][i]=0;Y3(LS+K*LK,K,0.f)T t0=j2>0?Yu:0,dz=0;ll d3=bn;bq.Xv N+1,0)X xo)Yd=0,l=N;k+2<N Vy if(RQ>0?(Ue-k<=RQ*l&&l-(Ue-k)>=5)||l-(Ue-k)>=xo:(k+1)%xo==0)bq[k]=1,l=Ue-k;O Zm pm Xi[WN];Zm qL[WN];Z5 pc Xi;Zx MQ{E sc;D id;};Zl<MQ>mq Xj){V5:G.vs[k])if(ag[G.Uc==j)ag[G.H5 r=G.Zt;ag[r]=j;W9 t Xi;bj(t,L2[j],ca,K)H c=0;c<K;c++)LS[c*LK+r]=t[c];}R Xk)qL[w]Yv j:G.vs[Ve)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xb Ts=G.qM[Ve;P Zn n=jc Y8;E fj=0;{S c=0 Qk<n;q+=1+n/64)fj+=jc[q].qf,c++;fj/=c C j2>0&&k>40&&!(k&7)&&bn>d3 Wr now=Yu,w3=(now-t0-dz)/(bn-d3),x4=j2-now;R i=k;i<N;U0 if(bq[i])x4-=rs/rw*(N-i-1);qT=I 45000.,V 3000.,x4/(N-k)/V w3,1e-9)));}E e7=0,bo=0,dl Xi;Xb*be=G.be+k*G.KS,*K3 H Vs Jz j=ag[r];pc[r]=Zo if(j==Km){nt[r]=NO;Oc[r]=dl[r]=0;B}E w=ly[r]-ez*E(G.xt*(G.fe[j]+G.rj[j]));dl[r]=ln[r]-w;e7+=w;Oc[r]=cc*qR[j];bo=V bo,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jc*Ts-E(qR[j])*Jc+qR[j]*fj)H Xk)pm[r][w]Yv p:km[j])if(hi[p]>=k L lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Hm;Yr nt[r]=NO;}}R g=0;g<n32;g++){E*t=BT[g];t[0]Yv m=1;m<256;m Jz l=Up(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z6.Xc(n);Y3(mb,K+1,NO);mq Uj;e0+=n Qk<n;q++){Kv[q];P D Wp*y=(P D Wp*)s.b;E Kx,d Yv g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];E x=s.v+e7+((a+b)+(c+d))-cc*(s.c6-Ts)*s.qf,dp=fj-s.qf;Zm m Yv Xk)m|=qL[Jv __builtin_expect(m!=0,0)J nj=0,r Yv Xk){Zm z=qL[Jv z)nj+=__builtin_popcountll(z),r=w*64+V0(z);}z6[q]=NO;if(nj==1)mq.Z3{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],D(q<<9|r)});B}z6[q]=x;x+=V 0.f,dp*bo)X x>mb[s.zo])mb[s.zo]=x;}E Q4=NO,mk[513]H c=0;c<=K;c++L mb[c]<=NO)B VF x=VF{}+NO;Hk*nz=(Uw)nt;H6+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q4=V Q4,mb[c]+mk[c]);}Ht&x:mq)Q4=V Q4,x.sc);X2 zt=qT/(1-x7);Zn xs=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,qT/16)));E bh=-1e20f;if(Q4<=-1e25f){qk=-1;Z;}A fk=[&]Qw q,E th,E*os,D*oi
)AL{Kv[q];Xb bs=z6[q],dp=fj-s.qf,tp=bs+V 0.f,dp*bo);Xb*p=LP[s.zo]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uw)p+dp*((Uw)p)[1];VI sl=((Ja*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(P VX*)s.b;wd=Yh(bb,ix)U4 Jt wd[i]=((Yw*)s.b)[ix[i]]U m=wl((VI)(sc>th))&~wl(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Yt(pb,VI);VF a=Yh(sc,pv);VI b=Yh(sl|S(q<<9),pv);Zw os+o,&a,J0;Zw oi+o,&b,J0;o+=__builtin_popcount(m);}Z o;}H att=0;;att++,q6*=2){Xb wv=n*20<zt||att>4?-1e20f:Q4-q6;dw.Xc(Zn(K+1)*(K+16)*3+64);E*lp=dw.Vl;lp+=(-Qw)lp/4)&7;R c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xb mg=wv-mb[c];Zx E2{E k;S r;}e[Kd U m=0;Hk*nz=(Uw)nt;if(mk[c]>mg)H6+nz[i]H z=wl((VI)(y>V mg,-1e25f)));z;z&=z-1 J r=Up(z);e[m++]={y[r],i*8+r};Qc m>24)sort(e,e+m,[](P E2&a,P E2&b){Z a.k>b.k;});Yr R a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Qj<m;a+=8,lp+=24)Jt{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jt lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 C n*20<zt){q6=60;Y1}ua Uj;Kc os[1024];O D oi[1024]V4 q=xs/2;q<n;q+=xs L z6[q]<=NO Uf m=fk(q,wv,os,oi);Z7<m;U0 ua.Z3 os Qf;}for(Zn q=xs/2;q<mq Y8;q+=xs)if(mq[q].sc>wv)ua.Z3 mq[q].sc);Zn rk=zt/xs;if(ua Y8>rk+1){Qm+rk,Vu;bh=ua[rk];q6=V 4.,1.3*(Q4-bh)+1);break C wv<=-1e19f){q6=60;Y1}}P Zn sq=2*Zn(zt)+64*(K+16)+1024;if(cs Y8<sq)cs.Xc(sq),ci.Xc(sq);Zn nc=0;A yx=[&]Qw to){ua.Xv cs.Zz,cs.Zz+nc);Qm+to,Vu;bh=ua[to];Zn m=0 V4 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bh;}nc=m;}Qk<n;q++L z6[q]>NO)nc+=fk(q,bh,&cs[nc],&ci[nc]Jx J8);}Ht&x:mq)if(x.sc>bh){cs[nc]=x.sc;ci[nc++]=x.id;if(J8)C nc>1.25*zt+64)yx(zt);e4+=nc X!nc){qk=-1;Z Qs lg=8;X6(1u<<lg)<nc*2)lg++;bd.Xv 1u<<lg,0);nx.Xc(nc);hk.Xc(nc);sk.Xc(nc);D m=0;Xb ff=e6;E mx=NO V4 c=0;c<nc;c++){P D id=ci[c],r=id&511;Kv[id>>9];Yw j=ag[r]X pc[r]){Zm z Yv Xk)z|=pm[r][Jv z)B}Qa>&t=nx[m]H Xk)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];O P Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jw,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;R Xk)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jw;D x=h>>(64-lg),tg=h&255;Xb v=s.v+LS[s.zo*LK+r]-cc*Jc*s.c6-ff;S at=-1 Zg;bd[x];x=(x+1)&((1u<<lg)-1)L(bd[x]&255)!=tg)B D i=(bd[x]>>8)-1;P Qa>&o=nx[i];Z5 e=o.zo==S(r)H Xk)e&=o.b[w]==t.b[w]X e){at=i;Y1 Qc at>=0){sp++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);B}t.v=v;t.c6=s.c6+qR[j];t.qf=s.qf-Jc;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);bd[x]=++m<<8|tg C!m){qk=-1;Z;}x7=.7*x7+.3*I.75,1-Y(m)/nc)X m>1.1*qT+64){ua.Xv sk.Zz,sk.Zz+m);Qm+qT,Vu;E c=ua[qT];D o=0 Zg D Zr<m;U0 if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bn+=m;nx.Xc(m);uz[k].Xv hk.Zz,hk.Zz+m);e6=mx;jc.Ug(nx)H j:G.vs[k])if(ca[G.Uc==j)ca[G.H5 c=G.Zt;ca[c]=j;bj(LS+c*LK,L1[j],ag,K)C bq[k]Wr a=Yu;bp<WN>(G,k,jc);a=Yu-a;dz+=a;rs+=a;rw+=N-k-1;}}cy<WN>(jc);}Kq>Zy bp(xp&G,Jj,Zl<Qa>>&jc){Yw K=G.K;K2.mu,Ts=G.qM[Ve;Xb*K3,*be=G.be+k*G.KS;Kc dl Xi U e8 Xi;Y3(e8,512,-1)Ur if(Qg<=k&&Jp>k)e8[G.Uc=j;R Vs++)dl[r]=e8[r]<0?0:ln[r]-ly[r]+ez*E(G.xt*(G.fe[e8[r]]+G.rj[e8[r]]));Ux sc(jc Y8);E Q4=NO Qk<jc Y8;q++Kh&s=jc[q];E x=s.v-cc*(s.c6-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)H e=Hc=s.b[e];b;b&=b-1)x+=dl[e*64+V0(b)];sc[q]=x;Q4=V Q4,x)J1 rq=0;Kc ft Xi;Uv(ft,0,Y2 ft);Uv(G.vp,0,Y2 G.vp);G.t0=0 Qk<jc Y8;q++Wr w=j9*(sc[q]-Q4)X w<-12)B w=exp(w)Kb&s=jc[q];rq+=w;G.vp[s.zo]+=
w;G.t0+=w*s.c6;R e=Hc=s.b[e];b;b&=b-1)ft[e*64+V0(b)]+=w;}R Vs++)G.vp[r]/=rq;G.t0/=rq;Y3(G.zt,N,1.)Ur if(Jp<=k)G.Ko=0;X1 Qg<=k)G.Ko=V 0.,1-ft[G.Uc/rq);G.k0=k;G.nh=Ws dt=G.t0-G.qM[Ve H m=k+1;m<=N;m++)G.qM[m]+=dt*Y(N-m)/(N-k-1.);G.ds(RR,RS,RT,kn);v9(G,k+1);}Kq>Zy cy(Zl<Qa>>&jc){Yp>id(jc Y8)V4 Zr<id Y8;U0 id[i]=i;S kp=min<S>(id Y8,60);X7(id.Zz,id.Zz+kp-1,id.W7,[&]Ys{Z jc[a].v>jc[b].v;});qk=vq=-1;R q=0;q<kp;q++){Yp>r(N);D c=id[q];Yd=N;k--;){D x=uz[k][c];r[k]=x&511;c=x>>9 J1 g=0,e=0,t=0,co=jo Xj L k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x8[r[k]];t+=qR[r[k]]J1 f=(ju+g)/(ju+100.*(Ue))*100*exp(-co*qu-J9*e)X f>vq)vq=f,jb=r,dx=g;if(co<=qP&&f>qk)qk=f,dy=r;}}Zy go(xp&G,S qT){G.K<=128?f1<2>(G,qT):G.K<=256?f1<4>(G,qT):f1<8>(G,qT);}};Xe KMX=.3;O xp gd;O so bm;Wk e9(qc&jc,Y j2 Wr su=t1;t1=0;Yp>p(N);Y9)p[i]=i;sort(p.Zz,p.W7,[]Yx J x=lo[a]+hi[a],y=lo[b]+hi[b]Uz x<y||(x==y&&a<b);});gd.q9(1/(ju+88.*(Ue))Jx gd.K>(gd.pr.Xp?KMX+.2:KMX)*N)M bm.xv();gd.fg(p.Vl)T Q4=-1;Hx<6;zz++L zz){gd.fg(bm.jb.Vl);gd.k0=-1;Y3(gd.zt,N,1.);gd.bl(1/(ju+bm.dx));}gd.bk(20);gd.ds(zz?3:6,12,8,.6);bm.j2=zz?j2:0;R w=zz?30000:100;;w*=10){bm.go(gd,w)X!bm.jb.Xp||w>3000)break C bm.jb.Xp)Y1 if(bm.qk>Q4){Q4=bm.qk;jc.xv(bm.dy);qp(jc)C(zz&&Q4>0)||Yu>j2)Y1 if(bm.qk<0)gd.mu*=1.5;}bm.uz Uj X Q4>0)t1=su;Z Q4>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X2 TL=atof(envs("ROUTE_TL","4.75"));RNG zk(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fu();N Wv;L0=ze();qP=ze();Qv.Xc(N);qR.Xc(N);x8.Xc(N);d4.Xc(N);ju=0;Y9){Qv[i]=w8();qR[i]=ze();x8[i]=ze();d4[i]=ze();ju+=Qv[i];jo+=x8[i]*L0+qR[i]*d4[i];}SR.Xv(Zn)N*N,0);{u3()V4 Zr<Qw)N*N;U0{Zj h=(Zj(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(D Q1 35)*1111+h%1111)|((h Wq)%1001<<17);}}S qQ Wv;xq.Xv N,{});km.Xv N,{})H e=0;e<qQ;e++Uh Wv-1,v Wv-1;xq[u].Z3 v);km[v].Z3 u);}lo.Xc(N);hi.Xc(N);Y9){lo[i]Wv-1;hi[i]Wv-1;}qB=ju+100.0*(Ue);qu=Uo/Q7)qP;kd();Y9)yz[i]={S(qR Qf,Qr}T ww Yv a=0;a<N;a++Wr m Yv b=0;b<N;b++)m=V m,sv(K4);ww+=m;}pg=V Uo,ju+0.7*ww)Ka Wu)Kf=(Jg);c9=.15;ya();jp(Uo/pg);z2();Yp>c7=k4([](S,Ks u5(v);}Jx c7.Xp||!zx(c7)){Zl<Wp>nl(N,0);c7 Uj;fv(nl,0,&c7)C!zx(c7))Z 1;qc jc;jc.xv(c7);qp(jc)X N>=2){e9(jc,TL*.5);{S vr=0;Ua)vr+=hi[i]-lo[i];zv.xx=vr>.26*N*N&&qQ<2*N;Y vk=N>=150&&vr>.22*N*N&&qQ<3*N?.95:.95;cq(jc,zk,TL*(N<50?.962:vk),.7);jc=Js?jc:je;if(N>=50&&!Js Wr tm=Yu X fo.n)fo.uw(jc,I TL*.985,tm+TL*0.05));}}qc s=Js?jc:je;fc(s,TL*0.994)X!Js&&Yu<TL){s=je;fc(s,TL);}}D hs Yv x:je.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),kg,hs,vv.at)Uz 0;}
