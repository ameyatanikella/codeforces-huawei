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
AI VI qy(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI f9(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned wf(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool nw(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}AI unsigned hp(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}AI int nu(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
extern "C" __declspec(dllimport)int __stdcall GetProcessTimes(void*,void*,void*,void*,void*);static double processCPU(){uint64_t c=0,e=0,k=0,u=0;if(!GetProcessTimes((void*)(intptr_t)-1,&c,&e,&k,&u))return-1.0;return(double)(k+u)*1e-7;}
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;static double lastWall=-1.0,lastCPU=0.0;if(wall-lastWall>0.005){double c=processCPU();lastCPU=c>=0.0?c:wall;lastWall=wall;}static double used=0.;used=max(used,lastCPU+(wall-lastWall));return max(used,.5*wall);}
#define I for(int
#define Y double
#define S int
#define Z return
#define J const
#define O static
#define Zg ;for(
#define M continue;
#define R float
#define Zj uint32_t
#define D unsigned
#define Zl vector
#define Zm size_t
#define Zn uint64_t
#define Zo false;
#define X ;if(
#define Zq j=0;j<N;j++)
#define Zr i=0;i
#define P [505]
#define Zt qj[j]
#define F s.p
#define Zv struct
#define Zw void
#define B auto
#define Zy begin()
#define Zz memcpy(
#define Z0 j=0;j<N;
#define Z1 inline
#define Z2 u=0;u<N;u++)
#define Z3 push_back(
#define Z4 elapsed()
#define Z5 qc&s
#define Z6 I Zr
#define Z7 I k=0;k
#define A Z Zo
#define Q ){S
#define Ya J Z5,J qt&m
#define Yb Z5,J qt&m
#define Yc I k
#define Yd J Z5
#define Ye Z true;
#define H ;I
#define Yg S a=m.a,b=m.b,c
#define Yh J S
#define Yi bool
#define Yj __builtin_shuffle
#define Yk s.PO
#define Yl (VF*)
#define Ym -numeric_limits<Y>::infinity()
#define Yn Zl<S
#define Yo s.q5
#define Yp alignas(32
#define Yq s.PP
#define E ){if(
#define Ys break;
#define Yt =0;I
#define Yu else
#define Yv (S a,S b)
#define Yw __builtin_convertvector
#define Yx 524287)
#define Yy (S a,S b
#define Yz while(IN[IP]>='0'&&IN[IP]<=
#define Y0 a=m.a,b=m.b,c
#define V min(
#define Y2 fill_n
#define Y3 O Z1
#define Y4 sizeof(S)
#define U ;S
#define Y6 O constexpr
#define T ;}if(
#define Y8 J R
#define L max(
#define Xa .size()
#define Xb Z6<N;i++
#define Xc sizeof
#define Xd }if(
#define Xe [&](S
#define Xf ;Z7<N;k++
#define Xg resize
#define Xh O Zw
#define Xi O Y
#define Xj O S
#define Xk r.qh
#define Xl [512]
#define Xm >>19)
#define Xn w=0;w<WN;w++
#define Xo empty()
#define Xp F[k]
#define Xq Z6<n;i++
#define Xr 131071)
#define Xs s.at
#define Xt s,m)
#define Xu qg.ql
#define C ;Y
#define Xw &65535
#define Xx assign(
#define Xy Y zp,Y qf,Y
#define Xz clamp(
#define X0 J Y
#define X1 copy_n
#define X2 m.c
#define X3 Yo[v]
#define X4 int16_t
#define X5 Yu if(
#define X6 nth_element
#define X7 s.qn
#define X8 u][v]
#define X9 Y qf,Y qa
#define Va qg.qs[u]
#define Vb short
#define W m.a
#define Vd F[i]
#define Ve k+1]
#define Vf x=F[a],y=F
#define Vg v=0;v<N;
#define Vh uint16_t
#define Vi Xm*.000002
#define Vj data()
#define Vk (IN[IP++]-'0')
#define Vl __builtin_ctz
#define Vm s.zw
#define Vn while(
#define Vo ;k++)
#define Vp zg.qh
#define Vq IN[IP]==
#define Vr i][j]
#define Vs Xe i,S j
#define Vt r=0;r<K;r
#define Vu )H a=0;a<N;
#define Vv p6.end(),greater<R>())
#define Vw m.b
#define Vx zg.qs()
#define Vy m.xd
#define Vz Yc=a;k
#define V0 *X7-0.002*rv
#define V1 I j:ki[k]
#define V2 __builtin_ctzll
#define V3 Y3 Yi
#define V4 Zg Zm
#define V5 *Yl(m
#define V6 .clear()
#define V7 >>32)
#define V8 template
#define V9 second
#define Ua N-1
#define Ub m.dC
#define Uc Yd,RNG
#define Ud qb::qw
#define Ue Z6<N;++i
#define Uf 1.0
#define Ug Zt]
#define Uh qs()
#define Ui .001*X7
#define Uj swap
#define Uk .001
#define Ul Q u
#define Um I j
#define Un )M Y
#define Uo X2+1
#define Up j:in[k]
#define Uq ;s.q7+=Ub;s.Gi+=m.p7
#define Ur Z5,qb&w,RNG&r,Xy qa
#define Us qf,qa
#define Ut p[k]
#define Uu memset
#define Uv J Yn>
#define Uw s.q7
#define Ux i++)
#define Uy J VF*
#define Uz Zl<R>
#define U0 k*KS),
#define U1 (J VH*)
#define U2 qp(s);
#define U3 =(S)ze()
#define U4 s.Ei+=m.p8;s.kv();
#define U5 H Zq
#define U6 >>17)
#define U7 S((
#define U8 hi[v]
#define U9 Yo[u]
#define Wa v:xw[u]
#define Wb ]X v<0)A
#define Wc xe(s,m,1
#define Wd ya[v][Xk(V nr[v]
#define We >>16
#define Wf ;}Yu
#define Wg lo[v]
#define Wh zf(0,Ua)
#define Wi F[i-1]
#define Wj ;}Zw
#define Wk m.p7
#define Wl m.p8
#define Wm )M S
#define Wn hi[u]
#define Wo s,zg,m
#define Wp v=0;Yz'9')v=v*10
#define Wq x=F[p1],y=F[p2
#define Wr O Yi
#define Ws A S
#define Wt J VI
#define Wu ){Y
#define Wv xz.q0
#define Ww Yk[b]-Yk[a]
#define Wx Yq[b]-Yq[a]
#define Wy char
#define Wz 0;Y
#define W0 I Vg v++
#define W1 (k+1)*G.KS]
#define W2 Us,q4-1)){jl.wb
#define W3 Yv{Z(a<0||b<0)
#define W4 ;J Zj qP=524287u;Wk=U7 n1&qP)
#define W5 ;Z
#define W6 -Yk
#define W7 [i])
#define W8 xp.p.Xo
#define W9 KS)*p;v
#define Qa Uk+38*V.01,X7)
#define Qb first
#define Qc I Z2
#define Qd -Yq
#define Qe ;memmove
#define Qf ;}S
#define Qg (Zj)
#define Qh end()
#define Qi q1&&qe
#define Qj Yp)R
#define Qk St<WN
#define Ql lo[u]
#define Qm u,v)
#define Qn lo[j]
#define Qo (q6&16383)
#define Qp I a=0;a
#define Qq V4 q=0;q
#define Qr Q p1=W,p2=X2
#define Qs X6(p6.Zy,p6.Zy
#define Qt Q Y0=m.j,d=Uo
#define Qu Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qw ;Wl=U7 n1 Xm+(n2 Xm+(n3 Xm
#define Qx Wl+=U7 t U6+(z U6)-U7 l U6
#define Qy {0,1,2,3,4,5,6
#define Qz S(jb W7,X4(lo W7,X4(hi W7
#define Q0 (Zm
#define Q1 pe[Xk(xl)]
#define Q2 t=0;t<ns;t+=8)
#define Q3 L 0.,py.xh-ts)-tq-1.e-12
#define Q4 qt&m
#define Q5 ;}Y3 Zw
#define Q6 Vs E i<0||j==N)Z 0.;S
#define Q7 1e-12
#define Q8 top
#define Q9 O Zl
#define Ja Y3 Y
#define Jb (Y
#define Jc P P
#define Jd J{Z
#define Je jb[j]
#define Jf (S)(((Zn
#define Jg 2*i+1],VI
#define Jh ;Z6<K/8;Ux{VF
#define Ji -U7 o1 Xm+(o2 Xm+(o3 Xm
#define Jj qt m X!jx(Wo)Un d=xe(s
#define Jk X t>qv)Ys Y qz=(t-q3)
#define Jl sr(Qm&Xr+((sr(Qm U6<<19
#define Jm zq>=0?zq:k8[Vx&4095]/zp
#define Jn 1ULL<<
#define Jo S k
#define Jp ;}Y
#define Jq 0;S
#define Jr V 1.,
#define Js w.q2
#define Jt Vo if(k
#define Ju hi[j]
#define Jv Um=0;j
#define Jw W=a;Vw
#define Jx *(VI*)
#define Jy Z6<8;Ux
#define Jz y==x||y==x+1
#define J0 32);a=vlg(a)
#define J1 v9[x]+vn[y]-
#define J2 w]&~s.b[w]X
#define J3 0xD6E8FEB86659FD93ull
#define J4 )X
#define J5 ==0
#define J6 ++Q
#define J7 ;J Yi
#define J8 +=8){VF
#define J9 w.zi(m)
#define Ka SR[Q0)a*N+b]
#define Kb M if(!xo(Xt)M zz(Xt
#define Kc Ya Q Y0=X2,nf=b-a,ng
#define Kd Wk+=U7 t&Xr+(z&Xr)-U7
#define Ke nc>2*Zm(zy)+256)ys(zy
#define Kf V4 Zr<Q0)N*N;Ux SR[i]
#define Kg H Z2
#define Kh true;
#define Ki O R
#define Kj 520]
#define Kk Y6 S
#define Kl I Zq
#define Km qd[X8
#define Kn F[c
#define Ko ){B
#define Kp r.Uh
#define Kq ra[Ug
#define Kr ca[Ug
#define Ks xv::qH
#define Kt 1]:N
#define Ku zy[j]
#define Kv KS)*c
#define Kw V8<S WN
#define Kx )v->reserve
#define Ky S v){Z
#define Kz Z7<N;++k
#define K0 H j=0;j
#define K1 uk+(b-a)
#define K2 J Qk>&s=xt
#define K3 w=0;w<qT;w++
#define K4 a=0,b=0,c=0
#define K5 56&15)<pd&&na)u=x6[(
#define K6 &](VI q)AL{VI x=qy(qJ
#define K7 Q6 x=Vd,y=F[j];D q
#define K8 W5(J1(q&Yx*Ui+(q Vi)
#define K9 Y8 cc=G.xy*qx/G.kb*G
#define Ha ly=&rn[W1,*ln=&r9[W1
#define Hb a,b)
#define Hc [n++]
#define Hd &&Xu>=4
#define He ji[u]
#define Hf i,j)
#define Hg (q6&8191)J5
#define Hh ++z9){Ue Wu qm=-1e6
#define Hi 0;r<2;r++){J Vb sh
#define Hj if(Kr==j)Kr=qH,r7(Zt
#define Hk 0;e<WN;e++)for(Zn b
#define Hl U7 o1&qP)+(o2&qP)+(o3
#define Hm A Vy=2;Jw=b;X2=d-1
#define Hn ;Kd l&Xr+(h&Xr);Qx+
#define Ho Uy l=(Uy)(LS+c*LK),
#define Hp 0.0
#define Hq .002
#define Hr copy
#define Hs ;B
#define Ht I t
#define Hu 506]
#define Hv };Zv
#define Hw F[a
#define Hx w.q0
#define Hy j3&&qz
#define Hz for(B
#define H0 qS[i]
#define H1 pair<S,S
#define H2 w.xu(s
#define H3 R(sv(Hf)+d*R(rv(Hf
#define H4 I z9=0;z9
#define H5 pl.x9(s)
#define H6 s.zf(W,X2
#define H7 Z5,qb&w,J
#define H8 qS=Yl(al+U0
#define H9 f&=f-1){Yh
#define La *qx,-0.5*zk,2.0*zk
#define Lb i=Ua;i>=0;i--Ul=p9
#define Lc Q2{Wt qG=Jx(ci+t),qK
#define Ld AL{Yh i=ci[q],j=cj
#define Le k6[u][Xk(32)]Xw;if
#define Lf if(Kq==j)Kq=qH,Uu(qP
#define Lg Ug=Ks;Um:G.in[k]Q
#define Lh Z6<n8;Ux{VF y=l[i]
#define Li [i]-v9[j]:qo[Vr-vn
#define Lj ;Zj l=sr(x,v),h=sr
#define Lk ,z=sr(y,v)Hn(h U6)
#define Ll Ht=ns;t&7;t++)ci[t
#define Lm Jx(cj+t),K=Jx(ck+t
#define Ln j2+xe(s,h,1,qf)+vd
#define Lo s);z6();mo(qe);zt(
Zv RNG{Zn s;explicit RNG(Zn x):s(x?x:88172645463325252ULL){}Zn Uh{s^=s<<13;s^=s>>7;s^=s<<17;Z s Jp uni(){Z(Uh>>11)*(Uf/9007199254740992.0)Qf qh(S n){Z(S)(((Uh V7*(Zn)Qg n)V7;}};O J Wy*envs(J Wy*k,J Wy*d){J Wy*v=getenv(k)W5 v?v:d;}Q9<Wy>IN;O Zm IP=0;Xh fu(){IN.Xg(1<<22);Zm jh=0 Zg;;E jh==IN Xa)IN.Xg(IN Xa*2);Zm r=fread(IN.Vj+jh,1,IN Xa-jh,stdin)X r==0)Ys jh+=r;}IN.Xg(jh);IN.Z3 0);}Xh u0(){Vn IN[IP]&&(Vq' '||Vq'\n'||Vq'\r'||Vq'\t'||Vq'\v'||Vq'\f'))IP++;}O ll ze(){u0();ll Wp+Vk;Z v;}O Zj vq(){u0();Zj Wp+Qg Vk;v*=1000;if(Vq'.'){IP++;Zj zk=100;Yz'9'){v+=zk*Qg Vk;zk/=10;}}Z v;}Xi w2(){u0()C Wp+Vk X Vq'.'){IP++C f=0.1;Yz'9'){v+=Vk*f;f*=0.1;}}Z v;}Xj N;O ll L0,qQ;Q9<Y>Qv;Q9<ll>qR,jb,d8;Q9<Zj>SR;Q9<Yn>>xw,kf;O Yn>lo,hi;Xi jt,qB;Y3 Zj sr W3?0u:Ka;}Ja sv W3?Hp:Jb)(Ka&0x1FFFFu)*0.001;}Ja rv W3?Hp:Jb)(Ka U6*0.001;}Ja wp(Y G){Z qB==0?Hp:log(L jt+G,Q7));}Xi qx=Uf;Ja wq(Y G,Y qn,Y dG E qB==0)Z Hp;if(qn>Uf||jt+G+dG<Uf)Z wp(G+dG)-wp(G)C x=dG*qn;if(x>=0.05||x<=-0.05)Z wp(G+dG)-wp(G)W5 x*(Uf-x*(0.5-x*(Uf/3.0-x*0.25)));}Ja u1(Y z Wu zc=z>-20.0?z:-20.0;zc=zc<Hp?zc:Hp;int32_t w3=(int32_t)(12102203.0f*(R)zc+1064986823.0f);R r;Zz&r,&w3,Xc r)C v=z>-20.0?Jb)r:Hp;Z z>=Hp?Uf:v;}Wr z4;O ll jo;O ll x0(Uv&p){ll ctx=0,c=jo;I a:p){c+=jb[a]*ctx;ctx+=qR[a];}Z c;}Xh yt(Uv&p,ll&Gi,ll&Ei){Gi=Ei=0;Z7+1<N Vo{Zj v=SR[Q0)Ut*N+p[Ve];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xh d9(Uv&p,Y&G,Y&qH){ll Gi,Ei;yt(p,Gi,Ei);G=(Qu;}Xi nb(Uv&p Wu G,qH;d9(p,G,qH)W5 wp(G)-Jb)x0(p)/Jb)qQ-0.002*qH;}Wr zl(Uv&p E(S)p Xa!=N)A Yn>q5(N,-1)Xf E Ut<0||Ut>=N||q5[Ut]!=-1)A q5[Ut]=k;}Qc{if(q5[u]<Ql||q5[u]>Wn)A I Wa)if(q5[u]>=q5[v])A}Ye}Zv hd{S o,p;X4 e,l;};O hd yu P;O Yn>p9;Xj kn=0;Q9<Zn>ko,kh;V3 w4 Yv{Z(ko[Q0)a*kn+(b>>6)]>>(b&63))&1ULL;}V3 w5 Yv{J Zn*da=&kh[Q0)a*kn],*ab=&ko[Q0)b*kn]H w=0;w<kn;++w)if(da[w]&ab[w])Ye A}V3 ua Yv{Z a!=b&&!w4(Hb&&L lo[a]+1,lo[b])<=V hi[a]+1,hi[b])&&!w5(Hb;}CW Xh j7(){Yn>kq(N,0)Kg I Wa)kq[v]++;p9 V6;Yn>st;Qc if(!kq[u])st.Z3 u);Vn!st.Xo Ul=st.back();st.pop_back();p9.Z3 u)H Wa)if(--kq[v]J5)st.Z3 v)Qf qT=(N+63)/64;kn=qT;Zl<Zn>w6(Q0)N*qT,0),gl(Q0)N*qT,0)H Lb[i]H Wa){w6[Q0)u*qT+v/64]|=Jn(v%64)H K3)w6[Q0)u*qT+w]|=w6[Q0)v*qT+w];}}Xb Q v=p9[i]H u:kf[v]){gl[Q0)v*qT+u/64]|=Jn(u%64)H K3)gl[Q0)v*qT+w]|=gl[Q0)u*qT+w];}}ko=gl;kh=w6;B yv=[&](J Zl<Zn>&bs,S u){Yn>ki;I K3){Zn x=bs[Q0)u*qT+w];Vn x Q b=V2(x);ki.Z3 w*64+b);x&=x-1;}}Z ki;}H round=0;round<4;round++){Yi ju=Zo I Lb[i];Yn>d=yv(w6,u)X d.Xo)M Yn>hs;I v:d)hs.Z3 U8);sort(hs.Zy,hs.Qh)U qm=Wn V4 k=0;k<hs Xa Vo qm=V qm,hs[k]-(S)(k+1)J4 qm<Wn){Wn=qm;ju=Kh}}Xb Q v=p9[i];Yn>a=yv(gl,v)X a.Xo)M Yn>ls;I u:a)ls.Z3 Ql);sort(ls.rbegin(),ls.rend())U qm=Wg V4 k=0;k<ls Xa Vo qm=L qm,ls[k]+(S)(k+1)J4 qm>Wg){Wg=qm;ju=Kh}Xd!ju)Ys}}Wr fv(J Zl<Wy>&kr,S q3,Yn>*ki=nullptr){Yn>kq(N,0)Kg if(!kr[u])I Wa)kq[v]++;Zl<Yn>>u2(N+1);priority_queue<H1>,Zl<H1>>,greater<H1>>>ub;B yw=Xe v,Jo E Wg<=k)ub.push({U8,v});Yu u2[Wg].Z3 v);}Kg if(!kr[u]&&kq[u]J5)yw(u,q3);Yc=q3;k<N Vo{I v:u2[k])ub.push({U8,v});u2[k]V6 X ub.Xo)A B[h,v]=ub.Q8();ub.pop(J4 h<k)A if(ki)ki->Z3 v)H w:xw[v])if(--kq[w]J5)yw(w,k+1);}Ye}V8<class w7,class nd>O Yn>v5(w7 ks,nd ne){Yn>kt(N),bu(N),vr;Zl<Wy>kr(N)H Vg++v){kt[v]=kf[v]Xa;++bu[U8];}Kz Q ql=0,w8=k Zg;w8<N;++w8){ql+=bu[w8]X ql>=w8-k+1)Ys}S qm=-1,zs=k?vr.back():-1;Y zo=Ym H Vg++v E kr[v]||kt[v]||Wg>k||U8>w8||U8<k Un x=ks(zs,v)X x>zo){qm=v;zo=x;}Xd qm<0)Z{};vr.Z3 qm);kr[qm]=1;--bu[hi[qm
]]H v:xw[qm])--kt[v];ne(qm);}Z vr;}O Yn>ku(J function<Y(S,S)>&ks){Z v5(ks,[](S){});}O Yn>v6(Uv&fx){Yn>uc(N)Xf)uc[fx[k]]=k;Z ku(Xe,Ky-Jb)uc[v];});}Xi v7=Uf;Ja wEdge Yv{Z sv(Hb-0.002*v7*rv(Hb;}Xi u3(Ky qR[v]J5?1e18:Jb)jb[v]/Jb)qR[v];}HX O Zj qd Jc;Yp)Xj fy P Xl;Ki yx;Zv he{S v;he(ll x=0):v(S(x)){}operator ll()Jd v;}Hv qc{Yn>p,q5;he PO[Kj,PP[Kj;Zj zw Xl={}U lw Xl={};ll q7=0,Gi=0,Ei=Wz G=0,qH=0,qn=Uf;Zw kv(){G=(Qu;qn=(jt+G>=Uf)?(Uf/(jt+G)):2.0 Wj x4(Uv&hf){p=hf;q5.Xx N,0);Wh;q7=x0(p);yt(p,Gi,Ei);kv()Wj zf(S a,S c){Vz<=c Vo{q5[Ut]=k;PO[Ve=PO[k]+qR[Ut];PP[Ve=PP[k]+jb[Ut];}Yc=L a-1,0);k<=c Vo u4(k)Wj u4(Jo Ul=Ut U v=k+1<N?p[Ve:N;zw[u]=v<N?Km:0;lw[u]=X4(fy[X8)Jp qE()Jd wp(G)-Jb)q7*qx-0.002*qH Qf at(Jo)Jd(k<0||k>=N)?-1:Ut;}Hv qt{S xd=0,K4,p7=0,p8=0,j=0;ll dC=0;};Y3 Zj u5 Yv{Z a<0||b<0?0u:qd[a][b]Q5 z5(Yd,Q4 Q Y0=X2;S pa=Xs(a-1),x1=Hw],xb=F[b-1],y1=F[b],yc=Kn],nc=Xs(c+1);Zj o1=u5(pa,x1),o2=u5(xb,y1),o3=u5(yc,nc),n1=u5(pa,y1),n2=u5(yc,x1),n3=u5(xb,nc)W4+(n2&qP)+(n3&qP))-Hl&qP))Qw)Ji);ll OA=Ww,PA=Wx,OB=Yk[c+1]W6[b],PB=Yq[c+1]Qd[b];Ub=OB*PA-OA*PB;}V3 qk(Kc=c-b+1;if(nf<=ng){Vz<b Vo I y:xw[Xp]Q q=Yo[y]X q>=b&&q<=c)A}}Yu{Yc=b;k<=c Vo I x:kf[Xp]Q q=Yo[x]X q>=a&&q<b)A}}Ye}V3 vo(Kc=c-b+1;Vz<b Jt+ng>hi[Xp])A Yc=b;k<=c Jt-nf<lo[Xp])A Z qk(Xt Q5 u6(Yb Q*p=F.Vj+W,x=Vw-W,y=Uo-Vw,t P X x<y){Zz t,p,Y4*x)Qe(p,p+x,Y4*y);Zz p+y,t,Y4*x)Wf{Zz t,p+x,Y4*y)Qe(p+y,p,Y4*x);Zz p,t,Y4*y);}H6)Q5 vs(Yd,Q4 Qr;S Wq],a=Xs(p1-1),b=F[p1+1],c=F[p2-1],d=Xs(p2+1);Zj o1=u5(a,x),o2=u5(x,b),o3=u5(c,y),o4=u5(y,d),n1=u5(a,y),n2=u5(y,b),n3=u5(c,x),n4=u5(x,d)W4+(n2&qP)+(n3&qP)+(n4&qP))-Hl&qP)+(o4&qP))Qw+(n4 Xm)Ji+(o4 Xm);ll OM=Yk[p2]W6[p1+1],PM=Yq[p2]Qd[p1+1];Ub=(qR[y]-qR[x])*PM+qR[y]*jb[x]+OM*jb[x]-qR[x]*jb[y]-OM*jb[y];}V3 x5(Ya Qr,Wq]H z:xw[x]Q q=Yo[z]X q>p1&&q<=p2)A}I z:kf[y]Q q=Yo[z]X q>=p1&&q<p2)A}Ye}V3 jv(Ya Qr,Wq]X hi[x]<p2||lo[y]>p1)A Z x5(Xt Q5 wr(Yb){Uj(F[W],F[X2]);H6);}Y3 S ud(RNG&zg E N<=1)Z 1;Zn r=Vx;Zj hg=Qg(r V7,hh=Qg r;S lim=(hh<3435973837u)?V Ua,12):(Ua)W5 1+Jf)hg*Qg lim)V7;}Q9<Yn>>q9;O Yn>v8,ji;Xi v9 P,vn P,qo Jc,jj,u7,kw;Xj q4;Xi bv Jc,gm;O ll ni Jc;Xj nj P,w9 P;Xh u8(){Qc{S l=0,n=0;ll a P;W0)if(u!=v E w4(Qm||U8<=Ql)++l;X5!w4(v,u)&&Wg<Wn)a Hc=qR[v]*jb[u]-qR[u]*jb[v];}sort(a,a+n);ll*p=ni[u];p[l]=0;Z7<n;++k)p[l+Ve=p[l+k]+a[k]U x=nj[u]=L l,Ql),y=w9[u]=V l+n,Wn);ll z8=*min_element(p+x,p+y+1);Yc=x;k<=y Vo Ut-=z8;}Qc W0 Q l=L nj[u],nj[v]-1),r=V w9[u],w9[v]-1)X l>r){bv[X8=1e5;M}B f=Xe k){Z ni[u][k]+ni[v][Ve;};Vn l<r Q m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yu r=m;}bv[X8=qx*f(l);}}Xh jp(Y t){jj=.72;u7=.55;kw=.48;q4=4;I u=0;u<N;++u)I Vg++v)qo[X8=ua(Qm?sv(Qm*t-Hq*rv(Qm-gm*bv[X8:-1e9;H4<q4;Hh,V9=qm;I Z0++j Wu q=z9%2?qo[j]Li[j]X q>qm)V9=qm,qm=q;X5 q>V9)V9=q T qm<-10)qm=0;if(V9<-10)V9=qm;Y&x=z9%2?vn[i]:v9[i];x=.55*x+.45*(u7*V9+(1-u7)*qm);}}}Xh jw(Yd){H4<2;Hh;I Z0++j E Yo[z9%2?i:j]==1+Yo[z9%2?j:i]Un q=z9%2?qo[j]Li[j];qm=L q,qm)T qm<-10 Un&x=z9%2?vn[i]:v9[i];x=(x+qm)*.5;}}}Xh z6(){q9.Xx N,{}Vu++a Ko&jf=q9[a]H b=0;b<N;++b)if(ua(Hb)jf.Z3 b)U ql=V 24,S(jf Xa));partial_sort(jf.Zy,jf.Zy+ql,jf.Qh,Xe x,S y){Z qo[a][x]-jj*vn[x]>qo[a][y]-jj*vn[y];});jf.Xg(ql);}v8.Xx(Zm)N*24,0);ji.Xx N,0 Vu++a){ji[a]=(S)q9[a]Xa;Hr(q9[a].Zy,q9[a].Qh,v8.Zy+Q0)a*24);}}Zv ue{S qs P[16];D Wy gn P[16][16],jc P[16];Zw vt(){Xb)Jv<ql;j J6 n=0;Z7<ql Vo if(qs[i][k]>=0&&qs[i][k]!=qs[Vr)gn[Vr Hc=k;jc[Vr=n;}}S uf(S i,S j,D ug Q n=jc[Vr;Z n?gn[Vr
[(ug*n)>>8]:j Qf ql=0,qj=Wz kj[16]{};Zw nk(Yd,Y kx E ql==16 Q bw=0,nm=-1,mc=Jq hj[16]{};Z7<Ua;++k Ko jf=qs[Xp]K0<16;j++)hj[j]+=jf[j]==F[Ve;}Z6<16;i++E hj[i]>nm)nm=hj[i],bw=i;if(kj[i]<kj[mc])mc=i;}qj=nm*10>=N*9?bw:mc;if(kx<kj[qj])Z;}kj[qj]=kx;Ue)qs[Vd][qj]=Xs(i+1);qj=(qj+1)&15;ql=V ql+1,16);vt();}};O ue qg;Xj zd P,zh P;Xj uh P,x6 P,na;Xj gp,pd;Xi gq,yy;Xh j8(Uc&zg E N<4)Z;Xi ev P,md P;Z6+1<N;++i Q a=Vd,b=F[i+1];ev[i]=sv(Hb V0(Hb U me Yt j=0;j<Xu;j++)me+=qg.qs[a][j]==b;uh[a]=me;ev[i]+=gq*(Uk+40*X7)*me/16.;md[i]=ev[i];}na=0;uh[F.back()]Yt Zq if(uh[j]<gp)x6[na++]=j;S gs=((Ua)*58)/100;X6(md,md+gs,md+(Ua))C thr=md[gs]U q3=0;Ue E i+1==N||ev[i]<thr||i-q3+1>=16||!Vp(16)){Yc=q3;k<=i;++k){zd[Xp]=i-k+1;zh[Xp]=k-q3+1;}q3=i+1;}}}Xj pe P,xl=0;Xi yz P;Xh ky(Yd){O pair<Y,S>xh P;S n=0;Z7+1<N;++k Q a=Xp,b=F[Ve C v=sv(Hb V0(Hb;xh Hc={v-L v,yz[a])-kw*vn[b],a};}xl=L 1,V n,N/10));X6(xh,xh+xl-1,xh+n);Z6<xl;++i)pe[i]=xh[i].V9;}Wr jx(Uc&zg,Q4,D qe=0){Zn r0=Vx;Zj b0=Qg(r0 V7,b1=Qg r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)Q x=Jf)b1*Qg N)V7,y;{Yh xb=Yo[pe[((b1 We)*Qg xl)We]],msk=-(S)((xl!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Yh px=F[x];J Zj cs=V qe?qe:24u,Qg ji[px]);Zn r1=Vx U pg=0;if(qe Hd&&(r1 V7<1073741824u Q v=qg.qs[px][Vp(Xu)Wb y=X3;}X5!cs||Qg(r1 V7<687194767u)y=Jf)Qg r1*Qg N)V7;Yu{Zj k1=1u+Qg(((Zn)Qg r1*cs)V7 U y4=v8[Q0)px*24+Vp((S)k1)];y=Yo[y4&0xFFFF];pg=y4 We T Jz)A Zn r2=Vx U hl=(qe||Qg(r2 V7<2576980378u)?V 6,N):N;S j9=1+Jf)Qg r2*Qg hl)V7 J7 lt=x<y;Yi sd=(r2&1ULL)!=0;if(pg&&((r2>>40)&3ULL))sd=(pg==2)X qe&&((r2>>42)&7ULL)<3ULL Q hn=sd?zd[F[y]]:zh[px];j9=hn Qf a1=sd?x+1:L 0,x-j9+1),b1p=sd?y:x+1,c1=sd?V Ua,y+j9-1):y-1;S b2=sd?V x,y+j9):L y+1,x-j9+1);Vy=0;W=lt?a1:y;Vw=lt?b1p:b2;X2=lt?c1:x;z5(Xt;Ye}if(N>=3&&b1<1073741824u Q p1=Vp(N),d=1+ud(zg),p2=p1+d;if(p2>=N)A Vy=1;W=p1;X2=p2;Vw=-1;vs(Xt;Ye}Zj rl=Qg(Vx V7 U jh=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jh=4+Vp(5)U d=ud(zg),i=Vp(N)J7 fw=(Vx&1ULL)!=0;Vy=0;W=fw?i:i-d;Vw=fw?i+jh:i;X2=fw?i+jh+d-1:i+jh-1;if(W<0||Vw<=W||X2<Vw||X2>=N)A z5(Xt;Ye}V3 ho(Uc&zg,Q4,S kd,S ui){Zn r=Vx U x=Vp(N),y X(r&7)<2&&xl)x=Yo[pe[Vp(xl)]]U u=F[x]X(r&24)&&He)y=Yo[v8[24*u+Vp(1+Vp(V 12,He)))]Xw];X5(r&32)Hd Q v=Va[Vp(Xu)Wb y=X3 Wf y=Vp(N)X Jz)Ws a=V x+1,y),c=L x+1,y)U p=1+Vp(kd),q=1+Vp(kd)X(r&192)J5)p=zd[F[y]],q=zh[u]X((r>>12)&15)<(D)ui)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wf b=a+p,d=c+q;if(a<0||b>=c||d>N)Hm;m.j=c;B bx=Vs Q x=Xs(i-1),y=Xs(j-1),v=Xs(i),w=Xs(j)Lj(y,w),t=sr(x,w)Lk;};bx(a,c);bx(b,d);Ub=(Yk[d]W6[b])*(Yq[c]Qd[a])-(Yq[d]Qd[b])*(Yk[c]W6[a]);Ye}V3 uj(Ya Qt;Vz<b Vo I v:xw[Xp])if(X3>=b&&X3<d)A Yc=c;k<d Vo I v:kf[Xp])if(X3>=b&&X3<c)A Ye}V3 mf(Ya Qt;Vz<b Jt+d-b>hi[Xp])A Yc=c;k<d Jt+a-c<lo[Xp])Ws xx=d-c-(b-a)X xx)Yc=b;k<c Jt+xx<lo[Xp]||k+xx>hi[Xp])A Z uj(Xt;}Xh wt(Yb Qt;S uk P;B p=F.Vj;Hr(p+a,p+b,uk);Hr(p+c,p+d,K1)Qe(p+a+(d-c),p+b,(c-b)*Y4);Hr(uk,K1,p+d-(b-a));Hr(K1,K1+(d-c),p+a);s.zf(a,d-1);}V3 xo(Ya){Z Vy==2?mf(Xt:Vy==0?vo(Xt:jv(Xt Q5 zz(Yb E Vy==2)wt(Xt;X5 Vy==0)u6(Xt;Yu wr(Xt Uq;U4}Ja xe(Ya,S mg,Y qf=Uf E mg==0)Z-Jb)Ub*qx;X0 v=wq(s.G,X7,Jb)Wk*0.001)-qf*Jb)Ub*qx-Jb)Wl*2e-6;Z(Uw+Ub>qQ&&Ub>0)?Ym:v;}Xi kz(Uc&zg,S mg Wu fz=Jq nn Yt it=0;it<4000&&nn<600;it++){Jj,m,mg)X d<0&&isfinite(d)){fz+=-d;nn++;}}Z nn?(fz/nn)/0.9:1e-6;}O qc xp;Xi k2=Ym;Xh qp(Yd E Uw>qQ)Z;Y f=s.qE(J4 f>k2){k2=f;xp=s;}}Xh ul(Z5,RNG&zg,Y
qv){qc k3=s;Y T0=kz(s,zg,0),qO=T0,zp=Uf/qO,q3=Z4 Zg long it=0;Uw>qQ;it++E(it&255)J5 Wu t=Z4 Jk/L 1e-9,qv-q3);qO=T0*pow(1e-4,qz);zp=Uf/qO;}Jj,m,0)X d<0&&zg.uni()>=u1(d*zp))Kb X Uw<k3.q7)k3=s;}s=std::move(k3);}Zv qb{Kk qr=1000000;Yi zx=Zo S q0=0,q2 P={},qN[Kj,zm P;Yp)X4 mh[528]{},mi[528]{},qo[528]{},no[32],np[32];Zw nq(S a,S e){I g=a>>4;g<=(e-1)>>4;g++)no[g]=nu(*U1(mh+16*g)),np[g]=nu(*U1(mi+16*g))Wj nv(Yd){Kz Q&w=zm[Xp];w=Xz w+(qN[k]?2:-1),4,20);}x4(s);Kz)q2[Ve=q2[k]+qN[k];q0=q2[N];}Xj qw(S v,Jo){Z L{0,Wg-k,k-U8})Wj kk(Yd,Jo Q v=Xp;mh[k]=Wg-k;mi[k]=k-U8;qo[k]=zm[v];qN[k]=qo[k]*qw(v,k)Wj x4(Yd){Kz)kk(s,k);Yc=N;k<528 Vo mh[k]=mi[k]=-9999;I g=0;g<32;g++)no[g]=np[g]=-9999;nq(0,N)Qf zi(J Q4)Jd q0?q2[Uo]-q2[W]:0 Qf f0(S a,S e,S sh)J{S z=0;Vz<e Vo{Yh d=L{0,mh[k]-sh,mi[k]+sh}J4 d>8)Z qr;z+=d*qo[k];}Z z Qf ph Yy,S e)J{O J VH id=Qy,7,8,9,10,11,12,13,14,15};D wu[2][2]={}H r=Hi=r?a-b:e-b,xa=r?b:a,to=r?e:b,g0=xa>>4,g1=(to-1)>>4,i0=(xa+15)>>4,i1=to>>4;I h=g0>>4;h<=g1>>4;h++){VH x=(U1 no)[h]-sh,y=(U1 np)[h]+sh;x=x>y?x:y;J VH q=id+Vb(h*16)X!nw((x>8)&(q>=i0)&(q<i1)))Z qr;wu[r][h]=hp((x>0)&(q>=g0)&(q<=g1));}Xd!(wu[0][0]|wu[0][1]|wu[1][0]|wu[1][1]))Z 0;VH fz{},bad{}H r=Hi=r?a-b:e-b,xa=r?b:a,to=r?e:b;I h=0;h<2;h++)for(D f=wu[r][h];f;f&=f-1,H9 g=h*16+(Vl(f)>>1);J VH k=id+Vb(g*16);VH u=(U1 mh)[g]-sh,v=(U1 mi)[g]+sh;u=u>v?u:v;u=(u>0)&(k>=xa)&(k<to)?u:(VH){};bad|=u>8;fz+=u*(U1 qo)[g];}Xd!nw(bad))Z qr;VI t=((VI)fz<<16 We)+((VI)fz We)W5 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}V8<class ny>S xu(Ya,S k4,ny)J{if(zx)Z 0;J Yg=X2,j=m.j,d=c+1;S z;if(Vy==2){z=0;Yh t[3][3]={{a,b,d-b},{j,d,a-j},{b,j,d-j-b+a}}Zg B&q:t){Yh x=f0(q[0],q[1],q[2]J4 x==qr)Z x;z+=x;}Z z-k4 T Vy Q Vf[c],u=qw(x,c),v=qw(y,a)X L Qm>8)Z qr;Z qo[a]*u+qo[c]*v-qN[a]-qN[c]T mi[a]+c-b+1>8||mh[b]+b-a>8)Z qr;z=ph(a,b,d)W5 z==qr?z:z-k4 Wj jq(Ya,S q8 E zx)Z;Yh bz=q0;q0+=q8;Yh a=W,c=X2;if(Vy==1){kk(s,a);kk(s,c)Wf Vz<=c;++k)kk(s,k);nq(a,c+1)X q0){Yc=bz?a:0;k<=(bz?c:Ua);++k)q2[Ve=q2[k]+qN[k]X bz&&q8)Yc=c+2;k<=N Vo q2[k]+=q8;}}};Xi gt;O X0 um=0.253,gu=1.29,u9=1.16;O X0 hq=2.4;Xh mj(Yd,S u Q i=U9,ql=Wz r=1./(Qa)C xh[24],zk=0.002+100.0*X7;S*jf=v8.Vj+24*u;I v:q9[u]Q j=X3,p=Xs(j-1)C u4=sv(Qm V0(Qm,hr=sv(p,v)V0(p,v)U dv=Ud(v,i+(i<j)),du=Ud(u,j-(i<j));ll rx,ry;if(i<j){ll om=Yk[j]W6[i+1],pm=Yq[j]Qd[i+1];rx=qR[v]*pm-jb[v]*om;ry=om*jb[u]-pm*qR[u]Wf{ll om1=Yk[i+1]W6[j+1],pm1=Yq[i+1]Qd[j+1],om2=Yk[i]W6[j],pm2=Yq[i]Qd[j];rx=om1*jb[v]-pm1*qR[v];ry=qR[u]*pm2-jb[u]*om2 Jp gv=zk*V 0.5,0.06*dv)+Xz 0.65*Y(rx)La)C gw=zk*V 0.5,0.06*du)+Xz 0.65*Y(ry)La)U y4=((gv<=gw?2:1)<<16)|v;Y y5=p<0?0:hr-v9[p]C zo=u4-gt*bv[X8-kw*y5-(1-kw)*vn[v]*jj-V gv,gw)-zk*(0.25*abs(i-j)/N)X p>=0)zo-=yy*zk*(uh[p]/16.0)X v==q9[u].front())zo+=.35*zk;Y z=u4*r,reg=z-(vn[v]+v9[u])*r,di=abs(i+1-j),ht=r*bv[X8 C pu=ry*(r*qx),pv=rx*(r*qx)C k5=Xz V pu+.1*du,pv+.1*dv),-1.,3.)C xz=.29*V 8.,.2*V du,dv))-.74*Jr.2*du)-.54*Jr.2*dv)C x7=1.9*z+3.02*reg-1.16*L 0.,reg)-1.18*y5*r-1.37*Jr ht);x7+=xz-.4*V 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q9[u].front());x7-=gu*(p>=0?uh[p]/16.:0.);x7-=u9*(.39*Xz pu,-1.,3.)+.25*Xz pv,-1.,3.)-.24*Xz V pu,pv),-1.,2.)+.71*k5+.51*Xz k5,0.,2.));zo=(1.-um)*zo*(r*4.9)+um*x7-hq*(i+1==j)U k=ql++;Vn k&&xh[k-1]<zo){xh[k]=xh[k-1];jf[k]=jf[k-1];--k;}xh[k]=zo;jf[k]=y4;}}Xi jy(Yd Wu fz=Hp;I Vg++v)fz+=abs(Y(qR[v])*Yq[N]-Y(jb[v])*Yk[N])*qx;Z Xz 0.003*N/(fz+0.1),0.45,4.0);}Xj k6 P[32]
,ml[25][32];Xh mm(S u,D sh Q cs=V sh,(D)He);Z6<32;++i Q h=ml[cs][i];k6[u][i]=cs?v8[u*24+h]:u;}}Xh mo(D sh){Z6<=N;Ux qd[i][N]=qd[N][i]=0;Yc=1;k<=24;++k Wu gx=0,g=Jq j Yt i=1;i<=k;++i)g+=Uf/i;Z6<k;++i){gx+=g/k;g-=Uf/(i+1);Vn j<32&&(j+.5)<32*gx)ml[k][j++]=i;}}I u=0;u<N;++u){mm(u,sh)H Vg++v)Km=(Jl);}}Xj mp=2,hu=6,mr=3;V3 gy(Uc&zg,Q4){Zn r=Vx U u=U7 Zn(Zj(r))*N)V7 X S(r>>K5(r We Xw)*na)We];X5(r&3)J5&&xl)u=pe[((r We Xw)*xl)We]U id=0,x=U9,e=k6[u][(r>>35)&31]U v=e Xw;if(U7 r>>47)&7)<mp Hd){id=((r>>56)*Xu)>>8;v=Va[id]X v<0||Xs(x+1)==v){id=qg.uf(u,id,(r>>4)&255);v=Va[id Wb}e=v Qf y=X3 X Jz)A Yi xq=x<y;Yi zb=((e We)&&((r>>40)&3))?Yi(e U6:Yi(r>>42&1)U j9=1+U7(r>>50 Xw)*hu)>>14)X U7 r>>43)&7)<mr)j9=zb?zd[v]:zh[u];{if(zb?(x+S(xq)<Wg-8||x+S(xq)>U8+8):(y-S(xq)<Ql-8||y-S(xq)>Wn+8))A Xd!(e We)&&mp>S(r>>47&7)Hd Q b3=id;j9=1;if(zb){Vn y+j9<N&&qg.qs[F[y+j9-1]][b3]==F[y+j9])++j9 Wf{Vn x>=j9&&qg.qs[F[x-j9]][b3]==F[x+1-j9])++j9;}}S z=zb?y+j9:x+1-j9;S a=W=xq?V x+1,L 0,z)):y;S b=Vw=xq?(zb?y:x+1):V x,L y+1,z))U c=xq?L y,V N,z)):x+1;X2=c-1;S i=a?Hw-Kt,j=F[b-1],k=Kn-1],qS=Hw],qN=F[b],qM=c==N?N:Kn];Zj g=qd[i][qN]+qd[j][qM]+qd[k][qS],h=Vm[i]+Vm[j]+Vm[k];Wk=S(g&Yx-S(h&Yx;Wl=S(g Xm-S(h Xm;Ub=(Yk[c]W6[b])*(Wx)-(Yq[c]Qd[b])*(Ww);Ye}Xj kl P[6],xc P,f0;Xi gz,jd;O X4 jk Jc;Y3 S k7(Yd,S a,S c Ul=Hw-1],v=Kn-1],Vf[c]W5 jk[u][y]+jk[v][x]-jk[u][x]-jk[v][y];}Xh un(Yd,S u Q a=U9+1,n=0,k[6]X a<N)I z=0;z<He;z J6 b=Yo[v8[24*u+z]Xw]U d=abs(b-a)X!b||d<2 Wm v=F[b-1],Vf[b]U qS=Ud(x,b)+Ud(y,a)U qQ=Ud(u,b-1)+Ud(v,a-1)U g=k7(s,Hb-S(gz*28000*Jb(d)/N+.16*V 9,V qS,qQ)))J4 n>=6&&g<=k[5]Wm t=V n,5);Vn t&&k[t-1]<g)k[t]=k[t-1],kl[u][t]=kl[u][t-1],--t;k[t]=g;kl[u][t]=y;n=V 6,n+1);}xc[u]=n;}V3 g3(Uc&r,Q4,S kd,S ui Ul=Xk(N),x=U9+1 X!xc[u]||x>=N)Ws y=Yo[kl[u][Xk(1+Xk(xc[u]))]]X x>y)Uj(x,y)X!x||x+1>=y)Ws K4,d=Wz qm=-1e99;Jv<f0;j++){Zn w=Kp U i=1+U7(w V7*kd)V7 U k=(w&15)<(D)ui?i:1+U7(w>>8 Xw)*kd)We)U qS=x-(w&16?i:0),qM=y-(w&16?k:0),qQ=qS+i,qN=qM+k X!qS||qS<0||qQ>=qM||qN>=N Wm f=w&16?k7(s,qS,qM):k7(s,qQ,qN);ll q7=(Yk[qN]W6[qQ])*(Yq[qM]Qd[qS])-(Yq[qN]Qd[qQ])*(Yk[qM]W6[qS])C q=f-q7*jd;if(q>qm)qm=q,a=qS,b=qQ,c=qM,d=qN,Ub=q7 T!a)Hm;m.j=c;B jg=Vs Q x=Wi,y=F[j-1],v=Vd,w=F[j]Lj(y,w),t=sr(x,w)Lk;};jg(a,c);jg(b,d);Ye}Xi k8[4096];Xj ms,mt;V3 fan(Uc&r,Q4,Xy g4,Y&zq){Zn a=Kp,b=Kp U u=U7 Zn(Zj(a))*N)V7 X S(a>>K5(a We Xw)*na)We];X5!(a&3)&&xl)u=pe[((a We Xw)*xl)We]U i=U9+1,e=k6[u][a>>35&31],v=e Xw;if(S(a>>46&7)<mp Hd){v=Va[(a>>56)*Xu>>8 Wb e=v Qf j=X3 X i==j||i-1==j)A Yi zb=e We&&(a>>40&3)?Yi(e U6:Yi(a>>42&1)X zb?Ud(v,i-(i>j))>8:Ud(u,j-(i<=j))>8)Ws x=i==N?N:Vd,y=!j?N:F[j-1];ll q=Yk[j]W6[i],p=Yq[j]Qd[i]C qJ=qx*qf*p,qI=qx*qf*q;S j9=S(a>>43&7)<mr?(zb?zd[v]:zh[u]):1+U7(a>>50)*mt)>>14)U mn=i<j?(zb?j+1:0):j+1,mx=i<j?(zb?N:i-1):i-1;if(mn>mx)Ws k=zb?V mx,j+j9):L mn,i-j9);Zj l=Km,h=Vm[u]+Vm[y];X0 zk=X7*Uk;Y th=1/zp,qm=Jq mv=-1;Ht=0;t<ms;t J6 w=k+(zb?t:-t)X w>mx||w<mn)w=zb?mn+t-1:mx-t+1;if(w<mn||w>mx)Ys S o=w?F[w-Kt,d=w<N?F[w]:N;Zj ge=l+qd[y][d]+qd[o][x],k4=h+Vm[o]U dg=S(ge&Yx-S(k4&Yx,dr=S(ge Xm-S(k4 Xm C xf=k8[b&4095]*th;Y z=g4+dg*zk-dr*2e-6-(Yk[w]W6 W7*qJ+(Yq[w]Qd W7*qI+xf;if(z>qm){qm=z;zq=xf;mv=w;Wk=dg;Wl=dr;Ys}b>>=12 T mv<0)A k=mv;W=V{i,j,k});X2=L{i,j,k})-1;Vw=i+j+k-W-X2-1;Ub=(Yk[k]W6 W7*p-(Yq[k]Qd W7*q;Ye}Xj uq,pk;Wr hv(Yb,qb&w,Y xf,X9,RNG&r Q Y0=Uo;Yi zv=b-a<c-b;if(V b-a,c-b)>4||c-a<3)A Zn wv[8]={}Hs&jf=zv?kh:ko;B jg=Xe v Ko*p=&jf[kn*v]H z=0;z
<kn;z++)wv[z]|=p[z];}U l=zv?b:a,h=zv?c:b;Yc=zv?a:b;k<(zv?b:c)Vo jg(Xp)U p P,t P,n=0,f=0;Yi mw=pk&&Xk(16)<pk;S ka=-1;I d=0;d<h-l;d J6 k=zv?l+d:h-d-1,x=Xp;Yi my=wv[x>>6]>>(x&63)&1 X!my&&mw&&k==ka){my=Kh jg(x)T my E n>=uq)A t Hc=x;if(mw&&((zv?zd[x]:zh[x])>1))ka=k+(zv?1:-1)Wf p[a+f++]=x T!n||!f)A if(zv){Hr(F.Zy+a,F.Zy+b,p+a+f);Hr(t,t+n,p+c-n)Wf{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hr(F.Zy+b,F.Zy+c,p+a+n)Qf dg=0,de=0,xu=-J9,u=Xs(a-1),v=u;ll po=Yk[a],dc Yt i=a;i<=c;i J6 x=i==c?Xs(c):p[i],y=Xs(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xr-S(k&Xr;de+=S(j U6-S(k U6;u=x;v=y;if(i==c)Ys S d=Ud(x,i)X d>8)A xu+=d*w.zm[x];dc+=(po-Yk[Yo[x]])*jb[x];po+=qR[x]T Uw+dc>qQ||dg*Ui-de*2e-6-qf*dc*qx+xf<=qa*xu)A Hr(p+a,p+c,F.Zy+a);s.zf(a,c-1);Uw+=dc;s.Gi+=dg;s.Ei+=de;s.kv();w.jq(s,m,xu);Ye}Xi y6[65536],b4,vu;Xj g5,b5;Wr mz(Uc&r,Q4,Xy qa,Y&zq Q a=(xl&&Xk(4)J5)?(Yo[Q1]+1)%N:Xk(N)U jh=V N-a,Xk(16)<b5?zd[Hw]]:1+Xk(g5))U b=a+jh,Vf[b-1],fl=0,fm=N-jh;I i=a;i<b;i++Ul=Vd;fl=L fl,Ql-i+a);fm=V fm,Wn-i+a)H v:kf[u])if(X3<a)fl=L fl,X3+1)H Wa)if(X3>=b)fm=V fm,X3-jh)T fl>fm)Ws l=Xs(a-1),h=Xs(b)Hs zo=Vs){Zj z=u5(Hf W5 S(z&Yx*X7*Uk-S(z Xm*2.e-6;}C jj=qf*qx*(Wx),b6=qf*qx*(Ww)C c0=zo(l,x)+zo(y,h)-zo(l,h)-jj*Yk[a]+b6*Yq[a];D hw=Kp Xw;Y qO=b4/zp,ss=Jq q5=-1;Y qm=c0+qO*vu*y6[Kp Xw]-V 2.e-3,qa*8);Yc=fl;k<=fm+jh;k++E(k>=a&&k<=b)||(k<a?k:k-jh)<fl||(k<a?k:k-jh)>fm Wm i=Xs(k-1),j=Xs(k)C z=zo(i,x)+zo(y,j)-zo(Hf-jj*Yk[k]+b6*Yq[k]C nx=y6[(hw+k)Xw]*qO;if(z+nx>qm)qm=z+nx,q5=k,ss=nx T q5<0)A W=V a,q5);X2=L b,q5)-1;Vw=q5<a?a:b;z5(Xt;zq=L 0.,ss);Ye}Xj n0,ya P[12],nr P;Xh zt(){W0 Q n=Wz uc[12]Kg{if(qo[X8<-1e6 Un x=qo[X8-jj*v9[u]U t=V 11,n)X n==12&&x<=uc[11])M Vn t&&x>uc[t-1])uc[t]=uc[t-1],ya[v][t]=ya[v][t-1],t--;uc[t]=x;ya[v][t]=u;n=V 12,n+1);}nr[v]=n;}}Xj k9;Xi jr,zn,va;Xi y7,m0,m1,xg;O array<ll,3>m2[24];Xj za;Xj n5,vb;Xi y8;O Vh f4 Jc;Xj b7,m3;V8<class qO,class qC>AL Y3 Zw swing(qO*qS,S x,S y,S Qb,S V9){qO t[528];Yh n=x+y,qT=32/Xc(qO)Hs zq=[](qO*to,J qO*xa,S n,qO jg)AL{S i=0;qC v Zg;i+qT<=n;i+=qT){Zz&v,xa+i,32);v+=jg;Zz to+i,&v,32)T i<n E n>=qT){Zz&v,xa+n-qT,32);v+=jg;Zz to+n-qT,&v,32)Wf for(;i<n;Ux to[i]=xa[i]+jg;}};zq(t,qS,n,0);zq(qS,t+x,y,Qb);zq(qS+y,t,x,V9)Q5 ur(H7 Q4,S q8 E w.zx){zz(Xt;Z;}Yh a=W,x=Vw-a,y=Uo-Vw,n=x+y,e=a+n,q=V x,y)U*p=F.Vj X q<=4){O Wt id=Qy,7};O J VS is=Qy,7}J7 up=x<=y;Yh l=n-q,xa=up?q:-q,Qb=up?0:q,gf=a+(up?l:0),hx=up?a:Vw;Yh dO=up?S(Yk[a]W6[Vw]):S(Yk[e]W6[Vw]),dP=up?S(Yq[a]Qd[Vw]):S(Yq[e]Qd[Vw])U ww[4];Z7<q Vo ww[k]=p[hx+k]U*J TO=(S*)Yk+1,*J TP=(S*)Yq+1;B xx=Xe o)AL{Yh k=a+Qb+o;Wt in=id<l-o;J VS is2=is<Vb(l-o)Hs n6=Xe*qS,S jg)AL{VI v,w;Zz&v,qS+k+xa,32);Zz&w,qS+k,32);v=in?v+jg:w;Zz qS+k,&v,32);}Hs n7=[&](X4*qS,S jg)AL{VS v,w;Zz&v,qS+k+xa,16);Zz&w,qS+k,16);v=is2?v+Vb(jg):w;Zz qS+k,&v,16)W5 v;};n6(p,0);n6(TO,dO);n6(TP,dP);n7(w.mh,xa);n7(w.mi,-xa);n7(w.qo,0);}X up)I o=0;o<l;o+=8)xx(o);Yu I o=(l-1)&~7;o>=0;o-=8)xx(o)U uo=TO[gf-1],up2=TP[gf-1];Z7<q Vo{Yh v=ww[k],z=gf+k;J B&f=yu[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.mh[z]=f.e-z;w.mi[z]=z-f.l;w.qo[z]=w.zm[v];}Vz<e Vo Yo[Ut]=k Wf{S*z=p+a,t P X x<y){Zz t,z,Y4*x)Qe(z,z+x,Y4*y);Zz z+y,t,Y4*x)Wf{Zz t,z+x,Y4*y)Qe(z+y,z,Y4*x);Zz z,t,Y4*y);}ll o=Yk[a],r=Yq[a];Vz<e;k J6 v=Ut;B&z=yu[v];X3=k;Yk[Ve=o+=z.o;Yq[Ve=r+=z.p;w.mh[k]=z.e-k;w.mi[k]=k-z.l;w.qo[k]=w.zm[v];}}w.nq(a,e)U bz=Hx;Hx+=q8;if(bz||Hx Q q3=bz?Js[a]:0;Vz<e;k+=8){VS u,v,c;Zz&u,w.
mh+k,16);Zz&v,w.mi+k,16);Zz&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yw(u,VI);Zz w.qN+k,&d,32);}Vz<e Vo Js[Ve=q3+=w.qN[k]X Hx E!bz)fill(Js+1,Js+a+1,0)X!bz)fill(Js+e+1,Js+N+1,q3);X5 q8)Yc=e+1;k<=N Vo Js[k]+=q8;}Xd W)s.u4(W-1);s.u4(W+y-1);s.u4(X2)Uq;U4}Zv vv{S yb P[16],qj=0;Yi x6=Zo Zw x8(){Qc Y2(yb[u],16,-1)Kg Ht=0;t<Xu;t J6 v=Va[t]X v>=0)yb[v][t]=u;}}Zv n9{S i,j,k;}U g6(Yd,S g,n9*hy,S rz E!x6||Xu<4)Z 0;Yh u=F[g-1],v=F[g]U m=0,l=0,r=0,k4[4],ki[4],t=qj;B cb=Vs,Jo E i<j?(k<i||k>j):(k>j&&k<i))hy[m++]={i,j,k};}X++qj>=Xu)qj=0;B jg=Vs,S t Q a=Wi,b=F[j]U h=i-1,k=j+1;h=L 0,i-zh[a]),k=V N,j+zd[b]);cb(i,j,k);cb(i,j,h);};constexpr S wx=2;I z=0;z<Xu;z++){t=(t+1==Xu?0:t+1)U a=yb[v][t],b=Va[t]X a==u||b==v Wm i=a==-1?-1:Yo[a]+1,j=b==-1?-1:Yo[b]X i==-1&&j==-1)M Yi p=l<wx&&a!=-1&&i!=g+1,q=r<wx&&b!=-1&&j+1!=g;I x=0;x<l;x++)if(k4[x]==a)p=Zo I x=0;x<r;x++)if(ki[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)cb(g,j,i)X p){k4[l++]=a;jg(i,g,t)T q){ki[r++]=b;jg(g,j,t)T l>=wx&&r>=wx)Ys}Z m;}}z2;Zv Tide{S at=2048;Vh g7[32768]U x8(ll c,ll g,ll e)J{Zn t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}Yi m4(Ya,Y wy)Jd Vh(at-g7[x8(Uw+Ub,s.Gi+Wk,s.Ei+Wl)])<=32 Wj x9(Yd){g7[x8(Uw,s.Gi,s.Ei)]=++at;}}pl;Xj vw[24][3],b8[24][3];Zv hz{Y zj=0,yd=0,ke,kb,jz,z8=0,rr[Hu,bb[Hu;R rf[Hu,bf[Hu;Zw x4(){zj=0 Wj jq(Yd,Y qz){ke=Ui;kb=Qa C ja P;X1(v9,N,rr);X1(vn,N,bb);rr[N]=bb[N]=-1e9;Z7<Ua;k++Ul=Xp,v=F[Ve;D e=Vm[u];ja[k]=v9[u]+vn[v]-(e&Yx*ke+(e Vi Qf x=Ua-L 1,N/32);X6(ja,ja+x,ja+Ua)C h=ja[x]+.035*kb X!z8)z8=h;Yu z8+=.22*(h-z8);yd=L.03*kb,z8);zj=.855;zj*=Xz.958-qz,0.,.16)*6.25;jz=.70*kb;I u=0;u<=N;u++)rf[u]=R(rr[u]-yd),bf[u]=R(bb[u]);}Z1 R gg(S u,S v,Zj e)J{Y z=rr[u]+bb[v]-(e&Yx*ke+(e Vi;Z R(zj*Xz z-yd,0.,jz));}Z1 Y y9(S x,S y,S z,S qS,S qQ,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Jd gg(x,qQ,e)+gg(y,qM,f)+gg(z,qS,g)-gg(x,qS,h)-gg(y,qQ,i)-gg(z,qM,j);}Z1 Y jg(Ya)J{if(!zj||Vy)Z 0.;Yg=X2;S x=a?Hw-Kt,y=F[b-1],z=Kn],qS=Hw],qQ=F[b],qM=c+1<N?Kn+Kt;Z y9(x,y,z,qS,qQ,qM,qd[x][qQ],qd[y][qM],qd[z][qS],Vm[x],Vm[y],Vm[z]);}}z7;Xh us(Z5){X0 es=29000/(X7*100+Hq);yx=1/es;Y8 sf=Ui*es,rf=2e-6*es,st=z7.zj,li=z7.jz*es;Xb){Y8 a=st?z7.rf[i]*es:0;R b Xl U5 b[j]=st?a+z7.bf[j]*R(es):0;J Zj*q=qd[i]U*o=fy[i];Y8 rs=v9[i]*es;Kl{R v=S(q[j]&Yx*sf-S(q[j]Xm*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;R k=V 32000.f,L 0.f,rs+R(vn[j])*R(es)-v));o[j]=(S(v+st*z+4e4f+.5f)-40000 Xw)|S(k)<<16;}o[N]=0;}Y2(fy[N],512,0);s.Wh;}Zv b9{Zv Way{D Vb a,b;Hv h0{Way fn[2];};h0 g8 Jc;Zv wa{Vb i,j,x,y;};wa x9(Ya,S g Q l=W,c=Vw,h=Uo;S zi=g==l?h:g==c?l:c,g9=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xs(zi-1),y=Xs(g9)W5{(Vb)a,(Vb)b,(Vb)x,(Vb)y}Wj wb(wa u E z4)Uj(u.i,u.j),Uj(u.x,u.y)Hs&h=g8[u.i][u.j]U n=2;Jo=0;Vn k<n-1&&(h.fn[k].a!=u.x+2||h.fn[k].b!=u.y+2))k++Zg;k;k--)h.fn[k]=h.fn[k-1];h.fn[0]={(D Vb)(u.x+2),(D Vb)(u.y+2)}Qf f5(Yd,S g,vv::n9*rz,S tc Q a=F[g-1],b=F[g]Hs&h=z4?g8[b][a]:g8[a][b]U n=2;I v=0;v<n;v++Ko q=h.fn[v]X!q.a)Ys S x=q.a-2,y=q.b-2;if(z4)Uj(x,y)U i=x<0?0:Yo[x]+1,j=y<0?N:Yo[y]X i==g||j==g)M B jg=Xe p,S q,Jo E p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;if(k==q||k==p)Z;rz[tc++]={p,q,k};}X j<N)jg(g,j,i);X5 i>0)jg(i,g,j);}Z tc;}}jl;Kk MSZ=65536;Zv Memo{Zv Cell{Vh xh,h2;R j2;}ea[MSZ];D h3(Ya){D x=F[W]*509+F[Vw],y=F[X2]*509+F[Vw-1];D z=(Xs(W-1)+1)*509+Xs(Uo)+1;Z x*0x9137bc35u
+y*0x9e3779b9u+z*0xa92d143du;}}eb;Y6 R m5=1e-5f;Xj js;Wr km;Kk ec=5;Wr z3(H7 Q4,Y j2,X9,S q4 E q4==za)km=false,js=8;D x8=eb.h3(Xt;B&f6=eb.ea[x8/(65536/MSZ)We];J Vh ed=x8;R cd=j2;if(f6.xh==ed&&Vh(pl.at-f6.h2)<1024&&j2<=f6.j2+.024*xg)Ws k4=J9;m2[q4]={Uw,s.Gi,s.Ei}U v=H2,m,k4,0)X v==w.qr)A ur(s,w,m,v);j2-=v*qa;S ce[3]={W,W+Uo-Vw,Uo}U g=-1;Y ee=1e5;B wc=Xe k E k<=0||k>=N)Z;S x=F[k-1],y=Xp;Zj e=Vm[x]C z=(e&Yx*Ui-Hq*((e Xm*Uk)-v9[x]-vn[y]X z<ee)g=k,ee=z;}H t=0;t<3;t J6 k=ce[t];wc(k);vw[q4][t]=Xs(k-1);b8[q4][t]=Xs(k);}Yc=q4+1;k<=za Vo Jv<3;j J6 x=vw[k][j]X x>=0&&Xs(Yo[x]+1)==b8[k][j])wc(Yo[x]+1)T g>0 Ul=F[g-1],v=F[g]U jz=V He,m3)U n=V n0,nr[v])C qm=q4?-zn:0.,m6=Wz ef=q4?-zn-m0*xg:0.;Y f7=q4?m1*xg:0.;qt pn,ps;S eg=N,eh=N J7 cg=q4&&!km;Y vc=0.;S m7=jz+n;S m8=m7?b7:0;__builtin_prefetch(z4?&jl.g8[v][u]:&jl.g8[X8);vv::n9 jc[64]U tc=z2.g6(s,g,jc,ec);tc=jl.f5(s,g,jc,tc);Yp)Xj ci[136],cj[136],ck[136]U ns=0;Yh*qJ=F.Vj,*qI=Yo.Vj;J he*TO=Yk,*TP=Yq;Ht=tc;t--;Ko&o=jc[t]X o.i==o.j||o.i==o.j+1)M ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k T m8 Q pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12]H z0=0;z0<m7;z0 J6 z=jz==n?(z0>>1)+((z0&1)?jz:0):z0,i=g,j=g;if(z<jz)j=qI[v8[u*24+z]Xw];Yu i=qI[ya[v][z-jz]]+1 J7 in=i>j;Yh a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;use[z0]=2*U7 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Ht=0,z=0,j9=1;t<m8;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=L l0[z],k0[z]-j9);ck[ns+1]=V h1[z],k1[z]+j9);ns+=use[z]X++z==m7)z=0,++j9;}}Ll]=ck[t]=1,cj[t]=2;Y8 sf=yx,cf=qf*qx,pf=qa,rm=j2;Yh*lk=s.lw,*jn=fy[0];Y8 cw=q4?y7*sf:0,cc=f7;B ch=[](VI x)AL{Z Yw(x,VF);}Hs m9=[K6,q-(q>0?(VI){}+1:(VI){}))W5 q==0?(VI){}+N:x;}Hs ye=[K6,q+(q==N))W5 q==N?(VI){}+N:x;};Yp)Ki we[136],ei[136];O D Wy z9[17];Y8 ee=R(ef)-m5;{S yf Yt Lc=Lm),f8=qG<qK?qG:qK,gh=qG+qK-f8,qF=f8<K?f8:K,qN=gh>K?gh:K,qM=qG+qK+K-qF-qN;VI ok=(K!=f8)&(K!=gh)&~((qF==W)&(qN==Uo)&(qM==ce[1])J4!w.zx)ok&=(f9(w.mi,qF)+qN-qM<=8)&(f9(w.mh,qM)+qM-qF<=8)Zg D f=wf(ok);f;H9 q=t+Vl(f);Yh x=ci[q],y=cj[q],z=ck[q];ci[yf]=x;cj[yf]=y;ck[yf++]=z;}}ns=yf;Ll]=ck[t]=1,cj[t]=2;}I Lc=Lm),f8=qG<qK?qG:qK,gh=qG+qK-f8,qF=f8<K?f8:K,qN=gh>K?gh:K,ok=K!=f8;Wt x1=m9(qG),y1=ye(qG),x2=m9(qK),y2=ye(qK),x3=m9(K),y3=ye(K);Wt f1=qy(jn,(x1<<9)+y2),f2=qy(jn,(x2<<9)+y3),f3=qy(jn,(x3<<9)+y1);Wt f=(f1<<16 We)+(f2<<16 We)+(f3<<16 We)-qy(lk,x1)-qy(lk,x2)-qy(lk,x3);VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=ch(o We)*cw;*Yl(ei+t)=cr<cc?cr:(VF){}+cc;Wt po=qy(TO,qG),pp=qy(TP,qG);VF h4=rm+ch(f)*sf-(ch(qy(TO,K)-po)*ch(qy(TP,qK)-pp)-ch(qy(TP,K)-pp)*ch(qy(TO,qK)-po))*cf;if(Hx)h4+=pf*ch(qy(Js,qN)-qy(Js,qF));*Yl(we+t)=h4;z9[t>>3]=wf(ok&(h4>ee));}Zv h5{R xh;S q,p;}yg[136]U nl=0;B ta=Xe q,qt&h)Ld[q],k=ck[q],a=V Hf,b=L Hf;h.a=V a,k);h.c=L b,k);h.b=a+b+k-h.a-h.c;h.c--;}Hs db=Xe q,qt&h,Zj*e,Y&vd)Ld[q],k=ck[q],xi=i?qJ[i-Kt,yi=i<N?qJ[i]:N,xj=j?qJ[j-Kt,yj=qJ[j],xk=k?qJ[k-Kt,yk=k<N?qJ[k]:N;J ll po=TO[i],pp=TP[i];h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);e[0]=qd[xi][yj];e[1]=qd[xj][yk];e[2]=qd[xk][yi];Zj qS=e[0]+e[1]+e[2],qA=Vm[xi]+Vm[xj]+Vm[xk];h.p7=S(qS&Yx-S(qA&Yx;h.p8=S(qS Xm-S(qA Xm;vd=z7.zj?z7.y9(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],Vm[xi],Vm[xj],Vm[xk]):0.;}Hs pw=[&](J qt&h){array<ll,3>xh{Uw+h.dC,s.Gi+h.p7,s.Ei+h.p8}H x=q4;x<=za;x++)if(m2[x]==xh)Ye A}H Q2 for(D f=z9[t>>3];f;H9 q=t+Vl(f);qt h;ta(q,h);Yh p=w.zx?0:w.ph(h.a,h.b,h.c+1)X p==w.qr)M Y8 v=we[q]-pf*p;if(v<=ee)M Yh d=p-w.zi(h)X v>-m5){Zj e[3]C vd;db(q,h,e,
vd)C wy=Ln-qa*d;if(wy>0 E pw(h)||pl.m4(s,h,wy)||!qk(s,h))M B dd=jl.x9(s,h,g)X q4&&js){--js;if(z3(s,w,h,d*qa,W2(dd);Ye}}jl.wb(dd);ur(s,w,h,d);Ye}Xd q4)yg[nl++]={v+ei[q],q,0};}I xq=cg?2:1;nl;Q x Yt i=1;i<nl;Ux if(yg[i].xh>yg[x].xh)x=i;J h5 l=yg[x];yg[x]=yg[--nl]X l.xh<=R(-zn))Ys qt h;ta(l.q,h)U u=qJ[h.a],y=qJ[h.c]X!l.p&&Vh(n5-f4[u][y])<vb){yg[nl++]={l.xh-R(y8*xg),l.q,1};M Xd!qk(s,h))M Zj e[3]C vd;db(l.q,h,e,vd)X pw(h)||(pn.b&&h.a==pn.a&&h.b==pn.b&&h.c==pn.c)Un ba=Ln;if(ba<-1e9)M if(!pn.b)pn=h,m6=ba,eg=u,eh=y;Yu ps=h,vc=ba X!--xq)Ys}if(pn.b){b9::wa fn=jl.x9(s,pn,g)X z3(s,w,pn,m6,W2(fn);Ye}f4[eg][eh]=n5;if(ps.b&&!km){km=Kh b9::wa fn=jl.x9(s,ps,g)X z3(s,w,ps,vc,W2(fn);Ye}}}}qt cl;cl.a=W;cl.c=X2;cl.b=ce[1];cl.dC=-Ub;cl.p7=-Wk;cl.p8=-Wl;ur(s,w,cl,-v);f6={ed,Vh(pl.at),cd};A}Zv tb{S pw=0,n P,zs P;Zw jq(Yd){++pw Xf Ul=Xp,v=Xs(k+1)X n[u]&&zs[u]==v)n[u]++;Yu n[u]=1,zs[u]=v;}}Y zj Yv Jd n[a]&&zs[a]==b?Jr Y(n[a])/L pw,1)):0.;}}xr;Zv wg{using df=Zn;Kk qP=3841,qL=8192,K=12288,qK=4096;Zv Arc{Vb v,ka;Hv dh{S h6,qs;Y we;Hv h7{df xh;S td;ll yh;df r3;Hv Map{h7 vx[qP+1]U ql=Jq jf[qL]={};X4 Qb[4][qK],qs[4][qP+1];Zw x4(){ql=0;Uu(jf,0,Xc(jf));Uu(Qb,0,Xc Qb)Qf qj(df x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vn jf[g]&&vx[jf[g]].xh!=x)g=(g+1)&(qL-1)W5 g Qf jg(df x,df r3=0 Q&i=jf[qj(x)]X!i){i=++ql;vx[i]={x,-1,0,r3}H b=0;b<4;b++Ko&w=Qb[b][(r3>>(b*12))&(qK-1)];qs[b][i]=w;w=i;}}Z i;}}te[2];dh ej[2][K];Arc tf P[K];X4 p[qP]P;df xh Xl,w3[qP],ed P,tj[qP]U n=Jq size=3840;Y q3=0.283,qs=q3;wg(){RNG r(93979)H z=0;z<512;z++){xh[z]=(Kp&~511ull)|z;if(z<505)ed[z]=Kp&~(df(qK-1)<<((z&3)*12));}}Zw nk(Yd,Y qz E qz<qs||n>=size||n>=qP-1)Z;X1(F.Vj,N,p Hc);qs+=(.985-q3)/size Wj ut(Z5,Y ve,S yl=0,Y qf=1.){X1(F.Vj,N,p[n])U r=n+1-yl;Y2(w3,r,0);Y2(tj,r,0);Map*x=te,*y=te+1;dh*u=ej[0],*v=ej[1];x->x4();x->vx[x->jg(0)].td=0;u[0]={N,-1,0}C ke=X7*Uk;Y qm=Q7;S end=-1,h8=-1;Y zq=0;B w=[&]Yv{Zj h=qd[a][b]W5(h&Yx*ke-(h Vi;}U by[qP]Xf E!(k&3)&&Z4>ve)Ys y->x4()K0<r;j J6 v=p[j+yl][k];w3[j]^=xh[v];tj[j]^=ed[v];by[j]=y->jg(w3[j],tj[j])Qf q=Jq b3=Xp,yy=k?F[k-Kt;zq+=w(yy,b3)W6[k]*jb[b3]*qx*qf;I h=1;h<=x->ql;h++){h7&xa=x->vx[h]X xa.td<0)M I b=0;b<4;b++)Ht=y->Qb[b][(xa.r3>>(12*b))&(qK-1)];t;t=y->qs[b][t]){df q8=xa.xh^y->vx[t].xh;S z=q8&511 X(z&3)!=b||z>=N||q8!=xh[z]||lo[z]>k||hi[z]<k Un ba=-1e30;S arg Yt i=xa.td;i>=0;i=u[i].qs Wu f=u[i].we+w(u[i].h6,z)X f>ba)ba=f,arg=i;}ba-=xa.yh*jb[z]*qx*qf;h7&to=y->vx[t];to.yh=xa.yh+qR[z]X q>=K)M tf[k][q]={(Vb)z,(Vb)arg};v[q]={z,to.td,ba};to.td=q;if(t==by[r-1]Q zs=k+1<N?F[Ve:N;Y f=ba-zq+w(z,zs)-w(b3,zs)X f>qm)qm=f,end=k,h8=q;}++q;}Xd!q)Ys Uj(Qm;Uj(x,y)T end<0)Z;B py=F;Yc=end;k>=0;k--Ko a=tf[k][h8];h8=a.ka;py[k]=a.v T zl(py)&&nb(py)>s.qE()+Q7 E x0(py)<=qQ)s.x4(py),U2 X5 qf<2.5&&Z4<ve)ut(s,ve,yl,qf==1.?1.5:2.5);}}};O wg fo;Zv Flow{Zn wh P[8]={};X4 ka P={},k5 P={}U wi=Wz ur=1.,h9=1.,uu=1.,uv=-1.;Zw pz(Yd,Y qu Q sa=0,jg=0,ek=0 Xf Ul=Xp,v=k==Ua?N:F[Ve;Zn&jf=wh[u][v/64],h=Jn(v&63);sa+=v!=ka[u];jg+=!(jf&h);jf|=h;ek+=V 12,abs(k5[u]-k));k5[u]=k;ka[u]=v T++wi==1)Z;Y z=sa+.03*N;ur+=.2*Jb(sa)/N-ur);h9+=.2*(jg/z-h9)C tk=Xz ek/(9.*z)-(1.23-.46*qu),-.55,.55);uu=exp(0.5625*tk)C cm=h9;if(uv<0&&qu<jr&&qu>=.18&&cm<0.07){uv=qu;jr=qu;}}}vp;Zv tl{S cn=12,em=5;S en=2048,ui=5;Y wz=.35,q3=.28;Zv tn{ll q7;Y xh;S w8,wy,eo,q8;Hv sb{tn a[16]U n,cp;Zw gf(tn q Q j=n++;Vn j&&a[j-1].xh<q.xh)a[j]=a[j-1],--j;a[j]=q;}Hv bc{qt m;S se
=0,q8=Wz zo=0,xh=0;};Xi cq(Y amp,D ug,S u,Ky amp*y6[((ug^D(u*509+v))*0x9e3779b9u)We];}Yi ct(Yd,J qb&w,S h,X9,Y xf,Y bd,D ug,bc&py){sb xq[41],zv[41]U wj[2]={};X0 ke=X7*Uk J7 dj=jt+s.G>=1.;Yh f=F[h-1],t=F[h];D z8=qd[f][t]H zb=0;zb<2;zb J6 n=zb?N-h:h;B cu=zb?zv:xq;I vy=0;vy<=V n-1,cn);vy J6 i=zb?h+vy:h-vy;S u=zb?Vd:Wi X Ud(u,h-1+zb)>8)M B&q=cu[wj[zb]];q.n=0;q.cp=u X!vy)q.gf({0,0,h,0,0,0});Yu I jh=1;jh<=V n-vy,em);jh J6 c=zb?i+jh:i-jh;qt m;W=zb?h:c;Vw=i;X2=(zb?c:h)-1 X!qk(Xt)Ys S q8=H2,m,J9,0)X q8==w.qr Wm p=c?Kn-Kt,d=c<N?Kn]:N;D k4=qd[p][d]+qd[Wi][Vd];D x7=zb?qd[p][t]+qd[Wi][d]:qd[p][Vd]+qd[f][d]U g=S(x7&Yx-S(k4&Yx,r=S(x7 Xm-S(k4 Xm;ll dk=(Yk[Uo]W6 W7*(Yq[i]Qd[W])-(Yq[Uo]Qd W7*(Yk[i]W6[W]);q.gf({dk,g*ke-r*.000002-dk*qf*qx-q8*qa,c,g,r,q8})T q.n)++wj[zb];}}Qp<wj[0];a++)I b=0;b<wj[1];b++Ko&x=xq[a]Hs&y=zv[b]U u=x.cp,v=y.cp;if(u==f&&v==t)M D e=Km U g=S(e&Yx-S(z8&Yx,r=S(e Xm-S(z8 Xm C tq=g*ke-r*.000002+xf;Y ts=cq(bd,ug,Qm C vf=Q3;Z6<x.n;Ux{B&l=x.a[i]X dj&&l.xh+y.a[0].xh<vf)Ys Jv<y.n;j++Ko&z=y.a[j]X dj&&l.xh+z.xh<vf)Ys qt m;W=l.w8;X2=z.w8-1;Vw=U9+1;m.j=X3;Wk=g+l.wy+z.wy;Wl=r+l.eo+z.eo;Ub=l.q7+z.q7;S q8=l.q8+z.q8;Y d=Wc,qf)-qa*q8;if(d+xf<=0 Un q0=d+xf+ts;if(q0>py.xh)py={m,h,q8,d,q0},vf=Q3;}}}Z py.se!=0;}Xh dm(H7 bc&py Ko&m=py.m;S h=py.se;B b=F.Zy X Vw<h)rotate(b+W,b+Vw,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uo);H6)Uq;U4 w.jq(s,m,py.q8);}Yi ep(Ur Q h=1+Xk(Ua)X xl&&Xk(8)<ui)h=V Ua,Yo[Q1]+1);bc a;D ug=Kp X!ct(s,w,h,Us,k8[ug&4095]/zp,wz/zp,ug,a))A dm(s,w,a)X!Hx)U2 Ye}};Xh jm(Yd){Qp<N;++a){yz[a]=-1e9;I c:q9[a])yz[a]=L yz[a],sv(a,c)V0(a,c)-kw*vn[c]);}}Xh cv(Z5,qb&w,D qe){z4=!z4;Uj(qR,jb);Uj(kf,xw);Uj(ko,kh);reverse(p9.Zy,p9.Qh);Xb Q l=lo[i];lo[i]=Ua-hi[i];hi[i]=Ua-l;yu[i]={S(qR W7,Qz};Uj(v9[i],vn W7;xc[i]Yt j=0;j<i;j++){Uj(SR[i*N+j],SR[j*N+i]);Uj(jk[Vr,jk[j]W7;Uj(bv[Vr,bv[j]W7;Uj(qo[Vr,qo[j]W7;Uj(f4[Vr,f4[j]W7;}}Ht=0;t<Xu;t J6 a P;Y2(a,N,-1)Kg{S v=Va[t]X v>=0)a[v]=u;}Qc Va[t]=a[u];}qg.vt()Hs er=[&](qc&x){reverse(x.p.Zy,x.p.Qh);x.Wh;};Uj(zd,zh)X xr.pw){tb md{};md.pw=xr.pw;Y2(md.zs,N,-1 Vu a J6 b=xr.zs[a]X b>=0)md.zs[b]=a,md.n[b]=xr.n[a];}xr=md T vp.wi Q k4 P;Y2(k4,N,N Vu a++){k4[vp.ka[a]]=a;vp.k5[a]=Ua-vp.k5[a];}X1(k4,N,vp.ka Vu a++){vp.wh[a][N/64]&=~(Jn(N%64))H b=0;b<a;b++Ko&x=vp.wh[a][b/64]Hs&y=vp.wh[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jn(b%64),y^=Jn(a%64);}}}er(s);er(xp);w.x4(s)Xf)Js[Ve=Js[k]+w.qN[k];Z6<fo.n;Ux reverse(fo.p[i],fo.p[i]+N)U dn P,dq P;Qc{S a=Ql,b=Wn H v:kf[u])a=L a,X3+1)H Wa)b=V b,X3-1);dn[u]=a;dq[u]=b;}X0 y9=.47,dis=.65,q7=.72;Qc W0)if(qo[X8>-100. Q i=U9,j=X3;B wk=Xe a,Jo,S d Q q5=k-(d<k)C ph=Y((Yk[k]W6[d])*jb[a]-(Yq[k]Qd[d])*qR[a])*qx;S j9=L 0,L dn[a]-q5,q5-dq[a]))W5 q7*Xz ph,-.4*xg,2.*xg)+dis*xg*Jr.24*j9);}C ht=V wk(u,j,i),wk(v,i+1,j));qo[X8=sv(Qm*X7-Hq*rv(Qm-.075*bv[X8-y9*(ht+xg*.55*abs(i-j)/N);}jw(Lo);s.Wh;xp.Wh;jm(s);ky(s);}Kk vz=32,wl=5;Y6 Y w0=.29,tt=1.3;Wr sg(Ur Ul=Xk(N)X xl&&Xk(3)J5)u=Q1 U v=Le(Xk(3)J5&&nr[u]){v=u;u=Wd,5))]Qf b=U9+1,c=X3 X b+2>c)Ws l=V b,1+Xk(wl)),q=V N-c,1+Xk(wl)J4 Xk(2))l=zh[u]X Xk(2))q=zd[v]U a=b-l,d=c+q;if(a<0||d>N)Ws fl=L{b+1,Ql-4,Wg-5}),fm=V{c-1,Wn+6,U8+5}J4 fm<fl)A ll qF=Ww,qD=Yk[d]W6[c],qJ=Wx,qI=Yq[d]Qd[c]U Vf[d-1],i=a?Hw-Kt,j=d==N?N:F[d],f=F[b],t=Kn-1];D jg=qd[i][f]+qd[t][j]+Km;D sub=Vm[i]+Vm[u]+Vm[t]+Vm[y]C uk=tt/zp;Y qm=0;tl::bc py;I h=fl;h<=fm;h J6 k=F[h-1],z=F[h];D qS=jg+qd[k][x]+qd[y][z],B0
=sub+Vm[k];qt m;Jw=b;m.j=c;X2=d-1;Wk=S(qS&Yx-S(B0&Yx;Wl=S(qS Xm-S(B0 Xm;Ub=(Yk[h]W6[b])*qJ-(Yq[h]Qd[b])*qF+(Yq[c]Qd[h])*qD-(Yk[c]W6[h])*qI;Y vc=k8[Kp&4095]*uk;Y r4=Wk*X7*Uk-Wl*2.e-6-Ub*qf*qx+vc;if(r4+qa*J9<=qm)M qt p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;S xq=H2,p,w.zi(p),0)X xq==w.qr Wm zv=H2,p2,w.zi(p2),0)X zv==w.qr Un q8=Wc,qf)+vc-qa*(xq+zv)X q8<=qm||!qk(s,p)||!qk(s,p2))M qm=q8;py={m,h,xq+zv,q8,q8}T!py.se)A tl::dm(s,w,py)X!Hx)U2 Ye}Zv Drift{Vb si[32]P;S at=Wz tu=-1;Y pz(Yd,S n,Y bg,S ju,Y vg,Y jj Q v0=0,x8=at++%n;Xb Ul=Vd,v=Xs(i+1);v0+=si[x8][u]!=v;si[x8][u]=v T at<=n)Z 1.;Y v1=(v0+.05*N)/(ju+.05*N)C b3=(N*(1.-exp(-vg*8192*n*.46/N))+.05*N)/(bg+.05*N)C rel=Xz v1/b3,.35,2.5)X tu<0)tu=rel;tu+=.17*(rel-tu)W5 pow(tu,jj);}}tv;Zv Purse{Y c P,p P,et P,bb P;Zw x7(){X1(v9,N,et);X1(vn,N,bb);X1(v9,N,c);X1(vn,N,p)Wj tw(){X1(et,N,v9);X1(bb,N,vn)Wj cx(Yd Wu xx=.05;Y um=.92;Y kg=.1;I i=1;i<N;i++Ul=Wi,v=Vd;D q=Km C cy=(q&Yx*Ui-(q Vi;Y gi=cy-c[u]-p[v]C d=xx*Xz gi,-xg,xg)C r=.5;c[u]+=r*d+kg*xx*(et[u]-c[u]);p[v]+=(1.-r)*d+kg*xx*(bb[v]-p[v])Jp y=0;Xb){v9[i]=et[i]+um*(c[i]-et W7+y*.5;vn[i]=bb[i]+um*(p[i]-bb W7+y*.5;}}}vh;Zv sj{Y vi=-0.9926;Yi cz(Ya,Y r4,Y xf,Y qz,Xy ym,Yi sm,J qb&w,Y qa E r4+xf<ym-1.78*xg)A B ja=K7=qd[x][y]K8/xg;};Yg=Uo;Y d0=ja(a-1,b),d1=ja(b-1,c),d2=ja(c-1,a)C h=L{d0,d1,d2}),g=d0+d1+d2-h-V{d0,d1,d2})C q=(r4+xf)/xg;Y xh=(0.37025)*(1.)+(0.1487)*(qz)+(1.2146)*(1./(zp*xg))+(0.09235)*(Jr xf/xg))+(0.4611)*(V 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xz Ub*qf*qx/xg,-1.,1.))+(-0.46725)*Jb(qz>=jr))Hs ww=K7=Vm[x]K8/xg;}C p0=ww(a-1,a),p1=ww(b-1,b),p2=ww(c-1,c);xh+=(1.4348)*(L{p0,p1,p2}));xh-=(0.273175)+.9926;Yi tx=xh>=vi;vi=Xz vi+.0022*(tx-(.72*(.45+qz))*sm),-6.,2.)W5 tx;}}bh;Zv r5{S at P,yo=0,n=0,vw P;qc wv;qb bi;Zw kc(S u E u>=0&&at[u]!=yo)at[u]=yo,vw Hc=u Wj c2(Uc&r){++yo;n=0;kc(xl?Q1:Xk(N))U m7=V N,20)H t=0;n<m7&&t<n;t++Ul=vw[t],a=U9,v=Xs(a+1);kc(v);kc(Xs(a-1))K0<3;j++E He Q y=v8[24*u+Xk(V 6,He))]Xw;kc(Xs(Yo[y]-1))T v>=0&&nr[v])kc(Wd,6))])T Xu Q y=Va[Xk(Xu)]X y>=0)kc(Xs(Yo[y]-1));}}}Yi jx(Uc&r,Q4 Ul=vw[Xk(n)],i=U9+1,j;if(i<N&&nr[Vd]&&Xk(2)Q v=Vd;j=i;i=Yo[Wd,7))]]+1 Wf{S v=Le(Xu&&Xk(6)J5)v=Va[Xk(Xu)Wb j=X3 T i==j||i==j+1)A Yi zb=Xk(2)U jh=Xk(2)?1:Xk(2)?1+Xk(5):zb?zd[F[j]]:zh[Wi]X i<j){W=zb?i:L 0,i-jh);Vw=zb?j:i;X2=(zb?V j+jh,N):j)-1 Wf{W=j;Vw=zb?V i-1,j+jh):L j+1,i-jh);X2=i-1 T Vw==W||Vw>X2)A z5(Xt;Ye}S eu(Ur,Y qv){c2(s,r)U ty=1024;S ds=0,yp=0;wv=s;bi=w;B jk=[&](){Z s.qE()-qa*Hx-(qf-1.)*Uw*qx;}C Q8=jk()C k4=zn;Z7<ty;++k E!(k&255)&&Z4>qv)Ys Y t=1.78/zp;t*=L.12,1.-Y(k)/ty);qt m X!jx(s,r,m)Wm zi=J9 C xu=Wc,qf)C j2=xu+k8[Kp&4095]*t;j2+=z7.jg(Xt X j2+zi*qa<=-.28*xg||!qk(Xt Wm d=H2,m,zi,0)X d==w.qr)M if(j2>d*qa E pl.m4(s,m,j2-qa*d))M ur(s,w,m,d)Wf{zn=t*va;za=k9 X!z3(s,w,m,j2,Us,za))M}++ds;H5 X!Hx)qp(s)C q=jk(J4 q>Q8){wv=s;bi=w;yp=ds;Q8=q;}}s=wv;w=bi;zn=k4;if(yp){H5;}Z!!yp;}}bj;Xi tz=.5;Xh c3(Z5,RNG&zg,Y qv,Y wz=Uf,Y mu0=Hp E wz>.5&&N>=50)jp(Uf/L Uf,jt+s.G));vh.x7();z7.x4()C vj=.12;X0 ew=0.11,t1=1,t2=0.982,CH=0.059,sn=.058;Yh c4=1,kd=4,ui=6;X0 c5=1.82,w1=.35,so=0.747;f0=2;gz=.6;Y qq=1./v7;jd=29000/(qq*100+Hq);Ue){xc[i]Yt Z0++j)jk[Vr=S(jd*(qq*sv(Hf-Hq*rv(Hf));}jd*=qx;X0 yf=0.874,mv=1.4,rho=.27,c6=.05;Y tu=-1;S uw P;Xb)uw[Vd]=Xs(i+1)U t3=8;Yh ex=256;b4=1.18;vu=1;g5=7;b5=5;if(N>=50)for(Y&d:y6 Wu u=(Vp(1048576)+.5)/1048576.;d=-log(-log(u));}y7=.82
;m0=.34;m1=.7;xg=Qa;k9=12;va=1.63;b7=30;m3=5;jr=.039;X0 c7=0.76,ey=1,bk=1.5;Yh me=8;y8=.30;vb=3;X0 ez=2.52;n0=m3;if(n0&&N>=50)zt()C qu=0;X0 sp=ez*1.875,dw=.018;Yh e0=7;uq=4;pk=6;ms=4;mt=hu;Z6<4096;Ux k8[i]=-log((i+.5)/4096.);gp=13;pd=4;mp=2;hu=6;mr=6;gq=1.5;yy=.06;gt=.05 J7 t4=N>=20,q1=wz>0.5;if(q1){Xu=qg.qj=0;Y2(zd,N,1);Y2(zh,N,1)Jp zk=0.001+38.0*V 0.01,X7)C T0=t4?zk*(q1?0.38:0.135):wz*kz(s,zg,1)C sq=t4?zk*0.055:T0*1e-4;Y zp=Uf/T0,su=Hp;long zs=Wz q3=Z4 X wz>.5)q3-=tz/(1-tz)*(qv-q3)C c8=Uf/L 1e-9,qv-q3);U2 long zr=0,q6=0;qb xz;qc e1;Y t5=Ym;S e2=0 Zg J B&jf:xw)e2+=S(jf Xa);J D qe=N<50?0u:(4*e2<N?6:13);Yh fq=15-c4;if(qe)mo(qe),us(s);F.reserve(N+16);Yi j3=Qi&&Uw<=qQ;if(j3){Y2(xz.zm,N,4);xz.x4(s);xz.zx=Kh Qc if(Ql||Wn!=Ua)xz.zx=Zo}Y p3=Uf;S zu=0;X0 e3=(Qi)?jy(s):Hp;Y qa=Hp,qf=Uf;B j4=[&](){j3=Zo if(!Wv)Z;B p=v6(F)X zl(p)&&x0(p)<=qQ)s.x4(p);Yu s=xp;Wv=0;U2}U p4=0,sw=0,e4=Wz v2=.625;Y wm=.385;constexpr Y sx=.92,t6=1.1,t7=.28;constexpr S bl=15;RNG yq(zg.s^0xd6b88aa9476ULL);O tl c9;RNG t8(zg.s^0xabb195c18ULL)Zg;;q6++E(q6&255)J5 Wu t=Z4;n5=1+vb+S(q6>>10)Jk*c8;qu=qz;k9=qz<.44?12:12;t3=qz<.42?10:11;mp=3+(qz<.45?-1:1)*1;if(Hy>=wm&&qz<.956&&!Qo){wm+=.25;vj=qz;vh.tw();cv(s,xz,qe);z2.x8();vh.x7();t5=-1e20;B t9=[](B jf Q ka P;Y2(ka,N,-1);Xb)if(jf[i]>=0)ka[jf[i]]=i;X1(ka,N,jf);};t9(uw);Z7<V bl,tv.at)Vo t9(tv.si[k])T Hy>=vj){vj=qz+.052;if(qz>=.12&&qz<.959)z7.jq(s,qz);Yu z7.zj=0.;us(s)T Hy>.12&&qz<.958&&!Qo){zr+=bj.eu(s,xz,yq,zp,Us,qv)T Hy>=w0&&!(q6&(vz-1)))Jv<L 1,256/vz);j++)zr+=sg(s,xz,zg,zp,Us)X Hy>=c9.q3&&qz<.982&&!(q6&(c9.en-1))&&c9.ep(s,xz,t8,zp,Us))++zr;if(Qi&&qz>=.08+xr.pw*.15)xr.jq(s)X Qi&&!Qo)vp.pz(s,qz)X Qi E!fo.n&&qz>=fo.qs){vh.tw();jp(X7);jw(Lo);vh.x7();}fo.nk(s,qz)T Qi&&qz>=v2&&qz<.975&&!W8){v2+=.085;qc b=xp;Y f=k2;fo.ut(b,qv,L 0,fo.n-960)J4 k2>f+Q7&&k2-s.qE()+qa*Wv>(qf-1)*(xp.q7-Uw)*qx){s=xp;s.Wh X j3){Wv=0;xz.x4(s);}}Xd N>=20&&Qo==0 E!q6||(q6&Xr==0)jm(s);ky(s)T qe E qz>=.03 E!(q6&4095))vh.cx(s)T Hg)j8(s,zg)X q1&&(q6&4095)J5 Wu f=s.qE()-qa*Wv;if(f>t5){e1=s;t5=f T(q6&(z2.x6?32767:Xr)J5 E z2.x6&&Xu==16 E!(p4%8))qg.qj=12+e4++%4;X5!(p4%2))qg.qj=6+sw++%6;Yu qg.qj=p4/2%6;}p4++;qg.nk(e1,t5);z2.x8();t5=Ym;}Xd(q6&511)J5 Ul=U7 q6>>8)%N);mj(s,u);mj(s,(u+1)%N);un(s,u);un(s,(u+1)%N);mm(u,qe);mm((u+1)%N,qe)T q1)qf=Uf+w1*e3*L Hp,Uf-qz/so);X5 mu0>Hp)qf=Uf+mu0*L Hp,Uf-1.2*qz)T j3 Wu u=qz/t2;if(u>=Uf)j4();Yu{if(q6&&!Wv)++zu;if(q6&&Hg){p3=Xz p3*exp(.10*(CH*.18-zu/32.0)),.04,4.0);zu=0 X!xz.zx&&(q6 Xw)J5)xz.nv(s);}qa=zk*.075*.25*p3*pow(2.0/.075,u*u);}Xd t4&&q6&&Hg Wu sz=(zr-zs)/8192.0;Y e5=qe&&q1?sn:0.01;Y vg=c5*(qe?1.2:Uf)*(q1?0.019:0.003)*pow(e5,qz*(1+ew*(1-qz))*t1)U p5=0;Xb Q&h=uw[Vd],v=Xs(i+1);p5+=h!=v;h=v Jp bg=N*(1-exp(-mv*vg*8192/N))C v1=p5/(bg+.02)X Qi){v1*=vp.uu;if(qz>=t7)v1*=t6*tv.pz(s,bl,bg,p5,vg,sx)T tu<0)tu=v1;tu+=(v1-tu)*rho;Y xx=Xz-c6*log(.025+yf*tu+(1-yf)*sz/(vg+1e-6)),-.06,.06);su=Xz su+xx,-1.8,Uf);zs=zr;}zp=Uf/(T0*pow(sq/T0,qz)*exp(su));}zn=va/zp;qt m;Y zq=-1;if(qe&&q6%ex==0 E!mz(Wo,zp,qf,j3?qa:0,zq))M}X5 qe&&(zg.s>>60)<(D)c4 E!((zg.s&7)?g3(Wo,kd,ui):ho(Wo,kd,ui)))M}X5 qe&&U7 zg.s>>60))<c4+fq E(S)(zg.s>>48&15)<t3 E!fan(Wo,zp,Us*V 10,Wv),zq))M}X5!gy(Wo))M}X5!jx(Wo,qe)Un d=Wc,qf)X j3){d+=z7.jg(Xt U k4=xz.zi(m)C xf=Jm;B fa=[&]Jb ym E Vy||qu<dw)Z;Y ux=xf*(ez+qu*qu*sp)X qu>=jr+.01&&d+ux<=ym&&U7 zg.s>>34)&15)<me E d+ux+bk*xg<=ym&&d+xf+1.78*xg<=ym)Z;B ja=[&]Yy E a<0
||b>=N)Z 0.;S Vf[b];Zj e=qd[x][y]W5 J1(e&Yx*Ui+(e Vi;}C rz=L{ja(W-1,Vw),ja(X2,W),ja(Vw-1,Uo)});ux=ey*ux+c7*rz T bh.cz(s,m,d,xf,qu,zp,qf,ym,d+ux>ym,xz,qa)&&qk(Xt){za=qu>=jr?k9:0;if(z3(s,xz,m,d+xf,Us,za)){H5;++zr X!Wv)U2}}}X d+xf+qa*k4<=0){fa(0);M}B fb=Xe x){Z d+xf<=qa*x;}U q8=xz.xu(s,m,k4,fb)X q8==qb::qr||fb(q8)E!Vy&&qu>=dw Q z0=F[W],z1=F[Vw]U pay=xz.zx?0:xz.qo[W]*xz.qw(z0,W+Uo-Vw)+xz.qo[Vw]*xz.qw(z1,W);fa(qa*(pay-k4));}M}if(pl.m4(s,m,d+xf-qa*q8))M if(!(Vy==2?uj(Xt:Vy?x5(Xt:qk(Xt)E!Vy&&S(zg.s>>50&15)<e0&&hv(s,m,xz,xf,Us,zg)){zr++X!Wv)U2}M Xd!Vy){Yi e6=Zo if(qu>=jr&&qu<=.953&&d<qa*q8){za=k9;e6=z3(s,xz,m,qa*q8,Us,za)T!e6)ur(s,xz,m,q8)Wf{zz(Xt;xz.jq(s,m,q8);}H5 Wf{if(d<0&&d+(Jm)<=0)Kb;}zr++X!Wv&&(d>0||j3||qf!=Uf)&&Uw<=qQ)U2}vh.tw();j4();U2 xl=0;}O Vh uy Jc;Xj j5=0;Ja dx Yy E a<0||b<0||a>=N||b>=N||!j5)Z Hp;Z V Uf,Y(uy[a][b])/j5);}LX Xh fc(Z5,Y qv){Yn>v3(N),uz(N);Yi j6=Kh Vn j6&&Z4<qv){j6=Zo Qp<N&&Z4<qv;a++)I jh=1;jh<=4;jh++)I dir=0;dir<2;dir++)I d=1;d<N;d++){qt m;Vy=0;if(dir==0){Jw=a+jh;X2=Vw+d-1 Wf{Vw=a;X2=a+jh-1;W=a-d T W<0||X2>=N||Vw>X2)Ys z5(Xt X Wc)>Q7&&xo(Xt){zz(Xt;j6=Kh}Xd Z4>=qv)Ys Ue Q fs=N,lp=-1;I v:xw[Vd])fs=V fs,X3)H u:kf[Vd])lp=L lp,U9);v3[i]=fs;uz[i]=lp;}Qp+2<N&&Z4<qv;++a Q x=Hw],cMax=V{Ua,hi[x],v3[a]-1})H c=a+2;c<=cMax;++c Q y=Kn]X lo[y]>a||uz[c]>=a)M qt m{};Vy=1;Jw=-1;X2=c;vs(Xt X Wc)>Q7&&jv(Xt){zz(Xt;j6=Kh Ys}}}}U2}Xh fp(qc&xm,Uv&vr){qc xn;xn.x4(vr);Yi fd=xm.q7>qQ?xn.q7<xm.q7:xn.q7<=qQ&&xn.qE()>xm.qE()+Q7;if(fd&&zl(vr)){xm=std::move(xn);qp(xm);}}HX AI VF sum8(Uy s){VF a[4];Z6<4;Ux a[i]=Yj(s[2*i],s[Jg{0,8,1,9,4,12,5,13})+Yj(s[2*i],s[Jg{2,10,3,11,6,14,7,15});Z6<2;Ux a[i]=Yj(a[2*i],a[Jg{0,1,8,9,4,5,12,13})+Yj(a[2*i],a[Jg{2,3,10,11,6,7,14,15})W5 Yj(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yj(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zw bn(R*o,Y8*t,Yh*ix,S n){Z6<n;i+=8)*Yl(o+i)=(VF)qy(t,*(Wt*)(ix+i));}AI VF vex(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yw(t+200.5f,VI)-200;VF r=(t-Yw(n,VF))*.693147181f;Z(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF vlg(VF x){VI i=(VI)x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;Z Yw((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI R hs(VF s){Z s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI R hm(VF s){R x=s[0]H i=1;i<8;Ux x=L x,s W7 W5 x;}Zv xv{R e7=50;Kk qH=511;Qj qT Xl Xl,qC Xl Xl,vk Xl,es Xl,el Xl,ft Xl,qP[512*Kj;R*al,*be,*g,*z8,*tm;Uz dy;S KS=0,K=0;Yp)S ra Xl,ca Xl C fe P,e8 P,xy=10,kb=1,zy P,r6 P,qO[Hu,qI[Hu,mu=1,ga=0,t0=Jq e9=0,qj P,k0=-1;Yn>in[Hu,ki[Hu;Zv Pair{S a,b;Uz f,h;};Zl<Pair>pr;Uz rb,rc;S ff[Hu;Zw fg(Yh*p){qO[0]=0 Xf)qO[Ve=qO[k]+qR[Ut];qI[N]=0;Yc=N;k--;)qI[k]=qI[Ve+jb[Ut]Wj bo(Y b){xy=b;Uu(qT,0,Xc qT);Y8 c=xy*.01,d=-Hq*xy/kb;Xb){Qj x Xl K0<512;j++)x[j]=-80;Kl x[j]=c*H3)-b;I Z0 j+=8)*Yl(qT[i]+j)=vex(*Yl(x+j))H j=N;j<512;j++)qT[Vr=0;qT[i][i]=0;}Z6<512;Ux Jv<512;j++)qC[j][i]=qT[Vr;nh=0 Wj bp(Y qn Wu u=100*qn;Kl fe[j]*=kb/u;kb=u Wj q3(Y qn){kb=100*qn;Z7<=N Vo in[k]V6,ki[k]V6 U5 in[Qn].Z3 j),ki[Ju+1].Z3 j);Yn>fr;K=0 Xf){V1)fr.Z3 Zt)H Up E fr.Xo)Zt=K++;Yu Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zm z=Zm(KS)*(N+1);dy.Xx 5*z+16,0);R*p=dy.Vj;p+=(-Q0)p/4)&7;al=p;be=al+z;g=be+z;z8=g+z;tm=z8+z;ff[0]Yt Zq ff[j+1]=ff[j]+(Ju-Qn+8)/8*8;rb.Xx ff[N]+8,0);rc=rb;pr.clear(Vu a++)I b:xw[a])if(hi[a]>=lo[b])pr.Z3{a,b,Uz((hi[a]-lo[a]+8)/8*8,1),Uz
((hi[b]-lo[b]+8)/8*8,1)});Y2(fe,N,0.);Y2(zy,N,1.);k0=-1;}R at(Jo,S j)Jd al[k*KS+Ug*be[k*KS+Ug Wj rd(){X0 u=mu*qx/kb;Xi pt[508],pq[508];pt[0]=pq[0]=0 Xf)pt[Ve=pt[k]+qO[k],pq[Ve=pq[k]+qI[Ve;fill(rc.Zy,rc.Qh,0.f)Hs jg=Xe j,J Uz&v){R*x=&rc[ff[j]]V4 Zr<v Xa;i J8 a;Zz&a,&v[i],J0;VF b;Zz&b,x+i,32);b+=a;Zz x+i,&b,32);}}Zg B&e:pr)jg(e.a,e.f),jg(e.b,e.h)U5{S l=Qn,h=Ju+1;r6[j]=u*(Je*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);e8[j]=fe[j];Y8*x=&rc[ff[j]];R*y=tm+Zt;Yc=l;k<h Vo y[k*KS]=x[k-l];}Qj a0 Xl,a1 Xl,a2 Xl;Y2(a0,512,-1e30f);Y2(a1,512,0.f);Y2(a2,512,0.f);ga=0 Xf){V1)a0[Ug=-1e30f,a1[Ug=a2[Zt]Yt Up)if(Ku>1e-3)a0[Ug=xy*(r6[j]+fe[j]),a1[Ug=xy*u*Je,a2[Ug=xy*u*qR[j]X k<=k0)M Y8 t=qO[k],q=qI[Ve;VF x=VF{}-1e30f,*b=Yl(z8+U0*m=Yl(tm+k*KS)Jh w=(Yl a0)[i]-(Yl a1)[i]*t-(Yl a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}R c=hm(x);ga+=c Jh y=b[i]-c;b[i]=vex(y<-e7?VF{}-e7:y);}}}Zw jf(S r){bn(qP+r*KS,qC[ra[r]],ca,K)Wj r7(S c){Qj t Xl;bn(t,qT[ca[c]],ra,K)H Vt++)qP[r*KS+c]=t[r]Jp gb(X0*l,Y*gr){++e9;Y z=ga;Yh n=K/8,s0=L k0,0)H Z0 j J8 x;Jy x[i]=j+i<N?R(xy*(l[j+i]-e8[j+i])):0.f;*Yl(el+j)=vex(x);}Uu(es,0,Xc es);Y2(ra,512,qH);Y2(ca,512,qH)U5 if(Qn<=s0&&Ju>=s0)es[Ug=el[j],Kq=Kr=j;I Vt++)jf(r);Yc=s0;k<N Vo{VF*H8*G=Yl(g+U0*b=Yl(z8+U0*e=Yl es,s{}X k>s0||k0<0 E k>s0)Um:in[k])es[Ug=el[j];Xq)G[i]=b[i]*e[i]T k==s0){Xq)s+=H0=k0<0?G[i]:(Yl vk)[i]Wf{V1)Lf+Zt*KS,0,K*4)H Up)Kq=j,jf(Zt);Uy qJ=Yl(al+(k-1)*KS)H Vt J8 v[8]={};Y8*m=qP+r*KS;Xq,m J8 p=qJ[i];v[0]+=*Yl m*p;v[1]+=V5+W9[2]+=V5+2*W9[3]+=V5+3*W9[4]+=V5+4*W9[5]+=V5+5*W9[6]+=V5+6*W9[7]+=V5+7*KS)*p;}s+=qS[r/8]=sum8(v)*G[r/8];}V1)Hj)H Up)Kr=j,r7(Zt);}R t=hs(s);z+=log(t);t=1/t;Xq)H0*=t;}I c=0;c<K;c++)be[(Ua)*KS+c]=ra[c]!=qH;Yc=Ua;k>s0;k--){Um:in[k])Hj)H j:ki[k])Kr=j,r7(Zt);Qj re Xl;VF*qS=Yl(be+(k-1)*KS),*x=Yl(be+U0*G=Yl(g+U0*y=Yl re,s{};Xq)y[i]=x[i]*G[i],H0=VF{}H Vt J8 b=y[r/8]X hs(b)J5)M VF c[8]H q=0;q<8;q++)c[q]=VF{}+b[q];Y8*m=qP+r*KS;Xq,m+=8)H0+=*Yl m*c[0]+V5+Kv[1]+V5+2*Kv[2]+V5+3*Kv[3]+V5+4*Kv[4]+V5+5*Kv[5]+V5+6*Kv[6]+V5+7*Kv[7];}Xq)s+=H0;R t=1/hs(s);Xq)H0*=t;Um:in[k])Lf+Zt*KS,0,K*4)H j:ki[k])Kq=j,jf(Zt);}Uu(ft,0,Xc ft)U5 gr[j]=Ku>1e-3?-Ku:0,z-=xy*(Ku>1e-3?Ku*l[j]:0);Yc=s0;k<=N;k++E k>s0)V1)gr[j]+=ft[Ug,ft[Ug=0;if(k==N)Ys VF*H8*b=Yl(be+U0*v=Yl ft,s{};Xq)s+=H0*b[i];R t=1/hs(s);Xq)b[i]*=t;if(k>k0)Xq)v[i]+=H0*b[i];}Z z/xy;}Kk qL=12;Y sH[qL]P,yH[qL]P,rH[qL]U nh=Wz ut(S fh,Y tol Wu gr P,d P,l2 P,g2 P,f=gb(fe,gr),gi=0;B rg=[&](X0*a,X0*b Wu s Yt Zq s+=a[j]*b[j]W5 s;}H it=0;;it++){gi Yt Zq gi+=fabs(gr[j]J4 gi<tol||it>=fh)Ys Y aa[qL]U m=V nh,qL);X1(gr,N,d)H t=1;t<=m;t J6 h=(nh-t)%qL;aa[h]=rg(sH[h],d)*rH[h]U5 d[j]-=aa[h]*yH[h][j]Jp c=.5/xy;if(m Q h=(nh-1)%qL;c=1/(rH[h]*rg(yH[h],yH[h]));}Kl d[j]*=c;Ht=m;t;t--Q h=(nh-t)%qL;Y b=rg(yH[h],d)*rH[h]U5 d[j]+=(aa[h]-b)*sH[h][j]Jp gd=rg(gr,d),mx Yt Zq mx=L mx,fabs(d[j])J4 gd<=0 E!nh)Ys nh=0;M}Y st=Jr 10/xy/mx),f2=Jq tr=0 Zg;tr<8;tr++,st*=.35){Kl l2[j]=fe[j]-st*d[j];f2=gb(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Ys}if(tr==8 E!nh)Ys nh=0;M}S h=nh%qL;Kl sH[h][j]=l2[j]-fe[j],yH[h][j]=g2[j]-gr[j]C sy=rg(sH[h],yH[h]J4 sy>Q7)rH[h]=1/sy,nh++;X1(l2,N,fe);X1(g2,N,gr);f=f2;}gb(fe,gr)W5 gi Wj fi(R kg){Ki c[Kj,d[Kj U5{R*x=&rb[ff[j]];Y8*a=al+Zt,*b=be+Zt;Yc=Qn;k<=Ju Vo x[k-Qn]=k>k0?a[k*KS]*b[k*KS]:0;}Hz&e:pr){Yh a=e.a,b=e.b;if(zy[b]<=1e-3)M Yh la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Y8 da=1-zy[a]X zy[a]<=1e-3){fill(e.h.Zy,e.h.Qh,1.f);M}R t=0,u=0,q=da,v=da;Y8*ma=&rb[ff[a]],*mb=&rb[ff[b]];Z7<=hb-lb
Vo t+=c[k]=mb[k]/e.h[k];Z7<=ha-la Vo q+=d[k]=ma[k]/e.f[k];Y8 ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yc=L ha,hb);k>=la;k--E k<=ha){R&f=e.f[k-la];f+=((ti>0?L 1e-4f,u*ti):1.f)-f)*kg T k>=lb&&k<=hb)u+=c[k-lb];}Yc=V la,lb);k<=hb;k++E k>=lb){R&f=e.h[k-lb];f+=((qi>0?L 1e-4f,v*qi):1.f)-f)*kg T k>=la&&k<=ha)v+=d[k-la];}}}Zw yr(Y kg){Xi o P,p P;Qj a1 Xl={},a2 Xl={}Xf){V1)a1[Ug=a2[Zt]Yt Up)a1[Ug=Je,a2[Ug=qR[j];o[k]=Ut=0;if(k<=k0)M VF x{},y{},*H8*qQ=Yl(be+k*KS)Jh w=H0*qQ[i];x+=w*(Yl a1)[i];y+=w*(Yl a2)[i];}Ut=hs(x);o[k]=hs(y)Jp t=k0<0?0:t0;Yc=k0+1;k<=N Vo{qO[k]+=(t-qO[k])*kg;if(k<N)t+=o[k];}t=0;Yc=Ua;k>k0;k--){t+=Ut;qI[k]+=(t-qI[k])*kg;}}Y dz(S qD,S fh,Y tol,R kg Wu e Yt r=0;r<=qD;r++){rd();e=ut(fh,tol)X r<qD)fi(kg),yr(.8);}Z e;}Hv Beam{Kw>Zv St{Zn b[WN];R v,gj,qf;S zs;};Y6 R NO=-1e30f;Qj nt Xl,Oc Xl,BT[64][256],LS[513*Kj U LK=0;D Wy P8[256][8];Y8*LP[513];Uz d3;R mb[513];Zl<Zl<D>>uw;Uz cs,z8;Zl<D>ci,bi,hk;Uz sk,p6;Zl<array<R,1>>dum;Y occ=.8;R eps=1e-4,wbe=1,rh=1;ll bq=0,ri=0,dups=0,rj=0,r8=Wz qm=-1,d4=0;Yn>d5,je;Y vl=-1;Y ve=0,rs=0,rw=1e-9;S xs=80,RR=1,RS=5;Y RQ=0;Zl<Wy>bu;Y RT=3,j3=.3,kg=.6;Uz rn,r9;Qj L1 Xl Xl,L2 Xl Xl;Zw x4(){ftz()H m=0;m<256;m J6 n=0;Jy if(m>>i&1)P8[m]Hc=i Zg;n<8;)P8[m]Hc=0;}}Zw v4(J xv&G,S xa){Yh KS=G.KS;rn.Xg(Zm(KS)*(N+2)+8);r9.Xg(rn Xa);Ki y[Kj,z[Kj U5{S l=L Qn,xa-1),h=Ju+1;if(l>=h)M R s=Jq n=0;Yc=h;k>l;k--E k<h)s+=G.at(k,j);R q=V 1.f,L 0.f,s));y[n]=L q,eps);z Hc=L 1-q,eps);}Z6<n;i J8 a;Zz&a,y+i,J0*R(occ);Zz y+i,&a,32);Zz&a,z+i,J0*R(occ);Zz z+i,&a,32);}Xq)rn[(h-i)*KS+G.Ug=y[i],r9[(h-i)*KS+G.Ug=z[i];}}Kw>OX Zw eu(xv&G,S qT){Yh K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K9.mu;uw.Xx N,{}J4 qT>9999){Hz*v:{&cs,&sk,&p6}Kx(10*qT)Zg B*v:{&ci,&hk}Kx(10*qT);}v4(G,0);{Y8 c=G.xy*.01,d=-Hq*G.xy/G.kb;Xb)Kl L2[j][i]=L1[Vr=c*H3)-R(G.xy);}Q9<Qk>>xt,nx;if(qT>9999)Hz*v:{&xt,&nx}Kx(5*qT);xt.Xx 1,Qk>{});R qf Yt Zq qf+=Je;xt[0].qf=qf;xt[0].zs=K;Yp)S ag[Kj,ca[Kj;Y2(ag,520,Ks);Y2(ca,520,Ks)C ja=.2,q4=30;R ro=0;Z6<512;Ux L1[Ks][i]=L2[Ks][i]=0;Y2(LS+K*LK,K,0.f)C t0=ve>0?Z4:0,d6=0;ll d7=bq;bu.Xx N+1,0)X xs)Yc=0,l=N;k+2<N Vo if(RQ>0?(Ua-k<=RQ*l&&l-(Ua-k)>=5)||l-(Ua-k)>=xs:(k+1)%xs==0)bu[k]=1,l=Ua-k;O Zn pm Xl[WN];Zn qL[WN];Yi pc Xl;Zv MQ{R sc;D id;};Zl<MQ>mq Xf){Um:G.ki[k])if(ag[G.Ug==j)ag[G.Lg r=G.Zt;ag[r]=j;Qj t Xl;bn(t,L2[j],ca,K)H c=0;c<K;c++)LS[c*LK+r]=t[c];}I Xn)qL[w]Yt j:G.ki[Ve)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Y8 Ts=G.qO[Ve;J Zm n=xt Xa;R fj=0;{S c=0 Qq<n;q+=1+n/64)fj+=xt[q].qf,c++;fj/=c T ve>0&&k>40&&!(k&7)&&bq>d7 Wu now=Z4,wx=(now-t0-d6)/(bq-d7),xq=ve-now;I i=k;i<N;Ux if(bu[i])xq-=rs/rw*(N-i-1);qT=V 45000.,L 3000.,xq/(N-k)/L wx,1e-9)));}R rp=0,br=0,dl Xl;Y8*be=G.be+k*G.KS,*Ha H Vt J6 j=ag[r];pc[r]=Zo if(j==Ks){nt[r]=NO;Oc[r]=dl[r]=0;M}R w=ly[r]-rh*R(G.xy*(G.fe[j]+G.r6[j]));dl[r]=ln[r]-w;rp+=w;Oc[r]=cc*qR[j];br=L br,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Je*Ts-R(qR[j])*Je+qR[j]*fj)H Xn)pm[r][w]Yt p:kf[j])if(hi[p]>=k E lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Kh Yu nt[r]=NO;}}I g=0;g<n32;g++){R*t=BT[g];t[0]Yt m=1;m<256;m J6 l=Vl(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z8.Xg(n);Y2(mb,K+1,NO);mq V6;ri+=n Qq<n;q++){K2[q];J D Wy*y=(J D Wy*)s.b;R K4,d Yt g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];R x=s.v+rp+((a+b)+(c+d))-cc*(s.gj-Ts)*s.qf,dp=fj-s.qf;Zn m Yt Xn)m|=qL[J2 __builtin_expect(m!=0,0)Q nn=0,r Yt Xn){Zn z=qL[J2 z)nn+=
__builtin_popcountll(z),r=w*64+V2(z);}z8[q]=NO;if(nn==1)mq.Z3{x+nt[r]+LS[s.zs*LK+r]+dp*Oc[r],D(q<<9|r)});M}z8[q]=x;x+=L 0.f,dp*br)X x>mb[s.zs])mb[s.zs]=x;}R Q8=NO,mk[513]H c=0;c<=K;c++E mb[c]<=NO)M VF x=VF{}+NO;Ho*nz=(Uy)nt;Lh+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q8=L Q8,mb[c]+mk[c]);}Hz&x:mq)Q8=L Q8,x.sc);X0 zy=qT/(1-ja);Zm xx=max<Zm>(1,n/min<Zm>(2000,max<Zm>(200,qT/16)));R bl=-1e20f;if(Q8<=-1e25f){qm=-1;Z;}B fk=[&]Q0 q,R th,R*os,D*oi)AL{K2[q];Y8 bs=z8[q],dp=fj-s.qf,tp=bs+L 0.f,dp*br);Y8*p=LP[s.zs]U o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uy)p+dp*((Uy)p)[1];VI sl=((Wt*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(J VX*)s.b;wd=Yj(bb,ix)Wf Jy wd[i]=((Yh*)s.b)[ix[i]]U m=wf((VI)(sc>th))&~wf(wd<<(31-(sl&31)));VB pb;Zz&pb,P8[m],8);VI pv=Yw(pb,VI);VF a=Yj(sc,pv);VI b=Yj(sl|S(q<<9),pv);Zz os+o,&a,32);Zz oi+o,&b,32);o+=__builtin_popcount(m);}Z o;}H att=0;;att++,q4*=2){Y8 wn=n*20<zy||att>4?-1e20f:Q8-q4;d3.Xg(Zm(K+1)*(K+16)*3+64);R*lp=d3.Vj;lp+=(-Q0)lp/4)&7;I c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Y8 w8=wn-mb[c];Zv E2{R k;S r;}e[Kj U m=0;Ho*nz=(Uy)nt;if(mk[c]>w8)Lh+nz[i]H z=wf((VI)(y>L w8,-1e25f)));z;z&=z-1 Q r=Vl(z);e[m++]={y[r],i*8+r};}Xd m>24)sort(e,e+m,[](J E2&a,J E2&b){Z a.k>b.k;});Yu I a=1;a<m;a++){E2 x=e[a]U b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Qp<m;a+=8,lp+=24)Jy{Yi u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jy lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 T n*20<zy){q4=60;Ys}p6 V6;Ki os[1024];O D oi[1024]V4 q=xx/2;q<n;q+=xx E z8[q]<=NO Wm m=fk(q,wn,os,oi);Z6<m;Ux p6.Z3 os W7;}for(Zm q=xx/2;q<mq Xa;q+=xx)if(mq[q].sc>wn)p6.Z3 mq[q].sc);Zm rk=zy/xx;if(p6 Xa>rk+1){Qs+rk,Vv;bl=p6[rk];q4=L 4.,1.3*(Q8-bl)+1);Ys}if(wn<=-1e19f){q4=60;Ys}}J Zm cap=2*Zm(zy)+64*(K+16)+1024;if(cs Xa<cap)cs.Xg(cap),ci.Xg(cap);Zm nc=0;B ys=[&]Q0 to){p6.Xx cs.Zy,cs.Zy+nc);Qs+to,Vv;bl=p6[to];Zm m=0 V4 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bl;}nc=m;}Qq<n;q++E z8[q]>NO)nc+=fk(q,bl,&cs[nc],&ci[nc]J4 Ke);}Hz&x:mq)if(x.sc>bl){cs[nc]=x.sc;ci[nc++]=x.id;if(Ke)T nc>1.25*zy+64)ys(zy);rj+=nc X!nc){qm=-1;Z Qf lg=8;Vn(1u<<lg)<nc*2)lg++;bi.Xx 1u<<lg,0);nx.Xg(nc);hk.Xg(nc);sk.Xg(nc);D m=0;Y8 ff=ro;R mx=NO V4 c=0;c<nc;c++){J D id=ci[c],r=id&511;K2[id>>9];Yh j=ag[r]X pc[r]){Zn z Yt Xn)z|=pm[r][J2 z)M}Qk>&t=nx[m]H Xn)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];O J Zn mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,J3,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zn h=r*0xFF51AFD7ED558CCDull;I Xn)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=J3;D x=h>>(64-lg),tg=h&255;Y8 v=s.v+LS[s.zs*LK+r]-cc*Je*s.gj-ff;S at=-1 Zg;bi[x];x=(x+1)&((1u<<lg)-1)E(bi[x]&255)!=tg)M D i=(bi[x]>>8)-1;J Qk>&o=nx[i];Yi e=o.zs==S(r)H Xn)e&=o.b[w]==t.b[w]X e){at=i;Ys}Xd at>=0){dups++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=L mx,v);M}t.v=v;t.gj=s.gj+qR[j];t.qf=s.qf-Je;t.zs=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=L mx,v);bi[x]=++m<<8|tg T!m){qm=-1;Z;}ja=.7*ja+.3*V.75,1-Y(m)/nc)X m>1.1*qT+64){p6.Xx sk.Zy,sk.Zy+m);Qs+qT,Vv;R c=p6[qT];D o=0 Zg D Zr<m;Ux if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bq+=m;nx.Xg(m);uw[k].Xx hk.Zy,hk.Zy+m);ro=mx;xt.Uj(nx)H j:G.ki[k])if(ca[G.Ug==j)ca[G.Lg c=G.Zt;ca[c]=j;bn(LS+c*LK,L1[j],ag,K)T bu[k]Wu a=Z4;bt<WN>(G,k,xt);a=Z4-a;d6+=a;rs+=a;rw+=N-k-1;}}gc<WN>(xt);}Kw>Zw bt(xv&G,Jo,Zl<Qk>>&xt){Yh K=G.K;K9.mu,Ts=G.qO[Ve
;Y8*Ha,*be=G.be+k*G.KS;Ki dl Xl U rq Xl;Y2(rq,512,-1)U5 if(Qn<=k&&Ju>k)rq[G.Ug=j;I Vt++)dl[r]=rq[r]<0?0:ln[r]-ly[r]+rh*R(G.xy*(G.fe[rq[r]]+G.r6[rq[r]]));Uz sc(xt Xa);R Q8=NO Qq<xt Xa;q++Ko&s=xt[q];R x=s.v-cc*(s.gj-Ts)*s.qf+wbe*log(be[s.zs]+1e-30f)H e=Hk=s.b[e];b;b&=b-1)x+=dl[e*64+V2(b)];sc[q]=x;Q8=L Q8,x)Jp hc=0;Ki ft Xl;Uu(ft,0,Xc ft);Uu(G.vk,0,Xc G.vk);G.t0=0 Qq<xt Xa;q++Wu w=j3*(sc[q]-Q8)X w<-12)M w=exp(w)Hs&s=xt[q];hc+=w;G.vk[s.zs]+=w;G.t0+=w*s.gj;I e=Hk=s.b[e];b;b&=b-1)ft[e*64+V2(b)]+=w;}I Vt++)G.vk[r]/=hc;G.t0/=hc;Y2(G.zy,N,1.)U5 if(Ju<=k)G.Ku=0;X5 Qn<=k)G.Ku=L 0.,1-ft[G.Ug/hc);G.k0=k;G.nh=Wz dt=G.t0-G.qO[Ve H m=k+1;m<=N;m++)G.qO[m]+=dt*Y(N-m)/(N-k-1.);G.dz(RR,RS,RT,kg);v4(G,k+1);}Kw>Zw gc(Zl<Qk>>&xt){Yn>id(xt Xa)V4 Zr<id Xa;Ux id[i]=i;S kp=min<S>(id Xa,60);X6(id.Zy,id.Zy+kp-1,id.Qh,[&]Yv{Z xt[a].v>xt[b].v;});qm=vl=-1;I q=0;q<kp;q++){Yn>r(N);D c=id[q];Yc=N;k--;){D x=uw[k][c];r[k]=x&511;c=x>>9 Jp g=0,e=0,t=0,co=jo Xf E k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*jb[r[k]];t+=qR[r[k]]Jp f=(jt+g)/(jt+100.*(Ua))*100*exp(-co*qx-Hq*e)X f>vl)vl=f,je=r,d4=g;if(co<=qQ&&f>qm)qm=f,d5=r;}}Zw go(xv&G,S qT){G.K<=128?eu<2>(G,qT):G.K<=256?eu<4>(G,qT):eu<8>(G,qT);}};Xi KMX=.3;O xv gd;O Beam bm;Wr rt(qc&xt,Y ve Wu warm=tz;tz=0;Yn>p(N);Xb)p[i]=i;sort(p.Zy,p.Qh,[]Yy Q x=lo[a]+hi[a],y=lo[b]+hi[b]W5 x<y||(x==y&&a<b);});gd.q3(1/(jt+88.*(Ua))J4 gd.K>(gd.pr.Xo?KMX+.2:KMX)*N)A bm.x4();gd.fg(p.Vj)C Q8=-1;H4<6;z9++E z9){gd.fg(bm.je.Vj);gd.k0=-1;Y2(gd.zy,N,1.);gd.bp(1/(jt+bm.d4));}gd.bo(20);gd.dz(z9?3:6,12,8,.6);bm.ve=z9?ve:0;I w=z9?30000:100;;w*=10){bm.go(gd,w)X!bm.je.Xo||w>3000)Ys}if(bm.je.Xo)Ys if(bm.qm>Q8){Q8=bm.qm;xt.x4(bm.d5);qp(xt)T(z9&&Q8>0)||Z4>ve)Ys if(bm.qm<0)gd.mu*=1.5;}bm.uw V6 X Q8>0)tz=warm;Z Q8>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X0 TL=atof(envs("ROUTE_TL","4.75"));RNG zg(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fu();N U3;L0=ze();qQ=ze();Qv.Xg(N);qR.Xg(N);jb.Xg(N);d8.Xg(N);jt=0;Xb){Qv[i]=w2();qR[i]=ze();jb[i]=ze();d8[i]=ze();jt+=Qv[i];jo+=jb[i]*L0+qR[i]*d8[i];}SR.Xx(Zm)N*N,0)Kf=V vq(),100000u)Kf|=V vq(),1000u)<<17;S qP U3;xw.Xx N,{});kf.Xx N,{})H e=0;e<qP;e++Ul U3-1,v U3-1;xw[u].Z3 v);kf[v].Z3 u);}lo.Xg(N);hi.Xg(N);Xb){lo[i]U3-1;hi[i]U3-1;}qB=jt+100.0*(Ua);qx=Uf/Jb)qQ;j7();Xb)yu[i]={S(qR W7,Qz}C wo Yt a=0;a<N;a++Wu m Yt b=0;b<N;b++)m=L m,sv(Hb);wo+=m;}v7=L Uf,jt+0.7*wo)Kg W0)Km=(Jl);gm=.15;u8();jp(Uf/v7);z6();Yn>gk=ku([](S,Ky u3(v);}J4 gk.Xo||!zl(gk)){Zl<Wy>nw(N,0);gk V6;fv(nw,0,&gk)T!zl(gk))Z 1;qc xt;xt.x4(gk);qp(xt)X N>=2 E N>=12&&!rt(xt,TL*.5))for(;xt.q7>qQ&&Z4<TL*.9;){qc a=xt;ul(a,zg,V TL*.96,Z4+TL*.065)J4 a.q7<xt.q7)xt=a;}{S vm=0;Ue)vm+=hi[i]-lo[i];z2.x6=vm>.26*N*N&&qP<2*N;Y vf=N>=150&&vm>.22*N*N&&qP<3*N?.95:.95;c3(xt,zg,TL*(N<50?.962:vf),.7);xt=W8?xt:xp;if(N>=50&&!W8 Wu tm=Z4 X fo.n)fo.ut(xt,V TL*.985,tm+TL*0.05));}}qc s=W8?xt:xp;fc(s,TL*0.994)X!W8&&Z4<TL){s=xp;fc(s,TL);}}Uv&ki=(!W8&&zl(xp.p)&&x0(xp.p)<=qQ)?xp.p:xt.p;string re Xf){re+=to_string(ki[z4?Ua-k:k]+1);re+=k+1<N?' ':'\n';}fputs(re.c_str(),stdout)W5 0;}
