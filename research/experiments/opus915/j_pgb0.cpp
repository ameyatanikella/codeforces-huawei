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
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}static unsigned long long CT[10],T0_;
#define TK(i) {auto q_=__builtin_ia32_rdtsc();CT[i]+=q_-T0_;T0_=q_;}
#define Z for(int
#define Y double
#define S int
#define U return
#define T const
#define M static
#define Zg ;for(
#define B continue;
#define L float
#define Zj uint32_t
#define C unsigned
#define Zl vector
#define Zm uint64_t
#define Zn size_t
#define Zo false;
#define X ;if(
#define Zq i=0;i
#define Zr j=0;j<N;j++)
#define Q [505]
#define Zt qj[j]
#define F s.p
#define W auto
#define Zw memcpy(
#define Zx struct
#define Zy begin()
#define Zz void
#define Z0 inline
#define Z1 push_back(
#define Z2 j=0;j<N;
#define Z3 u=0;u<N;u++)
#define Z4 qc&s
#define Z5 bool
#define O U Zo
#define Z7 Z Zq
#define Z8 Z k=0;k
#define J ){S
#define Ya T Z4,T qw&m
#define Yb Z4,T qw&m
#define Yc T Z4
#define Yd Z k
#define Ye U true;
#define Yf S a=m.a,b=m.b,c
#define Yg __builtin_shuffle
#define P ;Z
#define Yi s.PO
#define Yj s.q2
#define Yk -numeric_limits<Y>::infinity()
#define Yl (VF*)
#define Ym s.PP
#define E ){if(
#define Yo Zl<S
#define Yp else
#define Yq T S
#define Yr __builtin_convertvector
#define Ys alignas(32
#define Yt elapsed()
#define Yu =0;Z
#define Yv 524287)
#define Yw a=m.a,b=m.b,c
#define Yx (S a,S b)
#define Yy break;
#define Yz sizeof
#define Y0 ;fill_n
#define I min(
#define Y2 M Z0
#define D ;}if(
#define R ;S
#define V max(
#define Y6 .size()
#define Y7 [&](S
#define Y8 M constexpr
#define Y9 }if(
#define Xa Z7<N;i++
#define Xb resize
#define Xc M Y
#define Xd r.qh
#define Xe M S
#define Xf T L
#define Xg ;Z8<N;k++
#define Xh w=0;w<WN;w++
#define Xi M Zz
#define Xj F[k]
#define Xk Z7<n;i++
#define Xl 131071)
#define Xm empty()
#define Xn [512]
#define Xo s.at
#define Xp qg.qm
#define Xq .001*s.qn
#define H ;Y
#define Xs assign(
#define Xt clamp(
#define Xu s,m)
#define Xv int16_t
#define Xw second
#define Xx Y z4,Y qf,Y
#define Xy &65535
#define Xz >>19)*.000002
#define X0 Yp if(
#define X1 >>17)
#define X2 copy_n
#define X3 m.c
#define X4 Yj[v]
#define X5 while(
#define X6 nth_element
#define X7 short
#define X8 T Y
#define X9 qg.qr[u]
#define Va IN[IP]
#define Vb m.a
#define Vc F[i]
#define Vd k+1]
#define Ve x=F[a],y=F
#define Vf Yz(S)
#define Vg *s.qn-0.002*rv
#define Vh data()
#define Vi s.zp
#define Vj (S)
#define Vk v=0;v<N;
#define Vl template
#define Vm zk.qh
#define Vn >>19)
#define Vo u][v]
#define Vp i][j]
#define Vq Y7 i,S j
#define Vr r=0;r<K;r
#define Vs )P a=0;a<N;
#define Vt p9.end(),greater<L>())
#define Vu m.b
#define Vv zk.qr()
#define Vw m.z9
#define Vx ;k++)
#define Vy Z j:vs[k]
#define Vz __builtin_ctzll
#define V0 Y2 Z5
#define V1 *Yl(m
#define V2 >>32)
#define V3 Zg Zn
#define V4 Z j
#define V5 m.dC
#define V6 Yc,RNG
#define V7 qb::qt
#define V8 Yd=a;k
#define V9 Z7<N;++i
#define Ua {0,1,2,3,4,5,6
#define Ub Zt]
#define Uc qr()
#define Ud N-1
#define Ue )B S
#define Uf swap
#define Ug J u
#define Uh X3+1
#define Ui p[k]
#define Uj .clear()
#define Uk j:in[k]
#define Ul X5 Va>='0'&&Va<='9'
#define Um Z4,qb&w,RNG&r,Xx qa
#define Un Gi+=m.pg;s.Ei+=m.ph
#define Uo 1.0
#define Up __builtin_ctz
#define Uq s.zd+=V5;s.Un;s.k4(
#define Ur qf,qa
#define Us .001+38*I.01,s.qn)
#define Ut memset
#define Uu ;U
#define Uv i++)
#define Uw T VF*
#define Ux Zl<L>
#define Uy k*KS),
#define Uz S((
#define U0 ;}Yp
#define U1 hi[v]
#define U2 Yj[u]
#define U3 qp(s);
#define U4 v:xq[u]
#define U5 ]X v<0)O
#define U6 xz(s,m,1
#define U7 ye[v][Xd(I nr[v]
#define U8 )B Y
#define U9 lo[v]
#define Wa zf(0,Ud)
#define Wb F[i-1]
#define Wc T Yo>
#define Wd s.zd
#define We hi[u]
#define Wf s.qn*.001
#define Wg x=F[p1],y=F[p2
#define Wh M Z5
#define Wi O S
#define Wj T VI
#define Wk P Zr
#define Wl KS)
#define Wm xu.qy
#define Wn Yi[b]-Yi[a]
#define Wo Ym[b]-Ym[a]
#define Wp T Zj qQ=0x1FFFFu;m.pg=Uz n1&qQ
#define Wq char
#define Wr ){Y
#define Ws 0;Y
#define Wt ;}Zz
#define Wu =Vj ze()
#define Wv pl[x]+vt[y]
#define Ww (k+1)*G.KS]
#define Wx Ur,q7-1)){kl.wc
#define Wy Yx{U(a<0||b<0)
#define Wz -Yi
#define W0 >>16
#define W1 (VI)
#define W2 first
#define W3 Z Z3
#define W4 -Ym
#define W5 ;memmove
#define W6 end()
#define W7 qz&&qe
#define W8 Ys)L
#define W9 St<WN
#define Qa lo[u]
#define Qb Z t=0
#define Qc [i])
#define Qd lo[j]
#define Qe V4=0;j
#define Qf s,zk,m
#define Qg Z a=0;a
#define Qh V3 q=0;q
#define Qi J p1=Vb,p2=X3
#define Qj X6(p9.Zy,p9.Zy
#define Qk J Yw=m.j,d=Uh
#define Ql Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qm X1)-Uz o1 X1+(o2 X1+(o3 X1
#define Qn ph+=Uz t X1+(z X1)-Uz l X1
#define Qo S(x8 Qc,Xv(lo Qc,Xv(hi Qc
#define Qp ;}S
#define Qq ps[Xd(xd)]
#define Qr V 0.,p3.xr-tq)-tn-1.e-12
#define Qs (Zn
#define Qt (Zj)
#define Qu qw&m
#define Qw m.ph
#define Qx (IN[IP++]-
#define Qy Vq E i<0||j==N)U 0.;S
#define Qz 1e-12
#define Q0 top
#define Q1 M Zl
#define Q2 Y2 Y
#define Q3 (Y
#define Q4 Q Q
#define Q5 ++J
#define Q6 T{U
#define Q7 u,v)
#define Q8 x8[j]
#define Q9 2*i+1],VI
#define Ja zm>=0?zm:vc[Vv&4095]/z4
#define Jb )X
#define Jc 1ULL<<
#define Jd S k
#define Je 0;S
#define Jf );Qw=Uz n1 X1+(n2 X1+(n3
#define Jg I 1.,
#define Jh w.q0
#define Ji S a,S
#define Jj Vx if(k
#define Jk hi[j]
#define Jl Vb=a;Vu
#define Jm w.xg(s
#define Jn je.p.Xm
#define Jo Z7<8;Uv
#define Jp Wl*p;v
#define Jq y==x||y==x+1
#define Jr Z7<K/8;Uv{VF
#define Js w]&~s.b[w]X
#define Jt 0xD6E8FEB86659FD93ull
#define Ju ==0
#define Jv 32)
#define Jw ;}Y
#define Jx ;T Z5
#define Jy +=8){VF
#define Jz w.zh(m)
#define J0 s.zf(Vb,X3);
#define J1 SR[Qs)a*N+b]
#define J2 Ya J Yw=X3,nb=b-a,nd
#define J3 pg+=Uz t&Xl+(z&Xl)-Uz
#define J4 nc>2*Zn(zu)+256)yu(zu
#define J5 ;W
#define J6 true;
#define J7 Y2 Zz
#define J8 Y8 S
#define J9 Vl<class
#define Ka F[c
#define Kb ){W
#define Kc r.Uc
#define Kd qf*qv
#define Ke ra[Ub
#define Kf ca[Ub
#define Kg xp::qH
#define Kh 1]:N
#define Ki zu[j]
#define Kj Vl<S WN
#define Kk )v->reserve
#define Kl S v){U
#define Km Y qf,Y qa
#define Kn Z8<N;++k
#define Ko ul+(b-a)
#define Kp T W9>&s=jc
#define Kq w=0;w<qS;w++
#define Kr a=0,b=0,c=0
#define Ks 56&15)<pn&&na)u=xy[(
#define Kt &](VI q)AL{VI x=qu(qK
#define Ku Qy x=Vc,y=F[j];C q
#define Kv Uu(Wv-(q&Yv*Xq+(q Xz
#define Kw Xf cc=G.xt*qv/G.ki*G
#define Kx ly=&e0[Ww,*ln=&rj[Ww
#define Ky 520]
#define Kz a,b)
#define K0 [n++]
#define K1 ji[u]
#define K2 i,j)
#define K3 (q5&8191)Ju
#define K4 ++z7){V9 Wr qk=-1e6
#define K5 0;e<WN;e++)for(Zm b
#define K6 v=0;Ul)v=v*10+Qx'0'
#define K7 L(sv(K2)+d*L(rv(K2
#define K8 if(Kf==j)Kf=qH,rh(Zt
#define K9 Uz o1&qQ)+(o2&qQ)+(o3
#define Ha O Vw=2;Jl=b;X3=d-1
#define Hb J3 l&Xl+(h&Xl);m.Qn
#define Hc v;Zw&v,p,Yz v)Uu v;
#define Hd v=va[u][Xd(Jv]Xy;if
#define He i,Jv;a=se(a)*L(occ
#define Hf Uw l=(Uw)(LS+c*LK),
#define Hg 0.0
#define Hh .002
#define Hi copy
#define Hj qw m
#define Hk 506]
#define Hl };Zx
#define Hm F[a
#define Hn w.qy
#define Ho for(W
#define Hp &&Xp>=4
#define Hq A[i]
#define Hr pair<S,S
#define Hs Z z7=0;z7
#define Ht vg.x6(s)
#define Hu Z4,qb&w,T
#define Hv A=Yl(al+Uy
#define Hw *qv,-0.5*z3,2.0*z3
#define Hx i=Ud;i>=0;i--Ug=ua
#define Hy if(Ke==j)Ke=qH,Ut(qQ
#define Hz Ub=Kg;V4:G.in[k]J
#define H0 Z7<n8;Uv{VF y=l[i]
#define H1 [i]-pl[j]:qo[Vp-vt
#define H2 ;Zj l=sr(x,v),h=sr
#define H3 sr(y,v);m.Hb+(h X1
#define H4 s);z2();mo(qe);zq(
Zx RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm Uc{s^=s<<13;s^=s>>7;s^=s<<17;U s Jw uni(){U(Uc>>11)*(Uo/9007199254740992.0)Qp qh(S n){U Vj(((Uc V2*(Zm)Qt n)V2;}};M T Wq*envs(T Wq*k,T Wq*d){T Wq*v=getenv(k)Uu v?v:d;}Q1<Wq>IN;M Zn IP=0;Xi fp(){IN.Xb(1<<22);Zn jh=0 Zg;;E jh==IN Y6)IN.Xb(IN Y6*2);Zn r=fread(IN.Vh+jh,1,IN Y6-jh,stdin)X r==0)Yy jh+=r;}IN.Xb(jh);IN.Z1 0);}Xi u1(){X5 Va&&(Va==' '||Va=='\n'||Va=='\r'||Va=='\t'||Va=='\v'||Va=='\f'))IP++;}M ll ze(){u1();ll K6)Uu v;}Xc w4(){u1()H K6)X Va=='.'){IP++H f=0.1;Ul){v+=Qx'0')*f;f*=0.1;}}U v;}Xe N;M ll L0,qP;Q1<Y>Qv;Q1<ll>qR,x8,d4;Q1<Zj>SR;Q1<Yo>>xq,km;M Yo>lo,hi;Xc jt,qA;Y2 Zj sr Wy?0u:J1;}Q2 sv Wy?Hg:Q3)(J1&0x1FFFFu)*0.001;}Q2 rv Wy?Hg:Q3)(J1 X1*0.001;}Q2 wr(Y G){U qA==0?Hg:log(V jt+G,Qz));}Xc qv=Uo;Q2 wt(Y G,Y qn,Y dG E qA==0)U Hg;if(qn>Uo||jt+G+dG<Uo)U wr(G+dG)-wr(G)H x=dG*qn;if(x>=0.05||x<=-0.05)U wr(G+dG)-wr(G)Uu x*(Uo-x*(0.5-x*(Uo/3.0-x*0.25)));}Q2 d5(Y z Wr zc=z>-20.0?z:-20.0;zc=zc<Hg?zc:Hg;int32_t w5=(int32_t)(12102203.0f*(L)zc+1064986823.0f);L r;Zw&r,&w5,Yz r)H v=z>-20.0?Q3)r:Hg;U z>=Hg?Uo:v;}Wh xv;M ll jm;M ll ju(Wc&p){ll sp=0,c=jm;Z a:p){c+=x8[a]*sp;sp+=qR[a];}U c;}Xi yv(Wc&p,ll&Gi,ll&Ei){Gi=Ei=0;Z8+1<N Vx{Zj v=SR[Qs)Ui*N+p[Vd];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xi d6(Wc&p,Y&G,Y&qH){ll Gi,Ei;yv(p,Gi,Ei);G=(Ql;}Xc d7(Wc&p Wr G,qH;d6(p,G,qH)Uu wr(G)-Q3)ju(p)/Q3)qP-0.002*qH;}Wh zy(Wc&p E(S)p Y6!=N)O Yo>q2(N,-1)Xg E Ui<0||Ui>=N||q2[Ui]!=-1)O q2[Ui]=k;}W3{if(q2[u]<Qa||q2[u]>We)O Z U4)if(q2[u]>=q2[v])O}Ye}Zx ro{S o,p;Xv e,l;};M ro yw Q;M Yo>ua;Xe kv=0;Q1<Zm>kw,ko;V0 w6 Yx{U(kw[Qs)a*kv+(b>>6)]>>(b&63))&1ULL;}V0 w7 Yx{T Zm*da=&ko[Qs)a*kv],*ab=&kw[Qs)b*kv]P w=0;w<kv;++w)if(da[w]&ab[w])Ye O}V0 ub Yx{U a!=b&&!w6(Kz&&V lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!w7(Kz;}CW Xi kd(){Yo>kx(N,0)P Z3 Z U4)kx[v]++;ua Uj;Yo>st;W3 if(!kx[u])st.Z1 u);X5!st.Xm Ug=st.back();st.pop_back();ua.Z1 u)P U4)if(--kx[v]Ju)st.Z1 v)Qp qS=(N+63)/64;kv=qS;Zl<Zm>w8(Qs)N*qS,0),c7(Qs)N*qS,0)P Hx[i]P U4){w8[Qs)u*qS+v/64]|=Jc(v%64)P Kq)w8[Qs)u*qS+w]|=w8[Qs)v*qS+w];}}Xa J v=ua[i]P u:km[v]){c7[Qs)v*qS+u/64]|=Jc(u%64)P Kq)c7[Qs)v*qS+w]|=c7[Qs)u*qS+w];}}kw=c7;ko=w8;W yx=[&](T Zl<Zm>&bs,S u){Yo>vs;Z Kq){Zm x=bs[Qs)u*qS+w];X5 x J b=Vz(x);vs.Z1 w*64+b);x&=x-1;}}U vs;}P round=0;round<4;round++){Z5 jv=Zo Z Hx[i];Yo>d=yx(w8,u)X d.Xm)B Yo>hs;Z v:d)hs.Z1 U1);sort(hs.Zy,hs.W6)R qk=We V3 k=0;k<hs Y6 Vx qk=I qk,hs[k]-Vj(k+1)Jb qk<We){We=qk;jv=J6}}Xa J v=ua[i];Yo>a=yx(c7,v)X a.Xm)B Yo>ls;Z u:a)ls.Z1 Qa);sort(ls.rbegin(),ls.rend())R qk=U9 V3 k=0;k<ls Y6 Vx qk=V qk,ls[k]+Vj(k+1)Jb qk>U9){U9=qk;jv=J6}Y9!jv)Yy}}Wh ft(T Zl<Wq>&ky,S q9,Yo>*vs=nullptr){Yo>kx(N,0)P Z3 if(!ky[u])Z U4)kx[v]++;Zl<Yo>>u2(N+1);priority_queue<Hr>,Zl<Hr>>,greater<Hr>>>uc;W yy=Y7 v,Jd E U9<=k)uc.push({U1,v});Yp u2[U9].Z1 v);}P Z3 if(!ky[u]&&kx[u]Ju)yy(u,q9);Yd=q9;k<N Vx{Z v:u2[k])uc.push({U1,v});u2[k]Uj X uc.Xm)O W[h,v]=uc.Q0();uc.pop(Jb h<k)O if(vs)vs->Z1 v)P w:xq[v])if(--kx[w]Ju)yy(w,k+1);}Ye}J9 w9,class d8>M Yo>v9(w9 kz,d8 d9){Yo>k2(N),bq(N),vw;Zl<Wq>ky(N)P Vk++v){k2[v]=km[v]Y6;++bq[U1];}Kn J qm=0,mc=k Zg;mc<N;++mc){qm+=bq[mc]X qm>=mc-k+1)Yy}S qk=-1,zo=k?vw.back():-1;Y zl=Yk P Vk++v E ky[v]||k2[v]||U9>k||U1>mc||U1<k U8 x=kz(zo,v)X x>zl){qk=v;zl=x;}Y9 qk<0)U{};vw.Z1 qk);ky[qk]=1;--bq[hi[qk]]P v:xq[qk])--k2[v];d9(qk);}U vw;}M Yo>k3(T function<Y(S,S)>&kz){U v9(kz,[]Vj{});}M Yo
>pd(Wc&fu){Yo>ud(N)Xg)ud[fu[k]]=k;U k3(Y7,Kl-Q3)ud[v];});}Xc pe=Uo;Q2 sq Yx{U sv(Kz-0.002*pe*rv(Kz;}Xc u3(Kl qR[v]Ju?1e18:Q3)x8[v]/Q3)qR[v];}HX M Zj qd Q4;Zx rp{S v;rp(ll x=0):v(S(x)){}operator ll()Q6 v;}Hl qc{Yo>p,q2;rp PO[Ky,PP[Ky;Zj zp Xn={};ll zd=0,Gi=0,Ei=Ws G=0,qH=0,qn=Uo;Zz k4(){G=(Ql;qn=(jt+G>=Uo)?(Uo/(jt+G)):2.0 Wt xw(Wc&rq){p=rq;q2.Xs N,0);Wa;zd=ju(p);yv(p,Gi,Ei);k4()Wt zf(Ji c){V8<=c Vx{q2[Ui]=k;PO[Vd=PO[k]+qR[Ui];PP[Vd=PP[k]+x8[Ui];}Yd=V a-1,0);k<=c Vx u4(k)Wt u4(Jd Ug=Ui;zp[u]=k+1<N?qd[u][p[Vd]:0 Jw qD()Q6 wr(G)-Q3)zd*qv-0.002*qH Qp at(Jd)Q6(k<0||k>=N)?-1:Ui;}Hl qw{S z9=0,Kr,pg=0,ph=0,j=0;ll dC=0;};J7 zz(Yc,Qu J Yw=X3;S pa=Xo(a-1),x1=Hm],xb=F[b-1],y1=F[b],yc=Ka],nc=Xo(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wp)+(n2&qQ)+(n3&qQ))-K9&qQ)Jf Qm);ll OA=Wn,PA=Wo,OB=Yi[c+1]Wz[b],PB=Ym[c+1]W4[b];V5=OB*PA-OA*PB;}V0 ql(J2=c-b+1;if(nb<=nd){V8<b Vx Z y:xq[Xj]J q=Yj[y]X q>=b&&q<=c)O}}Yp{Yd=b;k<=c Vx Z x:km[Xj]J q=Yj[x]X q>=a&&q<b)O}}Ye}V0 vu(J2=c-b+1;V8<b Jj+nd>hi[Xj])O Yd=b;k<=c Jj-nb<lo[Xj])O U ql(Xu;}J7 u5(Yb J*p=F.Vh+Vb,x=Vu-Vb,y=Uh-Vu,t Q X x<y){Zw t,p,Vf*x)W5(p,p+x,Vf*y);Zw p+y,t,Vf*x)U0{Zw t,p+x,Vf*y)W5(p+y,p,Vf*x);Zw p,t,Vf*y);}J0}J7 vx(Yc,Qu Qi;S Wg],a=Xo(p1-1),b=F[p1+1],c=F[p2-1],d=Xo(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wp)+(n2&qQ)+(n3&qQ)+(n4&qQ))-K9&qQ)+(o4&qQ)Jf X1+(n4 Qm+(o4 X1);ll OM=Yi[p2]Wz[p1+1],PM=Ym[p2]W4[p1+1];V5=(qR[y]-qR[x])*PM+qR[y]*x8[x]+OM*x8[x]-qR[x]*x8[y]-OM*x8[y];}V0 xx(Ya Qi,Wg]P z:xq[x]J q=Yj[z]X q>p1&&q<=p2)O}Z z:km[y]J q=Yj[z]X q>=p1&&q<p2)O}Ye}V0 jw(Ya Qi,Wg]X hi[x]<p2||lo[y]>p1)O U xx(Xu;}J7 wu(Yb){Uf(F[Vb],F[X3]);J0}Y2 S ue(RNG&zk E N<=1)U 1;Zm r=Vv;Zj rt=Qt(r V2,ru=Qt r;S lim=(ru<3435973837u)?I Ud,12):(Ud)Uu 1+Vj(((Zm)rt*Qt lim)V2;}Q1<Yo>>q8;M Yo>pk,ji;Xc pl Q,vt Q,qo Q4,jj,u6,k5;Xe q7;Xc br Q4,c8;M ll ne Q4;Xe nf Q,md Q;Xi u7(){W3{S l=0,n=0;ll a Q;Z Vk v++)if(u!=v E w6(Q7||U1<=Qa)++l;X0!w6(v,u)&&U9<We)a K0=qR[v]*x8[u]-qR[u]*x8[v];}sort(a,a+n);ll*p=ne[u];p[l]=0;Z8<n;++k)p[l+Vd=p[l+k]+a[k]R x=nf[u]=V l,Qa),y=md[u]=I l+n,We);ll z6=*min_element(p+x,p+y+1);Yd=x;k<=y Vx Ui-=z6;}W3 Z Vk v Q5 l=V nf[u],nf[v]-1),r=I md[u],md[v]-1)X l>r){br[Vo=1e5;B}W f=Y7 k){U ne[u][k]+ne[v][Vd;};X5 l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yp r=m;}br[Vo=qv*f(l);}}Xi jo(Y t){jj=.72;u6=.55;k5=.48;q7=4;Z u=0;u<N;++u)Z Vk++v)qo[Vo=ub(Q7?sv(Q7*t-Hh*rv(Q7-c8*br[Vo:-1e9;Hs<q7;K4,Xw=qk;Z Z2++j Wr q=z7%2?qo[j]H1[j]X q>qk)Xw=qk,qk=q;X0 q>Xw)Xw=q D qk<-10)qk=0;if(Xw<-10)Xw=qk;Y&x=z7%2?vt[i]:pl[i];x=.55*x+.45*(u6*Xw+(1-u6)*qk);}}}Xi jx(Yc){Hs<2;K4;Z Z2++j E Yj[z7%2?i:j]==1+Yj[z7%2?j:i]U8 q=z7%2?qo[j]H1[j];qk=V q,qk)D qk<-10 U8&x=z7%2?vt[i]:pl[i];x=(x+qk)*.5;}}}Xi z2(){q8.Xs N,{}Vs++a Kb&jd=q8[a]P b=0;b<N;++b)if(ub(Kz)jd.Z1 b)R qm=I 24,S(jd Y6));partial_sort(jd.Zy,jd.Zy+qm,jd.W6,Y7 x,S y){U qo[a][x]-jj*vt[x]>qo[a][y]-jj*vt[y];});jd.Xb(qm);}pk.Xs(Zn)N*24,0);ji.Xs N,0 Vs++a){ji[a]=Vj q8[a]Y6;Hi(q8[a].Zy,q8[a].W6,pk.Zy+Qs)a*24);}}Zx uf{S qr Q[16];C Wq c9 Q[16][16],x9 Q[16];Zz vy(){Xa)Qe<qm;j Q5 n=0;Z8<qm Vx if(qr[i][k]>=0&&qr[i][k]!=qr[Vp)c9[Vp K0=k;x9[Vp=n;}}S ug(S i,S j,C uh J n=x9[Vp;U n?c9[Vp[(uh*n)>>8]:j Qp qm=0,qj=Ws kq[16]{};Zz ng(Yc,Y k6 E qm==16 J bt=0,ni=-1,me=Je rx[16]{};Z8<Ud;++k Kb jd=qr[Xj]P j=0;j<16;j++)rx[j]+=jd[j]==F[Vd;}Z7<16;i++E rx[i]>ni)ni=rx
[i],bt=i;if(kq[i]<kq[me])me=i;}qj=ni*10>=N*9?bt:me;if(k6<kq[qj])U;}kq[qj]=k6;V9)qr[Vc][qj]=Xo(i+1);qj=(qj+1)&15;qm=I qm+1,16);vy();}};M uf qg;Xe zb Q,zg Q;Xe ui Q,xy Q,na;Xe ga,pn;Xc gb,yz;Xi ke(V6&zk E N<4)U;Xc ev Q,mf Q;Z7+1<N;++i J a=Vc,b=F[i+1];ev[i]=sv(Kz Vg(Kz R mg Yu j=0;j<Xp;j++)mg+=qg.qr[a][j]==b;ui[a]=mg;ev[i]+=gb*(.001+40*s.qn)*mg/16.;mf[i]=ev[i];}na=0;ui[F.back()]Yu Zr if(ui[j]<ga)xy[na++]=j;S gc=((Ud)*58)/100;X6(mf,mf+gc,mf+(Ud))H thr=mf[gc]R q9=0;V9 E i+1==N||ev[i]<thr||i-q9+1>=16||!Vm(16)){Yd=q9;k<=i;++k){zb[Xj]=i-k+1;zg[Xj]=k-q9+1;}q9=i+1;}}}Xe ps Q,xd=0;Xc y4 Q;Xi k7(Yc){M pair<Y,S>xr Q;S n=0;Z8+1<N;++k J a=Xj,b=F[Vd H v=sv(Kz Vg(Kz;xr K0={v-V v,y4[a])-k5*vt[b],a};}xd=V 1,I n,N/10));X6(xr,xr+xd-1,xr+n);Z7<xd;++i)ps[i]=xr[i].Xw;}Wh kr(V6&zk,Qu,C qe=0){Zm r0=Vv;Zj b0=Qt(r0 V2,b1=Qt r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Vj(((Zm)b1*Qt N)V2,y;{Yq xb=Yj[ps[((b1 W0)*Qt xd)W0]],su=-Vj((xd!=0)&((b1&0xFFFFu)<16384u));x=(xb&su)|(x&~su);}Yq px=F[x];T Zj cs=I qe?qe:24u,Qt ji[px]);Zm r1=Vv R pw=0;if(qe Hp&&(r1 V2<1073741824u J v=qg.qr[px][Vm(Xp)U5 y=X4;}X0!cs||Qt(r1 V2<687194767u)y=Vj(((Zm)Qt r1*Qt N)V2;Yp{Zj k1=1u+Qt(((Zm)Qt r1*cs)V2 R y5=pk[Qs)px*24+Vm(Vj k1)];y=Yj[y5&0xFFFF];pw=y5 W0 D Jq)O Zm r2=Vv R ry=(qe||Qt(r2 V2<2576980378u)?I 6,N):N;S kf=1+Vj(((Zm)Qt r2*Qt ry)V2 Jx lt=x<y;Z5 sd=(r2&1ULL)!=0;if(pw&&((r2>>40)&3ULL))sd=(pw==2)X qe&&((r2>>42)&7ULL)<3ULL J rz=sd?zb[F[y]]:zg[px];kf=rz Qp a1=sd?x+1:V 0,x-kf+1),b1p=sd?y:x+1,c1=sd?I Ud,y+kf-1):y-1;S b2=sd?I x,y+kf):V y+1,x-kf+1);Vw=0;Vb=lt?a1:y;Vu=lt?b1p:b2;X3=lt?c1:x;zz(Xu;Ye}if(N>=3&&b1<1073741824u J p1=Vm(N),d=1+ue(zk),p2=p1+d;if(p2>=N)O Vw=1;Vb=p1;X3=p2;Vu=-1;vx(Xu;Ye}Zj rl=Qt(Vv V2 R jh=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jh=4+Vm(5)R d=ue(zk),i=Vm(N)Jx fw=(Vv&1ULL)!=0;Vw=0;Vb=fw?i:i-d;Vu=fw?i+jh:i;X3=fw?i+jh+d-1:i+jh-1;if(Vb<0||Vu<=Vb||X3<Vu||X3>=N)O zz(Xu;Ye}V0 r3(V6&zk,Qu,S kk,S uj){Zm r=Vv R x=Vm(N),y X(r&7)<2&&xd)x=Yj[ps[Vm(xd)]]R u=F[x]X(r&24)&&K1)y=Yj[pk[24*u+Vm(1+Vm(I 12,K1)))]Xy];X0(r&Jv Hp J v=X9[Vm(Xp)U5 y=X4 U0 y=Vm(N)X Jq)Wi a=I x+1,y),c=V x+1,y)R p=1+Vm(kk),q=1+Vm(kk)X(r&192)Ju)p=zb[F[y]],q=zg[u]X((r>>12)&15)<(C)uj)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U0 b=a+p,d=c+q;if(a<0||b>=c||d>N)Ha;m.j=c;W bu=Vq J x=Xo(i-1),y=Xo(j-1),v=Xo(i),w=Xo(j)H2(y,w),t=sr(x,w),z=H3);};bu(a,c);bu(b,d);V5=(Yi[d]Wz[b])*(Ym[c]W4[a])-(Ym[d]W4[b])*(Yi[c]Wz[a]);Ye}V0 uk(Ya Qk;V8<b Vx Z v:xq[Xj])if(X4>=b&&X4<d)O Yd=c;k<d Vx Z v:km[Xj])if(X4>=b&&X4<c)O Ye}V0 mh(Ya Qk;V8<b Jj+d-b>hi[Xj])O Yd=c;k<d Jj+a-c<lo[Xj])Wi xs=d-c-(b-a)X xs)Yd=b;k<c Jj+xs<lo[Xj]||k+xs>hi[Xj])O U uk(Xu;}Xi wv(Yb Qk;S ul Q;W p=F.Vh;Hi(p+a,p+b,ul);Hi(p+c,p+d,Ko)W5(p+a+(d-c),p+b,(c-b)*Vf);Hi(ul,Ko,p+d-(b-a));Hi(Ko,Ko+(d-c),p+a);s.zf(a,d-1);}V0 jy(Ya){U Vw==2?mh(Xu:Vw==0?vu(Xu:jw(Xu;}J7 xe(Yb E Vw==2)wv(Xu;X0 Vw==0)u5(Xu;Yp wu(Xu;Uq);}Q2 xz(Ya,S mi,Y qf=Uo E mi==0)U-Q3)V5*qv;X8 v=wt(s.G,s.qn,Q3)m.pg*0.001)-qf*Q3)V5*qv-Q3)Qw*2e-6;U(Wd+V5>qP&&V5>0)?Yk:v;}Xc u8(V6&zk,S mi Wr vz=Je nj Yu it=0;it<4000&&nj<600;it++){Hj X!kr(Qf)U8 d=xz(s,m,mi)X d<0&&isfinite(d)){vz+=-d;nj++;}}U nj?(vz/nj)/0.9:1e-6;}M qc je;Xc kg=Yk;Xi qp(Yc E Wd>qP)U;Y f=s.qD(Jb f>kg){kg=f;je=s;}}Zx qb{J8 qx=1000000;Z5 z8=Zo S qy=0,q0 Q={},qO[Ky,zj Q;Ys)Xv fv[528]{},fx[528]{},qo[528]{};Zz nk(Yc){Kn J&w=zj[Xj];w=Xt w+(qO[k]?2:-1),4,20);}xw(s
);Kn)q0[Vd=q0[k]+qO[k];qy=q0[N];}Xe qt(S v,Jd){U V{0,U9-k,k-U1})Wt ks(Yc,Jd J v=Xj;fv[k]=U9-k;fx[k]=k-U1;qo[k]=zj[v];qO[k]=qo[k]*qt(v,k)Wt xw(Yc){Kn)ks(s,k)Qp zh(T Qu)Q6 qy?q0[Uh]-q0[Vb]:0 Qp u9(Ji b,S e)T{M T VH id=Ua,7,8,9,10,11,12,13,14,15};VH vz{},sw{}J5 ya=[](T Xv*p)AL{VH Hc}P r=0;r<2;r++){T X7 sh=r?a-b:e-b;Yq to=r?e:b;Z i=r?b:a;i<to;i+=16){VH x=ya(fv+i)-sh,y=ya(fx+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<X7(to-i);sw|=d>8;vz+=d*ya(qo+i)D!nl(sw))U qx D nl(vz))U 0;VI t=(W1 vz<<16 W0)+(W1 vz W0)Uu t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=X7 __attribute__((__vector_size__(16)));J9 yb>Z5 fy(S xf,S to,S sh,S&q3,yb&x0)T{if(xf>to)Ye S i=xf;M T qF id=Ua,7};qF vz{},nm{}J5 ya=[](T Xv*p){qF Hc}Zg;i<=to;i+=8){qF x=ya(fv+i)-X7(sh),y=ya(fx+i)+X7(sh);qF d=x>y?x:y;d=d>nm?d:nm;if(i+7>to)d&=id<=X7(to-i);qF jz=d>X7(8)X __builtin_memcmp(&jz,&nm,Yz jz))O vz+=d*ya(qo+i);}q3+=vz[0]+vz[1]+vz[2]+vz[3]+vz[4]+vz[5]+vz[6]+vz[7]Uu!x0(q3);}J9 yb>S xg(Ya,S k8,yb x0)T{if(z8)U 0;T Yf=X3;if(Vw==2 J j=m.j,d=c+1,z=-k8 X!fy(a,b-1,d-b,z,x0)||!fy(j,c,a-j,z,x0)||!fy(b,j-1,d-j-b+a,z,x0))U qx;U z D Vw J Ve[c],u=qt(x,c),v=qt(y,a)X V Q7>8)U qx;U qo[a]*u+qo[c]*v-qO[a]-qO[c]D fx[a]+c-b+1>8||fv[b]+b-a>8)U qx;Yq z=u9(a,b,c+1)Uu z==qx?z:z-k8 Wt jp(Ya,S q3 E z8)U;Yq bv=qy;qy+=q3;Yq a=Vb,c=X3;if(Vw==1){ks(s,a);ks(s,c)U0 V8<=c;++k)ks(s,k)X qy){Yd=bv?a:0;k<=(bv?c:Ud);++k)q0[Vd=q0[k]+qO[k]X bv&&q3)Yd=c+2;k<=N Vx q0[k]+=q3;}}};Xc gf;M X8 um=0.253,gg=1.29,yd=1.16;M X8 r4=2.4;Xi mj(Yc,S u J i=U2,qm=Ws r=1./(Us)H xr[24],z3=0.002+100.0*s.qn;S*jd=pk.Vh+24*u;Z v:q8[u]J j=X4,p=Xo(j-1)H u4=sv(Q7 Vg(Q7,r5=sv(p,v)Vg(p,v)R dv=V7(v,i+(i<j)),du=V7(u,j-(i<j));ll e8,e9;if(i<j){ll om=Yi[j]Wz[i+1],pm=Ym[j]W4[i+1];e8=qR[v]*pm-x8[v]*om;e9=om*x8[u]-pm*qR[u]U0{ll om1=Yi[i+1]Wz[j+1],pm1=Ym[i+1]W4[j+1],om2=Yi[i]Wz[j],pm2=Ym[i]W4[j];e8=om1*x8[v]-pm1*qR[v];e9=qR[u]*pm2-x8[u]*om2 Jw gh=z3*I 0.5,0.06*dv)+Xt 0.65*Y(e8)Hw)H gi=z3*I 0.5,0.06*du)+Xt 0.65*Y(e9)Hw)R y5=((gh<=gi?2:1)<<16)|v;Y y6=p<0?0:r5-pl[p]H zl=u4-gf*br[Vo-k5*y6-(1-k5)*vt[v]*jj-I gh,gi)-z3*(0.25*abs(i-j)/N)X p>=0)zl-=yz*z3*(ui[p]/16.0)X v==q8[u].front())zl+=.35*z3;Y z=u4*r,sx=z-(vt[v]+pl[u])*r,di=abs(i+1-j),r6=r*br[Vo H pu=e9*(r*qv),pv=e8*(r*qv)H k9=Xt I pu+.1*du,pv+.1*dv),-1.,3.)H xu=.29*I 8.,.2*I du,dv))-.74*Jg.2*du)-.54*Jg.2*dv)H x4=1.9*z+3.02*sx-1.16*V 0.,sx)-1.18*y6*r-1.37*Jg r6);x4+=xu-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q8[u].front());x4-=gg*(p>=0?ui[p]/16.:0.);x4-=yd*(.39*Xt pu,-1.,3.)+.25*Xt pv,-1.,3.)-.24*Xt I pu,pv),-1.,2.)+.71*k9+.51*Xt k9,0.,2.));zl=(1.-um)*zl*(r*4.9)+um*x4-r4*(i+1==j)R k=qm++;X5 k&&xr[k-1]<zl){xr[k]=xr[k-1];jd[k]=jd[k-1];--k;}xr[k]=zl;jd[k]=y5;}}Xc j2(Yc Wr vz=Hg;Z Vk++v)vz+=abs(Y(qR[v])*Ym[N]-Y(x8[v])*Yi[N])*qv;U Xt 0.003*N/(vz+0.1),0.45,4.0);}Xe va Q[32],ml[25][32];Xi mm(S u,C sh J cs=I sh,(C)K1);Z7<32;++i J h=ml[cs][i];va[u][i]=cs?pk[u*24+h]:u;}}Xi mo(C sh){Z7<=N;Uv qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Wr gj=0,g=Je j Yu i=1;i<=k;++i)g+=Uo/i;Z7<k;++i){gj+=g/k;g-=Uo/(i+1);X5 j<32&&(j+.5)<32*gj)ml[k][j++]=i;}}Z u=0;u<N;++u){mm(u,sh)P Vk++v)qd[Vo=(sr(Q7&Xl+((sr(Q7 X1<<19);}}Xe mp=2,r7=6,mr=3;V0 gk(V6&zk,Qu){Zm r=Vv R u=Uz Zm(Zj(r))*N)V2 X S(r>>Ks(r W0 Xy)*na)W0];X0(r&3)Ju&&xd)u=ps[((r W0 Xy)*xd)W0]R id=0,x=U2,e=va[u][(r>>35)&31]R v=e Xy;if(Uz r>>47)&7)<mp Hp){id=((r>>56)*Xp)>>8;v=X9[id]X v<0||Xo(x+1)==v){id=qg.ug(u,id
,(r>>4)&255);v=X9[id U5}e=v Qp y=X4 X Jq)O Z5 x5=x<y;Z5 za=((e W0)&&((r>>40)&3))?Z5(e X1:Z5(r>>42&1)R kf=1+Uz(r>>50 Xy)*r7)>>14)X Uz r>>43)&7)<mr)kf=za?zb[v]:zg[u];{if(za?(x+S(x5)<U9-8||x+S(x5)>U1+8):(y-S(x5)<Qa-8||y-S(x5)>We+8))O Y9!(e W0)&&mp>S(r>>47&7)Hp J bw=id;kf=1;if(za){X5 y+kf<N&&qg.qr[F[y+kf-1]][bw]==F[y+kf])++kf U0{X5 x>=kf&&qg.qr[F[x-kf]][bw]==F[x+1-kf])++kf;}}S z=za?y+kf:x+1-kf;S a=Vb=x5?I x+1,V 0,z)):y;S b=Vu=x5?(za?y:x+1):I x,V y+1,z))R c=x5?V y,I N,z)):x+1;X3=c-1;S i=a?Hm-Kh,j=F[b-1],k=Ka-1],A=Hm],qO=F[b],qN=c==N?N:Ka];Zj g=qd[i][qO]+qd[j][qN]+qd[k][A],h=Vi[i]+Vi[j]+Vi[k];m.pg=S(g&Yv-S(h&Yv;Qw=S(g Vn-S(h Vn;V5=(Yi[c]Wz[b])*(Wo)-(Ym[c]W4[b])*(Wn);Ye}Xe kt Q[6],xc Q,gl;Xc gm,ja;M Xv jk Q4;Y2 S vb(Yc,Ji c Ug=Hm-1],v=Ka-1],Ve[c]Uu jk[u][y]+jk[v][x]-jk[u][x]-jk[v][y];}Xi un(Yc,S u J a=U2+1,n=0,k[6]X a<N)Z z=0;z<K1;z Q5 b=Yj[pk[24*u+z]Xy]R d=abs(b-a)X!b||d<2 Ue v=F[b-1],Ve[b]R A=V7(x,b)+V7(y,a)R qP=V7(u,b-1)+V7(v,a-1)R g=vb(s,Kz-S(gm*28000*Q3(d)/N+.16*I 9,I A,qP)))Jb n>=6&&g<=k[5]Ue t=I n,5);X5 t&&k[t-1]<g)k[t]=k[t-1],kt[u][t]=kt[u][t-1],--t;k[t]=g;kt[u][t]=y;n=I 6,n+1);}xc[u]=n;}V0 gn(V6&r,Qu,S kk,S uj Ug=Xd(N),x=U2+1 X!xc[u]||x>=N)Wi y=Yj[kt[u][Xd(1+Xd(xc[u]))]]X x>y)Uf(x,y)X!x||x+1>=y)Wi Kr,d=Ws qk=-1e99;Qe<gl;j++){Zm w=Kc R i=1+Uz(w V2*kk)V2 R k=(w&15)<(C)uj?i:1+Uz(w>>8 Xy)*kk)W0)R A=x-(w&16?i:0),qN=y-(w&16?k:0),qP=A+i,qO=qN+k X!A||A<0||qP>=qN||qO>=N Ue f=w&16?vb(s,A,qN):vb(s,qP,qO);ll zd=(Yi[qO]Wz[qP])*(Ym[qN]W4[A])-(Ym[qO]W4[qP])*(Yi[qN]Wz[A])H q=f-zd*ja;if(q>qk)qk=q,a=A,b=qP,c=qN,d=qO,V5=zd D!a)Ha;m.j=c;W jf=Vq J x=Wb,y=F[j-1],v=Vc,w=F[j]H2(y,w),t=sr(x,w),z=H3);};jf(a,c);jf(b,d);Ye}Xc vc[4096];Xe ms,mt;V0 fan(V6&r,Qu,Xx gp,Y&zm){Zm a=Kc,b=Kc R u=Uz Zm(Zj(a))*N)V2 X S(a>>Ks(a W0 Xy)*na)W0];X0!(a&3)&&xd)u=ps[((a W0 Xy)*xd)W0]R i=U2+1,e=va[u][a>>35&31],v=e Xy;if(S(a>>46&7)<mp Hp){v=X9[(a>>56)*Xp>>8 U5 e=v Qp j=X4 X i==j||i-1==j)O Z5 za=e W0&&(a>>40&3)?Z5(e X1:Z5(a>>42&1)X za?V7(v,i-(i>j))>8:V7(u,j-(i<=j))>8)Wi x=i==N?N:Vc,y=!j?N:F[j-1];ll q=Yi[j]Wz[i],p=Ym[j]W4[i]H qK=qv*qf*p,qJ=qv*qf*q;S kf=S(a>>43&7)<mr?(za?zb[v]:zg[u]):1+Uz(a>>50)*mt)>>14)R mn=i<j?(za?j+1:0):j+1,mx=i<j?(za?N:i-1):i-1;if(mn>mx)Wi k=za?I mx,j+kf):V mn,i-kf);Zj l=qd[Vo,h=Vi[u]+Vi[y];X8 z3=Wf;Y th=1/z4,qk=Je mv=-1;Qb;t<ms;t Q5 w=k+(za?t:-t)X w>mx||w<mn)w=za?mn+t-1:mx-t+1;if(w<mn||w>mx)Yy S o=w?F[w-Kh,d=w<N?F[w]:N;Zj ge=l+qd[y][d]+qd[o][x],k8=h+Vi[o]R dg=S(ge&Yv-S(k8&Yv,dr=S(ge Vn-S(k8 Vn H xa=vc[b&4095]*th;Y z=gp+dg*z3-dr*2e-6-(Yi[w]Wz Qc*qK+(Ym[w]W4 Qc*qJ+xa;if(z>qk){qk=z;zm=xa;mv=w;m.pg=dg;Qw=dr;Yy}b>>=12 D mv<0)O k=mv;Vb=I{i,j,k});X3=V{i,j,k})-1;Vu=i+j+k-Vb-X3-1;V5=(Yi[k]Wz Qc*p-(Ym[k]W4 Qc*q;Ye}Xe uq,py;Wh r8(Yb,qb&w,Y xa,Km,RNG&r J Yw=Uh;Z5 zt=b-a<c-b;if(I b-a,c-b)>4||c-a<3)O Zm ww[8]={}J5&jd=zt?ko:kw;W jf=Y7 v Kb*p=&jd[kv*v]P z=0;z<kv;z++)ww[z]|=p[z];}R l=zt?b:a,h=zt?c:b;Yd=zt?a:b;k<(zt?b:c)Vx jf(Xj)R p Q,t Q,n=0,f=0;Z5 mw=py&&Xd(16)<py;S kh=-1;Z d=0;d<h-l;d Q5 k=zt?l+d:h-d-1,x=Xj;Z5 my=ww[x>>6]>>(x&63)&1 X!my&&mw&&k==kh){my=J6 jf(x)D my E n>=uq)O t K0=x;if(mw&&((zt?zb[x]:zg[x])>1))kh=k+(zt?1:-1)U0 p[a+f++]=x D!n||!f)O if(zt){Hi(F.Zy+a,F.Zy+b,p+a+f);Hi(t,t+n,p+c-n)U0{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hi(F.Zy+b,F.Zy+c,p+a+n)Qp dg=0,de=0,xg=-Jz,u=Xo(a-1),v=u;ll po=Yi[a],dc Yu i=a;i<=c;i Q5 x=i==c?Xo(c):p[i],y=Xo(i);Zj j=sr(u,x),k
=sr(v,y);dg+=S(j&Xl-S(k&Xl;de+=S(j X1-S(k X1;u=x;v=y;if(i==c)Yy S d=V7(x,i)X d>8)O xg+=d*w.zj[x];dc+=(po-Yi[Yj[x]])*x8[x];po+=qR[x]D Wd+dc>qP||dg*Xq-de*2e-6-qf*dc*qv+xa<=qa*xg)O Hi(p+a,p+c,F.Zy+a);s.zf(a,c-1);Wd+=dc;s.Gi+=dg;s.Ei+=de;s.k4();w.jp(s,m,xg);Ye}Xc y7[65536],bx,v0;Xe gq,bz;Wh mz(V6&r,Qu,Xx qa,Y&zm J a=(xd&&Xd(4)Ju)?(Yj[Qq]+1)%N:Xd(N)R jh=I N-a,Xd(16)<bz?zb[Hm]]:1+Xd(gq))R b=a+jh,Ve[b-1],fj=0,fk=N-jh;Z i=a;i<b;i++Ug=Vc;fj=V fj,Qa-i+a);fk=I fk,We-i+a)P v:km[u])if(X4<a)fj=V fj,X4+1)P U4)if(X4>=b)fk=I fk,X4-jh)D fj>fk)Wi l=Xo(a-1),h=Xo(b)J5 zl=Vq){Zj z=sr(K2 Uu S(z&Xl*Wf-S(z X1*2.e-6;}H jj=Kd*(Wo),b3=Kd*(Wn)H c0=zl(l,x)+zl(y,h)-zl(l,h)-jj*Yi[a]+b3*Ym[a];C r9=Kc Xy;Y qM=bx/z4,ss=Je q2=-1;Y qk=c0+qM*v0*y7[Kc Xy]-I 2.e-3,qa*8);Yd=fj;k<=fk+jh;k++E(k>=a&&k<=b)||(k<a?k:k-jh)<fj||(k<a?k:k-jh)>fk Ue i=Xo(k-1),j=Xo(k)H z=zl(i,x)+zl(y,j)-zl(K2-jj*Yi[k]+b3*Ym[k]H nx=y7[(r9+k)Xy]*qM;if(z+nx>qk)qk=z+nx,q2=k,ss=nx D q2<0)O Vb=I a,q2);X3=V b,q2)-1;Vu=q2<a?a:b;zz(Xu;zm=V 0.,ss);Ye}Xe nn,ye Q[12],nr Q;Xi zq(){Z Vk v Q5 n=Ws ud[12]P Z3{if(qo[Vo<-1e6 U8 x=qo[Vo-jj*pl[u]R t=I 11,n)X n==12&&x<=ud[11])B X5 t&&x>ud[t-1])ud[t]=ud[t-1],ye[v][t]=ye[v][t-1],t--;ud[t]=x;ye[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xe vd;Xc jq,zv,ve;Xc y8,m0,m1,z5;M array<ll,3>m2[24];Xe q6;Xe np,vf;Xc y9;Xe fz Q4;Xe b4,m3;J9 qM,class qF>AL J7 swing(qM*A,S x,S y,S W2,S Xw){qM t[528];Yq n=x+y,qS=32/Yz(qM)J5 zm=[](qM*to,T qM*xf,S n,qM jf)AL{S i=0;qF v Zg;i+qS<=n;i+=qS){Zw&v,xf+i,Jv;v+=jf;Zw to+i,&v,32)D i<n E n>=qS){Zw&v,xf+n-qS,Jv;v+=jf;Zw to+n-qS,&v,32)U0 for(;i<n;Uv to[i]=xf[i]+jf;}};zm(t,A,n,0);zm(A,t+x,y,W2);zm(A+y,t,x,Xw);}J7 ur(Hu Qu,S q3 E w.z8){xe(Xu;U;}Yq a=Vb,x=Vu-a,y=Uh-Vu,n=x+y,e=a+n,q=I x,y)R*p=F.Vh X q<=4){M Wj id=Ua,7};M T VS is=Ua,7}Jx up=x<=y;Yq l=n-q,xf=up?q:-q,W2=up?0:q,cz=a+(up?l:0),hc=up?a:Vu;Yq dO=up?S(Yi[a]Wz[Vu]):S(Yi[e]Wz[Vu]),dP=up?S(Ym[a]W4[Vu]):S(Ym[e]W4[Vu])R wx[4];Z8<q Vx wx[k]=p[hc+k]R*T TO=(S*)Yi+1,*T TP=(S*)Ym+1;W xs=Y7 o)AL{Yq k=a+W2+o;Wj in=id<l-o;T VS is2=is<X7(l-o)J5 nq=Y7*A,S jf)AL{VI v,w;Zw&v,A+k+xf,Jv;Zw&w,A+k,Jv;v=in?v+jf:w;Zw A+k,&v,Jv;}J5 nu=[&](Xv*A,S jf)AL{VS v,w;Zw&v,A+k+xf,16);Zw&w,A+k,16);v=is2?v+X7(jf):w;Zw A+k,&v,16)Uu v;};nq(p,0);nq(TO,dO);nq(TP,dP);nu(w.fv,xf);nu(w.fx,-xf);nu(w.qo,0);}X up)Z o=0;o<l;o+=8)xs(o);Yp Z o=(l-1)&~7;o>=0;o-=8)xs(o)R uo=TO[cz-1],up2=TP[cz-1];Z8<q Vx{Yq v=wx[k],z=cz+k;T W&f=yw[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fv[z]=f.e-z;w.fx[z]=z-f.l;w.qo[z]=w.zj[v];}V8<e Vx Yj[Ui]=k U0{S*z=p+a,t Q X x<y){Zw t,z,Vf*x)W5(z,z+x,Vf*y);Zw z+y,t,Vf*x)U0{Zw t,z+x,Vf*y)W5(z+y,z,Vf*x);Zw z,t,Vf*y);}ll o=Yi[a],r=Ym[a];V8<e;k Q5 v=Ui;W&z=yw[v];X4=k;Yi[Vd=o+=z.o;Ym[Vd=r+=z.p;w.fv[k]=z.e-k;w.fx[k]=k-z.l;w.qo[k]=w.zj[v];}}S bv=Hn;Hn+=q3;if(bv||Hn J q9=bv?Jh[a]:0;V8<e;k+=8){VS u,v,c;Zw&u,w.fv+k,16);Zw&v,w.fx+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yr(u,VI);Zw w.qO+k,&d,Jv;}V8<e Vx Jh[Vd=q9+=w.qO[k]X Hn E!bv)fill(Jh+1,Jh+a+1,0)X!bv)fill(Jh+e+1,Jh+N+1,q9);X0 q3)Yd=e+1;k<=N Vx Jh[k]+=q3;}Y9 Vb)s.u4(Vb-1);s.u4(Vb+y-1);s.u4(X3);Uq);}Zx v1{S yf Q[16],qj=0;Z5 xy=Zo Zz xo(){W3 fill_n(yf[u],16,-1)P Z3 Qb;t<Xp;t Q5 v=X9[t]X v>=0)yf[v][t]=u;}}Zx nv{S i,j,k;}R gs(Yc,S g,nv*hd,S c2 E!xy||Xp<4)U 0;Yq u=F[g-1],v=F[g]R m=0,l=0,r=0,k8[4],vs[4],t=qj;W nw=Vq,Jd E i<j?(k<i||k>j):(k>j&&k<i))hd[m++]={i,j,k};}X++qj>=Xp)qj=0;W jf=Vq,S t J a=Wb,b=F[j]
R h=i-1,k=j+1;h=V 0,i-zg[a]),k=I N,j+zb[b]);nw(i,j,k);nw(i,j,h);};constexpr S wy=2;Z z=0;z<Xp;z++){t=(t+1==Xp?0:t+1)R a=yf[v][t],b=X9[t]X a==u||b==v Ue i=a==-1?-1:Yj[a]+1,j=b==-1?-1:Yj[b]X i==-1&&j==-1)B Z5 p=l<wy&&a!=-1&&i!=g+1,q=r<wy&&b!=-1&&j+1!=g;Z x=0;x<l;x++)if(k8[x]==a)p=Zo Z x=0;x<r;x++)if(vs[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nw(g,j,i)X p){k8[l++]=a;jf(i,g,t)D q){vs[r++]=b;jf(g,j,t)D l>=wy&&r>=wy)Yy}U m;}}zw;Zx Tide{S at=2048,gt[32768]R xo(ll c,ll g,ll e)T{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Z5 m4(Ya,Y j3)Q6 at-gt[xo(Wd+V5,s.Gi+m.pg,s.Ei+Qw)]<=32 Wt x6(Yc){gt[xo(Wd,s.Gi,s.Ei)]=++at;}}vg;Xe vh[24][3],b5[24][3];Zx he{Y zi=0,yg=0,j4,ki,j5,z6=0,rr[Hk,bb[Hk;L rf[Hk,bf[Hk;Zz xw(){zi=0 Wt jp(Yc,Y q1){j4=Xq;ki=Us H x7 Q;X2(pl,N,rr);X2(vt,N,bb);rr[N]=bb[N]=-1e9;Z8<Ud;k++Ug=Xj,v=F[Vd;C e=Vi[u];x7[k]=pl[u]+vt[v]-(e&Yv*j4+(e Xz Qp x=Ud-V 1,N/Jv;X6(x7,x7+x,x7+Ud)H h=x7[x]+.035*ki X!z6)z6=h;Yp z6+=.22*(h-z6);yg=V.03*ki,z6);zi=.855;zi*=Xt.958-q1,0.,.16)*6.25;j5=.70*ki;Z u=0;u<=N;u++)rf[u]=L(rr[u]-yg),bf[u]=L(bb[u]);}Z0 L c3(S u,S v,Zj e)T{Y z=rr[u]+bb[v]-(e&Yv*j4+(e Xz;U L(zi*Xt z-yg,0.,j5));}Z0 Y wa(S x,S y,S z,S A,S qP,S qN,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q6 c3(x,qP,e)+c3(y,qN,f)+c3(z,A,g)-c3(x,A,h)-c3(y,qP,i)-c3(z,qN,j);}Z0 Y jf(Ya)T{if(!zi||Vw)U 0.;Yf=X3;S x=a?Hm-Kh,y=F[b-1],z=Ka],A=Hm],qP=F[b],qN=c+1<N?Ka+Kh;U wa(x,y,z,A,qP,qN,qd[x][qP],qd[y][qN],qd[z][A],Vi[x],Vi[y],Vi[z]);}}zr;Zx b6{Zx Way{X7 a,b;S f0;Hl hf{Way fl[2];};hf hg Q4;Zx wb{X7 i,j,x,y;};wb x6(Ya,S g J l=Vb,c=Vu,h=Uh;S zh=g==l?h:g==c?l:c,gu=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xo(zh-1),y=Xo(gu)Uu{(X7)a,(X7)b,(X7)x,(X7)y}Wt wc(wb u E xv)Uf(u.i,u.j),Uf(u.x,u.y)J5&h=hg[u.i][u.j]R n=2;Jd=0;X5 k<n-1&&(h.fl[k].a!=u.x||h.fl[k].b!=u.y))k++Zg;k;k--)h.fl[k]=h.fl[k-1];h.fl[0]={u.x,u.y,vg.at}Qp f4(Yc,S g,v1::nv*c2,S tc J a=F[g-1],b=F[g]J5&h=xv?hg[b][a]:hg[a][b]R n=2;Z v=0;v<n;v++Kb q=h.fl[v]X!q.f0)Yy S x=q.a,y=q.b;if(xv)Uf(x,y)R i=x<0?0:Yj[x]+1,j=y<0?N:Yj[y]X i==g||j==g)B W jf=Y7 p,S q,Jd E p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;if(k==q||k==p)U;c2[tc++]={p,q,k};}X j<N)jf(g,j,i);X0 i>0)jf(i,g,j);}U tc;}}kl;Zx Memo{Zx Cell{C xr;S f0;L j6;}gv[65536];C hh(Ya){C x=F[Vb]*509+F[Vu],y=F[X3]*509+F[Vu-1];C z=(Xo(Vb-1)+1)*509+Xo(Uh)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gw;Xe jr;Wh ku;J8 gx=5;Wh zx(Hu Qu,Y j6,Km,S q7 E q7==q6)ku=false,jr=8;C xo=gw.hh(Xu;W&m5=gw.gv[xo W0];L ny=j6;if(m5.f0&&m5.xr==xo&&vg.at-m5.f0<1024&&j6<=m5.j6+.024*z5)Wi k8=Jz;m2[q7]={Wd,s.Gi,s.Ei}J5 no=[]Vj{O}R v=Jm,m,k8,no)X v==w.qx)O ur(s,w,m,v);j6-=v*qa;S n0[3]={Vb,Vb+Uh-Vu,Uh}R g=-1;Y gy=1e5;W we=Y7 k E k<=0||k>=N)U;S x=F[k-1],y=Xj;Zj e=Vi[x]H z=(e&Yv*Xq-Hh*((e Vn*.001)-pl[x]-vt[y]X z<gy)g=k,gy=z;}P t=0;t<3;t Q5 k=n0[t];we(k);vh[q7][t]=Xo(k-1);b5[q7][t]=Xo(k);}Yd=q7+1;k<=q6 Vx Qe<3;j Q5 x=vh[k][j]X x>=0&&Xo(Yj[x]+1)==b5[k][j])we(Yj[x]+1)D g>0 Ug=F[g-1],v=F[g]R j5=I K1,m3)R n=I nn,nr[v])H qk=q7?-zv:0.,yh=Ws j7=q7?-zv-m0*z5:0.;Y wf=q7?m1*z5:0.;qw us,vi;S gz=N,g0=N Jx pz=q7&&!ku;Y Xw=qk,kj=0.;S ut=j5+n;S m6=ut?b4:0;v1::nv x9[64]R tc=zw.gs(s,g,x9,gx);tc=kl.f4(s,g,x9,tc);Ys)Xe ci[136],cj[136],ck[136]R ns=0;Yq*qK=F.Vh,*qJ=Yj.Vh;T rp*TO=Yi,*TP=Ym;Z t=tc;t--;Kb&o=x9[t]X o.i==o.j||o.i==o.j+1)B ci[ns]=o.i;cj[ns
]=o.j;ck[ns++]=o.k D m6 J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]P z0=0;z0<ut;z0 Q5 z=j5==n?(z0>>1)+((z0&1)?j5:0):z0,i=g,j=g;if(z<j5)j=qJ[pk[u*24+z]Xy];Yp i=qJ[ye[v][z-j5]]+1 Jx in=i>j;Yq a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*Uz i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qb,z=0,kf=1;t<m6;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-kf);ck[ns+1]=I h1[z],k1[z]+kf);ns+=use[z]X++z==ut)z=0,++kf;}}Z t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wj qQ=W1{}+524287;Xf sf=Xq,cf=Kd,pf=qa,sc=.72*z5,sl=zr.j4,li=zr.j5,st=zr.zi,rm=j6;Yq*lk=(Yq*)Vi,*jn=(Yq*)qd;W f5=[](VI x)AL{U Yr(x,VF);}J5 m7=[Kt,q-(q>0?W1{}+1:W1{}))Uu q==0?W1{}+N:x;}J5 yl=[Kt,q+(q==N))Uu q==N?W1{}+N:x;}J5 wz=[&](VI x,VI y,VI e)AL{VF z=(VF)qu(zr.rf,x)+(VF)qu(zr.bf,y)-f5(e&qQ)*sl+f5(W1((VU)e Vn)*2e-6f;z=z>0?z:(VF){}Uu z<li?z:(VF){}+li;};Ys)M L wg[136];M C Wq z7[17];{Xf gy=L(j7)-1e-6f;Qb;t<ns;t+=8){Wj qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),rb=qE<qI?qE:qI,hj=qE+qI-rb,qG=rb<K?rb:K,qO=hj>K?hj:K,qN=qE+qI+K-qG-qO;VI ok=(K!=rb)&(K!=hj)&~((qG==Vb)&(qO==Uh)&(qN==n0[1])Jb!w.z8)ok&=(f6(w.fx,qG)+qO-qN<=8)&(f6(w.fv,qN)+qN-qG<=8);Wj x1=m7(qE),y1=yl(qE),x2=m7(qI),y2=yl(qI),x3=m7(K),y3=yl(K);Wj f1=qu(jn,x1*505+y2),f2=qu(jn,x2*505+y3),f3=qu(jn,x3*505+y1);Wj l1=qu(lk,x1),l2=qu(lk,x2),l3=qu(lk,x3);T VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wj po=qu(TO,qE),pp=qu(TP,qE);VF m8=rm+f5(W1(A&(VU)qQ)-W1(qC&(VU)qQ))*sf-f5(W1(A Vn-W1(qC Vn)*2e-6f-(f5(qu(TO,K)-po)*f5(qu(TP,qI)-pp)-f5(qu(TP,K)-pp)*f5(qu(TO,qI)-po))*cf;if(Hn)m8+=pf*f5(qu(Jh,qO)-qu(Jh,qG)Jb st){ok&=m8+sc>gy;m8+=st*(wz(x1,y2,f1)+wz(x2,y3,f2)+wz(x3,y1,f3)-wz(x1,y1,l1)-wz(x2,y2,l2)-wz(x3,y3,l3));}*Yl(wg+t)=m8;z7[t>>3]=m9(ok&(m8>gy));}}Qb;t<ns;t+=8){for(C f=z7[t>>3];f;f&=f-1 E wg[t+Up(f)]<=L(j7)-1e-6f)B Yq q=t+Up(f),i=ci[q],j=cj[q],k=ck[q],a=I K2,b=V K2,qG=I a,k),qO=V b,k),qN=a+b+k-qG-qO;Yq xi=i?qK[i-Kh,yi=i<N?qK[i]:N,xj=j?qK[j-Kh,yj=qK[j],xk=k?qK[k-Kh,yk=k<N?qK[k]:N;T ll po=TO[i],pp=TP[i];qw h;h.a=qG;h.b=qN;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vi[xi]+Vi[xj]+Vi[xk];h.pg=S(A&Yv-S(qC&Yv;h.ph=S(A Vn-S(qC Vn H m8=j6+h.pg*Xq-.000002*h.ph-h.dC*Kd;S d=w.zh(h)H b7=0;if(zr.zi E m8+qa*d+.72*z5<=j7)B m8+=b7=zr.wa(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vi[xi],Vi[xj],Vi[xk])D m8+qa*d<=j7 Ue p=Jm,h,d,Y7 z){U m8<=qa*z+j7;}Jb p==w.qx||m8<=qa*p+j7 U8 f7=j6+xz(s,h,1,qf)+b7;Y j3=f7-qa*p;if(j3<=j7)B array<ll,3>xr{Wd+h.dC,s.Gi+h.pg,s.Ei+h.ph}R ix=q7;X5 ix<=q6&&m2[ix]!=xr)ix++X ix<=q6)B if(j3>0 E vg.m4(s,h,j3)||!ql(s,h))B W b8=kl.x6(s,h,g)X q7&&jr){--jr;if(zx(s,w,h,p*qa,Wx(b8);Ye}}kl.wc(b8);ur(s,w,h,p);Ye}{W n5=Y7 x,S y,Zj e E x==N||y==N)U 0.;Y q=Wv Uu q-(e&Yv*Xq+Hh*((e Vn*.001);}H c2=V{n5(xi,yj,e1),n5(xj,yk,e2),n5(xk,yi,e3)});j3+=I wf,y8*c2)X j3<=(pz?Xw:qk)Ue x=qK[qG],y=qK[qO-1]X np-fz[x][y]<vf)j3-=y9*z5;if(j3<=(pz?Xw:qk)||!ql(s,h))B if(j3>qk E pz)vi=us,Xw=qk,kj=yh;qk=j3;us=h;yh=f7;gz=x;g0=y;}X0 h.a!=us.a||h.b!=us.b||h.c!=us.c){vi=h;Xw=j3;kj=f7;}j7=V j7,(pz?Xw:qk)-wf);}}Y9 us.b){b6::wb fl=kl.x6(s,us,g)X zx(s,w,us,yh,Wx(fl);Ye}fz[gz][g0]=np;if(vi.b&&!ku){ku=J6 b6::wb fl=kl.x6(s,vi,g)X zx(s,w,vi,kj,Wx(fl);Ye}}}}qw n6;n6.a=Vb;n6.c=X3;n6.b=n0[1];n6.dC=-V5;n6.pg=-m.pg;n6.ph=-Qw;ur(s,w,n6,-v);m5={xo,vg.at,ny};O}Zx ta{S w0=0,n Q,zo Q;Zz jp(Yc){++w0 Xg Ug=Xj,v=Xo(k+1)X n[u]&&zo[u]==v)n[u]++;Yp n[u]=1,zo[u]=v;}}Y zi Yx Q6 n[a]&&zo[a]==b?Jg Y(n[a])/
V w0,1)):0.;}}xm;Zx wh{using b9=Zm;J8 qQ=3841,qL=8192,K=12288,qI=4096;Zx Arc{X7 v,kh;Hl db{S hl,qr;Y wg;Hl hn{b9 xr;S tb;ll ym;b9 rc;Hl Map{hn v2[qQ+1]R qm=Je jd[qL]={};Xv W2[4][qI],qr[4][qQ+1];Zz xw(){qm=0;Ut(jd,0,Yz(jd));Ut(W2,0,Yz W2)Qp qj(b9 x){C g=(x*0x9e3779b97f4a7c15ull)>>(64-13);X5 jd[g]&&v2[jd[g]].xr!=x)g=(g+1)&(qL-1)Uu g Qp jf(b9 x,b9 rc=0 J&i=jd[qj(x)]X!i){i=++qm;v2[i]={x,-1,0,rc}P b=0;b<4;b++Kb&w=W2[b][(rc>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}U i;}}td[2];db g1[2][K];Arc te Q[K];Xv p[qQ]Q;b9 xr Xn,w5[qQ],tag Q,tf[qQ]R n=Je size=3840;Y q9=0.283,qr=q9;wh(){RNG r(93979)P z=0;z<512;z++){xr[z]=(Kc&~511ull)|z;if(z<505)tag[z]=Kc&~(b9(qI-1)<<((z&3)*12));}}Zz ng(Yc,Y q1 E q1<qr||n>=size||n>=qQ-1)U;X2(F.Vh,N,p K0);qr+=(.985-q9)/size Wt uu(Z4,Y jz,S yo=0,Y qf=1.){X2(F.Vh,N,p[n])R r=n+1-yo Y0(w5,r,0)Y0(tf,r,0);Map*x=td,*y=td+1;db*u=g1[0],*v=g1[1];x->xw();x->v2[x->jf(0)].tb=0;u[0]={N,-1,0}H j4=Wf;Y qk=Qz;S end=-1,ho=-1;Y zm=0;W w=[&]Yx{Zj h=qd[a][b]Uu(h&Yv*j4-(h Xz;}R by[qQ]Xg E!(k&3)&&Yt>jz)Yy y->xw()P j=0;j<r;j Q5 v=p[j+yo][k];w5[j]^=xr[v];tf[j]^=tag[v];by[j]=y->jf(w5[j],tf[j])Qp q=Je bw=Xj,yz=k?F[k-Kh;zm+=w(yz,bw)Wz[k]*x8[bw]*qv*qf;Z h=1;h<=x->qm;h++){hn&xf=x->v2[h]X xf.tb<0)B Z b=0;b<4;b++)Z t=y->W2[b][(xf.rc>>(12*b))&(qI-1)];t;t=y->qr[b][t]){b9 q3=xf.xr^y->v2[t].xr;S z=q3&511 X(z&3)!=b||z>=N||q3!=xr[z]||lo[z]>k||hi[z]<k U8 f7=-1e30;S arg Yu i=xf.tb;i>=0;i=u[i].qr Wr f=u[i].wg+w(u[i].hl,z)X f>f7)f7=f,arg=i;}f7-=xf.ym*x8[z]*qv*qf;hn&to=y->v2[t];to.ym=xf.ym+qR[z]X q>=K)B te[k][q]={(X7)z,(X7)arg};v[q]={z,to.tb,f7};to.tb=q;if(t==by[r-1]J zo=k+1<N?F[Vd:N;Y f=f7-zm+w(z,zo)-w(bw,zo)X f>qk)qk=f,end=k,ho=q;}++q;}Y9!q)Yy Uf(Q7;Uf(x,y)D end<0)U;W p3=F;Yd=end;k>=0;k--Kb a=te[k][ho];ho=a.kh;p3[k]=a.v D zy(p3)&&d7(p3)>s.qD()+Qz E ju(p3)<=qP)s.xw(p3),U3 X0 qf<2.5&&Yt<jz)uu(s,jz,yo,qf==1.?1.5:2.5);}}};M wh fm;Zx Flow{Zm wi Q[8]={};Xv kh Q={},k9 Q={}R wj=Ws ur=1.,hp=1.,uv=1.,uw=-1.;Zz p4(Yc,Y qs J hq=0,jf=0,g3=0 Xg Ug=Xj,v=k==Ud?N:F[Vd;Zm&jd=wi[u][v/64],h=Jc(v&63);hq+=v!=kh[u];jf+=!(jd&h);jd|=h;g3+=I 12,abs(k9[u]-k));k9[u]=k;kh[u]=v D++wj==1)U;Y z=hq+.03*N;ur+=.2*Q3(hq)/N-ur);hp+=.2*(jf/z-hp)H tj=Xt g3/(9.*z)-(1.23-.46*qs),-.55,.55);uv=exp(0.5625*tj)H n7=hp;if(uw<0&&qs<jq&&qs>=.18&&n7<0.07){uw=qs;jq=qs;}}}vv;Zx tk{S yp=1,n9=12,g4=5;S g5=2048,uj=5;Y w1=.35,q9=.28;Zx tl{ll zd;Y xr;S mc,j3,g6,q3;Hl hr{tl a[16]R n,cb;Zz cz(tl q J j=n++;X5 j&&a[j-1].xr<q.xr)a[j]=a[j-1],--j;a[j]=q;}Hl f8{Hj;S ht=0,q3=Ws zl=0,xr=0;};Xc cd(Y amp,C uh,S u,Kl amp*y7[((uh^C(u*509+v))*0x9e3779b9u)W0];}Z5 ce(Yc,T qb&w,S h,Km,Y xa,Y f9,C uh,f8&p3){hr x5[41],zt[41]R wk[2]={};X8 j4=Wf Jx dd=jt+s.G>=1.;Yq f=F[h-1],t=F[h];C z6=qd[f][t]P za=0;za<2;za Q5 n=za?N-h:h;W cg=za?zt:x5;Z vj=0;vj<=I n-1,n9);vj Q5 i=za?h+vj:h-vj;S u=za?Vc:Wb X V7(u,h-1+za)>8||(!vj&&yp==2))B W&q=cg[wk[za]];q.n=0;q.cb=u X!vj)q.cz({0,0,h,0,0,0});Yp Z jh=1;jh<=I n-vj,g4);jh Q5 c=za?i+jh:i-jh;Hj;Vb=za?h:c;Vu=i;X3=(za?c:h)-1 X!ql(Xu)Yy S q3=Jm,m,Jz,[]Vj{O}Jb q3==w.qx Ue p=c?Ka-Kh,d=c<N?Ka]:N;C k8=qd[p][d]+qd[Wb][Vc];C x4=za?qd[p][t]+qd[Wb][d]:qd[p][Vc]+qd[f][d]R g=S(x4&Yv-S(k8&Yv,r=S(x4 Vn-S(k8 Vn;ll df=(Yi[Uh]Wz Qc*(Ym[i]W4[Vb])-(Ym[Uh]W4 Qc*(Yi[i]Wz[Vb]);q.cz({df,g*j4-r*.000002-df*Kd-q3*qa,c,g,r,q3})D q.n)++wk[za];}}Qg<wk[0];a++)Z b=0;b<wk[1];b++Kb&x=x5[a]J5&y=zt[b]R u=x.cb,v=y.cb X(u==f&&v==t)||(yp==3&&u!=f&&v!=t))B C e=qd[Vo
R g=S(e&Yv-S(z6&Yv,r=S(e Vn-S(z6 Vn H tn=g*j4-r*.000002+xa;Y tq=cd(f9,uh,Q7 H vk=Qr;Z7<x.n;Uv{W&l=x.a[i]X dd&&l.xr+y.a[0].xr<vk)Yy Qe<y.n;j++Kb&z=y.a[j]X dd&&l.xr+z.xr<vk)Yy Hj;Vb=l.mc;X3=z.mc-1;Vu=U2+1;m.j=X4;m.pg=g+l.j3+z.j3;Qw=r+l.g6+z.g6;V5=l.zd+z.zd;S q3=l.q3+z.q3;Y d=U6,qf)-qa*q3;if(d+xa<=0 U8 qy=d+xa+tq;if(qy>p3.xr)p3={m,h,q3,d,qy},vk=Qr;}}}U p3.ht!=0;}Xi dh(Hu f8&p3 Kb&m=p3.m;S h=p3.ht;W b=F.Zy X Vu<h)rotate(b+Vb,b+Vu,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uh);J0 Uq);w.jp(s,m,p3.q3);}Z5 g7(Um J h=1+Xd(Ud)X xd&&Xd(8)<uj)h=I Ud,Yj[Qq]+1);f8 a;C uh=Kc X!ce(s,w,h,Ur,vc[uh&4095]/z4,w1/z4,uh,a))O dh(s,w,a)X!Hn)U3 Ye}};Xi jl(Yc){Qg<N;++a){y4[a]=-1e9;Z c:q8[a])y4[a]=V y4[a],sv(a,c)Vg(a,c)-k5*vt[c]);}}Xi ch(Z4,qb&w,C qe){xv=!xv;Uf(qR,x8);Uf(km,xq);Uf(kw,ko);reverse(ua.Zy,ua.W6);Xa J l=lo[i];lo[i]=Ud-hi[i];hi[i]=Ud-l;yw[i]={S(qR Qc,Qo};Uf(pl[i],vt Qc;xc[i]Yu j=0;j<i;j++){Uf(SR[i*N+j],SR[j*N+i]);Uf(jk[Vp,jk[j]Qc;Uf(br[Vp,br[j]Qc;Uf(qo[Vp,qo[j]Qc;Uf(fz[Vp,fz[j]Qc;}}Qb;t<Xp;t Q5 a Q Y0(a,N,-1)P Z3{S v=X9[t]X v>=0)a[v]=u;}W3 X9[t]=a[u];}qg.vy()J5 g8=[&](qc&x){reverse(x.p.Zy,x.p.W6);x.Wa;};Uf(zb,zg)X xm.w0){ta mf{};mf.w0=xm.w0 Y0(mf.zo,N,-1 Vs a Q5 b=xm.zo[a]X b>=0)mf.zo[b]=a,mf.n[b]=xm.n[a];}xm=mf D vv.wj J k8 Q Y0(k8,N,N Vs a++){k8[vv.kh[a]]=a;vv.k9[a]=Ud-vv.k9[a];}X2(k8,N,vv.kh Vs a++){vv.wi[a][N/64]&=~(Jc(N%64))P b=0;b<a;b++Kb&x=vv.wi[a][b/64]J5&y=vv.wi[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jc(b%64),y^=Jc(a%64);}}}g8(s);g8(je);w.xw(s)Xg)Jh[Vd=Jh[k]+w.qO[k];Z7<fm.n;Uv reverse(fm.p[i],fm.p[i]+N)R dj Q,dk Q;W3{S a=Qa,b=We P v:km[u])a=V a,X4+1)P U4)b=I b,X4-1);dj[u]=a;dk[u]=b;}X8 wa=.47,dis=.65,zd=.72;W3 Z Vk v++)if(qo[Vo>-100. J i=U2,j=X4;W wl=Y7 a,Jd,S d J q2=k-(d<k)H u9=Y((Yi[k]Wz[d])*x8[a]-(Ym[k]W4[d])*qR[a])*qv;S kf=V 0,V dj[a]-q2,q2-dk[a]))Uu zd*Xt u9,-.4*z5,2.*z5)+dis*z5*Jg.24*kf);}H r6=I wl(u,j,i),wl(v,i+1,j));qo[Vo=sv(Q7*s.qn-Hh*rv(Q7-.075*br[Vo-wa*(r6+z5*.55*abs(i-j)/N);}jx(H4);s.Wa;je.Wa;jl(s);k7(s);}J8 v3=32,wm=5;Y8 Y w2=.29,ts=1.3;Wh hu(Um Ug=Xd(N)X xd&&Xd(3)Ju)u=Qq R Hd(Xd(3)Ju&&nr[u]){v=u;u=U7,5))]Qp b=U2+1,c=X4 X b+2>c)Wi l=I b,1+Xd(wm)),q=I N-c,1+Xd(wm)Jb Xd(2))l=zg[u]X Xd(2))q=zb[v]R a=b-l,d=c+q;if(a<0||d>N)Wi fj=V{b+1,Qa-4,U9-5}),fk=I{c-1,We+6,U1+5}Jb fk<fj)O ll qG=Wn,qB=Yi[d]Wz[c],qK=Wo,qJ=Ym[d]W4[c]R Ve[d-1],i=a?Hm-Kh,j=d==N?N:F[d],f=F[b],t=Ka-1];C jf=qd[i][f]+qd[t][j]+qd[Vo;C sub=Vi[i]+Vi[u]+Vi[t]+Vi[y]H ul=ts/z4;Y qk=0;tk::f8 p3;Z h=fj;h<=fk;h Q5 k=F[h-1],z=F[h];C A=jf+qd[k][x]+qd[y][z],B0=sub+Vi[k];Hj;Jl=b;m.j=c;X3=d-1;m.pg=S(A&Yv-S(B0&Yv;Qw=S(A Vn-S(B0 Vn;V5=(Yi[h]Wz[b])*qK-(Ym[h]W4[b])*qG+(Ym[c]W4[h])*qB-(Yi[c]Wz[h])*qJ;Y kj=vc[Kc&4095]*ul;Y rd=m.pg*Wf-Qw*2.e-6-V5*Kd+kj;if(rd+qa*Jz<=qk)B qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;W no=[]Vj{O}R x5=Jm,p,w.zh(p),no)X x5==w.qx Ue zt=Jm,p2,w.zh(p2),no)X zt==w.qx U8 q3=U6,qf)+kj-qa*(x5+zt)X q3<=qk||!ql(s,p)||!ql(s,p2))B qk=q3;p3={m,h,x5+zt,q3,q3}D!p3.ht)O tk::dh(s,w,p3)X!Hn)U3 Ye}Zx Drift{X7 hv[32]Q;S at=Ws tt=-1;Y p4(Yc,S n,Y ba,S jv,Y vl,Y jj J v4=0,xo=at++%n;Xa Ug=Vc,v=Xo(i+1);v4+=hv[xo][u]!=v;hv[xo][u]=v D at<=n)U 1.;Y v5=(v4+.05*N)/(jv+.05*N)H bw=(N*(1.-exp(-vl*8192*n*.46/N))+.05*N)/(ba+.05*N)H rel=Xt v5/bw,.35,2.5)X tt<0)tt=rel;tt+=.17*(rel-tt)Uu pow(tt,jj);}}tu;Zx Purse{Y c Q,p Q,g9 Q,bb Q;Zz x4(){X2(pl,N,g9);X2(vt,N,bb);X2(pl,N,c);X2(vt,N,p)Wt tv(){X2(g9,N,pl);X2(bb,N,vt)Wt cl(
Yc Wr xs=.05;Y um=.92;Y kn=.1;Z i=1;i<N;i++Ug=Wb,v=Vc;C q=qd[Vo H cm=(q&Yv*Xq-(q Xz;Y c4=cm-c[u]-p[v]H d=xs*Xt c4,-z5,z5)H r=.5;c[u]+=r*d+kn*xs*(g9[u]-c[u]);p[v]+=(1.-r)*d+kn*xs*(bb[v]-p[v])Jw y=0;Xa){pl[i]=g9[i]+um*(c[i]-g9 Qc+y*.5;vt[i]=bb[i]+um*(p[i]-bb Qc+y*.5;}}}vm;Zx hx{Y vn=-0.9926;Z5 cn(Ya,Y rd,Y xa,Y q1,Xx yq,Z5 hy,T qb&w,Y qa E rd+xa<yq-1.78*z5)O W x7=Ku=qd[x][y]Kv)/z5;};Yf=Uh;Y d0=x7(a-1,b),d1=x7(b-1,c),d2=x7(c-1,a)H h=V{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})H q=(rd+xa)/z5;Y xr=(0.37025)*(1.)+(0.1487)*(q1)+(1.2146)*(1./(z4*z5))+(0.09235)*(Jg xa/z5))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xt V5*Kd/z5,-1.,1.))+(-0.46725)*Q3(q1>=jq))J5 wx=Ku=Vi[x]Kv)/z5;}H p0=wx(a-1,a),p1=wx(b-1,b),p2=wx(c-1,c);xr+=(1.4348)*(V{p0,p1,p2}));xr-=(0.273175)+.9926;Z5 tw=xr>=vn;vn=Xt vn+.0022*(tw-(.72*(.45+q1))*hy),-6.,2.)Uu tw;}}bc;Zx re{J8 jg=8;S at Q,yr=0,n=0,vh Q;qc ww;qb bd;Zz js(S u E u>=0&&at[u]!=yr)at[u]=yr,vh K0=u Wt cp(V6&r){++yr;n=0;js(xd&&!(jg&Jv?Qq:Xd(N))R ut=I N,jg&1?8:jg&2?55:20)X jg&4 J l=Xt Yj[vh[0]]-Xd(ut),0,N-ut)P j=l;j<l+ut;j++)js(F[j])Uu;}Qb;n<ut&&t<n;t++Ug=vh[t],a=U2,v=Xo(a+1)X jg&8){js(v);js(Xo(a-1));}Qe<3;j++E K1 J y=pk[24*u+Xd(I 6,K1))]Xy;js(Xo(Yj[y]-1))D v>=0&&nr[v])js(U7,6))])D Xp J y=X9[Xd(Xp)]X y>=0)js(Xo(Yj[y]-1));}}}Z5 kr(V6&r,Qu Ug=vh[Xd(n)],i=U2+1,j;if(i<N&&nr[Vc]&&Xd(2)J v=Vc;j=i;i=Yj[U7,7))]]+1 U0{S Hd(Xp&&Xd(6)Ju)v=X9[Xd(Xp)U5 j=X4 D i==j||i==j+1)O Z5 za=Xd(2)R jh=Xd(2)?1:Xd(2)?1+Xd(5):za?zb[F[j]]:zg[Wb]X i<j){Vb=za?i:V 0,i-jh);Vu=za?j:i;X3=(za?I j+jh,N):j)-1 U0{Vb=j;Vu=za?I i-1,j+jh):V j+1,i-jh);X3=i-1 D Vu==Vb||Vu>X3)O zz(Xu;Ye}S fy(Um,Y q4){cp(s,r)R tx=jg&16?256:jg&64?4096:1024;S wn=0,p5=0;ww=s;bd=w;W jk=[&](){U s.qD()-qa*Hn-(qf-1.)*Wd*qv;}H Q0=jk()H k8=zv;Z8<tx;++k E!(k&255)&&Yt>q4)Yy Y t=(jg&128?.95:jg&256?2.85:1.78)/z4;t*=V.12,1.-Y(k)/tx);Hj X!kr(s,r,m)Ue zh=Jz H xg=U6,qf)H j6=xg+vc[Kc&4095]*t X!(jg&512))j6+=zr.jf(Xu X j6+zh*qa<=-(jg&1024?.6:.28)*z5||!ql(Xu Ue d=Jm,m,zh,[]Vj{O}Jb d==w.qx)B if(j6>d*qa E vg.m4(s,m,j6-qa*d))B ur(s,w,m,d)U0{zv=t*ve;q6=vd X!zx(s,w,m,j6,Ur,q6))B}++wn;Ht X!Hn)qp(s)H q=jk(Jb q>Q0){ww=s;bd=w;p5=wn;Q0=q;}Y9!(jg&2048)||!wn){s=ww;w=bd U0 p5=wn;zv=k8;if(p5){Ht;}U!!p5;}}j8;Xc ty=.5;Xi cq(Z4,RNG&zk,Y q4,Y w1=Uo,Y mu0=Hg E w1>.5&&N>=50)jo(Uo/V Uo,jt+s.G));T0_=__builtin_ia32_rdtsc();vm.x4();zr.xw()H vo=.12;X8 ea=0.11,tz=1,t1=0.982,CH=0.059,hz=.058;Yq yp=1,kk=4,uj=6;X8 cr=1.82,w3=.35,h0=0.747;gl=2;gm=.6;Y qq=1./pe;ja=29000/(qq*100+Hh);V9){xc[i]Yu Z2++j)jk[Vp=S(ja*(qq*sv(K2-Hh*rv(K2));}ja*=qv;X8 eb=0.874,mv=1.4,rho=.27,ct=.05;Y tt=-1;S ux Q;Xa)ux[Vc]=Xo(i+1)R t2=8;Yq ec=256;bx=1.18;v0=1;gq=7;bz=5;if(N>=50)for(Y&d:y7 Wr u=(Vm(1048576)+.5)/1048576.;d=-log(-log(u));}y8=.82;m0=.34;m1=.7;z5=Us;vd=12;ve=1.63;b4=30;m3=5;jq=.039;X8 cu=0.76,ed=1,bg=1.5;Yq mg=8;y9=.30;vf=3;X8 ee=2.52;nn=m3;if(nn&&N>=50)zq()H qs=0;X8 h2=ee*1.875,dm=.018;Yq ef=7;uq=4;py=6;ms=4;mt=r7;Z7<4096;Uv vc[i]=-log((i+.5)/4096.);ga=13;pn=4;mp=2;r7=6;mr=6;gb=1.5;yz=.06;gf=.05 Jx t3=N>=20,qz=w1>0.5;if(qz){Xp=qg.qj=0 Y0(zb,N,1)Y0(zg,N,1)Jw z3=0.001+38.0*I 0.01,s.qn)H T0=t3?z3*(qz?0.38:0.135):w1*u8(s,zk,1)H h3=t3?z3*0.055:T0*1e-4;Y z4=Uo/T0,h4=Hg;long zo=Ws q9=Yt X w1>.5)q9-=ty/(1-ty)*(q4-q9)H cv=Uo/V 1e-9,q4-q9);U3 long zn=0,q5=0;qb xu;qc eg;Y t4=Yk;S eh=0 Zg T W&jd:xq)eh+=S(jd Y6);T C qe=N<50?0u:(4*eh<N?6:13);Yq fq=
15-yp;if(qe)mo(qe),s.Wa;F.reserve(N+16);Z5 j9=W7&&Wd<=qP;if(j9){fill_n(xu.zj,N,4);xu.xw(s);xu.z8=J6 W3 if(Qa||We!=Ud)xu.z8=Zo}Y p6=Uo;S zs=0;X8 ei=(W7)?j2(s):Hg;Y qa=Hg,qf=Uo;W ka=[&](){j9=Zo if(!Wm)U;W p=pd(F)X zy(p)&&ju(p)<=qP)s.xw(p);Yp s=je;Wm=0;U3}R p7=0,h5=0,ej=Ws v6=.625;Y wo=.385;constexpr Y h6=.92,t5=1.1,t6=.28;constexpr S bh=15;RNG ys(zk.s^0xd6b88aa9476ULL);M tk bi;RNG t7(zk.s^0xabb195c18ULL)Zg;;q5++E(q5&255)Ju Wr t=Yt;np=1+vf+S(q5>>10)X t>q4)Yy Y q1=(t-q9)*cv;qs=q1;vd=q1<.44?12:12;t2=q1<.42?10:11;mp=3+(q1<.45?-1:1)*1;TK(0)if(j9&&q1>=wo&&q1<.956&&!(q5&16383)){wo+=.25;vo=q1;vm.tv();ch(s,xu,qe);zw.xo();vm.x4();t4=-1e20;W t8=[](W jd J kh Q Y0(kh,N,-1);Xa)if(jd[i]>=0)kh[jd[i]]=i;X2(kh,N,jd);};t8(ux);Z8<I bh,tu.at)Vx t8(tu.hv[k])D j9&&q1>=vo){vo=q1+.052;if(q1>=.12&&q1<.959)zr.jp(s,q1);Yp zr.zi=0.;}TK(9)if(j9&&j8.jg&&q1>(j8.jg&4096?.58:.12)&&q1<.958&&!(q5&(j8.jg&8192?4095:j8.jg&16384?32767:16383))){zn+=j8.fy(s,xu,ys,z4,Ur,q4);}TK(3)if(j9&&q1>=w2&&!(q5&(v3-1)))Qe<V 1,256/v3);j++)zn+=hu(s,xu,zk,z4,Ur);TK(2)if(j9&&bi.yp&&q1>=bi.q9&&q1<.982&&!(q5&(bi.g5-1))&&bi.g7(s,xu,t7,z4,Ur))++zn;TK(4)if(W7&&q1>=.08+xm.w0*.15)xm.jp(s)X W7&&!(q5&16383))vv.p4(s,q1)X W7 E!fm.n&&q1>=fm.qr){vm.tv();jo(s.qn);jx(H4);vm.x4();}fm.ng(s,q1)D W7&&q1>=v6&&q1<.975&&!Jn){v6+=.085;qc b=je;Y f=kg;fm.uu(b,q4,V 0,fm.n-960)Jb kg>f+Qz&&kg-s.qD()+qa*Wm>(qf-1)*(je.zd-Wd)*qv){s=je;s.Wa X j9){Wm=0;xu.xw(s);}}}TK(5)if(N>=20&&(q5&16383)Ju E!q5||(q5&Xl==0)jl(s);k7(s)D qe E q1>=.03 E!(q5&4095))vm.cl(s)D K3)ke(s,zk)X qz&&(q5&4095)Ju Wr f=s.qD()-qa*Wm;if(f>t4){eg=s;t4=f D(q5&(zw.xy?32767:Xl)Ju E zw.xy&&Xp==16 E!(p7%8))qg.qj=12+ej++%4;X0!(p7%2))qg.qj=6+h5++%6;Yp qg.qj=p7/2%6;}p7++;qg.ng(eg,t4);zw.xo();t4=Yk;}Y9(q5&511)Ju Ug=Uz q5>>8)%N);mj(s,u);mj(s,(u+1)%N);un(s,u);un(s,(u+1)%N);mm(u,qe);mm((u+1)%N,qe)D qz)qf=Uo+w3*ei*V Hg,Uo-q1/h0);X0 mu0>Hg)qf=Uo+mu0*V Hg,Uo-1.2*q1)D j9 Wr u=q1/t1;if(u>=Uo)ka();Yp{if(q5&&!Wm)++zs;if(q5&&K3){p6=Xt p6*exp(.10*(CH*.18-zs/32.0)),.04,4.0);zs=0 X!xu.z8&&(q5 Xy)Ju)xu.nk(s);}qa=z3*.075*.25*p6*pow(2.0/.075,u*u);}Y9 t3&&q5&&K3 Wr h7=(zn-zo)/8192.0;Y ek=qe&&qz?hz:0.01;Y vl=cr*(qe?1.2:Uo)*(qz?0.019:0.003)*pow(ek,q1*(1+ea*(1-q1))*tz)R p8=0;Xa J&h=ux[Vc],v=Xo(i+1);p8+=h!=v;h=v Jw ba=N*(1-exp(-mv*vl*8192/N))H v5=p8/(ba+.02)X W7){v5*=vv.uv;if(q1>=t6)v5*=t5*tu.p4(s,bh,ba,p8,vl,h6)D tt<0)tt=v5;tt+=(v5-tt)*rho;Y xs=Xt-ct*log(.025+eb*tt+(1-eb)*h7/(vl+1e-6)),-.06,.06);h4=Xt h4+xs,-1.8,Uo);zo=zn;}z4=Uo/(T0*pow(h3/T0,q1)*exp(h4))D!(q5&255))TK(6)zv=ve/z4;Hj;Y zm=-1;if(qe&&q5%ec==0 E!mz(Qf,z4,qf,j9?qa:0,zm))B}X0 qe&&(zk.s>>60)<(C)yp E!((zk.s&7)?gn(Qf,kk,uj):r3(Qf,kk,uj)))B}X0 qe&&Uz zk.s>>60))<yp+fq E Vj(zk.s>>48&15)<t2 E!fan(Qf,z4,Ur*I 10,Wm),zm))B}X0!gk(Qf))B}X0!kr(Qf,qe)U8 d=U6,qf)X j9){d+=zr.jf(Xu R k8=xu.zh(m)H xa=Ja;W t9=[&]Q3 yq E Vw||qs<dm)U;Y uy=xa*(ee+qs*qs*h2)X qs>=jq+.01&&d+uy<=yq&&Uz zk.s>>34)&15)<mg E d+uy+bg*z5<=yq&&d+xa+1.78*z5<=yq)U;W x7=Y7 a,S b E a<0||b>=N)U 0.;S Ve[b];Zj e=qd[x][y]Uu Wv-(e&Yv*Xq+(e Xz;}H c2=V{x7(Vb-1,Vu),x7(X3,Vb),x7(Vu-1,Uh)});uy=ed*uy+cu*c2 D bc.cn(s,m,d,xa,qs,z4,qf,yq,d+uy>yq,xu,qa)&&ql(Xu){q6=qs>=jq?vd:0;TK(7)Z5 ok_=zx(s,xu,m,d+xa,Ur,q6);TK(1)if(ok_){Ht;++zn X!Wm)U3}}}X d+xa+qa*k8<=0){t9(0);B}W x0=Y7 x){U d+xa<=qa*x;}R q3=xu.xg(s,m,k8,x0)X q3==qb::qx||x0(q3)E!Vw&&qs>=dm J z0=F[Vb],z1=F[Vu]R pay=xu.z8?0:xu.qo[Vb]*xu.qt(z0,Vb+Uh-Vu)+xu.qo[Vu]*xu.
qt(z1,Vb);t9(qa*(pay-k8));}B}if(vg.m4(s,m,d+xa-qa*q3))B if(!(Vw==2?uk(Xu:Vw?xx(Xu:ql(Xu)E!Vw&&S(zk.s>>50&15)<ef&&r8(s,m,xu,xa,Ur,zk)){zn++X!Wm)U3}B Y9!Vw){Z5 em=Zo if(qs>=jq&&qs<=.953&&d<qa*q3){q6=vd;TK(7)em=zx(s,xu,m,qa*q3,Ur,q6);TK(1)Y9!em)ur(s,xu,m,q3)U0{xe(Xu;xu.jp(s,m,q3);}Ht U0{if(d<0&&d+(Ja)<=0)B if(!jy(Xu)B xe(Xu;}zn++;TK(7)if(!Wm&&(d>0||j9||qf!=Uo)&&Wd<=qP)U3 TK(8)}vm.tv();ka();U3 xd=0;}M uint16_t uz Q4;Xe kb=0;Q2 dn(Ji b E a<0||b<0||a>=N||b>=N||!kb)U Hg;U I Uo,Y(uz[a][b])/kb);}LX Xi fa(Z4,Y q4){Yo>v7(N),u0(N);Z5 kc=J6 X5 kc&&Yt<q4){kc=Zo Qg<N&&Yt<q4;a++)Z jh=1;jh<=4;jh++)Z h8=0;h8<2;h8++)Z d=1;d<N;d++){Hj;Vw=0;if(h8==0){Jl=a+jh;X3=Vu+d-1 U0{Vu=a;X3=a+jh-1;Vb=a-d D Vb<0||X3>=N||Vu>X3)Yy zz(Xu X U6)>Qz&&jy(Xu){xe(Xu;kc=J6}Y9 Yt>=q4)Yy V9 J fs=N,lp=-1;Z v:xq[Vc])fs=I fs,X4)P u:km[Vc])lp=V lp,U2);v7[i]=fs;u0[i]=lp;}Qg+2<N&&Yt<q4;++a J x=Hm],h9=I{Ud,hi[x],v7[a]-1})P c=a+2;c<=h9;++c J y=Ka]X lo[y]>a||u0[c]>=a)B Hj{};Vw=1;Jl=-1;X3=c;vx(Xu X U6)>Qz&&jw(Xu){xe(Xu;kc=J6 Yy}}}}U3}Xi fn(qc&xh,Wc&vw){qc xl;xl.xw(vw);Z5 fb=xh.zd>qP?xl.zd<xh.zd:xl.zd<=qP&&xl.qD()>xh.qD()+Qz;if(fb&&zy(vw)){xh=std::move(xl);qp(xh);}}HX AI VF sa(Uw s){VF a[4];Z7<4;Uv a[i]=Yg(s[2*i],s[Q9{0,8,1,9,4,12,5,13})+Yg(s[2*i],s[Q9{2,10,3,11,6,14,7,15});Z7<2;Uv a[i]=Yg(a[2*i],a[Q9{0,1,8,9,4,5,12,13})+Yg(a[2*i],a[Q9{2,3,10,11,6,7,14,15})Uu Yg(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yg(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zz bj(L*o,Xf*t,Yq*ix,S n){Z7<n;i+=8)*Yl(o+i)=(VF)qu(t,*(Wj*)(ix+i));}AI VF sb(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yr(t+200.5f,VI)-200;VF r=(t-Yr(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF se(VF x){VI i=W1 x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Yr((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI L hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI L hm(VF s){L x=s[0]P i=1;i<8;Uv x=V x,s[i])Uu x;}Zx xp{L en=50;J8 qH=511;W8 qS Xn Xn,qF Xn Xn,vp Xn,es Xn,el Xn,fo Xn,qQ[512*Ky;L*al,*be,*g,*z6,*tm;Ux dq;S KS=0,K=0;Ys)S ra Xn,ca Xn H fc Q,eo Q,xt=10,ki=1,zu Q,rg Q,qM[Hk,qJ[Hk,mu=1,cw=0,t0=Je ep=0,qj Q,k0=-1;Yo>in[Hk,vs[Hk;Zx sg{S a,b;Ux f,h;};Zl<sg>pr;Ux er,et;S fd[Hk;Zz fe(Yq*p){qM[0]=0 Xg)qM[Vd=qM[k]+qR[Ui];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Vd+x8[Ui]Wt bk(Y b){xt=b;Ut(qS,0,Yz qS);Xf c=xt*.01,d=-Hh*xt/ki;Xa){W8 x Xn P j=0;j<512;j++)x[j]=-80;Z Zr x[j]=c*K7)-b;Z Z2 j+=8)*Yl(qS[i]+j)=sb(*Yl(x+j))P j=N;j<512;j++)qS[Vp=0;qS[i][i]=0;}Z7<512;Uv Qe<512;j++)qF[j][i]=qS[Vp;nh=0 Wt bl(Y qn Wr u=100*qn;Z Zr fc[j]*=ki/u;ki=u Wt q9(Y qn){ki=100*qn;Z8<=N Vx in[k]Uj,vs[k]Uj Wk in[Qd].Z1 j),vs[Jk+1].Z1 j);Yo>fr;K=0 Xg){Vy)fr.Z1 Zt)P Uk E fr.Xm)Zt=K++;Yp Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(Wl*(N+1);dq.Xs 5*z+16,0);L*p=dq.Vh;p+=(-Qs)p/4)&7;al=p;be=al+z;g=be+z;z6=g+z;tm=z6+z;fd[0]Yu Zr fd[j+1]=fd[j]+(Jk-Qd+8)/8*8;er.Xs fd[N]+8,0);et=er;pr.clear(Vs a++)Z b:xq[a])if(hi[a]>=lo[b])pr.Z1{a,b,Ux((hi[a]-lo[a]+8)/8*8,1),Ux((hi[b]-lo[b]+8)/8*8,1)})Y0(fc,N,0.)Y0(zu,N,1.);k0=-1;}L at(Jd,S j)Q6 al[k*KS+Ub*be[k*KS+Ub Wt eu(){X8 u=mu*qv/ki;Xc pt[508],pq[508];pt[0]=pq[0]=0 Xg)pt[Vd=pt[k]+qM[k],pq[Vd=pq[k]+qJ[Vd;fill(et.Zy,et.W6,0.f)J5 jf=Y7 j,T Ux&v){L*x=&et[fd[j]]V3 Zq<v Y6;i Jy a;Zw&a,&v[i],Jv;a=se(a);VF b;Zw&b,x+i,Jv;b+=a;Zw x+i,&b,Jv;}}Zg W&e:pr)jf(e.a,e.f),jf(e.b,e.h)Wk{S l=Qd,h=Jk+1;rg[j]=u
*(Q8*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);eo[j]=fc[j];Xf*x=&et[fd[j]];L*y=tm+Zt;Yd=l;k<h Vx y[k*KS]=x[k-l];}W8 a0 Xn,a1 Xn,a2 Xn Y0(a0,512,-1e30f)Y0(a1,512,0.f)Y0(a2,512,0.f);cw=0 Xg){Vy)a0[Ub=-1e30f,a1[Ub=a2[Zt]Yu Uk)if(Ki>1e-3)a0[Ub=xt*(rg[j]+fc[j]),a1[Ub=xt*u*Q8,a2[Ub=xt*u*qR[j]X k<=k0)B Xf t=qM[k],q=qJ[Vd;VF x=VF{}-1e30f,*b=Yl(z6+Uy*m=Yl(tm+k*Wl;Jr w=(Yl a0)[i]-(Yl a1)[i]*t-(Yl a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}L c=hm(x);cw+=c;Jr y=b[i]-c;b[i]=sb(y<-en?VF{}-en:y);}}}Zz jd(S r){bj(qQ+r*KS,qF[ra[r]],ca,K)Wt rh(S c){W8 t Xn;bj(t,qS[ca[c]],ra,K)P Vr++)qQ[r*KS+c]=t[r]Jw cx(X8*l,Y*gr){++ep;Y z=cw;Yq n=K/8,s0=V k0,0)P Z2 j Jy x;Jo x[i]=j+i<N?L(xt*(l[j+i]-eo[j+i])):0.f;*Yl(el+j)=sb(x);}Ut(es,0,Yz es)Y0(ra,512,qH)Y0(ca,512,qH)Wk if(Qd<=s0&&Jk>=s0)es[Ub=el[j],Ke=Kf=j;Z Vr++)jd(r);Yd=s0;k<N Vx{VF*Hv*G=Yl(g+Uy*b=Yl(z6+Uy*e=Yl es,s{}X k>s0||k0<0 E k>s0)V4:in[k])es[Ub=el[j];Xk)G[i]=b[i]*e[i]D k==s0){Xk)s+=Hq=k0<0?G[i]:(Yl vp)[i]U0{Vy)Hy+Zt*KS,0,K*4)P Uk)Ke=j,jd(Zt);Uw qK=Yl(al+(k-1)*KS)P Vr Jy v[8]={};Xf*m=qQ+r*KS;Xk,m Jy p=qK[i];v[0]+=*Yl m*p;v[1]+=V1+Jp[2]+=V1+2*Jp[3]+=V1+3*Jp[4]+=V1+4*Jp[5]+=V1+5*Jp[6]+=V1+6*Jp[7]+=V1+7*Wl*p;}s+=A[r/8]=sa(v)*G[r/8];}Vy)K8)P Uk)Kf=j,rh(Zt);}L t=hs(s);z+=log(t);t=1/t;Xk)Hq*=t;}Z c=0;c<K;c++)be[(Ud)*KS+c]=ra[c]!=qH;Yd=Ud;k>s0;k--){V4:in[k])K8)P j:vs[k])Kf=j,rh(Zt);W8 buf Xn;VF*A=Yl(be+(k-1)*Wl,*x=Yl(be+Uy*G=Yl(g+Uy*y=Yl buf,s{};Xk)y[i]=x[i]*G[i],Hq=VF{}P Vr Jy b=y[r/8]X hs(b)Ju)B VF c[8]P q=0;q<8;q++)c[q]=VF{}+b[q];Xf*m=qQ+r*KS;Xk,m+=8)Hq+=*Yl m*c[0]+V1+Wl*c[1]+V1+2*Wl*c[2]+V1+3*Wl*c[3]+V1+4*Wl*c[4]+V1+5*Wl*c[5]+V1+6*Wl*c[6]+V1+7*Wl*c[7];}Xk)s+=Hq;L t=1/hs(s);Xk)Hq*=t;V4:in[k])Hy+Zt*KS,0,K*4)P j:vs[k])Ke=j,jd(Zt);}Ut(fo,0,Yz fo)Wk gr[j]=Ki>1e-3?-Ki:0,z-=xt*(Ki>1e-3?Ki*l[j]:0);Yd=s0;k<=N;k++E k>s0)Vy)gr[j]+=fo[Ub,fo[Ub=0;if(k==N)Yy VF*Hv*b=Yl(be+Uy*v=Yl fo,s{};Xk)s+=Hq*b[i];L t=1/hs(s);Xk)b[i]*=t;if(k>k0)Xk)v[i]+=Hq*b[i];}U z/xt;}J8 qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]R nh=Ws uu(S ff,Y si Wr gr Q,d Q,l2 Q,g2 Q,f=cx(fc,gr),c4=0;W ew=[&](X8*a,X8*b Wr s Yu Zr s+=a[j]*b[j]Uu s;}P it=0;;it++){c4 Yu Zr c4+=fabs(gr[j]Jb c4<si||it>=ff)Yy Y aa[qL]R m=I nh,qL);X2(gr,N,d)P t=1;t<=m;t Q5 h=(nh-t)%qL;aa[h]=ew(sH[h],d)*rH[h]Wk d[j]-=aa[h]*yH[h][j]Jw c=.5/xt;if(m J h=(nh-1)%qL;c=1/(rH[h]*ew(yH[h],yH[h]));}Z Zr d[j]*=c;Z t=m;t;t--J h=(nh-t)%qL;Y b=ew(yH[h],d)*rH[h]Wk d[j]+=(aa[h]-b)*sH[h][j]Jw gd=ew(gr,d),mx Yu Zr mx=V mx,fabs(d[j])Jb gd<=0 E!nh)Yy nh=0;B}Y st=Jg 10/xt/mx),f2=Je tr=0 Zg;tr<8;tr++,st*=.35){Z Zr l2[j]=fc[j]-st*d[j];f2=cx(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yy}if(tr==8 E!nh)Yy nh=0;B}S h=nh%qL;Z Zr sH[h][j]=l2[j]-fc[j],yH[h][j]=g2[j]-gr[j]H sy=ew(sH[h],yH[h]Jb sy>Qz)rH[h]=1/sy,nh++;X2(l2,N,fc);X2(g2,N,gr);f=f2;}cx(fc,gr)Uu c4 Wt fg(L kn){M L c[Ky,d[Ky Wk{L*x=&er[fd[j]];Xf*a=al+Zt,*b=be+Zt;Yd=Qd;k<=Jk Vx x[k-Qd]=k>k0?a[k*KS]*b[k*KS]:0;}Ho&e:pr){Yq a=e.a,b=e.b;if(zu[b]<=1e-3)B Yq la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xf da=1-zu[a]X zu[a]<=1e-3){fill(e.h.Zy,e.h.W6,1.f);B}L t=0,u=0,q=da,v=da;Xf*ma=&er[fd[a]],*mb=&er[fd[b]];Z8<=hb-lb Vx t+=c[k]=mb[k]/e.h[k];Z8<=ha-la Vx q+=d[k]=ma[k]/e.f[k];Xf ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--E k<=ha){L&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kn D k>=lb&&k<=hb)u+=c[k-lb];}Yd=I la,lb);k<=hb;k++E k>=lb){L&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kn D k>=la&&k<=ha)v+=d[k-la];}}}Zz yt(Y kn){Xc o Q,p Q;W8 a1 Xn={
},a2 Xn={}Xg){Vy)a1[Ub=a2[Zt]Yu Uk)a1[Ub=Q8,a2[Ub=qR[j];o[k]=Ui=0;if(k<=k0)B VF x{},y{},*Hv*qP=Yl(be+k*Wl;Jr w=Hq*qP[i];x+=w*(Yl a1)[i];y+=w*(Yl a2)[i];}Ui=hs(x);o[k]=hs(y)Jw t=k0<0?0:t0;Yd=k0+1;k<=N Vx{qM[k]+=(t-qM[k])*kn;if(k<N)t+=o[k];}t=0;Yd=Ud;k>k0;k--){t+=Ui;qJ[k]+=(t-qJ[k])*kn;}}Y ds(S qB,S ff,Y si,L kn Wr e Yu r=0;r<=qB;r++){eu();e=uu(ff,si)X r<qB)fg(kn),yt(.8);}U e;}Hl sj{Kj>Zx St{Zm b[WN];L v,c5,qf;S zo;};Y8 L NO=-1e30f;W8 nt Xn,Oc Xn,BT[64][256],LS[513*Ky R LK=0;C Wq P8[256][8];Xf*LP[513];Ux dw;L mb[513];Zl<Zl<C>>ux;Ux cs,z6;Zl<C>ci,bd,hk;Ux sk,p9;Zl<array<L,1>>dum;Y occ=.8;L eps=1e-4,wbe=1,ex=1;ll bn=0,ey=0,sm=0,ez=0,ri=Ws qk=-1,dx=0;Yo>dy,jb;Y vq=-1;Y jz=0,rs=0,rw=1e-9;S xn=80,RR=1,RS=5;Y RQ=0;Zl<Wq>bq;Y RT=3,j9=.3,kn=.6;Ux e0,rj;W8 L1 Xn Xn,L2 Xn Xn;Zz xw(){ftz()P m=0;m<256;m Q5 n=0;Jo if(m>>i&1)P8[m]K0=i Zg;n<8;)P8[m]K0=0;}}Zz v8(T xp&G,S xf){Yq KS=G.KS;e0.Xb(Zn(Wl*(N+2)+8);rj.Xb(e0 Y6);M L y[Ky,z[Ky Wk{S l=V Qd,xf-1),h=Jk+1;if(l>=h)B L s=Je n=0;Yd=h;k>l;k--E k<h)s+=G.at(k,j);L q=I 1.f,V 0.f,s));y[n]=V q,eps);z K0=V 1-q,eps);}Z7<n;i Jy a;Zw&a,y+He);Zw y+i,&a,Jv;Zw&a,z+He);Zw z+i,&a,Jv;}Xk)e0[(h-i)*KS+G.Ub=y[i],rj[(h-i)*KS+G.Ub=z[i];}}Kj>OX Zz fy(xp&G,S qS){Yq K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Kw.mu;ux.Xs N,{}Jb qS>9999){Ho*v:{&cs,&sk,&p9}Kk(10*qS)Zg W*v:{&ci,&hk}Kk(10*qS);}v8(G,0);{Xf c=G.xt*.01,d=-Hh*G.xt/G.ki;Xa)Z Zr L2[j][i]=L1[Vp=c*K7)-L(G.xt);}Q1<W9>>jc,nx;if(qS>9999)Ho*v:{&jc,&nx}Kk(5*qS);jc.Xs 1,W9>{});L qf Yu Zr qf+=Q8;jc[0].qf=qf;jc[0].zo=K;Ys)S ag[Ky,ca[Ky Y0(ag,520,Kg)Y0(ca,520,Kg)H x7=.2,q7=30;L e4=0;Z7<512;Uv L1[Kg][i]=L2[Kg][i]=0 Y0(LS+K*LK,K,0.f)H t0=jz>0?Yt:0,dz=0;ll d3=bn;bq.Xs N+1,0)X xn)Yd=0,l=N;k+2<N Vx if(RQ>0?(Ud-k<=RQ*l&&l-(Ud-k)>=5)||l-(Ud-k)>=xn:(k+1)%xn==0)bq[k]=1,l=Ud-k;M Zm pm Xn[WN];Zm qL[WN];Z5 pc Xn;Zx MQ{L sc;C id;};Zl<MQ>mq Xg){V4:G.vs[k])if(ag[G.Ub==j)ag[G.Hz r=G.Zt;ag[r]=j;W8 t Xn;bj(t,L2[j],ca,K)P c=0;c<K;c++)LS[c*LK+r]=t[c];}Z Xh)qL[w]Yu j:G.vs[Vd)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xf Ts=G.qM[Vd;T Zn n=jc Y6;L fh=0;{S c=0 Qh<n;q+=1+n/64)fh+=jc[q].qf,c++;fh/=c D jz>0&&k>40&&!(k&7)&&bn>d3 Wr now=Yt,wy=(now-t0-dz)/(bn-d3),x5=jz-now;Z i=k;i<N;Uv if(bq[i])x5-=rs/rw*(N-i-1);qS=I 45000.,V 3000.,x5/(N-k)/V wy,1e-9)));}L e5=0,bo=0,dl Xn;Xf*be=G.be+k*G.KS,*Kx P Vr Q5 j=ag[r];pc[r]=Zo if(j==Kg){nt[r]=NO;Oc[r]=dl[r]=0;B}L w=ly[r]-ex*L(G.xt*(G.fc[j]+G.rg[j]));dl[r]=ln[r]-w;e5+=w;Oc[r]=cc*qR[j];bo=V bo,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Q8*Ts-L(qR[j])*Q8+qR[j]*fh)P Xh)pm[r][w]Yu p:km[j])if(hi[p]>=k E lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=J6 Yp nt[r]=NO;}}Z g=0;g<n32;g++){L*t=BT[g];t[0]Yu m=1;m<256;m Q5 l=Up(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z6.Xb(n)Y0(mb,K+1,NO);mq Uj;ey+=n Qh<n;q++){Kp[q];T C Wq*y=(T C Wq*)s.b;L Kr,d Yu g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];L x=s.v+e5+((a+b)+(c+d))-cc*(s.c5-Ts)*s.qf,dp=fh-s.qf;Zm m Yu Xh)m|=qL[Js __builtin_expect(m!=0,0)J nj=0,r Yu Xh){Zm z=qL[Js z)nj+=__builtin_popcountll(z),r=w*64+Vz(z);}z6[q]=NO;if(nj==1)mq.Z1{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],C(q<<9|r)});B}z6[q]=x;x+=V 0.f,dp*bo)X x>mb[s.zo])mb[s.zo]=x;}L Q0=NO,mk[513]P c=0;c<=K;c++E mb[c]<=NO)B VF x=VF{}+NO;Hf*nz=(Uw)nt;H0+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q0=V Q0,mb[c]+mk[c]);}Ho&x:mq)Q0=V Q0,x.sc);X8 zu=qS/(1-x7);Zn xs=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,qS/16)));L
bh=-1e20f;if(Q0<=-1e25f){qk=-1;U;}W fi=[&]Qs q,L th,L*os,C*oi)AL{Kp[q];Xf bs=z6[q],dp=fh-s.qf,tp=bs+V 0.f,dp*bo);Xf*p=LP[s.zo]R o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uw)p+dp*((Uw)p)[1];VI sl=((Wj*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(T VX*)s.b;wd=Yg(bb,ix)U0 Jo wd[i]=((Yq*)s.b)[ix[i]]R m=m9(W1(sc>th))&~m9(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Yr(pb,VI);VF a=Yg(sc,pv);VI b=Yg(sl|S(q<<9),pv);Zw os+o,&a,Jv;Zw oi+o,&b,Jv;o+=__builtin_popcount(m);}U o;}P att=0;;att++,q7*=2){Xf wp=n*20<zu||att>4?-1e20f:Q0-q7;dw.Xb(Zn(K+1)*(K+16)*3+64);L*lp=dw.Vh;lp+=(-Qs)lp/4)&7;Z c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xf mc=wp-mb[c];Zx E2{L k;S r;}e[Ky R m=0;Hf*nz=(Uw)nt;if(mk[c]>mc)H0+nz[i]P z=m9(W1(y>V mc,-1e25f)));z;z&=z-1 J r=Up(z);e[m++]={y[r],i*8+r};}Y9 m>24)sort(e,e+m,[](T E2&a,T E2&b){U a.k>b.k;});Yp Z a=1;a<m;a++){E2 x=e[a]R b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Qg<m;a+=8,lp+=24)Jo{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jo lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 D n*20<zu){q7=60;Yy}p9 Uj;M L os[1024];M C oi[1024]V3 q=xs/2;q<n;q+=xs E z6[q]<=NO Ue m=fi(q,wp,os,oi);Z7<m;Uv p9.Z1 os Qc;}for(Zn q=xs/2;q<mq Y6;q+=xs)if(mq[q].sc>wp)p9.Z1 mq[q].sc);Zn rk=zu/xs;if(p9 Y6>rk+1){Qj+rk,Vt;bh=p9[rk];q7=V 4.,1.3*(Q0-bh)+1);Yy}if(wp<=-1e19f){q7=60;Yy}}T Zn sn=2*Zn(zu)+64*(K+16)+1024;if(cs Y6<sn)cs.Xb(sn),ci.Xb(sn);Zn nc=0;W yu=[&]Qs to){p9.Xs cs.Zy,cs.Zy+nc);Qj+to,Vt;bh=p9[to];Zn m=0 V3 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bh;}nc=m;}Qh<n;q++E z6[q]>NO)nc+=fi(q,bh,&cs[nc],&ci[nc]Jb J4);}Ho&x:mq)if(x.sc>bh){cs[nc]=x.sc;ci[nc++]=x.id;if(J4)D nc>1.25*zu+64)yu(zu);ez+=nc X!nc){qk=-1;U Qp lg=8;X5(1u<<lg)<nc*2)lg++;bd.Xs 1u<<lg,0);nx.Xb(nc);hk.Xb(nc);sk.Xb(nc);C m=0;Xf fd=e4;L mx=NO V3 c=0;c<nc;c++){T C id=ci[c],r=id&511;Kp[id>>9];Yq j=ag[r]X pc[r]){Zm z Yu Xh)z|=pm[r][Js z)B}W9>&t=nx[m]P Xh)t.b[w]=(s.b[w]|(r>>6==C(w)?1ull<<(r&63):0))&~qL[w];M T Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jt,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;Z Xh)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jt;C x=h>>(64-lg),tg=h&255;Xf v=s.v+LS[s.zo*LK+r]-cc*Q8*s.c5-fd;S at=-1 Zg;bd[x];x=(x+1)&((1u<<lg)-1)E(bd[x]&255)!=tg)B C i=(bd[x]>>8)-1;T W9>&o=nx[i];Z5 e=o.zo==S(r)P Xh)e&=o.b[w]==t.b[w]X e){at=i;Yy}Y9 at>=0){sm++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);B}t.v=v;t.c5=s.c5+qR[j];t.qf=s.qf-Q8;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);bd[x]=++m<<8|tg D!m){qk=-1;U;}x7=.7*x7+.3*I.75,1-Y(m)/nc)X m>1.1*qS+64){p9.Xs sk.Zy,sk.Zy+m);Qj+qS,Vt;L c=p9[qS];C o=0 Zg C Zq<m;Uv if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bn+=m;nx.Xb(m);ux[k].Xs hk.Zy,hk.Zy+m);e4=mx;jc.Uf(nx)P j:G.vs[k])if(ca[G.Ub==j)ca[G.Hz c=G.Zt;ca[c]=j;bj(LS+c*LK,L1[j],ag,K)D bq[k]Wr a=Yt;bp<WN>(G,k,jc);a=Yt-a;dz+=a;rs+=a;rw+=N-k-1;}}cy<WN>(jc);}Kj>Zz bp(xp&G,Jd,Zl<W9>>&jc){Yq K=G.K;Kw.mu,Ts=G.qM[Vd;Xf*Kx,*be=G.be+k*G.KS;M L dl Xn R e6 Xn Y0(e6,512,-1)Wk if(Qd<=k&&Jk>k)e6[G.Ub=j;Z Vr++)dl[r]=e6[r]<0?0:ln[r]-ly[r]+ex*L(G.xt*(G.fc[e6[r]]+G.rg[e6[r]]));Ux sc(jc Y6);L Q0=NO Qh<jc Y6;q++Kb&s=jc[q];L x=s.v-cc*(s.c5-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)P e=K5=s.b[e];b;b&=b-1)x+=dl[e*64+Vz(b)];sc[q]=x;Q0=V Q0,x)Jw rn=0;M L fo Xn;Ut(fo,0,Yz fo);Ut(G.vp,0,Yz G.vp);G.t0=0 Qh<jc Y6;q
++Wr w=j9*(sc[q]-Q0)X w<-12)B w=exp(w)J5&s=jc[q];rn+=w;G.vp[s.zo]+=w;G.t0+=w*s.c5;Z e=K5=s.b[e];b;b&=b-1)fo[e*64+Vz(b)]+=w;}Z Vr++)G.vp[r]/=rn;G.t0/=rn Y0(G.zu,N,1.)Wk if(Jk<=k)G.Ki=0;X0 Qd<=k)G.Ki=V 0.,1-fo[G.Ub/rn);G.k0=k;G.nh=Ws dt=G.t0-G.qM[Vd P m=k+1;m<=N;m++)G.qM[m]+=dt*Y(N-m)/(N-k-1.);G.ds(RR,RS,RT,kn);v8(G,k+1);}Kj>Zz cy(Zl<W9>>&jc){Yo>id(jc Y6)V3 Zq<id Y6;Uv id[i]=i;S kp=min<S>(id Y6,60);X6(id.Zy,id.Zy+kp-1,id.W6,[&]Yx{U jc[a].v>jc[b].v;});qk=vq=-1;Z q=0;q<kp;q++){Yo>r(N);C c=id[q];Yd=N;k--;){C x=ux[k][c];r[k]=x&511;c=x>>9 Jw g=0,e=0,t=0,co=jm Xg E k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x8[r[k]];t+=qR[r[k]]Jw f=(jt+g)/(jt+100.*(Ud))*100*exp(-co*qv-Hh*e)X f>vq)vq=f,jb=r,dx=g;if(co<=qP&&f>qk)qk=f,dy=r;}}Zz go(xp&G,S qS){G.K<=128?fy<2>(G,qS):G.K<=256?fy<4>(G,qS):fy<8>(G,qS);}};Xc KMX=.3;M xp gd;M sj bm;Wh e7(qc&jc,Y jz Wr so=ty;ty=0;Yo>p(N);Xa)p[i]=i;sort(p.Zy,p.W6,[](Ji b J x=lo[a]+hi[a],y=lo[b]+hi[b]Uu x<y||(x==y&&a<b);});gd.q9(1/(jt+88.*(Ud))Jb gd.K>(gd.pr.Xm?KMX+.2:KMX)*N)O bm.xw();gd.fe(p.Vh)H Q0=-1;Hs<6;z7++E z7){gd.fe(bm.jb.Vh);gd.k0=-1 Y0(gd.zu,N,1.);gd.bl(1/(jt+bm.dx));}gd.bk(20);gd.ds(z7?3:6,12,8,.6);bm.jz=z7?jz:0;Z w=z7?30000:100;;w*=10){bm.go(gd,w)X!bm.jb.Xm||w>3000)Yy}if(bm.jb.Xm)Yy if(bm.qk>Q0){Q0=bm.qk;jc.xw(bm.dy);qp(jc)D(z7&&Q0>0)||Yt>jz)Yy if(bm.qk<0)gd.mu*=1.5;}bm.ux Uj X Q0>0)ty=so;U Q0>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X8 TL=atof(envs("ROUTE_TL","4.75"));RNG zk(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fp();N Wu;L0=ze();qP=ze();Qv.Xb(N);qR.Xb(N);x8.Xb(N);d4.Xb(N);jt=0;Xa){Qv[i]=w4();qR[i]=ze();x8[i]=ze();d4[i]=ze();jt+=Qv[i];jm+=x8[i]*L0+qR[i]*d4[i];}SR.Xs(Zn)N*N,0);{u1()V3 Zq<Qs)N*N;Uv{Zj h=(Zj(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(C Qx 35)*1111+h%1111)|((h W0)%1001<<17);}}S qQ Wu;xq.Xs N,{});km.Xs N,{})P e=0;e<qQ;e++Ug Wu-1,v Wu-1;xq[u].Z1 v);km[v].Z1 u);}lo.Xb(N);hi.Xb(N);Xa){lo[i]Wu-1;hi[i]Wu-1;}qA=jt+100.0*(Ud);qv=Uo/Q3)qP;kd();Xa)yw[i]={S(qR Qc,Qo}H wq Yu a=0;a<N;a++Wr m Yu b=0;b<N;b++)m=V m,sv(Kz);wq+=m;}pe=V Uo,jt+0.7*wq);c8=.15;u7();jo(Uo/pe);z2();Yo>c6=k3([](S,Kl u3(v);}Jb c6.Xm||!zy(c6)){Zl<Wq>nl(N,0);c6 Uj;ft(nl,0,&c6)D!zy(c6))U 1;qc jc;jc.xw(c6);qp(jc)X N>=2){e7(jc,TL*.5);{S vr=0;V9)vr+=hi[i]-lo[i];zw.xy=vr>.26*N*N&&qQ<2*N;Y vk=N>=150&&vr>.22*N*N&&qQ<3*N?.95:.95;cq(jc,zk,TL*(N<50?.962:vk),.7);jc=Jn?jc:je;if(N>=50&&!Jn Wr tm=Yt X fm.n)fm.uu(jc,I TL*.985,tm+TL*0.05));}}qc s=Jn?jc:je;fa(s,TL*0.994)X!Jn&&Yt<TL){s=je;fa(s,TL);}}TK(0)Z7<10;Uv printf("%.0f ",CT[i]*1e-6);C hs Yu x:je.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),kg,hs,vg.at)Uu 0;}
