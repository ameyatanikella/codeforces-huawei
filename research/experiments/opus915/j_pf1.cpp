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
AI VI q7(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI kr(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned wg(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nk(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned r9(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int ni(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}static unsigned long long CT[8],T0_;
#define TK(i) {auto q_=__builtin_ia32_rdtsc();CT[i]+=q_-T0_;T0_=q_;}
#define F for(int
#define Y double
#define S int
#define Z return
#define P const
#define O static
#define Zg ;for(
#define B continue;
#define L float
#define C unsigned
#define Zk uint32_t
#define Zl vector
#define Zm uint64_t
#define Zn size_t
#define Zo false;
#define Zp j=0;j<N;j++)
#define X ;if(
#define Zr i=0;i
#define J [505]
#define Zt qj[j]
#define R s.p
#define A auto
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
#define Z7 F Zr
#define Z8 F k=0;k
#define Q ){S
#define Ya P Z4,P qw&m
#define Yb Z4,P qw&m
#define Yc P Z4
#define Yd F k
#define Ye Z true;
#define Yf S a=m.a,b=m.b,c
#define T ;F
#define Yh __builtin_shuffle
#define Yi s.PO
#define Yj -numeric_limits<Y>::infinity()
#define Yk (VF*)
#define Yl alignas(32
#define Ym s.PP
#define Yn s.q3
#define E ){if(
#define Yp 524287)
#define Yq Zl<S
#define Yr else
#define Ys (S a,S b)
#define Yt __builtin_convertvector
#define Yu P S
#define Yv =0;F
#define Yw (S a,S b
#define Yx O constexpr
#define Yy a=m.a,b=m.b,c
#define Yz fill_n
#define Y0 O Z1
#define Y1 sizeof(S)
#define D ;}if(
#define I min(
#define U ;S
#define Y5 break;
#define Y6 .size()
#define Y7 Z7<N;i++
#define V max(
#define Y9 }if(
#define Xa [&](S
#define Xb P L
#define Xc resize
#define Xd short
#define Xe O Y
#define Xf elapsed()
#define Xg r.qh
#define Xh O Zx
#define Xi >>19)
#define Xj [512]
#define Xk ;Z8<N;k++
#define Xl int16_t
#define Xm w=0;w<WN;w++
#define Xn O S
#define Xo R[k]
#define Xp Z7<n;i++
#define Xq 131071)
#define Xr empty()
#define Xs s.at
#define Xt qg.qm
#define Xu .001*s.qn
#define H ;Y
#define Xw assign(
#define Xx clamp(
#define Xy second
#define Xz Y z3,Y qf,Y
#define X0 &65535
#define X1 Yr if(
#define X2 P Y
#define X3 copy_n
#define X4 nth_element
#define X5 u][v]
#define X6 Y qf,Y qa
#define X7 qg.qr[u]
#define X8 Yn[v]
#define X9 while(
#define Va IN[IP]
#define Vb m.c
#define Vc k+1]
#define Vd s,m)
#define Ve x=R[a],y=R
#define Vf v=0;v<N;
#define Vg uint16_t
#define Vh Xi*.000002
#define Vi *s.qn-0.002*rv
#define Vj data()
#define Vk m.a
#define Vl R[i
#define Vm __builtin_ctz
#define Vn s.zr
#define Vo template
#define Vp zj.qh
#define Vq i][j]
#define Vr Xa i,S j
#define Vs r=0;r<K;r
#define Vt )T a=0;a<N;
#define Vu p7.end(),greater<L>())
#define Vv ;k++)
#define Vw zj.qr()
#define Vx sizeof
#define Vy F j:vp[k]
#define Vz __builtin_ctzll
#define V0 Y0 Z5
#define V1 *Yk(m
#define V2 >>32)
#define V3 Zg Zn
#define V4 F j
#define V5 m.dC
#define V6 m.b
#define V7 Yc,RNG
#define V8 m.xh
#define V9 qb::qt
#define Ua Yd=a;k
#define Ub {0,1,2,3,4,5,6
#define Uc Zt]
#define Ud qr()
#define Ue swap
#define Uf Q u
#define Ug N-1
#define Uh Vb+1
#define Ui .clear()
#define Uj j:in[k]
#define Uk X9 Va>='0'&&Va<='9'
#define Ul Z4,qb&w,RNG&r,Xz qa
#define Um Gi+=m.v8;s.Ei+=m.v9
#define Un 1.0
#define Uo T Zp
#define Up end()
#define Uq s.zb+=V5;s.Um;s.k2(
#define Ur qf,qa
#define Us p[k]
#define Ut .001+38*I.01,s.qn)
#define Uu memset
#define Uv (S)
#define Uw i++)
#define Ux )B S
#define Uy P VF*
#define Uz Zl<L>
#define U0 k*KS),
#define U1 (P VH*)
#define U2 qp(s);
#define U3 ;Z
#define U4 >>17)
#define U5 S((
#define U6 hi[v]
#define U7 v:xt[u]
#define U8 Z7<N;++i
#define U9 ]X v<0)M
#define Wa yb[v][Xg(I nr[v]
#define Wb )B Y
#define Wc ;}Yr
#define Wd lo[v]
#define We ze(0,Ug)
#define Wf P Yq>
#define Wg ;}Zx
#define Wh s.qn
#define Wi s.zb
#define Wj hi[u]
#define Wk kc(s,m,1,qf)
#define Wl x=R[p1],y=R[p2
#define Wm O Z5
#define Wn M S
#define Wo xs.qx
#define Wp Yn[u]
#define Wq Yi[b]-Yi[a]
#define Wr Ym[b]-Ym[a]
#define Ws char
#define Wt >>16
#define Wu ){Y
#define Wv 0;Y
#define Ww F Vf v++
#define Wx =Uv zd()
#define Wy pg[x]+vq[y]
#define Wz (k+1)*G.KS]
#define W0 Ur,q4-1)){ji.wb
#define W1 Ys{Z(a<0||b<0)
#define W2 P Zk qQ=524287u;m.v8=U5 n1&qQ
#define W3 -Yi
#define W4 KS)*p;v
#define W5 first
#define W6 F Z2
#define W7 -Ym
#define W8 ;memmove
#define W9 qz&&qe
#define Qa Yl)L
#define Qb St<WN
#define Qc lo[u]
#define Qd u,v)
#define Qe F t=0
#define Qf [i])
#define Qg lo[j]
#define Qh V4=0;j
#define Qi s,zj,m
#define Qj V3 q=0;q
#define Qk Q p1=Vk,p2=Vb
#define Ql X4(p7.Zz,p7.Zz
#define Qm Q Yy=m.j,d=Uh
#define Qn Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qo Xi)-U5 o1 Xi+(o2 Xi+(o3 Xi
#define Qp v9+=U5 t U4+(z U4)-U5 l U4
#define Qq S(x6 Qf,Xl(lo Qf,Xl(hi Qf
#define Qr ;}S
#define Qs pk[Xg(xd)]
#define Qt V 0.,py.xp-tq)-tn-1.e-12
#define Qu (Zn
#define Qw (Zk)
#define Qx qw&m
#define Qy m.v9
#define Qz ;}Y0 Zx
#define Q0 (IN[IP++]-
#define Q1 Vr E i<0||j==N)Z 0.;S
#define Q2 top
#define Q3 O Zl
#define Q4 Y0 Y
#define Q5 (Y
#define Q6 J J
#define Q7 Yx S
#define Q8 P VI
#define Q9 P{Z
#define Ja x6[j]
#define Jb 2*i+1],VI
#define Jc ;Z7<K/8;Uw{VF
#define Jd sr(Qd&Xq+((sr(Qd U4<<19
#define Je zl>=0?zl:va[Vw&4095]/z3
#define Jf );Qy=U5 n1 Xi+(n2 Xi+(n3
#define Jg 1ULL<<
#define Jh S k
#define Ji 0;S
#define Jj I 1.,
#define Jk Wh*.001
#define Jl w.q0
#define Jm Vv if(k
#define Jn hi[j]
#define Jo w.xe(s
#define Jp jc.p.Xr
#define Jq Z7<8;Uw
#define Jr y==x||y==x+1
#define Js w]&~s.b[w]X
#define Jt 0xD6E8FEB86659FD93ull
#define Ju ==0
#define Jv ++Q
#define Jw 32)
#define Jx ;}Y
#define Jy ;P Z5
#define Jz +=8){VF
#define J0 w.zg(m)
#define J1 SR[Qu)a*N+b]
#define J2 Ya Q Yy=Vb,d5=b-a,d6
#define J3 v8+=U5 t&Xq+(z&Xq)-U5
#define J4 nc>2*Zn(zs)+256)ys(zs
#define J5 .002
#define J6 )X
#define J7 T Z2
#define J8 O L
#define J9 520]
#define Ka Vo<class
#define Kb qd[X5
#define Kc ){A
#define Kd r.Ud
#define Ke qf*qu
#define Kf ra[Uc
#define Kg ca[Uc
#define Kh xo::qH
#define Ki 1]:N
#define Kj zs[j]
#define Kk KS)*c
#define Kl Vo<S WN
#define Km )v->reserve
#define Kn S v){Z
#define Ko Z8<N;++k
#define Kp uj+(b-a)
#define Kq P Qb>&s=ja
#define Kr w=0;w<W;w++
#define Ks a=0,b=0,c=0
#define Kt M V8=2;Vk=a;V6=b;Vb
#define Ku 56&15)<ph&&na)u=xw[(
#define Kv &](VI q)AL{VI x=q7(qK
#define Kw U3(Wy-(q&Yp*Xu+(q Vh
#define Kx Xb cc=G.xr*qu/G.kf*G
#define Ky ly=&e7[Wz,*ln=&rt[Wz
#define Kz ;A
#define K0 a,b)
#define K1 [n++]
#define K2 jf[u]
#define K3 Vl-1]
#define K4 i,j)
#define K5 (q5&8191)Ju
#define K6 s.ze(Vk,Vb)
#define K7 L(sv(K4)+d*L(rv(K4
#define K8 ++zx){U8 Wu qk=-1e6
#define K9 if(Kg==j)Kg=qH,rp(Zt
#define Ha 0;e<WN;e++)for(Zm b
#define Hb v=0;Uk)v=v*10+Q0'0'
#define Hc U5 o1&qQ)+(o2&qQ)+(o3
#define Hd J3 l&Xq+(h&Xq);m.Qp
#define He v=k8[u][Xg(Jw]X0;if
#define Hf Q1 x=Vl],y=R[j];C
#define Hg i,Jw;a=sm(a)*L(occ
#define Hh Uy l=(Uy)(LS+c*LK),
#define Hi 0.0
#define Hj copy
#define Hk 506]
#define Hl };Zw
#define Hm R[c
#define Hn w.qx
#define Ho for(A
#define Hp &&Xt>=4
#define Hq qS[i]
#define Hr pair<S,S
#define Hs F zx=0;zx
#define Ht vs.x4(s)
#define Hu Z4,qb&w,P
#define Hv qS=Yk(al+U0
#define Hw *qu,-0.5*z2,2.0*z2
#define Hx i=Ug;i>=0;i--Uf=p8
#define Hy if(Kf==j)Kf=qH,Uu(qQ
#define Hz Uc=Kh;V4:G.in[k]Q
#define H0 Z7<n8;Uw{VF y=l[i]
#define H1 [i]-pg[j]:qo[Vq-vq
#define H2 ;Zk l=sr(x,v),h=sr
#define H3 sr(y,v);m.Hd+(h U4
#define H4 s);zy();mr(qe);zo(
Zw RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm Ud{s^=s<<13;s^=s>>7;s^=s<<17;Z s Jx uni(){Z(Ud>>11)*(Un/9007199254740992.0)Qr qh(S n){Z Uv(((Ud V2*(Zm)Qw n)V2;}};O P Ws*envs(P Ws*k,P Ws*d){P Ws*v=getenv(k)U3 v?v:d;}Q3<Ws>IN;O Zn IP=0;Xh fp(){IN.Xc(1<<22);Zn j7=0 Zg;;E j7==IN Y6)IN.Xc(IN Y6*2);Zn r=fread(IN.Vj+j7,1,IN Y6-j7,stdin)X r==0)Y5 j7+=r;}IN.Xc(j7);IN.Z3 0);}Xh uz(){X9 Va&&(Va==' '||Va=='\n'||Va=='\r'||Va=='\t'||Va=='\v'||Va=='\f'))IP++;}O ll zd(){uz();ll Hb)U3 v;}Xe w4(){uz()H Hb)X Va=='.'){IP++H f=0.1;Uk){v+=Q0'0')*f;f*=0.1;}}Z v;}Xn N;O ll L0,qP;Q3<Y>Qv;Q3<ll>qR,x6,dw;Q3<Zk>SR;Q3<Yq>>xt,ks;O Yq>lo,hi;Xe jr,qB;Y0 Zk sr W1?0u:J1;}Q4 sv W1?Hi:Q5)(J1&0x1FFFFu)*0.001;}Q4 rv W1?Hi:Q5)(J1 U4*0.001;}Q4 wr(Y G){Z qB==0?Hi:log(V jr+G,1e-12));}Xe qu=Un;Q4 wt(Y G,Y qn,Y dG E qB==0)Z Hi;if(qn>Un||jr+G+dG<Un)Z wr(G+dG)-wr(G)H x=dG*qn;if(x>=0.05||x<=-0.05)Z wr(G+dG)-wr(G)U3 x*(Un-x*(0.5-x*(Un/3.0-x*0.25)));}Q4 dx(Y z Wu zc=z>-20.0?z:-20.0;zc=zc<Hi?zc:Hi;int32_t w5=(int32_t)(12102203.0f*(L)zc+1064986823.0f);L r;Zy&r,&w5,Vx r)H v=z>-20.0?Q5)r:Hi;Z z>=Hi?Un:v;}Wm xa;O ll jk;O ll js(Wf&p){ll ctx=0,c=jk;F a:p){c+=x6[a]*ctx;ctx+=qR[a];}Z c;}Xh yt(Wf&p,ll&Gi,ll&Ei){Gi=Ei=0;Z8+1<N Vv{Zk v=SR[Qu)Us*N+p[Vc];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xh dy(Wf&p,Y&G,Y&qH){ll Gi,Ei;yt(p,Gi,Ei);G=(Qn;}Xe dz(Wf&p Wu G,qH;dy(p,G,qH)U3 wr(G)-Q5)js(p)/Q5)qP-0.002*qH;}Wm zw(Wf&p E(S)p Y6!=N)M Yq>q3(N,-1)Xk E Us<0||Us>=N||q3[Us]!=-1)M q3[Us]=k;}W6{if(q3[u]<Qc||q3[u]>Wj)M F U7)if(q3[u]>=q3[v])M}Ye}Zw rx{S o,p;Xl e,l;};O rx yu J;O Yq>p8;Xn kt=0;Q3<Zm>ku,kk;V0 w6 Ys{Z(ku[Qu)a*kt+(b>>6)]>>(b&63))&1ULL;}V0 w7 Ys{P Zm*da=&kk[Qu)a*kt],*ab=&ku[Qu)b*kt]T w=0;w<kt;++w)if(da[w]&ab[w])Ye M}V0 p9 Ys{Z a!=b&&!w6(K0&&V lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!w7(K0;}CW Xh j8(){Yq>kv(N,0)J7 F U7)kv[v]++;p8 Ui;Yq>st;W6 if(!kv[u])st.Z3 u);X9!st.Xr Uf=st.back();st.pop_back();p8.Z3 u)T U7)if(--kv[v]Ju)st.Z3 v)Qr W=(N+63)/64;kt=W;Zl<Zm>w8(Qu)N*W,0),c8(Qu)N*W,0)T Hx[i]T U7){w8[Qu)u*W+v/64]|=Jg(v%64)T Kr)w8[Qu)u*W+w]|=w8[Qu)v*W+w];}}Y7 Q v=p8[i]T u:ks[v]){c8[Qu)v*W+u/64]|=Jg(u%64)T Kr)c8[Qu)v*W+w]|=c8[Qu)u*W+w];}}ku=c8;kk=w8;A yv=[&](P Zl<Zm>&bs,S u){Yq>vp;F Kr){Zm x=bs[Qu)u*W+w];X9 x Q b=Vz(x);vp.Z3 w*64+b);x&=x-1;}}Z vp;}T round=0;round<4;round++){Z5 jt=Zo F Hx[i];Yq>d=yv(w8,u)X d.Xr)B Yq>hs;F v:d)hs.Z3 U6);sort(hs.Zz,hs.Up)U qk=Wj V3 k=0;k<hs Y6 Vv qk=I qk,hs[k]-Uv(k+1)J6 qk<Wj){Wj=qk;jt=true;}}Y7 Q v=p8[i];Yq>a=yv(c8,v)X a.Xr)B Yq>ls;F u:a)ls.Z3 Qc);sort(ls.rbegin(),ls.rend())U qk=Wd V3 k=0;k<ls Y6 Vv qk=V qk,ls[k]+Uv(k+1)J6 qk>Wd){Wd=qk;jt=true;}Y9!jt)Y5}}Wm fs(P Zl<Ws>&kw,S q8,Yq>*vp=nullptr){Yq>kv(N,0)J7 if(!kw[u])F U7)kv[v]++;Zl<Yq>>u0(N+1);priority_queue<Hr>,Zl<Hr>>,greater<Hr>>>ua;A yw=Xa v,Jh E Wd<=k)ua.push({U6,v});Yr u0[Wd].Z3 v);}J7 if(!kw[u]&&kv[u]Ju)yw(u,q8);Yd=q8;k<N Vv{F v:u0[k])ua.push({U6,v});u0[k]Ui X ua.Xr)M A[h,v]=ua.Q2();ua.pop(J6 h<k)M if(vp)vp->Z3 v)T w:xt[v])if(--kv[w]Ju)yw(w,k+1);}Ye}Ka w9,class d3>O Yq>v5(w9 kx,d3 d4){Yq>ky(N),bk(N),vu;Zl<Ws>kw(N)T Vf++v){ky[v]=ks[v]Y6;++bk[U6];}Ko Q qm=0,mc=k Zg;mc<N;++mc){qm+=bk[mc]X qm>=mc-k+1)Y5}S qk=-1,zn=k?vu.back():-1;Y zk=Yj T Vf++v E kw[v]||ky[v]||Wd>k||U6>mc||U6<k Wb x=kx(zn,v)X x>zk){qk=v;zk=x;}Y9 qk<0)Z{};vu.Z3 qk);kw[qk]=1;--bk[hi[qk]]T v:xt[qk])--ky[v];d4(qk);}Z vu;}O Yq>kz(P function<Y(S,S)>&kx){Z v5(kx,[]Uv{});}
O Yq>v6(Wf&ft){Yq>ub(N)Xk)ub[ft[k]]=k;Z kz(Xa,Kn-Q5)ub[v];});}Xe v7=Un;Q4 wEdge Ys{Z sv(K0-0.002*v7*rv(K0;}Xe u1(Kn qR[v]Ju?1e18:Q5)x6[v]/Q5)qR[v];}HX O Zk qd Q6;Yl)O Xl fu J Xj;J8 yx;Zw ry{S v;ry(ll x=0):v(S(x)){}operator ll()Q9 v;}Hl qc{Yq>p,q3;ry PO[J9,PP[J9;Zk zr Xj={}U lw Xj={};ll zb=0,Gi=0,Ei=Wv G=0,qH=0,qn=Un;Zx k2(){G=(Qn;qn=(jr+G>=Un)?(Un/(jr+G)):2.0 Wg xu(Wf&rz){p=rz;q3.Xw N,0);We;zb=js(p);yt(p,Gi,Ei);k2()Wg ze(S a,S c){Ua<=c Vv{q3[Us]=k;PO[Vc=PO[k]+qR[Us];PP[Vc=PP[k]+x6[Us];}Yd=V a-1,0);k<=c Vv u2(k)Wg u2(Jh Uf=Us U v=k+1<N?p[Vc:N;zr[u]=v<N?Kb:0;lw[u]=fu[X5 Jx qD()Q9 wr(G)-Q5)zb*qu-0.002*qH Qr at(Jh)Q9(k<0||k>=N)?-1:Us;}Hl qw{S xh=0,Ks,v8=0,v9=0,j=0;ll dC=0;};Y0 Zk u3 Ys{Z a<0||b<0?0u:qd[a][b]Qz xl(Yc,Qx Q Yy=Vb;S pa=Xs(a-1),x1=R[a],xb=R[b-1],y1=R[b],yc=Hm],nc=Xs(c+1);Zk o1=u3(pa,x1),o2=u3(xb,y1),o3=u3(yc,nc),n1=u3(pa,y1),n2=u3(yc,x1),n3=u3(xb,nc);W2)+(n2&qQ)+(n3&qQ))-Hc&qQ)Jf Qo);ll OA=Wq,PA=Wr,OB=Yi[c+1]W3[b],PB=Ym[c+1]W7[b];V5=OB*PA-OA*PB;}V0 ql(J2=c-b+1;if(d5<=d6){Ua<b Vv F y:xt[Xo]Q q=Yn[y]X q>=b&&q<=c)M}}Yr{Yd=b;k<=c Vv F x:ks[Xo]Q q=Yn[x]X q>=a&&q<b)M}}Ye}V0 vr(J2=c-b+1;Ua<b Jm+d6>hi[Xo])M Yd=b;k<=c Jm-d5<lo[Xo])M Z ql(Vd Qz u4(Yb Q*p=R.Vj+Vk,x=V6-Vk,y=Uh-V6,t J X x<y){Zy t,p,Y1*x)W8(p,p+x,Y1*y);Zy p+y,t,Y1*x)Wc{Zy t,p+x,Y1*y)W8(p+y,p,Y1*x);Zy p,t,Y1*y);}K6 Qz wu(Yc,Qx Qk;S Wl],a=Xs(p1-1),b=R[p1+1],c=R[p2-1],d=Xs(p2+1);Zk o1=u3(a,x),o2=u3(x,b),o3=u3(c,y),o4=u3(y,d),n1=u3(a,y),n2=u3(y,b),n3=u3(c,x),n4=u3(x,d);W2)+(n2&qQ)+(n3&qQ)+(n4&qQ))-Hc&qQ)+(o4&qQ)Jf Xi+(n4 Qo+(o4 Xi);ll OM=Yi[p2]W3[p1+1],PM=Ym[p2]W7[p1+1];V5=(qR[y]-qR[x])*PM+qR[y]*x6[x]+OM*x6[x]-qR[x]*x6[y]-OM*x6[y];}V0 xv(Ya Qk,Wl]T z:xt[x]Q q=Yn[z]X q>p1&&q<=p2)M}F z:ks[y]Q q=Yn[z]X q>=p1&&q<p2)M}Ye}V0 pd(Ya Qk,Wl]X hi[x]<p2||lo[y]>p1)M Z xv(Vd Qz wv(Yb){Ue(R[Vk],R[Vb]);K6;}Y0 S uc(RNG&zj E N<=1)Z 1;Zm r=Vw;Zk r3=Qw(r V2,r4=Qw r;S lim=(r4<3435973837u)?I Ug,12):(Ug)U3 1+Uv(((Zm)r3*Qw lim)V2;}Q3<Yq>>q6;O Yq>pe,jf;Xe pg J,vq J,qo Q6,jg,u5,k3;Xn q4;Xe bl Q6,c9;O ll d7 Q6;Xn d8 J,md J;Xh u6(){W6{S l=0,n=0;ll a J;Ww)if(u!=v E w6(Qd||U6<=Qc)++l;X1!w6(v,u)&&Wd<Wj)a K1=qR[v]*x6[u]-qR[u]*x6[v];}sort(a,a+n);ll*p=d7[u];p[l]=0;Z8<n;++k)p[l+Vc=p[l+k]+a[k]U x=d8[u]=V l,Qc),y=md[u]=I l+n,Wj);ll z6=*min_element(p+x,p+y+1);Yd=x;k<=y Vv Us-=z6;}W6 Ww Q l=V d8[u],d8[v]-1),r=I md[u],md[v]-1)X l>r){bl[X5=1e5;B}A f=Xa k){Z d7[u][k]+d7[v][Vc;};X9 l<r Q m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yr r=m;}bl[X5=qu*f(l);}}Xh jl(Y t){jg=.72;u5=.55;k3=.48;q4=4;F u=0;u<N;++u)F Vf++v)qo[X5=p9(Qd?sv(Qd*t-J5*rv(Qd-c9*bl[X5:-1e9;Hs<q4;K8,Xy=qk;F Z0++j Wu q=zx%2?qo[j]H1[j]X q>qk)Xy=qk,qk=q;X1 q>Xy)Xy=q D qk<-10)qk=0;if(Xy<-10)Xy=qk;Y&x=zx%2?vq[i]:pg[i];x=.55*x+.45*(u5*Xy+(1-u5)*qk);}}}Xh ju(Yc){Hs<2;K8;F Z0++j E Yn[zx%2?i:j]==1+Yn[zx%2?j:i]Wb q=zx%2?qo[j]H1[j];qk=V q,qk)D qk<-10 Wb&x=zx%2?vq[i]:pg[i];x=(x+qk)*.5;}}}Xh zy(){q6.Xw N,{}Vt++a Kc&jb=q6[a]T b=0;b<N;++b)if(p9(K0)jb.Z3 b)U qm=I 24,S(jb Y6));partial_sort(jb.Zz,jb.Zz+qm,jb.Up,Xa x,S y){Z qo[a][x]-jg*vq[x]>qo[a][y]-jg*vq[y];});jb.Xc(qm);}pe.Xw(Zn)N*24,0);jf.Xw N,0 Vt++a){jf[a]=Uv q6[a]Y6;Hj(q6[a].Zz,q6[a].Up,pe.Zz+Qu)a*24);}}Zw ud{S qr J[16];C Ws ga J[16][16],x7 J[16];Zx vv(){Y7)Qh<qm;j Jv n=0;Z8<qm Vv if(qr[i][k]>=0&&qr[i][k]!=qr[Vq)ga[Vq K1=k;x7[Vq=n;}}S ue(S i,S j,C uf Q n=x7[Vq;Z n?ga[Vq[(uf*n)>>8]:j Qr qm=0,qj=Wv kl[16]{};Zx d9(Yc,Y k4 E qm==16 Q bn=0,nb=-1,me=Ji r5[
16]{};Z8<Ug;++k Kc jb=qr[Xo]T j=0;j<16;j++)r5[j]+=jb[j]==R[Vc;}Z7<16;i++E r5[i]>nb)nb=r5[i],bn=i;if(kl[i]<kl[me])me=i;}qj=nb*10>=N*9?bn:me;if(k4<kl[qj])Z;}kl[qj]=k4;U8)qr[Vl]][qj]=Xs(i+1);qj=(qj+1)&15;qm=I qm+1,16);vv();}};O ud qg;Xn za J,zf J;Xn ug J,xw J,na;Xn gb,ph;Xe gc,yy;Xh j9(V7&zj E N<4)Z;Xe ev J,mf J;Z7+1<N;++i Q a=Vl],b=Vl+1];ev[i]=sv(K0 Vi(K0 U mg Yv j=0;j<Xt;j++)mg+=qg.qr[a][j]==b;ug[a]=mg;ev[i]+=gc*(.001+40*Wh)*mg/16.;mf[i]=ev[i];}na=0;ug[R.back()]Yv Zp if(ug[j]<gb)xw[na++]=j;S gf=((Ug)*58)/100;X4(mf,mf+gf,mf+(Ug))H thr=mf[gf]U q8=0;U8 E i+1==N||ev[i]<thr||i-q8+1>=16||!Vp(16)){Yd=q8;k<=i;++k){za[Xo]=i-k+1;zf[Xo]=k-q8+1;}q8=i+1;}}}Xn pk J,xd=0;Xe yz J;Xh k5(Yc){O pair<Y,S>xp J;S n=0;Z8+1<N;++k Q a=Xo,b=R[Vc H v=sv(K0 Vi(K0;xp K1={v-V v,yz[a])-k3*vq[b],a};}xd=V 1,I n,N/10));X4(xp,xp+xd-1,xp+n);Z7<xd;++i)pk[i]=xp[i].Xy;}Wm km(V7&zj,Qx,C qe=0){Zm r0=Vw;Zk b0=Qw(r0 V2,b1=Qw r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)Q x=Uv(((Zm)b1*Qw N)V2,y;{Yu xb=Yn[pk[((b1 Wt)*Qw xd)Wt]],msk=-Uv((xd!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yu px=R[x];P Zk cs=I qe?qe:24u,Qw jf[px]);Zm r1=Vw U pl=0;if(qe Hp&&(r1 V2<1073741824u Q v=qg.qr[px][Vp(Xt)U9 y=X8;}X1!cs||Qw(r1 V2<687194767u)y=Uv(((Zm)Qw r1*Qw N)V2;Yr{Zk k1=1u+Qw(((Zm)Qw r1*cs)V2 U y4=pe[Qu)px*24+Vp(Uv k1)];y=Yn[y4&0xFFFF];pl=y4 Wt D Jr)M Zm r2=Vw U r6=(qe||Qw(r2 V2<2576980378u)?I 6,N):N;S ka=1+Uv(((Zm)Qw r2*Qw r6)V2 Jy lt=x<y;Z5 sd=(r2&1ULL)!=0;if(pl&&((r2>>40)&3ULL))sd=(pl==2)X qe&&((r2>>42)&7ULL)<3ULL Q r7=sd?za[R[y]]:zf[px];ka=r7 Qr a1=sd?x+1:V 0,x-ka+1),b1p=sd?y:x+1,c1=sd?I Ug,y+ka-1):y-1;S b2=sd?I x,y+ka):V y+1,x-ka+1);V8=0;Vk=lt?a1:y;V6=lt?b1p:b2;Vb=lt?c1:x;xl(Vd;Ye}if(N>=3&&b1<1073741824u Q p1=Vp(N),d=1+uc(zj),p2=p1+d;if(p2>=N)M V8=1;Vk=p1;Vb=p2;V6=-1;wu(Vd;Ye}Zk rl=Qw(Vw V2 U j7=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)j7=4+Vp(5)U d=uc(zj),i=Vp(N)Jy fw=(Vw&1ULL)!=0;V8=0;Vk=fw?i:i-d;V6=fw?i+j7:i;Vb=fw?i+j7+d-1:i+j7-1;if(Vk<0||V6<=Vk||Vb<V6||Vb>=N)M xl(Vd;Ye}V0 r8(V7&zj,Qx,S kh,S uh){Zm r=Vw U x=Vp(N),y X(r&7)<2&&xd)x=Yn[pk[Vp(xd)]]U u=R[x]X(r&24)&&K2)y=Yn[pe[24*u+Vp(1+Vp(I 12,K2)))]X0];X1(r&Jw Hp Q v=X7[Vp(Xt)U9 y=X8 Wc y=Vp(N)X Jr)Wn a=I x+1,y),c=V x+1,y)U p=1+Vp(kh),q=1+Vp(kh)X(r&192)Ju)p=za[R[y]],q=zf[u]X((r>>12)&15)<(C)uh)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wc b=a+p,d=c+q;if(a<0||b>=c||d>N)Kt=d-1;m.j=c;A bo=Vr Q x=Xs(i-1),y=Xs(j-1),v=Xs(i),w=Xs(j)H2(y,w),t=sr(x,w),z=H3);};bo(a,c);bo(b,d);V5=(Yi[d]W3[b])*(Ym[c]W7[a])-(Ym[d]W7[b])*(Yi[c]W3[a]);Ye}V0 ui(Ya Qm;Ua<b Vv F v:xt[Xo])if(X8>=b&&X8<d)M Yd=c;k<d Vv F v:ks[Xo])if(X8>=b&&X8<c)M Ye}V0 mh(Ya Qm;Ua<b Jm+d-b>hi[Xo])M Yd=c;k<d Jm+a-c<lo[Xo])Wn xq=d-c-(b-a)X xq)Yd=b;k<c Jm+xq<lo[Xo]||k+xq>hi[Xo])M Z ui(Vd;}Xh ww(Yb Qm;S uj J;A p=R.Vj;Hj(p+a,p+b,uj);Hj(p+c,p+d,Kp)W8(p+a+(d-c),p+b,(c-b)*Y1);Hj(uj,Kp,p+d-(b-a));Hj(Kp,Kp+(d-c),p+a);s.ze(a,d-1);}V0 pn(Ya){Z V8==2?mh(Vd:V8==0?vr(Vd:pd(Vd Qz kb(Yb E V8==2)ww(Vd;X1 V8==0)u4(Vd;Yr wv(Vd;Uq);}Q4 kc(Ya,S mi,Y qf=Un E mi==0)Z-Q5)V5*qu;X2 v=wt(s.G,Wh,Q5)m.v8*0.001)-qf*Q5)V5*qu-Q5)Qy*2e-6;Z(Wi+V5>qP&&V5>0)?Yj:v;}Xe u7(V7&zj,S mi Wu vw=Ji nd Yv it=0;it<4000&&nd<600;it++){qw m X!km(Qi)Wb d=kc(s,m,mi)X d<0&&isfinite(d)){vw+=-d;nd++;}}Z nd?(vw/nd)/0.9:1e-6;}O qc jc;Xe kd=Yj;Xh qp(Yc E Wi>qP)Z;Y f=s.qD(J6 f>kd){kd=f;jc=s;}}Zw qb{Q7 qv=1000000;Z5 z8=Zo S qx=0,q0 J={},qO[J9,zi
J;Yl)Xl mj[528]{},ml[528]{},qo[528]{},ne[32],nf[32];Zx ng(S a,S e){F g=a>>4;g<=(e-1)>>4;g++)ne[g]=ni(*U1(mj+16*g)),nf[g]=ni(*U1(ml+16*g))Wg nj(Yc){Ko Q&w=zi[Xo];w=Xx w+(qO[k]?2:-1),4,20);}xu(s);Ko)q0[Vc=q0[k]+qO[k];qx=q0[N];}Xn qt(S v,Jh){Z V{0,Wd-k,k-U6})Wg kn(Yc,Jh Q v=Xo;mj[k]=Wd-k;ml[k]=k-U6;qo[k]=zi[v];qO[k]=qo[k]*qt(v,k)Wg xu(Yc){Ko)kn(s,k);Yd=N;k<528 Vv mj[k]=ml[k]=-9999;F g=0;g<32;g++)ne[g]=nf[g]=-9999;ng(0,N)Qr zg(P Qx)Q9 qx?q0[Uh]-q0[Vk]:0 Qr u8 Yw,S e)P{O P VH id=Ub,7,8,9,10,11,12,13,14,15};VH vw{},bad{}T r=0;r<2;r++){P Xd sh=r?a-b:e-b;Yu zz=r?b:a,to=r?e:b;P Xd g0=zz>>4,g1=(to-1)>>4;F h=g0>>4;h<=g1>>4;h++){P VH x=(U1 ne)[h]-sh,y=(U1 nf)[h]+sh,q=id+Xd(h*16)Zg C f=r9(((x>0)|(y>0))&(q>=g0)&(q<=g1));f;f&=f-1,f&=f-1){Yu g=h*16+(Vm(f)>>1);P VH k=id+Xd(g*16);VH u=(U1 mj)[g]-sh,v=(U1 ml)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=Xd(zz))&(k<Xd(to))?u:(VH){};bad|=u>8;vw+=u*(U1 qo)[g];}Y9!nk(bad))Z qv D nk(vw))Z 0;VI t=((VI)vw<<16 Wt)+((VI)vw Wt)U3 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=Xd __attribute__((__vector_size__(16)));Ka u9>Z5 fv(S zz,S to,S sh,S&q2,u9&xx)P{if(zz>to)Ye S i=zz;O P qF id=Ub,7};qF vw{},nl{}Kz nm=[](P Xl*p){qF v;Zy&v,p,Vx v)U3 v;}Zg;i<=to;i+=8){qF x=nm(mj+i)-Xd(sh),y=nm(ml+i)+Xd(sh);qF d=x>y?x:y;d=d>nl?d:nl;if(i+7>to)d&=id<=Xd(to-i);qF jv=d>Xd(8)X __builtin_memcmp(&jv,&nl,Vx jv))M vw+=d*nm(qo+i);}q2+=vw[0]+vw[1]+vw[2]+vw[3]+vw[4]+vw[5]+vw[6]+vw[7]U3!xx(q2);}Ka u9>S xe(Ya,S k6,u9 xx)P{if(z8)Z 0;P Yf=Vb;if(V8==2 Q j=m.j,d=c+1,z=-k6 X!fv(a,b-1,d-b,z,xx)||!fv(j,c,a-j,z,xx)||!fv(b,j-1,d-j-b+a,z,xx))Z qv;Z z D V8 Q Ve[c],u=qt(x,c),v=qt(y,a)X V Qd>8)Z qv;Z qo[a]*u+qo[c]*v-qO[a]-qO[c]D ml[a]+c-b+1>8||mj[b]+b-a>8)Z qv;Yu z=u8(a,b,c+1)U3 z==qv?z:z-k6 Wg jm(Ya,S q2 E z8)Z;Yu bp=qx;qx+=q2;Yu a=Vk,c=Vb;if(V8==1){kn(s,a);kn(s,c)Wc Ua<=c;++k)kn(s,k);ng(a,c+1)X qx){Yd=bp?a:0;k<=(bp?c:Ug);++k)q0[Vc=q0[k]+qO[k]X bp&&q2)Yd=c+2;k<=N Vv q0[k]+=q2;}}};Xe gg;O X2 uk=0.253,gh=1.29,ya=1.16;O X2 hc=2.4;Xh mm(Yc,S u Q i=Wp,qm=Wv r=1./(Ut)H xp[24],z2=0.002+100.0*Wh;S*jb=pe.Vj+24*u;F v:q6[u]Q j=X8,p=Xs(j-1)H u2=sv(Qd Vi(Qd,hd=sv(p,v)Vi(p,v)U dv=V9(v,i+(i<j)),du=V9(u,j-(i<j));ll rd,re;if(i<j){ll om=Yi[j]W3[i+1],pm=Ym[j]W7[i+1];rd=qR[v]*pm-x6[v]*om;re=om*x6[u]-pm*qR[u]Wc{ll om1=Yi[i+1]W3[j+1],pm1=Ym[i+1]W7[j+1],om2=Yi[i]W3[j],pm2=Ym[i]W7[j];rd=om1*x6[v]-pm1*qR[v];re=qR[u]*pm2-x6[u]*om2 Jx gi=z2*I 0.5,0.06*dv)+Xx 0.65*Y(rd)Hw)H gj=z2*I 0.5,0.06*du)+Xx 0.65*Y(re)Hw)U y4=((gi<=gj?2:1)<<16)|v;Y y5=p<0?0:hd-pg[p]H zk=u2-gg*bl[X5-k3*y5-(1-k3)*vq[v]*jg-I gi,gj)-z2*(0.25*abs(i-j)/N)X p>=0)zk-=yy*z2*(ug[p]/16.0)X v==q6[u].front())zk+=.35*z2;Y z=u2*r,reg=z-(vq[v]+pg[u])*r,di=abs(i+1-j),he=r*bl[X5 H pu=re*(r*qu),pv=rd*(r*qu)H k7=Xx I pu+.1*du,pv+.1*dv),-1.,3.)H xs=.29*I 8.,.2*I du,dv))-.74*Jj.2*du)-.54*Jj.2*dv)H xy=1.9*z+3.02*reg-1.16*V 0.,reg)-1.18*y5*r-1.37*Jj he);xy+=xs-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q6[u].front());xy-=gh*(p>=0?ug[p]/16.:0.);xy-=ya*(.39*Xx pu,-1.,3.)+.25*Xx pv,-1.,3.)-.24*Xx I pu,pv),-1.,2.)+.71*k7+.51*Xx k7,0.,2.));zk=(1.-uk)*zk*(r*4.9)+uk*xy-hc*(i+1==j)U k=qm++;X9 k&&xp[k-1]<zk){xp[k]=xp[k-1];jb[k]=jb[k-1];--k;}xp[k]=zk;jb[k]=y4;}}Xe jw(Yc Wu vw=Hi;F Vf++v)vw+=abs(Y(qR[v])*Ym[N]-Y(x6[v])*Yi[N])*qu;Z Xx 0.003*N/(vw+0.1),0.45,4.0);}Xn k8 J[32],mo[25][32];Xh mp(S u,C sh Q cs=I sh,(C)K2);Z7<32;++i Q h=mo[cs][i];k8[u][i]=cs?pe[u*24+h]:u;}}Xh mr(C sh
){Z7<=N;Uw qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Wu gk=0,g=Ji j Yv i=1;i<=k;++i)g+=Un/i;Z7<k;++i){gk+=g/k;g-=Un/(i+1);X9 j<32&&(j+.5)<32*gk)mo[k][j++]=i;}}F u=0;u<N;++u){mp(u,sh)T Vf++v)Kb=(Jd);}}Xn ms=2,hf=6,mt=3;V0 gl(V7&zj,Qx){Zm r=Vw U u=U5 Zm(Zk(r))*N)V2 X S(r>>Ku(r Wt X0)*na)Wt];X1(r&3)Ju&&xd)u=pk[((r Wt X0)*xd)Wt]U id=0,x=Wp,e=k8[u][(r>>35)&31]U v=e X0;if(U5 r>>47)&7)<ms Hp){id=((r>>56)*Xt)>>8;v=X7[id]X v<0||Xs(x+1)==v){id=qg.ue(u,id,(r>>4)&255);v=X7[id U9}e=v Qr y=X8 X Jr)M Z5 xz=x<y;Z5 q9=((e Wt)&&((r>>40)&3))?Z5(e U4:Z5(r>>42&1)U ka=1+U5(r>>50 X0)*hf)>>14)X U5 r>>43)&7)<mt)ka=q9?za[v]:zf[u];{if(q9?(x+S(xz)<Wd-8||x+S(xz)>U6+8):(y-S(xz)<Qc-8||y-S(xz)>Wj+8))M Y9!(e Wt)&&ms>S(r>>47&7)Hp Q bq=id;ka=1;if(q9){X9 y+ka<N&&qg.qr[R[y+ka-1]][bq]==R[y+ka])++ka Wc{X9 x>=ka&&qg.qr[R[x-ka]][bq]==R[x+1-ka])++ka;}}S z=q9?y+ka:x+1-ka;S a=Vk=xz?I x+1,V 0,z)):y;S b=V6=xz?(q9?y:x+1):I x,V y+1,z))U c=xz?V y,I N,z)):x+1;Vb=c-1;S i=a?R[a-Ki,j=R[b-1],k=Hm-1],qS=R[a],qO=R[b],qN=c==N?N:Hm];Zk g=qd[i][qO]+qd[j][qN]+qd[k][qS],h=Vn[i]+Vn[j]+Vn[k];m.v8=S(g&Yp-S(h&Yp;Qy=S(g Xi-S(h Xi;V5=(Yi[c]W3[b])*(Wr)-(Ym[c]W7[b])*(Wq);Ye}Xn ko J[6],xc J,gm;Xe gn,x8;O Xl jh Q6;Y0 S k9(Yc,S a,S c Uf=R[a-1],v=Hm-1],Ve[c]U3 jh[u][y]+jh[v][x]-jh[u][x]-jh[v][y];}Xh ul(Yc,S u Q a=Wp+1,n=0,k[6]X a<N)F z=0;z<K2;z Jv b=Yn[pe[24*u+z]X0]U d=abs(b-a)X!b||d<2 Ux v=R[b-1],Ve[b]U qS=V9(x,b)+V9(y,a)U qP=V9(u,b-1)+V9(v,a-1)U g=k9(s,K0-S(gn*28000*Q5(d)/N+.16*I 9,I qS,qP)))J6 n>=6&&g<=k[5]Ux t=I n,5);X9 t&&k[t-1]<g)k[t]=k[t-1],ko[u][t]=ko[u][t-1],--t;k[t]=g;ko[u][t]=y;n=I 6,n+1);}xc[u]=n;}V0 gp(V7&r,Qx,S kh,S uh Uf=Xg(N),x=Wp+1 X!xc[u]||x>=N)Wn y=Yn[ko[u][Xg(1+Xg(xc[u]))]]X x>y)Ue(x,y)X!x||x+1>=y)Wn Ks,d=Wv qk=-1e99;Qh<gm;j++){Zm w=Kd U i=1+U5(w V2*kh)V2 U k=(w&15)<(C)uh?i:1+U5(w>>8 X0)*kh)Wt)U qS=x-(w&16?i:0),qN=y-(w&16?k:0),qP=qS+i,qO=qN+k X!qS||qS<0||qP>=qN||qO>=N Ux f=w&16?k9(s,qS,qN):k9(s,qP,qO);ll zb=(Yi[qO]W3[qP])*(Ym[qN]W7[qS])-(Ym[qO]W7[qP])*(Yi[qN]W3[qS])H q=f-zb*x8;if(q>qk)qk=q,a=qS,b=qP,c=qN,d=qO,V5=zb D!a)Kt=d-1;m.j=c;A jd=Vr Q x=K3,y=R[j-1],v=Vl],w=R[j]H2(y,w),t=sr(x,w),z=H3);};jd(a,c);jd(b,d);Ye}Xe va[4096];Xn mv,mw;V0 fan(V7&r,Qx,Xz gq,Y&zl){Zm a=Kd,b=Kd U u=U5 Zm(Zk(a))*N)V2 X S(a>>Ku(a Wt X0)*na)Wt];X1!(a&3)&&xd)u=pk[((a Wt X0)*xd)Wt]U i=Wp+1,e=k8[u][a>>35&31],v=e X0;if(S(a>>46&7)<ms Hp){v=X7[(a>>56)*Xt>>8 U9 e=v Qr j=X8 X i==j||i-1==j)M Z5 q9=e Wt&&(a>>40&3)?Z5(e U4:Z5(a>>42&1)X q9?V9(v,i-(i>j))>8:V9(u,j-(i<=j))>8)Wn x=i==N?N:Vl],y=!j?N:R[j-1];ll q=Yi[j]W3[i],p=Ym[j]W7[i]H qK=qu*qf*p,qJ=qu*qf*q;S ka=S(a>>43&7)<mt?(q9?za[v]:zf[u]):1+U5(a>>50)*mw)>>14)U mn=i<j?(q9?j+1:0):j+1,mx=i<j?(q9?N:i-1):i-1;if(mn>mx)Wn k=q9?I mx,j+ka):V mn,i-ka);Zk l=Kb,h=Vn[u]+Vn[y];X2 z2=Jk;Y th=1/z3,qk=Ji my=-1;Qe;t<mv;t Jv w=k+(q9?t:-t)X w>mx||w<mn)w=q9?mn+t-1:mx-t+1;if(w<mn||w>mx)Y5 S o=w?R[w-Ki,d=w<N?R[w]:N;Zk ge=l+qd[y][d]+qd[o][x],k6=h+Vn[o]U dg=S(ge&Yp-S(k6&Yp,dr=S(ge Xi-S(k6 Xi H z9=va[b&4095]*th;Y z=gq+dg*z2-dr*2e-6-(Yi[w]W3 Qf*qK+(Ym[w]W7 Qf*qJ+z9;if(z>qk){qk=z;zl=z9;my=w;m.v8=dg;Qy=dr;Y5}b>>=12 D my<0)M k=my;Vk=I{i,j,k});Vb=V{i,j,k})-1;V6=i+j+k-Vk-Vb-1;V5=(Yi[k]W3 Qf*p-(Ym[k]W7 Qf*q;Ye}Xn um,ps;Wm hg(Yb,qb&w,Y z9,X6,RNG&r Q Yy=Uh;Z5 zq=b-a<c-b;if(I b-a,c-b)>4||c-a<3)M Zm wx[8]={}Kz&jb=zq?kk:ku;A jd=Xa v Kc*p=&jb[kt*v]T z=0;z<kt;z++)wx[z]|=p[z];}U l=zq?b:a,h=zq?c:b;Yd=zq?a:b;k<(zq?b:c)Vv jd(Xo)U p J,t J,n=0,f=0;Z5 mz
=ps&&Xg(16)<ps;S ke=-1;F d=0;d<h-l;d Jv k=zq?l+d:h-d-1,x=Xo;Z5 m0=wx[x>>6]>>(x&63)&1 X!m0&&mz&&k==ke){m0=true;jd(x)D m0 E n>=um)M t K1=x;if(mz&&((zq?za[x]:zf[x])>1))ke=k+(zq?1:-1)Wc p[a+f++]=x D!n||!f)M if(zq){Hj(R.Zz+a,R.Zz+b,p+a+f);Hj(t,t+n,p+c-n)Wc{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hj(R.Zz+b,R.Zz+c,p+a+n)Qr dg=0,de=0,xe=-J0,u=Xs(a-1),v=u;ll po=Yi[a],dc Yv i=a;i<=c;i Jv x=i==c?Xs(c):p[i],y=Xs(i);Zk j=sr(u,x),k=sr(v,y);dg+=S(j&Xq-S(k&Xq;de+=S(j U4-S(k U4;u=x;v=y;if(i==c)Y5 S d=V9(x,i)X d>8)M xe+=d*w.zi[x];dc+=(po-Yi[Yn[x]])*x6[x];po+=qR[x]D Wi+dc>qP||dg*Xu-de*2e-6-qf*dc*qu+z9<=qa*xe)M Hj(p+a,p+c,R.Zz+a);s.ze(a,c-1);Wi+=dc;s.Gi+=dg;s.Ei+=de;s.k2();w.jm(s,m,xe);Ye}Xe y6[65536],br,vx;Xn gs,bt;Wm m1(V7&r,Qx,Xz qa,Y&zl Q a=(xd&&Xg(4)Ju)?(Yn[Qs]+1)%N:Xg(N)U j7=I N-a,Xg(16)<bt?za[R[a]]:1+Xg(gs))U b=a+j7,Ve[b-1],fj=0,fk=N-j7;F i=a;i<b;i++Uf=Vl];fj=V fj,Qc-i+a);fk=I fk,Wj-i+a)T v:ks[u])if(X8<a)fj=V fj,X8+1)T U7)if(X8>=b)fk=I fk,X8-j7)D fj>fk)Wn l=Xs(a-1),h=Xs(b)Kz zk=Vr){Zk z=u3(K4 U3 S(z&Yp*Jk-S(z Xi*2.e-6;}H jg=Ke*(Wr),bu=Ke*(Wq)H c0=zk(l,x)+zk(y,h)-zk(l,h)-jg*Yi[a]+bu*Ym[a];C hh=Kd X0;Y qM=br/z3,ss=Ji q3=-1;Y qk=c0+qM*vx*y6[Kd X0]-I 2.e-3,qa*8);Yd=fj;k<=fk+j7;k++E(k>=a&&k<=b)||(k<a?k:k-j7)<fj||(k<a?k:k-j7)>fk Ux i=Xs(k-1),j=Xs(k)H z=zk(i,x)+zk(y,j)-zk(K4-jg*Yi[k]+bu*Ym[k]H nx=y6[(hh+k)X0]*qM;if(z+nx>qk)qk=z+nx,q3=k,ss=nx D q3<0)M Vk=I a,q3);Vb=V b,q3)-1;V6=q3<a?a:b;xl(Vd;zl=V 0.,ss);Ye}Xn nn,yb J[12],nr J;Xh zo(){Ww Q n=Wv ub[12]J7{if(qo[X5<-1e6 Wb x=qo[X5-jg*pg[u]U t=I 11,n)X n==12&&x<=ub[11])B X9 t&&x>ub[t-1])ub[t]=ub[t-1],yb[v][t]=yb[v][t-1],t--;ub[t]=x;yb[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xn vb;Xe jo,zt,vc;Xe y7,m2,m3,z7;O array<ll,3>m4[24];Xn qy;Xn np,vd;Xe y8;O Vg fx Q6;Xn bv,m5;Ka qM,class qF>AL Y0 Zx swing(qM*qS,S x,S y,S W5,S Xy){qM t[528];Yu n=x+y,W=32/Vx(qM)Kz zl=[](qM*to,P qM*zz,S n,qM jd)AL{S i=0;qF v Zg;i+W<=n;i+=W){Zy&v,zz+i,Jw;v+=jd;Zy to+i,&v,32)D i<n E n>=W){Zy&v,zz+n-W,Jw;v+=jd;Zy to+n-W,&v,32)Wc for(;i<n;Uw to[i]=zz[i]+jd;}};zl(t,qS,n,0);zl(qS,t+x,y,W5);zl(qS+y,t,x,Xy)Qz un(Hu Qx,S q2 E w.z8){kb(Vd;Z;}Yu a=Vk,x=V6-a,y=Uh-V6,n=x+y,e=a+n,q=I x,y)U*p=R.Vj X q<=4){O Q8 id=Ub,7};O P VS is=Ub,7}Jy up=x<=y;Yu l=n-q,zz=up?q:-q,W5=up?0:q,cz=a+(up?l:0),hj=up?a:V6;Yu dO=up?S(Yi[a]W3[V6]):S(Yi[e]W3[V6]),dP=up?S(Ym[a]W7[V6]):S(Ym[e]W7[V6])U wy[4];Z8<q Vv wy[k]=p[hj+k]U*P TO=(S*)Yi+1,*P TP=(S*)Ym+1;A xq=Xa o)AL{Yu k=a+W5+o;Q8 in=id<l-o;P VS is2=is<Xd(l-o)Kz nq=Xa*qS,S jd)AL{VI v,w;Zy&v,qS+k+zz,Jw;Zy&w,qS+k,Jw;v=in?v+jd:w;Zy qS+k,&v,Jw;}Kz nu=[&](Xl*qS,S jd)AL{VS v,w;Zy&v,qS+k+zz,16);Zy&w,qS+k,16);v=is2?v+Xd(jd):w;Zy qS+k,&v,16)U3 v;};nq(p,0);nq(TO,dO);nq(TP,dP);nu(w.mj,zz);nu(w.ml,-zz);nu(w.qo,0);}X up)F o=0;o<l;o+=8)xq(o);Yr F o=(l-1)&~7;o>=0;o-=8)xq(o)U uo=TO[cz-1],up2=TP[cz-1];Z8<q Vv{Yu v=wy[k],z=cz+k;P A&f=yu[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.mj[z]=f.e-z;w.ml[z]=z-f.l;w.qo[z]=w.zi[v];}Ua<e Vv Yn[Us]=k Wc{S*z=p+a,t J X x<y){Zy t,z,Y1*x)W8(z,z+x,Y1*y);Zy z+y,t,Y1*x)Wc{Zy t,z+x,Y1*y)W8(z+y,z,Y1*x);Zy z,t,Y1*y);}ll o=Yi[a],r=Ym[a];Ua<e;k Jv v=Us;A&z=yu[v];X8=k;Yi[Vc=o+=z.o;Ym[Vc=r+=z.p;w.mj[k]=z.e-k;w.ml[k]=k-z.l;w.qo[k]=w.zi[v];}}w.ng(a,e)U bp=Hn;Hn+=q2;if(bp||Hn Q q8=bp?Jl[a]:0;Ua<e;k+=8){VS u,v,c;Zy&u,w.mj+k,16);Zy&v,w.ml+k,16);Zy&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yt(u,VI);Zy w.qO+k,&d,Jw;}Ua<e Vv Jl[
Vc=q8+=w.qO[k]X Hn E!bp)fill(Jl+1,Jl+a+1,0)X!bp)fill(Jl+e+1,Jl+N+1,q8);X1 q2)Yd=e+1;k<=N Vv Jl[k]+=q2;}Y9 Vk)s.u2(Vk-1);s.u2(Vk+y-1);s.u2(Vb);Uq);}Zw vy{S yd J[16],qj=0;Z5 xw=Zo Zx x0(){W6 Yz(yd[u],16,-1)J7 Qe;t<Xt;t Jv v=X7[t]X v>=0)yd[v][t]=u;}}Zw nv{S i,j,k;}U gt(Yc,S g,nv*hl,S c2 E!xw||Xt<4)Z 0;Yu u=R[g-1],v=R[g]U m=0,l=0,r=0,k6[4],vp[4],t=qj;A nw=Vr,Jh E i<j?(k<i||k>j):(k>j&&k<i))hl[m++]={i,j,k};}X++qj>=Xt)qj=0;A jd=Vr,S t Q a=K3,b=R[j]U h=i-1,k=j+1;h=V 0,i-zf[a]),k=I N,j+za[b]);nw(i,j,k);nw(i,j,h);};constexpr S wz=2;F z=0;z<Xt;z++){t=(t+1==Xt?0:t+1)U a=yd[v][t],b=X7[t]X a==u||b==v Ux i=a==-1?-1:Yn[a]+1,j=b==-1?-1:Yn[b]X i==-1&&j==-1)B Z5 p=l<wz&&a!=-1&&i!=g+1,q=r<wz&&b!=-1&&j+1!=g;F x=0;x<l;x++)if(k6[x]==a)p=Zo F x=0;x<r;x++)if(vp[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nw(g,j,i)X p){k6[l++]=a;jd(i,g,t)D q){vp[r++]=b;jd(g,j,t)D l>=wz&&r>=wz)Y5}Z m;}}zu;Zw Tide{S at=2048;Vg gu[32768]U x0(ll c,ll g,ll e)P{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Z5 m6(Ya,Y jx)Q9 Vg(at-gu[x0(Wi+V5,s.Gi+m.v8,s.Ei+Qy)])<=32 Wg x4(Yc){gu[x0(Wi,s.Gi,s.Ei)]=++at;}}vs;Xn ve[24][3],bw[24][3];Zw hn{Y zh=0,ye=0,ki,kf,jy,z6=0,rr[Hk,bb[Hk;L rf[Hk,bf[Hk;Zx xu(){zh=0 Wg jm(Yc,Y q1){ki=Xu;kf=Ut H x5 J;X3(pg,N,rr);X3(vq,N,bb);rr[N]=bb[N]=-1e9;Z8<Ug;k++Uf=Xo,v=R[Vc;C e=Vn[u];x5[k]=pg[u]+vq[v]-(e&Yp*ki+(e Vh Qr x=Ug-V 1,N/Jw;X4(x5,x5+x,x5+Ug)H h=x5[x]+.035*kf X!z6)z6=h;Yr z6+=.22*(h-z6);ye=V.03*kf,z6);zh=.855;zh*=Xx.958-q1,0.,.16)*6.25;jy=.70*kf;F u=0;u<=N;u++)rf[u]=L(rr[u]-ye),bf[u]=L(bb[u]);}Z1 L c3(S u,S v,Zk e)P{Y z=rr[u]+bb[v]-(e&Yp*ki+(e Vh;Z L(zh*Xx z-ye,0.,jy));}Z1 Y y9(S x,S y,S z,S qS,S qP,S qN,Zk e,Zk f,Zk g,Zk h,Zk i,Zk j)Q9 c3(x,qP,e)+c3(y,qN,f)+c3(z,qS,g)-c3(x,qS,h)-c3(y,qP,i)-c3(z,qN,j);}Z1 Y jd(Ya)P{if(!zh||V8)Z 0.;Yf=Vb;S x=a?R[a-Ki,y=R[b-1],z=Hm],qS=R[a],qP=R[b],qN=c+1<N?Hm+Ki;Z y9(x,y,z,qS,qP,qN,qd[x][qP],qd[y][qN],qd[z][qS],Vn[x],Vn[y],Vn[z]);}}z4;Xh uq(Z4){X2 es=29000/(Wh*100+J5);yx=1/es;Xb sf=Xu*es,rf=2e-6*es,st=z4.zh,li=z4.jy*es;Y7){Xb a=st?z4.rf[i]*es:0;L b Xj Uo b[j]=st?a+z4.bf[j]*L(es):0;P Zk*q=qd[i];Xl*o=fu[i]Uo{L v=S(q[j]&Yp*sf-S(q[j]Xi*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;o[j]=Xd(S(v+st*z+4e4f+.5f)-40000);}o[N]=0;}Yz(fu[N],512,0);s.We;}Zw bx{Zw Way{C Xd a,b;Hl ho{Way fl[2];};ho gv Q6;Zw wa{Xd i,j,x,y;};wa x4(Ya,S g Q l=Vk,c=V6,h=Uh;S zg=g==l?h:g==c?l:c,gw=g==l?c:g==c?h:l;S a=R[g-1],b=R[g],x=Xs(zg-1),y=Xs(gw)U3{(Xd)a,(Xd)b,(Xd)x,(Xd)y}Wg wb(wa u E xa)Ue(u.i,u.j),Ue(u.x,u.y)Kz&h=gv[u.i][u.j]U n=2;Jh=0;X9 k<n-1&&(h.fl[k].a!=u.x+2||h.fl[k].b!=u.y+2))k++Zg;k;k--)h.fl[k]=h.fl[k-1];h.fl[0]={(C Xd)(u.x+2),(C Xd)(u.y+2)}Qr fy(Yc,S g,vy::nv*c2,S tc Q a=R[g-1],b=R[g]Kz&h=xa?gv[b][a]:gv[a][b]U n=2;F v=0;v<n;v++Kc q=h.fl[v]X!q.a)Y5 S x=q.a-2,y=q.b-2;if(xa)Ue(x,y)U i=x<0?0:Yn[x]+1,j=y<0?N:Yn[y]X i==g||j==g)B A jd=Xa p,S q,Jh E p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;if(k==q||k==p)Z;c2[tc++]={p,q,k};}X j<N)jd(g,j,i);X1 i>0)jd(i,g,j);}Z tc;}}ji;Q7 MSZ=65536;Zw Memo{Zw Cell{Vg xp,hp;L jz;}gx[MSZ];C hq(Ya){C x=R[Vk]*509+R[V6],y=R[Vb]*509+R[V6-1];C z=(Xs(Vk-1)+1)*509+Xs(Uh)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gy;Yx L m7=1e-5f;Xn jp;Wm kq;Q7 gz=5;Wm zv(Hu Qx,Y jz,X6,S q4){TK(q4==qy?0:4)if(q4==qy)kq=false,jp=8;C x0=gy.hq(Vd;A&fz=gy.gx[x0/(65536/MSZ)Wt]
;P Vg g3=x0;L ny=jz;if(fz.xp==g3&&Vg(vs.at-fz.hp)<1024&&jz<=fz.jz+.024*z7)Wn k6=J0;m4[q4]={Wi,s.Gi,s.Ei}Kz no=[]Uv{M}U v=Jo,m,k6,no)X v==w.qv)M TK(6)un(s,w,m,v);jz-=v*qa;TK(1)S n0[3]={Vk,Vk+Uh-V6,Uh}U g=-1;Y rg=1e5;A wc=Xa k E k<=0||k>=N)Z;S x=R[k-1],y=Xo;Zk e=Vn[x]H z=(e&Yp*Xu-J5*((e Xi*.001)-pg[x]-vq[y]X z<rg)g=k,rg=z;}T t=0;t<3;t Jv k=n0[t];wc(k);ve[q4][t]=Xs(k-1);bw[q4][t]=Xs(k);}Yd=q4+1;k<=qy Vv Qh<3;j Jv x=ve[k][j]X x>=0&&Xs(Yn[x]+1)==bw[k][j])wc(Yn[x]+1)D g>0 Uf=R[g-1],v=R[g]U jy=I K2,m5)U n=I nn,nr[v])H qk=q4?-zt:0.,yf=Wv j2=q4?-zt-m2*z7:0.;Y we=q4?m3*z7:0.;qw ur,vf;S g4=N,g5=N Jy pw=q4&&!kq;Y Xy=qk,kg=0.;S us=jy+n;S m8=us?bv:0;__builtin_prefetch(xa?&ji.gv[v][u]:&ji.gv[X5);vy::nv x7[64]U tc=zu.gt(s,g,x7,gz);tc=ji.fy(s,g,x7,tc);Yl)Xn ci[136],cj[136],ck[136]U ns=0;Yu*qK=R.Vj,*qJ=Yn.Vj;P ry*TO=Yi,*TP=Ym;F t=tc;t--;Kc&o=x7[t]X o.i==o.j||o.i==o.j+1)B ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k D m8 Q pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]T z0=0;z0<us;z0 Jv z=jy==n?(z0>>1)+((z0&1)?jy:0):z0,i=g,j=g;if(z<jy)j=qJ[pe[u*24+z]X0];Yr i=qJ[yb[v][z-jy]]+1 Jy in=i>j;Yu a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U5 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qe,z=0,ka=1;t<m8;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-ka);ck[ns+1]=I h1[z],k1[z]+ka);ns+=use[z]X++z==us)z=0,++ka;}}TK(2)F t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Xb sf=yx,cf=Ke,pf=qa,rm=jz;Yu*lk=s.lw;P Xl*jn=fu[0]Kz c4=[](VI x)AL{Z Yt(x,VF);}Kz m9=[Kv,q-(q>0?(VI){}+1:(VI){}))U3 q==0?(VI){}+N:x;}Kz yg=[Kv,q+(q==N))U3 q==N?(VI){}+N:x;};Yl)J8 wf[136];O C Ws zx[17];Xb rg=L(j2)-m7;Qe;t<ns;t+=8){Q8 qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),rh=qE<qI?qE:qI,hr=qE+qI-rh,qG=rh<K?rh:K,qO=hr>K?hr:K,qN=qE+qI+K-qG-qO;VI ok=(K!=rh)&(K!=hr)&~((qG==Vk)&(qO==Uh)&(qN==n0[1])J6!w.z8)ok&=(kr(w.ml,qG)+qO-qN<=8)&(kr(w.mj,qN)+qN-qG<=8)X!wg(ok)){zx[t>>3]=0;B}Q8 x1=m9(qE),y1=yg(qE),x2=m9(qI),y2=yg(qI),x3=m9(K),y3=yg(K);Q8 f=kr(jn,(x1<<9)+y2)+kr(jn,(x2<<9)+y3)+kr(jn,(x3<<9)+y1)-q7(lk,x1)-q7(lk,x2)-q7(lk,x3);Q8 po=q7(TO,qE),pp=q7(TP,qE);VF f0=rm+c4(f)*sf-(c4(q7(TO,K)-po)*c4(q7(TP,qI)-pp)-c4(q7(TP,K)-pp)*c4(q7(TO,qI)-po))*cf;if(Hn)f0+=pf*c4(q7(Jl,qO)-q7(Jl,qG));*Yk(wf+t)=f0;zx[t>>3]=wg(ok&(f0>rg));}TK(3)Qe;t<ns;t+=8){for(C f=zx[t>>3];f;f&=f-1 E wf[t+Vm(f)]<=L(j2)-m7)B Yu q=t+Vm(f),i=ci[q],j=cj[q],k=ck[q],a=I K4,b=V K4,qG=I a,k),qO=V b,k),qN=a+b+k-qG-qO;Yu xi=i?qK[i-Ki,yi=i<N?qK[i]:N,xj=j?qK[j-Ki,yj=qK[j],xk=k?qK[k-Ki,yk=k<N?qK[k]:N;P ll po=TO[i],pp=TP[i];qw h;h.a=qG;h.b=qN;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zk e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],qS=e1+e2+e3,qA=Vn[xi]+Vn[xj]+Vn[xk];h.v8=S(qS&Yp-S(qA&Yp;h.v9=S(qS Xi-S(qA Xi H f0=jz+h.v8*Xu-.000002*h.v9-h.dC*Ke;S d=w.zg(h)H bz=0;if(z4.zh E f0+qa*d+.72*z7<=j2)B f0+=bz=z4.y9(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vn[xi],Vn[xj],Vn[xk])D f0+qa*d<=j2)B TK(4)S p=Jo,h,d,Xa z){Z f0<=qa*z+j2;});TK(5)if(p==w.qv||f0<=qa*p+j2 Wb f1=jz+kc(s,h,1,qf)+bz;Y jx=f1-qa*p;if(jx<=j2)B array<ll,3>xp{Wi+h.dC,s.Gi+h.v8,s.Ei+h.v9}U ix=q4;X9 ix<=qy&&m4[ix]!=xp)ix++X ix<=qy)B if(jx>0 E vs.m6(s,h,jx)||!ql(s,h))B A b3=ji.x4(s,h,g)X q4&&jp){--jp;if(zv(s,w,h,p*qa,W0(b3);Ye}}ji.wb(b3);TK(4)un(s,w,h,p);TK(1)Ye}{A n5=Xa x,S y,Zk e E x==N||y==N)Z 0.;Y q=Wy U3 q-(e&Yp*Xu+J5*((e Xi*.001);}H c2=V{n5(xi,yj,e1),n5(xj,yk,e2),n5(xk,yi,e3)});jx+=I we,y7*c2)X jx<=(pw?Xy:qk)Ux x=qK[qG],y=qK[qO-1]X Vg(np-
fx[x][y])<vd)jx-=y8*z7;if(jx<=(pw?Xy:qk)||!ql(s,h))B if(jx>qk E pw)vf=ur,Xy=qk,kg=yf;qk=jx;ur=h;yf=f1;g4=x;g5=y;}X1 h.a!=ur.a||h.b!=ur.b||h.c!=ur.c){vf=h;Xy=jx;kg=f1;}j2=V j2,(pw?Xy:qk)-we);}}Y9 ur.b){bx::wa fl=ji.x4(s,ur,g)X zv(s,w,ur,yf,W0(fl);Ye}fx[g4][g5]=np;if(vf.b&&!kq){kq=true;bx::wa fl=ji.x4(s,vf,g)X zv(s,w,vf,kg,W0(fl);Ye}}}}qw n6;n6.a=Vk;n6.c=Vb;n6.b=n0[1];n6.dC=-V5;n6.v8=-m.v8;n6.v9=-Qy;TK(4)un(s,w,n6,-v);TK(1)fz={g3,Vg(vs.at),ny};M}Zw ta{S w0=0,n J,zn J;Zx jm(Yc){++w0 Xk Uf=Xo,v=Xs(k+1)X n[u]&&zn[u]==v)n[u]++;Yr n[u]=1,zn[u]=v;}}Y zh Ys Q9 n[a]&&zn[a]==b?Jj Y(n[a])/V w0,1)):0.;}}xm;Zw wh{using b4=Zm;Q7 qQ=3841,qL=8192,K=12288,qI=4096;Zw Arc{Xd v,ke;Hl b5{S ht,qr;Y wf;Hl hu{b4 xp;S tb;ll yh;b4 ri;Hl Map{hu vz[qQ+1]U qm=Ji jb[qL]={};Xl W5[4][qI],qr[4][qQ+1];Zx xu(){qm=0;Uu(jb,0,Vx(jb));Uu(W5,0,Vx W5)Qr qj(b4 x){C g=(x*0x9e3779b97f4a7c15ull)>>(64-13);X9 jb[g]&&vz[jb[g]].xp!=x)g=(g+1)&(qL-1)U3 g Qr jd(b4 x,b4 ri=0 Q&i=jb[qj(x)]X!i){i=++qm;vz[i]={x,-1,0,ri}T b=0;b<4;b++Kc&w=W5[b][(ri>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}Z i;}}td[2];b5 g6[2][K];Arc te J[K];Xl p[qQ]J;b4 xp Xj,w5[qQ],g3 J,tf[qQ]U n=Ji size=3840;Y q8=0.283,qr=q8;wh(){RNG r(93979)T z=0;z<512;z++){xp[z]=(Kd&~511ull)|z;if(z<505)g3[z]=Kd&~(b4(qI-1)<<((z&3)*12));}}Zx d9(Yc,Y q1 E q1<qr||n>=size||n>=qQ-1)Z;X3(R.Vj,N,p K1);qr+=(.985-q8)/size Wg ut(Z4,Y jv,S yl=0,Y qf=1.){X3(R.Vj,N,p[n])U r=n+1-yl;Yz(w5,r,0);Yz(tf,r,0);Map*x=td,*y=td+1;b5*u=g6[0],*v=g6[1];x->xu();x->vz[x->jd(0)].tb=0;u[0]={N,-1,0}H ki=Jk;Y qk=1e-12;S end=-1,hv=-1;Y zl=0;A w=[&]Ys{Zk h=qd[a][b]U3(h&Yp*ki-(h Vh;}U by[qQ]Xk E!(k&3)&&Xf>jv)Y5 y->xu()T j=0;j<r;j Jv v=p[j+yl][k];w5[j]^=xp[v];tf[j]^=g3[v];by[j]=y->jd(w5[j],tf[j])Qr q=Ji bq=Xo,yy=k?R[k-Ki;zl+=w(yy,bq)W3[k]*x6[bq]*qu*qf;F h=1;h<=x->qm;h++){hu&zz=x->vz[h]X zz.tb<0)B F b=0;b<4;b++)F t=y->W5[b][(zz.ri>>(12*b))&(qI-1)];t;t=y->qr[b][t]){b4 q2=zz.xp^y->vz[t].xp;S z=q2&511 X(z&3)!=b||z>=N||q2!=xp[z]||lo[z]>k||hi[z]<k Wb f1=-1e30;S arg Yv i=zz.tb;i>=0;i=u[i].qr Wu f=u[i].wf+w(u[i].ht,z)X f>f1)f1=f,arg=i;}f1-=zz.yh*x6[z]*qu*qf;hu&to=y->vz[t];to.yh=zz.yh+qR[z]X q>=K)B te[k][q]={(Xd)z,(Xd)arg};v[q]={z,to.tb,f1};to.tb=q;if(t==by[r-1]Q zn=k+1<N?R[Vc:N;Y f=f1-zl+w(z,zn)-w(bq,zn)X f>qk)qk=f,end=k,hv=q;}++q;}Y9!q)Y5 Ue(Qd;Ue(x,y)D end<0)Z;A py=R;Yd=end;k>=0;k--Kc a=te[k][hv];hv=a.ke;py[k]=a.v D zw(py)&&dz(py)>s.qD()+1e-12 E js(py)<=qP)s.xu(py),U2 X1 qf<2.5&&Xf<jv)ut(s,jv,yl,qf==1.?1.5:2.5);}}};O wh fm;Zw Flow{Zm wi J[8]={};Xl ke J={},k7 J={}U wj=Wv un=1.,hw=1.,uu=1.,uv=-1.;Zx pz(Yc,Y qs Q hx=0,jd=0,g7=0 Xk Uf=Xo,v=k==Ug?N:R[Vc;Zm&jb=wi[u][v/64],h=Jg(v&63);hx+=v!=ke[u];jd+=!(jb&h);jb|=h;g7+=I 12,abs(k7[u]-k));k7[u]=k;ke[u]=v D++wj==1)Z;Y z=hx+.03*N;un+=.2*Q5(hx)/N-un);hw+=.2*(jd/z-hw)H tj=Xx g7/(9.*z)-(1.23-.46*qs),-.55,.55);uu=exp(0.5625*tj)H n7=hw;if(uv<0&&qs<jo&&qs>=.18&&n7<0.07){uv=qs;jo=qs;}}}vt;Zw tk{S ym=1,n9=12,g8=5;S g9=2048,uh=5;Y w1=.35,q8=.28;Zw tl{ll zb;Y xp;S mc,jx,ea,q2;Hl hy{tl a[16]U n,cb;Zx cz(tl q Q j=n++;X9 j&&a[j-1].xp<q.xp)a[j]=a[j-1],--j;a[j]=q;}Hl f3{qw m;S hz=0,q2=Wv zk=0,xp=0;};Xe cd(Y amp,C uf,S u,Kn amp*y6[((uf^C(u*509+v))*0x9e3779b9u)Wt];}Z5 ce(Yc,P qb&w,S h,X6,Y z9,Y f4,C uf,f3&py){hy xz[41],zq[41]U wk[2]={};X2 ki=Jk Jy b6=jr+s.G>=1.;Yu f=R[h-1],t=R[h];C z6=qd[f][t]T q9=0;q9<2;q9 Jv n=q9?N-h:h;A cg=q9?zq:xz;F vg=0;vg<=I n-1,n9);vg Jv i=q9?h+vg:h-vg;S u=q9?Vl
]:K3 X V9(u,h-1+q9)>8||(!vg&&ym==2))B A&q=cg[wk[q9]];q.n=0;q.cb=u X!vg)q.cz({0,0,h,0,0,0});Yr F j7=1;j7<=I n-vg,g8);j7 Jv c=q9?i+j7:i-j7;qw m;Vk=q9?h:c;V6=i;Vb=(q9?c:h)-1 X!ql(Vd)Y5 S q2=Jo,m,J0,[]Uv{M}J6 q2==w.qv Ux p=c?Hm-Ki,d=c<N?Hm]:N;C k6=qd[p][d]+qd[K3][Vl]];C xy=q9?qd[p][t]+qd[K3][d]:qd[p][Vl]]+qd[f][d]U g=S(xy&Yp-S(k6&Yp,r=S(xy Xi-S(k6 Xi;ll b7=(Yi[Uh]W3 Qf*(Ym[i]W7[Vk])-(Ym[Uh]W7 Qf*(Yi[i]W3[Vk]);q.cz({b7,g*ki-r*.000002-b7*Ke-q2*qa,c,g,r,q2})D q.n)++wk[q9];}}F a=0;a<wk[0];a++)F b=0;b<wk[1];b++Kc&x=xz[a]Kz&y=zq[b]U u=x.cb,v=y.cb X(u==f&&v==t)||(ym==3&&u!=f&&v!=t))B C e=Kb U g=S(e&Yp-S(z6&Yp,r=S(e Xi-S(z6 Xi H tn=g*ki-r*.000002+z9;Y tq=cd(f4,uf,Qd H vh=Qt;Z7<x.n;Uw{A&l=x.a[i]X b6&&l.xp+y.a[0].xp<vh)Y5 Qh<y.n;j++Kc&z=y.a[j]X b6&&l.xp+z.xp<vh)Y5 qw m;Vk=l.mc;Vb=z.mc-1;V6=Wp+1;m.j=X8;m.v8=g+l.jx+z.jx;Qy=r+l.ea+z.ea;V5=l.zb+z.zb;S q2=l.q2+z.q2;Y d=Wk-qa*q2;if(d+z9<=0 Wb qx=d+z9+tq;if(qx>py.xp)py={m,h,q2,d,qx},vh=Qt;}}}Z py.hz!=0;}Xh b8(Hu f3&py Kc&m=py.m;S h=py.hz;A b=R.Zz X V6<h)rotate(b+Vk,b+V6,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uh);K6;Uq);w.jm(s,m,py.q2);}Z5 eb(Ul Q h=1+Xg(Ug)X xd&&Xg(8)<uh)h=I Ug,Yn[Qs]+1);f3 a;C uf=Kd X!ce(s,w,h,Ur,va[uf&4095]/z3,w1/z3,uf,a))M b8(s,w,a)X!Hn)U2 Ye}};Xh jj(Yc){F a=0;a<N;++a){yz[a]=-1e9;F c:q6[a])yz[a]=V yz[a],sv(a,c)Vi(a,c)-k3*vq[c]);}}Xh ch(Z4,qb&w,C qe){xa=!xa;Ue(qR,x6);Ue(ks,xt);Ue(ku,kk);reverse(p8.Zz,p8.Up);Y7 Q l=lo[i];lo[i]=Ug-hi[i];hi[i]=Ug-l;yu[i]={S(qR Qf,Qq};Ue(pg[i],vq Qf;xc[i]Yv j=0;j<i;j++){Ue(SR[i*N+j],SR[j*N+i]);Ue(jh[Vq,jh[j]Qf;Ue(bl[Vq,bl[j]Qf;Ue(qo[Vq,qo[j]Qf;Ue(fx[Vq,fx[j]Qf;}}Qe;t<Xt;t Jv a J;Yz(a,N,-1)J7{S v=X7[t]X v>=0)a[v]=u;}W6 X7[t]=a[u];}qg.vv()Kz ec=[&](qc&x){reverse(x.p.Zz,x.p.Up);x.We;};Ue(za,zf)X xm.w0){ta mf{};mf.w0=xm.w0;Yz(mf.zn,N,-1 Vt a Jv b=xm.zn[a]X b>=0)mf.zn[b]=a,mf.n[b]=xm.n[a];}xm=mf D vt.wj Q k6 J;Yz(k6,N,N Vt a++){k6[vt.ke[a]]=a;vt.k7[a]=Ug-vt.k7[a];}X3(k6,N,vt.ke Vt a++){vt.wi[a][N/64]&=~(Jg(N%64))T b=0;b<a;b++Kc&x=vt.wi[a][b/64]Kz&y=vt.wi[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jg(b%64),y^=Jg(a%64);}}}ec(s);ec(jc);w.xu(s)Xk)Jl[Vc=Jl[k]+w.qO[k];Z7<fm.n;Uw reverse(fm.p[i],fm.p[i]+N)U b9 J,db J;W6{S a=Qc,b=Wj T v:ks[u])a=V a,X8+1)T U7)b=I b,X8-1);b9[u]=a;db[u]=b;}X2 y9=.47,dis=.65,zb=.72;W6 Ww)if(qo[X5>-100. Q i=Wp,j=X8;A wl=Xa a,Jh,S d Q q3=k-(d<k)H u8=Y((Yi[k]W3[d])*x6[a]-(Ym[k]W7[d])*qR[a])*qu;S ka=V 0,V b9[a]-q3,q3-db[a]))U3 zb*Xx u8,-.4*z7,2.*z7)+dis*z7*Jj.24*ka);}H he=I wl(u,j,i),wl(v,i+1,j));qo[X5=sv(Qd*Wh-J5*rv(Qd-.075*bl[X5-y9*(he+z7*.55*abs(i-j)/N);}ju(H4);s.We;jc.We;jj(s);k5(s);}Q7 v0=32,wm=5;Yx Y w2=.29,ts=1.3;Wm h0(Ul Uf=Xg(N)X xd&&Xg(3)Ju)u=Qs U He(Xg(3)Ju&&nr[u]){v=u;u=Wa,5))]Qr b=Wp+1,c=X8 X b+2>c)Wn l=I b,1+Xg(wm)),q=I N-c,1+Xg(wm)J6 Xg(2))l=zf[u]X Xg(2))q=za[v]U a=b-l,d=c+q;if(a<0||d>N)Wn fj=V{b+1,Qc-4,Wd-5}),fk=I{c-1,Wj+6,U6+5}J6 fk<fj)M ll qG=Wq,qC=Yi[d]W3[c],qK=Wr,qJ=Ym[d]W7[c]U Ve[d-1],i=a?R[a-Ki,j=d==N?N:R[d],f=R[b],t=Hm-1];C jd=qd[i][f]+qd[t][j]+Kb;C sub=Vn[i]+Vn[u]+Vn[t]+Vn[y]H uj=ts/z3;Y qk=0;tk::f3 py;F h=fj;h<=fk;h Jv k=R[h-1],z=R[h];C qS=jd+qd[k][x]+qd[y][z],B0=sub+Vn[k];qw m;Vk=a;V6=b;m.j=c;Vb=d-1;m.v8=S(qS&Yp-S(B0&Yp;Qy=S(qS Xi-S(B0 Xi;V5=(Yi[h]W3[b])*qK-(Ym[h]W7[b])*qG+(Ym[c]W7[h])*qC-(Yi[c]W3[h])*qJ;Y kg=va[Kd&4095]*uj;Y rj=m.v8*Jk-Qy*2.e-6-V5*Ke+kg;if(rj+qa*J0<=qk)B qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;A no=[]Uv{M}U xz=Jo,p,w.zg(p)
,no)X xz==w.qv Ux zq=Jo,p2,w.zg(p2),no)X zq==w.qv Wb q2=Wk+kg-qa*(xz+zq)X q2<=qk||!ql(s,p)||!ql(s,p2))B qk=q2;py={m,h,xz+zq,q2,q2}D!py.hz)M tk::b8(s,w,py)X!Hn)U2 Ye}Zw Drift{Xd h2[32]J;S at=Wv tt=-1;Y pz(Yc,S n,Y f5,S jt,Y vi,Y jg Q v1=0,x0=at++%n;Y7 Uf=Vl],v=Xs(i+1);v1+=h2[x0][u]!=v;h2[x0][u]=v D at<=n)Z 1.;Y v2=(v1+.05*N)/(jt+.05*N)H bq=(N*(1.-exp(-vi*8192*n*.46/N))+.05*N)/(f5+.05*N)H rel=Xx v2/bq,.35,2.5)X tt<0)tt=rel;tt+=.17*(rel-tt)U3 pow(tt,jg);}}tu;Zw Purse{Y c J,p J,ed J,bb J;Zx xy(){X3(pg,N,ed);X3(vq,N,bb);X3(pg,N,c);X3(vq,N,p)Wg tv(){X3(ed,N,pg);X3(bb,N,vq)Wg cl(Yc Wu xq=.05;Y uk=.92;Y kj=.1;F i=1;i<N;i++Uf=K3,v=Vl];C q=Kb H cm=(q&Yp*Xu-(q Vh;Y c5=cm-c[u]-p[v]H d=xq*Xx c5,-z7,z7)H r=.5;c[u]+=r*d+kj*xq*(ed[u]-c[u]);p[v]+=(1.-r)*d+kj*xq*(bb[v]-p[v])Jx y=0;Y7){pg[i]=ed[i]+uk*(c[i]-ed Qf+y*.5;vq[i]=bb[i]+uk*(p[i]-bb Qf+y*.5;}}}vj;Zw h4{Y vk=-0.9926;Z5 cn(Ya,Y rj,Y z9,Y q1,Xz yo,Z5 h5,P qb&w,Y qa E rj+z9<yo-1.78*z7)M A x5=Hf q=qd[x][y]Kw)/z7;};Yf=Uh;Y d0=x5(a-1,b),d1=x5(b-1,c),d2=x5(c-1,a)H h=V{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})H q=(rj+z9)/z7;Y xp=(0.37025)*(1.)+(0.1487)*(q1)+(1.2146)*(1./(z3*z7))+(0.09235)*(Jj z9/z7))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xx V5*Ke/z7,-1.,1.))+(-0.46725)*Q5(q1>=jo))Kz wy=Hf q=Vn[x]Kw)/z7;}H p0=wy(a-1,a),p1=wy(b-1,b),p2=wy(c-1,c);xp+=(1.4348)*(V{p0,p1,p2}));xp-=(0.273175)+.9926;Z5 tw=xp>=vk;vk=Xx vk+.0022*(tw-(.72*(.45+q1))*h5),-6.,2.)U3 tw;}}f6;Zw rn{Q7 je=8;S at J,yp=0,n=0,ve J;qc wx;qb f7;Zx jq(S u E u>=0&&at[u]!=yp)at[u]=yp,ve K1=u Wg cp(V7&r){++yp;n=0;jq(xd&&!(je&Jw?Qs:Xg(N))U us=I N,je&1?8:je&2?55:20)X je&4 Q l=Xx Yn[ve[0]]-Xg(us),0,N-us)T j=l;j<l+us;j++)jq(R[j])U3;}Qe;n<us&&t<n;t++Uf=ve[t],a=Wp,v=Xs(a+1)X je&8){jq(v);jq(Xs(a-1));}Qh<3;j++E K2 Q y=pe[24*u+Xg(I 6,K2))]X0;jq(Xs(Yn[y]-1))D v>=0&&nr[v])jq(Wa,6))])D Xt Q y=X7[Xg(Xt)]X y>=0)jq(Xs(Yn[y]-1));}}}Z5 km(V7&r,Qx Uf=ve[Xg(n)],i=Wp+1,j;if(i<N&&nr[Vl]]&&Xg(2)Q v=Vl];j=i;i=Yn[Wa,7))]]+1 Wc{S He(Xt&&Xg(6)Ju)v=X7[Xg(Xt)U9 j=X8 D i==j||i==j+1)M Z5 q9=Xg(2)U j7=Xg(2)?1:Xg(2)?1+Xg(5):q9?za[R[j]]:zf[K3]X i<j){Vk=q9?i:V 0,i-j7);V6=q9?j:i;Vb=(q9?I j+j7,N):j)-1 Wc{Vk=j;V6=q9?I i-1,j+j7):V j+1,i-j7);Vb=i-1 D V6==Vk||V6>Vb)M xl(Vd;Ye}S fv(Ul,Y z5){cp(s,r)U tx=je&16?256:je&64?4096:1024;S wn=0,p3=0;wx=s;f7=w;A jh=[&](){Z s.qD()-qa*Hn-(qf-1.)*Wi*qu;}H Q2=jh()H k6=zt;Z8<tx;++k E!(k&255)&&Xf>z5)Y5 Y t=(je&128?.95:je&256?2.85:1.78)/z3;t*=V.12,1.-Y(k)/tx);qw m X!km(s,r,m)Ux zg=J0 H xe=Wk H jz=xe+va[Kd&4095]*t X!(je&512))jz+=z4.jd(Vd X jz+zg*qa<=-(je&1024?.6:.28)*z7||!ql(Vd Ux d=Jo,m,zg,[]Uv{M}J6 d==w.qv)B if(jz>d*qa E vs.m6(s,m,jz-qa*d))B un(s,w,m,d)Wc{zt=t*vc;qy=vb X!zv(s,w,m,jz,Ur,qy))B}++wn;Ht X!Hn)qp(s)H q=jh(J6 q>Q2){wx=s;f7=w;p3=wn;Q2=q;}Y9!(je&2048)||!wn){s=wx;w=f7 Wc p3=wn;zt=k6;if(p3){Ht;}Z!!p3;}}j3;Xe ty=.5;Xh cq(Z4,RNG&zj,Y z5,Y w1=Un,Y mu0=Hi E w1>.5&&N>=50)jl(Un/V Un,jr+s.G));T0_=__builtin_ia32_rdtsc();vj.xy();z4.xu()H vl=.12;X2 ee=0.11,tz=1,t1=0.982,CH=0.059,h6=.058;Yu ym=1,kh=4,uh=6;X2 cr=1.82,w3=.35,h7=0.747;gm=2;gn=.6;Y qq=1./v7;x8=29000/(qq*100+J5);U8){xc[i]Yv Z0++j)jh[Vq=S(x8*(qq*sv(K4-J5*rv(K4));}x8*=qu;X2 ef=0.874,my=1.4,rho=.27,ct=.05;Y tt=-1;S uw J;Y7)uw[Vl]]=Xs(i+1)U t2=8;Yu eg=256;br=1.18;vx=1;gs=7;bt=5;if(N>=50)for(Y&d:y6 Wu u=(Vp(1048576)+.5)/1048576.;d=-log(-log(u));}y7=.82;m2=.34;m3=.7;z7=Ut;vb=
12;vc=1.63;bv=30;m5=5;jo=.039;X2 cu=0.76,eh=1,f8=1.5;Yu mg=8;y8=.30;vd=3;X2 ei=2.52;nn=m5;if(nn&&N>=50)zo()H qs=0;X2 h8=ei*1.875,dd=.018;Yu ej=7;um=4;ps=6;mv=4;mw=hf;Z7<4096;Uw va[i]=-log((i+.5)/4096.);gb=13;ph=4;ms=2;hf=6;mt=6;gc=1.5;yy=.06;gg=.05 Jy t3=N>=20,qz=w1>0.5;if(qz){Xt=qg.qj=0;Yz(za,N,1);Yz(zf,N,1)Jx z2=0.001+38.0*I 0.01,Wh)H T0=t3?z2*(qz?0.38:0.135):w1*u7(s,zj,1)H h9=t3?z2*0.055:T0*1e-4;Y z3=Un/T0,sa=Hi;long zn=Wv q8=Xf X w1>.5)q8-=ty/(1-ty)*(z5-q8)H cv=Un/V 1e-9,z5-q8);U2 long zm=0,q5=0;qb xs;qc ek;Y t4=Yj;S em=0 Zg P A&jb:xt)em+=S(jb Y6);P C qe=N<50?0u:(4*em<N?6:13);Yu fq=15-ym;if(qe)mr(qe),uq(s);R.reserve(N+16);Z5 j4=W9&&Wi<=qP;if(j4){Yz(xs.zi,N,4);xs.xu(s);xs.z8=true;W6 if(Qc||Wj!=Ug)xs.z8=Zo}Y p4=Un;S zp=0;X2 en=(W9)?jw(s):Hi;Y qa=Hi,qf=Un;A j5=[&](){j4=Zo if(!Wo)Z;A p=v6(R)X zw(p)&&js(p)<=qP)s.xu(p);Yr s=jc;Wo=0;U2}U p5=0,sb=0,eo=Wv v3=.625;Y wo=.385;constexpr Y se=.92,t5=1.1,t6=.28;constexpr S f9=15;RNG yq(zj.s^0xd6b88aa9476ULL);O tk ba;RNG t7(zj.s^0xabb195c18ULL)Zg;;q5++E(q5&255)Ju Wu t=Xf;np=1+vd+S(q5>>10)X t>z5)Y5 Y q1=(t-q8)*cv;qs=q1;vb=q1<.44?12:12;t2=q1<.42?10:11;ms=3+(q1<.45?-1:1)*1;if(j4&&q1>=wo&&q1<.956&&!(q5&16383)){wo+=.25;vl=q1;vj.tv();ch(s,xs,qe);zu.x0();vj.xy();t4=-1e20;A t8=[](A jb Q ke J;Yz(ke,N,-1);Y7)if(jb[i]>=0)ke[jb[i]]=i;X3(ke,N,jb);};t8(uw);Z8<I f9,tu.at)Vv t8(tu.h2[k])D j4&&q1>=vl){vl=q1+.052;if(q1>=.12&&q1<.959)z4.jm(s,q1);Yr z4.zh=0.;uq(s)D j4&&j3.je&&q1>(j3.je&4096?.58:.12)&&q1<.958&&!(q5&(j3.je&8192?4095:j3.je&16384?32767:16383))){zm+=j3.fv(s,xs,yq,z3,Ur,z5)D j4&&q1>=w2&&!(q5&(v0-1)))Qh<V 1,256/v0);j++)zm+=h0(s,xs,zj,z3,Ur)X j4&&ba.ym&&q1>=ba.q8&&q1<.982&&!(q5&(ba.g9-1))&&ba.eb(s,xs,t7,z3,Ur))++zm;if(W9&&q1>=.08+xm.w0*.15)xm.jm(s)X W9&&!(q5&16383))vt.pz(s,q1)X W9 E!fm.n&&q1>=fm.qr){vj.tv();jl(Wh);ju(H4);vj.xy();}fm.d9(s,q1)D W9&&q1>=v3&&q1<.975&&!Jp){v3+=.085;qc b=jc;Y f=kd;fm.ut(b,z5,V 0,fm.n-960)J6 kd>f+1e-12&&kd-s.qD()+qa*Wo>(qf-1)*(jc.zb-Wi)*qu){s=jc;s.We X j4){Wo=0;xs.xu(s);}}Y9 N>=20&&(q5&16383)Ju E!q5||(q5&Xq==0)jj(s);k5(s)D qe E q1>=.03 E!(q5&4095))vj.cl(s)D K5)j9(s,zj)X qz&&(q5&4095)Ju Wu f=s.qD()-qa*Wo;if(f>t4){ek=s;t4=f D(q5&(zu.xw?32767:Xq)Ju E zu.xw&&Xt==16 E!(p5%8))qg.qj=12+eo++%4;X1!(p5%2))qg.qj=6+sb++%6;Yr qg.qj=p5/2%6;}p5++;qg.d9(ek,t4);zu.x0();t4=Yj;}Y9(q5&511)Ju Uf=U5 q5>>8)%N);mm(s,u);mm(s,(u+1)%N);ul(s,u);ul(s,(u+1)%N);mp(u,qe);mp((u+1)%N,qe)D qz)qf=Un+w3*en*V Hi,Un-q1/h7);X1 mu0>Hi)qf=Un+mu0*V Hi,Un-1.2*q1)D j4 Wu u=q1/t1;if(u>=Un)j5();Yr{if(q5&&!Wo)++zp;if(q5&&K5){p4=Xx p4*exp(.10*(CH*.18-zp/32.0)),.04,4.0);zp=0 X!xs.z8&&(q5 X0)Ju)xs.nj(s);}qa=z2*.075*.25*p4*pow(2.0/.075,u*u);}Y9 t3&&q5&&K5 Wu sg=(zm-zn)/8192.0;Y ep=qe&&qz?h6:0.01;Y vi=cr*(qe?1.2:Un)*(qz?0.019:0.003)*pow(ep,q1*(1+ee*(1-q1))*tz)U p6=0;Y7 Q&h=uw[Vl]],v=Xs(i+1);p6+=h!=v;h=v Jx f5=N*(1-exp(-my*vi*8192/N))H v2=p6/(f5+.02)X W9){v2*=vt.uu;if(q1>=t6)v2*=t5*tu.pz(s,f9,f5,p6,vi,se)D tt<0)tt=v2;tt+=(v2-tt)*rho;Y xq=Xx-ct*log(.025+ef*tt+(1-ef)*sg/(vi+1e-6)),-.06,.06);sa=Xx sa+xq,-1.8,Un);zn=zm;}z3=Un/(T0*pow(h9/T0,q1)*exp(sa));}zt=vc/z3;qw m;Y zl=-1;if(qe&&q5%eg==0 E!m1(Qi,z3,qf,j4?qa:0,zl))B}X1 qe&&(zj.s>>60)<(C)ym E!((zj.s&7)?gp(Qi,kh,uh):r8(Qi,kh,uh)))B}X1 qe&&U5 zj.s>>60))<ym+fq E Uv(zj.s>>48&15)<t2 E!fan(Qi,z3,Ur*I 10,Wo),zl))B}X1!gl(Qi))B}X1!km(Qi,qe)Wb d=Wk X j4){d+=z4.jd(Vd U k6=xs.zg(m)H z9=Je;A t9=[&]Q5 yo E V8||qs<dd)Z;Y ux=
z9*(ei+qs*qs*h8)X qs>=jo+.01&&d+ux<=yo&&U5 zj.s>>34)&15)<mg E d+ux+f8*z7<=yo&&d+z9+1.78*z7<=yo)Z;A x5=[&]Yw E a<0||b>=N)Z 0.;S Ve[b];Zk e=qd[x][y]U3 Wy-(e&Yp*Xu+(e Vh;}H c2=V{x5(Vk-1,V6),x5(Vb,Vk),x5(V6-1,Uh)});ux=eh*ux+cu*c2 D f6.cn(s,m,d,z9,qs,z3,qf,yo,d+ux>yo,xs,qa)&&ql(Vd){qy=qs>=jo?vb:0;Z5 ok_=zv(s,xs,m,d+z9,Ur,qy);TK(4)if(ok_){Ht;++zm X!Wo)U2}}}X d+z9+qa*k6<=0){t9(0);B}A xx=Xa x){Z d+z9<=qa*x;}U q2=xs.xe(s,m,k6,xx)X q2==qb::qv||xx(q2)E!V8&&qs>=dd Q z0=R[Vk],z1=R[V6]U pay=xs.z8?0:xs.qo[Vk]*xs.qt(z0,Vk+Uh-V6)+xs.qo[V6]*xs.qt(z1,Vk);t9(qa*(pay-k6));}B}if(vs.m6(s,m,d+z9-qa*q2))B if(!(V8==2?ui(Vd:V8?xv(Vd:ql(Vd)E!V8&&S(zj.s>>50&15)<ej&&hg(s,m,xs,z9,Ur,zj)){zm++X!Wo)U2}B Y9!V8){Z5 er=Zo if(qs>=jo&&qs<=.953&&d<qa*q2){qy=vb;er=zv(s,xs,m,qa*q2,Ur,qy)D!er)un(s,xs,m,q2)Wc{kb(Vd;xs.jm(s,m,q2);}Ht Wc{if(d<0&&d+(Je)<=0)B if(!pn(Vd)B kb(Vd;}zm++X!Wo&&(d>0||j4||qf!=Un)&&Wi<=qP)U2}vj.tv();j5();U2 xd=0;}O Vg uy Q6;Xn j6=0;Q4 df Yw E a<0||b<0||a>=N||b>=N||!j6)Z Hi;Z I Un,Y(uy[a][b])/j6);}LX Xh fa(Z4,Y){U2}Xh fn(qc&xf,Wf&vu){qc xg;xg.xu(vu);Z5 fb=xf.zb>qP?xg.zb<xf.zb:xg.zb<=qP&&xg.qD()>xf.qD()+1e-12;if(fb&&zw(vu)){xf=std::move(xg);qp(xf);}}HX AI VF si(Uy s){VF a[4];Z7<4;Uw a[i]=Yh(s[2*i],s[Jb{0,8,1,9,4,12,5,13})+Yh(s[2*i],s[Jb{2,10,3,11,6,14,7,15});Z7<2;Uw a[i]=Yh(a[2*i],a[Jb{0,1,8,9,4,5,12,13})+Yh(a[2*i],a[Jb{2,3,10,11,6,7,14,15})U3 Yh(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yh(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zx bc(L*o,Xb*t,Yu*ix,S n){Z7<n;i+=8)*Yk(o+i)=(VF)q7(t,*(Q8*)(ix+i));}AI VF sj(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yt(t+200.5f,VI)-200;VF r=(t-Yt(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sm(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Yt((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI L hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI L hm(VF s){L x=s[0]T i=1;i<8;Uw x=V x,s[i])U3 x;}Zw xo{L et=50;Q7 qH=511;Qa W Xj Xj,qF Xj Xj,vm Xj,es Xj,el Xj,fo Xj,qQ[512*J9;L*al,*be,*g,*z6,*tm;Uz dh;S KS=0,K=0;Yl)S ra Xj,ca Xj H fc J,eu J,xr=10,kf=1,zs J,ro J,qM[Hk,qJ[Hk,mu=1,cw=0,t0=Ji ew=0,qj J,k0=-1;Yq>in[Hk,vp[Hk;Zw sn{S a,b;Uz f,h;};Zl<sn>pr;Uz ex,ey;S fd[Hk;Zx fe(Yu*p){qM[0]=0 Xk)qM[Vc=qM[k]+qR[Us];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Vc+x6[Us]Wg bd(Y b){xr=b;Uu(W,0,Vx W);Xb c=xr*.01,d=-J5*xr/kf;Y7){Qa x Xj T j=0;j<512;j++)x[j]=-80;F Zp x[j]=c*K7)-b;F Z0 j+=8)*Yk(W[i]+j)=sj(*Yk(x+j))T j=N;j<512;j++)W[Vq=0;W[i][i]=0;}Z7<512;Uw Qh<512;j++)qF[j][i]=W[Vq;nh=0 Wg bg(Y qn Wu u=100*qn;F Zp fc[j]*=kf/u;kf=u Wg q8(Y qn){kf=100*qn;Z8<=N Vv in[k]Ui,vp[k]Ui Uo in[Qg].Z3 j),vp[Jn+1].Z3 j);Yq>fr;K=0 Xk){Vy)fr.Z3 Zt)T Uj E fr.Xr)Zt=K++;Yr Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(KS)*(N+1);dh.Xw 5*z+16,0);L*p=dh.Vj;p+=(-Qu)p/4)&7;al=p;be=al+z;g=be+z;z6=g+z;tm=z6+z;fd[0]Yv Zp fd[j+1]=fd[j]+(Jn-Qg+8)/8*8;ex.Xw fd[N]+8,0);ey=ex;pr.clear(Vt a++)F b:xt[a])if(hi[a]>=lo[b])pr.Z3{a,b,Uz((hi[a]-lo[a]+8)/8*8,1),Uz((hi[b]-lo[b]+8)/8*8,1)});Yz(fc,N,0.);Yz(zs,N,1.);k0=-1;}L at(Jh,S j)Q9 al[k*KS+Uc*be[k*KS+Uc Wg ez(){X2 u=mu*qu/kf;Xe pt[508],pq[508];pt[0]=pq[0]=0 Xk)pt[Vc=pt[k]+qM[k],pq[Vc=pq[k]+qJ[Vc;fill(ey.Zz,ey.Up,0.f)Kz jd=Xa j,P Uz&v){L*x=&ey[fd[j]]V3 Zr<v Y6;i Jz a;Zy&a,&v[i],Jw;a=sm(a);VF b;Zy&b,x+i,Jw;b+=a;Zy x+i,&b,Jw;}}Zg A&e:pr)jd(e.a,e.f),jd(e.b,e
.h)Uo{S l=Qg,h=Jn+1;ro[j]=u*(Ja*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);eu[j]=fc[j];Xb*x=&ey[fd[j]];L*y=tm+Zt;Yd=l;k<h Vv y[k*KS]=x[k-l];}Qa a0 Xj,a1 Xj,a2 Xj;Yz(a0,512,-1e30f);Yz(a1,512,0.f);Yz(a2,512,0.f);cw=0 Xk){Vy)a0[Uc=-1e30f,a1[Uc=a2[Zt]Yv Uj)if(Kj>1e-3)a0[Uc=xr*(ro[j]+fc[j]),a1[Uc=xr*u*Ja,a2[Uc=xr*u*qR[j]X k<=k0)B Xb t=qM[k],q=qJ[Vc;VF x=VF{}-1e30f,*b=Yk(z6+U0*m=Yk(tm+k*KS)Jc w=(Yk a0)[i]-(Yk a1)[i]*t-(Yk a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}L c=hm(x);cw+=c Jc y=b[i]-c;b[i]=sj(y<-et?VF{}-et:y);}}}Zx jb(S r){bc(qQ+r*KS,qF[ra[r]],ca,K)Wg rp(S c){Qa t Xj;bc(t,W[ca[c]],ra,K)T Vs++)qQ[r*KS+c]=t[r]Jx cx(X2*l,Y*gr){++ew;Y z=cw;Yu n=K/8,s0=V k0,0)T Z0 j Jz x;Jq x[i]=j+i<N?L(xr*(l[j+i]-eu[j+i])):0.f;*Yk(el+j)=sj(x);}Uu(es,0,Vx es);Yz(ra,512,qH);Yz(ca,512,qH)Uo if(Qg<=s0&&Jn>=s0)es[Uc=el[j],Kf=Kg=j;F Vs++)jb(r);Yd=s0;k<N Vv{VF*Hv*G=Yk(g+U0*b=Yk(z6+U0*e=Yk es,s{}X k>s0||k0<0 E k>s0)V4:in[k])es[Uc=el[j];Xp)G[i]=b[i]*e[i]D k==s0){Xp)s+=Hq=k0<0?G[i]:(Yk vm)[i]Wc{Vy)Hy+Zt*KS,0,K*4)T Uj)Kf=j,jb(Zt);Uy qK=Yk(al+(k-1)*KS)T Vs Jz v[8]={};Xb*m=qQ+r*KS;Xp,m Jz p=qK[i];v[0]+=*Yk m*p;v[1]+=V1+W4[2]+=V1+2*W4[3]+=V1+3*W4[4]+=V1+4*W4[5]+=V1+5*W4[6]+=V1+6*W4[7]+=V1+7*KS)*p;}s+=qS[r/8]=si(v)*G[r/8];}Vy)K9)T Uj)Kg=j,rp(Zt);}L t=hs(s);z+=log(t);t=1/t;Xp)Hq*=t;}F c=0;c<K;c++)be[(Ug)*KS+c]=ra[c]!=qH;Yd=Ug;k>s0;k--){V4:in[k])K9)T j:vp[k])Kg=j,rp(Zt);Qa buf Xj;VF*qS=Yk(be+(k-1)*KS),*x=Yk(be+U0*G=Yk(g+U0*y=Yk buf,s{};Xp)y[i]=x[i]*G[i],Hq=VF{}T Vs Jz b=y[r/8]X hs(b)Ju)B VF c[8]T q=0;q<8;q++)c[q]=VF{}+b[q];Xb*m=qQ+r*KS;Xp,m+=8)Hq+=*Yk m*c[0]+V1+Kk[1]+V1+2*Kk[2]+V1+3*Kk[3]+V1+4*Kk[4]+V1+5*Kk[5]+V1+6*Kk[6]+V1+7*Kk[7];}Xp)s+=Hq;L t=1/hs(s);Xp)Hq*=t;V4:in[k])Hy+Zt*KS,0,K*4)T j:vp[k])Kf=j,jb(Zt);}Uu(fo,0,Vx fo)Uo gr[j]=Kj>1e-3?-Kj:0,z-=xr*(Kj>1e-3?Kj*l[j]:0);Yd=s0;k<=N;k++E k>s0)Vy)gr[j]+=fo[Uc,fo[Uc=0;if(k==N)Y5 VF*Hv*b=Yk(be+U0*v=Yk fo,s{};Xp)s+=Hq*b[i];L t=1/hs(s);Xp)b[i]*=t;if(k>k0)Xp)v[i]+=Hq*b[i];}Z z/xr;}Q7 qL=12;Y sH[qL]J,yH[qL]J,rH[qL]U nh=Wv ut(S ff,Y so Wu gr J,d J,l2 J,g2 J,f=cx(fc,gr),c5=0;A e0=[&](X2*a,X2*b Wu s Yv Zp s+=a[j]*b[j]U3 s;}T it=0;;it++){c5 Yv Zp c5+=fabs(gr[j]J6 c5<so||it>=ff)Y5 Y aa[qL]U m=I nh,qL);X3(gr,N,d)T t=1;t<=m;t Jv h=(nh-t)%qL;aa[h]=e0(sH[h],d)*rH[h]Uo d[j]-=aa[h]*yH[h][j]Jx c=.5/xr;if(m Q h=(nh-1)%qL;c=1/(rH[h]*e0(yH[h],yH[h]));}F Zp d[j]*=c;F t=m;t;t--Q h=(nh-t)%qL;Y b=e0(yH[h],d)*rH[h]Uo d[j]+=(aa[h]-b)*sH[h][j]Jx gd=e0(gr,d),mx Yv Zp mx=V mx,fabs(d[j])J6 gd<=0 E!nh)Y5 nh=0;B}Y st=Jj 10/xr/mx),f2=Ji tr=0 Zg;tr<8;tr++,st*=.35){F Zp l2[j]=fc[j]-st*d[j];f2=cx(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))break D tr==8 E!nh)Y5 nh=0;B}S h=nh%qL;F Zp sH[h][j]=l2[j]-fc[j],yH[h][j]=g2[j]-gr[j]H sy=e0(sH[h],yH[h]J6 sy>1e-12)rH[h]=1/sy,nh++;X3(l2,N,fc);X3(g2,N,gr);f=f2;}cx(fc,gr)U3 c5 Wg fg(L kj){J8 c[J9,d[J9 Uo{L*x=&ex[fd[j]];Xb*a=al+Zt,*b=be+Zt;Yd=Qg;k<=Jn Vv x[k-Qg]=k>k0?a[k*KS]*b[k*KS]:0;}Ho&e:pr){Yu a=e.a,b=e.b;if(zs[b]<=1e-3)B Yu la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xb da=1-zs[a]X zs[a]<=1e-3){fill(e.h.Zz,e.h.Up,1.f);B}L t=0,u=0,q=da,v=da;Xb*ma=&ex[fd[a]],*mb=&ex[fd[b]];Z8<=hb-lb Vv t+=c[k]=mb[k]/e.h[k];Z8<=ha-la Vv q+=d[k]=ma[k]/e.f[k];Xb ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--E k<=ha){L&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kj D k>=lb&&k<=hb)u+=c[k-lb];}Yd=I la,lb);k<=hb;k++E k>=lb){L&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kj D k>=la&&k<=ha)v+=d[k-la];}}}Zx yr(Y kj){
Xe o J,p J;Qa a1 Xj={},a2 Xj={}Xk){Vy)a1[Uc=a2[Zt]Yv Uj)a1[Uc=Ja,a2[Uc=qR[j];o[k]=Us=0;if(k<=k0)B VF x{},y{},*Hv*qP=Yk(be+k*KS)Jc w=Hq*qP[i];x+=w*(Yk a1)[i];y+=w*(Yk a2)[i];}Us=hs(x);o[k]=hs(y)Jx t=k0<0?0:t0;Yd=k0+1;k<=N Vv{qM[k]+=(t-qM[k])*kj;if(k<N)t+=o[k];}t=0;Yd=Ug;k>k0;k--){t+=Us;qJ[k]+=(t-qJ[k])*kj;}}Y dj(S qC,S ff,Y so,L kj Wu e Yv r=0;r<=qC;r++){ez();e=ut(ff,so)X r<qC)fg(kj),yr(.8);}Z e;}Hl sp{Kl>Zw St{Zm b[WN];L v,c6,qf;S zn;};Yx L NO=-1e30f;Qa nt Xj,Oc Xj,BT[64][256],LS[513*J9 U LK=0;C Ws P8[256][8];Xb*LP[513];Uz dk;L mb[513];Zl<Zl<C>>uw;Uz cs,z6;Zl<C>ci,f7,hk;Uz sk,p7;Zl<array<L,1>>dum;Y occ=.8;L eps=1e-4,wbe=1,e4=1;ll bh=0,e5=0,sq=0,e6=0,rq=Wv qk=-1,dm=0;Yq>dn,x9;Y vn=-1;Y jv=0,rs=0,rw=1e-9;S xn=80,RR=1,RS=5;Y RQ=0;Zl<Ws>bk;Y RT=3,j4=.3,kj=.6;Uz e7,rt;Qa L1 Xj Xj,L2 Xj Xj;Zx xu(){ftz()T m=0;m<256;m Jv n=0;Jq if(m>>i&1)P8[m]K1=i Zg;n<8;)P8[m]K1=0;}}Zx v4(P xo&G,S zz){Yu KS=G.KS;e7.Xc(Zn(KS)*(N+2)+8);rt.Xc(e7 Y6);J8 y[J9,z[J9 Uo{S l=V Qg,zz-1),h=Jn+1;if(l>=h)B L s=Ji n=0;Yd=h;k>l;k--E k<h)s+=G.at(k,j);L q=I 1.f,V 0.f,s));y[n]=V q,eps);z K1=V 1-q,eps);}Z7<n;i Jz a;Zy&a,y+Hg);Zy y+i,&a,Jw;Zy&a,z+Hg);Zy z+i,&a,Jw;}Xp)e7[(h-i)*KS+G.Uc=y[i],rt[(h-i)*KS+G.Uc=z[i];}}Kl>OX Zx fv(xo&G,S W){Yu K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Kx.mu;uw.Xw N,{}J6 W>9999){Ho*v:{&cs,&sk,&p7}Km(10*W)Zg A*v:{&ci,&hk}Km(10*W);}v4(G,0);{Xb c=G.xr*.01,d=-J5*G.xr/G.kf;Y7)F Zp L2[j][i]=L1[Vq=c*K7)-L(G.xr);}Q3<Qb>>ja,nx;if(W>9999)Ho*v:{&ja,&nx}Km(5*W);ja.Xw 1,Qb>{});L qf Yv Zp qf+=Ja;ja[0].qf=qf;ja[0].zn=K;Yl)S ag[J9,ca[J9;Yz(ag,520,Kh);Yz(ca,520,Kh)H x5=.2,q4=30;L e8=0;Z7<512;Uw L1[Kh][i]=L2[Kh][i]=0;Yz(LS+K*LK,K,0.f)H t0=jv>0?Xf:0,dq=0;ll ds=bh;bk.Xw N+1,0)X xn)Yd=0,l=N;k+2<N Vv if(RQ>0?(Ug-k<=RQ*l&&l-(Ug-k)>=5)||l-(Ug-k)>=xn:(k+1)%xn==0)bk[k]=1,l=Ug-k;O Zm pm Xj[WN];Zm qL[WN];Z5 pc Xj;Zw MQ{L sc;C id;};Zl<MQ>mq Xk){V4:G.vp[k])if(ag[G.Uc==j)ag[G.Hz r=G.Zt;ag[r]=j;Qa t Xj;bc(t,L2[j],ca,K)T c=0;c<K;c++)LS[c*LK+r]=t[c];}F Xm)qL[w]Yv j:G.vp[Vc)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xb Ts=G.qM[Vc;P Zn n=ja Y6;L fh=0;{S c=0 Qj<n;q+=1+n/64)fh+=ja[q].qf,c++;fh/=c D jv>0&&k>40&&!(k&7)&&bh>ds Wu now=Xf,wz=(now-t0-dq)/(bh-ds),xz=jv-now;F i=k;i<N;Uw if(bk[i])xz-=rs/rw*(N-i-1);W=I 45000.,V 3000.,xz/(N-k)/V wz,1e-9)));}L e9=0,bi=0,dl Xj;Xb*be=G.be+k*G.KS,*Ky T Vs Jv j=ag[r];pc[r]=Zo if(j==Kh){nt[r]=NO;Oc[r]=dl[r]=0;B}L w=ly[r]-e4*L(G.xr*(G.fc[j]+G.ro[j]));dl[r]=ln[r]-w;e9+=w;Oc[r]=cc*qR[j];bi=V bi,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Ja*Ts-L(qR[j])*Ja+qR[j]*fh)T Xm)pm[r][w]Yv p:ks[j])if(hi[p]>=k E lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=true;Yr nt[r]=NO;}}F g=0;g<n32;g++){L*t=BT[g];t[0]Yv m=1;m<256;m Jv l=Vm(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z6.Xc(n);Yz(mb,K+1,NO);mq Ui;e5+=n Qj<n;q++){Kq[q];P C Ws*y=(P C Ws*)s.b;L Ks,d Yv g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];L x=s.v+e9+((a+b)+(c+d))-cc*(s.c6-Ts)*s.qf,dp=fh-s.qf;Zm m Yv Xm)m|=qL[Js __builtin_expect(m!=0,0)Q nd=0,r Yv Xm){Zm z=qL[Js z)nd+=__builtin_popcountll(z),r=w*64+Vz(z);}z6[q]=NO;if(nd==1)mq.Z3{x+nt[r]+LS[s.zn*LK+r]+dp*Oc[r],C(q<<9|r)});B}z6[q]=x;x+=V 0.f,dp*bi)X x>mb[s.zn])mb[s.zn]=x;}L Q2=NO,mk[513]T c=0;c<=K;c++E mb[c]<=NO)B VF x=VF{}+NO;Hh*nz=(Uy)nt;H0+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q2=V Q2,mb[c]+mk[c]);}Ho&x:mq)Q2=V Q2,x.sc);X2 zs=W/(1-x5);Zn xq=max<Zn>(1,n/min<Zn>(2000
,max<Zn>(200,W/16)));L f9=-1e20f;if(Q2<=-1e25f){qk=-1;Z;}A fi=[&]Qu q,L th,L*os,C*oi)AL{Kq[q];Xb bs=z6[q],dp=fh-s.qf,tp=bs+V 0.f,dp*bi);Xb*p=LP[s.zn]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uy)p+dp*((Uy)p)[1];VI sl=((Q8*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(P VX*)s.b;wd=Yh(bb,ix)Wc Jq wd[i]=((Yu*)s.b)[ix[i]]U m=wg((VI)(sc>th))&~wg(wd<<(31-(sl&31)));VB pb;Zy&pb,P8[m],8);VI pv=Yt(pb,VI);VF a=Yh(sc,pv);VI b=Yh(sl|S(q<<9),pv);Zy os+o,&a,Jw;Zy oi+o,&b,Jw;o+=__builtin_popcount(m);}Z o;}T att=0;;att++,q4*=2){Xb wp=n*20<zs||att>4?-1e20f:Q2-q4;dk.Xc(Zn(K+1)*(K+16)*3+64);L*lp=dk.Vj;lp+=(-Qu)lp/4)&7;F c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xb mc=wp-mb[c];Zw E2{L k;S r;}e[J9 U m=0;Hh*nz=(Uy)nt;if(mk[c]>mc)H0+nz[i]T z=wg((VI)(y>V mc,-1e25f)));z;z&=z-1 Q r=Vm(z);e[m++]={y[r],i*8+r};}Y9 m>24)sort(e,e+m,[](P E2&a,P E2&b){Z a.k>b.k;});Yr F a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}F a=0;a<m;a+=8,lp+=24)Jq{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jq lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 D n*20<zs){q4=60;Y5}p7 Ui;J8 os[1024];O C oi[1024]V3 q=xq/2;q<n;q+=xq E z6[q]<=NO Ux m=fi(q,wp,os,oi);Z7<m;Uw p7.Z3 os Qf;}for(Zn q=xq/2;q<mq Y6;q+=xq)if(mq[q].sc>wp)p7.Z3 mq[q].sc);Zn rk=zs/xq;if(p7 Y6>rk+1){Ql+rk,Vu;f9=p7[rk];q4=V 4.,1.3*(Q2-f9)+1);break D wp<=-1e19f){q4=60;Y5}}P Zn su=2*Zn(zs)+64*(K+16)+1024;if(cs Y6<su)cs.Xc(su),ci.Xc(su);Zn nc=0;A ys=[&]Qu to){p7.Xw cs.Zz,cs.Zz+nc);Ql+to,Vu;f9=p7[to];Zn m=0 V3 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>f9;}nc=m;}Qj<n;q++E z6[q]>NO)nc+=fi(q,f9,&cs[nc],&ci[nc]J6 J4);}Ho&x:mq)if(x.sc>f9){cs[nc]=x.sc;ci[nc++]=x.id;if(J4)D nc>1.25*zs+64)ys(zs);e6+=nc X!nc){qk=-1;Z Qr lg=8;X9(1u<<lg)<nc*2)lg++;f7.Xw 1u<<lg,0);nx.Xc(nc);hk.Xc(nc);sk.Xc(nc);C m=0;Xb fd=e8;L mx=NO V3 c=0;c<nc;c++){P C id=ci[c],r=id&511;Kq[id>>9];Yu j=ag[r]X pc[r]){Zm z Yv Xm)z|=pm[r][Js z)B}Qb>&t=nx[m]T Xm)t.b[w]=(s.b[w]|(r>>6==C(w)?1ull<<(r&63):0))&~qL[w];O P Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jt,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;F Xm)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jt;C x=h>>(64-lg),tg=h&255;Xb v=s.v+LS[s.zn*LK+r]-cc*Ja*s.c6-fd;S at=-1 Zg;f7[x];x=(x+1)&((1u<<lg)-1)E(f7[x]&255)!=tg)B C i=(f7[x]>>8)-1;P Qb>&o=nx[i];Z5 e=o.zn==S(r)T Xm)e&=o.b[w]==t.b[w]X e){at=i;Y5}Y9 at>=0){sq++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);B}t.v=v;t.c6=s.c6+qR[j];t.qf=s.qf-Ja;t.zn=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);f7[x]=++m<<8|tg D!m){qk=-1;Z;}x5=.7*x5+.3*I.75,1-Y(m)/nc)X m>1.1*W+64){p7.Xw sk.Zz,sk.Zz+m);Ql+W,Vu;L c=p7[W];C o=0 Zg C Zr<m;Uw if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bh+=m;nx.Xc(m);uw[k].Xw hk.Zz,hk.Zz+m);e8=mx;ja.Ue(nx)T j:G.vp[k])if(ca[G.Uc==j)ca[G.Hz c=G.Zt;ca[c]=j;bc(LS+c*LK,L1[j],ag,K)D bk[k]Wu a=Xf;bj<WN>(G,k,ja);a=Xf-a;dq+=a;rs+=a;rw+=N-k-1;}}cy<WN>(ja);}Kl>Zx bj(xo&G,Jh,Zl<Qb>>&ja){Yu K=G.K;Kx.mu,Ts=G.qM[Vc;Xb*Ky,*be=G.be+k*G.KS;J8 dl Xj U rb Xj;Yz(rb,512,-1)Uo if(Qg<=k&&Jn>k)rb[G.Uc=j;F Vs++)dl[r]=rb[r]<0?0:ln[r]-ly[r]+e4*L(G.xr*(G.fc[rb[r]]+G.ro[rb[r]]));Uz sc(ja Y6);L Q2=NO Qj<ja Y6;q++Kc&s=ja[q];L x=s.v-cc*(s.c6-Ts)*s.qf+wbe*log(be[s.zn]+1e-30f)T e=Ha=s.b[e];b;b&=b-1)x+=dl[e*64+Vz(b)];sc[q]=x;Q2=V Q2,x)Jx ru=0;J8 fo Xj;Uu(fo,0,Vx fo);Uu(G.vm,
0,Vx G.vm);G.t0=0 Qj<ja Y6;q++Wu w=j4*(sc[q]-Q2)X w<-12)B w=exp(w)Kz&s=ja[q];ru+=w;G.vm[s.zn]+=w;G.t0+=w*s.c6;F e=Ha=s.b[e];b;b&=b-1)fo[e*64+Vz(b)]+=w;}F Vs++)G.vm[r]/=ru;G.t0/=ru;Yz(G.zs,N,1.)Uo if(Jn<=k)G.Kj=0;X1 Qg<=k)G.Kj=V 0.,1-fo[G.Uc/ru);G.k0=k;G.nh=Wv dt=G.t0-G.qM[Vc T m=k+1;m<=N;m++)G.qM[m]+=dt*Y(N-m)/(N-k-1.);G.dj(RR,RS,RT,kj);v4(G,k+1);}Kl>Zx cy(Zl<Qb>>&ja){Yq>id(ja Y6)V3 Zr<id Y6;Uw id[i]=i;S kp=min<S>(id Y6,60);X4(id.Zz,id.Zz+kp-1,id.Up,[&]Ys{Z ja[a].v>ja[b].v;});qk=vn=-1;F q=0;q<kp;q++){Yq>r(N);C c=id[q];Yd=N;k--;){C x=uw[k][c];r[k]=x&511;c=x>>9 Jx g=0,e=0,t=0,co=jk Xk E k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x6[r[k]];t+=qR[r[k]]Jx f=(jr+g)/(jr+100.*(Ug))*100*exp(-co*qu-J5*e)X f>vn)vn=f,x9=r,dm=g;if(co<=qP&&f>qk)qk=f,dn=r;}}Zx go(xo&G,S W){G.K<=128?fv<2>(G,W):G.K<=256?fv<4>(G,W):fv<8>(G,W);}};Xe KMX=.3;O xo gd;O sp bm;Wm rc(qc&ja,Y jv Wu sw=ty;ty=0;Yq>p(N);Y7)p[i]=i;sort(p.Zz,p.Up,[]Yw Q x=lo[a]+hi[a],y=lo[b]+hi[b]U3 x<y||(x==y&&a<b);});gd.q8(1/(jr+88.*(Ug))J6 gd.K>(gd.pr.Xr?KMX+.2:KMX)*N)M bm.xu();gd.fe(p.Vj)H Q2=-1;Hs<6;zx++E zx){gd.fe(bm.x9.Vj);gd.k0=-1;Yz(gd.zs,N,1.);gd.bg(1/(jr+bm.dm));}gd.bd(20);gd.dj(zx?3:6,12,8,.6);bm.jv=zx?jv:0;F w=zx?30000:100;;w*=10){bm.go(gd,w)X!bm.x9.Xr||w>3000)break D bm.x9.Xr)Y5 if(bm.qk>Q2){Q2=bm.qk;ja.xu(bm.dn);qp(ja)D(zx&&Q2>0)||Xf>jv)Y5 if(bm.qk<0)gd.mu*=1.5;}bm.uw Ui X Q2>0)ty=sw;Z Q2>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X2 TL=atof(envs("ROUTE_TL","4.75"));RNG zj(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fp();N Wx;L0=zd();qP=zd();Qv.Xc(N);qR.Xc(N);x6.Xc(N);dw.Xc(N);jr=0;Y7){Qv[i]=w4();qR[i]=zd();x6[i]=zd();dw[i]=zd();jr+=Qv[i];jk+=x6[i]*L0+qR[i]*dw[i];}SR.Xw(Zn)N*N,0);{uz()V3 Zr<Qu)N*N;Uw{Zk h=(Zk(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(C Q0 35)*1111+h%1111)|((h Wt)%1001<<17);}}S qQ Wx;xt.Xw N,{});ks.Xw N,{})T e=0;e<qQ;e++Uf Wx-1,v Wx-1;xt[u].Z3 v);ks[v].Z3 u);}lo.Xc(N);hi.Xc(N);Y7){lo[i]Wx-1;hi[i]Wx-1;}qB=jr+100.0*(Ug);qu=Un/Q5)qP;j8();Y7)yu[i]={S(qR Qf,Qq}H wq Yv a=0;a<N;a++Wu m Yv b=0;b<N;b++)m=V m,sv(K0);wq+=m;}v7=V Un,jr+0.7*wq)J7 Ww)Kb=(Jd);c9=.15;u6();jl(Un/v7);zy();Yq>c7=kz([](S,Kn u1(v);}J6 c7.Xr||!zw(c7)){Zl<Ws>nk(N,0);c7 Ui;fs(nk,0,&c7)D!zw(c7))Z 1;qc ja;ja.xu(c7);qp(ja)X N>=2){rc(ja,TL*.5);{S vo=0;U8)vo+=hi[i]-lo[i];zu.xw=vo>.26*N*N&&qQ<2*N;Y vh=N>=150&&vo>.22*N*N&&qQ<3*N?.95:.95;cq(ja,zj,TL*(N<50?.962:vh),.7);ja=Jp?ja:jc;if(N>=50&&!Jp Wu tm=Xf X fm.n)fm.ut(ja,I TL*.985,tm+TL*0.05));}}qc s=Jp?ja:jc;fa(s,TL*0.994)X!Jp&&Xf<TL){s=jc;fa(s,TL);}}TK(0)Z7<7;Uw printf("%.0f ",CT[i]*1e-6);C hs Yv x:jc.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),kd,hs,vs.at)U3 0;}
