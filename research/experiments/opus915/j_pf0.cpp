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
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}static unsigned long long CT[8],T0_;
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
#define Yj s.q3
#define Yk -numeric_limits<Y>::infinity()
#define Yl (VF*)
#define Ym s.PP
#define Yn Zl<S
#define E ){if(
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
#define D ;}if(
#define Y0 sizeof
#define Y1 ;fill_n
#define I min(
#define Y3 M Z0
#define R ;S
#define V max(
#define Y6 .size()
#define Y7 [&](S
#define Y8 M constexpr
#define Y9 Z7<N;i++
#define Xa resize
#define Xb M Y
#define Xc r.qh
#define Xd M S
#define Xe T L
#define Xf ;Z8<N;k++
#define Xg w=0;w<WN;w++
#define Xh M Zz
#define Xi F[k]
#define Xj Z7<n;i++
#define Xk 131071)
#define Xl empty()
#define Xm [512]
#define Xn s.at
#define Xo qg.qm
#define Xp .001*s.qn
#define H ;Y
#define Xr assign(
#define Xs clamp(
#define Xt s,m)
#define Xu int16_t
#define Xv second
#define Xw Y z4,Y qf,Y
#define Xx &65535
#define Xy >>19)*.000002
#define Xz Yp if(
#define X0 >>17)
#define X1 copy_n
#define X2 m.c
#define X3 Yj[v]
#define X4 while(
#define X5 nth_element
#define X6 short
#define X7 T Y
#define X8 qg.qr[u]
#define X9 IN[IP]
#define Va m.a
#define Vb F[i]
#define Vc k+1]
#define Vd x=F[a],y=F
#define Ve Y0(S)
#define Vf *s.qn-0.002*rv
#define Vg data()
#define Vh s.zp
#define Vi (S)
#define Vj v=0;v<N;
#define Vk template
#define Vl zk.qh
#define Vm >>19)
#define Vn u][v]
#define Vo i][j]
#define Vp Y7 i,S j
#define Vq r=0;r<K;r
#define Vr )P a=0;a<N;
#define Vs p9.end(),greater<L>())
#define Vt m.b
#define Vu zk.qr()
#define Vv m.z9
#define Vw ;k++)
#define Vx Z j:vs[k]
#define Vy __builtin_ctzll
#define Vz Y3 Z5
#define V0 *Yl(m
#define V1 >>32)
#define V2 Zg Zn
#define V3 Z j
#define V4 m.dC
#define V5 Yc,RNG
#define V6 qb::qt
#define V7 Yd=a;k
#define V8 Z7<N;++i
#define V9 {0,1,2,3,4,5,6
#define Ua Zt]
#define Ub qr()
#define Uc N-1
#define Ud swap
#define Ue J u
#define Uf X2+1
#define Ug p[k]
#define Uh .clear()
#define Ui j:in[k]
#define Uj X4 X9>='0'&&X9<='9'
#define Uk Z4,qb&w,RNG&r,Xw qa
#define Ul Gi+=m.pg;s.Ei+=m.ph
#define Um 1.0
#define Un __builtin_ctz
#define Uo qf,qa
#define Up .001+38*I.01,s.qn)
#define Uq s.zd+=V4;s.Ul;s.k4(
#define Ur memset
#define Us ;U
#define Ut i++)
#define Uu )B S
#define Uv T VF*
#define Uw Zl<L>
#define Ux k*KS),
#define Uy qp(s);
#define Uz S((
#define U0 ;}Yp
#define U1 hi[v]
#define U2 Yj[u]
#define U3 v:xq[u]
#define U4 ]X v<0)O
#define U5 xz(s,m,1
#define U6 ye[v][Xc(I nr[v]
#define U7 )B Y
#define U8 lo[v]
#define U9 zf(0,Uc)
#define Wa F[i-1]
#define Wb T Yn>
#define Wc s.zd
#define Wd hi[u]
#define We s.qn*.001
#define Wf x=F[p1],y=F[p2
#define Wg M Z5
#define Wh O S
#define Wi T VI
#define Wj P Zr
#define Wk KS)
#define Wl xu.qy
#define Wm Yi[b]-Yi[a]
#define Wn Ym[b]-Ym[a]
#define Wo T Zj qQ=0x1FFFFu;m.pg=Uz n1&qQ
#define Wp char
#define Wq ){Y
#define Wr 0;Y
#define Ws ;}Zz
#define Wt =Vi ze()
#define Wu pl[x]+vt[y]
#define Wv (k+1)*G.KS]
#define Ww Uo,q6-1)){kl.wc
#define Wx Yx{U(a<0||b<0)
#define Wy -Yi
#define Wz >>16
#define W0 (VI)
#define W1 first
#define W2 Z Z3
#define W3 -Ym
#define W4 ;memmove
#define W5 end()
#define W6 q0&&qe
#define W7 Ys)L
#define W8 St<WN
#define W9 lo[u]
#define Qa }}if(
#define Qb Z t=0
#define Qc [i])
#define Qd lo[j]
#define Qe V3=0;j
#define Qf s,zk,m
#define Qg Z a=0;a
#define Qh V2 q=0;q
#define Qi J p1=Va,p2=X2
#define Qj X5(p9.Zy,p9.Zy
#define Qk J Yw=m.j,d=Uf
#define Ql Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qm X0)-Uz o1 X0+(o2 X0+(o3 X0
#define Qn ph+=Uz t X0+(z X0)-Uz l X0
#define Qo S(x8 Qc,Xu(lo Qc,Xu(hi Qc
#define Qp ;}S
#define Qq ps[Xc(xd)]
#define Qr V 0.,p3.xr-tq)-tn-1.e-12
#define Qs (Zn
#define Qt (Zj)
#define Qu qw&m
#define Qw m.ph
#define Qx (IN[IP++]-
#define Qy Vp E i<0||j==N)U 0.;S
#define Qz 1e-12
#define Q0 top
#define Q1 M Zl
#define Q2 Y3 Y
#define Q3 (Y
#define Q4 Q Q
#define Q5 ++J
#define Q6 T{U
#define Q7 u,v)
#define Q8 x8[j]
#define Q9 2*i+1],VI
#define Ja zm>=0?zm:vc[Vu&4095]/z4
#define Jb 1ULL<<
#define Jc S k
#define Jd 0;S
#define Je I 1.,
#define Jf );Qw=Uz n1 X0+(n2 X0+(n3
#define Jg w.q1
#define Jh S a,S
#define Ji Vw if(k
#define Jj hi[j]
#define Jk Va=a;Vt
#define Jl w.xg(s
#define Jm je.p.Xl
#define Jn Z7<8;Ut
#define Jo Wk*p;v
#define Jp y==x||y==x+1
#define Jq Z7<K/8;Ut{VF
#define Jr w]&~s.b[w]X
#define Js 0xD6E8FEB86659FD93ull
#define Jt )X
#define Ju ==0
#define Jv 32)
#define Jw ;}Y
#define Jx ;T Z5
#define Jy +=8){VF
#define Jz w.zh(m)
#define J0 s.zf(Va,X2);
#define J1 SR[Qs)a*N+b]
#define J2 Ya J Yw=X2,nb=b-a,nd
#define J3 pg+=Uz t&Xk+(z&Xk)-Uz
#define J4 nc>2*Zn(zu)+256)yu(zu
#define J5 ;W
#define J6 Y3 Zz
#define J7 Y8 S
#define J8 Vk<class
#define J9 F[c
#define Ka ){W
#define Kb r.Ub
#define Kc qf*qv
#define Kd ra[Ua
#define Ke ca[Ua
#define Kf xp::qH
#define Kg 1]:N
#define Kh zu[j]
#define Ki Vk<S WN
#define Kj )v->reserve
#define Kk S v){U
#define Kl Y qf,Y qa
#define Km Z8<N;++k
#define Kn ul+(b-a)
#define Ko T W8>&s=jc
#define Kp w=0;w<qS;w++
#define Kq a=0,b=0,c=0
#define Kr 56&15)<pn&&na)u=xy[(
#define Ks &](VI q)AL{VI x=qu(qK
#define Kt Qy x=Vb,y=F[j];C q
#define Ku Us(Wu-(q&Yv*Xp+(q Xy
#define Kv Xe cc=G.xt*qv/G.ki*G
#define Kw ly=&e0[Wv,*ln=&rj[Wv
#define Kx 520]
#define Ky a,b)
#define Kz [n++]
#define K0 ji[u]
#define K1 i,j)
#define K2 (q7&8191)Ju
#define K3 ++z7){V8 Wq qk=-1e6
#define K4 0;e<WN;e++)for(Zm b
#define K5 v=0;Uj)v=v*10+Qx'0'
#define K6 Uz o1&qQ)+(o2&qQ)+(o3
#define K7 L(sv(K1)+d*L(rv(K1
#define K8 if(Ke==j)Ke=qH,rh(Zt
#define K9 O Vv=2;Jk=b;X2=d-1
#define Ha J3 l&Xk+(h&Xk);m.Qn
#define Hb v;Zw&v,p,Y0 v)Us v;
#define Hc v=va[u][Xc(Jv]Xx;if
#define Hd i,Jv;a=se(a)*L(occ
#define He Uv l=(Uv)(LS+c*LK),
#define Hf 0.0
#define Hg true
#define Hh .002
#define Hi copy
#define Hj qw m
#define Hk 506]
#define Hl };Zx
#define Hm F[a
#define Hn w.qy
#define Ho for(W
#define Hp &&Xo>=4
#define Hq A[i]
#define Hr pair<S,S
#define Hs Z z7=0;z7
#define Ht vg.x6(s)
#define Hu Z4,qb&w,T
#define Hv A=Yl(al+Ux
#define Hw *qv,-0.5*z3,2.0*z3
#define Hx i=Uc;i>=0;i--Ue=ua
#define Hy if(Kd==j)Kd=qH,Ur(qQ
#define Hz Ua=Kf;V3:G.in[k]J
#define H0 Z7<n8;Ut{VF y=l[i]
#define H1 [i]-pl[j]:qo[Vo-vt
#define H2 ;Zj l=sr(x,v),h=sr
#define H3 sr(y,v);m.Ha+(h X0
#define H4 s);z2();mo(qe);zq(
Zx RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm Ub{s^=s<<13;s^=s>>7;s^=s<<17;U s Jw uni(){U(Ub>>11)*(Um/9007199254740992.0)Qp qh(S n){U Vi(((Ub V1*(Zm)Qt n)V1;}};M T Wp*envs(T Wp*k,T Wp*d){T Wp*v=getenv(k)Us v?v:d;}Q1<Wp>IN;M Zn IP=0;Xh fp(){IN.Xa(1<<22);Zn jh=0 Zg;;E jh==IN Y6)IN.Xa(IN Y6*2);Zn r=fread(IN.Vg+jh,1,IN Y6-jh,stdin)X r==0)Yy jh+=r;}IN.Xa(jh);IN.Z1 0);}Xh u1(){X4 X9&&(X9==' '||X9=='\n'||X9=='\r'||X9=='\t'||X9=='\v'||X9=='\f'))IP++;}M ll ze(){u1();ll K5)Us v;}Xb w4(){u1()H K5)X X9=='.'){IP++H f=0.1;Uj){v+=Qx'0')*f;f*=0.1;}}U v;}Xd N;M ll L0,qP;Q1<Y>Qv;Q1<ll>qR,x8,d4;Q1<Zj>SR;Q1<Yn>>xq,km;M Yn>lo,hi;Xb jt,qA;Y3 Zj sr Wx?0u:J1;}Q2 sv Wx?Hf:Q3)(J1&0x1FFFFu)*0.001;}Q2 rv Wx?Hf:Q3)(J1 X0*0.001;}Q2 wr(Y G){U qA==0?Hf:log(V jt+G,Qz));}Xb qv=Um;Q2 wt(Y G,Y qn,Y dG E qA==0)U Hf;if(qn>Um||jt+G+dG<Um)U wr(G+dG)-wr(G)H x=dG*qn;if(x>=0.05||x<=-0.05)U wr(G+dG)-wr(G)Us x*(Um-x*(0.5-x*(Um/3.0-x*0.25)));}Q2 d5(Y z Wq zc=z>-20.0?z:-20.0;zc=zc<Hf?zc:Hf;int32_t w5=(int32_t)(12102203.0f*(L)zc+1064986823.0f);L r;Zw&r,&w5,Y0 r)H v=z>-20.0?Q3)r:Hf;U z>=Hf?Um:v;}Wg xv;M ll jm;M ll ju(Wb&p){ll sp=0,c=jm;Z a:p){c+=x8[a]*sp;sp+=qR[a];}U c;}Xh yv(Wb&p,ll&Gi,ll&Ei){Gi=Ei=0;Z8+1<N Vw{Zj v=SR[Qs)Ug*N+p[Vc];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xh d6(Wb&p,Y&G,Y&qH){ll Gi,Ei;yv(p,Gi,Ei);G=(Ql;}Xb d7(Wb&p Wq G,qH;d6(p,G,qH)Us wr(G)-Q3)ju(p)/Q3)qP-0.002*qH;}Wg zy(Wb&p E(S)p Y6!=N)O Yn>q3(N,-1)Xf E Ug<0||Ug>=N||q3[Ug]!=-1)O q3[Ug]=k;}W2{if(q3[u]<W9||q3[u]>Wd)O Z U3)if(q3[u]>=q3[v])O}Ye}Zx ro{S o,p;Xu e,l;};M ro yw Q;M Yn>ua;Xd kv=0;Q1<Zm>kw,ko;Vz w6 Yx{U(kw[Qs)a*kv+(b>>6)]>>(b&63))&1ULL;}Vz w7 Yx{T Zm*da=&ko[Qs)a*kv],*ab=&kw[Qs)b*kv]P w=0;w<kv;++w)if(da[w]&ab[w])Ye O}Vz ub Yx{U a!=b&&!w6(Ky&&V lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!w7(Ky;}CW Xh kd(){Yn>kx(N,0)P Z3 Z U3)kx[v]++;ua Uh;Yn>st;W2 if(!kx[u])st.Z1 u);X4!st.Xl Ue=st.back();st.pop_back();ua.Z1 u)P U3)if(--kx[v]Ju)st.Z1 v)Qp qS=(N+63)/64;kv=qS;Zl<Zm>w8(Qs)N*qS,0),c7(Qs)N*qS,0)P Hx[i]P U3){w8[Qs)u*qS+v/64]|=Jb(v%64)P Kp)w8[Qs)u*qS+w]|=w8[Qs)v*qS+w];}}Y9 J v=ua[i]P u:km[v]){c7[Qs)v*qS+u/64]|=Jb(u%64)P Kp)c7[Qs)v*qS+w]|=c7[Qs)u*qS+w];}}kw=c7;ko=w8;W yx=[&](T Zl<Zm>&bs,S u){Yn>vs;Z Kp){Zm x=bs[Qs)u*qS+w];X4 x J b=Vy(x);vs.Z1 w*64+b);x&=x-1;}}U vs;}P round=0;round<4;round++){Z5 jv=Zo Z Hx[i];Yn>d=yx(w8,u)X d.Xl)B Yn>hs;Z v:d)hs.Z1 U1);sort(hs.Zy,hs.W5)R qk=Wd V2 k=0;k<hs Y6 Vw qk=I qk,hs[k]-Vi(k+1)Jt qk<Wd){Wd=qk;jv=Hg;}}Y9 J v=ua[i];Yn>a=yx(c7,v)X a.Xl)B Yn>ls;Z u:a)ls.Z1 W9);sort(ls.rbegin(),ls.rend())R qk=U8 V2 k=0;k<ls Y6 Vw qk=V qk,ls[k]+Vi(k+1)Jt qk>U8){U8=qk;jv=Hg;Qa!jv)Yy}}Wg ft(T Zl<Wp>&ky,S q9,Yn>*vs=nullptr){Yn>kx(N,0)P Z3 if(!ky[u])Z U3)kx[v]++;Zl<Yn>>u2(N+1);priority_queue<Hr>,Zl<Hr>>,greater<Hr>>>uc;W yy=Y7 v,Jc E U8<=k)uc.push({U1,v});Yp u2[U8].Z1 v);}P Z3 if(!ky[u]&&kx[u]Ju)yy(u,q9);Yd=q9;k<N Vw{Z v:u2[k])uc.push({U1,v});u2[k]Uh X uc.Xl)O W[h,v]=uc.Q0();uc.pop(Jt h<k)O if(vs)vs->Z1 v)P w:xq[v])if(--kx[w]Ju)yy(w,k+1);}Ye}J8 w9,class d8>M Yn>v9(w9 kz,d8 d9){Yn>k2(N),bq(N),vw;Zl<Wp>ky(N)P Vj++v){k2[v]=km[v]Y6;++bq[U1];}Km J qm=0,mc=k Zg;mc<N;++mc){qm+=bq[mc]X qm>=mc-k+1)Yy}S qk=-1,zo=k?vw.back():-1;Y zl=Yk P Vj++v E ky[v]||k2[v]||U8>k||U1>mc||U1<k U7 x=kz(zo,v)X x>zl){qk=v;zl=x;Qa qk<0)U{};vw.Z1 qk);ky[qk]=1;--bq[hi[qk]]P v:xq[qk])--k2[v];d9(qk);}U vw;}M Yn>k3(T function<Y(S,S)>&kz){U v9(kz,[]Vi{});}M Yn
>pd(Wb&fu){Yn>ud(N)Xf)ud[fu[k]]=k;U k3(Y7,Kk-Q3)ud[v];});}Xb pe=Um;Q2 sq Yx{U sv(Ky-0.002*pe*rv(Ky;}Xb u3(Kk qR[v]Ju?1e18:Q3)x8[v]/Q3)qR[v];}HX M Zj qd Q4;Zx rp{S v;rp(ll x=0):v(S(x)){}operator ll()Q6 v;}Hl qc{Yn>p,q3;rp PO[Kx,PP[Kx;Zj zp Xm={};ll zd=0,Gi=0,Ei=Wr G=0,qH=0,qn=Um;Zz k4(){G=(Ql;qn=(jt+G>=Um)?(Um/(jt+G)):2.0 Ws xw(Wb&rq){p=rq;q3.Xr N,0);U9;zd=ju(p);yv(p,Gi,Ei);k4()Ws zf(Jh c){V7<=c Vw{q3[Ug]=k;PO[Vc=PO[k]+qR[Ug];PP[Vc=PP[k]+x8[Ug];}Yd=V a-1,0);k<=c Vw u4(k)Ws u4(Jc Ue=Ug;zp[u]=k+1<N?qd[u][p[Vc]:0 Jw qD()Q6 wr(G)-Q3)zd*qv-0.002*qH Qp at(Jc)Q6(k<0||k>=N)?-1:Ug;}Hl qw{S z9=0,Kq,pg=0,ph=0,j=0;ll dC=0;};J6 zz(Yc,Qu J Yw=X2;S pa=Xn(a-1),x1=Hm],xb=F[b-1],y1=F[b],yc=J9],nc=Xn(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wo)+(n2&qQ)+(n3&qQ))-K6&qQ)Jf Qm);ll OA=Wm,PA=Wn,OB=Yi[c+1]Wy[b],PB=Ym[c+1]W3[b];V4=OB*PA-OA*PB;}Vz ql(J2=c-b+1;if(nb<=nd){V7<b Vw Z y:xq[Xi]J q=Yj[y]X q>=b&&q<=c)O}}Yp{Yd=b;k<=c Vw Z x:km[Xi]J q=Yj[x]X q>=a&&q<b)O}}Ye}Vz vu(J2=c-b+1;V7<b Ji+nd>hi[Xi])O Yd=b;k<=c Ji-nb<lo[Xi])O U ql(Xt;}J6 u5(Yb J*p=F.Vg+Va,x=Vt-Va,y=Uf-Vt,t Q X x<y){Zw t,p,Ve*x)W4(p,p+x,Ve*y);Zw p+y,t,Ve*x)U0{Zw t,p+x,Ve*y)W4(p+y,p,Ve*x);Zw p,t,Ve*y);}J0}J6 vx(Yc,Qu Qi;S Wf],a=Xn(p1-1),b=F[p1+1],c=F[p2-1],d=Xn(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wo)+(n2&qQ)+(n3&qQ)+(n4&qQ))-K6&qQ)+(o4&qQ)Jf X0+(n4 Qm+(o4 X0);ll OM=Yi[p2]Wy[p1+1],PM=Ym[p2]W3[p1+1];V4=(qR[y]-qR[x])*PM+qR[y]*x8[x]+OM*x8[x]-qR[x]*x8[y]-OM*x8[y];}Vz xx(Ya Qi,Wf]P z:xq[x]J q=Yj[z]X q>p1&&q<=p2)O}Z z:km[y]J q=Yj[z]X q>=p1&&q<p2)O}Ye}Vz jw(Ya Qi,Wf]X hi[x]<p2||lo[y]>p1)O U xx(Xt;}J6 wu(Yb){Ud(F[Va],F[X2]);J0}Y3 S ue(RNG&zk E N<=1)U 1;Zm r=Vu;Zj rt=Qt(r V1,ru=Qt r;S lim=(ru<3435973837u)?I Uc,12):(Uc)Us 1+Vi(((Zm)rt*Qt lim)V1;}Q1<Yn>>q8;M Yn>pk,ji;Xb pl Q,vt Q,qo Q4,jj,u6,k5;Xd q6;Xb br Q4,c8;M ll ne Q4;Xd nf Q,md Q;Xh u7(){W2{S l=0,n=0;ll a Q;Z Vj v++)if(u!=v E w6(Q7||U1<=W9)++l;Xz!w6(v,u)&&U8<Wd)a Kz=qR[v]*x8[u]-qR[u]*x8[v];}sort(a,a+n);ll*p=ne[u];p[l]=0;Z8<n;++k)p[l+Vc=p[l+k]+a[k]R x=nf[u]=V l,W9),y=md[u]=I l+n,Wd);ll z6=*min_element(p+x,p+y+1);Yd=x;k<=y Vw Ug-=z6;}W2 Z Vj v Q5 l=V nf[u],nf[v]-1),r=I md[u],md[v]-1)X l>r){br[Vn=1e5;B}W f=Y7 k){U ne[u][k]+ne[v][Vc;};X4 l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yp r=m;}br[Vn=qv*f(l);}}Xh jo(Y t){jj=.72;u6=.55;k5=.48;q6=4;Z u=0;u<N;++u)Z Vj++v)qo[Vn=ub(Q7?sv(Q7*t-Hh*rv(Q7-c8*br[Vn:-1e9;Hs<q6;K3,Xv=qk;Z Z2++j Wq q=z7%2?qo[j]H1[j]X q>qk)Xv=qk,qk=q;Xz q>Xv)Xv=q D qk<-10)qk=0;if(Xv<-10)Xv=qk;Y&x=z7%2?vt[i]:pl[i];x=.55*x+.45*(u6*Xv+(1-u6)*qk);}}}Xh jx(Yc){Hs<2;K3;Z Z2++j E Yj[z7%2?i:j]==1+Yj[z7%2?j:i]U7 q=z7%2?qo[j]H1[j];qk=V q,qk)D qk<-10 U7&x=z7%2?vt[i]:pl[i];x=(x+qk)*.5;}}}Xh z2(){q8.Xr N,{}Vr++a Ka&jd=q8[a]P b=0;b<N;++b)if(ub(Ky)jd.Z1 b)R qm=I 24,S(jd Y6));partial_sort(jd.Zy,jd.Zy+qm,jd.W5,Y7 x,S y){U qo[a][x]-jj*vt[x]>qo[a][y]-jj*vt[y];});jd.Xa(qm);}pk.Xr(Zn)N*24,0);ji.Xr N,0 Vr++a){ji[a]=Vi q8[a]Y6;Hi(q8[a].Zy,q8[a].W5,pk.Zy+Qs)a*24);}}Zx uf{S qr Q[16];C Wp c9 Q[16][16],x9 Q[16];Zz vy(){Y9)Qe<qm;j Q5 n=0;Z8<qm Vw if(qr[i][k]>=0&&qr[i][k]!=qr[Vo)c9[Vo Kz=k;x9[Vo=n;}}S ug(S i,S j,C uh J n=x9[Vo;U n?c9[Vo[(uh*n)>>8]:j Qp qm=0,qj=Wr kq[16]{};Zz ng(Yc,Y k6 E qm==16 J bt=0,ni=-1,me=Jd rx[16]{};Z8<Uc;++k Ka jd=qr[Xi]P j=0;j<16;j++)rx[j]+=jd[j]==F[Vc;}Z7<16;i++E rx[i]>ni)ni=rx
[i],bt=i;if(kq[i]<kq[me])me=i;}qj=ni*10>=N*9?bt:me;if(k6<kq[qj])U;}kq[qj]=k6;V8)qr[Vb][qj]=Xn(i+1);qj=(qj+1)&15;qm=I qm+1,16);vy();}};M uf qg;Xd zb Q,zg Q;Xd ui Q,xy Q,na;Xd ga,pn;Xb gb,yz;Xh ke(V5&zk E N<4)U;Xb ev Q,mf Q;Z7+1<N;++i J a=Vb,b=F[i+1];ev[i]=sv(Ky Vf(Ky R mg Yu j=0;j<Xo;j++)mg+=qg.qr[a][j]==b;ui[a]=mg;ev[i]+=gb*(.001+40*s.qn)*mg/16.;mf[i]=ev[i];}na=0;ui[F.back()]Yu Zr if(ui[j]<ga)xy[na++]=j;S gc=((Uc)*58)/100;X5(mf,mf+gc,mf+(Uc))H thr=mf[gc]R q9=0;V8 E i+1==N||ev[i]<thr||i-q9+1>=16||!Vl(16)){Yd=q9;k<=i;++k){zb[Xi]=i-k+1;zg[Xi]=k-q9+1;}q9=i+1;}}}Xd ps Q,xd=0;Xb y4 Q;Xh k7(Yc){M pair<Y,S>xr Q;S n=0;Z8+1<N;++k J a=Xi,b=F[Vc H v=sv(Ky Vf(Ky;xr Kz={v-V v,y4[a])-k5*vt[b],a};}xd=V 1,I n,N/10));X5(xr,xr+xd-1,xr+n);Z7<xd;++i)ps[i]=xr[i].Xv;}Wg kr(V5&zk,Qu,C qe=0){Zm r0=Vu;Zj b0=Qt(r0 V1,b1=Qt r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Vi(((Zm)b1*Qt N)V1,y;{Yq xb=Yj[ps[((b1 Wz)*Qt xd)Wz]],su=-Vi((xd!=0)&((b1&0xFFFFu)<16384u));x=(xb&su)|(x&~su);}Yq px=F[x];T Zj cs=I qe?qe:24u,Qt ji[px]);Zm r1=Vu R pw=0;if(qe Hp&&(r1 V1<1073741824u J v=qg.qr[px][Vl(Xo)U4 y=X3;}Xz!cs||Qt(r1 V1<687194767u)y=Vi(((Zm)Qt r1*Qt N)V1;Yp{Zj k1=1u+Qt(((Zm)Qt r1*cs)V1 R y5=pk[Qs)px*24+Vl(Vi k1)];y=Yj[y5&0xFFFF];pw=y5 Wz D Jp)O Zm r2=Vu R ry=(qe||Qt(r2 V1<2576980378u)?I 6,N):N;S kf=1+Vi(((Zm)Qt r2*Qt ry)V1 Jx lt=x<y;Z5 sd=(r2&1ULL)!=0;if(pw&&((r2>>40)&3ULL))sd=(pw==2)X qe&&((r2>>42)&7ULL)<3ULL J rz=sd?zb[F[y]]:zg[px];kf=rz Qp a1=sd?x+1:V 0,x-kf+1),b1p=sd?y:x+1,c1=sd?I Uc,y+kf-1):y-1;S b2=sd?I x,y+kf):V y+1,x-kf+1);Vv=0;Va=lt?a1:y;Vt=lt?b1p:b2;X2=lt?c1:x;zz(Xt;Ye}if(N>=3&&b1<1073741824u J p1=Vl(N),d=1+ue(zk),p2=p1+d;if(p2>=N)O Vv=1;Va=p1;X2=p2;Vt=-1;vx(Xt;Ye}Zj rl=Qt(Vu V1 R jh=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jh=4+Vl(5)R d=ue(zk),i=Vl(N)Jx fw=(Vu&1ULL)!=0;Vv=0;Va=fw?i:i-d;Vt=fw?i+jh:i;X2=fw?i+jh+d-1:i+jh-1;if(Va<0||Vt<=Va||X2<Vt||X2>=N)O zz(Xt;Ye}Vz r3(V5&zk,Qu,S kk,S uj){Zm r=Vu R x=Vl(N),y X(r&7)<2&&xd)x=Yj[ps[Vl(xd)]]R u=F[x]X(r&24)&&K0)y=Yj[pk[24*u+Vl(1+Vl(I 12,K0)))]Xx];Xz(r&Jv Hp J v=X8[Vl(Xo)U4 y=X3 U0 y=Vl(N)X Jp)Wh a=I x+1,y),c=V x+1,y)R p=1+Vl(kk),q=1+Vl(kk)X(r&192)Ju)p=zb[F[y]],q=zg[u]X((r>>12)&15)<(C)uj)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U0 b=a+p,d=c+q;if(a<0||b>=c||d>N)K9;m.j=c;W bu=Vp J x=Xn(i-1),y=Xn(j-1),v=Xn(i),w=Xn(j)H2(y,w),t=sr(x,w),z=H3);};bu(a,c);bu(b,d);V4=(Yi[d]Wy[b])*(Ym[c]W3[a])-(Ym[d]W3[b])*(Yi[c]Wy[a]);Ye}Vz uk(Ya Qk;V7<b Vw Z v:xq[Xi])if(X3>=b&&X3<d)O Yd=c;k<d Vw Z v:km[Xi])if(X3>=b&&X3<c)O Ye}Vz mh(Ya Qk;V7<b Ji+d-b>hi[Xi])O Yd=c;k<d Ji+a-c<lo[Xi])Wh xs=d-c-(b-a)X xs)Yd=b;k<c Ji+xs<lo[Xi]||k+xs>hi[Xi])O U uk(Xt;}Xh wv(Yb Qk;S ul Q;W p=F.Vg;Hi(p+a,p+b,ul);Hi(p+c,p+d,Kn)W4(p+a+(d-c),p+b,(c-b)*Ve);Hi(ul,Kn,p+d-(b-a));Hi(Kn,Kn+(d-c),p+a);s.zf(a,d-1);}Vz jy(Ya){U Vv==2?mh(Xt:Vv==0?vu(Xt:jw(Xt;}J6 xe(Yb E Vv==2)wv(Xt;Xz Vv==0)u5(Xt;Yp wu(Xt;Uq);}Q2 xz(Ya,S mi,Y qf=Um E mi==0)U-Q3)V4*qv;X7 v=wt(s.G,s.qn,Q3)m.pg*0.001)-qf*Q3)V4*qv-Q3)Qw*2e-6;U(Wc+V4>qP&&V4>0)?Yk:v;}Xb u8(V5&zk,S mi Wq vz=Jd nj Yu it=0;it<4000&&nj<600;it++){Hj X!kr(Qf)U7 d=xz(s,m,mi)X d<0&&isfinite(d)){vz+=-d;nj++;}}U nj?(vz/nj)/0.9:1e-6;}M qc je;Xb kg=Yk;Xh qp(Yc E Wc>qP)U;Y f=s.qD(Jt f>kg){kg=f;je=s;}}Zx qb{J7 qx=1000000;Z5 z8=Zo S qy=0,q1 Q={},qO[Kx,zj Q;Ys)Xu fv[528]{},fx[528]{},qo[528]{};Zz nk(Yc){Km J&w=zj[Xi];w=Xs w+(qO[k]?2:-1),4,20);}xw(s
);Km)q1[Vc=q1[k]+qO[k];qy=q1[N];}Xd qt(S v,Jc){U V{0,U8-k,k-U1})Ws ks(Yc,Jc J v=Xi;fv[k]=U8-k;fx[k]=k-U1;qo[k]=zj[v];qO[k]=qo[k]*qt(v,k)Ws xw(Yc){Km)ks(s,k)Qp zh(T Qu)Q6 qy?q1[Uf]-q1[Va]:0 Qp u9(Jh b,S e)T{M T VH id=V9,7,8,9,10,11,12,13,14,15};VH vz{},sw{}J5 ya=[](T Xu*p)AL{VH Hb}P r=0;r<2;r++){T X6 sh=r?a-b:e-b;Yq to=r?e:b;Z i=r?b:a;i<to;i+=16){VH x=ya(fv+i)-sh,y=ya(fx+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<X6(to-i);sw|=d>8;vz+=d*ya(qo+i)D!nl(sw))U qx D nl(vz))U 0;VI t=(W0 vz<<16 Wz)+(W0 vz Wz)Us t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=X6 __attribute__((__vector_size__(16)));J8 yb>Z5 fy(S xf,S to,S sh,S&q4,yb&x0)T{if(xf>to)Ye S i=xf;M T qF id=V9,7};qF vz{},nm{}J5 ya=[](T Xu*p){qF Hb}Zg;i<=to;i+=8){qF x=ya(fv+i)-X6(sh),y=ya(fx+i)+X6(sh);qF d=x>y?x:y;d=d>nm?d:nm;if(i+7>to)d&=id<=X6(to-i);qF jz=d>X6(8)X __builtin_memcmp(&jz,&nm,Y0 jz))O vz+=d*ya(qo+i);}q4+=vz[0]+vz[1]+vz[2]+vz[3]+vz[4]+vz[5]+vz[6]+vz[7]Us!x0(q4);}J8 yb>S xg(Ya,S k8,yb x0)T{if(z8)U 0;T Yf=X2;if(Vv==2 J j=m.j,d=c+1,z=-k8 X!fy(a,b-1,d-b,z,x0)||!fy(j,c,a-j,z,x0)||!fy(b,j-1,d-j-b+a,z,x0))U qx;U z D Vv J Vd[c],u=qt(x,c),v=qt(y,a)X V Q7>8)U qx;U qo[a]*u+qo[c]*v-qO[a]-qO[c]D fx[a]+c-b+1>8||fv[b]+b-a>8)U qx;Yq z=u9(a,b,c+1)Us z==qx?z:z-k8 Ws jp(Ya,S q4 E z8)U;Yq bv=qy;qy+=q4;Yq a=Va,c=X2;if(Vv==1){ks(s,a);ks(s,c)U0 V7<=c;++k)ks(s,k)X qy){Yd=bv?a:0;k<=(bv?c:Uc);++k)q1[Vc=q1[k]+qO[k]X bv&&q4)Yd=c+2;k<=N Vw q1[k]+=q4;}}};Xb gf;M X7 um=0.253,gg=1.29,yd=1.16;M X7 r4=2.4;Xh mj(Yc,S u J i=U2,qm=Wr r=1./(Up)H xr[24],z3=0.002+100.0*s.qn;S*jd=pk.Vg+24*u;Z v:q8[u]J j=X3,p=Xn(j-1)H u4=sv(Q7 Vf(Q7,r5=sv(p,v)Vf(p,v)R dv=V6(v,i+(i<j)),du=V6(u,j-(i<j));ll e8,e9;if(i<j){ll om=Yi[j]Wy[i+1],pm=Ym[j]W3[i+1];e8=qR[v]*pm-x8[v]*om;e9=om*x8[u]-pm*qR[u]U0{ll om1=Yi[i+1]Wy[j+1],pm1=Ym[i+1]W3[j+1],om2=Yi[i]Wy[j],pm2=Ym[i]W3[j];e8=om1*x8[v]-pm1*qR[v];e9=qR[u]*pm2-x8[u]*om2 Jw gh=z3*I 0.5,0.06*dv)+Xs 0.65*Y(e8)Hw)H gi=z3*I 0.5,0.06*du)+Xs 0.65*Y(e9)Hw)R y5=((gh<=gi?2:1)<<16)|v;Y y6=p<0?0:r5-pl[p]H zl=u4-gf*br[Vn-k5*y6-(1-k5)*vt[v]*jj-I gh,gi)-z3*(0.25*abs(i-j)/N)X p>=0)zl-=yz*z3*(ui[p]/16.0)X v==q8[u].front())zl+=.35*z3;Y z=u4*r,sx=z-(vt[v]+pl[u])*r,di=abs(i+1-j),r6=r*br[Vn H pu=e9*(r*qv),pv=e8*(r*qv)H k9=Xs I pu+.1*du,pv+.1*dv),-1.,3.)H xu=.29*I 8.,.2*I du,dv))-.74*Je.2*du)-.54*Je.2*dv)H x4=1.9*z+3.02*sx-1.16*V 0.,sx)-1.18*y6*r-1.37*Je r6);x4+=xu-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q8[u].front());x4-=gg*(p>=0?ui[p]/16.:0.);x4-=yd*(.39*Xs pu,-1.,3.)+.25*Xs pv,-1.,3.)-.24*Xs I pu,pv),-1.,2.)+.71*k9+.51*Xs k9,0.,2.));zl=(1.-um)*zl*(r*4.9)+um*x4-r4*(i+1==j)R k=qm++;X4 k&&xr[k-1]<zl){xr[k]=xr[k-1];jd[k]=jd[k-1];--k;}xr[k]=zl;jd[k]=y5;}}Xb j2(Yc Wq vz=Hf;Z Vj++v)vz+=abs(Y(qR[v])*Ym[N]-Y(x8[v])*Yi[N])*qv;U Xs 0.003*N/(vz+0.1),0.45,4.0);}Xd va Q[32],ml[25][32];Xh mm(S u,C sh J cs=I sh,(C)K0);Z7<32;++i J h=ml[cs][i];va[u][i]=cs?pk[u*24+h]:u;}}Xh mo(C sh){Z7<=N;Ut qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Wq gj=0,g=Jd j Yu i=1;i<=k;++i)g+=Um/i;Z7<k;++i){gj+=g/k;g-=Um/(i+1);X4 j<32&&(j+.5)<32*gj)ml[k][j++]=i;}}Z u=0;u<N;++u){mm(u,sh)P Vj++v)qd[Vn=(sr(Q7&Xk+((sr(Q7 X0<<19);}}Xd mp=2,r7=6,mr=3;Vz gk(V5&zk,Qu){Zm r=Vu R u=Uz Zm(Zj(r))*N)V1 X S(r>>Kr(r Wz Xx)*na)Wz];Xz(r&3)Ju&&xd)u=ps[((r Wz Xx)*xd)Wz]R id=0,x=U2,e=va[u][(r>>35)&31]R v=e Xx;if(Uz r>>47)&7)<mp Hp){id=((r>>56)*Xo)>>8;v=X8[id]X v<0||Xn(x+1)==v){id=qg.ug(u,id
,(r>>4)&255);v=X8[id U4}e=v Qp y=X3 X Jp)O Z5 x5=x<y;Z5 za=((e Wz)&&((r>>40)&3))?Z5(e X0:Z5(r>>42&1)R kf=1+Uz(r>>50 Xx)*r7)>>14)X Uz r>>43)&7)<mr)kf=za?zb[v]:zg[u];{if(za?(x+S(x5)<U8-8||x+S(x5)>U1+8):(y-S(x5)<W9-8||y-S(x5)>Wd+8))O}if(!(e Wz)&&mp>S(r>>47&7)Hp J bw=id;kf=1;if(za){X4 y+kf<N&&qg.qr[F[y+kf-1]][bw]==F[y+kf])++kf U0{X4 x>=kf&&qg.qr[F[x-kf]][bw]==F[x+1-kf])++kf;}}S z=za?y+kf:x+1-kf;S a=Va=x5?I x+1,V 0,z)):y;S b=Vt=x5?(za?y:x+1):I x,V y+1,z))R c=x5?V y,I N,z)):x+1;X2=c-1;S i=a?Hm-Kg,j=F[b-1],k=J9-1],A=Hm],qO=F[b],qN=c==N?N:J9];Zj g=qd[i][qO]+qd[j][qN]+qd[k][A],h=Vh[i]+Vh[j]+Vh[k];m.pg=S(g&Yv-S(h&Yv;Qw=S(g Vm-S(h Vm;V4=(Yi[c]Wy[b])*(Wn)-(Ym[c]W3[b])*(Wm);Ye}Xd kt Q[6],xc Q,gl;Xb gm,ja;M Xu jk Q4;Y3 S vb(Yc,Jh c Ue=Hm-1],v=J9-1],Vd[c]Us jk[u][y]+jk[v][x]-jk[u][x]-jk[v][y];}Xh un(Yc,S u J a=U2+1,n=0,k[6]X a<N)Z z=0;z<K0;z Q5 b=Yj[pk[24*u+z]Xx]R d=abs(b-a)X!b||d<2 Uu v=F[b-1],Vd[b]R A=V6(x,b)+V6(y,a)R qP=V6(u,b-1)+V6(v,a-1)R g=vb(s,Ky-S(gm*28000*Q3(d)/N+.16*I 9,I A,qP)))Jt n>=6&&g<=k[5]Uu t=I n,5);X4 t&&k[t-1]<g)k[t]=k[t-1],kt[u][t]=kt[u][t-1],--t;k[t]=g;kt[u][t]=y;n=I 6,n+1);}xc[u]=n;}Vz gn(V5&r,Qu,S kk,S uj Ue=Xc(N),x=U2+1 X!xc[u]||x>=N)Wh y=Yj[kt[u][Xc(1+Xc(xc[u]))]]X x>y)Ud(x,y)X!x||x+1>=y)Wh Kq,d=Wr qk=-1e99;Qe<gl;j++){Zm w=Kb R i=1+Uz(w V1*kk)V1 R k=(w&15)<(C)uj?i:1+Uz(w>>8 Xx)*kk)Wz)R A=x-(w&16?i:0),qN=y-(w&16?k:0),qP=A+i,qO=qN+k X!A||A<0||qP>=qN||qO>=N Uu f=w&16?vb(s,A,qN):vb(s,qP,qO);ll zd=(Yi[qO]Wy[qP])*(Ym[qN]W3[A])-(Ym[qO]W3[qP])*(Yi[qN]Wy[A])H q=f-zd*ja;if(q>qk)qk=q,a=A,b=qP,c=qN,d=qO,V4=zd D!a)K9;m.j=c;W jf=Vp J x=Wa,y=F[j-1],v=Vb,w=F[j]H2(y,w),t=sr(x,w),z=H3);};jf(a,c);jf(b,d);Ye}Xb vc[4096];Xd ms,mt;Vz fan(V5&r,Qu,Xw gp,Y&zm){Zm a=Kb,b=Kb R u=Uz Zm(Zj(a))*N)V1 X S(a>>Kr(a Wz Xx)*na)Wz];Xz!(a&3)&&xd)u=ps[((a Wz Xx)*xd)Wz]R i=U2+1,e=va[u][a>>35&31],v=e Xx;if(S(a>>46&7)<mp Hp){v=X8[(a>>56)*Xo>>8 U4 e=v Qp j=X3 X i==j||i-1==j)O Z5 za=e Wz&&(a>>40&3)?Z5(e X0:Z5(a>>42&1)X za?V6(v,i-(i>j))>8:V6(u,j-(i<=j))>8)Wh x=i==N?N:Vb,y=!j?N:F[j-1];ll q=Yi[j]Wy[i],p=Ym[j]W3[i]H qK=qv*qf*p,qJ=qv*qf*q;S kf=S(a>>43&7)<mr?(za?zb[v]:zg[u]):1+Uz(a>>50)*mt)>>14)R mn=i<j?(za?j+1:0):j+1,mx=i<j?(za?N:i-1):i-1;if(mn>mx)Wh k=za?I mx,j+kf):V mn,i-kf);Zj l=qd[Vn,h=Vh[u]+Vh[y];X7 z3=We;Y th=1/z4,qk=Jd mv=-1;Qb;t<ms;t Q5 w=k+(za?t:-t)X w>mx||w<mn)w=za?mn+t-1:mx-t+1;if(w<mn||w>mx)Yy S o=w?F[w-Kg,d=w<N?F[w]:N;Zj ge=l+qd[y][d]+qd[o][x],k8=h+Vh[o]R dg=S(ge&Yv-S(k8&Yv,dr=S(ge Vm-S(k8 Vm H xa=vc[b&4095]*th;Y z=gp+dg*z3-dr*2e-6-(Yi[w]Wy Qc*qK+(Ym[w]W3 Qc*qJ+xa;if(z>qk){qk=z;zm=xa;mv=w;m.pg=dg;Qw=dr;Yy}b>>=12 D mv<0)O k=mv;Va=I{i,j,k});X2=V{i,j,k})-1;Vt=i+j+k-Va-X2-1;V4=(Yi[k]Wy Qc*p-(Ym[k]W3 Qc*q;Ye}Xd uq,py;Wg r8(Yb,qb&w,Y xa,Kl,RNG&r J Yw=Uf;Z5 zt=b-a<c-b;if(I b-a,c-b)>4||c-a<3)O Zm ww[8]={}J5&jd=zt?ko:kw;W jf=Y7 v Ka*p=&jd[kv*v]P z=0;z<kv;z++)ww[z]|=p[z];}R l=zt?b:a,h=zt?c:b;Yd=zt?a:b;k<(zt?b:c)Vw jf(Xi)R p Q,t Q,n=0,f=0;Z5 mw=py&&Xc(16)<py;S kh=-1;Z d=0;d<h-l;d Q5 k=zt?l+d:h-d-1,x=Xi;Z5 my=ww[x>>6]>>(x&63)&1 X!my&&mw&&k==kh){my=Hg;jf(x)D my E n>=uq)O t Kz=x;if(mw&&((zt?zb[x]:zg[x])>1))kh=k+(zt?1:-1)U0 p[a+f++]=x D!n||!f)O if(zt){Hi(F.Zy+a,F.Zy+b,p+a+f);Hi(t,t+n,p+c-n)U0{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hi(F.Zy+b,F.Zy+c,p+a+n)Qp dg=0,de=0,xg=-Jz,u=Xn(a-1),v=u;ll po=Yi[a],dc Yu i=a;i<=c;i Q5 x=i==c?Xn(c):p[i],y=Xn(i);Zj j=sr(u,x),
k=sr(v,y);dg+=S(j&Xk-S(k&Xk;de+=S(j X0-S(k X0;u=x;v=y;if(i==c)Yy S d=V6(x,i)X d>8)O xg+=d*w.zj[x];dc+=(po-Yi[Yj[x]])*x8[x];po+=qR[x]D Wc+dc>qP||dg*Xp-de*2e-6-qf*dc*qv+xa<=qa*xg)O Hi(p+a,p+c,F.Zy+a);s.zf(a,c-1);Wc+=dc;s.Gi+=dg;s.Ei+=de;s.k4();w.jp(s,m,xg);Ye}Xb y7[65536],bx,v0;Xd gq,bz;Wg mz(V5&r,Qu,Xw qa,Y&zm J a=(xd&&Xc(4)Ju)?(Yj[Qq]+1)%N:Xc(N)R jh=I N-a,Xc(16)<bz?zb[Hm]]:1+Xc(gq))R b=a+jh,Vd[b-1],fj=0,fk=N-jh;Z i=a;i<b;i++Ue=Vb;fj=V fj,W9-i+a);fk=I fk,Wd-i+a)P v:km[u])if(X3<a)fj=V fj,X3+1)P U3)if(X3>=b)fk=I fk,X3-jh)D fj>fk)Wh l=Xn(a-1),h=Xn(b)J5 zl=Vp){Zj z=sr(K1 Us S(z&Xk*We-S(z X0*2.e-6;}H jj=Kc*(Wn),b3=Kc*(Wm)H c0=zl(l,x)+zl(y,h)-zl(l,h)-jj*Yi[a]+b3*Ym[a];C r9=Kb Xx;Y qM=bx/z4,ss=Jd q3=-1;Y qk=c0+qM*v0*y7[Kb Xx]-I 2.e-3,qa*8);Yd=fj;k<=fk+jh;k++E(k>=a&&k<=b)||(k<a?k:k-jh)<fj||(k<a?k:k-jh)>fk Uu i=Xn(k-1),j=Xn(k)H z=zl(i,x)+zl(y,j)-zl(K1-jj*Yi[k]+b3*Ym[k]H nx=y7[(r9+k)Xx]*qM;if(z+nx>qk)qk=z+nx,q3=k,ss=nx D q3<0)O Va=I a,q3);X2=V b,q3)-1;Vt=q3<a?a:b;zz(Xt;zm=V 0.,ss);Ye}Xd nn,ye Q[12],nr Q;Xh zq(){Z Vj v Q5 n=Wr ud[12]P Z3{if(qo[Vn<-1e6 U7 x=qo[Vn-jj*pl[u]R t=I 11,n)X n==12&&x<=ud[11])B X4 t&&x>ud[t-1])ud[t]=ud[t-1],ye[v][t]=ye[v][t-1],t--;ud[t]=x;ye[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xd vd;Xb jq,zv,ve;Xb y8,m0,m1,z5;M array<ll,3>m2[24];Xd qz;Xd np,vf;Xb y9;Xd fz Q4;Xd b4,m3;J8 qM,class qF>AL J6 swing(qM*A,S x,S y,S W1,S Xv){qM t[528];Yq n=x+y,qS=32/Y0(qM)J5 zm=[](qM*to,T qM*xf,S n,qM jf)AL{S i=0;qF v Zg;i+qS<=n;i+=qS){Zw&v,xf+i,Jv;v+=jf;Zw to+i,&v,32)D i<n E n>=qS){Zw&v,xf+n-qS,Jv;v+=jf;Zw to+n-qS,&v,32)U0 for(;i<n;Ut to[i]=xf[i]+jf;}};zm(t,A,n,0);zm(A,t+x,y,W1);zm(A+y,t,x,Xv);}J6 ur(Hu Qu,S q4 E w.z8){xe(Xt;U;}Yq a=Va,x=Vt-a,y=Uf-Vt,n=x+y,e=a+n,q=I x,y)R*p=F.Vg X q<=4){M Wi id=V9,7};M T VS is=V9,7}Jx up=x<=y;Yq l=n-q,xf=up?q:-q,W1=up?0:q,cz=a+(up?l:0),hc=up?a:Vt;Yq dO=up?S(Yi[a]Wy[Vt]):S(Yi[e]Wy[Vt]),dP=up?S(Ym[a]W3[Vt]):S(Ym[e]W3[Vt])R wx[4];Z8<q Vw wx[k]=p[hc+k]R*T TO=(S*)Yi+1,*T TP=(S*)Ym+1;W xs=Y7 o)AL{Yq k=a+W1+o;Wi in=id<l-o;T VS is2=is<X6(l-o)J5 nq=Y7*A,S jf)AL{VI v,w;Zw&v,A+k+xf,Jv;Zw&w,A+k,Jv;v=in?v+jf:w;Zw A+k,&v,Jv;}J5 nu=[&](Xu*A,S jf)AL{VS v,w;Zw&v,A+k+xf,16);Zw&w,A+k,16);v=is2?v+X6(jf):w;Zw A+k,&v,16)Us v;};nq(p,0);nq(TO,dO);nq(TP,dP);nu(w.fv,xf);nu(w.fx,-xf);nu(w.qo,0);}X up)Z o=0;o<l;o+=8)xs(o);Yp Z o=(l-1)&~7;o>=0;o-=8)xs(o)R uo=TO[cz-1],up2=TP[cz-1];Z8<q Vw{Yq v=wx[k],z=cz+k;T W&f=yw[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fv[z]=f.e-z;w.fx[z]=z-f.l;w.qo[z]=w.zj[v];}V7<e Vw Yj[Ug]=k U0{S*z=p+a,t Q X x<y){Zw t,z,Ve*x)W4(z,z+x,Ve*y);Zw z+y,t,Ve*x)U0{Zw t,z+x,Ve*y)W4(z+y,z,Ve*x);Zw z,t,Ve*y);}ll o=Yi[a],r=Ym[a];V7<e;k Q5 v=Ug;W&z=yw[v];X3=k;Yi[Vc=o+=z.o;Ym[Vc=r+=z.p;w.fv[k]=z.e-k;w.fx[k]=k-z.l;w.qo[k]=w.zj[v];}}S bv=Hn;Hn+=q4;if(bv||Hn J q9=bv?Jg[a]:0;V7<e;k+=8){VS u,v,c;Zw&u,w.fv+k,16);Zw&v,w.fx+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yr(u,VI);Zw w.qO+k,&d,Jv;}V7<e Vw Jg[Vc=q9+=w.qO[k]X Hn E!bv)fill(Jg+1,Jg+a+1,0)X!bv)fill(Jg+e+1,Jg+N+1,q9);Xz q4)Yd=e+1;k<=N Vw Jg[k]+=q4;Qa Va)s.u4(Va-1);s.u4(Va+y-1);s.u4(X2);Uq);}Zx v1{S yf Q[16],qj=0;Z5 xy=Zo Zz xo(){W2 fill_n(yf[u],16,-1)P Z3 Qb;t<Xo;t Q5 v=X8[t]X v>=0)yf[v][t]=u;}}Zx nv{S i,j,k;}R gs(Yc,S g,nv*hd,S c2 E!xy||Xo<4)U 0;Yq u=F[g-1],v=F[g]R m=0,l=0,r=0,k8[4],vs[4],t=qj;W nw=Vp,Jc E i<j?(k<i||k>j):(k>j&&k<i))hd[m++]={i,j,k};}X++qj>=Xo)qj=0;W jf=Vp,S t J a=Wa,b=F[j]
R h=i-1,k=j+1;h=V 0,i-zg[a]),k=I N,j+zb[b]);nw(i,j,k);nw(i,j,h);};constexpr S wy=2;Z z=0;z<Xo;z++){t=(t+1==Xo?0:t+1)R a=yf[v][t],b=X8[t]X a==u||b==v Uu i=a==-1?-1:Yj[a]+1,j=b==-1?-1:Yj[b]X i==-1&&j==-1)B Z5 p=l<wy&&a!=-1&&i!=g+1,q=r<wy&&b!=-1&&j+1!=g;Z x=0;x<l;x++)if(k8[x]==a)p=Zo Z x=0;x<r;x++)if(vs[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nw(g,j,i)X p){k8[l++]=a;jf(i,g,t)D q){vs[r++]=b;jf(g,j,t)D l>=wy&&r>=wy)Yy}U m;}}zw;Zx Tide{S at=2048,gt[32768]R xo(ll c,ll g,ll e)T{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Z5 m4(Ya,Y j3)Q6 at-gt[xo(Wc+V4,s.Gi+m.pg,s.Ei+Qw)]<=32 Ws x6(Yc){gt[xo(Wc,s.Gi,s.Ei)]=++at;}}vg;Xd vh[24][3],b5[24][3];Zx he{Y zi=0,yg=0,j4,ki,j5,z6=0,rr[Hk,bb[Hk;L rf[Hk,bf[Hk;Zz xw(){zi=0 Ws jp(Yc,Y q2){j4=Xp;ki=Up H x7 Q;X1(pl,N,rr);X1(vt,N,bb);rr[N]=bb[N]=-1e9;Z8<Uc;k++Ue=Xi,v=F[Vc;C e=Vh[u];x7[k]=pl[u]+vt[v]-(e&Yv*j4+(e Xy Qp x=Uc-V 1,N/Jv;X5(x7,x7+x,x7+Uc)H h=x7[x]+.035*ki X!z6)z6=h;Yp z6+=.22*(h-z6);yg=V.03*ki,z6);zi=.855;zi*=Xs.958-q2,0.,.16)*6.25;j5=.70*ki;Z u=0;u<=N;u++)rf[u]=L(rr[u]-yg),bf[u]=L(bb[u]);}Z0 L c3(S u,S v,Zj e)T{Y z=rr[u]+bb[v]-(e&Yv*j4+(e Xy;U L(zi*Xs z-yg,0.,j5));}Z0 Y wa(S x,S y,S z,S A,S qP,S qN,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q6 c3(x,qP,e)+c3(y,qN,f)+c3(z,A,g)-c3(x,A,h)-c3(y,qP,i)-c3(z,qN,j);}Z0 Y jf(Ya)T{if(!zi||Vv)U 0.;Yf=X2;S x=a?Hm-Kg,y=F[b-1],z=J9],A=Hm],qP=F[b],qN=c+1<N?J9+Kg;U wa(x,y,z,A,qP,qN,qd[x][qP],qd[y][qN],qd[z][A],Vh[x],Vh[y],Vh[z]);}}zr;Zx b6{Zx Way{X6 a,b;S f0;Hl hf{Way fl[2];};hf hg Q4;Zx wb{X6 i,j,x,y;};wb x6(Ya,S g J l=Va,c=Vt,h=Uf;S zh=g==l?h:g==c?l:c,gu=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xn(zh-1),y=Xn(gu)Us{(X6)a,(X6)b,(X6)x,(X6)y}Ws wc(wb u E xv)Ud(u.i,u.j),Ud(u.x,u.y)J5&h=hg[u.i][u.j]R n=2;Jc=0;X4 k<n-1&&(h.fl[k].a!=u.x||h.fl[k].b!=u.y))k++Zg;k;k--)h.fl[k]=h.fl[k-1];h.fl[0]={u.x,u.y,vg.at}Qp f4(Yc,S g,v1::nv*c2,S tc J a=F[g-1],b=F[g]J5&h=xv?hg[b][a]:hg[a][b]R n=2;Z v=0;v<n;v++Ka q=h.fl[v]X!q.f0)Yy S x=q.a,y=q.b;if(xv)Ud(x,y)R i=x<0?0:Yj[x]+1,j=y<0?N:Yj[y]X i==g||j==g)B W jf=Y7 p,S q,Jc E p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;if(k==q||k==p)U;c2[tc++]={p,q,k};}X j<N)jf(g,j,i);Xz i>0)jf(i,g,j);}U tc;}}kl;Zx Memo{Zx Cell{C xr;S f0;L j6;}gv[65536];C hh(Ya){C x=F[Va]*509+F[Vt],y=F[X2]*509+F[Vt-1];C z=(Xn(Va-1)+1)*509+Xn(Uf)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gw;Xd jr;Wg ku;J7 gx=5;Wg zx(Hu Qu,Y j6,Kl,S q6){TK(q6==qz?0:4)if(q6==qz)ku=false,jr=8;C xo=gw.hh(Xt;W&m5=gw.gv[xo Wz];L ny=j6;if(m5.f0&&m5.xr==xo&&vg.at-m5.f0<1024&&j6<=m5.j6+.024*z5)Wh k8=Jz;m2[q6]={Wc,s.Gi,s.Ei}J5 no=[]Vi{O}R v=Jl,m,k8,no)X v==w.qx)O TK(5)ur(s,w,m,v);j6-=v*qa;TK(1)S n0[3]={Va,Va+Uf-Vt,Uf}R g=-1;Y gy=1e5;W we=Y7 k E k<=0||k>=N)U;S x=F[k-1],y=Xi;Zj e=Vh[x]H z=(e&Yv*Xp-Hh*((e Vm*.001)-pl[x]-vt[y]X z<gy)g=k,gy=z;}P t=0;t<3;t Q5 k=n0[t];we(k);vh[q6][t]=Xn(k-1);b5[q6][t]=Xn(k);}Yd=q6+1;k<=qz Vw Qe<3;j Q5 x=vh[k][j]X x>=0&&Xn(Yj[x]+1)==b5[k][j])we(Yj[x]+1)D g>0 Ue=F[g-1],v=F[g]R j5=I K0,m3)R n=I nn,nr[v])H qk=q6?-zv:0.,yh=Wr j7=q6?-zv-m0*z5:0.;Y wf=q6?m1*z5:0.;qw us,vi;S gz=N,g0=N Jx pz=q6&&!ku;Y Xv=qk,kj=0.;S ut=j5+n;S m6=ut?b4:0;v1::nv x9[64]R tc=zw.gs(s,g,x9,gx);tc=kl.f4(s,g,x9,tc);Ys)Xd ci[136],cj[136],ck[136]R ns=0;Yq*qK=F.Vg,*qJ=Yj.Vg;T rp*TO=Yi,*TP=Ym;Z t=tc;t--;Ka&o=x9[t]X o.i==o.j||o.i==
o.j+1)B ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k D m6 J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]P z0=0;z0<ut;z0 Q5 z=j5==n?(z0>>1)+((z0&1)?j5:0):z0,i=g,j=g;if(z<j5)j=qJ[pk[u*24+z]Xx];Yp i=qJ[ye[v][z-j5]]+1 Jx in=i>j;Yq a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*Uz i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qb,z=0,kf=1;t<m6;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-kf);ck[ns+1]=I h1[z],k1[z]+kf);ns+=use[z]X++z==ut)z=0,++kf;}}TK(2)Z t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wi qQ=W0{}+524287;Xe sf=Xp,cf=Kc,pf=qa,sc=.72*z5,sl=zr.j4,li=zr.j5,st=zr.zi,rm=j6;Yq*lk=(Yq*)Vh,*jn=(Yq*)qd;W f5=[](VI x)AL{U Yr(x,VF);}J5 m7=[Ks,q-(q>0?W0{}+1:W0{}))Us q==0?W0{}+N:x;}J5 yl=[Ks,q+(q==N))Us q==N?W0{}+N:x;}J5 wz=[&](VI x,VI y,VI e)AL{VF z=(VF)qu(zr.rf,x)+(VF)qu(zr.bf,y)-f5(e&qQ)*sl+f5(W0((VU)e Vm)*2e-6f;z=z>0?z:(VF){}Us z<li?z:(VF){}+li;};Ys)M L wg[136];M C Wp z7[17];{Xe gy=L(j7)-1e-6f;Qb;t<ns;t+=8){Wi qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),rb=qE<qI?qE:qI,hj=qE+qI-rb,qG=rb<K?rb:K,qO=hj>K?hj:K,qN=qE+qI+K-qG-qO;VI ok=(K!=rb)&(K!=hj)&~((qG==Va)&(qO==Uf)&(qN==n0[1])Jt!w.z8)ok&=(f6(w.fx,qG)+qO-qN<=8)&(f6(w.fv,qN)+qN-qG<=8);Wi x1=m7(qE),y1=yl(qE),x2=m7(qI),y2=yl(qI),x3=m7(K),y3=yl(K);Wi f1=qu(jn,x1*505+y2),f2=qu(jn,x2*505+y3),f3=qu(jn,x3*505+y1);Wi l1=qu(lk,x1),l2=qu(lk,x2),l3=qu(lk,x3);T VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wi po=qu(TO,qE),pp=qu(TP,qE);VF m8=rm+f5(W0(A&(VU)qQ)-W0(qC&(VU)qQ))*sf-f5(W0(A Vm-W0(qC Vm)*2e-6f-(f5(qu(TO,K)-po)*f5(qu(TP,qI)-pp)-f5(qu(TP,K)-pp)*f5(qu(TO,qI)-po))*cf;if(Hn)m8+=pf*f5(qu(Jg,qO)-qu(Jg,qG)Jt st){ok&=m8+sc>gy;m8+=st*(wz(x1,y2,f1)+wz(x2,y3,f2)+wz(x3,y1,f3)-wz(x1,y1,l1)-wz(x2,y2,l2)-wz(x3,y3,l3));}*Yl(wg+t)=m8;z7[t>>3]=m9(ok&(m8>gy));}}TK(3)Qb;t<ns;t+=8){for(C f=z7[t>>3];f;f&=f-1 E wg[t+Un(f)]<=L(j7)-1e-6f)B Yq q=t+Un(f),i=ci[q],j=cj[q],k=ck[q],a=I K1,b=V K1,qG=I a,k),qO=V b,k),qN=a+b+k-qG-qO;Yq xi=i?qK[i-Kg,yi=i<N?qK[i]:N,xj=j?qK[j-Kg,yj=qK[j],xk=k?qK[k-Kg,yk=k<N?qK[k]:N;T ll po=TO[i],pp=TP[i];qw h;h.a=qG;h.b=qN;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vh[xi]+Vh[xj]+Vh[xk];h.pg=S(A&Yv-S(qC&Yv;h.ph=S(A Vm-S(qC Vm H m8=j6+h.pg*Xp-.000002*h.ph-h.dC*Kc;S d=w.zh(h)H b7=0;if(zr.zi E m8+qa*d+.72*z5<=j7)B m8+=b7=zr.wa(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vh[xi],Vh[xj],Vh[xk])D m8+qa*d<=j7)B TK(4)S p=Jl,h,d,Y7 z){U m8<=qa*z+j7;});TK(5)if(p==w.qx||m8<=qa*p+j7 U7 f7=j6+xz(s,h,1,qf)+b7;Y j3=f7-qa*p;if(j3<=j7)B array<ll,3>xr{Wc+h.dC,s.Gi+h.pg,s.Ei+h.ph}R ix=q6;X4 ix<=qz&&m2[ix]!=xr)ix++X ix<=qz)B if(j3>0 E vg.m4(s,h,j3)||!ql(s,h))B W b8=kl.x6(s,h,g)X q6&&jr){--jr;if(zx(s,w,h,p*qa,Ww(b8);Ye}}kl.wc(b8);TK(4)ur(s,w,h,p);TK(1)Ye}{W n5=Y7 x,S y,Zj e E x==N||y==N)U 0.;Y q=Wu Us q-(e&Yv*Xp+Hh*((e Vm*.001);}H c2=V{n5(xi,yj,e1),n5(xj,yk,e2),n5(xk,yi,e3)});j3+=I wf,y8*c2)X j3<=(pz?Xv:qk)Uu x=qK[qG],y=qK[qO-1]X np-fz[x][y]<vf)j3-=y9*z5;if(j3<=(pz?Xv:qk)||!ql(s,h))B if(j3>qk E pz)vi=us,Xv=qk,kj=yh;qk=j3;us=h;yh=f7;gz=x;g0=y;}Xz h.a!=us.a||h.b!=us.b||h.c!=us.c){vi=h;Xv=j3;kj=f7;}j7=V j7,(pz?Xv:qk)-wf);}Qa us.b){b6::wb fl=kl.x6(s,us,g)X zx(s,w,us,yh,Ww(fl);Ye}fz[gz][g0]=np;if(vi.b&&!ku){ku=Hg;b6::wb fl=kl.x6(s,vi,g)X zx(s,w,vi,kj,Ww(fl);Ye}}}}qw n6;n6.a=Va;n6.c=X2;n6.b=n0[1];n6.dC=-V4;n6.pg=-m.pg;n6.ph=-Qw;TK(4)ur(s,w,n6,-v);TK(1)m5={xo,vg.at,ny};O}Zx ta{S w0=0,n Q,zo Q;Zz jp(Yc){++w0 Xf Ue=Xi,v=Xn(k+1)X n[u]&&zo[u]==
v)n[u]++;Yp n[u]=1,zo[u]=v;}}Y zi Yx Q6 n[a]&&zo[a]==b?Je Y(n[a])/V w0,1)):0.;}}xm;Zx wh{using b9=Zm;J7 qQ=3841,qL=8192,K=12288,qI=4096;Zx Arc{X6 v,kh;Hl db{S hl,qr;Y wg;Hl hn{b9 xr;S tb;ll ym;b9 rc;Hl Map{hn v2[qQ+1]R qm=Jd jd[qL]={};Xu W1[4][qI],qr[4][qQ+1];Zz xw(){qm=0;Ur(jd,0,Y0(jd));Ur(W1,0,Y0 W1)Qp qj(b9 x){C g=(x*0x9e3779b97f4a7c15ull)>>(64-13);X4 jd[g]&&v2[jd[g]].xr!=x)g=(g+1)&(qL-1)Us g Qp jf(b9 x,b9 rc=0 J&i=jd[qj(x)]X!i){i=++qm;v2[i]={x,-1,0,rc}P b=0;b<4;b++Ka&w=W1[b][(rc>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}U i;}}td[2];db g1[2][K];Arc te Q[K];Xu p[qQ]Q;b9 xr Xm,w5[qQ],tag Q,tf[qQ]R n=Jd size=3840;Y q9=0.283,qr=q9;wh(){RNG r(93979)P z=0;z<512;z++){xr[z]=(Kb&~511ull)|z;if(z<505)tag[z]=Kb&~(b9(qI-1)<<((z&3)*12));}}Zz ng(Yc,Y q2 E q2<qr||n>=size||n>=qQ-1)U;X1(F.Vg,N,p Kz);qr+=(.985-q9)/size Ws uu(Z4,Y jz,S yo=0,Y qf=1.){X1(F.Vg,N,p[n])R r=n+1-yo Y1(w5,r,0)Y1(tf,r,0);Map*x=td,*y=td+1;db*u=g1[0],*v=g1[1];x->xw();x->v2[x->jf(0)].tb=0;u[0]={N,-1,0}H j4=We;Y qk=Qz;S end=-1,ho=-1;Y zm=0;W w=[&]Yx{Zj h=qd[a][b]Us(h&Yv*j4-(h Xy;}R by[qQ]Xf E!(k&3)&&Yt>jz)Yy y->xw()P j=0;j<r;j Q5 v=p[j+yo][k];w5[j]^=xr[v];tf[j]^=tag[v];by[j]=y->jf(w5[j],tf[j])Qp q=Jd bw=Xi,yz=k?F[k-Kg;zm+=w(yz,bw)Wy[k]*x8[bw]*qv*qf;Z h=1;h<=x->qm;h++){hn&xf=x->v2[h]X xf.tb<0)B Z b=0;b<4;b++)Z t=y->W1[b][(xf.rc>>(12*b))&(qI-1)];t;t=y->qr[b][t]){b9 q4=xf.xr^y->v2[t].xr;S z=q4&511 X(z&3)!=b||z>=N||q4!=xr[z]||lo[z]>k||hi[z]<k U7 f7=-1e30;S arg Yu i=xf.tb;i>=0;i=u[i].qr Wq f=u[i].wg+w(u[i].hl,z)X f>f7)f7=f,arg=i;}f7-=xf.ym*x8[z]*qv*qf;hn&to=y->v2[t];to.ym=xf.ym+qR[z]X q>=K)B te[k][q]={(X6)z,(X6)arg};v[q]={z,to.tb,f7};to.tb=q;if(t==by[r-1]J zo=k+1<N?F[Vc:N;Y f=f7-zm+w(z,zo)-w(bw,zo)X f>qk)qk=f,end=k,ho=q;}++q;Qa!q)Yy Ud(Q7;Ud(x,y)D end<0)U;W p3=F;Yd=end;k>=0;k--Ka a=te[k][ho];ho=a.kh;p3[k]=a.v D zy(p3)&&d7(p3)>s.qD()+Qz E ju(p3)<=qP)s.xw(p3),Uy Xz qf<2.5&&Yt<jz)uu(s,jz,yo,qf==1.?1.5:2.5);}}};M wh fm;Zx Flow{Zm wi Q[8]={};Xu kh Q={},k9 Q={}R wj=Wr ur=1.,hp=1.,uv=1.,uw=-1.;Zz p4(Yc,Y qs J hq=0,jf=0,g3=0 Xf Ue=Xi,v=k==Uc?N:F[Vc;Zm&jd=wi[u][v/64],h=Jb(v&63);hq+=v!=kh[u];jf+=!(jd&h);jd|=h;g3+=I 12,abs(k9[u]-k));k9[u]=k;kh[u]=v D++wj==1)U;Y z=hq+.03*N;ur+=.2*Q3(hq)/N-ur);hp+=.2*(jf/z-hp)H tj=Xs g3/(9.*z)-(1.23-.46*qs),-.55,.55);uv=exp(0.5625*tj)H n7=hp;if(uw<0&&qs<jq&&qs>=.18&&n7<0.07){uw=qs;jq=qs;}}}vv;Zx tk{S yp=1,n9=12,g4=5;S g5=2048,uj=5;Y w1=.35,q9=.28;Zx tl{ll zd;Y xr;S mc,j3,g6,q4;Hl hr{tl a[16]R n,cb;Zz cz(tl q J j=n++;X4 j&&a[j-1].xr<q.xr)a[j]=a[j-1],--j;a[j]=q;}Hl f8{Hj;S ht=0,q4=Wr zl=0,xr=0;};Xb cd(Y amp,C uh,S u,Kk amp*y7[((uh^C(u*509+v))*0x9e3779b9u)Wz];}Z5 ce(Yc,T qb&w,S h,Kl,Y xa,Y f9,C uh,f8&p3){hr x5[41],zt[41]R wk[2]={};X7 j4=We Jx dd=jt+s.G>=1.;Yq f=F[h-1],t=F[h];C z6=qd[f][t]P za=0;za<2;za Q5 n=za?N-h:h;W cg=za?zt:x5;Z vj=0;vj<=I n-1,n9);vj Q5 i=za?h+vj:h-vj;S u=za?Vb:Wa X V6(u,h-1+za)>8||(!vj&&yp==2))B W&q=cg[wk[za]];q.n=0;q.cb=u X!vj)q.cz({0,0,h,0,0,0});Yp Z jh=1;jh<=I n-vj,g4);jh Q5 c=za?i+jh:i-jh;Hj;Va=za?h:c;Vt=i;X2=(za?c:h)-1 X!ql(Xt)Yy S q4=Jl,m,Jz,[]Vi{O}Jt q4==w.qx Uu p=c?J9-Kg,d=c<N?J9]:N;C k8=qd[p][d]+qd[Wa][Vb];C x4=za?qd[p][t]+qd[Wa][d]:qd[p][Vb]+qd[f][d]R g=S(x4&Yv-S(k8&Yv,r=S(x4 Vm-S(k8 Vm;ll df=(Yi[Uf]Wy Qc*(Ym[i]W3[Va])-(Ym[Uf]W3 Qc*(Yi[i]Wy[Va]);q.cz({df,g*j4-r*.000002-df*Kc-q4*qa,c,g,r,q4})D q.n)++wk[za];}}Qg<wk[0];a++)Z b=0;b<wk[1];b++Ka&x=x5[a]J5&y=zt[b
]R u=x.cb,v=y.cb X(u==f&&v==t)||(yp==3&&u!=f&&v!=t))B C e=qd[Vn R g=S(e&Yv-S(z6&Yv,r=S(e Vm-S(z6 Vm H tn=g*j4-r*.000002+xa;Y tq=cd(f9,uh,Q7 H vk=Qr;Z7<x.n;Ut{W&l=x.a[i]X dd&&l.xr+y.a[0].xr<vk)Yy Qe<y.n;j++Ka&z=y.a[j]X dd&&l.xr+z.xr<vk)Yy Hj;Va=l.mc;X2=z.mc-1;Vt=U2+1;m.j=X3;m.pg=g+l.j3+z.j3;Qw=r+l.g6+z.g6;V4=l.zd+z.zd;S q4=l.q4+z.q4;Y d=U5,qf)-qa*q4;if(d+xa<=0 U7 qy=d+xa+tq;if(qy>p3.xr)p3={m,h,q4,d,qy},vk=Qr;}}}U p3.ht!=0;}Xh dh(Hu f8&p3 Ka&m=p3.m;S h=p3.ht;W b=F.Zy X Vt<h)rotate(b+Va,b+Vt,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uf);J0 Uq);w.jp(s,m,p3.q4);}Z5 g7(Uk J h=1+Xc(Uc)X xd&&Xc(8)<uj)h=I Uc,Yj[Qq]+1);f8 a;C uh=Kb X!ce(s,w,h,Uo,vc[uh&4095]/z4,w1/z4,uh,a))O dh(s,w,a)X!Hn)Uy Ye}};Xh jl(Yc){Qg<N;++a){y4[a]=-1e9;Z c:q8[a])y4[a]=V y4[a],sv(a,c)Vf(a,c)-k5*vt[c]);}}Xh ch(Z4,qb&w,C qe){xv=!xv;Ud(qR,x8);Ud(km,xq);Ud(kw,ko);reverse(ua.Zy,ua.W5);Y9 J l=lo[i];lo[i]=Uc-hi[i];hi[i]=Uc-l;yw[i]={S(qR Qc,Qo};Ud(pl[i],vt Qc;xc[i]Yu j=0;j<i;j++){Ud(SR[i*N+j],SR[j*N+i]);Ud(jk[Vo,jk[j]Qc;Ud(br[Vo,br[j]Qc;Ud(qo[Vo,qo[j]Qc;Ud(fz[Vo,fz[j]Qc;}}Qb;t<Xo;t Q5 a Q Y1(a,N,-1)P Z3{S v=X8[t]X v>=0)a[v]=u;}W2 X8[t]=a[u];}qg.vy()J5 g8=[&](qc&x){reverse(x.p.Zy,x.p.W5);x.U9;};Ud(zb,zg)X xm.w0){ta mf{};mf.w0=xm.w0 Y1(mf.zo,N,-1 Vr a Q5 b=xm.zo[a]X b>=0)mf.zo[b]=a,mf.n[b]=xm.n[a];}xm=mf D vv.wj J k8 Q Y1(k8,N,N Vr a++){k8[vv.kh[a]]=a;vv.k9[a]=Uc-vv.k9[a];}X1(k8,N,vv.kh Vr a++){vv.wi[a][N/64]&=~(Jb(N%64))P b=0;b<a;b++Ka&x=vv.wi[a][b/64]J5&y=vv.wi[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jb(b%64),y^=Jb(a%64);}}}g8(s);g8(je);w.xw(s)Xf)Jg[Vc=Jg[k]+w.qO[k];Z7<fm.n;Ut reverse(fm.p[i],fm.p[i]+N)R dj Q,dk Q;W2{S a=W9,b=Wd P v:km[u])a=V a,X3+1)P U3)b=I b,X3-1);dj[u]=a;dk[u]=b;}X7 wa=.47,dis=.65,zd=.72;W2 Z Vj v++)if(qo[Vn>-100. J i=U2,j=X3;W wl=Y7 a,Jc,S d J q3=k-(d<k)H u9=Y((Yi[k]Wy[d])*x8[a]-(Ym[k]W3[d])*qR[a])*qv;S kf=V 0,V dj[a]-q3,q3-dk[a]))Us zd*Xs u9,-.4*z5,2.*z5)+dis*z5*Je.24*kf);}H r6=I wl(u,j,i),wl(v,i+1,j));qo[Vn=sv(Q7*s.qn-Hh*rv(Q7-.075*br[Vn-wa*(r6+z5*.55*abs(i-j)/N);}jx(H4);s.U9;je.U9;jl(s);k7(s);}J7 v3=32,wm=5;Y8 Y w2=.29,ts=1.3;Wg hu(Uk Ue=Xc(N)X xd&&Xc(3)Ju)u=Qq R Hc(Xc(3)Ju&&nr[u]){v=u;u=U6,5))]Qp b=U2+1,c=X3 X b+2>c)Wh l=I b,1+Xc(wm)),q=I N-c,1+Xc(wm)Jt Xc(2))l=zg[u]X Xc(2))q=zb[v]R a=b-l,d=c+q;if(a<0||d>N)Wh fj=V{b+1,W9-4,U8-5}),fk=I{c-1,Wd+6,U1+5}Jt fk<fj)O ll qG=Wm,qB=Yi[d]Wy[c],qK=Wn,qJ=Ym[d]W3[c]R Vd[d-1],i=a?Hm-Kg,j=d==N?N:F[d],f=F[b],t=J9-1];C jf=qd[i][f]+qd[t][j]+qd[Vn;C sub=Vh[i]+Vh[u]+Vh[t]+Vh[y]H ul=ts/z4;Y qk=0;tk::f8 p3;Z h=fj;h<=fk;h Q5 k=F[h-1],z=F[h];C A=jf+qd[k][x]+qd[y][z],B0=sub+Vh[k];Hj;Jk=b;m.j=c;X2=d-1;m.pg=S(A&Yv-S(B0&Yv;Qw=S(A Vm-S(B0 Vm;V4=(Yi[h]Wy[b])*qK-(Ym[h]W3[b])*qG+(Ym[c]W3[h])*qB-(Yi[c]Wy[h])*qJ;Y kj=vc[Kb&4095]*ul;Y rd=m.pg*We-Qw*2.e-6-V4*Kc+kj;if(rd+qa*Jz<=qk)B qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;W no=[]Vi{O}R x5=Jl,p,w.zh(p),no)X x5==w.qx Uu zt=Jl,p2,w.zh(p2),no)X zt==w.qx U7 q4=U5,qf)+kj-qa*(x5+zt)X q4<=qk||!ql(s,p)||!ql(s,p2))B qk=q4;p3={m,h,x5+zt,q4,q4}D!p3.ht)O tk::dh(s,w,p3)X!Hn)Uy Ye}Zx Drift{X6 hv[32]Q;S at=Wr tt=-1;Y p4(Yc,S n,Y ba,S jv,Y vl,Y jj J v4=0,xo=at++%n;Y9 Ue=Vb,v=Xn(i+1);v4+=hv[xo][u]!=v;hv[xo][u]=v D at<=n)U 1.;Y v5=(v4+.05*N)/(jv+.05*N)H bw=(N*(1.-exp(-vl*8192*n*.46/N))+.05*N)/(ba+.05*N)H rel=Xs v5/bw,.35,2.5)X tt<0)tt=rel;tt+=.17*(rel-tt)Us pow(tt,jj);}}tu;Zx Purse{Y c Q,p Q,g9 Q,bb Q;Zz x4(){X1(pl,N,g9);X1
(vt,N,bb);X1(pl,N,c);X1(vt,N,p)Ws tv(){X1(g9,N,pl);X1(bb,N,vt)Ws cl(Yc Wq xs=.05;Y um=.92;Y kn=.1;Z i=1;i<N;i++Ue=Wa,v=Vb;C q=qd[Vn H cm=(q&Yv*Xp-(q Xy;Y c4=cm-c[u]-p[v]H d=xs*Xs c4,-z5,z5)H r=.5;c[u]+=r*d+kn*xs*(g9[u]-c[u]);p[v]+=(1.-r)*d+kn*xs*(bb[v]-p[v])Jw y=0;Y9){pl[i]=g9[i]+um*(c[i]-g9 Qc+y*.5;vt[i]=bb[i]+um*(p[i]-bb Qc+y*.5;}}}vm;Zx hx{Y vn=-0.9926;Z5 cn(Ya,Y rd,Y xa,Y q2,Xw yq,Z5 hy,T qb&w,Y qa E rd+xa<yq-1.78*z5)O W x7=Kt=qd[x][y]Ku)/z5;};Yf=Uf;Y d0=x7(a-1,b),d1=x7(b-1,c),d2=x7(c-1,a)H h=V{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})H q=(rd+xa)/z5;Y xr=(0.37025)*(1.)+(0.1487)*(q2)+(1.2146)*(1./(z4*z5))+(0.09235)*(Je xa/z5))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xs V4*Kc/z5,-1.,1.))+(-0.46725)*Q3(q2>=jq))J5 wx=Kt=Vh[x]Ku)/z5;}H p0=wx(a-1,a),p1=wx(b-1,b),p2=wx(c-1,c);xr+=(1.4348)*(V{p0,p1,p2}));xr-=(0.273175)+.9926;Z5 tw=xr>=vn;vn=Xs vn+.0022*(tw-(.72*(.45+q2))*hy),-6.,2.)Us tw;}}bc;Zx re{J7 jg=8;S at Q,yr=0,n=0,vh Q;qc ww;qb bd;Zz js(S u E u>=0&&at[u]!=yr)at[u]=yr,vh Kz=u Ws cp(V5&r){++yr;n=0;js(xd&&!(jg&Jv?Qq:Xc(N))R ut=I N,jg&1?8:jg&2?55:20)X jg&4 J l=Xs Yj[vh[0]]-Xc(ut),0,N-ut)P j=l;j<l+ut;j++)js(F[j])Us;}Qb;n<ut&&t<n;t++Ue=vh[t],a=U2,v=Xn(a+1)X jg&8){js(v);js(Xn(a-1));}Qe<3;j++E K0 J y=pk[24*u+Xc(I 6,K0))]Xx;js(Xn(Yj[y]-1))D v>=0&&nr[v])js(U6,6))])D Xo J y=X8[Xc(Xo)]X y>=0)js(Xn(Yj[y]-1));}}}Z5 kr(V5&r,Qu Ue=vh[Xc(n)],i=U2+1,j;if(i<N&&nr[Vb]&&Xc(2)J v=Vb;j=i;i=Yj[U6,7))]]+1 U0{S Hc(Xo&&Xc(6)Ju)v=X8[Xc(Xo)U4 j=X3 D i==j||i==j+1)O Z5 za=Xc(2)R jh=Xc(2)?1:Xc(2)?1+Xc(5):za?zb[F[j]]:zg[Wa]X i<j){Va=za?i:V 0,i-jh);Vt=za?j:i;X2=(za?I j+jh,N):j)-1 U0{Va=j;Vt=za?I i-1,j+jh):V j+1,i-jh);X2=i-1 D Vt==Va||Vt>X2)O zz(Xt;Ye}S fy(Uk,Y q5){cp(s,r)R tx=jg&16?256:jg&64?4096:1024;S wn=0,p5=0;ww=s;bd=w;W jk=[&](){U s.qD()-qa*Hn-(qf-1.)*Wc*qv;}H Q0=jk()H k8=zv;Z8<tx;++k E!(k&255)&&Yt>q5)Yy Y t=(jg&128?.95:jg&256?2.85:1.78)/z4;t*=V.12,1.-Y(k)/tx);Hj X!kr(s,r,m)Uu zh=Jz H xg=U5,qf)H j6=xg+vc[Kb&4095]*t X!(jg&512))j6+=zr.jf(Xt X j6+zh*qa<=-(jg&1024?.6:.28)*z5||!ql(Xt Uu d=Jl,m,zh,[]Vi{O}Jt d==w.qx)B if(j6>d*qa E vg.m4(s,m,j6-qa*d))B ur(s,w,m,d)U0{zv=t*ve;qz=vd X!zx(s,w,m,j6,Uo,qz))B}++wn;Ht X!Hn)qp(s)H q=jk(Jt q>Q0){ww=s;bd=w;p5=wn;Q0=q;Qa!(jg&2048)||!wn){s=ww;w=bd U0 p5=wn;zv=k8;if(p5){Ht;}U!!p5;}}j8;Xb ty=.5;Xh cq(Z4,RNG&zk,Y q5,Y w1=Um,Y mu0=Hf E w1>.5&&N>=50)jo(Um/V Um,jt+s.G));T0_=__builtin_ia32_rdtsc();vm.x4();zr.xw()H vo=.12;X7 ea=0.11,tz=1,t1=0.982,CH=0.059,hz=.058;Yq yp=1,kk=4,uj=6;X7 cr=1.82,w3=.35,h0=0.747;gl=2;gm=.6;Y qq=1./pe;ja=29000/(qq*100+Hh);V8){xc[i]Yu Z2++j)jk[Vo=S(ja*(qq*sv(K1-Hh*rv(K1));}ja*=qv;X7 eb=0.874,mv=1.4,rho=.27,ct=.05;Y tt=-1;S ux Q;Y9)ux[Vb]=Xn(i+1)R t2=8;Yq ec=256;bx=1.18;v0=1;gq=7;bz=5;if(N>=50)for(Y&d:y7 Wq u=(Vl(1048576)+.5)/1048576.;d=-log(-log(u));}y8=.82;m0=.34;m1=.7;z5=Up;vd=12;ve=1.63;b4=30;m3=5;jq=.039;X7 cu=0.76,ed=1,bg=1.5;Yq mg=8;y9=.30;vf=3;X7 ee=2.52;nn=m3;if(nn&&N>=50)zq()H qs=0;X7 h2=ee*1.875,dm=.018;Yq ef=7;uq=4;py=6;ms=4;mt=r7;Z7<4096;Ut vc[i]=-log((i+.5)/4096.);ga=13;pn=4;mp=2;r7=6;mr=6;gb=1.5;yz=.06;gf=.05 Jx t3=N>=20,q0=w1>0.5;if(q0){Xo=qg.qj=0 Y1(zb,N,1)Y1(zg,N,1)Jw z3=0.001+38.0*I 0.01,s.qn)H T0=t3?z3*(q0?0.38:0.135):w1*u8(s,zk,1)H h3=t3?z3*0.055:T0*1e-4;Y z4=Um/T0,h4=Hf;long zo=Wr q9=Yt X w1>.5)q9-=ty/(1-ty)*(q5-q9)H cv=Um/V 1e-9,q5-q9);Uy long zn=0,q7=0;qb xu;qc eg;Y t4=Yk;S eh=0
Zg T W&jd:xq)eh+=S(jd Y6);T C qe=N<50?0u:(4*eh<N?6:13);Yq fq=15-yp;if(qe)mo(qe),s.U9;F.reserve(N+16);Z5 j9=W6&&Wc<=qP;if(j9){fill_n(xu.zj,N,4);xu.xw(s);xu.z8=Hg;W2 if(W9||Wd!=Uc)xu.z8=Zo}Y p6=Um;S zs=0;X7 ei=(W6)?j2(s):Hf;Y qa=Hf,qf=Um;W ka=[&](){j9=Zo if(!Wl)U;W p=pd(F)X zy(p)&&ju(p)<=qP)s.xw(p);Yp s=je;Wl=0;Uy}R p7=0,h5=0,ej=Wr v6=.625;Y wo=.385;constexpr Y h6=.92,t5=1.1,t6=.28;constexpr S bh=15;RNG ys(zk.s^0xd6b88aa9476ULL);M tk bi;RNG t7(zk.s^0xabb195c18ULL)Zg;;q7++E(q7&255)Ju Wq t=Yt;np=1+vf+S(q7>>10)X t>q5)Yy Y q2=(t-q9)*cv;qs=q2;vd=q2<.44?12:12;t2=q2<.42?10:11;mp=3+(q2<.45?-1:1)*1;if(j9&&q2>=wo&&q2<.956&&!(q7&16383)){wo+=.25;vo=q2;vm.tv();ch(s,xu,qe);zw.xo();vm.x4();t4=-1e20;W t8=[](W jd J kh Q Y1(kh,N,-1);Y9)if(jd[i]>=0)kh[jd[i]]=i;X1(kh,N,jd);};t8(ux);Z8<I bh,tu.at)Vw t8(tu.hv[k])D j9&&q2>=vo){vo=q2+.052;if(q2>=.12&&q2<.959)zr.jp(s,q2);Yp zr.zi=0. D j9&&j8.jg&&q2>(j8.jg&4096?.58:.12)&&q2<.958&&!(q7&(j8.jg&8192?4095:j8.jg&16384?32767:16383))){zn+=j8.fy(s,xu,ys,z4,Uo,q5)D j9&&q2>=w2&&!(q7&(v3-1)))Qe<V 1,256/v3);j++)zn+=hu(s,xu,zk,z4,Uo)X j9&&bi.yp&&q2>=bi.q9&&q2<.982&&!(q7&(bi.g5-1))&&bi.g7(s,xu,t7,z4,Uo))++zn;if(W6&&q2>=.08+xm.w0*.15)xm.jp(s)X W6&&!(q7&16383))vv.p4(s,q2)X W6 E!fm.n&&q2>=fm.qr){vm.tv();jo(s.qn);jx(H4);vm.x4();}fm.ng(s,q2)D W6&&q2>=v6&&q2<.975&&!Jm){v6+=.085;qc b=je;Y f=kg;fm.uu(b,q5,V 0,fm.n-960)Jt kg>f+Qz&&kg-s.qD()+qa*Wl>(qf-1)*(je.zd-Wc)*qv){s=je;s.U9 X j9){Wl=0;xu.xw(s);}Qa N>=20&&(q7&16383)Ju E!q7||(q7&Xk==0)jl(s);k7(s)D qe E q2>=.03 E!(q7&4095))vm.cl(s)D K2)ke(s,zk)X q0&&(q7&4095)Ju Wq f=s.qD()-qa*Wl;if(f>t4){eg=s;t4=f D(q7&(zw.xy?32767:Xk)Ju E zw.xy&&Xo==16 E!(p7%8))qg.qj=12+ej++%4;Xz!(p7%2))qg.qj=6+h5++%6;Yp qg.qj=p7/2%6;}p7++;qg.ng(eg,t4);zw.xo();t4=Yk;Qa(q7&511)Ju Ue=Uz q7>>8)%N);mj(s,u);mj(s,(u+1)%N);un(s,u);un(s,(u+1)%N);mm(u,qe);mm((u+1)%N,qe)D q0)qf=Um+w3*ei*V Hf,Um-q2/h0);Xz mu0>Hf)qf=Um+mu0*V Hf,Um-1.2*q2)D j9 Wq u=q2/t1;if(u>=Um)ka();Yp{if(q7&&!Wl)++zs;if(q7&&K2){p6=Xs p6*exp(.10*(CH*.18-zs/32.0)),.04,4.0);zs=0 X!xu.z8&&(q7 Xx)Ju)xu.nk(s);}qa=z3*.075*.25*p6*pow(2.0/.075,u*u);Qa t3&&q7&&K2 Wq h7=(zn-zo)/8192.0;Y ek=qe&&q0?hz:0.01;Y vl=cr*(qe?1.2:Um)*(q0?0.019:0.003)*pow(ek,q2*(1+ea*(1-q2))*tz)R p8=0;Y9 J&h=ux[Vb],v=Xn(i+1);p8+=h!=v;h=v Jw ba=N*(1-exp(-mv*vl*8192/N))H v5=p8/(ba+.02)X W6){v5*=vv.uv;if(q2>=t6)v5*=t5*tu.p4(s,bh,ba,p8,vl,h6)D tt<0)tt=v5;tt+=(v5-tt)*rho;Y xs=Xs-ct*log(.025+eb*tt+(1-eb)*h7/(vl+1e-6)),-.06,.06);h4=Xs h4+xs,-1.8,Um);zo=zn;}z4=Um/(T0*pow(h3/T0,q2)*exp(h4));}zv=ve/z4;Hj;Y zm=-1;if(qe&&q7%ec==0 E!mz(Qf,z4,qf,j9?qa:0,zm))B}Xz qe&&(zk.s>>60)<(C)yp E!((zk.s&7)?gn(Qf,kk,uj):r3(Qf,kk,uj)))B}Xz qe&&Uz zk.s>>60))<yp+fq E Vi(zk.s>>48&15)<t2 E!fan(Qf,z4,Uo*I 10,Wl),zm))B}Xz!gk(Qf))B}Xz!kr(Qf,qe)U7 d=U5,qf)X j9){d+=zr.jf(Xt R k8=xu.zh(m)H xa=Ja;W t9=[&]Q3 yq E Vv||qs<dm)U;Y uy=xa*(ee+qs*qs*h2)X qs>=jq+.01&&d+uy<=yq&&Uz zk.s>>34)&15)<mg E d+uy+bg*z5<=yq&&d+xa+1.78*z5<=yq)U;W x7=Y7 a,S b E a<0||b>=N)U 0.;S Vd[b];Zj e=qd[x][y]Us Wu-(e&Yv*Xp+(e Xy;}H c2=V{x7(Va-1,Vt),x7(X2,Va),x7(Vt-1,Uf)});uy=ed*uy+cu*c2 D bc.cn(s,m,d,xa,qs,z4,qf,yq,d+uy>yq,xu,qa)&&ql(Xt){qz=qs>=jq?vd:0;Z5 ok_=zx(s,xu,m,d+xa,Uo,qz);TK(4)if(ok_){Ht;++zn X!Wl)Uy}}}X d+xa+qa*k8<=0){t9(0);B}W x0=Y7 x){U d+xa<=qa*x;}R q4=xu.xg(s,m,k8,x0)X q4==qb::qx||x0(q4)E!Vv&&qs>=dm J z0=F[Va],z1=F[Vt]R pay=xu.z8?0:xu.qo[Va]*xu.qt(z0,Va+Uf-Vt)+xu.qo
[Vt]*xu.qt(z1,Va);t9(qa*(pay-k8));}B}if(vg.m4(s,m,d+xa-qa*q4))B if(!(Vv==2?uk(Xt:Vv?xx(Xt:ql(Xt)E!Vv&&S(zk.s>>50&15)<ef&&r8(s,m,xu,xa,Uo,zk)){zn++X!Wl)Uy}B}if(!Vv){Z5 em=Zo if(qs>=jq&&qs<=.953&&d<qa*q4){qz=vd;em=zx(s,xu,m,qa*q4,Uo,qz)D!em)ur(s,xu,m,q4)U0{xe(Xt;xu.jp(s,m,q4);}Ht U0{if(d<0&&d+(Ja)<=0)B if(!jy(Xt)B xe(Xt;}zn++X!Wl&&(d>0||j9||qf!=Um)&&Wc<=qP)Uy}vm.tv();ka();Uy xd=0;}M uint16_t uz Q4;Xd kb=0;Q2 dn(Jh b E a<0||b<0||a>=N||b>=N||!kb)U Hf;U I Um,Y(uz[a][b])/kb);}LX Xh fa(Z4,Y q5){Yn>v7(N),u0(N);Z5 kc=Hg;X4 kc&&Yt<q5){kc=Zo Qg<N&&Yt<q5;a++)Z jh=1;jh<=4;jh++)Z h8=0;h8<2;h8++)Z d=1;d<N;d++){Hj;Vv=0;if(h8==0){Jk=a+jh;X2=Vt+d-1 U0{Vt=a;X2=a+jh-1;Va=a-d D Va<0||X2>=N||Vt>X2)Yy zz(Xt X U5)>Qz&&jy(Xt){xe(Xt;kc=Hg;Qa Yt>=q5)Yy V8 J fs=N,lp=-1;Z v:xq[Vb])fs=I fs,X3)P u:km[Vb])lp=V lp,U2);v7[i]=fs;u0[i]=lp;}Qg+2<N&&Yt<q5;++a J x=Hm],h9=I{Uc,hi[x],v7[a]-1})P c=a+2;c<=h9;++c J y=J9]X lo[y]>a||u0[c]>=a)B Hj{};Vv=1;Jk=-1;X2=c;vx(Xt X U5)>Qz&&jw(Xt){xe(Xt;kc=Hg;Yy}}}}Uy}Xh fn(qc&xh,Wb&vw){qc xl;xl.xw(vw);Z5 fb=xh.zd>qP?xl.zd<xh.zd:xl.zd<=qP&&xl.qD()>xh.qD()+Qz;if(fb&&zy(vw)){xh=std::move(xl);qp(xh);}}HX AI VF sa(Uv s){VF a[4];Z7<4;Ut a[i]=Yg(s[2*i],s[Q9{0,8,1,9,4,12,5,13})+Yg(s[2*i],s[Q9{2,10,3,11,6,14,7,15});Z7<2;Ut a[i]=Yg(a[2*i],a[Q9{0,1,8,9,4,5,12,13})+Yg(a[2*i],a[Q9{2,3,10,11,6,7,14,15})Us Yg(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yg(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zz bj(L*o,Xe*t,Yq*ix,S n){Z7<n;i+=8)*Yl(o+i)=(VF)qu(t,*(Wi*)(ix+i));}AI VF sb(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yr(t+200.5f,VI)-200;VF r=(t-Yr(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF se(VF x){VI i=W0 x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Yr((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI L hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI L hm(VF s){L x=s[0]P i=1;i<8;Ut x=V x,s[i])Us x;}Zx xp{L en=50;J7 qH=511;W7 qS Xm Xm,qF Xm Xm,vp Xm,es Xm,el Xm,fo Xm,qQ[512*Kx;L*al,*be,*g,*z6,*tm;Uw dq;S KS=0,K=0;Ys)S ra Xm,ca Xm H fc Q,eo Q,xt=10,ki=1,zu Q,rg Q,qM[Hk,qJ[Hk,mu=1,cw=0,t0=Jd ep=0,qj Q,k0=-1;Yn>in[Hk,vs[Hk;Zx sg{S a,b;Uw f,h;};Zl<sg>pr;Uw er,et;S fd[Hk;Zz fe(Yq*p){qM[0]=0 Xf)qM[Vc=qM[k]+qR[Ug];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Vc+x8[Ug]Ws bk(Y b){xt=b;Ur(qS,0,Y0 qS);Xe c=xt*.01,d=-Hh*xt/ki;Y9){W7 x Xm P j=0;j<512;j++)x[j]=-80;Z Zr x[j]=c*K7)-b;Z Z2 j+=8)*Yl(qS[i]+j)=sb(*Yl(x+j))P j=N;j<512;j++)qS[Vo=0;qS[i][i]=0;}Z7<512;Ut Qe<512;j++)qF[j][i]=qS[Vo;nh=0 Ws bl(Y qn Wq u=100*qn;Z Zr fc[j]*=ki/u;ki=u Ws q9(Y qn){ki=100*qn;Z8<=N Vw in[k]Uh,vs[k]Uh Wj in[Qd].Z1 j),vs[Jj+1].Z1 j);Yn>fr;K=0 Xf){Vx)fr.Z1 Zt)P Ui E fr.Xl)Zt=K++;Yp Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(Wk*(N+1);dq.Xr 5*z+16,0);L*p=dq.Vg;p+=(-Qs)p/4)&7;al=p;be=al+z;g=be+z;z6=g+z;tm=z6+z;fd[0]Yu Zr fd[j+1]=fd[j]+(Jj-Qd+8)/8*8;er.Xr fd[N]+8,0);et=er;pr.clear(Vr a++)Z b:xq[a])if(hi[a]>=lo[b])pr.Z1{a,b,Uw((hi[a]-lo[a]+8)/8*8,1),Uw((hi[b]-lo[b]+8)/8*8,1)})Y1(fc,N,0.)Y1(zu,N,1.);k0=-1;}L at(Jc,S j)Q6 al[k*KS+Ua*be[k*KS+Ua Ws eu(){X7 u=mu*qv/ki;Xb pt[508],pq[508];pt[0]=pq[0]=0 Xf)pt[Vc=pt[k]+qM[k],pq[Vc=pq[k]+qJ[Vc;fill(et.Zy,et.W5,0.f)J5 jf=Y7 j,T Uw&v){L*x=&et[fd[j]]V2 Zq<v Y6;i Jy a;Zw&a,&v[i],Jv;a=se(a);VF b;Zw&b,x+i,Jv;b+=a;Zw x+i,&b,Jv;}}Zg W&e:pr)jf(e.a,e.f),jf(e.b,e.h)Wj{S l=Qd,h=Jj+1;rg[j]=u*(Q8*(pt[h]-pt[
l])+qR[j]*(pq[h]-pq[l]))/(h-l);eo[j]=fc[j];Xe*x=&et[fd[j]];L*y=tm+Zt;Yd=l;k<h Vw y[k*KS]=x[k-l];}W7 a0 Xm,a1 Xm,a2 Xm Y1(a0,512,-1e30f)Y1(a1,512,0.f)Y1(a2,512,0.f);cw=0 Xf){Vx)a0[Ua=-1e30f,a1[Ua=a2[Zt]Yu Ui)if(Kh>1e-3)a0[Ua=xt*(rg[j]+fc[j]),a1[Ua=xt*u*Q8,a2[Ua=xt*u*qR[j]X k<=k0)B Xe t=qM[k],q=qJ[Vc;VF x=VF{}-1e30f,*b=Yl(z6+Ux*m=Yl(tm+k*Wk;Jq w=(Yl a0)[i]-(Yl a1)[i]*t-(Yl a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}L c=hm(x);cw+=c;Jq y=b[i]-c;b[i]=sb(y<-en?VF{}-en:y);}}}Zz jd(S r){bj(qQ+r*KS,qF[ra[r]],ca,K)Ws rh(S c){W7 t Xm;bj(t,qS[ca[c]],ra,K)P Vq++)qQ[r*KS+c]=t[r]Jw cx(X7*l,Y*gr){++ep;Y z=cw;Yq n=K/8,s0=V k0,0)P Z2 j Jy x;Jn x[i]=j+i<N?L(xt*(l[j+i]-eo[j+i])):0.f;*Yl(el+j)=sb(x);}Ur(es,0,Y0 es)Y1(ra,512,qH)Y1(ca,512,qH)Wj if(Qd<=s0&&Jj>=s0)es[Ua=el[j],Kd=Ke=j;Z Vq++)jd(r);Yd=s0;k<N Vw{VF*Hv*G=Yl(g+Ux*b=Yl(z6+Ux*e=Yl es,s{}X k>s0||k0<0 E k>s0)V3:in[k])es[Ua=el[j];Xj)G[i]=b[i]*e[i]D k==s0){Xj)s+=Hq=k0<0?G[i]:(Yl vp)[i]U0{Vx)Hy+Zt*KS,0,K*4)P Ui)Kd=j,jd(Zt);Uv qK=Yl(al+(k-1)*KS)P Vq Jy v[8]={};Xe*m=qQ+r*KS;Xj,m Jy p=qK[i];v[0]+=*Yl m*p;v[1]+=V0+Jo[2]+=V0+2*Jo[3]+=V0+3*Jo[4]+=V0+4*Jo[5]+=V0+5*Jo[6]+=V0+6*Jo[7]+=V0+7*Wk*p;}s+=A[r/8]=sa(v)*G[r/8];}Vx)K8)P Ui)Ke=j,rh(Zt);}L t=hs(s);z+=log(t);t=1/t;Xj)Hq*=t;}Z c=0;c<K;c++)be[(Uc)*KS+c]=ra[c]!=qH;Yd=Uc;k>s0;k--){V3:in[k])K8)P j:vs[k])Ke=j,rh(Zt);W7 buf Xm;VF*A=Yl(be+(k-1)*Wk,*x=Yl(be+Ux*G=Yl(g+Ux*y=Yl buf,s{};Xj)y[i]=x[i]*G[i],Hq=VF{}P Vq Jy b=y[r/8]X hs(b)Ju)B VF c[8]P q=0;q<8;q++)c[q]=VF{}+b[q];Xe*m=qQ+r*KS;Xj,m+=8)Hq+=*Yl m*c[0]+V0+Wk*c[1]+V0+2*Wk*c[2]+V0+3*Wk*c[3]+V0+4*Wk*c[4]+V0+5*Wk*c[5]+V0+6*Wk*c[6]+V0+7*Wk*c[7];}Xj)s+=Hq;L t=1/hs(s);Xj)Hq*=t;V3:in[k])Hy+Zt*KS,0,K*4)P j:vs[k])Kd=j,jd(Zt);}Ur(fo,0,Y0 fo)Wj gr[j]=Kh>1e-3?-Kh:0,z-=xt*(Kh>1e-3?Kh*l[j]:0);Yd=s0;k<=N;k++E k>s0)Vx)gr[j]+=fo[Ua,fo[Ua=0;if(k==N)Yy VF*Hv*b=Yl(be+Ux*v=Yl fo,s{};Xj)s+=Hq*b[i];L t=1/hs(s);Xj)b[i]*=t;if(k>k0)Xj)v[i]+=Hq*b[i];}U z/xt;}J7 qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]R nh=Wr uu(S ff,Y si Wq gr Q,d Q,l2 Q,g2 Q,f=cx(fc,gr),c4=0;W ew=[&](X7*a,X7*b Wq s Yu Zr s+=a[j]*b[j]Us s;}P it=0;;it++){c4 Yu Zr c4+=fabs(gr[j]Jt c4<si||it>=ff)Yy Y aa[qL]R m=I nh,qL);X1(gr,N,d)P t=1;t<=m;t Q5 h=(nh-t)%qL;aa[h]=ew(sH[h],d)*rH[h]Wj d[j]-=aa[h]*yH[h][j]Jw c=.5/xt;if(m J h=(nh-1)%qL;c=1/(rH[h]*ew(yH[h],yH[h]));}Z Zr d[j]*=c;Z t=m;t;t--J h=(nh-t)%qL;Y b=ew(yH[h],d)*rH[h]Wj d[j]+=(aa[h]-b)*sH[h][j]Jw gd=ew(gr,d),mx Yu Zr mx=V mx,fabs(d[j])Jt gd<=0 E!nh)Yy nh=0;B}Y st=Je 10/xt/mx),f2=Jd tr=0 Zg;tr<8;tr++,st*=.35){Z Zr l2[j]=fc[j]-st*d[j];f2=cx(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yy}if(tr==8 E!nh)Yy nh=0;B}S h=nh%qL;Z Zr sH[h][j]=l2[j]-fc[j],yH[h][j]=g2[j]-gr[j]H sy=ew(sH[h],yH[h]Jt sy>Qz)rH[h]=1/sy,nh++;X1(l2,N,fc);X1(g2,N,gr);f=f2;}cx(fc,gr)Us c4 Ws fg(L kn){M L c[Kx,d[Kx Wj{L*x=&er[fd[j]];Xe*a=al+Zt,*b=be+Zt;Yd=Qd;k<=Jj Vw x[k-Qd]=k>k0?a[k*KS]*b[k*KS]:0;}Ho&e:pr){Yq a=e.a,b=e.b;if(zu[b]<=1e-3)B Yq la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xe da=1-zu[a]X zu[a]<=1e-3){fill(e.h.Zy,e.h.W5,1.f);B}L t=0,u=0,q=da,v=da;Xe*ma=&er[fd[a]],*mb=&er[fd[b]];Z8<=hb-lb Vw t+=c[k]=mb[k]/e.h[k];Z8<=ha-la Vw q+=d[k]=ma[k]/e.f[k];Xe ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--E k<=ha){L&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kn D k>=lb&&k<=hb)u+=c[k-lb];}Yd=I la,lb);k<=hb;k++E k>=lb){L&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kn D k>=la&&k<=ha)v+=d[k-la];}}}Zz yt(Y kn){Xb o Q,p Q;W7 a1 Xm={},a2 Xm={}Xf){Vx
)a1[Ua=a2[Zt]Yu Ui)a1[Ua=Q8,a2[Ua=qR[j];o[k]=Ug=0;if(k<=k0)B VF x{},y{},*Hv*qP=Yl(be+k*Wk;Jq w=Hq*qP[i];x+=w*(Yl a1)[i];y+=w*(Yl a2)[i];}Ug=hs(x);o[k]=hs(y)Jw t=k0<0?0:t0;Yd=k0+1;k<=N Vw{qM[k]+=(t-qM[k])*kn;if(k<N)t+=o[k];}t=0;Yd=Uc;k>k0;k--){t+=Ug;qJ[k]+=(t-qJ[k])*kn;}}Y ds(S qB,S ff,Y si,L kn Wq e Yu r=0;r<=qB;r++){eu();e=uu(ff,si)X r<qB)fg(kn),yt(.8);}U e;}Hl sj{Ki>Zx St{Zm b[WN];L v,c5,qf;S zo;};Y8 L NO=-1e30f;W7 nt Xm,Oc Xm,BT[64][256],LS[513*Kx R LK=0;C Wp P8[256][8];Xe*LP[513];Uw dw;L mb[513];Zl<Zl<C>>ux;Uw cs,z6;Zl<C>ci,bd,hk;Uw sk,p9;Zl<array<L,1>>dum;Y occ=.8;L eps=1e-4,wbe=1,ex=1;ll bn=0,ey=0,sm=0,ez=0,ri=Wr qk=-1,dx=0;Yn>dy,jb;Y vq=-1;Y jz=0,rs=0,rw=1e-9;S xn=80,RR=1,RS=5;Y RQ=0;Zl<Wp>bq;Y RT=3,j9=.3,kn=.6;Uw e0,rj;W7 L1 Xm Xm,L2 Xm Xm;Zz xw(){ftz()P m=0;m<256;m Q5 n=0;Jn if(m>>i&1)P8[m]Kz=i Zg;n<8;)P8[m]Kz=0;}}Zz v8(T xp&G,S xf){Yq KS=G.KS;e0.Xa(Zn(Wk*(N+2)+8);rj.Xa(e0 Y6);M L y[Kx,z[Kx Wj{S l=V Qd,xf-1),h=Jj+1;if(l>=h)B L s=Jd n=0;Yd=h;k>l;k--E k<h)s+=G.at(k,j);L q=I 1.f,V 0.f,s));y[n]=V q,eps);z Kz=V 1-q,eps);}Z7<n;i Jy a;Zw&a,y+Hd);Zw y+i,&a,Jv;Zw&a,z+Hd);Zw z+i,&a,Jv;}Xj)e0[(h-i)*KS+G.Ua=y[i],rj[(h-i)*KS+G.Ua=z[i];}}Ki>OX Zz fy(xp&G,S qS){Yq K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Kv.mu;ux.Xr N,{}Jt qS>9999){Ho*v:{&cs,&sk,&p9}Kj(10*qS)Zg W*v:{&ci,&hk}Kj(10*qS);}v8(G,0);{Xe c=G.xt*.01,d=-Hh*G.xt/G.ki;Y9)Z Zr L2[j][i]=L1[Vo=c*K7)-L(G.xt);}Q1<W8>>jc,nx;if(qS>9999)Ho*v:{&jc,&nx}Kj(5*qS);jc.Xr 1,W8>{});L qf Yu Zr qf+=Q8;jc[0].qf=qf;jc[0].zo=K;Ys)S ag[Kx,ca[Kx Y1(ag,520,Kf)Y1(ca,520,Kf)H x7=.2,q6=30;L e4=0;Z7<512;Ut L1[Kf][i]=L2[Kf][i]=0 Y1(LS+K*LK,K,0.f)H t0=jz>0?Yt:0,dz=0;ll d3=bn;bq.Xr N+1,0)X xn)Yd=0,l=N;k+2<N Vw if(RQ>0?(Uc-k<=RQ*l&&l-(Uc-k)>=5)||l-(Uc-k)>=xn:(k+1)%xn==0)bq[k]=1,l=Uc-k;M Zm pm Xm[WN];Zm qL[WN];Z5 pc Xm;Zx MQ{L sc;C id;};Zl<MQ>mq Xf){V3:G.vs[k])if(ag[G.Ua==j)ag[G.Hz r=G.Zt;ag[r]=j;W7 t Xm;bj(t,L2[j],ca,K)P c=0;c<K;c++)LS[c*LK+r]=t[c];}Z Xg)qL[w]Yu j:G.vs[Vc)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xe Ts=G.qM[Vc;T Zn n=jc Y6;L fh=0;{S c=0 Qh<n;q+=1+n/64)fh+=jc[q].qf,c++;fh/=c D jz>0&&k>40&&!(k&7)&&bn>d3 Wq now=Yt,wy=(now-t0-dz)/(bn-d3),x5=jz-now;Z i=k;i<N;Ut if(bq[i])x5-=rs/rw*(N-i-1);qS=I 45000.,V 3000.,x5/(N-k)/V wy,1e-9)));}L e5=0,bo=0,dl Xm;Xe*be=G.be+k*G.KS,*Kw P Vq Q5 j=ag[r];pc[r]=Zo if(j==Kf){nt[r]=NO;Oc[r]=dl[r]=0;B}L w=ly[r]-ex*L(G.xt*(G.fc[j]+G.rg[j]));dl[r]=ln[r]-w;e5+=w;Oc[r]=cc*qR[j];bo=V bo,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Q8*Ts-L(qR[j])*Q8+qR[j]*fh)P Xg)pm[r][w]Yu p:km[j])if(hi[p]>=k E lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Hg;Yp nt[r]=NO;}}Z g=0;g<n32;g++){L*t=BT[g];t[0]Yu m=1;m<256;m Q5 l=Un(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z6.Xa(n)Y1(mb,K+1,NO);mq Uh;ey+=n Qh<n;q++){Ko[q];T C Wp*y=(T C Wp*)s.b;L Kq,d Yu g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];L x=s.v+e5+((a+b)+(c+d))-cc*(s.c5-Ts)*s.qf,dp=fh-s.qf;Zm m Yu Xg)m|=qL[Jr __builtin_expect(m!=0,0)J nj=0,r Yu Xg){Zm z=qL[Jr z)nj+=__builtin_popcountll(z),r=w*64+Vy(z);}z6[q]=NO;if(nj==1)mq.Z1{x+nt[r]+LS[s.zo*LK+r]+dp*Oc[r],C(q<<9|r)});B}z6[q]=x;x+=V 0.f,dp*bo)X x>mb[s.zo])mb[s.zo]=x;}L Q0=NO,mk[513]P c=0;c<=K;c++E mb[c]<=NO)B VF x=VF{}+NO;He*nz=(Uv)nt;H0+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q0=V Q0,mb[c]+mk[c]);}Ho&x:mq)Q0=V Q0,x.sc);X7 zu=qS/(1-x7);Zn xs=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,qS/16)));L bh=-1e20f;if(Q0
<=-1e25f){qk=-1;U;}W fi=[&]Qs q,L th,L*os,C*oi)AL{Ko[q];Xe bs=z6[q],dp=fh-s.qf,tp=bs+V 0.f,dp*bo);Xe*p=LP[s.zo]R o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uv)p+dp*((Uv)p)[1];VI sl=((Wi*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(T VX*)s.b;wd=Yg(bb,ix)U0 Jn wd[i]=((Yq*)s.b)[ix[i]]R m=m9(W0(sc>th))&~m9(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Yr(pb,VI);VF a=Yg(sc,pv);VI b=Yg(sl|S(q<<9),pv);Zw os+o,&a,Jv;Zw oi+o,&b,Jv;o+=__builtin_popcount(m);}U o;}P att=0;;att++,q6*=2){Xe wp=n*20<zu||att>4?-1e20f:Q0-q6;dw.Xa(Zn(K+1)*(K+16)*3+64);L*lp=dw.Vg;lp+=(-Qs)lp/4)&7;Z c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xe mc=wp-mb[c];Zx E2{L k;S r;}e[Kx R m=0;He*nz=(Uv)nt;if(mk[c]>mc)H0+nz[i]P z=m9(W0(y>V mc,-1e25f)));z;z&=z-1 J r=Un(z);e[m++]={y[r],i*8+r};Qa m>24)sort(e,e+m,[](T E2&a,T E2&b){U a.k>b.k;});Yp Z a=1;a<m;a++){E2 x=e[a]R b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Qg<m;a+=8,lp+=24)Jn{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jn lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 D n*20<zu){q6=60;Yy}p9 Uh;M L os[1024];M C oi[1024]V2 q=xs/2;q<n;q+=xs E z6[q]<=NO Uu m=fi(q,wp,os,oi);Z7<m;Ut p9.Z1 os Qc;}for(Zn q=xs/2;q<mq Y6;q+=xs)if(mq[q].sc>wp)p9.Z1 mq[q].sc);Zn rk=zu/xs;if(p9 Y6>rk+1){Qj+rk,Vs;bh=p9[rk];q6=V 4.,1.3*(Q0-bh)+1);Yy}if(wp<=-1e19f){q6=60;Yy}}T Zn sn=2*Zn(zu)+64*(K+16)+1024;if(cs Y6<sn)cs.Xa(sn),ci.Xa(sn);Zn nc=0;W yu=[&]Qs to){p9.Xr cs.Zy,cs.Zy+nc);Qj+to,Vs;bh=p9[to];Zn m=0 V2 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bh;}nc=m;}Qh<n;q++E z6[q]>NO)nc+=fi(q,bh,&cs[nc],&ci[nc]Jt J4);}Ho&x:mq)if(x.sc>bh){cs[nc]=x.sc;ci[nc++]=x.id;if(J4)D nc>1.25*zu+64)yu(zu);ez+=nc X!nc){qk=-1;U Qp lg=8;X4(1u<<lg)<nc*2)lg++;bd.Xr 1u<<lg,0);nx.Xa(nc);hk.Xa(nc);sk.Xa(nc);C m=0;Xe fd=e4;L mx=NO V2 c=0;c<nc;c++){T C id=ci[c],r=id&511;Ko[id>>9];Yq j=ag[r]X pc[r]){Zm z Yu Xg)z|=pm[r][Jr z)B}W8>&t=nx[m]P Xg)t.b[w]=(s.b[w]|(r>>6==C(w)?1ull<<(r&63):0))&~qL[w];M T Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Js,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;Z Xg)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Js;C x=h>>(64-lg),tg=h&255;Xe v=s.v+LS[s.zo*LK+r]-cc*Q8*s.c5-fd;S at=-1 Zg;bd[x];x=(x+1)&((1u<<lg)-1)E(bd[x]&255)!=tg)B C i=(bd[x]>>8)-1;T W8>&o=nx[i];Z5 e=o.zo==S(r)P Xg)e&=o.b[w]==t.b[w]X e){at=i;Yy Qa at>=0){sm++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);B}t.v=v;t.c5=s.c5+qR[j];t.qf=s.qf-Q8;t.zo=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);bd[x]=++m<<8|tg D!m){qk=-1;U;}x7=.7*x7+.3*I.75,1-Y(m)/nc)X m>1.1*qS+64){p9.Xr sk.Zy,sk.Zy+m);Qj+qS,Vs;L c=p9[qS];C o=0 Zg C Zq<m;Ut if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bn+=m;nx.Xa(m);ux[k].Xr hk.Zy,hk.Zy+m);e4=mx;jc.Ud(nx)P j:G.vs[k])if(ca[G.Ua==j)ca[G.Hz c=G.Zt;ca[c]=j;bj(LS+c*LK,L1[j],ag,K)D bq[k]Wq a=Yt;bp<WN>(G,k,jc);a=Yt-a;dz+=a;rs+=a;rw+=N-k-1;}}cy<WN>(jc);}Ki>Zz bp(xp&G,Jc,Zl<W8>>&jc){Yq K=G.K;Kv.mu,Ts=G.qM[Vc;Xe*Kw,*be=G.be+k*G.KS;M L dl Xm R e6 Xm Y1(e6,512,-1)Wj if(Qd<=k&&Jj>k)e6[G.Ua=j;Z Vq++)dl[r]=e6[r]<0?0:ln[r]-ly[r]+ex*L(G.xt*(G.fc[e6[r]]+G.rg[e6[r]]));Uw sc(jc Y6);L Q0=NO Qh<jc Y6;q++Ka&s=jc[q];L x=s.v-cc*(s.c5-Ts)*s.qf+wbe*log(be[s.zo]+1e-30f)P e=K4=s.b[e];b;b&=b-1)x+=dl[e*64+Vy(b)];sc[q]=x;Q0=V Q0,x)Jw rn=0;M L fo Xm;Ur(fo,0,Y0 fo);Ur(G.vp,0,Y0 G.vp);G.t0=0 Qh<jc Y6;q++Wq w=j9*(sc[q]
-Q0)X w<-12)B w=exp(w)J5&s=jc[q];rn+=w;G.vp[s.zo]+=w;G.t0+=w*s.c5;Z e=K4=s.b[e];b;b&=b-1)fo[e*64+Vy(b)]+=w;}Z Vq++)G.vp[r]/=rn;G.t0/=rn Y1(G.zu,N,1.)Wj if(Jj<=k)G.Kh=0;Xz Qd<=k)G.Kh=V 0.,1-fo[G.Ua/rn);G.k0=k;G.nh=Wr dt=G.t0-G.qM[Vc P m=k+1;m<=N;m++)G.qM[m]+=dt*Y(N-m)/(N-k-1.);G.ds(RR,RS,RT,kn);v8(G,k+1);}Ki>Zz cy(Zl<W8>>&jc){Yn>id(jc Y6)V2 Zq<id Y6;Ut id[i]=i;S kp=min<S>(id Y6,60);X5(id.Zy,id.Zy+kp-1,id.W5,[&]Yx{U jc[a].v>jc[b].v;});qk=vq=-1;Z q=0;q<kp;q++){Yn>r(N);C c=id[q];Yd=N;k--;){C x=ux[k][c];r[k]=x&511;c=x>>9 Jw g=0,e=0,t=0,co=jm Xf E k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x8[r[k]];t+=qR[r[k]]Jw f=(jt+g)/(jt+100.*(Uc))*100*exp(-co*qv-Hh*e)X f>vq)vq=f,jb=r,dx=g;if(co<=qP&&f>qk)qk=f,dy=r;}}Zz go(xp&G,S qS){G.K<=128?fy<2>(G,qS):G.K<=256?fy<4>(G,qS):fy<8>(G,qS);}};Xb KMX=.3;M xp gd;M sj bm;Wg e7(qc&jc,Y jz Wq so=ty;ty=0;Yn>p(N);Y9)p[i]=i;sort(p.Zy,p.W5,[](Jh b J x=lo[a]+hi[a],y=lo[b]+hi[b]Us x<y||(x==y&&a<b);});gd.q9(1/(jt+88.*(Uc))Jt gd.K>(gd.pr.Xl?KMX+.2:KMX)*N)O bm.xw();gd.fe(p.Vg)H Q0=-1;Hs<6;z7++E z7){gd.fe(bm.jb.Vg);gd.k0=-1 Y1(gd.zu,N,1.);gd.bl(1/(jt+bm.dx));}gd.bk(20);gd.ds(z7?3:6,12,8,.6);bm.jz=z7?jz:0;Z w=z7?30000:100;;w*=10){bm.go(gd,w)X!bm.jb.Xl||w>3000)Yy}if(bm.jb.Xl)Yy if(bm.qk>Q0){Q0=bm.qk;jc.xw(bm.dy);qp(jc)D(z7&&Q0>0)||Yt>jz)Yy if(bm.qk<0)gd.mu*=1.5;}bm.ux Uh X Q0>0)ty=so;U Q0>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X7 TL=atof(envs("ROUTE_TL","4.75"));RNG zk(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fp();N Wt;L0=ze();qP=ze();Qv.Xa(N);qR.Xa(N);x8.Xa(N);d4.Xa(N);jt=0;Y9){Qv[i]=w4();qR[i]=ze();x8[i]=ze();d4[i]=ze();jt+=Qv[i];jm+=x8[i]*L0+qR[i]*d4[i];}SR.Xr(Zn)N*N,0);{u1()V2 Zq<Qs)N*N;Ut{Zj h=(Zj(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(C Qx 35)*1111+h%1111)|((h Wz)%1001<<17);}}S qQ Wt;xq.Xr N,{});km.Xr N,{})P e=0;e<qQ;e++Ue Wt-1,v Wt-1;xq[u].Z1 v);km[v].Z1 u);}lo.Xa(N);hi.Xa(N);Y9){lo[i]Wt-1;hi[i]Wt-1;}qA=jt+100.0*(Uc);qv=Um/Q3)qP;kd();Y9)yw[i]={S(qR Qc,Qo}H wq Yu a=0;a<N;a++Wq m Yu b=0;b<N;b++)m=V m,sv(Ky);wq+=m;}pe=V Um,jt+0.7*wq);c8=.15;u7();jo(Um/pe);z2();Yn>c6=k3([](S,Kk u3(v);}Jt c6.Xl||!zy(c6)){Zl<Wp>nl(N,0);c6 Uh;ft(nl,0,&c6)D!zy(c6))U 1;qc jc;jc.xw(c6);qp(jc)X N>=2){e7(jc,TL*.5);{S vr=0;V8)vr+=hi[i]-lo[i];zw.xy=vr>.26*N*N&&qQ<2*N;Y vk=N>=150&&vr>.22*N*N&&qQ<3*N?.95:.95;cq(jc,zk,TL*(N<50?.962:vk),.7);jc=Jm?jc:je;if(N>=50&&!Jm Wq tm=Yt X fm.n)fm.uu(jc,I TL*.985,tm+TL*0.05));}}qc s=Jm?jc:je;fa(s,TL*0.994)X!Jm&&Yt<TL){s=je;fa(s,TL);}}TK(0)Z7<6;Ut printf("%.0f ",CT[i]*1e-6);C hs Yu x:je.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),kg,hs,vg.at)Us 0;}
