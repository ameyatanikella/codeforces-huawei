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
AI VI qu(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI fz(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned m6(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool ng(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
static double FT=0;static double elapsed(){return FT+=0.0004;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}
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
#define J [505]
#define Zt qj[j]
#define W auto
#define Z s.p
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
#define Z7 F Zr
#define Z8 F k=0;k
#define Q ){S
#define Ya T Z4,T qx&m
#define Yb Z4,T qx&m
#define Yc T Z4
#define Yd F k
#define Ye U true;
#define Yf S a=m.a,b=m.b,c
#define Yg __builtin_shuffle
#define Yh s.PO
#define P ;F
#define Yj -numeric_limits<Y>::infinity()
#define Yk (VF*)
#define Yl s.PP
#define Ym s.q4
#define E ){if(
#define Yo T S
#define Yp Zl<S
#define Yq else
#define Yr __builtin_convertvector
#define Ys alignas(32
#define Yt =0;F
#define Yu 524287)
#define Yv a=m.a,b=m.b,c
#define Yw (S a,S b)
#define Yx sizeof
#define Yy ;fill_n
#define C ;}if(
#define Y0 (S a,S b
#define Y1 M Z0
#define I min(
#define R ;S
#define Y4 .size()
#define V max(
#define Y6 M constexpr
#define Y7 [&](S
#define Y8 Z7<N;i++
#define Y9 break
#define Xa resize
#define Xb M Y
#define Xc elapsed()
#define Xd r.qh
#define Xe M S
#define Xf T L
#define Xg ;Z8<N;k++
#define Xh w=0;w<WN;w++
#define Xi M Zz
#define Xj Z[k]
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
#define Xu int16_t
#define Xv second
#define Xw Y z2,Y qf,Y
#define Xx &65535
#define Xy >>19)*.000002
#define Xz Yq if(
#define X0 >>17)
#define X1 copy_n
#define X2 nth_element
#define X3 short
#define X4 T Y
#define X5 qg.qr[u]
#define X6 Ym[v]
#define X7 while(
#define X8 IN[IP]
#define X9 m.c
#define Va k+1]
#define Vb s,m)
#define Vc x=Z[a],y=Z
#define Vd Yx(S)
#define Ve *s.qn-0.002*rv
#define Vf data()
#define Vg m.a
#define Vh Z[i
#define Vi s.zo
#define Vj (S)
#define Vk v=0;v<N;
#define Vl template
#define Vm zj.qh
#define Vn >>19)
#define Vo u][v]
#define Vp i][j]
#define Vq Y7 i,S j
#define Vr r=0;r<K;r
#define Vs )P a=0;a<N;
#define Vt p6.end(),greater<L>())
#define Vu zj.qr()
#define Vv ;k++)
#define Vw F j:vp[k]
#define Vx __builtin_ctzll
#define Vy Y1 Z5
#define Vz *Yk(m
#define V0 >>32)
#define V1 Zg Zn
#define V2 F j
#define V3 m.dC
#define V4 m.b
#define V5 Yc,RNG
#define V6 m.xg
#define V7 qb::qt
#define V8 Yd=a;k
#define V9 {0,1,2,3,4,5,6
#define Ua Zt]
#define Ub qr()
#define Uc )B S
#define Ud swap
#define Ue Q u
#define Uf N-1
#define Ug X9+1
#define Uh p[k]
#define Ui .clear()
#define Uj j:in[k]
#define Uk X7 X8>='0'&&X8<='9'
#define Ul Z4,qb&w,RNG&r,Xw qa
#define Um Gi+=m.v7;s.Ei+=m.v8
#define Un 1.0
#define Uo __builtin_ctz
#define Up qf,qa
#define Uq s.zb+=V3;s.Um;s.kz(
#define Ur .001+38*I.01,s.qn)
#define Us memset
#define Ut ;U
#define Uu T VF*
#define Uv Zl<L>
#define Uw k*KS),
#define Ux i++)
#define Uy qp(s);
#define Uz S((
#define U0 hi[v]
#define U1 v:xt[u]
#define U2 Z7<N;++i
#define U3 ]X v<0)O
#define U4 u9[v][Xd(I nr[v]
#define U5 )B Y
#define U6 ;}Yq
#define U7 lo[v]
#define U8 ze(0,Uf)
#define U9 T Yp>
#define Wa s.zb
#define Wb hi[u]
#define Wc s.qn*.001
#define Wd kc(s,m,1,qf)
#define We x=Z[p1],y=Z[p2
#define Wf M Z5
#define Wg O S
#define Wh T VI
#define Wi P Zq
#define Wj KS)
#define Wk xs.qy
#define Wl Ym[u]
#define Wm Yh[b]-Yh[a]
#define Wn Yl[b]-Yl[a]
#define Wo T Zj qQ=0x1FFFFu;m.v7=Uz n1&qQ
#define Wp char
#define Wq ){Y
#define Wr 0;Y
#define Ws ;}Zz
#define Wt =Vj zd()
#define Wu pe[x]+vq[y]
#define Wv (k+1)*G.KS]
#define Ww Up,q6-1)){ki.y8
#define Wx Yw{U(a<0||b<0)
#define Wy -Yh
#define Wz >>16
#define W0 (VI)
#define W1 first
#define W2 F Z3
#define W3 -Yl
#define W4 ;memmove
#define W5 ;}S
#define W6 end()
#define W7 qz&&qe
#define W8 Ys)L
#define W9 St<WN
#define Qa lo[u]
#define Qb F t=0
#define Qc [i])
#define Qd lo[j]
#define Qe V2=0;j
#define Qf s,zj,m
#define Qg V1 q=0;q
#define Qh Q p1=Vg,p2=X9
#define Qi X2(p6.Zy,p6.Zy
#define Qj Q Yv=m.j,d=Ug
#define Qk Y)Gi*0.001;qH=(Y)Ei*0.001
#define Ql X0)-Uz o1 X0+(o2 X0+(o3 X0
#define Qm v8+=Uz t X0+(z X0)-Uz l X0
#define Qn S(x6 Qc,Xu(lo Qc,Xu(hi Qc
#define Qo }}if(
#define Qp ph[Xd(z9)]
#define Qq V 0.,pw.xp-tk)-tj-1.e-12
#define Qr (Zn
#define Qs (Zj)
#define Qt qx&m
#define Qu m.v8
#define Qw (IN[IP++]-
#define Qx Vq E i<0||j==N)U 0.;S
#define Qy top
#define Qz M Zl
#define Q0 Y1 Y
#define Q1 (Y
#define Q2 J J
#define Q3 ++Q
#define Q4 T{U
#define Q5 u,v)
#define Q6 x6[j]
#define Q7 2*i+1],VI
#define Q8 zl>=0?zl:k9[Vu&4095]/z2
#define Q9 )X
#define Ja 1ULL<<
#define Jb S k
#define Jc 0;S
#define Jd I 1.,
#define Je w.q0
#define Jf );Qu=Uz n1 X0+(n2 X0+(n3
#define Jg Vv if(k
#define Jh hi[j]
#define Ji w.xd(s
#define Jj jc.p.Xm
#define Jk Z7<8;Ux
#define Jl Wj*p;v
#define Jm y==x||y==x+1
#define Jn Z7<K/8;Ux{VF
#define Jo w]&~s.b[w]X
#define Jp 0xD6E8FEB86659FD93ull
#define Jq ==0
#define Jr 32)
#define Js ;}Y
#define Jt ;T Z5
#define Ju +=8){VF
#define Jv w.zg(m)
#define Jw s.ze(Vg,X9);
#define Jx SR[Qr)a*N+b]
#define Jy Ya Q Yv=X9,d6=b-a,d7
#define Jz v7+=Uz t&Xl+(z&Xl)-Uz
#define J0 nc>2*Zn(zt)+256)yq(zt
#define J1 ;W
#define J2 Y1 Zz
#define J3 Y6 S
#define J4 Vl<class
#define J5 ){W
#define J6 r.Ub
#define J7 qf*qv
#define J8 ra[Ua
#define J9 ca[Ua
#define Ka xo::qH
#define Kb 1]:N
#define Kc zt[j]
#define Kd Vl<S WN
#define Ke )v->reserve
#define Kf S v){U
#define Kg Y qf,Y qa
#define Kh Z8<N;++k
#define Ki ui+(b-a)
#define Kj T W9>&s=ja
#define Kk w=0;w<qS;w++
#define Kl a=0,b=0,c=0
#define Km O V6=2;Vg=a;V4=b;X9
#define Kn 56&15)<pg&&na)u=xx[(
#define Ko &](VI q)AL{VI x=qu(qK
#define Kp Ut(Wu-(q&Yu*Xq+(q Xy
#define Kq Xf cc=G.xr*qv/G.kf*G
#define Kr ly=&ew[Wv,*ln=&re[Wv
#define Ks 520]
#define Kt a,b)
#define Ku [n++]
#define Kv jf[u]
#define Kw Vh-1]
#define Kx i,j)
#define Ky (q5&8191)Jq
#define Kz ++z6){U2 Wq qk=-1e6
#define K0 if(J9==j)J9=qH,rc(Zt
#define K1 0;e<WN;e++)for(Zm b
#define K2 v=0;Uk)v=v*10+Qw'0'
#define K3 Uz o1&qQ)+(o2&qQ)+(o3
#define K4 Jz l&Xl+(h&Xl);m.Qm
#define K5 v;Zw&v,p,Yx v)Ut v;
#define K6 v=k7[u][Xd(Jr]Xx;if
#define K7 L(sv(Kx)+d*L(rv(Kx
#define K8 Qx x=Vh],y=Z[j];D
#define K9 i,Jr;a=h6(a)*L(occ
#define Ha Uu l=(Uu)(LS+c*LK),
#define Hb 0.0
#define Hc .002
#define Hd copy
#define He 506]
#define Hf };Zx
#define Hg Z[c
#define Hh w.qy
#define Hi for(W
#define Hj &&Xp>=4
#define Hk A[i]
#define Hl pair<S,S
#define Hm F z6=0;z6
#define Hn vd.x4(s)
#define Ho Z4,qb&w,T
#define Hp A=Yk(al+Uw
#define Hq *qv,-0.5*zz,2.0*zz
#define Hr i=Uf;i>=0;i--Ue=p7
#define Hs if(J8==j)J8=qH,Us(qQ
#define Ht Ua=Ka;V2:G.in[k]Q
#define Hu Z7<n8;Ux{VF y=l[i]
#define Hv [i]-pe[j]:qo[Vp-vq
#define Hw ;Zj l=sr(x,v),h=sr
#define Hx sr(y,v);m.K4+(h X0
#define Hy s);zy();mj(qe);zp(
Zx RNG{Zm s;explicit RNG(Zm x):s(x?x:88172645463325252ULL){}Zm Ub{s^=s<<13;s^=s>>7;s^=s<<17;U s Js uni(){U(Ub>>11)*(Un/9007199254740992.0)W5 qh(S n){U Vj(((Ub V0*(Zm)Qs n)V0;}};M T Wp*envs(T Wp*k,T Wp*d){T Wp*v=getenv(k)Ut v?v:d;}Qz<Wp>IN;M Zn IP=0;Xi fm(){IN.Xa(1<<22);Zn j7=0 Zg;;E j7==IN Y4)IN.Xa(IN Y4*2);Zn r=fread(IN.Vf+j7,1,IN Y4-j7,stdin)X r==0)Y9;j7+=r;}IN.Xa(j7);IN.Z1 0);}Xi ux(){X7 X8&&(X8==' '||X8=='\n'||X8=='\r'||X8=='\t'||X8=='\v'||X8=='\f'))IP++;}M ll zd(){ux();ll K2)Ut v;}Xb w1(){ux()H K2)X X8=='.'){IP++H f=0.1;Uk){v+=Qw'0')*f;f*=0.1;}}U v;}Xe N;M ll L0,qP;Qz<Y>Qv;Qz<ll>qR,x6,dx;Qz<Zj>SR;Qz<Yp>>xt,kr;M Yp>lo,hi;Xb jq,qA;Y1 Zj sr Wx?0u:Jx;}Q0 sv Wx?Hb:Q1)(Jx&0x1FFFFu)*0.001;}Q0 rv Wx?Hb:Q1)(Jx X0*0.001;}Q0 wn(Y G){U qA==0?Hb:log(V jq+G,1e-12));}Xb qv=Un;Q0 wo(Y G,Y qn,Y dG E qA==0)U Hb;if(qn>Un||jq+G+dG<Un)U wn(G+dG)-wn(G)H x=dG*qn;if(x>=0.05||x<=-0.05)U wn(G+dG)-wn(G)Ut x*(Un-x*(0.5-x*(Un/3.0-x*0.25)));}Q0 dy(Y z Wq zc=z>-20.0?z:-20.0;zc=zc<Hb?zc:Hb;int32_t w2=(int32_t)(12102203.0f*(L)zc+1064986823.0f);L r;Zw&r,&w2,Yx r)H v=z>-20.0?Q1)r:Hb;U z>=Hb?Un:v;}Wf xu;M ll jj;M ll jr(U9&p){ll sg=0,c=jj;F a:p){c+=x6[a]*sg;sg+=qR[a];}U c;}Xi yr(U9&p,ll&Gi,ll&Ei){Gi=Ei=0;Z8+1<N Vv{Zj v=SR[Qr)Uh*N+p[Va];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xi dz(U9&p,Y&G,Y&qH){ll Gi,Ei;yr(p,Gi,Ei);G=(Qk;}Xb d3(U9&p Wq G,qH;dz(p,G,qH)Ut wn(G)-Q1)jr(p)/Q1)qP-0.002*qH;}Wf zx(U9&p E(S)p Y4!=N)O Yp>q4(N,-1)Xg E Uh<0||Uh>=N||q4[Uh]!=-1)O q4[Uh]=k;}W2{if(q4[u]<Qa||q4[u]>Wb)O F U1)if(q4[u]>=q4[v])O}Ye}Zx rh{S o,p;Xu e,l;};M rh ys J;M Yp>p7;Xe ks=0;Qz<Zm>kt,kk;Vy w3 Yw{U(kt[Qr)a*ks+(b>>6)]>>(b&63))&1ULL;}Vy w4 Yw{T Zm*da=&kk[Qr)a*ks],*ab=&kt[Qr)b*ks]P w=0;w<ks;++w)if(da[w]&ab[w])Ye O}Vy p8 Yw{U a!=b&&!w3(Kt&&V lo[a]+1,lo[b])<=I hi[a]+1,hi[b])&&!w4(Kt;}CW Xi j8(){Yp>ku(N,0)P Z3 F U1)ku[v]++;p7 Ui;Yp>st;W2 if(!ku[u])st.Z1 u);X7!st.Xm Ue=st.back();st.pop_back();p7.Z1 u)P U1)if(--ku[v]Jq)st.Z1 v)W5 qS=(N+63)/64;ks=qS;Zl<Zm>w5(Qr)N*qS,0),c3(Qr)N*qS,0)P Hr[i]P U1){w5[Qr)u*qS+v/64]|=Ja(v%64)P Kk)w5[Qr)u*qS+w]|=w5[Qr)v*qS+w];}}Y8 Q v=p7[i]P u:kr[v]){c3[Qr)v*qS+u/64]|=Ja(u%64)P Kk)c3[Qr)v*qS+w]|=c3[Qr)u*qS+w];}}kt=c3;kk=w5;W yt=[&](T Zl<Zm>&bs,S u){Yp>vp;F Kk){Zm x=bs[Qr)u*qS+w];X7 x Q b=Vx(x);vp.Z1 w*64+b);x&=x-1;}}U vp;}P round=0;round<4;round++){Z5 js=Zo F Hr[i];Yp>d=yt(w5,u)X d.Xm)B Yp>hs;F v:d)hs.Z1 U0);sort(hs.Zy,hs.W6)R qk=Wb V1 k=0;k<hs Y4 Vv qk=I qk,hs[k]-Vj(k+1)Q9 qk<Wb){Wb=qk;js=true;}}Y8 Q v=p7[i];Yp>a=yt(c3,v)X a.Xm)B Yp>ls;F u:a)ls.Z1 Qa);sort(ls.rbegin(),ls.rend())R qk=U7 V1 k=0;k<ls Y4 Vv qk=V qk,ls[k]+Vj(k+1)Q9 qk>U7){U7=qk;js=true;Qo!js)Y9;}}Wf fn(T Zl<Wp>&kv,S q8,Yp>*vp=nullptr){Yp>ku(N,0)P Z3 if(!kv[u])F U1)ku[v]++;Zl<Yp>>uy(N+1);priority_queue<Hl>,Zl<Hl>>,greater<Hl>>>p9;W yu=Y7 v,Jb E U7<=k)p9.push({U0,v});Yq uy[U7].Z1 v);}P Z3 if(!kv[u]&&ku[u]Jq)yu(u,q8);Yd=q8;k<N Vv{F v:uy[k])p9.push({U0,v});uy[k]Ui X p9.Xm)O W[h,v]=p9.Qy();p9.pop(Q9 h<k)O if(vp)vp->Z1 v)P w:xt[v])if(--ku[w]Jq)yu(w,k+1);}Ye}J4 w6,class d4>M Yp>v4(w6 kw,d4 d5){Yp>kx(N),bl(N),vt;Zl<Wp>kv(N)P Vk++v){kx[v]=kr[v]Y4;++bl[U0];}Kh Q qm=0,w7=k Zg;w7<N;++w7){qm+=bl[w7]X qm>=w7-k+1)Y9 W5 qk=-1,zn=k?vt.back():-1;Y zk=Yj P Vk++v E kv[v]||kx[v]||U7>k||U0>w7||U0<k U5 x=kw(zn,v)X x>zk){qk=v;zk=x;Qo qk<0)U{};vt.Z1 qk);kv[qk]=1;--bl[hi[qk]]P v:xt[qk])--kx[v];d5(qk);}U vt;}M Yp>ky(T function<Y(S,S)>&kw){U v4(kw,[]Vj
{});}M Yp>v5(U9&fo){Yp>ua(N)Xg)ua[fo[k]]=k;U ky(Y7,Kf-Q1)ua[v];});}Xb v6=Un;Q0 si Yw{U sv(Kt-0.002*v6*rv(Kt;}Xb uz(Kf qR[v]Jq?1e18:Q1)x6[v]/Q1)qR[v];}HX M Zj qd Q2;Zx ri{S v;ri(ll x=0):v(S(x)){}operator ll()Q4 v;}Hf qc{Yp>p,q4;ri PO[Ks,PP[Ks;Zj zo Xn={};ll zb=0,Gi=0,Ei=Wr G=0,qH=0,qn=Un;Zz kz(){G=(Qk;qn=(jq+G>=Un)?(Un/(jq+G)):2.0 Ws xv(U9&rj){p=rj;q4.Xs N,0);U8;zb=jr(p);yr(p,Gi,Ei);kz()Ws ze(S a,S c){V8<=c Vv{q4[Uh]=k;PO[Va=PO[k]+qR[Uh];PP[Va=PP[k]+x6[Uh];}Yd=V a-1,0);k<=c Vv u0(k)Ws u0(Jb Ue=Uh;zo[u]=k+1<N?qd[u][p[Va]:0 Js qD()Q4 wn(G)-Q1)zb*qv-0.002*qH W5 at(Jb)Q4(k<0||k>=N)?-1:Uh;}Hf qx{S xg=0,Kl,v7=0,v8=0,j=0;ll dC=0;};J2 xh(Yc,Qt Q Yv=X9;S pa=Xo(a-1),x1=Z[a],xb=Z[b-1],y1=Z[b],yc=Hg],nc=Xo(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wo)+(n2&qQ)+(n3&qQ))-K3&qQ)Jf Ql);ll OA=Wm,PA=Wn,OB=Yh[c+1]Wy[b],PB=Yl[c+1]W3[b];V3=OB*PA-OA*PB;}Vy ql(Jy=c-b+1;if(d6<=d7){V8<b Vv F y:xt[Xj]Q q=Ym[y]X q>=b&&q<=c)O}}Yq{Yd=b;k<=c Vv F x:kr[Xj]Q q=Ym[x]X q>=a&&q<b)O}}Ye}Vy vr(Jy=c-b+1;V8<b Jg+d7>hi[Xj])O Yd=b;k<=c Jg-d6<lo[Xj])O U ql(Vb;}J2 u1(Yb Q*p=Z.Vf+Vg,x=V4-Vg,y=Ug-V4,t J X x<y){Zw t,p,Vd*x)W4(p,p+x,Vd*y);Zw p+y,t,Vd*x)U6{Zw t,p+x,Vd*y)W4(p+y,p,Vd*x);Zw p,t,Vd*y);}Jw}J2 wp(Yc,Qt Qh;S We],a=Xo(p1-1),b=Z[p1+1],c=Z[p2-1],d=Xo(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wo)+(n2&qQ)+(n3&qQ)+(n4&qQ))-K3&qQ)+(o4&qQ)Jf X0+(n4 Ql+(o4 X0);ll OM=Yh[p2]Wy[p1+1],PM=Yl[p2]W3[p1+1];V3=(qR[y]-qR[x])*PM+qR[y]*x6[x]+OM*x6[x]-qR[x]*x6[y]-OM*x6[y];}Vy xw(Ya Qh,We]P z:xt[x]Q q=Ym[z]X q>p1&&q<=p2)O}F z:kr[y]Q q=Ym[z]X q>=p1&&q<p2)O}Ye}Vy v9(Ya Qh,We]X hi[x]<p2||lo[y]>p1)O U xw(Vb;}J2 wq(Yb){Ud(Z[Vg],Z[X9]);Jw}Y1 S ub(RNG&zj E N<=1)U 1;Zm r=Vu;Zj rn=Qs(r V0,ro=Qs r;S lim=(ro<3435973837u)?I Uf,12):(Uf)Ut 1+Vj(((Zm)rn*Qs lim)V0;}Qz<Yp>>q7;M Yp>pd,jf;Xb pe J,vq J,qo Q2,jg,u2,k2;Xe q6;Xb bn Q2,c4;M ll d8 Q2;Xe d9 J,w8 J;Xi u3(){W2{S l=0,n=0;ll a J;F Vk v++)if(u!=v E w3(Q5||U0<=Qa)++l;Xz!w3(v,u)&&U7<Wb)a Ku=qR[v]*x6[u]-qR[u]*x6[v];}sort(a,a+n);ll*p=d8[u];p[l]=0;Z8<n;++k)p[l+Va=p[l+k]+a[k]R x=d9[u]=V l,Qa),y=w8[u]=I l+n,Wb);ll z5=*min_element(p+x,p+y+1);Yd=x;k<=y Vv Uh-=z5;}W2 F Vk v Q3 l=V d9[u],d9[v]-1),r=I w8[u],w8[v]-1)X l>r){bn[Vo=1e5;B}W f=Y7 k){U d8[u][k]+d8[v][Va;};X7 l<r Q m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yq r=m;}bn[Vo=qv*f(l);}}Xi jk(Y t){jg=.72;u2=.55;k2=.48;q6=4;F u=0;u<N;++u)F Vk++v)qo[Vo=p8(Q5?sv(Q5*t-Hc*rv(Q5-c4*bn[Vo:-1e9;Hm<q6;Kz,Xv=qk;F Z2++j Wq q=z6%2?qo[j]Hv[j]X q>qk)Xv=qk,qk=q;Xz q>Xv)Xv=q C qk<-10)qk=0;if(Xv<-10)Xv=qk;Y&x=z6%2?vq[i]:pe[i];x=.55*x+.45*(u2*Xv+(1-u2)*qk);}}}Xi jt(Yc){Hm<2;Kz;F Z2++j E Ym[z6%2?i:j]==1+Ym[z6%2?j:i]U5 q=z6%2?qo[j]Hv[j];qk=V q,qk)C qk<-10 U5&x=z6%2?vq[i]:pe[i];x=(x+qk)*.5;}}}Xi zy(){q7.Xs N,{}Vs++a J5&jb=q7[a]P b=0;b<N;++b)if(p8(Kt)jb.Z1 b)R qm=I 24,S(jb Y4));partial_sort(jb.Zy,jb.Zy+qm,jb.W6,Y7 x,S y){U qo[a][x]-jg*vq[x]>qo[a][y]-jg*vq[y];});jb.Xa(qm);}pd.Xs(Zn)N*24,0);jf.Xs N,0 Vs++a){jf[a]=Vj q7[a]Y4;Hd(q7[a].Zy,q7[a].W6,pd.Zy+Qr)a*24);}}Zx uc{S qr J[16];D Wp c5 J[16][16],x7 J[16];Zz vu(){Y8)Qe<qm;j Q3 n=0;Z8<qm Vv if(qr[i][k]>=0&&qr[i][k]!=qr[Vp)c5[Vp Ku=k;x7[Vp=n;}}S ud(S i,S j,D ue Q n=x7[Vp;U n?c5[Vp[(ue*n)>>8]:j W5 qm=0,qj=Wr kl[16]{};Zz nb(Yc,Y k3 E qm==16 Q bo=0,nd=-1,w9=Jc rp[16]{};Z8<Uf;++k J5 jb=qr[Xj]P j=0;j<16;j++)rp[j]+=jb[j]==Z[Va;}Z7<16;i++
E rp[i]>nd)nd=rp[i],bo=i;if(kl[i]<kl[w9])w9=i;}qj=nd*10>=N*9?bo:w9;if(k3<kl[qj])U;}kl[qj]=k3;U2)qr[Vh]][qj]=Xo(i+1);qj=(qj+1)&15;qm=I qm+1,16);vu();}};M uc qg;Xe za J,zf J;Xe uf J,xx J,na;Xe c6,pg;Xb c7,yv;Xi j9(V5&zj E N<4)U;Xb ev J,mc J;Z7+1<N;++i Q a=Vh],b=Vh+1];ev[i]=sv(Kt Ve(Kt R md Yt j=0;j<Xp;j++)md+=qg.qr[a][j]==b;uf[a]=md;ev[i]+=c7*(.001+40*s.qn)*md/16.;mc[i]=ev[i];}na=0;uf[Z.back()]Yt Zq if(uf[j]<c6)xx[na++]=j;S c8=((Uf)*58)/100;X2(mc,mc+c8,mc+(Uf))H thr=mc[c8]R q8=0;U2 E i+1==N||ev[i]<thr||i-q8+1>=16||!Vm(16)){Yd=q8;k<=i;++k){za[Xj]=i-k+1;zf[Xj]=k-q8+1;}q8=i+1;}}}Xe ph J,z9=0;Xb yw J;Xi k4(Yc){M pair<Y,S>xp J;S n=0;Z8+1<N;++k Q a=Xj,b=Z[Va H v=sv(Kt Ve(Kt;xp Ku={v-V v,yw[a])-k2*vq[b],a};}z9=V 1,I n,N/10));X2(xp,xp+z9-1,xp+n);Z7<z9;++i)ph[i]=xp[i].Xv;}Wf km(V5&zj,Qt,D qe=0){Zm r0=Vu;Zj b0=Qs(r0 V0,b1=Qs r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)Q x=Vj(((Zm)b1*Qs N)V0,y;{Yo xb=Ym[ph[((b1 Wz)*Qs z9)Wz]],sj=-Vj((z9!=0)&((b1&0xFFFFu)<16384u));x=(xb&sj)|(x&~sj);}Yo px=Z[x];T Zj cs=I qe?qe:24u,Qs jf[px]);Zm r1=Vu R pk=0;if(qe Hj&&(r1 V0<1073741824u Q v=qg.qr[px][Vm(Xp)U3 y=X6;}Xz!cs||Qs(r1 V0<687194767u)y=Vj(((Zm)Qs r1*Qs N)V0;Yq{Zj k1=1u+Qs(((Zm)Qs r1*cs)V0 R yx=pd[Qr)px*24+Vm(Vj k1)];y=Ym[yx&0xFFFF];pk=yx Wz C Jm)O Zm r2=Vu R rq=(qe||Qs(r2 V0<2576980378u)?I 6,N):N;S ka=1+Vj(((Zm)Qs r2*Qs rq)V0 Jt lt=x<y;Z5 sd=(r2&1ULL)!=0;if(pk&&((r2>>40)&3ULL))sd=(pk==2)X qe&&((r2>>42)&7ULL)<3ULL Q rt=sd?za[Z[y]]:zf[px];ka=rt W5 a1=sd?x+1:V 0,x-ka+1),b1p=sd?y:x+1,c1=sd?I Uf,y+ka-1):y-1;S b2=sd?I x,y+ka):V y+1,x-ka+1);V6=0;Vg=lt?a1:y;V4=lt?b1p:b2;X9=lt?c1:x;xh(Vb;Ye}if(N>=3&&b1<1073741824u Q p1=Vm(N),d=1+ub(zj),p2=p1+d;if(p2>=N)O V6=1;Vg=p1;X9=p2;V4=-1;wp(Vb;Ye}Zj rl=Qs(Vu V0 R j7=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)j7=4+Vm(5)R d=ub(zj),i=Vm(N)Jt fw=(Vu&1ULL)!=0;V6=0;Vg=fw?i:i-d;V4=fw?i+j7:i;X9=fw?i+j7+d-1:i+j7-1;if(Vg<0||V4<=Vg||X9<V4||X9>=N)O xh(Vb;Ye}Vy ru(V5&zj,Qt,S kh,S ug){Zm r=Vu R x=Vm(N),y X(r&7)<2&&z9)x=Ym[ph[Vm(z9)]]R u=Z[x]X(r&24)&&Kv)y=Ym[pd[24*u+Vm(1+Vm(I 12,Kv)))]Xx];Xz(r&Jr Hj Q v=X5[Vm(Xp)U3 y=X6 U6 y=Vm(N)X Jm)Wg a=I x+1,y),c=V x+1,y)R p=1+Vm(kh),q=1+Vm(kh)X(r&192)Jq)p=za[Z[y]],q=zf[u]X((r>>12)&15)<(D)ug)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U6 b=a+p,d=c+q;if(a<0||b>=c||d>N)Km=d-1;m.j=c;W bp=Vq Q x=Xo(i-1),y=Xo(j-1),v=Xo(i),w=Xo(j)Hw(y,w),t=sr(x,w),z=Hx);};bp(a,c);bp(b,d);V3=(Yh[d]Wy[b])*(Yl[c]W3[a])-(Yl[d]W3[b])*(Yh[c]Wy[a]);Ye}Vy uh(Ya Qj;V8<b Vv F v:xt[Xj])if(X6>=b&&X6<d)O Yd=c;k<d Vv F v:kr[Xj])if(X6>=b&&X6<c)O Ye}Vy me(Ya Qj;V8<b Jg+d-b>hi[Xj])O Yd=c;k<d Jg+a-c<lo[Xj])Wg xq=d-c-(b-a)X xq)Yd=b;k<c Jg+xq<lo[Xj]||k+xq>hi[Xj])O U uh(Vb;}Xi wr(Yb Qj;S ui J;W p=Z.Vf;Hd(p+a,p+b,ui);Hd(p+c,p+d,Ki)W4(p+a+(d-c),p+b,(c-b)*Vd);Hd(ui,Ki,p+d-(b-a));Hd(Ki,Ki+(d-c),p+a);s.ze(a,d-1);}Vy pl(Ya){U V6==2?me(Vb:V6==0?vr(Vb:v9(Vb;}J2 kb(Yb E V6==2)wr(Vb;Xz V6==0)u1(Vb;Yq wq(Vb;Uq);}Q0 kc(Ya,S mf,Y qf=Un E mf==0)U-Q1)V3*qv;X4 v=wo(s.G,s.qn,Q1)m.v7*0.001)-qf*Q1)V3*qv-Q1)Qu*2e-6;U(Wa+V3>qP&&V3>0)?Yj:v;}Xb u4(V5&zj,S mf Wq vv=Jc ne Yt it=0;it<4000&&ne<600;it++){qx m X!km(Qf)U5 d=kc(s,m,mf)X d<0&&isfinite(d)){vv+=-d;ne++;}}U ne?(vv/ne)/0.9:1e-6;}M qc jc;Xb kd=Yj;Xi qp(Yc E Wa>qP)U;Y f=s.qD(Q9 f>kd){kd=f;jc=s;}}Zx qb{J3 qw=1000000;Z5 z7=Zo S qy=0,q0 J={},qO[Ks,zi J;Ys)Xu fp[528]{},fs[528]{},qo[528]{};Zz nf(Yc){Kh Q&w=zi[Xj];w=Xt w+
(qO[k]?2:-1),4,20);}xv(s);Kh)q0[Va=q0[k]+qO[k];qy=q0[N];}Xe qt(S v,Jb){U V{0,U7-k,k-U0})Ws kn(Yc,Jb Q v=Xj;fp[k]=U7-k;fs[k]=k-U0;qo[k]=zi[v];qO[k]=qo[k]*qt(v,k)Ws xv(Yc){Kh)kn(s,k)W5 zg(T Qt)Q4 qy?q0[Ug]-q0[Vg]:0 W5 u5 Y0,S e)T{M T VH id=V9,7,8,9,10,11,12,13,14,15};VH vv{},sm{}J1 u6=[](T Xu*p)AL{VH K5}P r=0;r<2;r++){T X3 sh=r?a-b:e-b;Yo to=r?e:b;F i=r?b:a;i<to;i+=16){VH x=u6(fp+i)-sh,y=u6(fs+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<X3(to-i);sm|=d>8;vv+=d*u6(qo+i)C!ng(sm))U qw C ng(vv))U 0;VI t=(W0 vv<<16 Wz)+(W0 vv Wz)Ut t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=X3 __attribute__((__vector_size__(16)));J4 u7>Z5 ft(S xa,S to,S sh,S&q2,u7&xy)T{if(xa>to)Ye S i=xa;M T qF id=V9,7};qF vv{},ni{}J1 u6=[](T Xu*p){qF K5}Zg;i<=to;i+=8){qF x=u6(fp+i)-X3(sh),y=u6(fs+i)+X3(sh);qF d=x>y?x:y;d=d>ni?d:ni;if(i+7>to)d&=id<=X3(to-i);qF ju=d>X3(8)X __builtin_memcmp(&ju,&ni,Yx ju))O vv+=d*u6(qo+i);}q2+=vv[0]+vv[1]+vv[2]+vv[3]+vv[4]+vv[5]+vv[6]+vv[7]Ut!xy(q2);}J4 u7>S xd(Ya,S k5,u7 xy)T{if(z7)U 0;T Yf=X9;if(V6==2 Q j=m.j,d=c+1,z=-k5 X!ft(a,b-1,d-b,z,xy)||!ft(j,c,a-j,z,xy)||!ft(b,j-1,d-j-b+a,z,xy))U qw;U z C V6 Q Vc[c],u=qt(x,c),v=qt(y,a)X V Q5>8)U qw;U qo[a]*u+qo[c]*v-qO[a]-qO[c]C fs[a]+c-b+1>8||fp[b]+b-a>8)U qw;Yo z=u5(a,b,c+1)Ut z==qw?z:z-k5 Ws jl(Ya,S q2 E z7)U;Yo bq=qy;qy+=q2;Yo a=Vg,c=X9;if(V6==1){kn(s,a);kn(s,c)U6 V8<=c;++k)kn(s,k)X qy){Yd=bq?a:0;k<=(bq?c:Uf);++k)q0[Va=q0[k]+qO[k]X bq&&q2)Yd=c+2;k<=N Vv q0[k]+=q2;}}};Xb c9;M X4 uj=0.253,ga=1.29,u8=1.16;M X4 rx=2.4;Xi mg(Yc,S u Q i=Wl,qm=Wr r=1./(Ur)H xp[24],zz=0.002+100.0*s.qn;S*jb=pd.Vf+24*u;F v:q7[u]Q j=X6,p=Xo(j-1)H u0=sv(Q5 Ve(Q5,ry=sv(p,v)Ve(p,v)R dv=V7(v,i+(i<j)),du=V7(u,j-(i<j));ll e4,e5;if(i<j){ll om=Yh[j]Wy[i+1],pm=Yl[j]W3[i+1];e4=qR[v]*pm-x6[v]*om;e5=om*x6[u]-pm*qR[u]U6{ll om1=Yh[i+1]Wy[j+1],pm1=Yl[i+1]W3[j+1],om2=Yh[i]Wy[j],pm2=Yl[i]W3[j];e4=om1*x6[v]-pm1*qR[v];e5=qR[u]*pm2-x6[u]*om2 Js gb=zz*I 0.5,0.06*dv)+Xt 0.65*Y(e4)Hq)H gc=zz*I 0.5,0.06*du)+Xt 0.65*Y(e5)Hq)R yx=((gb<=gc?2:1)<<16)|v;Y yy=p<0?0:ry-pe[p]H zk=u0-c9*bn[Vo-k2*yy-(1-k2)*vq[v]*jg-I gb,gc)-zz*(0.25*abs(i-j)/N)X p>=0)zk-=yv*zz*(uf[p]/16.0)X v==q7[u].front())zk+=.35*zz;Y z=u0*r,sn=z-(vq[v]+pe[u])*r,di=abs(i+1-j),rz=r*bn[Vo H pu=e5*(r*qv),pv=e4*(r*qv)H k6=Xt I pu+.1*du,pv+.1*dv),-1.,3.)H xs=.29*I 8.,.2*I du,dv))-.74*Jd.2*du)-.54*Jd.2*dv)H xz=1.9*z+3.02*sn-1.16*V 0.,sn)-1.18*yy*r-1.37*Jd rz);xz+=xs-.4*I 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q7[u].front());xz-=ga*(p>=0?uf[p]/16.:0.);xz-=u8*(.39*Xt pu,-1.,3.)+.25*Xt pv,-1.,3.)-.24*Xt I pu,pv),-1.,2.)+.71*k6+.51*Xt k6,0.,2.));zk=(1.-uj)*zk*(r*4.9)+uj*xz-rx*(i+1==j)R k=qm++;X7 k&&xp[k-1]<zk){xp[k]=xp[k-1];jb[k]=jb[k-1];--k;}xp[k]=zk;jb[k]=yx;}}Xb jv(Yc Wq vv=Hb;F Vk++v)vv+=abs(Y(qR[v])*Yl[N]-Y(x6[v])*Yh[N])*qv;U Xt 0.003*N/(vv+0.1),0.45,4.0);}Xe k7 J[32],mh[25][32];Xi mi(S u,D sh Q cs=I sh,(D)Kv);Z7<32;++i Q h=mh[cs][i];k7[u][i]=cs?pd[u*24+h]:u;}}Xi mj(D sh){Z7<=N;Ux qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Wq gf=0,g=Jc j Yt i=1;i<=k;++i)g+=Un/i;Z7<k;++i){gf+=g/k;g-=Un/(i+1);X7 j<32&&(j+.5)<32*gf)mh[k][j++]=i;}}F u=0;u<N;++u){mi(u,sh)P Vk++v)qd[Vo=(sr(Q5&Xl+((sr(Q5 X0<<19);}}Xe ml=2,r3=6,mm=3;Vy gg(V5&zj,Qt){Zm r=Vu R u=Uz Zm(Zj(r))*N)V0 X S(r>>Kn(r Wz Xx)*na)Wz];Xz(r&3)Jq&&z9)u=ph[((r Wz Xx)*z9)Wz]R id=0,x=Wl,e=k7[u][(r>>35)&31]R v=e Xx;if(Uz r>>47)&7)<ml Hj){id=((r>>56)*Xp)>>8;v=X5[id]X v<0||Xo(x
+1)==v){id=qg.ud(u,id,(r>>4)&255);v=X5[id U3}e=v W5 y=X6 X Jm)O Z5 x0=x<y;Z5 q9=((e Wz)&&((r>>40)&3))?Z5(e X0:Z5(r>>42&1)R ka=1+Uz(r>>50 Xx)*r3)>>14)X Uz r>>43)&7)<mm)ka=q9?za[v]:zf[u];{if(q9?(x+S(x0)<U7-8||x+S(x0)>U0+8):(y-S(x0)<Qa-8||y-S(x0)>Wb+8))O}if(!(e Wz)&&ml>S(r>>47&7)Hj Q br=id;ka=1;if(q9){X7 y+ka<N&&qg.qr[Z[y+ka-1]][br]==Z[y+ka])++ka U6{X7 x>=ka&&qg.qr[Z[x-ka]][br]==Z[x+1-ka])++ka;}}S z=q9?y+ka:x+1-ka;S a=Vg=x0?I x+1,V 0,z)):y;S b=V4=x0?(q9?y:x+1):I x,V y+1,z))R c=x0?V y,I N,z)):x+1;X9=c-1;S i=a?Z[a-Kb,j=Z[b-1],k=Hg-1],A=Z[a],qO=Z[b],qN=c==N?N:Hg];Zj g=qd[i][qO]+qd[j][qN]+qd[k][A],h=Vi[i]+Vi[j]+Vi[k];m.v7=S(g&Yu-S(h&Yu;Qu=S(g Vn-S(h Vn;V3=(Yh[c]Wy[b])*(Wn)-(Yl[c]W3[b])*(Wm);Ye}Xe ko J[6],xc J,gh;Xb gi,x8;M Xu jh Q2;Y1 S k8(Yc,S a,S c Ue=Z[a-1],v=Hg-1],Vc[c]Ut jh[u][y]+jh[v][x]-jh[u][x]-jh[v][y];}Xi uk(Yc,S u Q a=Wl+1,n=0,k[6]X a<N)F z=0;z<Kv;z Q3 b=Ym[pd[24*u+z]Xx]R d=abs(b-a)X!b||d<2 Uc v=Z[b-1],Vc[b]R A=V7(x,b)+V7(y,a)R qP=V7(u,b-1)+V7(v,a-1)R g=k8(s,Kt-S(gi*28000*Q1(d)/N+.16*I 9,I A,qP)))Q9 n>=6&&g<=k[5]Uc t=I n,5);X7 t&&k[t-1]<g)k[t]=k[t-1],ko[u][t]=ko[u][t-1],--t;k[t]=g;ko[u][t]=y;n=I 6,n+1);}xc[u]=n;}Vy gj(V5&r,Qt,S kh,S ug Ue=Xd(N),x=Wl+1 X!xc[u]||x>=N)Wg y=Ym[ko[u][Xd(1+Xd(xc[u]))]]X x>y)Ud(x,y)X!x||x+1>=y)Wg Kl,d=Wr qk=-1e99;Qe<gh;j++){Zm w=J6 R i=1+Uz(w V0*kh)V0 R k=(w&15)<(D)ug?i:1+Uz(w>>8 Xx)*kh)Wz)R A=x-(w&16?i:0),qN=y-(w&16?k:0),qP=A+i,qO=qN+k X!A||A<0||qP>=qN||qO>=N Uc f=w&16?k8(s,A,qN):k8(s,qP,qO);ll zb=(Yh[qO]Wy[qP])*(Yl[qN]W3[A])-(Yl[qO]W3[qP])*(Yh[qN]Wy[A])H q=f-zb*x8;if(q>qk)qk=q,a=A,b=qP,c=qN,d=qO,V3=zb C!a)Km=d-1;m.j=c;W jd=Vq Q x=Kw,y=Z[j-1],v=Vh],w=Z[j]Hw(y,w),t=sr(x,w),z=Hx);};jd(a,c);jd(b,d);Ye}Xb k9[4096];Xe mo,mp;Vy fan(V5&r,Qt,Xw gk,Y&zl){Zm a=J6,b=J6 R u=Uz Zm(Zj(a))*N)V0 X S(a>>Kn(a Wz Xx)*na)Wz];Xz!(a&3)&&z9)u=ph[((a Wz Xx)*z9)Wz]R i=Wl+1,e=k7[u][a>>35&31],v=e Xx;if(S(a>>46&7)<ml Hj){v=X5[(a>>56)*Xp>>8 U3 e=v W5 j=X6 X i==j||i-1==j)O Z5 q9=e Wz&&(a>>40&3)?Z5(e X0:Z5(a>>42&1)X q9?V7(v,i-(i>j))>8:V7(u,j-(i<=j))>8)Wg x=i==N?N:Vh],y=!j?N:Z[j-1];ll q=Yh[j]Wy[i],p=Yl[j]W3[i]H qK=qv*qf*p,qJ=qv*qf*q;S ka=S(a>>43&7)<mm?(q9?za[v]:zf[u]):1+Uz(a>>50)*mp)>>14)R mn=i<j?(q9?j+1:0):j+1,mx=i<j?(q9?N:i-1):i-1;if(mn>mx)Wg k=q9?I mx,j+ka):V mn,i-ka);Zj l=qd[Vo,h=Vi[u]+Vi[y];X4 zz=Wc;Y th=1/z2,qk=Jc mr=-1;Qb;t<mo;t Q3 w=k+(q9?t:-t)X w>mx||w<mn)w=q9?mn+t-1:mx-t+1;if(w<mn||w>mx)Y9;S o=w?Z[w-Kb,d=w<N?Z[w]:N;Zj ge=l+qd[y][d]+qd[o][x],k5=h+Vi[o]R dg=S(ge&Yu-S(k5&Yu,dr=S(ge Vn-S(k5 Vn H z8=k9[b&4095]*th;Y z=gk+dg*zz-dr*2e-6-(Yh[w]Wy Qc*qK+(Yl[w]W3 Qc*qJ+z8;if(z>qk){qk=z;zl=z8;mr=w;m.v7=dg;Qu=dr;Y9;}b>>=12 C mr<0)O k=mr;Vg=I{i,j,k});X9=V{i,j,k})-1;V4=i+j+k-Vg-X9-1;V3=(Yh[k]Wy Qc*p-(Yl[k]W3 Qc*q;Ye}Xe ul,pn;Wf r4(Yb,qb&w,Y z8,Kg,RNG&r Q Yv=Ug;Z5 zs=b-a<c-b;if(I b-a,c-b)>4||c-a<3)O Zm wt[8]={}J1&jb=zs?kk:kt;W jd=Y7 v J5*p=&jb[ks*v]P z=0;z<ks;z++)wt[z]|=p[z];}R l=zs?b:a,h=zs?c:b;Yd=zs?a:b;k<(zs?b:c)Vv jd(Xj)R p J,t J,n=0,f=0;Z5 ms=pn&&Xd(16)<pn;S ke=-1;F d=0;d<h-l;d Q3 k=zs?l+d:h-d-1,x=Xj;Z5 mt=wt[x>>6]>>(x&63)&1 X!mt&&ms&&k==ke){mt=true;jd(x)C mt E n>=ul)O t Ku=x;if(ms&&((zs?za[x]:zf[x])>1))ke=k+(zs?1:-1)U6 p[a+f++]=x C!n||!f)O if(zs){Hd(Z.Zy+a,Z.Zy+b,p+a+f);Hd(t,t+n,p+c-n)U6{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Hd(Z.Zy+b,Z.Zy+c,p+a+n)W5 dg=0,de=0,xd=-Jv,u=Xo(a-1),v=u;ll po=Yh[a],dc Yt i=a;i<=c;i Q3
x=i==c?Xo(c):p[i],y=Xo(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xl-S(k&Xl;de+=S(j X0-S(k X0;u=x;v=y;if(i==c)Y9;S d=V7(x,i)X d>8)O xd+=d*w.zi[x];dc+=(po-Yh[Ym[x]])*x6[x];po+=qR[x]C Wa+dc>qP||dg*Xq-de*2e-6-qf*dc*qv+z8<=qa*xd)O Hd(p+a,p+c,Z.Zy+a);s.ze(a,c-1);Wa+=dc;s.Gi+=dg;s.Ei+=de;s.kz();w.jl(s,m,xd);Ye}Xb yz[65536],bt,vw;Xe gl,bu;Wf mv(V5&r,Qt,Xw qa,Y&zl Q a=(z9&&Xd(4)Jq)?(Ym[Qp]+1)%N:Xd(N)R j7=I N-a,Xd(16)<bu?za[Z[a]]:1+Xd(gl))R b=a+j7,Vc[b-1],fg=0,fh=N-j7;F i=a;i<b;i++Ue=Vh];fg=V fg,Qa-i+a);fh=I fh,Wb-i+a)P v:kr[u])if(X6<a)fg=V fg,X6+1)P U1)if(X6>=b)fh=I fh,X6-j7)C fg>fh)Wg l=Xo(a-1),h=Xo(b)J1 zk=Vq){Zj z=sr(Kx Ut S(z&Xl*Wc-S(z X0*2.e-6;}H jg=J7*(Wn),bv=J7*(Wm)H c0=zk(l,x)+zk(y,h)-zk(l,h)-jg*Yh[a]+bv*Yl[a];D r5=J6 Xx;Y qM=bt/z2,ss=Jc q4=-1;Y qk=c0+qM*vw*yz[J6 Xx]-I 2.e-3,qa*8);Yd=fg;k<=fh+j7;k++E(k>=a&&k<=b)||(k<a?k:k-j7)<fg||(k<a?k:k-j7)>fh Uc i=Xo(k-1),j=Xo(k)H z=zk(i,x)+zk(y,j)-zk(Kx-jg*Yh[k]+bv*Yl[k]H nx=yz[(r5+k)Xx]*qM;if(z+nx>qk)qk=z+nx,q4=k,ss=nx C q4<0)O Vg=I a,q4);X9=V b,q4)-1;V4=q4<a?a:b;xh(Vb;zl=V 0.,ss);Ye}Xe nj,u9 J[12],nr J;Xi zp(){F Vk v Q3 n=Wr ua[12]P Z3{if(qo[Vo<-1e6 U5 x=qo[Vo-jg*pe[u]R t=I 11,n)X n==12&&x<=ua[11])B X7 t&&x>ua[t-1])ua[t]=ua[t-1],u9[v][t]=u9[v][t-1],t--;ua[t]=x;u9[v][t]=u;n=I 12,n+1);}nr[v]=n;}}Xe va;Xb jm,zu,vb;Xb y4,mw,my,z3;M array<ll,3>mz[24];Xe q3;Xe nk,vc;Xb y5;Xe fu Q2;Xe bw,m0;J4 qM,class qF>AL J2 so(qM*A,S x,S y,S W1,S Xv){qM t[528];Yo n=x+y,qS=32/Yx(qM)J1 zl=[](qM*to,T qM*xa,S n,qM jd)AL{S i=0;qF v Zg;i+qS<=n;i+=qS){Zw&v,xa+i,Jr;v+=jd;Zw to+i,&v,32)C i<n E n>=qS){Zw&v,xa+n-qS,Jr;v+=jd;Zw to+n-qS,&v,32)U6 for(;i<n;Ux to[i]=xa[i]+jd;}};zl(t,A,n,0);zl(A,t+x,y,W1);zl(A+y,t,x,Xv);}J2 um(Ho Qt,S q2 E w.z7){kb(Vb;U;}Yo a=Vg,x=V4-a,y=Ug-V4,n=x+y,e=a+n,q=I x,y)R*p=Z.Vf X q<=4){M Wh id=V9,7};M T VS is=V9,7}Jt up=x<=y;Yo l=n-q,xa=up?q:-q,W1=up?0:q,cv=a+(up?l:0),r6=up?a:V4;Yo dO=up?S(Yh[a]Wy[V4]):S(Yh[e]Wy[V4]),dP=up?S(Yl[a]W3[V4]):S(Yl[e]W3[V4])R wu[4];Z8<q Vv wu[k]=p[r6+k]R*T TO=(S*)Yh+1,*T TP=(S*)Yl+1;W xq=Y7 o)AL{Yo k=a+W1+o;Wh in=id<l-o;T VS is2=is<X3(l-o)J1 nl=Y7*A,S jd)AL{VI v,w;Zw&v,A+k+xa,Jr;Zw&w,A+k,Jr;v=in?v+jd:w;Zw A+k,&v,Jr;}J1 nm=[&](Xu*A,S jd)AL{VS v,w;Zw&v,A+k+xa,16);Zw&w,A+k,16);v=is2?v+X3(jd):w;Zw A+k,&v,16)Ut v;};nl(p,0);nl(TO,dO);nl(TP,dP);nm(w.fp,xa);nm(w.fs,-xa);nm(w.qo,0);}X up)F o=0;o<l;o+=8)xq(o);Yq F o=(l-1)&~7;o>=0;o-=8)xq(o)R uo=TO[cv-1],up2=TP[cv-1];Z8<q Vv{Yo v=wu[k],z=cv+k;T W&f=ys[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fp[z]=f.e-z;w.fs[z]=z-f.l;w.qo[z]=w.zi[v];}V8<e Vv Ym[Uh]=k U6{S*z=p+a,t J X x<y){Zw t,z,Vd*x)W4(z,z+x,Vd*y);Zw z+y,t,Vd*x)U6{Zw t,z+x,Vd*y)W4(z+y,z,Vd*x);Zw z,t,Vd*y);}ll o=Yh[a],r=Yl[a];V8<e;k Q3 v=Uh;W&z=ys[v];X6=k;Yh[Va=o+=z.o;Yl[Va=r+=z.p;w.fp[k]=z.e-k;w.fs[k]=k-z.l;w.qo[k]=w.zi[v];}}S bq=Hh;Hh+=q2;if(bq||Hh Q q8=bq?Je[a]:0;V8<e;k+=8){VS u,v,c;Zw&u,w.fp+k,16);Zw&v,w.fs+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Yr(u,VI);Zw w.qO+k,&d,Jr;}V8<e Vv Je[Va=q8+=w.qO[k]X Hh E!bq)fill(Je+1,Je+a+1,0)X!bq)fill(Je+e+1,Je+N+1,q8);Xz q2)Yd=e+1;k<=N Vv Je[k]+=q2;Qo Vg)s.u0(Vg-1);s.u0(Vg+y-1);s.u0(X9);Uq);}Zx vx{S ya J[16],qj=0;Z5 xx=Zo Zz xn(){W2 fill_n(ya[u],16,-1)P Z3 Qb;t<Xp;t Q3 v=X5[t]X v>=0)ya[v][t]=u;}}Zx nn{S i,j,k;}R gm(Yc,S g,nn*r7,S cw E!xx||Xp<4)U 0;Yo u=Z[g-1],v=Z[g]R m=0,l=0,r=0,k5[4],vp[4],t=qj;W np=Vq,Jb E i<j?(k<i||k>j):(k>j&&k<i))r7[m++]={i,j,k};}X++qj
>=Xp)qj=0;W jd=Vq,S t Q a=Kw,b=Z[j]R h=i-1,k=j+1;h=V 0,i-zf[a]),k=I N,j+za[b]);np(i,j,k);np(i,j,h);};constexpr S wv=2;F z=0;z<Xp;z++){t=(t+1==Xp?0:t+1)R a=ya[v][t],b=X5[t]X a==u||b==v Uc i=a==-1?-1:Ym[a]+1,j=b==-1?-1:Ym[b]X i==-1&&j==-1)B Z5 p=l<wv&&a!=-1&&i!=g+1,q=r<wv&&b!=-1&&j+1!=g;F x=0;x<l;x++)if(k5[x]==a)p=Zo F x=0;x<r;x++)if(vp[x]==b)q=Zo if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)np(g,j,i)X p){k5[l++]=a;jd(i,g,t)C q){vp[r++]=b;jd(g,j,t)C l>=wv&&r>=wv)Y9;}U m;}}zv;Zx Tide{S at=2048,gn[32768]R xn(ll c,ll g,ll e)T{Zm t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;U t>>49;}Z5 m1(Ya,Y jw)Q4 at-gn[xn(Wa+V3,s.Gi+m.v7,s.Ei+Qu)]<=32 Ws x4(Yc){gn[xn(Wa,s.Gi,s.Ei)]=++at;}}vd;Xe ve[24][3],bx[24][3];Zx r8{Y zh=0,yb=0,jx,kf,jy,z5=0,rr[He,bb[He;L rf[He,bf[He;Zz xv(){zh=0 Ws jl(Yc,Y q1){jx=Xq;kf=Ur H x5 J;X1(pe,N,rr);X1(vq,N,bb);rr[N]=bb[N]=-1e9;Z8<Uf;k++Ue=Xj,v=Z[Va;D e=Vi[u];x5[k]=pe[u]+vq[v]-(e&Yu*jx+(e Xy W5 x=Uf-V 1,N/Jr;X2(x5,x5+x,x5+Uf)H h=x5[x]+.035*kf X!z5)z5=h;Yq z5+=.22*(h-z5);yb=V.03*kf,z5);zh=.855;zh*=Xt.958-q1,0.,.16)*6.25;jy=.70*kf;F u=0;u<=N;u++)rf[u]=L(rr[u]-yb),bf[u]=L(bb[u]);}Z0 L cx(S u,S v,Zj e)T{Y z=rr[u]+bb[v]-(e&Yu*jx+(e Xy;U L(zh*Xt z-yb,0.,jy));}Z0 Y y6(S x,S y,S z,S A,S qP,S qN,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j)Q4 cx(x,qP,e)+cx(y,qN,f)+cx(z,A,g)-cx(x,A,h)-cx(y,qP,i)-cx(z,qN,j);}Z0 Y jd(Ya)T{if(!zh||V6)U 0.;Yf=X9;S x=a?Z[a-Kb,y=Z[b-1],z=Hg],A=Z[a],qP=Z[b],qN=c+1<N?Hg+Kb;U y6(x,y,z,A,qP,qN,qd[x][qP],qd[y][qN],qd[z][A],Vi[x],Vi[y],Vi[z]);}}zq;Zx bz{Zx Way{X3 a,b;S fv;Hf r9{Way fi[2];};r9 hc Q2;Zx y7{X3 i,j,x,y;};y7 x4(Ya,S g Q l=Vg,c=V4,h=Ug;S zg=g==l?h:g==c?l:c,gp=g==l?c:g==c?h:l;S a=Z[g-1],b=Z[g],x=Xo(zg-1),y=Xo(gp)Ut{(X3)a,(X3)b,(X3)x,(X3)y}Ws y8(y7 u E xu)Ud(u.i,u.j),Ud(u.x,u.y)J1&h=hc[u.i][u.j]R n=2;Jb=0;X7 k<n-1&&(h.fi[k].a!=u.x||h.fi[k].b!=u.y))k++Zg;k;k--)h.fi[k]=h.fi[k-1];h.fi[0]={u.x,u.y,vd.at}W5 fx(Yc,S g,vx::nn*cw,S tc Q a=Z[g-1],b=Z[g]J1&h=xu?hc[b][a]:hc[a][b]R n=2;F v=0;v<n;v++J5 q=h.fi[v]X!q.fv)Y9;S x=q.a,y=q.b;if(xu)Ud(x,y)R i=x<0?0:Ym[x]+1,j=y<0?N:Ym[y]X i==g||j==g)B W jd=Y7 p,S q,Jb E p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)U;if(p<q?(p<k&&k<q):(k<=q||k>=p))U;if(k==q||k==p)U;cw[tc++]={p,q,k};}X j<N)jd(g,j,i);Xz i>0)jd(i,g,j);}U tc;}}ki;Zx Memo{Zx Cell{D xp;S fv;L jz;}gq[65536];D hd(Ya){D x=Z[Vg]*509+Z[V4],y=Z[X9]*509+Z[V4-1];D z=(Xo(Vg-1)+1)*509+Xo(Ug)+1;U x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gs;Xe jo;Wf kq;J3 gt=5;Wf zw(Ho Qt,Y jz,Kg,S q6 E q6==q3)kq=false,jo=8;D xn=gs.hd(Vb;W&m2=gs.gq[xn Wz];L nq=jz;if(m2.fv&&m2.xp==xn&&vd.at-m2.fv<1024&&jz<=m2.jz+.024*z3)Wg k5=Jv;mz[q6]={Wa,s.Gi,s.Ei}J1 no=[]Vj{O}R v=Ji,m,k5,no)X v==w.qw)O um(s,w,m,v);jz-=v*qa;S nu[3]={Vg,Vg+Ug-V4,Ug}R g=-1;Y gu=1e5;W y9=Y7 k E k<=0||k>=N)U;S x=Z[k-1],y=Xj;Zj e=Vi[x]H z=(e&Yu*Xq-Hc*((e Vn*.001)-pe[x]-vq[y]X z<gu)g=k,gu=z;}P t=0;t<3;t Q3 k=nu[t];y9(k);ve[q6][t]=Xo(k-1);bx[q6][t]=Xo(k);}Yd=q6+1;k<=q3 Vv Qe<3;j Q3 x=ve[k][j]X x>=0&&Xo(Ym[x]+1)==bx[k][j])y9(Ym[x]+1)C g>0 Ue=Z[g-1],v=Z[g]R jy=I Kv,m0)R n=I nj,nr[v])H qk=q6?-zu:0.,yd=Wr j2=q6?-zu-mw*z3:0.;Y wa=q6?my*z3:0.;qx un,vf;S gv=N,gw=N Jt ps=q6&&!kq;Y Xv=qk,kg=0.;S uq=jy+n;S m3=uq?bw:0;vx::nn x7[64]R tc=zv.gm(s,g,x7,gt);tc=ki.fx(s,g,x7,tc);Ys)Xe ci[136],cj[136],ck[136]R ns=0;Yo*qK=Z.Vf,*qJ=Ym.Vf;T ri*TO=Yh,*TP=Yl;F t=tc;t--;J5&o=x7[t
]X o.i==o.j||o.i==o.j+1)B ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k C m3 Q pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],sp[12]P z0=0;z0<uq;z0 Q3 z=jy==n?(z0>>1)+((z0&1)?jy:0):z0,i=g,j=g;if(z<jy)j=qJ[pd[u*24+z]Xx];Yq i=qJ[u9[v][z-jy]]+1 Jt in=i>j;Yo a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;sp[z0]=2*Uz i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qb,z=0,ka=1;t<m3;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=V l0[z],k0[z]-ka);ck[ns+1]=I h1[z],k1[z]+ka);ns+=sp[z]X++z==uq)z=0,++ka;}}F t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wh qQ=W0{}+524287;Xf sf=Xq,cf=J7,pf=qa,sc=.72*z3,sl=zq.jx,li=zq.jy,st=zq.zh,rm=jz;Yo*lk=(Yo*)Vi,*jn=(Yo*)qd;W fy=[](VI x)AL{U Yr(x,VF);}J1 m4=[Ko,q-(q>0?W0{}+1:W0{}))Ut q==0?W0{}+N:x;}J1 ye=[Ko,q+(q==N))Ut q==N?W0{}+N:x;}J1 ww=[&](VI x,VI y,VI e)AL{VF z=(VF)qu(zq.rf,x)+(VF)qu(zq.bf,y)-fy(e&qQ)*sl+fy(W0((VU)e Vn)*2e-6f;z=z>0?z:(VF){}Ut z<li?z:(VF){}+li;};Ys)M L wb[136];M D Wp z6[17];{Xf gu=L(j2)-1e-6f;Qb;t<ns;t+=8){Wh qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),e6=qE<qI?qE:qI,he=qE+qI-e6,qG=e6<K?e6:K,qO=he>K?he:K,qN=qE+qI+K-qG-qO;VI ok=(K!=e6)&(K!=he)&~((qG==Vg)&(qO==Ug)&(qN==nu[1])Q9!w.z7)ok&=(fz(w.fs,qG)+qO-qN<=8)&(fz(w.fp,qN)+qN-qG<=8);Wh x1=m4(qE),y1=ye(qE),x2=m4(qI),y2=ye(qI),x3=m4(K),y3=ye(K);Wh f1=qu(jn,x1*505+y2),f2=qu(jn,x2*505+y3),f3=qu(jn,x3*505+y1);Wh l1=qu(lk,x1),l2=qu(lk,x2),l3=qu(lk,x3);T VU A=(VU)(f1+f2+f3),qC=(VU)(l1+l2+l3);Wh po=qu(TO,qE),pp=qu(TP,qE);VF m5=rm+fy(W0(A&(VU)qQ)-W0(qC&(VU)qQ))*sf-fy(W0(A Vn-W0(qC Vn)*2e-6f-(fy(qu(TO,K)-po)*fy(qu(TP,qI)-pp)-fy(qu(TP,K)-pp)*fy(qu(TO,qI)-po))*cf;if(Hh)m5+=pf*fy(qu(Je,qO)-qu(Je,qG)Q9 st){ok&=m5+sc>gu;m5+=st*(ww(x1,y2,f1)+ww(x2,y3,f2)+ww(x3,y1,f3)-ww(x1,y1,l1)-ww(x2,y2,l2)-ww(x3,y3,l3));}*Yk(wb+t)=m5;z6[t>>3]=m6(ok&(m5>gu));}}Qb;t<ns;t+=8){for(D f=z6[t>>3];f;f&=f-1 E wb[t+Uo(f)]<=L(j2)-1e-6f)B Yo q=t+Uo(f),i=ci[q],j=cj[q],k=ck[q],a=I Kx,b=V Kx,qG=I a,k),qO=V b,k),qN=a+b+k-qG-qO;Yo xi=i?qK[i-Kb,yi=i<N?qK[i]:N,xj=j?qK[j-Kb,yj=qK[j],xk=k?qK[k-Kb,yk=k<N?qK[k]:N;T ll po=TO[i],pp=TP[i];qx h;h.a=qG;h.b=qN;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qC=Vi[xi]+Vi[xj]+Vi[xk];h.v7=S(A&Yu-S(qC&Yu;h.v8=S(A Vn-S(qC Vn H m5=jz+h.v7*Xq-.000002*h.v8-h.dC*J7;S d=w.zg(h)H b3=0;if(zq.zh E m5+qa*d+.72*z3<=j2)B m5+=b3=zq.y6(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vi[xi],Vi[xj],Vi[xk])C m5+qa*d<=j2 Uc p=Ji,h,d,Y7 z){U m5<=qa*z+j2;}Q9 p==w.qw||m5<=qa*p+j2 U5 f0=jz+kc(s,h,1,qf)+b3;Y jw=f0-qa*p;if(jw<=j2)B array<ll,3>xp{Wa+h.dC,s.Gi+h.v7,s.Ei+h.v8}R ix=q6;X7 ix<=q3&&mz[ix]!=xp)ix++X ix<=q3)B if(jw>0 E vd.m1(s,h,jw)||!ql(s,h))B W b4=ki.x4(s,h,g)X q6&&jo){--jo;if(zw(s,w,h,p*qa,Ww(b4);Ye}}ki.y8(b4);um(s,w,h,p);Ye}{W nv=Y7 x,S y,Zj e E x==N||y==N)U 0.;Y q=Wu Ut q-(e&Yu*Xq+Hc*((e Vn*.001);}H cw=V{nv(xi,yj,e1),nv(xj,yk,e2),nv(xk,yi,e3)});jw+=I wa,y4*cw)X jw<=(ps?Xv:qk)Uc x=qK[qG],y=qK[qO-1]X nk-fu[x][y]<vc)jw-=y5*z3;if(jw<=(ps?Xv:qk)||!ql(s,h))B if(jw>qk E ps)vf=un,Xv=qk,kg=yd;qk=jw;un=h;yd=f0;gv=x;gw=y;}Xz h.a!=un.a||h.b!=un.b||h.c!=un.c){vf=h;Xv=jw;kg=f0;}j2=V j2,(ps?Xv:qk)-wa);}Qo un.b){bz::y7 fi=ki.x4(s,un,g)X zw(s,w,un,yd,Ww(fi);Ye}fu[gv][gw]=nk;if(vf.b&&!kq){kq=true;bz::y7 fi=ki.x4(s,vf,g)X zw(s,w,vf,kg,Ww(fi);Ye}}}}qx nw;nw.a=Vg;nw.c=X9;nw.b=nu[1];nw.dC=-V3;nw.v7=-m.v7;nw.v8=-Qu;um(s,w,nw,-v);m2={xn,vd.at,nq};O}Zx m7{S wx=0,n J,zn J;Zz jl(Yc){++wx Xg Ue=Xj,v=Xo(k+1)X n[u]&&zn[u]==v)n[u]++;Yq n[u]=1,zn[u]=v
;}}Y zh Yw Q4 n[a]&&zn[a]==b?Jd Y(n[a])/V wx,1)):0.;}}xl;Zx wc{using b5=Zm;J3 qQ=3841,qL=8192,K=12288,qI=4096;Zx Arc{X3 v,ke;Hf b6{S hf,qr;Y wb;Hf hg{b5 xp;S m8;ll yf;b5 e7;Hf Map{hg vy[qQ+1]R qm=Jc jb[qL]={};Xu W1[4][qI],qr[4][qQ+1];Zz xv(){qm=0;Us(jb,0,Yx(jb));Us(W1,0,Yx W1)W5 qj(b5 x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);X7 jb[g]&&vy[jb[g]].xp!=x)g=(g+1)&(qL-1)Ut g W5 jd(b5 x,b5 e7=0 Q&i=jb[qj(x)]X!i){i=++qm;vy[i]={x,-1,0,e7}P b=0;b<4;b++J5&w=W1[b][(e7>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}U i;}}m9[2];b6 gx[2][K];Arc ta J[K];Xu p[qQ]J;b5 xp Xn,w2[qQ],sq J,tb[qQ]R n=Jc size=3840;Y q8=0.283,qr=q8;wc(){RNG r(93979)P z=0;z<512;z++){xp[z]=(J6&~511ull)|z;if(z<505)sq[z]=J6&~(b5(qI-1)<<((z&3)*12));}}Zz nb(Yc,Y q1 E q1<qr||n>=size||n>=qQ-1)U;X1(Z.Vf,N,p Ku);qr+=(.985-q8)/size Ws ur(Z4,Y ju,S yg=0,Y qf=1.){X1(Z.Vf,N,p[n])R r=n+1-yg Yy(w2,r,0)Yy(tb,r,0);Map*x=m9,*y=m9+1;b6*u=gx[0],*v=gx[1];x->xv();x->vy[x->jd(0)].m8=0;u[0]={N,-1,0}H jx=Wc;Y qk=1e-12;S end=-1,hh=-1;Y zl=0;W w=[&]Yw{Zj h=qd[a][b]Ut(h&Yu*jx-(h Xy;}R by[qQ]Xg E!(k&3)&&Xc>ju)Y9;y->xv()P j=0;j<r;j Q3 v=p[j+yg][k];w2[j]^=xp[v];tb[j]^=sq[v];by[j]=y->jd(w2[j],tb[j])W5 q=Jc br=Xj,yv=k?Z[k-Kb;zl+=w(yv,br)Wy[k]*x6[br]*qv*qf;F h=1;h<=x->qm;h++){hg&xa=x->vy[h]X xa.m8<0)B F b=0;b<4;b++)F t=y->W1[b][(xa.e7>>(12*b))&(qI-1)];t;t=y->qr[b][t]){b5 q2=xa.xp^y->vy[t].xp;S z=q2&511 X(z&3)!=b||z>=N||q2!=xp[z]||lo[z]>k||hi[z]<k U5 f0=-1e30;S su Yt i=xa.m8;i>=0;i=u[i].qr Wq f=u[i].wb+w(u[i].hf,z)X f>f0)f0=f,su=i;}f0-=xa.yf*x6[z]*qv*qf;hg&to=y->vy[t];to.yf=xa.yf+qR[z]X q>=K)B ta[k][q]={(X3)z,(X3)su};v[q]={z,to.m8,f0};to.m8=q;if(t==by[r-1]Q zn=k+1<N?Z[Va:N;Y f=f0-zl+w(z,zn)-w(br,zn)X f>qk)qk=f,end=k,hh=q;}++q;Qo!q)Y9;Ud(Q5;Ud(x,y)C end<0)U;W pw=Z;Yd=end;k>=0;k--J5 a=ta[k][hh];hh=a.ke;pw[k]=a.v C zx(pw)&&d3(pw)>s.qD()+1e-12 E jr(pw)<=qP)s.xv(pw),Uy Xz qf<2.5&&Xc<ju)ur(s,ju,yg,qf==1.?1.5:2.5);}}};M wc fj;Zx Flow{Zm we J[8]={};Xu ke J={},k6 J={}R wf=Wr um=1.,hj=1.,us=1.,ut=-1.;Zz py(Yc,Y qs Q hl=0,jd=0,gy=0 Xg Ue=Xj,v=k==Uf?N:Z[Va;Zm&jb=we[u][v/64],h=Ja(v&63);hl+=v!=ke[u];jd+=!(jb&h);jb|=h;gy+=I 12,abs(k6[u]-k));k6[u]=k;ke[u]=v C++wf==1)U;Y z=hl+.03*N;um+=.2*Q1(hl)/N-um);hj+=.2*(jd/z-hj)H td=Xt gy/(9.*z)-(1.23-.46*qs),-.55,.55);us=exp(0.5625*td)H ny=hj;if(ut<0&&qs<jm&&qs>=.18&&ny<0.07){ut=qs;jm=qs;}}}vs;Zx te{S yh=1,n0=12,gz=5;S g0=2048,ug=5;Y wy=.35,q8=.28;Zx tf{ll zb;Y xp;S w7,jw,g1,q2;Hf hn{tf a[16]R n,n5;Zz cv(tf q Q j=n++;X7 j&&a[j-1].xp<q.xp)a[j]=a[j-1],--j;a[j]=q;}Hf f4{qx m;S ho=0,q2=Wr zk=0,xp=0;};Xb n6(Y amp,D ue,S u,Kf amp*yz[((ue^D(u*509+v))*0x9e3779b9u)Wz];}Z5 n7(Yc,T qb&w,S h,Kg,Y z8,Y f5,D ue,f4&pw){hn x0[41],zs[41]R wg[2]={};X4 jx=Wc Jt b7=jq+s.G>=1.;Yo f=Z[h-1],t=Z[h];D z5=qd[f][t]P q9=0;q9<2;q9 Q3 n=q9?N-h:h;W n9=q9?zs:x0;F vg=0;vg<=I n-1,n0);vg Q3 i=q9?h+vg:h-vg;S u=q9?Vh]:Kw X V7(u,h-1+q9)>8||(!vg&&yh==2))B W&q=n9[wg[q9]];q.n=0;q.n5=u X!vg)q.cv({0,0,h,0,0,0});Yq F j7=1;j7<=I n-vg,gz);j7 Q3 c=q9?i+j7:i-j7;qx m;Vg=q9?h:c;V4=i;X9=(q9?c:h)-1 X!ql(Vb)Y9;S q2=Ji,m,Jv,[]Vj{O}Q9 q2==w.qw Uc p=c?Hg-Kb,d=c<N?Hg]:N;D k5=qd[p][d]+qd[Kw][Vh]];D xz=q9?qd[p][t]+qd[Kw][d]:qd[p][Vh]]+qd[f][d]R g=S(xz&Yu-S(k5&Yu,r=S(xz Vn-S(k5 Vn;ll b8=(Yh[Ug]Wy Qc*(Yl[i]W3[Vg])-(Yl[Ug]W3 Qc*(Yh[i]Wy[Vg]);q.cv({b8,g*jx-r*.000002-b8*J7-q2*qa,c,g,r,q2})C q.n)++wg[q9];}}F a=0;a<wg[0];a++)F b=0;b<wg[1];b++J5&x=x0[a]J1&y=zs[b]R u=x.n5,v=
y.n5 X(u==f&&v==t)||(yh==3&&u!=f&&v!=t))B D e=qd[Vo R g=S(e&Yu-S(z5&Yu,r=S(e Vn-S(z5 Vn H tj=g*jx-r*.000002+z8;Y tk=n6(f5,ue,Q5 H vh=Qq;Z7<x.n;Ux{W&l=x.a[i]X b7&&l.xp+y.a[0].xp<vh)Y9;Qe<y.n;j++J5&z=y.a[j]X b7&&l.xp+z.xp<vh)Y9;qx m;Vg=l.w7;X9=z.w7-1;V4=Wl+1;m.j=X6;m.v7=g+l.jw+z.jw;Qu=r+l.g1+z.g1;V3=l.zb+z.zb;S q2=l.q2+z.q2;Y d=Wd-qa*q2;if(d+z8<=0 U5 qy=d+z8+tk;if(qy>pw.xp)pw={m,h,q2,d,qy},vh=Qq;}}}U pw.ho!=0;}Xi b9(Ho f4&pw J5&m=pw.m;S h=pw.ho;W b=Z.Zy X V4<h)rotate(b+Vg,b+V4,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ug);Jw Uq);w.jl(s,m,pw.q2);}Z5 g3(Ul Q h=1+Xd(Uf)X z9&&Xd(8)<ug)h=I Uf,Ym[Qp]+1);f4 a;D ue=J6 X!n7(s,w,h,Up,k9[ue&4095]/z2,wy/z2,ue,a))O b9(s,w,a)X!Hh)Uy Ye}};Xi ji(Yc){F a=0;a<N;++a){yw[a]=-1e9;F c:q7[a])yw[a]=V yw[a],sv(a,c)Ve(a,c)-k2*vq[c]);}}Xi cb(Z4,qb&w,D qe){xu=!xu;Ud(qR,x6);Ud(kr,xt);Ud(kt,kk);reverse(p7.Zy,p7.W6);Y8 Q l=lo[i];lo[i]=Uf-hi[i];hi[i]=Uf-l;ys[i]={S(qR Qc,Qn};Ud(pe[i],vq Qc;xc[i]Yt j=0;j<i;j++){Ud(SR[i*N+j],SR[j*N+i]);Ud(jh[Vp,jh[j]Qc;Ud(bn[Vp,bn[j]Qc;Ud(qo[Vp,qo[j]Qc;Ud(fu[Vp,fu[j]Qc;}}Qb;t<Xp;t Q3 a J Yy(a,N,-1)P Z3{S v=X5[t]X v>=0)a[v]=u;}W2 X5[t]=a[u];}qg.vu()J1 g4=[&](qc&x){reverse(x.p.Zy,x.p.W6);x.U8;};Ud(za,zf)X xl.wx){m7 mc{};mc.wx=xl.wx Yy(mc.zn,N,-1 Vs a Q3 b=xl.zn[a]X b>=0)mc.zn[b]=a,mc.n[b]=xl.n[a];}xl=mc C vs.wf Q k5 J Yy(k5,N,N Vs a++){k5[vs.ke[a]]=a;vs.k6[a]=Uf-vs.k6[a];}X1(k5,N,vs.ke Vs a++){vs.we[a][N/64]&=~(Ja(N%64))P b=0;b<a;b++J5&x=vs.we[a][b/64]J1&y=vs.we[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Ja(b%64),y^=Ja(a%64);}}}g4(s);g4(jc);w.xv(s)Xg)Je[Va=Je[k]+w.qO[k];Z7<fj.n;Ux reverse(fj.p[i],fj.p[i]+N)R db J,dd J;W2{S a=Qa,b=Wb P v:kr[u])a=V a,X6+1)P U1)b=I b,X6-1);db[u]=a;dd[u]=b;}X4 y6=.47,dis=.65,zb=.72;W2 F Vk v++)if(qo[Vo>-100. Q i=Wl,j=X6;W wh=Y7 a,Jb,S d Q q4=k-(d<k)H u5=Y((Yh[k]Wy[d])*x6[a]-(Yl[k]W3[d])*qR[a])*qv;S ka=V 0,V db[a]-q4,q4-dd[a]))Ut zb*Xt u5,-.4*z3,2.*z3)+dis*z3*Jd.24*ka);}H rz=I wh(u,j,i),wh(v,i+1,j));qo[Vo=sv(Q5*s.qn-Hc*rv(Q5-.075*bn[Vo-y6*(rz+z3*.55*abs(i-j)/N);}jt(Hy);s.U8;jc.U8;ji(s);k4(s);}J3 vz=32,wi=5;Y6 Y wz=.29,tl=1.3;Wf hp(Ul Ue=Xd(N)X z9&&Xd(3)Jq)u=Qp R K6(Xd(3)Jq&&nr[u]){v=u;u=U4,5))]W5 b=Wl+1,c=X6 X b+2>c)Wg l=I b,1+Xd(wi)),q=I N-c,1+Xd(wi)Q9 Xd(2))l=zf[u]X Xd(2))q=za[v]R a=b-l,d=c+q;if(a<0||d>N)Wg fg=V{b+1,Qa-4,U7-5}),fh=I{c-1,Wb+6,U0+5}Q9 fh<fg)O ll qG=Wm,qB=Yh[d]Wy[c],qK=Wn,qJ=Yl[d]W3[c]R Vc[d-1],i=a?Z[a-Kb,j=d==N?N:Z[d],f=Z[b],t=Hg-1];D jd=qd[i][f]+qd[t][j]+qd[Vo;D sub=Vi[i]+Vi[u]+Vi[t]+Vi[y]H ui=tl/z2;Y qk=0;te::f4 pw;F h=fg;h<=fh;h Q3 k=Z[h-1],z=Z[h];D A=jd+qd[k][x]+qd[y][z],B0=sub+Vi[k];qx m;Vg=a;V4=b;m.j=c;X9=d-1;m.v7=S(A&Yu-S(B0&Yu;Qu=S(A Vn-S(B0 Vn;V3=(Yh[h]Wy[b])*qK-(Yl[h]W3[b])*qG+(Yl[c]W3[h])*qB-(Yh[c]Wy[h])*qJ;Y kg=k9[J6&4095]*ui;Y e8=m.v7*Wc-Qu*2.e-6-V3*J7+kg;if(e8+qa*Jv<=qk)B qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;W no=[]Vj{O}R x0=Ji,p,w.zg(p),no)X x0==w.qw Uc zs=Ji,p2,w.zg(p2),no)X zs==w.qw U5 q2=Wd+kg-qa*(x0+zs)X q2<=qk||!ql(s,p)||!ql(s,p2))B qk=q2;pw={m,h,x0+zs,q2,q2}C!pw.ho)O te::b9(s,w,pw)X!Hh)Uy Ye}Zx sw{X3 hq[32]J;S at=Wr tn=-1;Y py(Yc,S n,Y f6,S js,Y vi,Y jg Q v0=0,xn=at++%n;Y8 Ue=Vh],v=Xo(i+1);v0+=hq[xn][u]!=v;hq[xn][u]=v C at<=n)U 1.;Y v1=(v0+.05*N)/(js+.05*N)H br=(N*(1.-exp(-vi*8192*n*.46/N))+.05*N)/(f6+.05*N)H rel=Xt v1/br,.35,2.5)X tn<0)tn=rel;tn+=.17*(rel-tn)Ut pow(tn,jg);}}tq;Zx Purse{Y c J,p J,g5 J,bb J;Zz xz(){X1(pe,N,g5);X1(vq,N,
bb);X1(pe,N,c);X1(vq,N,p)Ws ts(){X1(g5,N,pe);X1(bb,N,vq)Ws cd(Yc Wq xq=.05;Y uj=.92;Y kj=.1;F i=1;i<N;i++Ue=Kw,v=Vh];D q=qd[Vo H ce=(q&Yu*Xq-(q Xy;Y cy=ce-c[u]-p[v]H d=xq*Xt cy,-z3,z3)H r=.5;c[u]+=r*d+kj*xq*(g5[u]-c[u]);p[v]+=(1.-r)*d+kj*xq*(bb[v]-p[v])Js y=0;Y8){pe[i]=g5[i]+uj*(c[i]-g5 Qc+y*.5;vq[i]=bb[i]+uj*(p[i]-bb Qc+y*.5;}}}vj;Zx ht{Y vk=-0.9926;Z5 cg(Ya,Y e8,Y z8,Y q1,Xw yl,Z5 hu,T qb&w,Y qa E e8+z8<yl-1.78*z3)O W x5=K8 q=qd[x][y]Kp)/z3;};Yf=Ug;Y d0=x5(a-1,b),d1=x5(b-1,c),d2=x5(c-1,a)H h=V{d0,d1,d2}),g=d0+d1+d2-h-I{d0,d1,d2})H q=(e8+z8)/z3;Y xp=(0.37025)*(1.)+(0.1487)*(q1)+(1.2146)*(1./(z2*z3))+(0.09235)*(Jd z8/z3))+(0.4611)*(I 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xt V3*J7/z3,-1.,1.))+(-0.46725)*Q1(q1>=jm))J1 wu=K8 q=Vi[x]Kp)/z3;}H p0=wu(a-1,a),p1=wu(b-1,b),p2=wu(c-1,c);xp+=(1.4348)*(V{p0,p1,p2}));xp-=(0.273175)+.9926;Z5 tt=xp>=vk;vk=Xt vk+.0022*(tt-(.72*(.45+q1))*hu),-6.,2.)Ut tt;}}f7;Zx e9{J3 je=8;S at J,ym=0,n=0,ve J;qc wt;qb f8;Zz jp(S u E u>=0&&at[u]!=ym)at[u]=ym,ve Ku=u Ws ch(V5&r){++ym;n=0;jp(z9&&!(je&Jr?Qp:Xd(N))R uq=I N,je&1?8:je&2?55:20)X je&4 Q l=Xt Ym[ve[0]]-Xd(uq),0,N-uq)P j=l;j<l+uq;j++)jp(Z[j])Ut;}Qb;n<uq&&t<n;t++Ue=ve[t],a=Wl,v=Xo(a+1)X je&8){jp(v);jp(Xo(a-1));}Qe<3;j++E Kv Q y=pd[24*u+Xd(I 6,Kv))]Xx;jp(Xo(Ym[y]-1))C v>=0&&nr[v])jp(U4,6))])C Xp Q y=X5[Xd(Xp)]X y>=0)jp(Xo(Ym[y]-1));}}}Z5 km(V5&r,Qt Ue=ve[Xd(n)],i=Wl+1,j;if(i<N&&nr[Vh]]&&Xd(2)Q v=Vh];j=i;i=Ym[U4,7))]]+1 U6{S K6(Xp&&Xd(6)Jq)v=X5[Xd(Xp)U3 j=X6 C i==j||i==j+1)O Z5 q9=Xd(2)R j7=Xd(2)?1:Xd(2)?1+Xd(5):q9?za[Z[j]]:zf[Kw]X i<j){Vg=q9?i:V 0,i-j7);V4=q9?j:i;X9=(q9?I j+j7,N):j)-1 U6{Vg=j;V4=q9?I i-1,j+j7):V j+1,i-j7);X9=i-1 C V4==Vg||V4>X9)O xh(Vb;Ye}S ft(Ul,Y z4){ch(s,r)R tu=je&16?256:je&64?4096:1024;S wj=0,pz=0;wt=s;f8=w;W jh=[&](){U s.qD()-qa*Hh-(qf-1.)*Wa*qv;}H Qy=jh()H k5=zu;Z8<tu;++k E!(k&255)&&Xc>z4)Y9;Y t=(je&128?.95:je&256?2.85:1.78)/z2;t*=V.12,1.-Y(k)/tu);qx m X!km(s,r,m)Uc zg=Jv H xd=Wd H jz=xd+k9[J6&4095]*t X!(je&512))jz+=zq.jd(Vb X jz+zg*qa<=-(je&1024?.6:.28)*z3||!ql(Vb Uc d=Ji,m,zg,[]Vj{O}Q9 d==w.qw)B if(jz>d*qa E vd.m1(s,m,jz-qa*d))B um(s,w,m,d)U6{zu=t*vb;q3=va X!zw(s,w,m,jz,Up,q3))B}++wj;Hn X!Hh)qp(s)H q=jh(Q9 q>Qy){wt=s;f8=w;pz=wj;Qy=q;Qo!(je&2048)||!wj){s=wt;w=f8 U6 pz=wj;zu=k5;if(pz){Hn;}U!!pz;}}j3;Xb tv=.5;Xi cl(Z4,RNG&zj,Y z4,Y wy=Un,Y mu0=Hb E wy>.5&&N>=50)jk(Un/V Un,jq+s.G));vj.xz();zq.xv()H vl=.12;X4 g6=0.11,tw=1,tx=0.982,CH=0.059,hv=.058;Yo yh=1,kh=4,ug=6;X4 cm=1.82,w0=.35,hw=0.747;gh=2;gi=.6;Y qq=1./v6;x8=29000/(qq*100+Hc);U2){xc[i]Yt Z2++j)jh[Vp=S(x8*(qq*sv(Kx-Hc*rv(Kx));}x8*=qv;X4 g7=0.874,mr=1.4,rho=.27,cn=.05;Y tn=-1;S uu J;Y8)uu[Vh]]=Xo(i+1)R ty=8;Yo g8=256;bt=1.18;vw=1;gl=7;bu=5;if(N>=50)for(Y&d:yz Wq u=(Vm(1048576)+.5)/1048576.;d=-log(-log(u));}y4=.82;mw=.34;my=.7;z3=Ur;va=12;vb=1.63;bw=30;m0=5;jm=.039;X4 cp=0.76,g9=1,f9=1.5;Yo md=8;y5=.30;vc=3;X4 ea=2.52;nj=m0;if(nj&&N>=50)zp()H qs=0;X4 hx=ea*1.875,df=.018;Yo eb=7;ul=4;pn=6;mo=4;mp=r3;Z7<4096;Ux k9[i]=-log((i+.5)/4096.);c6=13;pg=4;ml=2;r3=6;mm=6;c7=1.5;yv=.06;c9=.05 Jt tz=N>=20,qz=wy>0.5;if(qz){Xp=qg.qj=0 Yy(za,N,1)Yy(zf,N,1)Js zz=0.001+38.0*I 0.01,s.qn)H T0=tz?zz*(qz?0.38:0.135):wy*u4(s,zj,1)H hy=tz?zz*0.055:T0*1e-4;Y z2=Un/T0,hz=Hb;long zn=Wr q8=Xc X wy>.5)q8-=tv/(1-tv)*(z4-q8)H cq=Un/V 1e-9,z4-q8);Uy long zm=0,q5=0;qb xs;qc ec;Y t1=Yj;S ed=0 Zg T W&jb:xt)ed+=S(jb Y4
);T D qe=N<50?0u:(4*ed<N?6:13);Yo fq=15-yh;if(qe)mj(qe),s.U8;Z.reserve(N+16);Z5 j4=W7&&Wa<=qP;if(j4){fill_n(xs.zi,N,4);xs.xv(s);xs.z7=true;W2 if(Qa||Wb!=Uf)xs.z7=Zo}Y p3=Un;S zr=0;X4 ee=(W7)?jv(s):Hb;Y qa=Hb,qf=Un;W j5=[&](){j4=Zo if(!Wk)U;W p=v5(Z)X zx(p)&&jr(p)<=qP)s.xv(p);Yq s=jc;Wk=0;Uy}R p4=0,h0=0,ef=Wr v2=.625;Y wk=.385;constexpr Y h2=.92,t2=1.1,t3=.28;constexpr S ba=15;RNG yo(zj.s^0xd6b88aa9476ULL);M te bc;RNG t4(zj.s^0xabb195c18ULL)Zg;;q5++E(q5&255)Jq Wq t=Xc;nk=1+vc+S(q5>>10)X t>z4)Y9;Y q1=(t-q8)*cq;qs=q1;va=q1<.44?12:12;ty=q1<.42?10:11;ml=3+(q1<.45?-1:1)*1;if(j4&&q1>=wk&&q1<.956&&!(q5&16383)){wk+=.25;vl=q1;vj.ts();cb(s,xs,qe);zv.xn();vj.xz();t1=-1e20;W t5=[](W jb Q ke J Yy(ke,N,-1);Y8)if(jb[i]>=0)ke[jb[i]]=i;X1(ke,N,jb);};t5(uu);Z8<I ba,tq.at)Vv t5(tq.hq[k])C j4&&q1>=vl){vl=q1+.052;if(q1>=.12&&q1<.959)zq.jl(s,q1);Yq zq.zh=0. C j4&&j3.je&&q1>(j3.je&4096?.58:.12)&&q1<.958&&!(q5&(j3.je&8192?4095:j3.je&16384?32767:16383))){zm+=j3.ft(s,xs,yo,z2,Up,z4)C j4&&q1>=wz&&!(q5&(vz-1)))Qe<V 1,256/vz);j++)zm+=hp(s,xs,zj,z2,Up)X j4&&bc.yh&&q1>=bc.q8&&q1<.982&&!(q5&(bc.g0-1))&&bc.g3(s,xs,t4,z2,Up))++zm;if(W7&&q1>=.08+xl.wx*.15)xl.jl(s)X W7&&!(q5&16383))vs.py(s,q1)X W7 E!fj.n&&q1>=fj.qr){vj.ts();jk(s.qn);jt(Hy);vj.xz();}fj.nb(s,q1)C W7&&q1>=v2&&q1<.975&&!Jj){v2+=.085;qc b=jc;Y f=kd;fj.ur(b,z4,V 0,fj.n-960)Q9 kd>f+1e-12&&kd-s.qD()+qa*Wk>(qf-1)*(jc.zb-Wa)*qv){s=jc;s.U8 X j4){Wk=0;xs.xv(s);}Qo N>=20&&(q5&16383)Jq E!q5||(q5&Xl==0)ji(s);k4(s)C qe E q1>=.03 E!(q5&4095))vj.cd(s)C Ky)j9(s,zj)X qz&&(q5&4095)Jq Wq f=s.qD()-qa*Wk;if(f>t1){ec=s;t1=f C(q5&(zv.xx?32767:Xl)Jq E zv.xx&&Xp==16 E!(p4%8))qg.qj=12+ef++%4;Xz!(p4%2))qg.qj=6+h0++%6;Yq qg.qj=p4/2%6;}p4++;qg.nb(ec,t1);zv.xn();t1=Yj;Qo(q5&511)Jq Ue=Uz q5>>8)%N);mg(s,u);mg(s,(u+1)%N);uk(s,u);uk(s,(u+1)%N);mi(u,qe);mi((u+1)%N,qe)C qz)qf=Un+w0*ee*V Hb,Un-q1/hw);Xz mu0>Hb)qf=Un+mu0*V Hb,Un-1.2*q1)C j4 Wq u=q1/tx;if(u>=Un)j5();Yq{if(q5&&!Wk)++zr;if(q5&&Ky){p3=Xt p3*exp(.10*(CH*.18-zr/32.0)),.04,4.0);zr=0 X!xs.z7&&(q5 Xx)Jq)xs.nf(s);}qa=zz*.075*.25*p3*pow(2.0/.075,u*u);Qo tz&&q5&&Ky Wq h3=(zm-zn)/8192.0;Y eg=qe&&qz?hv:0.01;Y vi=cm*(qe?1.2:Un)*(qz?0.019:0.003)*pow(eg,q1*(1+g6*(1-q1))*tw)R p5=0;Y8 Q&h=uu[Vh]],v=Xo(i+1);p5+=h!=v;h=v Js f6=N*(1-exp(-mr*vi*8192/N))H v1=p5/(f6+.02)X W7){v1*=vs.us;if(q1>=t3)v1*=t2*tq.py(s,ba,f6,p5,vi,h2)C tn<0)tn=v1;tn+=(v1-tn)*rho;Y xq=Xt-cn*log(.025+g7*tn+(1-g7)*h3/(vi+1e-6)),-.06,.06);hz=Xt hz+xq,-1.8,Un);zn=zm;}z2=Un/(T0*pow(hy/T0,q1)*exp(hz));}zu=vb/z2;qx m;Y zl=-1;if(qe&&q5%g8==0 E!mv(Qf,z2,qf,j4?qa:0,zl))B}Xz qe&&(zj.s>>60)<(D)yh E!((zj.s&7)?gj(Qf,kh,ug):ru(Qf,kh,ug)))B}Xz qe&&Uz zj.s>>60))<yh+fq E Vj(zj.s>>48&15)<ty E!fan(Qf,z2,Up*I 10,Wk),zl))B}Xz!gg(Qf))B}Xz!km(Qf,qe)U5 d=Wd X j4){d+=zq.jd(Vb R k5=xs.zg(m)H z8=Q8;W t6=[&]Q1 yl E V6||qs<df)U;Y uv=z8*(ea+qs*qs*hx)X qs>=jm+.01&&d+uv<=yl&&Uz zj.s>>34)&15)<md E d+uv+f9*z3<=yl&&d+z8+1.78*z3<=yl)U;W x5=[&]Y0 E a<0||b>=N)U 0.;S Vc[b];Zj e=qd[x][y]Ut Wu-(e&Yu*Xq+(e Xy;}H cw=V{x5(Vg-1,V4),x5(X9,Vg),x5(V4-1,Ug)});uv=g9*uv+cp*cw C f7.cg(s,m,d,z8,qs,z2,qf,yl,d+uv>yl,xs,qa)&&ql(Vb){q3=qs>=jm?va:0;if(zw(s,xs,m,d+z8,Up,q3)){Hn;++zm X!Wk)Uy}}}X d+z8+qa*k5<=0){t6(0);B}W xy=Y7 x){U d+z8<=qa*x;}R q2=xs.xd(s,m,k5,xy)X q2==qb::qw||xy(q2)E!V6&&qs>=df Q z0=Z[Vg],z1=Z[V4]R pay=xs.z7?0:xs.qo[Vg]*xs.qt(z0,Vg+Ug-V4)+xs.qo[V4]*xs.qt(z1,Vg);t6(qa*(pay-k5));}B}if(vd
.m1(s,m,d+z8-qa*q2))B if(!(V6==2?uh(Vb:V6?xw(Vb:ql(Vb)E!V6&&S(zj.s>>50&15)<eb&&r4(s,m,xs,z8,Up,zj)){zm++X!Wk)Uy}B}if(!V6){Z5 eh=Zo if(qs>=jm&&qs<=.953&&d<qa*q2){q3=va;eh=zw(s,xs,m,qa*q2,Up,q3)C!eh)um(s,xs,m,q2)U6{kb(Vb;xs.jl(s,m,q2);}Hn U6{if(d<0&&d+(Q8)<=0)B if(!pl(Vb)B kb(Vb;}zm++X!Wk&&(d>0||j4||qf!=Un)&&Wa<=qP)Uy}vj.ts();j5();Uy z9=0;}M uint16_t uw Q2;Xe j6=0;Q0 dh Y0 E a<0||b<0||a>=N||b>=N||!j6)U Hb;U I Un,Y(uw[a][b])/j6);}LX Xi t7(Z4,Y){Uy}Xi fk(qc&xe,U9&vt){qc xf;xf.xv(vt);Z5 t8=xe.zb>qP?xf.zb<xe.zb:xf.zb<=qP&&xf.qD()>xe.qD()+1e-12;if(t8&&zx(vt)){xe=std::move(xf);qp(xe);}}HX AI VF h4(Uu s){VF a[4];Z7<4;Ux a[i]=Yg(s[2*i],s[Q7{0,8,1,9,4,12,5,13})+Yg(s[2*i],s[Q7{2,10,3,11,6,14,7,15});Z7<2;Ux a[i]=Yg(a[2*i],a[Q7{0,1,8,9,4,5,12,13})+Yg(a[2*i],a[Q7{2,3,10,11,6,7,14,15})Ut Yg(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yg(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zz bd(L*o,Xf*t,Yo*ix,S n){Z7<n;i+=8)*Yk(o+i)=(VF)qu(t,*(Wh*)(ix+i));}AI VF h5(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Yr(t+200.5f,VI)-200;VF r=(t-Yr(n,VF))*.693147181f;U(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF h6(VF x){VI i=W0 x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;U Yr((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI L hs(VF s){U s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI L hm(VF s){L x=s[0]P i=1;i<8;Ux x=V x,s[i])Ut x;}Zx xo{L ei=50;J3 qH=511;W8 qS Xn Xn,qF Xn Xn,vm Xn,es Xn,el Xn,fl Xn,qQ[512*Ks;L*al,*be,*g,*z5,*tm;Uv dj;S KS=0,K=0;Ys)S ra Xn,ca Xn H t9 J,ej J,xr=10,kf=1,zt J,rb J,qM[He,qJ[He,mu=1,cr=0,t0=Jc ek=0,qj J,k0=-1;Yp>in[He,vp[He;Zx h7{S a,b;Uv f,h;};Zl<h7>pr;Uv em,en;S fa[He;Zz fb(Yo*p){qM[0]=0 Xg)qM[Va=qM[k]+qR[Uh];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Va+x6[Uh]Ws bg(Y b){xr=b;Us(qS,0,Yx qS);Xf c=xr*.01,d=-Hc*xr/kf;Y8){W8 x Xn P j=0;j<512;j++)x[j]=-80;F Zq x[j]=c*K7)-b;F Z2 j+=8)*Yk(qS[i]+j)=h5(*Yk(x+j))P j=N;j<512;j++)qS[Vp=0;qS[i][i]=0;}Z7<512;Ux Qe<512;j++)qF[j][i]=qS[Vp;nh=0 Ws bh(Y qn Wq u=100*qn;F Zq t9[j]*=kf/u;kf=u Ws q8(Y qn){kf=100*qn;Z8<=N Vv in[k]Ui,vp[k]Ui Wi in[Qd].Z1 j),vp[Jh+1].Z1 j);Yp>fr;K=0 Xg){Vw)fr.Z1 Zt)P Uj E fr.Xm)Zt=K++;Yq Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(Wj*(N+1);dj.Xs 5*z+16,0);L*p=dj.Vf;p+=(-Qr)p/4)&7;al=p;be=al+z;g=be+z;z5=g+z;tm=z5+z;fa[0]Yt Zq fa[j+1]=fa[j]+(Jh-Qd+8)/8*8;em.Xs fa[N]+8,0);en=em;pr.clear(Vs a++)F b:xt[a])if(hi[a]>=lo[b])pr.Z1{a,b,Uv((hi[a]-lo[a]+8)/8*8,1),Uv((hi[b]-lo[b]+8)/8*8,1)})Yy(t9,N,0.)Yy(zt,N,1.);k0=-1;}L at(Jb,S j)Q4 al[k*KS+Ua*be[k*KS+Ua Ws eo(){X4 u=mu*qv/kf;Xb pt[508],pq[508];pt[0]=pq[0]=0 Xg)pt[Va=pt[k]+qM[k],pq[Va=pq[k]+qJ[Va;fill(en.Zy,en.W6,0.f)J1 jd=Y7 j,T Uv&v){L*x=&en[fa[j]]V1 Zr<v Y4;i Ju a;Zw&a,&v[i],Jr;a=h6(a);VF b;Zw&b,x+i,Jr;b+=a;Zw x+i,&b,Jr;}}Zg W&e:pr)jd(e.a,e.f),jd(e.b,e.h)Wi{S l=Qd,h=Jh+1;rb[j]=u*(Q6*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);ej[j]=t9[j];Xf*x=&en[fa[j]];L*y=tm+Zt;Yd=l;k<h Vv y[k*KS]=x[k-l];}W8 a0 Xn,a1 Xn,a2 Xn Yy(a0,512,-1e30f)Yy(a1,512,0.f)Yy(a2,512,0.f);cr=0 Xg){Vw)a0[Ua=-1e30f,a1[Ua=a2[Zt]Yt Uj)if(Kc>1e-3)a0[Ua=xr*(rb[j]+t9[j]),a1[Ua=xr*u*Q6,a2[Ua=xr*u*qR[j]X k<=k0)B Xf t=qM[k],q=qJ[Va;VF x=VF{}-1e30f,*b=Yk(z5+Uw*m=Yk(tm+k*Wj;Jn w=(Yk a0)[i]-(Yk a1)[i]*t-(Yk a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}L c=hm(x);cr+=c;Jn y=b[i]-c;b[i]=h5(y<-ei?VF{}-ei:y);}}}Zz jb(S r){bd(qQ+r*KS,qF[ra[r]],ca,K)Ws rc(S c){W8 t Xn;bd(t,qS[ca[c]],ra,K)P Vr++
)qQ[r*KS+c]=t[r]Js ct(X4*l,Y*gr){++ek;Y z=cr;Yo n=K/8,s0=V k0,0)P Z2 j Ju x;Jk x[i]=j+i<N?L(xr*(l[j+i]-ej[j+i])):0.f;*Yk(el+j)=h5(x);}Us(es,0,Yx es)Yy(ra,512,qH)Yy(ca,512,qH)Wi if(Qd<=s0&&Jh>=s0)es[Ua=el[j],J8=J9=j;F Vr++)jb(r);Yd=s0;k<N Vv{VF*Hp*G=Yk(g+Uw*b=Yk(z5+Uw*e=Yk es,s{}X k>s0||k0<0 E k>s0)V2:in[k])es[Ua=el[j];Xk)G[i]=b[i]*e[i]C k==s0){Xk)s+=Hk=k0<0?G[i]:(Yk vm)[i]U6{Vw)Hs+Zt*KS,0,K*4)P Uj)J8=j,jb(Zt);Uu qK=Yk(al+(k-1)*KS)P Vr Ju v[8]={};Xf*m=qQ+r*KS;Xk,m Ju p=qK[i];v[0]+=*Yk m*p;v[1]+=Vz+Jl[2]+=Vz+2*Jl[3]+=Vz+3*Jl[4]+=Vz+4*Jl[5]+=Vz+5*Jl[6]+=Vz+6*Jl[7]+=Vz+7*Wj*p;}s+=A[r/8]=h4(v)*G[r/8];}Vw)K0)P Uj)J9=j,rc(Zt);}L t=hs(s);z+=log(t);t=1/t;Xk)Hk*=t;}F c=0;c<K;c++)be[(Uf)*KS+c]=ra[c]!=qH;Yd=Uf;k>s0;k--){V2:in[k])K0)P j:vp[k])J9=j,rc(Zt);W8 buf Xn;VF*A=Yk(be+(k-1)*Wj,*x=Yk(be+Uw*G=Yk(g+Uw*y=Yk buf,s{};Xk)y[i]=x[i]*G[i],Hk=VF{}P Vr Ju b=y[r/8]X hs(b)Jq)B VF c[8]P q=0;q<8;q++)c[q]=VF{}+b[q];Xf*m=qQ+r*KS;Xk,m+=8)Hk+=*Yk m*c[0]+Vz+Wj*c[1]+Vz+2*Wj*c[2]+Vz+3*Wj*c[3]+Vz+4*Wj*c[4]+Vz+5*Wj*c[5]+Vz+6*Wj*c[6]+Vz+7*Wj*c[7];}Xk)s+=Hk;L t=1/hs(s);Xk)Hk*=t;V2:in[k])Hs+Zt*KS,0,K*4)P j:vp[k])J8=j,jb(Zt);}Us(fl,0,Yx fl)Wi gr[j]=Kc>1e-3?-Kc:0,z-=xr*(Kc>1e-3?Kc*l[j]:0);Yd=s0;k<=N;k++E k>s0)Vw)gr[j]+=fl[Ua,fl[Ua=0;if(k==N)Y9;VF*Hp*b=Yk(be+Uw*v=Yk fl,s{};Xk)s+=Hk*b[i];L t=1/hs(s);Xk)b[i]*=t;if(k>k0)Xk)v[i]+=Hk*b[i];}U z/xr;}J3 qL=12;Y sH[qL]J,yH[qL]J,rH[qL]R nh=Wr ur(S fc,Y h8 Wq gr J,d J,l2 J,g2 J,f=ct(t9,gr),cy=0;W ep=[&](X4*a,X4*b Wq s Yt Zq s+=a[j]*b[j]Ut s;}P it=0;;it++){cy Yt Zq cy+=fabs(gr[j]Q9 cy<h8||it>=fc)Y9;Y aa[qL]R m=I nh,qL);X1(gr,N,d)P t=1;t<=m;t Q3 h=(nh-t)%qL;aa[h]=ep(sH[h],d)*rH[h]Wi d[j]-=aa[h]*yH[h][j]Js c=.5/xr;if(m Q h=(nh-1)%qL;c=1/(rH[h]*ep(yH[h],yH[h]));}F Zq d[j]*=c;F t=m;t;t--Q h=(nh-t)%qL;Y b=ep(yH[h],d)*rH[h]Wi d[j]+=(aa[h]-b)*sH[h][j]Js gd=ep(gr,d),mx Yt Zq mx=V mx,fabs(d[j])Q9 gd<=0 E!nh)Y9;nh=0;B}Y st=Jd 10/xr/mx),f2=Jc tr=0 Zg;tr<8;tr++,st*=.35){F Zq l2[j]=t9[j]-st*d[j];f2=ct(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Y9 C tr==8 E!nh)Y9;nh=0;B}S h=nh%qL;F Zq sH[h][j]=l2[j]-t9[j],yH[h][j]=g2[j]-gr[j]H sy=ep(sH[h],yH[h]Q9 sy>1e-12)rH[h]=1/sy,nh++;X1(l2,N,t9);X1(g2,N,gr);f=f2;}ct(t9,gr)Ut cy Ws fd(L kj){M L c[Ks,d[Ks Wi{L*x=&em[fa[j]];Xf*a=al+Zt,*b=be+Zt;Yd=Qd;k<=Jh Vv x[k-Qd]=k>k0?a[k*KS]*b[k*KS]:0;}Hi&e:pr){Yo a=e.a,b=e.b;if(zt[b]<=1e-3)B Yo la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xf da=1-zt[a]X zt[a]<=1e-3){fill(e.h.Zy,e.h.W6,1.f);B}L t=0,u=0,q=da,v=da;Xf*ma=&em[fa[a]],*mb=&em[fa[b]];Z8<=hb-lb Vv t+=c[k]=mb[k]/e.h[k];Z8<=ha-la Vv q+=d[k]=ma[k]/e.f[k];Xf ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=V ha,hb);k>=la;k--E k<=ha){L&f=e.f[k-la];f+=((ti>0?V 1e-4f,u*ti):1.f)-f)*kj C k>=lb&&k<=hb)u+=c[k-lb];}Yd=I la,lb);k<=hb;k++E k>=lb){L&f=e.h[k-lb];f+=((qi>0?V 1e-4f,v*qi):1.f)-f)*kj C k>=la&&k<=ha)v+=d[k-la];}}}Zz yp(Y kj){Xb o J,p J;W8 a1 Xn={},a2 Xn={}Xg){Vw)a1[Ua=a2[Zt]Yt Uj)a1[Ua=Q6,a2[Ua=qR[j];o[k]=Uh=0;if(k<=k0)B VF x{},y{},*Hp*qP=Yk(be+k*Wj;Jn w=Hk*qP[i];x+=w*(Yk a1)[i];y+=w*(Yk a2)[i];}Uh=hs(x);o[k]=hs(y)Js t=k0<0?0:t0;Yd=k0+1;k<=N Vv{qM[k]+=(t-qM[k])*kj;if(k<N)t+=o[k];}t=0;Yd=Uf;k>k0;k--){t+=Uh;qJ[k]+=(t-qJ[k])*kj;}}Y dk(S qB,S fc,Y h8,L kj Wq e Yt r=0;r<=qB;r++){eo();e=ur(fc,h8)X r<qB)fd(kj),yp(.8);}U e;}Hf h9{Kd>Zx St{Zm b[WN];L v,cz,qf;S zn;};Y6 L NO=-1e30f;W8 nt Xn,Oc Xn,BT[64][256],LS[513*Ks R LK=0;D Wp P8[256][8];Xf*LP[513];Uv dm;L mb[513];Zl<Zl<D>>uu;Uv cs,z5;Zl<D>ci,
f8,hk;Uv sk,p6;Zl<array<L,1>>dum;Y occ=.8;L eps=1e-4,wbe=1,er=1;ll bi=0,et=0,sa=0,eu=0,rd=Wr qk=-1,dn=0;Yp>dq,x9;Y vn=-1;Y ju=0,rs=0,rw=1e-9;S xm=80,RR=1,RS=5;Y RQ=0;Zl<Wp>bl;Y RT=3,j4=.3,kj=.6;Uv ew,re;W8 L1 Xn Xn,L2 Xn Xn;Zz xv(){ftz()P m=0;m<256;m Q3 n=0;Jk if(m>>i&1)P8[m]Ku=i Zg;n<8;)P8[m]Ku=0;}}Zz v3(T xo&G,S xa){Yo KS=G.KS;ew.Xa(Zn(Wj*(N+2)+8);re.Xa(ew Y4);M L y[Ks,z[Ks Wi{S l=V Qd,xa-1),h=Jh+1;if(l>=h)B L s=Jc n=0;Yd=h;k>l;k--E k<h)s+=G.at(k,j);L q=I 1.f,V 0.f,s));y[n]=V q,eps);z Ku=V 1-q,eps);}Z7<n;i Ju a;Zw&a,y+K9);Zw y+i,&a,Jr;Zw&a,z+K9);Zw z+i,&a,Jr;}Xk)ew[(h-i)*KS+G.Ua=y[i],re[(h-i)*KS+G.Ua=z[i];}}Kd>OX Zz ft(xo&G,S qS){Yo K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;Kq.mu;uu.Xs N,{}Q9 qS>9999){Hi*v:{&cs,&sk,&p6}Ke(10*qS)Zg W*v:{&ci,&hk}Ke(10*qS);}v3(G,0);{Xf c=G.xr*.01,d=-Hc*G.xr/G.kf;Y8)F Zq L2[j][i]=L1[Vp=c*K7)-L(G.xr);}Qz<W9>>ja,nx;if(qS>9999)Hi*v:{&ja,&nx}Ke(5*qS);ja.Xs 1,W9>{});L qf Yt Zq qf+=Q6;ja[0].qf=qf;ja[0].zn=K;Ys)S ag[Ks,ca[Ks Yy(ag,520,Ka)Yy(ca,520,Ka)H x5=.2,q6=30;L ex=0;Z7<512;Ux L1[Ka][i]=L2[Ka][i]=0 Yy(LS+K*LK,K,0.f)H t0=ju>0?Xc:0,ds=0;ll dw=bi;bl.Xs N+1,0)X xm)Yd=0,l=N;k+2<N Vv if(RQ>0?(Uf-k<=RQ*l&&l-(Uf-k)>=5)||l-(Uf-k)>=xm:(k+1)%xm==0)bl[k]=1,l=Uf-k;M Zm pm Xn[WN];Zm qL[WN];Z5 pc Xn;Zx MQ{L sc;D id;};Zl<MQ>mq Xg){V2:G.vp[k])if(ag[G.Ua==j)ag[G.Ht r=G.Zt;ag[r]=j;W8 t Xn;bd(t,L2[j],ca,K)P c=0;c<K;c++)LS[c*LK+r]=t[c];}F Xh)qL[w]Yt j:G.vp[Va)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xf Ts=G.qM[Va;T Zn n=ja Y4;L fe=0;{S c=0 Qg<n;q+=1+n/64)fe+=ja[q].qf,c++;fe/=c C ju>0&&k>40&&!(k&7)&&bi>dw Wq now=Xc,wv=(now-t0-ds)/(bi-dw),x0=ju-now;F i=k;i<N;Ux if(bl[i])x0-=rs/rw*(N-i-1);qS=I 45000.,V 3000.,x0/(N-k)/V wv,1e-9)));}L ey=0,bj=0,dl Xn;Xf*be=G.be+k*G.KS,*Kr P Vr Q3 j=ag[r];pc[r]=Zo if(j==Ka){nt[r]=NO;Oc[r]=dl[r]=0;B}L w=ly[r]-er*L(G.xr*(G.t9[j]+G.rb[j]));dl[r]=ln[r]-w;ey+=w;Oc[r]=cc*qR[j];bj=V bj,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Q6*Ts-L(qR[j])*Q6+qR[j]*fe)P Xh)pm[r][w]Yt p:kr[j])if(hi[p]>=k E lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=true;Yq nt[r]=NO;}}F g=0;g<n32;g++){L*t=BT[g];t[0]Yt m=1;m<256;m Q3 l=Uo(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z5.Xa(n)Yy(mb,K+1,NO);mq Ui;et+=n Qg<n;q++){Kj[q];T D Wp*y=(T D Wp*)s.b;L Kl,d Yt g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];L x=s.v+ey+((a+b)+(c+d))-cc*(s.cz-Ts)*s.qf,dp=fe-s.qf;Zm m Yt Xh)m|=qL[Jo __builtin_expect(m!=0,0)Q ne=0,r Yt Xh){Zm z=qL[Jo z)ne+=__builtin_popcountll(z),r=w*64+Vx(z);}z5[q]=NO;if(ne==1)mq.Z1{x+nt[r]+LS[s.zn*LK+r]+dp*Oc[r],D(q<<9|r)});B}z5[q]=x;x+=V 0.f,dp*bj)X x>mb[s.zn])mb[s.zn]=x;}L Qy=NO,mk[513]P c=0;c<=K;c++E mb[c]<=NO)B VF x=VF{}+NO;Ha*nz=(Uu)nt;Hu+nz[i];x=y>x?y:x;}mk[c]=hm(x);Qy=V Qy,mb[c]+mk[c]);}Hi&x:mq)Qy=V Qy,x.sc);X4 zt=qS/(1-x5);Zn xq=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,qS/16)));L ba=-1e20f;if(Qy<=-1e25f){qk=-1;U;}W ff=[&]Qr q,L th,L*os,D*oi)AL{Kj[q];Xf bs=z5[q],dp=fe-s.qf,tp=bs+V 0.f,dp*bj);Xf*p=LP[s.zn]R o=0 Zg;tp+p[0]>th;p+=24){VF sc=bs+*(Uu)p+dp*((Uu)p)[1];VI sl=((Wh*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(T VX*)s.b;wd=Yg(bb,ix)U6 Jk wd[i]=((Yo*)s.b)[ix[i]]R m=m6(W0(sc>th))&~m6(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Yr(pb,VI);VF a=Yg(sc,pv);VI b=Yg(sl|S(q<<9),pv);Zw os+o,&a,Jr;Zw oi+o,&b,Jr;o+=__builtin_popcount(m);}U o;}P att=0;;att++,q6*=2){Xf wl=n*20<zt||att>4?-1e20f:Qy-q6;dm.Xa(Zn(K+1)*(K+16)*3+64);L
*lp=dm.Vf;lp+=(-Qr)lp/4)&7;F c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xf w7=wl-mb[c];Zx E2{L k;S r;}e[Ks R m=0;Ha*nz=(Uu)nt;if(mk[c]>w7)Hu+nz[i]P z=m6(W0(y>V w7,-1e25f)));z;z&=z-1 Q r=Uo(z);e[m++]={y[r],i*8+r};Qo m>24)sort(e,e+m,[](T E2&a,T E2&b){U a.k>b.k;});Yq F a=1;a<m;a++){E2 x=e[a]R b=a Zg;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}F a=0;a<m;a+=8,lp+=24)Jk{Z5 u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jk lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 C n*20<zt){q6=60;Y9;}p6 Ui;M L os[1024];M D oi[1024]V1 q=xq/2;q<n;q+=xq E z5[q]<=NO Uc m=ff(q,wl,os,oi);Z7<m;Ux p6.Z1 os Qc;}for(Zn q=xq/2;q<mq Y4;q+=xq)if(mq[q].sc>wl)p6.Z1 mq[q].sc);Zn rk=zt/xq;if(p6 Y4>rk+1){Qi+rk,Vt;ba=p6[rk];q6=V 4.,1.3*(Qy-ba)+1);Y9 C wl<=-1e19f){q6=60;Y9;}}T Zn sb=2*Zn(zt)+64*(K+16)+1024;if(cs Y4<sb)cs.Xa(sb),ci.Xa(sb);Zn nc=0;W yq=[&]Qr to){p6.Xs cs.Zy,cs.Zy+nc);Qi+to,Vt;ba=p6[to];Zn m=0 V1 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>ba;}nc=m;}Qg<n;q++E z5[q]>NO)nc+=ff(q,ba,&cs[nc],&ci[nc]Q9 J0);}Hi&x:mq)if(x.sc>ba){cs[nc]=x.sc;ci[nc++]=x.id;if(J0)C nc>1.25*zt+64)yq(zt);eu+=nc X!nc){qk=-1;U W5 lg=8;X7(1u<<lg)<nc*2)lg++;f8.Xs 1u<<lg,0);nx.Xa(nc);hk.Xa(nc);sk.Xa(nc);D m=0;Xf fa=ex;L mx=NO V1 c=0;c<nc;c++){T D id=ci[c],r=id&511;Kj[id>>9];Yo j=ag[r]X pc[r]){Zm z Yt Xh)z|=pm[r][Jo z)B}W9>&t=nx[m]P Xh)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];M T Zm mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,Jp,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zm h=r*0xFF51AFD7ED558CCDull;F Xh)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=Jp;D x=h>>(64-lg),tg=h&255;Xf v=s.v+LS[s.zn*LK+r]-cc*Q6*s.cz-fa;S at=-1 Zg;f8[x];x=(x+1)&((1u<<lg)-1)E(f8[x]&255)!=tg)B D i=(f8[x]>>8)-1;T W9>&o=nx[i];Z5 e=o.zn==S(r)P Xh)e&=o.b[w]==t.b[w]X e){at=i;Y9;Qo at>=0){sa++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=V mx,v);B}t.v=v;t.cz=s.cz+qR[j];t.qf=s.qf-Q6;t.zn=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=V mx,v);f8[x]=++m<<8|tg C!m){qk=-1;U;}x5=.7*x5+.3*I.75,1-Y(m)/nc)X m>1.1*qS+64){p6.Xs sk.Zy,sk.Zy+m);Qi+qS,Vt;L c=p6[qS];D o=0 Zg D Zr<m;Ux if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bi+=m;nx.Xa(m);uu[k].Xs hk.Zy,hk.Zy+m);ex=mx;ja.Ud(nx)P j:G.vp[k])if(ca[G.Ua==j)ca[G.Ht c=G.Zt;ca[c]=j;bd(LS+c*LK,L1[j],ag,K)C bl[k]Wq a=Xc;bk<WN>(G,k,ja);a=Xc-a;ds+=a;rs+=a;rw+=N-k-1;}}cu<WN>(ja);}Kd>Zz bk(xo&G,Jb,Zl<W9>>&ja){Yo K=G.K;Kq.mu,Ts=G.qM[Va;Xf*Kr,*be=G.be+k*G.KS;M L dl Xn R ez Xn Yy(ez,512,-1)Wi if(Qd<=k&&Jh>k)ez[G.Ua=j;F Vr++)dl[r]=ez[r]<0?0:ln[r]-ly[r]+er*L(G.xr*(G.t9[ez[r]]+G.rb[ez[r]]));Uv sc(ja Y4);L Qy=NO Qg<ja Y4;q++J5&s=ja[q];L x=s.v-cc*(s.cz-Ts)*s.qf+wbe*log(be[s.zn]+1e-30f)P e=K1=s.b[e];b;b&=b-1)x+=dl[e*64+Vx(b)];sc[q]=x;Qy=V Qy,x)Js rg=0;M L fl Xn;Us(fl,0,Yx fl);Us(G.vm,0,Yx G.vm);G.t0=0 Qg<ja Y4;q++Wq w=j4*(sc[q]-Qy)X w<-12)B w=exp(w)J1&s=ja[q];rg+=w;G.vm[s.zn]+=w;G.t0+=w*s.cz;F e=K1=s.b[e];b;b&=b-1)fl[e*64+Vx(b)]+=w;}F Vr++)G.vm[r]/=rg;G.t0/=rg Yy(G.zt,N,1.)Wi if(Jh<=k)G.Kc=0;Xz Qd<=k)G.Kc=V 0.,1-fl[G.Ua/rg);G.k0=k;G.nh=Wr dt=G.t0-G.qM[Va P m=k+1;m<=N;m++)G.qM[m]+=dt*Y(N-m)/(N-k-1.);G.dk(RR,RS,RT,kj);v3(G,k+1);}Kd>Zz cu(Zl<W9>>&ja){Yp>id(ja Y4)V1 Zr<id Y4;Ux id[i]=i;S kp=min<S>(id Y4,60);X2(id.Zy,id.Zy+kp-1,id.W6,[&]Yw{U ja[a].v>ja[b].v;});qk=vn=-1;F q=0;q<kp;q++){Yp>r(N);D c=id[q];Yd=N;k--;){D x=uu[k][c];r[k]=x&511;c=x>>
9 Js g=0,e=0,t=0,co=jj Xg E k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x6[r[k]];t+=qR[r[k]]Js f=(jq+g)/(jq+100.*(Uf))*100*exp(-co*qv-Hc*e)X f>vn)vn=f,x9=r,dn=g;if(co<=qP&&f>qk)qk=f,dq=r;}}Zz go(xo&G,S qS){G.K<=128?ft<2>(G,qS):G.K<=256?ft<4>(G,qS):ft<8>(G,qS);}};Xb KMX=.3;M xo gd;M h9 bm;Wf e0(qc&ja,Y ju Wq se=tv;tv=0;Yp>p(N);Y8)p[i]=i;sort(p.Zy,p.W6,[]Y0 Q x=lo[a]+hi[a],y=lo[b]+hi[b]Ut x<y||(x==y&&a<b);});gd.q8(1/(jq+88.*(Uf))Q9 gd.K>(gd.pr.Xm?KMX+.2:KMX)*N)O bm.xv();gd.fb(p.Vf)H Qy=-1;Hm<6;z6++E z6){gd.fb(bm.x9.Vf);gd.k0=-1 Yy(gd.zt,N,1.);gd.bh(1/(jq+bm.dn));}gd.bg(20);gd.dk(z6?3:6,12,8,.6);bm.ju=z6?ju:0;F w=z6?30000:100;;w*=10){bm.go(gd,w)X!bm.x9.Xm||w>3000)Y9 C bm.x9.Xm)Y9;if(bm.qk>Qy){Qy=bm.qk;ja.xv(bm.dq);qp(ja)C(z6&&Qy>0)||Xc>ju)Y9;if(bm.qk<0)gd.mu*=1.5;}bm.uu Ui X Qy>0)tv=se;U Qy>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X4 TL=atof(envs("ROUTE_TL","4.75"));RNG zj(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fm();N Wt;L0=zd();qP=zd();Qv.Xa(N);qR.Xa(N);x6.Xa(N);dx.Xa(N);jq=0;Y8){Qv[i]=w1();qR[i]=zd();x6[i]=zd();dx[i]=zd();jq+=Qv[i];jj+=x6[i]*L0+qR[i]*dx[i];}SR.Xs(Zn)N*N,0);{ux()V1 Zr<Qr)N*N;Ux{Zj h=(Zj(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(D Qw 35)*1111+h%1111)|((h Wz)%1001<<17);}}S qQ Wt;xt.Xs N,{});kr.Xs N,{})P e=0;e<qQ;e++Ue Wt-1,v Wt-1;xt[u].Z1 v);kr[v].Z1 u);}lo.Xa(N);hi.Xa(N);Y8){lo[i]Wt-1;hi[i]Wt-1;}qA=jq+100.0*(Uf);qv=Un/Q1)qP;j8();Y8)ys[i]={S(qR Qc,Qn}H wm Yt a=0;a<N;a++Wq m Yt b=0;b<N;b++)m=V m,sv(Kt);wm+=m;}v6=V Un,jq+0.7*wm);c4=.15;u3();jk(Un/v6);zy();Yp>c2=ky([](S,Kf uz(v);}Q9 c2.Xm||!zx(c2)){Zl<Wp>ng(N,0);c2 Ui;fn(ng,0,&c2)C!zx(c2))U 1;qc ja;ja.xv(c2);qp(ja)X N>=2){e0(ja,TL*.5);{S vo=0;U2)vo+=hi[i]-lo[i];zv.xx=vo>.26*N*N&&qQ<2*N;Y vh=N>=150&&vo>.22*N*N&&qQ<3*N?.95:.95;cl(ja,zj,TL*(N<50?.962:vh),.7);ja=Jj?ja:jc;if(N>=50&&!Jj Wq tm=Xc X fj.n)fj.ur(ja,I TL*.985,tm+TL*0.05));}}qc s=Jj?ja:jc;t7(s,TL*0.994)X!Jj&&Xc<TL){s=jc;t7(s,TL);}}D hs Yt x:jc.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\n",wallT(),kd,hs,vd.at)Ut 0;}
