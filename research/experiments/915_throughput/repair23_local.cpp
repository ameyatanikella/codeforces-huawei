#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <functional>
#include <limits>
#include <numeric>
#include <queue>
#include <string>
#include <vector>
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O1")
#define HX _Pragma("GCC optimize(\"O3\")")
#define LX _Pragma("GCC optimize(\"O1\")")
#define CW __attribute__((__optimize__("O1"),__noinline__))
#define OX __attribute__((__optimize__("O3")))
#else
#define HX
#define LX
#define CW
#define OX
#endif
using namespace std;using ll=long long;static chrono::steady_clock::time_point T_START;static clock_t CPU_START;static bool CPU_BUDGET=false;typedef int VI __attribute__((vector_size(32)));typedef unsigned VU __attribute__((vector_size(32)));typedef float VF __attribute__((vector_size(32)));typedef short VH __attribute__((vector_size(32)));typedef long long VL __attribute__((vector_size(32)));typedef short VS __attribute__((vector_size(16)));typedef unsigned char VB __attribute__((vector_size(8)));typedef int VX __attribute__((vector_size(32),aligned(4)));
#define AL __attribute__((always_inline))
#define AI AL static inline
#if defined(__x86_64__)
#if !defined(__clang__)
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#endif
AI VI qx(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}AI VI f5(const void*p_,VI i_){return(VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}AI unsigned tb(VI x_){return __builtin_ia32_movmskps256((VF)x_);}AI bool ni(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
#else
AI VI qx(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}AI VI f5(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}AI unsigned tb(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}AI bool ni(VH x_){VL y_=(VL)x_;return!(y_[0]|y_[1]|y_[2]|y_[3]);}AI void ftz(){}
#endif
#if defined(_WIN32) || defined(MOCK_WIN)
#ifdef _WIN32
extern "C" __declspec(dllimport)int __stdcall GetProcessTimes(void*,void*,void*,void*,void*);static double processCPU(){uint64_t c=0,e=0,k=0,u=0;if(!GetProcessTimes((void*)(intptr_t)-1,&c,&e,&k,&u))return-1.0;return(double)(k+u)*1e-7;}
#else
#include <sys/resource.h>
static double processCPU(){rusage r;if(getrusage(RUSAGE_SELF,&r))return-1.0;return r.ru_utime.tv_sec+r.ru_stime.tv_sec+1e-6*(r.ru_utime.tv_usec+r.ru_stime.tv_usec);}
#endif
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;static double lastWall=-1.0,lastCPU=0.0;if(wall-lastWall>0.005){double c=processCPU();lastCPU=c>=0.0?c:wall;lastWall=wall;}static double used=0.;used=max(used,lastCPU+(wall-lastWall));return max(used,.5*wall);}
#else
static double elapsed(){double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;return max(cpu,wall*(4.75/4.82));}
#endif
#define R for(int
#define Y double
#define S int
#define V return
#define C const
#define B static
#define M continue;
#define Zh ;for(
#define E float
#define Zj uint32_t
#define D unsigned
#define Zl vector
#define Zm false;
#define Zn size_t
#define Zo uint64_t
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
#define Z0 push_back(
#define Z1 elapsed()
#define Z2 j=0;j<N;
#define Z3 u=0;u<N;u++)
#define Z4 inline
#define Z5 qc&s
#define O V Zm
#define Z7 R k=0;k
#define Z8 R Zq
#define J ){S
#define Ya C Z5,C qu&m
#define Yb Z5,C qu&m
#define Yc C Z5
#define Yd R k
#define Ye V true;
#define Yf S a=m.a,b=m.b,c
#define Yg bool
#define Yh __builtin_shuffle
#define P ;R
#define Yj s.PO
#define Yk s.q5
#define Yl -numeric_limits<Y>::infinity()
#define L ){if(
#define Yn (VF*)
#define Yo s.PP
#define Yp Zl<S
#define Yq else
#define Yr C S
#define Ys __builtin_convertvector
#define Yt alignas(32
#define Yu =0;R
#define Yv break;
#define Yw 524287)
#define Yx while(IN[IP]>='0'&&IN[IP]<=
#define Yy a=m.a,b=m.b,c
#define T ;}if(
#define Y0 sizeof
#define Z min(
#define Y2 ;fill_n
#define Y3 [&](S
#define U ;S
#define Y5 B Z4
#define I max(
#define Y7 .size()
#define Y8 B constexpr
#define Y9 (S a,S b
#define Xa Z8<N;i++
#define Xb ;Z7<N;k++
#define Xc resize
#define Xd B Y
#define Xe r.qh
#define Xf C E
#define Xg w=0;w<WN;w++
#define Xh B Zz
#define Xi B S
#define Xj empty()
#define Xk [512]
#define Xl F[k]
#define Xm Z8<n;i++
#define Xn 131071)
#define Xo s.at
#define Xp s,m)
#define Xq qg.qm
#define Xr .001*s.qn
#define H ;Y
#define Xt assign(
#define Xu clamp(
#define Xv int16_t
#define Xw second
#define Xx N;k++
#define Xy Y zr,Y qf,Y
#define Xz &65535
#define X0 >>19)*.000002
#define X1 Yq if(
#define X2 >>17)
#define X3 copy_n
#define X4 m.c
#define X5 Yk[v]
#define X6 nth_element
#define X7 short
#define X8 C Y
#define X9 Y qf,Y qa
#define Va qg.qr[u]
#define Vb m.a
#define Vc F[i]
#define Vd k+1]
#define Ve x=F[a],y=F
#define Vf Y0(S)
#define Vg *s.qn-0.002*rv
#define Vh (S)
#define Vi data()
#define Vj (IN[IP++]-'0')
#define Vk while(
#define Vl s.zv
#define Vm v=0;v<N;
#define Vn template
#define Vo zk.qh
#define Vp >>19)
#define Vq IN[IP]==
#define Vr u][v]
#define Vs i][j]
#define Vt Y3 i,S j
#define Vu r=0;r<K;r
#define Vv )P a=0;a<N;
#define Vw p8.end(),greater<E>())
#define Vx m.b
#define Vy zk.qr()
#define Vz m.xe
#define V0 R j:kn[k]
#define V1 __builtin_ctzll
#define V2 Y5 Yg
#define V3 Zh Zn
#define V4 *Yn(m
#define V5 .clear()
#define V6 >>32)
#define V7 R j
#define V8 N-1
#define V9 m.dC
#define Ua Yc,RNG
#define Ub qb::qw
#define Uc qf,qa
#define Ud Yd=a;k
#define Ue Z8<N;++i
#define Uf {0,1,2,3,4,5,6
#define Ug Zt]
#define Uh qr()
#define Ui )M S
#define Uj 1.0
#define Uk swap
#define Ul J u
#define Um X4+1
#define Un p[k]
#define Uo qp(s);
#define Up j:in[k]
#define Uq ;s.zd+=V9;s.Gi+=m.pg
#define Ur Z5,qb&w,RNG&r,Xy qa
#define Us __builtin_ctz
#define Ut )M Y
#define Uu .001+38*Z.01,s.qn)
#define Uv memset
#define Uw s.zd
#define Ux C VF*
#define Uy Zl<E>
#define Uz k*KS),
#define U0 ;V
#define U1 i++)
#define U2 s.Ei+=m.ph;s.k3();
#define U3 B Yg
#define U4 S((
#define U5 ;}Yq
#define U6 hi[v]
#define U7 Yk[u]
#define U8 v:xv[u]
#define U9 ]X v<0)O
#define Wa xn(s,m,1
#define Wb ye[v][Xe(Z nr[v]
#define Wc lo[v]
#define Wd zj(0,V8)
#define We F[i-1]
#define Wf C Yp>
#define Wg m.pg
#define Wh m.ph
#define Wi hi[u]
#define Wj ;k++)
#define Wk s,zk,m
#define Wl s.qn*.001
#define Wm v=0;Yx'9')v=v*10
#define Wn x=F[p1],y=F[p2
#define Wo Y9){V(a<0||b<0)
#define Wp O S
#define Wq C VI
#define Wr P Zr
#define Ws ){Y
#define Wt xz.q0
#define Wu Yj[b]-Yj[a]
#define Wv Yo[b]-Yo[a]
#define Ww ;C Zj qQ=0x1FFFFu;Wg=U4 n1&qQ)
#define Wx char
#define Wy 0;Y
#define Wz ;}Zz
#define W0 =Vh zh()
#define W1 pl[x]+vt[y]
#define W2 (k+1)*G.KS]
#define W3 Uc,q9-1)){kj.wc
#define W4 -Yj
#define W5 (VI)
#define W6 xo.p.Xj
#define W7 KS)*p;v
#define W8 first
#define W9 R Z3
#define Qa -Yo
#define Qb ;memmove
#define Qc >>16
#define Qd (Zj)
#define Qe end()
#define Qf q2&&qe
#define Qg Yt)E
#define Qh St<WN
#define Qi lo[u]
#define Qj }}if(
#define Qk R t=0
#define Ql [i])
#define Qm lo[j]
#define Qn V7=0;j
#define Qo w.xd(s
#define Qp R a=0;a
#define Qq V3 q=0;q
#define Qr J p1=Vb,p2=X4
#define Qs X6(p8.Zy,p8.Zy
#define Qt J Yy=m.j,d=Um
#define Qu Y)Gi*0.001;qH=(Y)Ei*0.001
#define Qw ;Wh=U4 n1 X2+(n2 X2+(n3 X2
#define Qx Wh+=U4 t X2+(z X2)-U4 l X2
#define Qy (Zn
#define Qz ;}S
#define Q0 ps[Xe(xh)]
#define Q1 I 0.,kt.xw-tt)-ts-1.e-12
#define Q2 )X
#define Q3 qu&m
#define Q4 )C{V
#define Q5 []Vh{O}
#define Q6 X!w.q0)Uo Ye
#define Q7 Vt L i<0||j==N)V 0.;S
#define Q8 top
#define Q9 B Zl
#define Ja (Y
#define Jb ++J
#define Jc u,v)
#define Jd x9[j]
#define Je vh.xp(s)
#define Jf S(x9 Ql,Xv(lo Ql,Xv(hi Ql
#define Jg 2*i+1],VI
#define Jh ;Z8<K/8;U1{VF
#define Ji -U4 o1 X2+(o2 X2+(o3 X2
#define Jj qu m X!jx(Wk)Ut d=xn(s
#define Jk X t>qv)Yv Y q1=(t-q6)
#define Jl zs>=0?zs:ve[Vy&4095]/zr
#define Jm ==0
#define Jn 1ULL<<
#define Jo S k
#define Jp ){V
#define Jq 0;S
#define Jr Z 1.,
#define Js w.q3
#define Jt Wj if(k
#define Ju hi[j]
#define Jv Vb=a;Vx
#define Jw vv(s,w
#define Jx Z8<8;U1
#define Jy y==x||y==x+1
#define Jz w]&~s.b[w]X
#define J0 0xD6E8FEB86659FD93ull
#define J1 32)
#define J2 ;}Y
#define J3 ){W
#define J4 ;C Yg
#define J5 )M if(
#define J6 +=8){VF
#define J7 w.zg(m)
#define J8 SR[Qy)a*N+b]
#define J9 Ya J Yy=X4,d7=b-a,d8
#define Ka Wg+=U4 t&Xn+(z&Xn)-U4
#define Kb nc>2*Zn(z2)+256)yu(z2
#define Kc V3 Zq<Qy)N*N;U1 SR[i]
#define Kd 1e-12
#define Ke ;W
#define Kf Q Q
#define Kg Y5 Zz
#define Kh Y8 S
#define Ki Vn<class
#define Kj F[c
#define Kk r.Uh
#define Kl qf*qy
#define Km ra[Ug
#define Kn ca[Ug
#define Ko xu::qH
#define Kp 1]:N
#define Kq z2[j]
#define Kr KS)*c
#define Ks Vn<S WN
#define Kt )v->reserve
#define Ku Z7<N;++k
#define Kv uk+(b-a)
#define Kw C Qh>&s=xs
#define Kx w=0;w<qS;w++
#define Ky a=0,b=0,c=0
#define Kz 56&15)<pn&&na)u=x5[(
#define K0 &](VI q)AL{VI x=qx(qK
#define K1 Q7 x=Vc,y=F[j];D q
#define K2 U0(W1-(q&Yw*Xr+(q X0
#define K3 Xf cc=G.xy*qy/G.kg*G
#define K4 ly=&ey[W2,*ln=&rj[W2
#define K5 520]
#define K6 [n++]
#define K7 ji[u]
#define K8 i,j)
#define K9 ==w.qt
#define Ha (q7&8191)Jm
#define Hb s.zj(Vb,X4)
#define Hc ++z9){Ue Ws qk=-1e6
#define Hd if(Kn==j)Kn=qH,rh(Zt
#define He 0;e<WN;e++)for(Zo b
#define Hf U4 o1&qQ)+(o2&qQ)+(o3
#define Hg O Vz=2;Jv=b;X4=d-1
#define Hh ;Ka l&Xn+(h&Xn);Qx+
#define Hi v;Zw&v,p,Y0 v)U0 v;
#define Hj v=vc[u][Xe(J1]Xz;if
#define Hk i,J1;a=sa(a)*E(occ
#define Hl Ux l=(Ux)(LS+c*LK),
#define Hm true
#define Hn .002
#define Ho copy
#define Hp 506]
#define Hq };Zx
#define Hr F[a
#define Hs for(W
#define Ht &&Xq>=4
#define Hu A[i]
#define Hv pair<S,S
#define Hw zq(s,w
#define Hx R z9=0;z9
#define Hy Z5,qb&w,C
#define Hz A=Yn(al+Uz
#define H0 *qy,-0.5*zo,2.0*zo
#define H1 i=V8;i>=0;i--Ul=p9
#define H2 if(Km==j)Km=qH,Uv(qQ
#define H3 E(sv(K8)+d*E(rv(K8
#define H4 Ug=Ko;V7:G.in[k]J
#define H5 Z8<n8;U1{VF y=l[i]
#define H6 [i]-pl[j]:qo[Vs-vt
#define H7 ;Zj l=sr(x,v),h=sr
#define H8 ,z=sr(y,v)Hh(h X2)
#define H9 s);z7();mr(qe);zw(
Zx RNG{Zo s;explicit RNG(Zo x):s(x?x:88172645463325252ULL){}Zo Uh{s^=s<<13;s^=s>>7;s^=s<<17;V s J2 uni(Jp(Uh>>11)*(Uj/9007199254740992.0)Qz qh(S n Jp Vh(((Uh V6*(Zo)Qd n)V6;}};B C Wx*envs(C Wx*k,C Wx*d){C Wx*v=getenv(k)U0 v?v:d;}Q9<Wx>IN;B Zn IP=0;Xh fo(){IN.Xc(1<<22);Zn jh=0 Zh;;L jh==IN Y7)IN.Xc(IN Y7*2);Zn r=fread(IN.Vi+jh,1,IN Y7-jh,stdin)X r==0)Yv jh+=r;}IN.Xc(jh);IN.Z0 0);}Xh u0(){Vk IN[IP]&&(Vq' '||Vq'\n'||Vq'\r'||Vq'\t'||Vq'\v'||Vq'\f'))IP++;}B ll zh(){u0();ll Wm+Vj;V v;}B Zj vx(){u0();Zj Wm+Qd Vj;v*=1000;if(Vq'.'){IP++;Zj zo=100;Yx'9'){v+=zo*Qd Vj;zo/=10;}}V v;}Xd w5(){u0()H Wm+Vj X Vq'.'){IP++H f=0.1;Yx'9'){v+=Vj*f;f*=0.1;}}V v;}Xi N;B ll L0,qP;Q9<Y>Qv;Q9<ll>qR,x9,dz;Q9<Zj>SR;Q9<Yp>>xv,kk;B Yp>lo,hi;Xd jt,qA;Y5 Zj sr Wo?0u:J8;}Y5 Y sv Wo?0.0:Ja)(J8&0x1FFFFu)*0.001;}Y5 Y rv Wo?0.0:Ja)(J8 X2*0.001;}Y5 Y wr(Y G Jp qA==0?0.0:log(I jt+G,Kd));}Xd qy=Uj;Y5 Y wt(Y G,Y qn,Y dG L qA==0)V 0.0;if(qn>Uj||jt+G+dG<Uj)V wr(G+dG)-wr(G)H x=dG*qn;if(x>=0.05||x<=-0.05)V wr(G+dG)-wr(G)U0 x*(Uj-x*(0.5-x*(Uj/3.0-x*0.25)));}Y5 Y u1(Y z Ws zc=z>-20.0?z:-20.0;zc=zc<0.0?zc:0.0;int32_t w6=(int32_t)(12102203.0f*(E)zc+1064986823.0f);E r;Zw&r,&w6,Y0 r)H v=z>-20.0?Ja)r:0.0;V z>=0.0?Uj:v;}U3 xg;B ll jm;B ll x0(Wf&p){ll sn=0,c=jm;R a:p){c+=x9[a]*sn;sn+=qR[a];}V c;}Xh yv(Wf&p,ll&Gi,ll&Ei){Gi=Ei=0;Z7+1<Xx){Zj v=SR[Qy)Un*N+p[Vd];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Xh d3(Wf&p,Y&G,Y&qH){ll Gi,Ei;yv(p,Gi,Ei);G=(Qu;}Xd d4(Wf&p Ws G,qH;d3(p,G,qH)U0 wr(G)-Ja)x0(p)/Ja)qP-0.002*qH;}U3 z6(Wf&p L(S)p Y7!=N)O Yp>q5(N,-1)Xb L Un<0||Un>=N||q5[Un]!=-1)O q5[Un]=k;}W9{if(q5[u]<Qi||q5[u]>Wi)O R U8)if(q5[u]>=q5[v])O}Ye}Zx ro{S o,p;Xv e,l;};B ro yw Q;B Yp>p9;Xi ku=0;Q9<Zo>kv,km;V2 w7 Y9 Jp(kv[Qy)a*ku+(b>>6)]>>(b&63))&1ULL;}V2 w8 Y9){C Zo*da=&km[Qy)a*ku],*ab=&kv[Qy)b*ku]P w=0;w<ku;++w)if(da[w]&ab[w])Ye O}V2 ua Y9 Jp a!=b&&!w7(a,b)&&I lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!w8(a,b);}CW Xh kb(){Yp>kw(N,0)P Z3 R U8)kw[v]++;p9 V5;Yp>st;W9 if(!kw[u])st.Z0 u);Vk!st.Xj Ul=st.back();st.pop_back();p9.Z0 u)P U8)if(--kw[v]Jm)st.Z0 v)Qz qS=(N+63)/64;ku=qS;Zl<Zo>w9(Qy)N*qS,0),c4(Qy)N*qS,0)P H1[i]P U8){w9[Qy)u*qS+v/64]|=Jn(v%64)P Kx)w9[Qy)u*qS+w]|=w9[Qy)v*qS+w];}}Xa J v=p9[i]P u:kk[v]){c4[Qy)v*qS+u/64]|=Jn(u%64)P Kx)c4[Qy)v*qS+w]|=c4[Qy)u*qS+w];}}kv=c4;km=w9;W yx=[&](C Zl<Zo>&bs,S u){Yp>kn;R Kx){Zo x=bs[Qy)u*qS+w];Vk x J b=V1(x);kn.Z0 w*64+b);x&=x-1;}}V kn;}P round=0;round<4;round++){Yg ju=Zm R H1[i];Yp>d=yx(w9,u)X d.Xj)M Yp>hs;R v:d)hs.Z0 U6);sort(hs.Zy,hs.Qe)U qk=Wi V3 k=0;k<hs Y7 Wj qk=Z qk,hs[k]-Vh(k+1)Q2 qk<Wi){Wi=qk;ju=Hm;}}Xa J v=p9[i];Yp>a=yx(c4,v)X a.Xj)M Yp>ls;R u:a)ls.Z0 Qi);sort(ls.rbegin(),ls.rend())U qk=Wc V3 k=0;k<ls Y7 Wj qk=I qk,ls[k]+Vh(k+1)Q2 qk>Wc){Wc=qk;ju=Hm;Qj!ju)Yv}}U3 fp(C Zl<Wx>&kx,S q6,Yp>*kn=nullptr){Yp>kw(N,0)P Z3 if(!kx[u])R U8)kw[v]++;Zl<Yp>>u2(N+1);priority_queue<Hv>,Zl<Hv>>,greater<Hv>>>ub;W yy=Y3 v,Jo L Wc<=k)ub.push({U6,v});Yq u2[Wc].Z0 v);}P Z3 if(!kx[u]&&kw[u]Jm)yy(u,q6);Yd=q6;k<Xx){R v:u2[k])ub.push({U6,v});u2[k]V5 X ub.Xj)O W[h,v]=ub.Q8();ub.pop(Q2 h<k)O if(kn)kn->Z0 v)P w:xv[v])if(--kw[w]Jm)yy(w,k+1);}Ye}Ki mc,class d5>B Yp>pd(mc ky,d5 d6){Yp>kz(N),bp(N),md;Zl<Wx>kx(N)P Vm++v){kz[v]=kk[v]Y7;++bp[U6];}Ku J qm=0,me=k Zh;me<N;++me){qm+=bp[me]X qm>=me-k+1)Yv}S qk=-1,zu=k?md.back():-1;Y zi=Yl P Vm++v L kx[v]||kz[v]||Wc>k||U6>me||U6<k Ut x=ky(zu,v)X x>zi){qk=v;zi=x;Qj qk<0)V{};md.Z0 qk);kx
[qk]=1;--bp[hi[qk]]P v:xv[qk])--kz[v];d6(qk);}V md;}B Yp>k2(C function<Y(S,S)>&ky Jp pd(ky,[]Vh{});}B Yp>pe(Wf&ft){Yp>uc(N)Xb)uc[ft[k]]=k;V k2(Y3,S v Jp-Ja)uc[v];});}Xd u3=Uj;Xd u4(S v Jp qR[v]Jm?1e18:Ja)x9[v]/Ja)qR[v];}HX B Zj qd Kf;Zx rp{S v;rp(ll x=0):v(S(x)){}operator ll(Q4 v;}Hq qc{Yp>p,q5;rp PO[K5,PP[K5;Zj zv Xk={};ll zd=0,Gi=0,Ei=Wy G=0,qH=0,qn=Uj;Zz k3(){G=(Qu;qn=(jt+G>=Uj)?(Uj/(jt+G)):2.0 Wz jd(Wf&rq){p=rq;q5.Xt N,0);Wd;zd=x0(p);yv(p,Gi,Ei);k3()Wz zj(S a,S c){Ud<=c Wj{q5[Un]=k;PO[Vd=PO[k]+qR[Un];PP[Vd=PP[k]+x9[Un];}Yd=I a-1,0);k<=c Wj u5(k)Wz u5(Jo Ul=Un;zv[u]=k+1<N?qd[u][p[Vd]:0 J2 qC(Q4 wr(G)-Ja)zd*qy-0.002*qH Qz at(Jo Q4(k<0||k>=N)?-1:Un;}Hq qu{S xe=0,Ky,pg=0,ph=0,j=0;ll dC=0;};Kg q8(Yc,Q3 J Yy=X4;S pa=Xo(a-1),x1=Hr],xb=F[b-1],y1=F[b],yc=Kj],nc=Xo(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Ww+(n2&qQ)+(n3&qQ))-Hf&qQ))Qw)Ji);ll OA=Wu,PA=Wv,OB=Yj[c+1]W4[b],PB=Yo[c+1]Qa[b];V9=OB*PA-OA*PB;}V2 ql(J9=c-b+1;if(d7<=d8){Ud<b Wj R y:xv[Xl]J q=Yk[y]X q>=b&&q<=c)O}}Yq{Yd=b;k<=c Wj R x:kk[Xl]J q=Yk[x]X q>=a&&q<b)O}}Ye}V2 vu(J9=c-b+1;Ud<b Jt+d8>hi[Xl])O Yd=b;k<=c Jt-d7<lo[Xl])O V ql(Xp;}Kg u6(Yb J*p=F.Vi+Vb,x=Vx-Vb,y=Um-Vx,t Q X x<y){Zw t,p,Vf*x)Qb(p,p+x,Vf*y);Zw p+y,t,Vf*x)U5{Zw t,p+x,Vf*y)Qb(p+y,p,Vf*x);Zw p,t,Vf*y);}Hb;}Kg vy(Yc,Q3 Qr;S Wn],a=Xo(p1-1),b=F[p1+1],c=F[p2-1],d=Xo(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Ww+(n2&qQ)+(n3&qQ)+(n4&qQ))-Hf&qQ)+(o4&qQ))Qw+(n4 X2)Ji+(o4 X2);ll OM=Yj[p2]W4[p1+1],PM=Yo[p2]Qa[p1+1];V9=(qR[y]-qR[x])*PM+qR[y]*x9[x]+OM*x9[x]-qR[x]*x9[y]-OM*x9[y];}V2 x4(Ya Qr,Wn]P z:xv[x]J q=Yk[z]X q>p1&&q<=p2)O}R z:kk[y]J q=Yk[z]X q>=p1&&q<p2)O}Ye}V2 jv(Ya Qr,Wn]X hi[x]<p2||lo[y]>p1)O V x4(Xp;}Kg wu(Yb){Uk(F[Vb],F[X4]);Hb;}Y5 S ud(RNG&zk L N<=1)V 1;Zo r=Vy;Zj rt=Qd(r V6,ru=Qd r;S lim=(ru<3435973837u)?Z V8,12):(V8)U0 1+Vh(((Zo)rt*Qd lim)V6;}Q9<Yp>>za;B Yp>pk,ji;Xd pl Q,vt Q,qo Kf,jj,u7,k4;Xi q9;Xd bq Kf,c5;B ll d9 Kf;Xi nb Q,mf Q;Xh u8(){W9{S l=0,n=0;ll a Q;R Vm v++)if(u!=v L w7(Jc||U6<=Qi)++l;X1!w7(v,u)&&Wc<Wi)a K6=qR[v]*x9[u]-qR[u]*x9[v];}sort(a,a+n);ll*p=d9[u];p[l]=0;Z7<n;++k)p[l+Vd=p[l+k]+a[k]U x=nb[u]=I l,Qi),y=mf[u]=Z l+n,Wi);ll z8=*min_element(p+x,p+y+1);Yd=x;k<=y Wj Un-=z8;}W9 R Vm v Jb l=I nb[u],nb[v]-1),r=Z mf[u],mf[v]-1)X l>r){bq[Vr=1e5;M}W f=Y3 k Jp d9[u][k]+d9[v][Vd;};Vk l<r J m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yq r=m;}bq[Vr=qy*f(l);}}Xh jo(Y t){jj=.72;u7=.55;k4=.48;q9=4;R u=0;u<N;++u)R Vm++v)qo[Vr=ua(Jc?sv(Jc*t-Hn*rv(Jc-c5*bq[Vr:-1e9;Hx<q9;Hc,Xw=qk;R Z2++j Ws q=z9%2?qo[j]H6[j]X q>qk)Xw=qk,qk=q;X1 q>Xw)Xw=q T qk<-10)qk=0;if(Xw<-10)Xw=qk;Y&x=z9%2?vt[i]:pl[i];x=.55*x+.45*(u7*Xw+(1-u7)*qk);}}}Xh jw(Yc){Hx<2;Hc;R Z2++j L Yk[z9%2?i:j]==1+Yk[z9%2?j:i]Ut q=z9%2?qo[j]H6[j];qk=I q,qk)T qk<-10 Ut&x=z9%2?vt[i]:pl[i];x=(x+qk)*.5;}}}Xh z7(){za.Xt N,{}Vv++a J3&je=za[a]P b=0;b<N;++b)if(ua(a,b))je.Z0 b)U qm=Z 24,S(je Y7));partial_sort(je.Zy,je.Zy+qm,je.Qe,Y3 x,S y Jp qo[a][x]-jj*vt[x]>qo[a][y]-jj*vt[y];});je.Xc(qm);}pk.Xt(Zn)N*24,0);ji.Xt N,0 Vv++a){ji[a]=Vh za[a]Y7;Ho(za[a].Zy,za[a].Qe,pk.Zy+Qy)a*24);}}Zx ue{S qr Q[16];D Wx c6 Q[16][16],ja Q[16];Zz vz(){Xa)Qn<qm;j Jb n=0;Z7<qm Wj if(qr[i][k]>=0&&qr[i][k]!=qr[Vs)c6[Vs K6=k;ja[Vs=n;}}S uf(S i,S j,D ug J n=ja[Vs;V n?c6[Vs[(ug*n)>>8]:j Qz qm=0,qj=Wy ko[16]{};Zz nd(Yc,Y k5 L qm==16 J br=0,ne=-1,mg=Jq rx[
16]{};Z7<V8;++k J3 je=qr[Xl]P j=0;j<16;j++)rx[j]+=je[j]==F[Vd;}Z8<16;i++L rx[i]>ne)ne=rx[i],br=i;if(ko[i]<ko[mg])mg=i;}qj=ne*10>=N*9?br:mg;if(k5<ko[qj])V;}ko[qj]=k5;Ue)qr[Vc][qj]=Xo(i+1);qj=(qj+1)&15;qm=Z qm+1,16);vz();}};B ue qg;Xi zf Q,zl Q;Xi uh Q,x5 Q,na;Xi c7,pn;Xd c8,yz;Xh kc(Ua&zk L N<4)V;Xd ev Q,mh Q;Z8+1<N;++i J a=Vc,b=F[i+1];ev[i]=sv(a,b)Vg(a,b)U mi Yu j=0;j<Xq;j++)mi+=qg.qr[a][j]==b;uh[a]=mi;ev[i]+=c8*(.001+40*s.qn)*mi/16.;mh[i]=ev[i];}na=0;uh[F.back()]Yu Zr if(uh[j]<c7)x5[na++]=j;S c9=((V8)*58)/100;X6(mh,mh+c9,mh+(V8))H thr=mh[c9]U q6=0;Ue L i+1==N||ev[i]<thr||i-q6+1>=16||!Vo(16)){Yd=q6;k<=i;++k){zf[Xl]=i-k+1;zl[Xl]=k-q6+1;}q6=i+1;}}}Xi ps Q,xh=0;Xd y4 Q;Xh k6(Yc){B pair<Y,S>xw Q;S n=0;Z7+1<N;++k J a=Xl,b=F[Vd H v=sv(a,b)Vg(a,b);xw K6={v-I v,y4[a])-k4*vt[b],a};}xh=I 1,Z n,N/10));X6(xw,xw+xh-1,xw+n);Z8<xh;++i)ps[i]=xw[i].Xw;}U3 jx(Ua&zk,Q3,D qe=0){Zo r0=Vy;Zj b0=Qd(r0 V6,b1=Qd r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)J x=Vh(((Zo)b1*Qd N)V6,y;{Yr xb=Yk[ps[((b1 Qc)*Qd xh)Qc]],so=-Vh((xh!=0)&((b1&0xFFFFu)<16384u));x=(xb&so)|(x&~so);}Yr px=F[x];C Zj cs=Z qe?qe:24u,Qd ji[px]);Zo r1=Vy U pw=0;if(qe Ht&&(r1 V6<1073741824u J v=qg.qr[px][Vo(Xq)U9 y=X5;}X1!cs||Qd(r1 V6<687194767u)y=Vh(((Zo)Qd r1*Qd N)V6;Yq{Zj k1=1u+Qd(((Zo)Qd r1*cs)V6 U y5=pk[Qy)px*24+Vo(Vh k1)];y=Yk[y5&0xFFFF];pw=y5 Qc T Jy)O Zo r2=Vy U ry=(qe||Qd(r2 V6<2576980378u)?Z 6,N):N;S kd=1+Vh(((Zo)Qd r2*Qd ry)V6 J4 lt=x<y;Yg sd=(r2&1ULL)!=0;if(pw&&((r2>>40)&3ULL))sd=(pw==2)X qe&&((r2>>42)&7ULL)<3ULL J rz=sd?zf[F[y]]:zl[px];kd=rz Qz a1=sd?x+1:I 0,x-kd+1),b1p=sd?y:x+1,c1=sd?Z V8,y+kd-1):y-1;S b2=sd?Z x,y+kd):I y+1,x-kd+1);Vz=0;Vb=lt?a1:y;Vx=lt?b1p:b2;X4=lt?c1:x;q8(Xp;Ye}if(N>=3&&b1<1073741824u J p1=Vo(N),d=1+ud(zk),p2=p1+d;if(p2>=N)O Vz=1;Vb=p1;X4=p2;Vx=-1;vy(Xp;Ye}Zj rl=Qd(Vy V6 U jh=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)jh=4+Vo(5)U d=ud(zk),i=Vo(N)J4 fw=(Vy&1ULL)!=0;Vz=0;Vb=fw?i:i-d;Vx=fw?i+jh:i;X4=fw?i+jh+d-1:i+jh-1;if(Vb<0||Vx<=Vb||X4<Vx||X4>=N)O q8(Xp;Ye}V2 r3(Ua&zk,Q3,S ki,S ui){Zo r=Vy U x=Vo(N),y X(r&7)<2&&xh)x=Yk[ps[Vo(xh)]]U u=F[x]X(r&24)&&K7)y=Yk[pk[24*u+Vo(1+Vo(Z 12,K7)))]Xz];X1(r&J1 Ht J v=Va[Vo(Xq)U9 y=X5 U5 y=Vo(N)X Jy)Wp a=Z x+1,y),c=I x+1,y)U p=1+Vo(ki),q=1+Vo(ki)X(r&192)Jm)p=zf[F[y]],q=zl[u]X((r>>12)&15)<(D)ui)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U5 b=a+p,d=c+q;if(a<0||b>=c||d>N)Hg;m.j=c;W bt=Vt J x=Xo(i-1),y=Xo(j-1),v=Xo(i),w=Xo(j)H7(y,w),t=sr(x,w)H8;};bt(a,c);bt(b,d);V9=(Yj[d]W4[b])*(Yo[c]Qa[a])-(Yo[d]Qa[b])*(Yj[c]W4[a]);Ye}V2 uj(Ya Qt;Ud<b Wj R v:xv[Xl])if(X5>=b&&X5<d)O Yd=c;k<d Wj R v:kk[Xl])if(X5>=b&&X5<c)O Ye}V2 mj(Ya Qt;Ud<b Jt+d-b>hi[Xl])O Yd=c;k<d Jt+a-c<lo[Xl])Wp xx=d-c-(b-a)X xx)Yd=b;k<c Jt+xx<lo[Xl]||k+xx>hi[Xl])O V uj(Xp;}Xh wv(Yb Qt;S uk Q;W p=F.Vi;Ho(p+a,p+b,uk);Ho(p+c,p+d,Kv)Qb(p+a+(d-c),p+b,(c-b)*Vf);Ho(uk,Kv,p+d-(b-a));Ho(Kv,Kv+(d-c),p+a);s.zj(a,d-1);}V2 xm(Ya Jp Vz==2?mj(Xp:Vz==0?vu(Xp:jv(Xp;}Kg z3(Yb L Vz==2)wv(Xp;X1 Vz==0)u6(Xp;Yq wu(Xp Uq;U2}Y5 Y xn(Ya,S ml,Y qf=Uj L ml==0)V-Ja)V9*qy;X8 v=wt(s.G,s.qn,Ja)Wg*0.001)-qf*Ja)V9*qy-Ja)Wh*2e-6;V(Uw+V9>qP&&V9>0)?Yl:v;}Xd k7(Ua&zk,S ml Ws v0=Jq nf Yu it=0;it<4000&&nf<600;it++){Jj,m,ml)X d<0&&isfinite(d)){v0+=-d;nf++;}}V nf?(v0/nf)/0.9:1e-6;}B qc xo;Xd k8=Yl;Xh qp(Yc L Uw>qP)V;Y f=s.qC(Q2 f>k8){k8=f;xo=s;}}Xh ul(Z5,RNG&zk,Y qv){qc k9=s;Y T0=k7(s,zk,0),qN=T0,zr=Uj/qN,q6=Z1 Zh long
it=0;Uw>qP;it++L(it&255)Jm Ws t=Z1 Jk/I 1e-9,qv-q6);qN=T0*pow(1e-4,q1);zr=Uj/qN;}Jj,m,0)X d<0&&zk.uni()>=u1(d*zr)J5!xm(Xp)M z3(Xp X Uw<k9.zd)k9=s;}s=std::move(k9);}Zx qb{Kh qt=1000000;Yg xa=Zm S q0=0,q3 Q={},qO[K5,zp Q;Yt)Xv fu[528]{},fv[528]{},qo[528]{};Zz ng(Yc){Ku J&w=zp[Xl];w=Xu w+(qO[k]?2:-1),4,20);}jd(s);Ku)q3[Vd=q3[k]+qO[k];q0=q3[N];}Xi qw(S v,Jo Jp I{0,Wc-k,k-U6})Wz kq(Yc,Jo J v=Xl;fu[k]=Wc-k;fv[k]=k-U6;qo[k]=zp[v];qO[k]=qo[k]*qw(v,k)Wz jd(Yc){Ku)kq(s,k)Qz zg(C Q3 Q4 q0?q3[Um]-q3[Vb]:0 Qz u9 Y9,S e)C{B C VH id=Uf,7,8,9,10,11,12,13,14,15};VH v0{},sp{}Ke ya=[](C Xv*p)AL{VH Hi}P r=0;r<2;r++){C X7 sh=r?a-b:e-b;Yr to=r?e:b;R i=r?b:a;i<to;i+=16){VH x=ya(fu+i)-sh,y=ya(fv+i)+sh,d=x>y?x:y;d=d>0?d:(VH){}X i+16>to)d&=id<X7(to-i);sp|=d>8;v0+=d*ya(qo+i)T!ni(sp))V qt T ni(v0))V 0;VI t=(W5 v0<<16 Qc)+(W5 v0 Qc)U0 t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];}using qF=X7 __attribute__((__vector_size__(16)));Ki yb>Yg fx(S xl,S to,S sh,S&q4,yb&x6)C{if(xl>to)Ye S i=xl;B C qF id=Uf,7};qF v0{},nj{}Ke ya=[](C Xv*p){qF Hi}Zh;i<=to;i+=8){qF x=ya(fu+i)-X7(sh),y=ya(fv+i)+X7(sh);qF d=x>y?x:y;d=d>nj?d:nj;if(i+7>to)d&=id<=X7(to-i);qF jy=d>X7(8)X __builtin_memcmp(&jy,&nj,Y0 jy))O v0+=d*ya(qo+i);}q4+=v0[0]+v0[1]+v0[2]+v0[3]+v0[4]+v0[5]+v0[6]+v0[7]U0!x6(q4);}Ki yb>S xd(Ya,S va,yb x6)C{if(xa)V 0;C Yf=X4;if(Vz==2 J j=m.j,d=c+1,z=-va X!fx(a,b-1,d-b,z,x6)||!fx(j,c,a-j,z,x6)||!fx(b,j-1,d-j-b+a,z,x6))V qt;V z T Vz J Ve[c],u=qw(x,c),v=qw(y,a)X I Jc>8)V qt;V qo[a]*u+qo[c]*v-qO[a]-qO[c]T fv[a]+c-b+1>8||fu[b]+b-a>8)V qt;Yr z=u9(a,b,c+1)U0 z==qt?z:z-va Wz jp(Ya,S q4 L xa)V;Yr bu=q0;q0+=q4;Yr a=Vb,c=X4;if(Vz==1){kq(s,a);kq(s,c)U5 Ud<=c;++k)kq(s,k)X q0){Yd=bu?a:0;k<=(bu?c:V8);++k)q3[Vd=q3[k]+qO[k]X bu&&q4)Yd=c+2;k<=Xx)q3[k]+=q4;}}};Xd ga;B X8 um=0.253,gb=1.29,yd=1.16;B X8 r4=2.4;Xh mm(Yc,S u J i=U7,qm=Wy r=1./(Uu)H xw[24],zo=0.002+100.0*s.qn;S*je=pk.Vi+24*u;R v:za[u]J j=X5,p=Xo(j-1)H u5=sv(Jc Vg(Jc,r5=sv(p,v)Vg(p,v)U dv=Ub(v,i+(i<j)),du=Ub(u,j-(i<j));ll e7,e8;if(i<j){ll om=Yj[j]W4[i+1],pm=Yo[j]Qa[i+1];e7=qR[v]*pm-x9[v]*om;e8=om*x9[u]-pm*qR[u]U5{ll om1=Yj[i+1]W4[j+1],pm1=Yo[i+1]Qa[j+1],om2=Yj[i]W4[j],pm2=Yo[i]Qa[j];e7=om1*x9[v]-pm1*qR[v];e8=qR[u]*pm2-x9[u]*om2 J2 gc=zo*Z 0.5,0.06*dv)+Xu 0.65*Y(e7)H0)H gf=zo*Z 0.5,0.06*du)+Xu 0.65*Y(e8)H0)U y5=((gc<=gf?2:1)<<16)|v;Y y6=p<0?0:r5-pl[p]H zi=u5-ga*bq[Vr-k4*y6-(1-k4)*vt[v]*jj-Z gc,gf)-zo*(0.25*abs(i-j)/N)X p>=0)zi-=yz*zo*(uh[p]/16.0)X v==za[u].front())zi+=.35*zo;Y z=u5*r,sq=z-(vt[v]+pl[u])*r,di=abs(i+1-j),r6=r*bq[Vr H pu=e8*(r*qy),pv=e7*(r*qy)H vb=Xu Z pu+.1*du,pv+.1*dv),-1.,3.)H xz=.29*Z 8.,.2*Z du,dv))-.74*Jr.2*du)-.54*Jr.2*dv)H x7=1.9*z+3.02*sq-1.16*I 0.,sq)-1.18*y6*r-1.37*Jr r6);x7+=xz-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==za[u].front());x7-=gb*(p>=0?uh[p]/16.:0.);x7-=yd*(.39*Xu pu,-1.,3.)+.25*Xu pv,-1.,3.)-.24*Xu Z pu,pv),-1.,2.)+.71*vb+.51*Xu vb,0.,2.));zi=(1.-um)*zi*(r*4.9)+um*x7-r4*(i+1==j)U k=qm++;Vk k&&xw[k-1]<zi){xw[k]=xw[k-1];je[k]=je[k-1];--k;}xw[k]=zi;je[k]=y5;}}Xd jz(Yc Ws v0=0.0;R Vm++v)v0+=abs(Y(qR[v])*Yo[N]-Y(x9[v])*Yj[N])*qy;V Xu 0.003*N/(v0+0.1),0.45,4.0);}Xi vc Q[32],mo[25][32];Xh mp(S u,D sh J cs=Z sh,(D)K7);Z8<32;++i J h=mo[cs][i];vc[u][i]=cs?pk[u*24+h]:u;}}Xh mr(D sh){Z8<=N;U1 qd[i][N]=qd[N][i]=0;Yd=1;k<=24;++k Ws gg=0,g=Jq j Yu i=1;i<=k;++i)g+=Uj/i;Z8<k;++i){gg+=g/k;g-=Uj/(i+1);Vk j<32&&(j+.5)<32*gg)mo[k][j++]=i;}}R u=0;u<N;++
u){mp(u,sh)P Vm++v)qd[Vr=(sr(Jc&Xn+((sr(Jc X2<<19);}}Xi ms=2,r7=6,mt=3;V2 gh(Ua&zk,Q3){Zo r=Vy U u=U4 Zo(Zj(r))*N)V6 X S(r>>Kz(r Qc Xz)*na)Qc];X1(r&3)Jm&&xh)u=ps[((r Qc Xz)*xh)Qc]U id=0,x=U7,e=vc[u][(r>>35)&31]U v=e Xz;if(U4 r>>47)&7)<ms Ht){id=((r>>56)*Xq)>>8;v=Va[id]X v<0||Xo(x+1)==v){id=qg.uf(u,id,(r>>4)&255);v=Va[id U9}e=v Qz y=X5 X Jy)O Yg zn=x<y;Yg zb=((e Qc)&&((r>>40)&3))?Yg(e X2:Yg(r>>42&1)U kd=1+U4(r>>50 Xz)*r7)>>14)X U4 r>>43)&7)<mt)kd=zb?zf[v]:zl[u];{if(zb?(x+S(zn)<Wc-8||x+S(zn)>U6+8):(y-S(zn)<Qi-8||y-S(zn)>Wi+8))O}if(!(e Qc)&&ms>S(r>>47&7)Ht J bv=id;kd=1;if(zb){Vk y+kd<N&&qg.qr[F[y+kd-1]][bv]==F[y+kd])++kd U5{Vk x>=kd&&qg.qr[F[x-kd]][bv]==F[x+1-kd])++kd;}}S z=zb?y+kd:x+1-kd;S a=Vb=zn?Z x+1,I 0,z)):y;S b=Vx=zn?(zb?y:x+1):Z x,I y+1,z))U c=zn?I y,Z N,z)):x+1;X4=c-1;S i=a?Hr-Kp,j=F[b-1],k=Kj-1],A=Hr],qO=F[b],qM=c==N?N:Kj];Zj g=qd[i][qO]+qd[j][qM]+qd[k][A],h=Vl[i]+Vl[j]+Vl[k];Wg=S(g&Yw-S(h&Yw;Wh=S(g Vp-S(h Vp;V9=(Yj[c]W4[b])*(Wv)-(Yo[c]Qa[b])*(Wu);Ye}Xi kr Q[6],xc Q,gi;Xd gj,jb;B Xv jk Kf;Y5 S vd(Yc,S a,S c Ul=Hr-1],v=Kj-1],Ve[c]U0 jk[u][y]+jk[v][x]-jk[u][x]-jk[v][y];}Xh un(Yc,S u J a=U7+1,n=0,k[6]X a<N)R z=0;z<K7;z Jb b=Yk[pk[24*u+z]Xz]U d=abs(b-a)X!b||d<2 Ui v=F[b-1],Ve[b]U A=Ub(x,b)+Ub(y,a)U qP=Ub(u,b-1)+Ub(v,a-1)U g=vd(s,a,b)-S(gj*28000*Ja(d)/N+.16*Z 9,Z A,qP)))Q2 n>=6&&g<=k[5]Ui t=Z n,5);Vk t&&k[t-1]<g)k[t]=k[t-1],kr[u][t]=kr[u][t-1],--t;k[t]=g;kr[u][t]=y;n=Z 6,n+1);}xc[u]=n;}V2 gk(Ua&r,Q3,S ki,S ui Ul=Xe(N),x=U7+1 X!xc[u]||x>=N)Wp y=Yk[kr[u][Xe(1+Xe(xc[u]))]]X x>y)Uk(x,y)X!x||x+1>=y)Wp Ky,d=Wy qk=-1e99;Qn<gi;j++){Zo w=Kk U i=1+U4(w V6*ki)V6 U k=(w&15)<(D)ui?i:1+U4(w>>8 Xz)*ki)Qc)U A=x-(w&16?i:0),qM=y-(w&16?k:0),qP=A+i,qO=qM+k X!A||A<0||qP>=qM||qO>=N Ui f=w&16?vd(s,A,qM):vd(s,qP,qO);ll zd=(Yj[qO]W4[qP])*(Yo[qM]Qa[A])-(Yo[qO]Qa[qP])*(Yj[qM]W4[A])H q=f-zd*jb;if(q>qk)qk=q,a=A,b=qP,c=qM,d=qO,V9=zd T!a)Hg;m.j=c;W jf=Vt J x=We,y=F[j-1],v=Vc,w=F[j]H7(y,w),t=sr(x,w)H8;};jf(a,c);jf(b,d);Ye}Xd ve[4096];Xi mv,mw;V2 fan(Ua&r,Q3,Xy gl,Y&zs){Zo a=Kk,b=Kk U u=U4 Zo(Zj(a))*N)V6 X S(a>>Kz(a Qc Xz)*na)Qc];X1!(a&3)&&xh)u=ps[((a Qc Xz)*xh)Qc]U i=U7+1,e=vc[u][a>>35&31],v=e Xz;if(S(a>>46&7)<ms Ht){v=Va[(a>>56)*Xq>>8 U9 e=v Qz j=X5 X i==j||i-1==j)O Yg zb=e Qc&&(a>>40&3)?Yg(e X2:Yg(a>>42&1)X zb?Ub(v,i-(i>j))>8:Ub(u,j-(i<=j))>8)Wp x=i==N?N:Vc,y=!j?N:F[j-1];ll q=Yj[j]W4[i],p=Yo[j]Qa[i]H qK=qy*qf*p,qJ=qy*qf*q;S kd=S(a>>43&7)<mt?(zb?zf[v]:zl[u]):1+U4(a>>50)*mw)>>14)U mn=i<j?(zb?j+1:0):j+1,mx=i<j?(zb?N:i-1):i-1;if(mn>mx)Wp k=zb?Z mx,j+kd):I mn,i-kd);Zj l=qd[Vr,h=Vl[u]+Vl[y];X8 zo=Wl;Y th=1/zr,qk=Jq my=-1;Qk;t<mv;t Jb w=k+(zb?t:-t)X w>mx||w<mn)w=zb?mn+t-1:mx-t+1;if(w<mn||w>mx)Yv S o=w?F[w-Kp,d=w<N?F[w]:N;Zj ge=l+qd[y][d]+qd[o][x],va=h+Vl[o]U dg=S(ge&Yw-S(va&Yw,dr=S(ge Vp-S(va Vp H xf=ve[b&4095]*th;Y z=gl+dg*zo-dr*2e-6-(Yj[w]W4 Ql*qK+(Yo[w]Qa Ql*qJ+xf;if(z>qk){qk=z;zs=xf;my=w;Wg=dg;Wh=dr;Yv}b>>=12 T my<0)O k=my;Vb=Z{i,j,k});X4=I{i,j,k})-1;Vx=i+j+k-Vb-X4-1;V9=(Yj[k]W4 Ql*p-(Yo[k]Qa Ql*q;Ye}Xi uq,py;U3 r8(Yb,qb&w,Y xf,X9,RNG&r J Yy=Um;Yg ze=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)O Zo ww[8]={}Ke&je=ze?km:kv;W jf=Y3 v J3*p=&je[ku*v]P z=0;z<ku;z++)ww[z]|=p[z];}U l=ze?b:a,h=ze?c:b;Yd=ze?a:b;k<(ze?b:c)Wj jf(Xl)U p Q,t Q,n=0,f=0;Yg mz=py&&Xe(16)<py;S ke=-1;R d=0;d<h-l;d Jb k=ze?l+d:h-d-1,x=Xl;Yg m0=ww[x>>6]>>(x&63)&1 X!m0&&mz&&k==ke){m0=Hm;jf(x)T m0 L n>=uq)O t K6=x;if(mz&&((ze?zf
[x]:zl[x])>1))ke=k+(ze?1:-1)U5 p[a+f++]=x T!n||!f)O if(ze){Ho(F.Zy+a,F.Zy+b,p+a+f);Ho(t,t+n,p+c-n)U5{reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Ho(F.Zy+b,F.Zy+c,p+a+n)Qz dg=0,de=0,xd=-J7,u=Xo(a-1),v=u;ll po=Yj[a],dc Yu i=a;i<=c;i Jb x=i==c?Xo(c):p[i],y=Xo(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xn-S(k&Xn;de+=S(j X2-S(k X2;u=x;v=y;if(i==c)Yv S d=Ub(x,i)X d>8)O xd+=d*w.zp[x];dc+=(po-Yj[Yk[x]])*x9[x];po+=qR[x]T Uw+dc>qP||dg*Xr-de*2e-6-qf*dc*qy+xf<=qa*xd)O Ho(p+a,p+c,F.Zy+a);s.zj(a,c-1);Uw+=dc;s.Gi+=dg;s.Ei+=de;s.k3();w.jp(s,m,xd);Ye}Xd y7[65536],bw,v1;Xi gm,bx;U3 m1(Ua&r,Q3,Xy qa,Y&zs J a=(xh&&Xe(4)Jm)?(Yk[Q0]+1)%N:Xe(N)U jh=Z N-a,Xe(16)<bx?zf[Hr]]:1+Xe(gm))U b=a+jh,Ve[b-1],fj=0,fk=N-jh;R i=a;i<b;i++Ul=Vc;fj=I fj,Qi-i+a);fk=Z fk,Wi-i+a)P v:kk[u])if(X5<a)fj=I fj,X5+1)P U8)if(X5>=b)fk=Z fk,X5-jh)T fj>fk)Wp l=Xo(a-1),h=Xo(b)Ke zi=Vt){Zj z=sr(K8 U0 S(z&Xn*Wl-S(z X2*2.e-6;}H jj=Kl*(Wv),bz=Kl*(Wu)H c0=zi(l,x)+zi(y,h)-zi(l,h)-jj*Yj[a]+bz*Yo[a];D r9=Kk Xz;Y qN=bw/zr,ss=Jq q5=-1;Y qk=c0+qN*v1*y7[Kk Xz]-Z 2.e-3,qa*8);Yd=fj;k<=fk+jh;k++L(k>=a&&k<=b)||(k<a?k:k-jh)<fj||(k<a?k:k-jh)>fk Ui i=Xo(k-1),j=Xo(k)H z=zi(i,x)+zi(y,j)-zi(K8-jj*Yj[k]+bz*Yo[k]H nx=y7[(r9+k)Xz]*qN;if(z+nx>qk)qk=z+nx,q5=k,ss=nx T q5<0)O Vb=Z a,q5);X4=I b,q5)-1;Vx=q5<a?a:b;q8(Xp;zs=I 0.,ss);Ye}Xi nk,ye Q[12],nr Q;Xh zw(){R Vm v Jb n=Wy uc[12]P Z3{if(qo[Vr<-1e6 Ut x=qo[Vr-jj*pl[u]U t=Z 11,n)X n==12&&x<=uc[11])M Vk t&&x>uc[t-1])uc[t]=uc[t-1],ye[v][t]=ye[v][t-1],t--;uc[t]=x;ye[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xi kf;Xd jq,z4,vf;Xd y8,m2,m3,zz;B array<ll,3>m4[24];Xi qz;Xi nl,vg;Xd y9;Xi fy Kf;Xi b3,m5;Ki qN,class qF>AL Kg su(qN*A,S x,S y,S W8,S Xw){qN t[528];Yr n=x+y,qS=32/Y0(qN)Ke zs=[](qN*to,C qN*xl,S n,qN jf)AL{S i=0;qF v Zh;i+qS<=n;i+=qS){Zw&v,xl+i,J1;v+=jf;Zw to+i,&v,32)T i<n L n>=qS){Zw&v,xl+n-qS,J1;v+=jf;Zw to+n-qS,&v,32)U5 for(;i<n;U1 to[i]=xl[i]+jf;}};zs(t,A,n,0);zs(A,t+x,y,W8);zs(A+y,t,x,Xw);}Kg vv(Hy Q3,S q4 L w.xa){z3(Xp;V;}Yr a=Vb,x=Vx-a,y=Um-Vx,n=x+y,e=a+n,q=Z x,y)U*p=F.Vi X q<=4){B Wq id=Uf,7};B C VS is=Uf,7}J4 up=x<=y;Yr l=n-q,xl=up?q:-q,W8=up?0:q,cw=a+(up?l:0),hc=up?a:Vx;Yr dO=up?S(Yj[a]W4[Vx]):S(Yj[e]W4[Vx]),dP=up?S(Yo[a]Qa[Vx]):S(Yo[e]Qa[Vx])U wx[4];Z7<q Wj wx[k]=p[hc+k]U*C TO=(S*)Yj+1,*C TP=(S*)Yo+1;W xx=Y3 o)AL{Yr k=a+W8+o;Wq in=id<l-o;C VS is2=is<X7(l-o)Ke nm=Y3*A,S jf)AL{VI v,w;Zw&v,A+k+xl,J1;Zw&w,A+k,J1;v=in?v+jf:w;Zw A+k,&v,J1;}Ke nn=[&](Xv*A,S jf)AL{VS v,w;Zw&v,A+k+xl,16);Zw&w,A+k,16);v=is2?v+X7(jf):w;Zw A+k,&v,16)U0 v;};nm(p,0);nm(TO,dO);nm(TP,dP);nn(w.fu,xl);nn(w.fv,-xl);nn(w.qo,0);}X up)R o=0;o<l;o+=8)xx(o);Yq R o=(l-1)&~7;o>=0;o-=8)xx(o)U uo=TO[cw-1],up2=TP[cw-1];Z7<q Wj{Yr v=wx[k],z=cw+k;C W&f=yw[v];p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;w.fu[z]=f.e-z;w.fv[z]=z-f.l;w.qo[z]=w.zp[v];}Ud<e Wj Yk[Un]=k U5{S*z=p+a,t Q X x<y){Zw t,z,Vf*x)Qb(z,z+x,Vf*y);Zw z+y,t,Vf*x)U5{Zw t,z+x,Vf*y)Qb(z+y,z,Vf*x);Zw z,t,Vf*y);}ll o=Yj[a],r=Yo[a];Ud<e;k Jb v=Un;W&z=yw[v];X5=k;Yj[Vd=o+=z.o;Yo[Vd=r+=z.p;w.fu[k]=z.e-k;w.fv[k]=k-z.l;w.qo[k]=w.zp[v];}}S bu=w.q0;w.q0+=q4;if(bu||w.q0 J q6=bu?Js[a]:0;Ud<e;k+=8){VS u,v,c;Zw&u,w.fu+k,16);Zw&v,w.fv+k,16);Zw&c,w.qo+k,16);u=u>v?u:v;u=u>0?u:(VS){};u*=c;VI d=Ys(u,VI);Zw w.qO+k,&d,J1;}Ud<e Wj Js[Vd=q6+=w.qO[k]X w.q0 L!bu)fill(Js+1,Js+a+1,0)X!bu)fill(Js+e+1,Js+N+1,q6);X1 q4)Yd=e+1;k<=Xx)Js[k]+=q4;Qj Vb)s.u5(Vb-1);s.u5(Vb+y-1);s.u5(X4)Uq;U2}Zx v2{S yf Q
[16],qj=0;Yg x5=Zm Zz xt(){W9 fill_n(yf[u],16,-1)P Z3 Qk;t<Xq;t Jb v=Va[t]X v>=0)yf[v][t]=u;}}Zx np{S i,j,k;}U gn(Yc,S g,np*hd,S cx L!x5||Xq<4)V 0;Yr u=F[g-1],v=F[g]U m=0,l=0,r=0,va[4],kn[4],t=qj;W nq=Vt,Jo L i<j?(k<i||k>j):(k>j&&k<i))hd[m++]={i,j,k};}X++qj>=Xq)qj=0;W jf=Vt,S t J a=We,b=F[j]U h=i-1,k=j+1;h=I 0,i-zl[a]),k=Z N,j+zf[b]);nq(i,j,k);nq(i,j,h);};constexpr S wy=2;R z=0;z<Xq;z++){t=(t+1==Xq?0:t+1)U a=yf[v][t],b=Va[t]X a==u||b==v Ui i=a==-1?-1:Yk[a]+1,j=b==-1?-1:Yk[b]X i==-1&&j==-1)M Yg p=l<wy&&a!=-1&&i!=g+1,q=r<wy&&b!=-1&&j+1!=g;R x=0;x<l;x++)if(va[x]==a)p=Zm R x=0;x<r;x++)if(kn[x]==b)q=Zm if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)nq(g,j,i)X p){va[l++]=a;jf(i,g,t)T q){kn[r++]=b;jf(g,j,t)T l>=wy&&r>=wy)Yv}V m;}}z5;Zx Tide{S at=2048,gp[32768]U xt(ll c,ll g,ll e)C{Zo t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;V t>>49;}Yg m6(Ya,Y j2 Q4 at-gp[xt(Uw+V9,s.Gi+Wg,s.Ei+Wh)]<=32 Wz xp(Yc){gp[xt(Uw,s.Gi,s.Ei)]=++at;}}vh;Xi vi[24][3],b4[24][3];Zx he{Y zm=0,yg=0,j3,kg,j4,z8=0,rr[Hp,bb[Hp;E rf[Hp,bf[Hp;Zz jd(){zm=0 Wz jp(Yc,Y q1){j3=Xr;kg=Uu H x8 Q;X3(pl,N,rr);X3(vt,N,bb);rr[N]=bb[N]=-1e9;Z7<V8;k++Ul=Xl,v=F[Vd;D e=Vl[u];x8[k]=pl[u]+vt[v]-(e&Yw*j3+(e X0 Qz x=V8-I 1,N/J1;X6(x8,x8+x,x8+V8)H h=x8[x]+.035*kg X!z8)z8=h;Yq z8+=.22*(h-z8);yg=I.03*kg,z8);zm=.855;zm*=Xu.958-q1,0.,.16)*6.25;j4=.70*kg;R u=0;u<=N;u++)rf[u]=E(rr[u]-yg),bf[u]=E(bb[u]);}Z4 E cy(S u,S v,Zj e)C{Y z=rr[u]+bb[v]-(e&Yw*j3+(e X0;V E(zm*Xu z-yg,0.,j4));}Z4 Y wa(S x,S y,S z,S A,S qP,S qM,Zj e,Zj f,Zj g,Zj h,Zj i,Zj j Q4 cy(x,qP,e)+cy(y,qM,f)+cy(z,A,g)-cy(x,A,h)-cy(y,qP,i)-cy(z,qM,j);}Z4 Y jf(Ya)C{if(!zm||Vz)V 0.;Yf=X4;S x=a?Hr-Kp,y=F[b-1],z=Kj],A=Hr],qP=F[b],qM=c+1<N?Kj+Kp;V wa(x,y,z,A,qP,qM,qd[x][qP],qd[y][qM],qd[z][A],Vl[x],Vl[y],Vl[z]);}}zx;Zx b5{Zx Way{X7 a,b;S fz;Hq hf{Way fl[2];};hf hg Kf;Zx wb{X7 i,j,x,y;};wb xp(Ya,S g J l=Vb,c=Vx,h=Um;S zg=g==l?h:g==c?l:c,gq=g==l?c:g==c?h:l;S a=F[g-1],b=F[g],x=Xo(zg-1),y=Xo(gq)U0{(X7)a,(X7)b,(X7)x,(X7)y}Wz wc(wb u L xg)Uk(u.i,u.j),Uk(u.x,u.y)Ke&h=hg[u.i][u.j]U n=2;Jo=0;Vk k<n-1&&(h.fl[k].a!=u.x||h.fl[k].b!=u.y))k++Zh;k;k--)h.fl[k]=h.fl[k-1];h.fl[0]={u.x,u.y,vh.at}Qz f0(Yc,S g,v2::np*cx,S tc J a=F[g-1],b=F[g]Ke&h=xg?hg[b][a]:hg[a][b]U n=2;R v=0;v<n;v++J3 q=h.fl[v]X!q.fz)Yv S x=q.a,y=q.b;if(xg)Uk(x,y)U i=x<0?0:Yk[x]+1,j=y<0?N:Yk[y]X i==g||j==g)M W jf=Y3 p,S q,Jo L p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)V;if(p<q?(p<k&&k<q):(k<=q||k>=p))V;if(k==q||k==p)V;cx[tc++]={p,q,k};}X j<N)jf(g,j,i);X1 i>0)jf(i,g,j);}V tc;}}kj;Zx Memo{Zx Cell{D xw;S fz;E j5;}gs[65536];D hh(Ya){D x=F[Vb]*509+F[Vx],y=F[X4]*509+F[Vx-1];D z=(Xo(Vb-1)+1)*509+Xo(Um)+1;V x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}gt;Xi jr;U3 ks;Kh gu=5;U3 zq(Hy Q3,Y j5,X9,S q9 L q9==qz)ks=false,jr=8;D xt=gt.hh(Xp;W&m7=gt.gs[xt Qc];E nu=j5;if(m7.fz&&m7.xw==xt&&vh.at-m7.fz<1024&&j5<=m7.j5+.024*zz)Wp va=J7;m4[q9]={Uw,s.Gi,s.Ei}Ke no=Q5 U v=Qo,m,va,no)X v K9)O Jw,m,v);j5-=v*qa;S nv[3]={Vb,Vb+Um-Vx,Um}U g=-1;Y gv=1e5;W we=Y3 k L k<=0||k>=N)V;S x=F[k-1],y=Xl;Zj e=Vl[x]H z=(e&Yw*Xr-Hn*((e Vp*.001)-pl[x]-vt[y]X z<gv)g=k,gv=z;}P t=0;t<3;t Jb k=nv[t];we(k);vi[q9][t]=Xo(k-1);b4[q9][t]=Xo(k);}Yd=q9+1;k<=qz Wj Qn<3;j Jb x=vi[k][j]X x>=0&&Xo(Yk[x]+1)==b4[k][j])we(Yk[x]+1)T g>0 Ul=F[g-1],v=F[g]U j4=Z K7,m5)U n=Z nk,nr[v])H qk=q9?-z4:0.,yh=Wy j6=q9?-z4-m2*zz
:0.;Y wf=q9?m3*zz:0.;qu ur,vj;S gw=N,gx=N J4 pz=q9&&!ks;Y Xw=qk,kh=0.;S us=j4+n;S m8=us?b3:0;v2::np ja[64]U tc=z5.gn(s,g,ja,gu);tc=kj.f0(s,g,ja,tc);Yt)Xi ci[136],cj[136],ck[136]U ns=0;Yr*qK=F.Vi,*qJ=Yk.Vi;C rp*TO=Yj,*TP=Yo;R t=tc;t--;J3&o=ja[t]X o.i==o.j||o.i==o.j+1)M ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k T m8 J pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],sw[12]P z0=0;z0<us;z0 Jb z=j4==n?(z0>>1)+((z0&1)?j4:0):z0,i=g,j=g;if(z<j4)j=qJ[pk[u*24+z]Xz];Yq i=qJ[ye[v][z-j4]]+1 J4 in=i>j;Yr a=in?j:i,b=in?i:j;pi[z0]=i;pj[z0]=j;sw[z0]=2*U4 i!=j)&(i!=j+1));k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;}Qk,z=0,kd=1;t<m8;t+=2){ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];ck[ns]=I l0[z],k0[z]-kd);ck[ns+1]=Z h1[z],k1[z]+kd);ns+=sw[z]X++z==us)z=0,++kd;}}R t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;Wq qQ=W5{}+524287;Xf sf=Xr,cf=Kl,pf=qa,sc=.72*zz,sl=zx.j3,li=zx.j4,st=zx.zm,rm=j5;Yr*lk=(Yr*)Vl,*jn=(Yr*)qd;W f4=[](VI x)AL{V Ys(x,VF);}Ke m9=[K0,q-(q>0?W5{}+1:W5{}))U0 q==0?W5{}+N:x;}Ke yl=[K0,q+(q==N))U0 q==N?W5{}+N:x;}Ke wz=[&](VI x,VI y,VI e)AL{VF z=(VF)qx(zx.rf,x)+(VF)qx(zx.bf,y)-f4(e&qQ)*sl+f4(W5((VU)e Vp)*2e-6f;z=z>0?z:(VF){}U0 z<li?z:(VF){}+li;};Yt)B E wg[136];B D Wx z9[17];{Xf gv=E(j6)-1e-6f;Qk;t<ns;t+=8){Wq qE=*(VI*)(ci+t),qI=*(VI*)(cj+t),K=*(VI*)(ck+t),e9=qE<qI?qE:qI,hj=qE+qI-e9,qG=e9<K?e9:K,qO=hj>K?hj:K,qM=qE+qI+K-qG-qO;VI ok=(K!=e9)&(K!=hj)&~((qG==Vb)&(qO==Um)&(qM==nv[1])Q2!w.xa)ok&=(f5(w.fv,qG)+qO-qM<=8)&(f5(w.fu,qM)+qM-qG<=8);Wq x1=m9(qE),y1=yl(qE),x2=m9(qI),y2=yl(qI),x3=m9(K),y3=yl(K);Wq f1=qx(jn,x1*505+y2),f2=qx(jn,x2*505+y3),f3=qx(jn,x3*505+y1);Wq l1=qx(lk,x1),l2=qx(lk,x2),l3=qx(lk,x3);C VU A=(VU)(f1+f2+f3),qD=(VU)(l1+l2+l3);Wq po=qx(TO,qE),pp=qx(TP,qE);VF ta=rm+f4(W5(A&(VU)qQ)-W5(qD&(VU)qQ))*sf-f4(W5(A Vp-W5(qD Vp)*2e-6f-(f4(qx(TO,K)-po)*f4(qx(TP,qI)-pp)-f4(qx(TP,K)-pp)*f4(qx(TO,qI)-po))*cf;if(w.q0)ta+=pf*f4(qx(Js,qO)-qx(Js,qG)Q2 st){ok&=ta+sc>gv;ta+=st*(wz(x1,y2,f1)+wz(x2,y3,f2)+wz(x3,y1,f3)-wz(x1,y1,l1)-wz(x2,y2,l2)-wz(x3,y3,l3));}*Yn(wg+t)=ta;z9[t>>3]=tb(ok&(ta>gv));}}Qk;t<ns;t+=8){for(D f=z9[t>>3];f;f&=f-1 L wg[t+Us(f)]<=E(j6)-1e-6f)M Yr q=t+Us(f),i=ci[q],j=cj[q],k=ck[q],a=Z K8,b=I K8,qG=Z a,k),qO=I b,k),qM=a+b+k-qG-qO;Yr xi=i?qK[i-Kp,yi=i<N?qK[i]:N,xj=j?qK[j-Kp,yj=qK[j],xk=k?qK[k-Kp,yk=k<N?qK[k]:N;C ll po=TO[i],pp=TP[i];qu h;h.a=qG;h.b=qM;h.c=qO-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);Zj e1=qd[xi][yj],e2=qd[xj][yk],e3=qd[xk][yi],A=e1+e2+e3,qD=Vl[xi]+Vl[xj]+Vl[xk];h.pg=S(A&Yw-S(qD&Yw;h.ph=S(A Vp-S(qD Vp H ta=j5+h.pg*Xr-.000002*h.ph-h.dC*Kl;S d=w.zg(h)H b6=0;if(zx.zm L ta+qa*d+.72*zz<=j6)M ta+=b6=zx.wa(xi,xj,xk,yi,yj,yk,e1,e2,e3,Vl[xi],Vl[xj],Vl[xk])T ta+qa*d<=j6 Ui p=Qo,h,d,Y3 z Jp ta<=qa*z+j6;}Q2 p K9||ta<=qa*p+j6 Ut f6=j5+xn(s,h,1,qf)+b6;Y j2=f6-qa*p;if(j2<=j6)M array<ll,3>xw{Uw+h.dC,s.Gi+h.pg,s.Ei+h.ph}U ix=q9;Vk ix<=qz&&m4[ix]!=xw)ix++X ix<=qz J5 j2>0 L vh.m6(s,h,j2)||!ql(s,h))M W b7=kj.xp(s,h,g)X q9&&jr){--jr;if(Hw,h,p*qa,W3(b7);Ye}}kj.wc(b7);Jw,h,p);Ye}{W nw=Y3 x,S y,Zj e L x==N||y==N)V 0.;Y q=W1 U0 q-(e&Yw*Xr+Hn*((e Vp*.001);}H cx=I{nw(xi,yj,e1),nw(xj,yk,e2),nw(xk,yi,e3)});j2+=Z wf,y8*cx)X j2<=(pz?Xw:qk)Ui x=qK[qG],y=qK[qO-1]X nl-fy[x][y]<vg)j2-=y9*zz;if(j2<=(pz?Xw:qk)||!ql(s,h)J5 j2>qk L pz)vj=ur,Xw=qk,kh=yh;qk=j2;ur=h;yh=f6;gw=x;gx=y;}X1 h.a!=ur.a||h.b!=ur.b||h.c!=ur.c){vj=h;Xw=j2;kh=f6;}j6=I j6,(pz?Xw:qk)-wf);}Qj ur.b){b5::wb fl=kj.xp(s,ur,g)X Hw,ur,yh,W3(fl);Ye}fy[gw][gx]=nl;if(vj.b&&!ks){ks=Hm;b5::wb fl=kj.xp(s,vj,g)
X Hw,vj,kh,W3(fl);Ye}}}}qu ny;ny.a=Vb;ny.c=X4;ny.b=nv[1];ny.dC=-V9;ny.pg=-Wg;ny.ph=-Wh;Jw,ny,-v);m7={xt,vh.at,nu};O}Zx td{S w0=0,n Q,zu Q;Zz jp(Yc){++w0 Xb Ul=Xl,v=Xo(k+1)X n[u]&&zu[u]==v)n[u]++;Yq n[u]=1,zu[u]=v;}}Y zm Y9 Q4 n[a]&&zu[a]==b?Jr Y(n[a])/I w0,1)):0.;}}xq;Zx wh{using b8=Zo;Kh qQ=3841,qL=8192,K=12288,qI=4096;Zx Arc{X7 v,ke;Hq b9{S hl,qr;Y wg;Hq hn{b8 xw;S te;ll ym;b8 rb;Hq Map{hn v3[qQ+1]U qm=Jq je[qL]={};Xv W8[4][qI],qr[4][qQ+1];Zz jd(){qm=0;Uv(je,0,Y0(je));Uv(W8,0,Y0 W8)Qz qj(b8 x){D g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Vk je[g]&&v3[je[g]].xw!=x)g=(g+1)&(qL-1)U0 g Qz jf(b8 x,b8 rb=0 J&i=je[qj(x)]X!i){i=++qm;v3[i]={x,-1,0,rb}P b=0;b<4;b++J3&w=W8[b][(rb>>(b*12))&(qI-1)];qr[b][i]=w;w=i;}}V i;}}tf[2];b9 gy[2][K];Arc tj Q[K];Xv p[qQ]Q;b8 xw Xk,w6[qQ],sx Q,tk[qQ]U n=Jq size=3840;Y q6=0.283,qr=q6;wh(){RNG r(93979)P z=0;z<512;z++){xw[z]=(Kk&~511ull)|z;if(z<505)sx[z]=Kk&~(b8(qI-1)<<((z&3)*12));}}Zz nd(Yc,Y q1 L q1<qr||n>=size||n>=qQ-1)V;X3(F.Vi,N,p K6);qr+=(.985-q6)/size Wz ut(Z5,Y jy,S yo=0,Y qf=1.){X3(F.Vi,N,p[n])U r=n+1-yo Y2(w6,r,0)Y2(tk,r,0);Map*x=tf,*y=tf+1;b9*u=gy[0],*v=gy[1];x->jd();x->v3[x->jf(0)].te=0;u[0]={N,-1,0}H j3=Wl;Y qk=Kd;S end=-1,ho=-1;Y zs=0;W w=Y3 a,S b){Zj h=qd[a][b]U0(h&Yw*j3-(h X0;}U by[qQ]Xb L!(k&3)&&Z1>jy)Yv y->jd()P j=0;j<r;j Jb v=p[j+yo][k];w6[j]^=xw[v];tk[j]^=sx[v];by[j]=y->jf(w6[j],tk[j])Qz q=Jq bv=Xl,yz=k?F[k-Kp;zs+=w(yz,bv)W4[k]*x9[bv]*qy*qf;R h=1;h<=x->qm;h++){hn&xl=x->v3[h]X xl.te<0)M R b=0;b<4;b++)R t=y->W8[b][(xl.rb>>(12*b))&(qI-1)];t;t=y->qr[b][t]){b8 q4=xl.xw^y->v3[t].xw;S z=q4&511 X(z&3)!=b||z>=N||q4!=xw[z]||lo[z]>k||hi[z]<k Ut f6=-1e30;S arg Yu i=xl.te;i>=0;i=u[i].qr Ws f=u[i].wg+w(u[i].hl,z)X f>f6)f6=f,arg=i;}f6-=xl.ym*x9[z]*qy*qf;hn&to=y->v3[t];to.ym=xl.ym+qR[z]X q>=K)M tj[k][q]={(X7)z,(X7)arg};v[q]={z,to.te,f6};to.te=q;if(t==by[r-1]J zu=k+1<N?F[Vd:N;Y f=f6-zs+w(z,zu)-w(bv,zu)X f>qk)qk=f,end=k,ho=q;}++q;Qj!q)Yv Uk(Jc;Uk(x,y)T end<0)V;W kt=F;Yd=end;k>=0;k--J3 a=tj[k][ho];ho=a.ke;kt[k]=a.v T z6(kt)&&d4(kt)>s.qC()+Kd L x0(kt)<=qP)s.jd(kt),Uo X1 qf<2.5&&Z1<jy)ut(s,jy,yo,qf==1.?1.5:2.5);}}};B wh fm;Zx Flow{Zo wi Q[8]={};Xv ke Q={},vb Q={}U wj=Wy vv=1.,hp=1.,uu=1.,uv=-1.;Zz p3(Yc,Y qs J hq=0,jf=0,gz=0 Xb Ul=Xl,v=k==V8?N:F[Vd;Zo&je=wi[u][v/64],h=Jn(v&63);hq+=v!=ke[u];jf+=!(je&h);je|=h;gz+=Z 12,abs(vb[u]-k));vb[u]=k;ke[u]=v T++wj==1)V;Y z=hq+.03*N;vv+=.2*Ja(hq)/N-vv);hp+=.2*(jf/z-hp)H tl=Xu gz/(9.*z)-(1.23-.46*qs),-.55,.55);uu=exp(0.5625*tl)H n0=hp;if(uv<0&&qs<jq&&qs>=.18&&n0<0.07){uv=qs;jq=qs;}}}vw;Zx tn{S yp=1,n5=12,g0=5;S g1=2048,ui=5;Y w1=.35,q6=.28;Zx tq{ll zd;Y xw;S me,j2,g3,q4;Hq hr{tq a[16]U n,n6;Zz cw(tq q J j=n++;Vk j&&a[j-1].xw<q.xw)a[j]=a[j-1],--j;a[j]=q;}Hq f7{qu m;S rc=0,q4=Wy zi=0,xw=0;};Xd n7(Y amp,D ug,S u,S v Jp amp*y7[((ug^D(u*509+v))*0x9e3779b9u)Qc];}Yg n9(Yc,C qb&w,S h,X9,Y xf,Y f8,D ug,f7&kt){hr zn[41],ze[41]U wk[2]={};X8 j3=Wl J4 db=jt+s.G>=1.;Yr f=F[h-1],t=F[h];D z8=qd[f][t]P zb=0;zb<2;zb Jb n=zb?N-h:h;W cb=zb?ze:zn;R vk=0;vk<=Z n-1,n5);vk Jb i=zb?h+vk:h-vk;S u=zb?Vc:We X Ub(u,h-1+zb)>8||(!vk&&yp==2))M W&q=cb[wk[zb]];q.n=0;q.n6=u X!vk)q.cw({0,0,h,0,0,0});Yq R jh=1;jh<=Z n-vk,g0);jh Jb c=zb?i+jh:i-jh;qu m;Vb=zb?h:c;Vx=i;X4=(zb?c:h)-1 X!ql(Xp)Yv S q4=Qo,m,J7,Q5 Q2 q4 K9 Ui p=c?Kj-Kp,d=c<N?Kj]:N;D va=qd[p][d]+qd[We][Vc];D x7=zb?qd[p][t]+qd[We][d]:qd[p][Vc]+qd[f][d]U g=S(x7&Yw-S(va&Yw
,r=S(x7 Vp-S(va Vp;ll dd=(Yj[Um]W4 Ql*(Yo[i]Qa[Vb])-(Yo[Um]Qa Ql*(Yj[i]W4[Vb]);q.cw({dd,g*j3-r*.000002-dd*Kl-q4*qa,c,g,r,q4})T q.n)++wk[zb];}}Qp<wk[0];a++)R b=0;b<wk[1];b++J3&x=zn[a]Ke&y=ze[b]U u=x.n6,v=y.n6 X(u==f&&v==t)||(yp==3&&u!=f&&v!=t))M D e=qd[Vr U g=S(e&Yw-S(z8&Yw,r=S(e Vp-S(z8 Vp H ts=g*j3-r*.000002+xf;Y tt=n7(f8,ug,Jc H vl=Q1;Z8<x.n;U1{W&l=x.a[i]X db&&l.xw+y.a[0].xw<vl)Yv Qn<y.n;j++J3&z=y.a[j]X db&&l.xw+z.xw<vl)Yv qu m;Vb=l.me;X4=z.me-1;Vx=U7+1;m.j=X5;Wg=g+l.j2+z.j2;Wh=r+l.g3+z.g3;V9=l.zd+z.zd;S q4=l.q4+z.q4;Y d=Wa,qf)-qa*q4;if(d+xf<=0 Ut q0=d+xf+tt;if(q0>kt.xw)kt={m,h,q4,d,q0},vl=Q1;}}}V kt.rc!=0;}Xh df(Hy f7&kt J3&m=kt.m;S h=kt.rc;W b=F.Zy X Vx<h)rotate(b+Vb,b+Vx,b+h)X m.j>h)rotate(b+h,b+m.j,b+Um);Hb Uq;U2 w.jp(s,m,kt.q4);}Yg g4(Ur J h=1+Xe(V8)X xh&&Xe(8)<ui)h=Z V8,Yk[Q0]+1);f7 a;D ug=Kk X!n9(s,w,h,Uc,ve[ug&4095]/zr,w1/zr,ug,a))O df(s,w,a)Q6}};Xh jl(Yc){Qp<N;++a){y4[a]=-1e9;R c:za[a])y4[a]=I y4[a],sv(a,c)Vg(a,c)-k4*vt[c]);}}Xh cd(Z5,qb&w,D qe){xg=!xg;Uk(qR,x9);Uk(kk,xv);Uk(kv,km);reverse(p9.Zy,p9.Qe);Xa J l=lo[i];lo[i]=V8-hi[i];hi[i]=V8-l;yw[i]={S(qR Ql,Jf};Uk(pl[i],vt Ql;xc[i]Yu j=0;j<i;j++){Uk(SR[i*N+j],SR[j*N+i]);Uk(jk[Vs,jk[j]Ql;Uk(bq[Vs,bq[j]Ql;Uk(qo[Vs,qo[j]Ql;Uk(fy[Vs,fy[j]Ql;}}Qk;t<Xq;t Jb a Q Y2(a,N,-1)P Z3{S v=Va[t]X v>=0)a[v]=u;}W9 Va[t]=a[u];}qg.vz()Ke g5=[&](qc&x){reverse(x.p.Zy,x.p.Qe);x.Wd;};Uk(zf,zl)X xq.w0){td mh{};mh.w0=xq.w0 Y2(mh.zu,N,-1 Vv a Jb b=xq.zu[a]X b>=0)mh.zu[b]=a,mh.n[b]=xq.n[a];}xq=mh T vw.wj J va Q Y2(va,N,N Vv a++){va[vw.ke[a]]=a;vw.vb[a]=V8-vw.vb[a];}X3(va,N,vw.ke Vv a++){vw.wi[a][N/64]&=~(Jn(N%64))P b=0;b<a;b++J3&x=vw.wi[a][b/64]Ke&y=vw.wi[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Jn(b%64),y^=Jn(a%64);}}}g5(s);g5(xo);w.jd(s)Xb)Js[Vd=Js[k]+w.qO[k];Z8<fm.n;U1 reverse(fm.p[i],fm.p[i]+N)U dh Q,dj Q;W9{S a=Qi,b=Wi P v:kk[u])a=I a,X5+1)P U8)b=Z b,X5-1);dh[u]=a;dj[u]=b;}X8 wa=.47,dis=.65,zd=.72;W9 R Vm v++)if(qo[Vr>-100. J i=U7,j=X5;W wl=Y3 a,Jo,S d J q5=k-(d<k)H u9=Y((Yj[k]W4[d])*x9[a]-(Yo[k]Qa[d])*qR[a])*qy;S kd=I 0,I dh[a]-q5,q5-dj[a]))U0 zd*Xu u9,-.4*zz,2.*zz)+dis*zz*Jr.24*kd);}H r6=Z wl(u,j,i),wl(v,i+1,j));qo[Vr=sv(Jc*s.qn-Hn*rv(Jc-.075*bq[Vr-wa*(r6+zz*.55*abs(i-j)/N);}jw(H9);s.Wd;xo.Wd;jl(s);k6(s);}U3 uw;Kh v4=32,wm=5;Y8 Y w2=.29,tu=1.3;U3 ht(Ur Ul=Xe(N)X xh&&Xe(3)Jm)u=Q0 U Hj(Xe(3)Jm&&nr[u]){v=u;u=Wb,5))]Qz b=U7+1,c=X5 X b+2>c)Wp l=Z b,1+Xe(wm)),q=Z N-c,1+Xe(wm)Q2 Xe(2))l=zl[u]X Xe(2))q=zf[v]U a=b-l,d=c+q;if(a<0||d>N)Wp fj=I{b+1,Qi-4,Wc-5}),fk=Z{c-1,Wi+6,U6+5}Q2 fk<fj)O ll qG=Wu,qB=Yj[d]W4[c],qK=Wv,qJ=Yo[d]Qa[c]U Ve[d-1],i=a?Hr-Kp,j=d==N?N:F[d],f=F[b],t=Kj-1];D jf=qd[i][f]+qd[t][j]+qd[Vr;D sub=Vl[i]+Vl[u]+Vl[t]+Vl[y]H uk=tu/zr;Y qk=uw?-.58*zz:0.;tn::f7 kt;R h=fj;h<=fk;h Jb k=F[h-1],z=F[h];D A=jf+qd[k][x]+qd[y][z],B0=sub+Vl[k];qu m;Jv=b;m.j=c;X4=d-1;Wg=S(A&Yw-S(B0&Yw;Wh=S(A Vp-S(B0 Vp;V9=(Yj[h]W4[b])*qK-(Yo[h]Qa[b])*qG+(Yo[c]Qa[h])*qB-(Yj[c]W4[h])*qJ;Y kh=ve[Kk&4095]*uk;Y rd=Wg*Wl-Wh*2.e-6-V9*Kl+kh;if(rd+qa*J7<=qk)M qu p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;W no=Q5 U zn=Qo,p,w.zg(p),no)X zn K9 Ui ze=Qo,p2,w.zg(p2),no)X ze K9 Ut q4=Wa,qf)+kh-qa*(zn+ze)X q4<=qk||!ql(s,p)||!ql(s,p2))M qk=q4;kt={m,h,zn+ze,q4,q4}T!kt.rc)O if(kt.zi<=0 J3 m=kt.m;S h=kt.rc;qu zn=m,ze=m;zn.c=h-1;ze.a=h;ze.b=m.j;q8(s,zn)U d=Qo,zn,w.zg(zn),Q5 Q2 d K9)O Jw,zn,d);q8(s,ze);qz=kf;if(Hw,ze,kt.zi+qa*(kt.q4-d),Uc,qz)){Je Q6}zn.b=zn.a+h-zn.b;q8
(s,zn);Jw,zn,-d);O}tn::df(s,w,kt)Q6}Zx Drift{X7 hu[32]Q;S at=Wy tv=-1;Y p3(Yc,S n,Y f9,S ju,Y vm,Y jj J v5=0,xt=at++%n;Xa Ul=Vc,v=Xo(i+1);v5+=hu[xt][u]!=v;hu[xt][u]=v T at<=n)V 1.;Y v6=(v5+.05*N)/(ju+.05*N)H bv=(N*(1.-exp(-vm*8192*n*.46/N))+.05*N)/(f9+.05*N)H rel=Xu v6/bv,.35,2.5)X tv<0)tv=rel;tv+=.17*(rel-tv)U0 pow(tv,jj);}}tw;Zx Purse{Y c Q,p Q,g6 Q,bb Q;Zz x7(){X3(pl,N,g6);X3(vt,N,bb);X3(pl,N,c);X3(vt,N,p)Wz tx(){X3(g6,N,pl);X3(bb,N,vt)Wz ce(Yc Ws xx=.05;Y um=.92;Y kl=.1;R i=1;i<N;i++Ul=We,v=Vc;D q=qd[Vr H cg=(q&Yw*Xr-(q X0;Y cz=cg-c[u]-p[v]H d=xx*Xu cz,-zz,zz)H r=.5;c[u]+=r*d+kl*xx*(g6[u]-c[u]);p[v]+=(1.-r)*d+kl*xx*(bb[v]-p[v])J2 y=0;Xa){pl[i]=g6[i]+um*(c[i]-g6 Ql+y*.5;vt[i]=bb[i]+um*(p[i]-bb Ql+y*.5;}}}vn;Zx hv{Y vo=-0.9926;Yg ch(Ya,Y rd,Y xf,Y q1,Xy yq,Yg hw,C qb&w,Y qa L rd+xf<yq-1.78*zz)O W x8=K1=qd[x][y]K2)/zz;};Yf=Um;Y d0=x8(a-1,b),d1=x8(b-1,c),d2=x8(c-1,a)H h=I{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})H q=(rd+xf)/zz;Y xw=(0.37025)*(1.)+(0.1487)*(q1)+(1.2146)*(1./(zr*zz))+(0.09235)*(Jr xf/zz))+(0.4611)*(Z 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xu V9*Kl/zz,-1.,1.))+(-0.46725)*Ja(q1>=jq))Ke wx=K1=Vl[x]K2)/zz;}H p0=wx(a-1,a),p1=wx(b-1,b),p2=wx(c-1,c);xw+=(1.4348)*(I{p0,p1,p2}));xw-=(0.273175)+.9926;Yg ty=xw>=vo;vo=Xu vo+.0022*(ty-(.72*(.45+q1))*hw),-6.,2.)U0 ty;}}ba;Zx re{Kh jg=8;S at Q,yr=0,n=0,vi Q;qc ww;qb bc;Zz js(S u L u>=0&&at[u]!=yr)at[u]=yr,vi K6=u Wz cl(Ua&r){++yr;n=0;js(xh&&!(jg&J1?Q0:Xe(N))U us=Z N,jg&1?8:jg&2?55:20)X jg&4 J l=Xu Yk[vi[0]]-Xe(us),0,N-us)P j=l;j<l+us;j++)js(F[j])U0;}Qk;n<us&&t<n;t++Ul=vi[t],a=U7,v=Xo(a+1)X jg&8){js(v);js(Xo(a-1));}Qn<3;j++L K7 J y=pk[24*u+Xe(Z 6,K7))]Xz;js(Xo(Yk[y]-1))T v>=0&&nr[v])js(Wb,6))])T Xq J y=Va[Xe(Xq)]X y>=0)js(Xo(Yk[y]-1));}}}Yg jx(Ua&r,Q3 Ul=vi[Xe(n)],i=U7+1,j;if(i<N&&nr[Vc]&&Xe(2)J v=Vc;j=i;i=Yk[Wb,7))]]+1 U5{S Hj(Xq&&Xe(6)Jm)v=Va[Xe(Xq)U9 j=X5 T i==j||i==j+1)O Yg zb=Xe(2)U jh=Xe(2)?1:Xe(2)?1+Xe(5):zb?zf[F[j]]:zl[We]X i<j){Vb=zb?i:I 0,i-jh);Vx=zb?j:i;X4=(zb?Z j+jh,N):j)-1 U5{Vb=j;Vx=zb?Z i-1,j+jh):I j+1,i-jh);X4=i-1 T Vx==Vb||Vx>X4)O q8(Xp;Ye}S fx(Ur,Y qv){cl(s,r)U tz=jg&16?256:jg&64?4096:1024;S wn=0,p4=0;ww=s;bc=w;W jk=[&](Jp s.qC()-qa*w.q0-(qf-1.)*Uw*qy;}H Q8=jk()H va=z4;Z7<tz;++k L!(k&255)&&Z1>qv)Yv Y t=(jg&128?.95:jg&256?2.85:1.78)/zr;t*=I.12,1.-Y(k)/tz);qu m X!jx(s,r,m)Ui zg=J7 H xd=Wa,qf)H j5=xd+ve[Kk&4095]*t X!(jg&512))j5+=zx.jf(Xp X j5+zg*qa<=-(jg&1024?.6:.28)*zz||!ql(Xp Ui d=Qo,m,zg,Q5 Q2 d K9 J5 j5>d*qa L vh.m6(s,m,j5-qa*d))M Jw,m,d)U5{z4=t*vf;qz=kf X!Hw,m,j5,Uc,qz))M}++wn;Je X!w.q0)qp(s)H q=jk(Q2 q>Q8){ww=s;bc=w;p4=wn;Q8=q;Qj!(jg&2048)||!wn){s=ww;w=bc U5 p4=wn;z4=va;if(p4){Je;}V!!p4;}}j7;Xd w3=.5;Xh cm(Z5,RNG&zk,Y qv,Y w1=Uj,Y mu0=0.0 L w1>.5&&N>=50)jo(Uj/I Uj,jt+s.G));vn.x7();zx.jd()H vp=.12;X8 g7=0.11,t1=1,t2=0.982,CH=0.059,hx=.058;Yr yp=1,ki=4,ui=6;X8 cn=1.82,w4=.35,hy=0.747;gi=2;gj=.6;Y qq=1./u3;jb=29000/(qq*100+Hn);Ue){xc[i]Yu Z2++j)jk[Vs=S(jb*(qq*sv(K8-Hn*rv(K8));}jb*=qy;X8 g8=0.874,my=1.4,rho=.27,cp=.05;Y tv=-1;S ux Q;Xa)ux[Vc]=Xo(i+1)U t3=8;Yr g9=256;bw=1.18;v1=1;gm=7;bx=5;if(N>=50)for(Y&d:y7 Ws u=(Vo(1048576)+.5)/1048576.;d=-log(-log(u));}y8=.82;m2=.34;m3=.7;zz=Uu;kf=12;vf=1.63;b3=30;m5=5;jq=.039;X8 cq=0.76,ea=1,bd=1.5;Yr mi=8;y9=.30;vg=3;X8 eb=2.52;nk=m5;if(nk&&N>=50)zw()H qs=0;X8 hz=eb*1.875,dk=.018;Yr ec=7;uq=4;py=6;mv=4;mw=r7;Z8<4096;U1 ve[i
]=-log((i+.5)/4096.);c7=13;pn=4;ms=2;r7=6;mt=6;c8=1.5;yz=.06;ga=.05 J4 t4=N>=20,q2=w1>0.5;if(q2){Xq=qg.qj=0 Y2(zf,N,1)Y2(zl,N,1)J2 zo=0.001+38.0*Z 0.01,s.qn)H T0=t4?zo*(q2?0.38:0.135):w1*k7(s,zk,1)H h0=t4?zo*0.055:T0*1e-4;Y zr=Uj/T0,h2=0.0;long zu=Wy q6=Z1 X w1>.5)q6-=w3/(1-w3)*(qv-q6)H cr=Uj/I 1e-9,qv-q6);Uo long zt=0,q7=0;qb xz;qc ed;Y t5=Yl;S ee=0 Zh C W&je:xv)ee+=S(je Y7);C D qe=N<50?0u:(4*ee<N?6:13);Yr fq=15-yp;if(qe)mr(qe),s.Wd;F.reserve(N+16);Yg j8=Qf&&Uw<=qP;if(j8){fill_n(xz.zp,N,4);xz.jd(s);xz.xa=Hm;W9 if(Qi||Wi!=V8)xz.xa=Zm}Y p5=Uj;S zy=0;X8 ef=(Qf)?jz(s):0.0;Y qa=0.0,qf=Uj;W j9=[&](){j8=Zm if(!Wt)V;W p=pe(F)X z6(p)&&x0(p)<=qP)s.jd(p);Yq s=xo;Wt=0;Uo}U p6=0,h3=0,eg=Wy v7=.625;Y wo=.385;constexpr Y h4=.92,t6=1.1,t7=.28;constexpr S bg=15;RNG ys(zk.s^0xd6b88aa9476ULL);B tn bh;RNG t8(zk.s^0xabb195c18ULL)Zh;;q7++L(q7&255)Jm Ws t=Z1;nl=1+vg+S(q7>>10)Jk*cr;qs=q1;kf=q1<.44?12:12;t3=q1<.42?10:11;ms=3+(q1<.45?-1:1)*1;if(j8&&q1>=wo&&q1<.956&&!(q7&16383)){wo+=.25;vp=q1;vn.tx();cd(s,xz,qe);z5.xt();vn.x7();t5=-1e20;W t9=[](W je J ke Q Y2(ke,N,-1);Xa)if(je[i]>=0)ke[je[i]]=i;X3(ke,N,je);};t9(ux);Z7<Z bg,tw.at)Wj t9(tw.hu[k])T j8&&q1>=vp){vp=q1+.052;if(q1>=.12&&q1<.959)zx.jp(s,q1);Yq zx.zm=0. T j8&&j7.jg&&q1>(j7.jg&4096?.58:.12)&&q1<.958&&!(q7&(j7.jg&8192?4095:j7.jg&16384?32767:16383))){zt+=j7.fx(s,xz,ys,zr,Uc,qv)T j8&&q1>=w2&&!(q7&(v4-1)))Qn<I 1,256/v4);j++)zt+=ht(s,xz,zk,zr,Uc)X j8&&bh.yp&&q1>=bh.q6&&q1<.982&&!(q7&(bh.g1-1))&&bh.g4(s,xz,t8,zr,Uc))++zt;if(Qf&&q1>=.08+xq.w0*.15)xq.jp(s)X Qf&&!(q7&16383))vw.p3(s,q1)X Qf L!fm.n&&q1>=fm.qr){vn.tx();jo(s.qn);jw(H9);vn.x7();}fm.nd(s,q1)T Qf&&q1>=v7&&q1<.975&&!W6){v7+=.085;qc b=xo;Y f=k8;fm.ut(b,qv,I 0,fm.n-960)Q2 k8>f+Kd&&k8-s.qC()+qa*Wt>(qf-1)*(xo.zd-Uw)*qy){s=xo;s.Wd X j8){Wt=0;xz.jd(s);}Qj N>=20&&(q7&16383)Jm L!q7||(q7&Xn==0)jl(s);k6(s)T qe L q1>=.03 L!(q7&4095))vn.ce(s)T Ha)kc(s,zk)X q2&&(q7&4095)Jm Ws f=s.qC()-qa*Wt;if(f>t5){ed=s;t5=f T(q7&(z5.x5?32767:Xn)Jm L z5.x5&&Xq==16 L!(p6%8))qg.qj=12+eg++%4;X1!(p6%2))qg.qj=6+h3++%6;Yq qg.qj=p6/2%6;}p6++;qg.nd(ed,t5);z5.xt();t5=Yl;Qj(q7&511)Jm Ul=U4 q7>>8)%N);mm(s,u);mm(s,(u+1)%N);un(s,u);un(s,(u+1)%N);mp(u,qe);mp((u+1)%N,qe)T q2)qf=Uj+w4*ef*I 0.0,Uj-q1/hy);X1 mu0>0.0)qf=Uj+mu0*I 0.0,Uj-1.2*q1)T j8 Ws u=q1/t2;if(u>=Uj)j9();Yq{if(q7&&!Wt)++zy;if(q7&&Ha){p5=Xu p5*exp(.10*(CH*.18-zy/32.0)),.04,4.0);zy=0 X!xz.xa&&(q7 Xz)Jm)xz.ng(s);}qa=zo*.075*.25*p5*pow(2.0/.075,u*u);Qj t4&&q7&&Ha Ws h5=(zt-zu)/8192.0;Y eh=qe&&q2?hx:0.01;Y vm=cn*(qe?1.2:Uj)*(q2?0.019:0.003)*pow(eh,q1*(1+g7*(1-q1))*t1)U p7=0;Xa J&h=ux[Vc],v=Xo(i+1);p7+=h!=v;h=v J2 f9=N*(1-exp(-my*vm*8192/N))H v6=p7/(f9+.02)X Qf){v6*=vw.uu;if(q1>=t7)v6*=t6*tw.p3(s,bg,f9,p7,vm,h4)T tv<0)tv=v6;tv+=(v6-tv)*rho;Y xx=Xu-cp*log(.025+g8*tv+(1-g8)*h5/(vm+1e-6)),-.06,.06);h2=Xu h2+xx,-1.8,Uj);zu=zt;}zr=Uj/(T0*pow(h0/T0,q1)*exp(h2));}z4=vf/zr;qu m;Y zs=-1;if(qe&&q7%g9==0 L!m1(Wk,zr,qf,j8?qa:0,zs))M}X1 qe&&(zk.s>>60)<(D)yp L!((zk.s&7)?gk(Wk,ki,ui):r3(Wk,ki,ui)))M}X1 qe&&U4 zk.s>>60))<yp+fq L Vh(zk.s>>48&15)<t3 L!fan(Wk,zr,Uc*Z 10,Wt),zs))M}X1!gh(Wk))M}X1!jx(Wk,qe)Ut d=Wa,qf)X j8){d+=zx.jf(Xp U va=xz.zg(m)H xf=Jl;W fa=[&]Ja yq L Vz||qs<dk)V;Y uy=xf*(eb+qs*qs*hz)X qs>=jq+.01&&d+uy<=yq&&U4 zk.s>>34)&15)<mi L d+uy+bd*zz<=yq&&d+xf+1.78*zz<=yq)V;W x8=Y3 a,S b L a<0||b>=N)V 0.;S Ve[b];Zj e=qd[x][y]U0 W1-(e&Yw*Xr+(e X0;}H cx=I{x8(Vb-1,Vx),x8
(X4,Vb),x8(Vx-1,Um)});uy=ea*uy+cq*cx T ba.ch(s,m,d,xf,qs,zr,qf,yq,d+uy>yq,xz,qa)&&ql(Xp){qz=qs>=jq?kf:0;if(zq(s,xz,m,d+xf,Uc,qz)){Je;++zt X!Wt)Uo}}}X d+xf+qa*va<=0){fa(0);M}W x6=Y3 x Jp d+xf<=qa*x;}U q4=xz.xd(s,m,va,x6)X q4==qb::qt||x6(q4)L!Vz&&qs>=dk J z0=F[Vb],z1=F[Vx]U pay=xz.xa?0:xz.qo[Vb]*xz.qw(z0,Vb+Um-Vx)+xz.qo[Vx]*xz.qw(z1,Vb);fa(qa*(pay-va));}M}if(vh.m6(s,m,d+xf-qa*q4)J5!(Vz==2?uj(Xp:Vz?x4(Xp:ql(Xp)L!Vz&&S(zk.s>>50&15)<ec&&r8(s,m,xz,xf,Uc,zk)){zt++X!Wt)Uo}M}if(!Vz){Yg ei=Zm if(qs>=jq&&qs<=.953&&d<qa*q4){qz=kf;ei=zq(s,xz,m,qa*q4,Uc,qz)T!ei)vv(s,xz,m,q4)U5{z3(Xp;xz.jp(s,m,q4);}Je U5{if(d<0&&d+(Jl)<=0 J5!xm(Xp)M z3(Xp;}zt++X!Wt&&(d>0||j8||qf!=Uj)&&Uw<=qP)Uo}vn.tx();j9();Uo xh=0;}LX Xh fb(Z5,Y qv){Yp>v8(N),uz(N);Yg ka=Hm;Vk ka&&Z1<qv){ka=Zm Qp<N&&Z1<qv;a++)R jh=1;jh<=4;jh++)R h6=0;h6<2;h6++)R d=1;d<N;d++){qu m;Vz=0;if(h6==0){Jv=a+jh;X4=Vx+d-1 U5{Vx=a;X4=a+jh-1;Vb=a-d T Vb<0||X4>=N||Vx>X4)Yv q8(Xp X Wa)>Kd&&xm(Xp){z3(Xp;ka=Hm;Qj Z1>=qv)Yv Ue J fs=N,lp=-1;R v:xv[Vc])fs=Z fs,X5)P u:kk[Vc])lp=I lp,U7);v8[i]=fs;uz[i]=lp;}Qp+2<N&&Z1<qv;++a J x=Hr],h7=Z{V8,hi[x],v8[a]-1})P c=a+2;c<=h7;++c J y=Kj]X lo[y]>a||uz[c]>=a)M qu m{};Vz=1;Jv=-1;X4=c;vy(Xp X Wa)>Kd&&jv(Xp){z3(Xp;ka=Hm;Yv}}}}Uo}HX AI VF h8(Ux s){VF a[4];Z8<4;U1 a[i]=Yh(s[2*i],s[Jg{0,8,1,9,4,12,5,13})+Yh(s[2*i],s[Jg{2,10,3,11,6,14,7,15});Z8<2;U1 a[i]=Yh(a[2*i],a[Jg{0,1,8,9,4,5,12,13})+Yh(a[2*i],a[Jg{2,3,10,11,6,7,14,15})U0 Yh(a[0],a[1],VI{0,1,2,3,8,9,10,11})+Yh(a[0],a[1],VI{4,5,6,7,12,13,14,15});}AI Zz bi(E*o,Xf*t,Yr*ix,S n){Z8<n;i+=8)*Yn(o+i)=(VF)qx(t,*(Wq*)(ix+i));}AI VF h9(VF x){x=x>80.f?VF{}+80.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=Ys(t+200.5f,VI)-200;VF r=(t-Ys(n,VF))*.693147181f;V(VF)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}AI VF sa(VF x){VI i=W5 x;VF m=(VF)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;V Ys((i>>23)-127,VF)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}AI E hs(VF s Jp s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}AI E hm(VF s){E x=s[0]P i=1;i<8;U1 x=I x,s[i])U0 x;}Zx xu{E ej=50;Kh qH=511;Qg qS Xk Xk,qF Xk Xk,vq Xk,es Xk,el Xk,fn Xk,qQ[512*K5;E*al,*be,*g,*z8,*tm;Uy dm;S KS=0,K=0;Yt)S ra Xk,ca Xk H fc Q,ek Q,xy=10,kg=1,z2 Q,rg Q,qN[Hp,qJ[Hp,mu=1,ct=0,t0=Jq em=0,qj Q,k0=-1;Yp>in[Hp,kn[Hp;Zx sb{S a,b;Uy f,h;};Zl<sb>pr;Uy en,eo;S fd[Hp;Zz fe(Yr*p){qN[0]=0 Xb)qN[Vd=qN[k]+qR[Un];qJ[N]=0;Yd=N;k--;)qJ[k]=qJ[Vd+x9[Un]Wz bj(Y b){xy=b;Uv(qS,0,Y0 qS);Xf c=xy*.01,d=-Hn*xy/kg;Xa){Qg x Xk P j=0;j<512;j++)x[j]=-80;R Zr x[j]=c*H3)-b;R Z2 j+=8)*Yn(qS[i]+j)=h9(*Yn(x+j))P j=N;j<512;j++)qS[Vs=0;qS[i][i]=0;}Z8<512;U1 Qn<512;j++)qF[j][i]=qS[Vs;nh=0 Wz bk(Y qn Ws u=100*qn;R Zr fc[j]*=kg/u;kg=u Wz q6(Y qn){kg=100*qn;Z7<=Xx)in[k]V5,kn[k]V5 Wr in[Qm].Z0 j),kn[Ju+1].Z0 j);Yp>fr;K=0 Xb){V0)fr.Z0 Zt)P Up L fr.Xj)Zt=K++;Yq Zt=fr.back(),fr.pop_back();}}K=(K+7)/8*8;KS=K%256?K:K+8;Zn z=Zn(KS)*(N+1);dm.Xt 5*z+16,0);E*p=dm.Vi;p+=(-Qy)p/4)&7;al=p;be=al+z;g=be+z;z8=g+z;tm=z8+z;fd[0]Yu Zr fd[j+1]=fd[j]+(Ju-Qm+8)/8*8;en.Xt fd[N]+8,0);eo=en;pr.clear(Vv a++)R b:xv[a])if(hi[a]>=lo[b])pr.Z0{a,b,Uy((hi[a]-lo[a]+8)/8*8,1),Uy((hi[b]-lo[b]+8)/8*8,1)})Y2(fc,N,0.)Y2(z2,N,1.);k0=-1;}E at(Jo,S j Q4 al[k*KS+Ug*be[k*KS+Ug Wz ep(){X8 u=mu*qy/kg;Xd pt[508],pq[508];pt[0]=pq[0]=0 Xb)pt[Vd=pt[k]+qN[k],pq[Vd=pq[k]+qJ[Vd;fill(eo.Zy,eo.Qe,0.f)Ke jf=Y3 j,C Uy&v){E*x=&eo[fd[j]]V3 Zq<v Y7;i J6 a;Zw&a,&v[i],J1;a=sa(a);VF b;Zw&b,x+i,J1
;b+=a;Zw x+i,&b,J1;}}Zh W&e:pr)jf(e.a,e.f),jf(e.b,e.h)Wr{S l=Qm,h=Ju+1;rg[j]=u*(Jd*(pt[h]-pt[l])+qR[j]*(pq[h]-pq[l]))/(h-l);ek[j]=fc[j];Xf*x=&eo[fd[j]];E*y=tm+Zt;Yd=l;k<h Wj y[k*KS]=x[k-l];}Qg a0 Xk,a1 Xk,a2 Xk Y2(a0,512,-1e30f)Y2(a1,512,0.f)Y2(a2,512,0.f);ct=0 Xb){V0)a0[Ug=-1e30f,a1[Ug=a2[Zt]Yu Up)if(Kq>1e-3)a0[Ug=xy*(rg[j]+fc[j]),a1[Ug=xy*u*Jd,a2[Ug=xy*u*qR[j]X k<=k0)M Xf t=qN[k],q=qJ[Vd;VF x=VF{}-1e30f,*b=Yn(z8+Uz*m=Yn(tm+k*KS)Jh w=(Yn a0)[i]-(Yn a1)[i]*t-(Yn a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}E c=hm(x);ct+=c Jh y=b[i]-c;b[i]=h9(y<-ej?VF{}-ej:y);}}}Zz je(S r){bi(qQ+r*KS,qF[ra[r]],ca,K)Wz rh(S c){Qg t Xk;bi(t,qS[ca[c]],ra,K)P Vu++)qQ[r*KS+c]=t[r]J2 cu(X8*l,Y*gr){++em;Y z=ct;Yr n=K/8,s0=I k0,0)P Z2 j J6 x;Jx x[i]=j+i<N?E(xy*(l[j+i]-ek[j+i])):0.f;*Yn(el+j)=h9(x);}Uv(es,0,Y0 es)Y2(ra,512,qH)Y2(ca,512,qH)Wr if(Qm<=s0&&Ju>=s0)es[Ug=el[j],Km=Kn=j;R Vu++)je(r);Yd=s0;k<Xx){VF*Hz*G=Yn(g+Uz*b=Yn(z8+Uz*e=Yn es,s{}X k>s0||k0<0 L k>s0)V7:in[k])es[Ug=el[j];Xm)G[i]=b[i]*e[i]T k==s0){Xm)s+=Hu=k0<0?G[i]:(Yn vq)[i]U5{V0)H2+Zt*KS,0,K*4)P Up)Km=j,je(Zt);Ux qK=Yn(al+(k-1)*KS)P Vu J6 v[8]={};Xf*m=qQ+r*KS;Xm,m J6 p=qK[i];v[0]+=*Yn m*p;v[1]+=V4+W7[2]+=V4+2*W7[3]+=V4+3*W7[4]+=V4+4*W7[5]+=V4+5*W7[6]+=V4+6*W7[7]+=V4+7*KS)*p;}s+=A[r/8]=h8(v)*G[r/8];}V0)Hd)P Up)Kn=j,rh(Zt);}E t=hs(s);z+=log(t);t=1/t;Xm)Hu*=t;}R c=0;c<K;c++)be[(V8)*KS+c]=ra[c]!=qH;Yd=V8;k>s0;k--){V7:in[k])Hd)P j:kn[k])Kn=j,rh(Zt);Qg er Xk;VF*A=Yn(be+(k-1)*KS),*x=Yn(be+Uz*G=Yn(g+Uz*y=Yn er,s{};Xm)y[i]=x[i]*G[i],Hu=VF{}P Vu J6 b=y[r/8]X hs(b)Jm)M VF c[8]P q=0;q<8;q++)c[q]=VF{}+b[q];Xf*m=qQ+r*KS;Xm,m+=8)Hu+=*Yn m*c[0]+V4+Kr[1]+V4+2*Kr[2]+V4+3*Kr[3]+V4+4*Kr[4]+V4+5*Kr[5]+V4+6*Kr[6]+V4+7*Kr[7];}Xm)s+=Hu;E t=1/hs(s);Xm)Hu*=t;V7:in[k])H2+Zt*KS,0,K*4)P j:kn[k])Km=j,je(Zt);}Uv(fn,0,Y0 fn)Wr gr[j]=Kq>1e-3?-Kq:0,z-=xy*(Kq>1e-3?Kq*l[j]:0);Yd=s0;k<=Xx L k>s0)V0)gr[j]+=fn[Ug,fn[Ug=0;if(k==N)Yv VF*Hz*b=Yn(be+Uz*v=Yn fn,s{};Xm)s+=Hu*b[i];E t=1/hs(s);Xm)b[i]*=t;if(k>k0)Xm)v[i]+=Hu*b[i];}V z/xy;}Kh qL=12;Y sH[qL]Q,yH[qL]Q,rH[qL]U nh=Wy ut(S ff,Y se Ws gr Q,d Q,l2 Q,g2 Q,f=cu(fc,gr),cz=0;W et=[&](X8*a,X8*b Ws s Yu Zr s+=a[j]*b[j]U0 s;}P it=0;;it++){cz Yu Zr cz+=fabs(gr[j]Q2 cz<se||it>=ff)Yv Y aa[qL]U m=Z nh,qL);X3(gr,N,d)P t=1;t<=m;t Jb h=(nh-t)%qL;aa[h]=et(sH[h],d)*rH[h]Wr d[j]-=aa[h]*yH[h][j]J2 c=.5/xy;if(m J h=(nh-1)%qL;c=1/(rH[h]*et(yH[h],yH[h]));}R Zr d[j]*=c;R t=m;t;t--J h=(nh-t)%qL;Y b=et(yH[h],d)*rH[h]Wr d[j]+=(aa[h]-b)*sH[h][j]J2 gd=et(gr,d),mx Yu Zr mx=I mx,fabs(d[j])Q2 gd<=0 L!nh)Yv nh=0;M}Y st=Jr 10/xy/mx),f2=Jq tr=0 Zh;tr<8;tr++,st*=.35){R Zr l2[j]=fc[j]-st*d[j];f2=cu(l2,g2)X f2<=f-1e-4*st*gd+1e-6*fabs(f))Yv}if(tr==8 L!nh)Yv nh=0;M}S h=nh%qL;R Zr sH[h][j]=l2[j]-fc[j],yH[h][j]=g2[j]-gr[j]H sy=et(sH[h],yH[h]Q2 sy>Kd)rH[h]=1/sy,nh++;X3(l2,N,fc);X3(g2,N,gr);f=f2;}cu(fc,gr)U0 cz Wz fg(E kl){B E c[K5,d[K5 Wr{E*x=&en[fd[j]];Xf*a=al+Zt,*b=be+Zt;Yd=Qm;k<=Ju Wj x[k-Qm]=k>k0?a[k*KS]*b[k*KS]:0;}Hs&e:pr){Yr a=e.a,b=e.b;if(z2[b]<=1e-3)M Yr la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];Xf da=1-z2[a]X z2[a]<=1e-3){fill(e.h.Zy,e.h.Qe,1.f);M}E t=0,u=0,q=da,v=da;Xf*ma=&en[fd[a]],*mb=&en[fd[b]];Z7<=hb-lb Wj t+=c[k]=mb[k]/e.h[k];Z7<=ha-la Wj q+=d[k]=ma[k]/e.f[k];Xf ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;Yd=I ha,hb);k>=la;k--L k<=ha){E&f=e.f[k-la];f+=((ti>0?I 1e-4f,u*ti):1.f)-f)*kl T k>=lb&&k<=hb)u+=c[k-lb];}Yd=Z la,lb);k<=hb;k++L k>=lb){E&f=e.h[k-lb];f+=((qi>0?I 1e-4f,v*qi):1.f)-f)*kl T k
>=la&&k<=ha)v+=d[k-la];}}}Zz yt(Y kl){Xd o Q,p Q;Qg a1 Xk={},a2 Xk={}Xb){V0)a1[Ug=a2[Zt]Yu Up)a1[Ug=Jd,a2[Ug=qR[j];o[k]=Un=0;if(k<=k0)M VF x{},y{},*Hz*qP=Yn(be+k*KS)Jh w=Hu*qP[i];x+=w*(Yn a1)[i];y+=w*(Yn a2)[i];}Un=hs(x);o[k]=hs(y)J2 t=k0<0?0:t0;Yd=k0+1;k<=Xx){qN[k]+=(t-qN[k])*kl;if(k<N)t+=o[k];}t=0;Yd=V8;k>k0;k--){t+=Un;qJ[k]+=(t-qJ[k])*kl;}}Y dn(S qB,S ff,Y se,E kl Ws e Yu r=0;r<=qB;r++){ep();e=ut(ff,se)X r<qB)fg(kl),yt(.8);}V e;}Hq sg{Ks>Zx St{Zo b[WN];E v,c2,qf;S zu;};Y8 E NO=-1e30f;Qg nt Xk,Oc Xk,BT[64][256],LS[513*K5 U LK=0;D Wx P8[256][8];Xf*LP[513];Uy dq;E mb[513];Zl<Zl<D>>ux;Uy cs,z8;Zl<D>ci,bc,hk;Uy sk,p8;Zl<array<E,1>>dum;Y occ=.8;E eps=1e-4,wbe=1,eu=1;ll bl=0,ew=0,si=0,ex=0,ri=Wy qk=-1,ds=0;Yp>dw,jc;Y vr=-1;Y jy=0,rs=0,rw=1e-9;S xr=80,RR=1,RS=5;Y RQ=0;Zl<Wx>bp;Y RT=3,j8=.3,kl=.6;Uy ey,rj;Qg L1 Xk Xk,L2 Xk Xk;Zz jd(){ftz()P m=0;m<256;m Jb n=0;Jx if(m>>i&1)P8[m]K6=i Zh;n<8;)P8[m]K6=0;}}Zz v9(C xu&G,S xl){Yr KS=G.KS;ey.Xc(Zn(KS)*(N+2)+8);rj.Xc(ey Y7);B E y[K5,z[K5 Wr{S l=I Qm,xl-1),h=Ju+1;if(l>=h)M E s=Jq n=0;Yd=h;k>l;k--L k<h)s+=G.at(k,j);E q=Z 1.f,I 0.f,s));y[n]=I q,eps);z K6=I 1-q,eps);}Z8<n;i J6 a;Zw&a,y+Hk);Zw y+i,&a,J1;Zw&a,z+Hk);Zw z+i,&a,J1;}Xm)ey[(h-i)*KS+G.Ug=y[i],rj[(h-i)*KS+G.Ug=z[i];}}Ks>OX Zz fx(xu&G,S qS){Yr K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;K3.mu;ux.Xt N,{}Q2 qS>9999){Hs*v:{&cs,&sk,&p8}Kt(10*qS)Zh W*v:{&ci,&hk}Kt(10*qS);}v9(G,0);{Xf c=G.xy*.01,d=-Hn*G.xy/G.kg;Xa)R Zr L2[j][i]=L1[Vs=c*H3)-E(G.xy);}Q9<Qh>>xs,nx;if(qS>9999)Hs*v:{&xs,&nx}Kt(5*qS);xs.Xt 1,Qh>{});E qf Yu Zr qf+=Jd;xs[0].qf=qf;xs[0].zu=K;Yt)S ag[K5,ca[K5 Y2(ag,520,Ko)Y2(ca,520,Ko)H x8=.2,q9=30;E ez=0;Z8<512;U1 L1[Ko][i]=L2[Ko][i]=0 Y2(LS+K*LK,K,0.f)H t0=jy>0?Z1:0,dx=0;ll dy=bl;bp.Xt N+1,0)X xr)Yd=0,l=N;k+2<Xx)if(RQ>0?(V8-k<=RQ*l&&l-(V8-k)>=5)||l-(V8-k)>=xr:(k+1)%xr==0)bp[k]=1,l=V8-k;B Zo pm Xk[WN];Zo qL[WN];Yg pc Xk;Zx MQ{E sc;D id;};Zl<MQ>mq Xb){V7:G.kn[k])if(ag[G.Ug==j)ag[G.H4 r=G.Zt;ag[r]=j;Qg t Xk;bi(t,L2[j],ca,K)P c=0;c<K;c++)LS[c*LK+r]=t[c];}R Xg)qL[w]Yu j:G.kn[Vd)qL[G.Zt>>6]|=1ull<<(G.Zt&63);Xf Ts=G.qN[Vd;C Zn n=xs Y7;E fh=0;{S c=0 Qq<n;q+=1+n/64)fh+=xs[q].qf,c++;fh/=c T jy>0&&k>40&&!(k&7)&&bl>dy Ws now=Z1,wy=(now-t0-dx)/(bl-dy),zn=jy-now;R i=k;i<N;U1 if(bp[i])zn-=rs/rw*(N-i-1);qS=Z 45000.,I 3000.,zn/(N-k)/I wy,1e-9)));}E e0=0,bn=0,dl Xk;Xf*be=G.be+k*G.KS,*K4 P Vu Jb j=ag[r];pc[r]=Zm if(j==Ko){nt[r]=NO;Oc[r]=dl[r]=0;M}E w=ly[r]-eu*E(G.xy*(G.fc[j]+G.rg[j]));dl[r]=ln[r]-w;e0+=w;Oc[r]=cc*qR[j];bn=I bn,Oc[r]);nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(Jd*Ts-E(qR[j])*Jd+qR[j]*fh)P Xg)pm[r][w]Yu p:kk[j])if(hi[p]>=k L lo[p]<k)pm[r][G.qj[p]>>6]|=1ull<<(G.qj[p]&63),pc[r]=Hm;Yq nt[r]=NO;}}R g=0;g<n32;g++){E*t=BT[g];t[0]Yu m=1;m<256;m Jb l=Us(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}z8.Xc(n)Y2(mb,K+1,NO);mq V5;ew+=n Qq<n;q++){Kw[q];C D Wx*y=(C D Wx*)s.b;E Ky,d Yu g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];E x=s.v+e0+((a+b)+(c+d))-cc*(s.c2-Ts)*s.qf,dp=fh-s.qf;Zo m Yu Xg)m|=qL[Jz __builtin_expect(m!=0,0)J nf=0,r Yu Xg){Zo z=qL[Jz z)nf+=__builtin_popcountll(z),r=w*64+V1(z);}z8[q]=NO;if(nf==1)mq.Z0{x+nt[r]+LS[s.zu*LK+r]+dp*Oc[r],D(q<<9|r)});M}z8[q]=x;x+=I 0.f,dp*bn)X x>mb[s.zu])mb[s.zu]=x;}E Q8=NO,mk[513]P c=0;c<=K;c++L mb[c]<=NO)M VF x=VF{}+NO;Hl*nz=(Ux)nt;H5+nz[i];x=y>x?y:x;}mk[c]=hm(x);Q8=I Q8,mb[c]+mk[c]);}Hs&x:mq)Q8=I Q8,x.sc);X8 z2=qS
/(1-x8);Zn xx=max<Zn>(1,n/min<Zn>(2000,max<Zn>(200,qS/16)));E bg=-1e20f;if(Q8<=-1e25f){qk=-1;V;}W fi=[&]Qy q,E th,E*os,D*oi)AL{Kw[q];Xf bs=z8[q],dp=fh-s.qf,tp=bs+I 0.f,dp*bn);Xf*p=LP[s.zu]U o=0 Zh;tp+p[0]>th;p+=24){VF sc=bs+*(Ux)p+dp*((Ux)p)[1];VI sl=((Wq*)p)[2],wd,ix=sl>>5;if(WN<=4){VI bb=*(C VX*)s.b;wd=Yh(bb,ix)U5 Jx wd[i]=((Yr*)s.b)[ix[i]]U m=tb(W5(sc>th))&~tb(wd<<(31-(sl&31)));VB pb;Zw&pb,P8[m],8);VI pv=Ys(pb,VI);VF a=Yh(sc,pv);VI b=Yh(sl|S(q<<9),pv);Zw os+o,&a,J1;Zw oi+o,&b,J1;o+=__builtin_popcount(m);}V o;}P att=0;;att++,q9*=2){Xf wp=n*20<z2||att>4?-1e20f:Q8-q9;dq.Xc(Zn(K+1)*(K+16)*3+64);E*lp=dq.Vi;lp+=(-Qy)lp/4)&7;R c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){Xf me=wp-mb[c];Zx E2{E k;S r;}e[K5 U m=0;Hl*nz=(Ux)nt;if(mk[c]>me)H5+nz[i]P z=tb(W5(y>I me,-1e25f)));z;z&=z-1 J r=Us(z);e[m++]={y[r],i*8+r};Qj m>24)sort(e,e+m,[](C E2&a,C E2&b Jp a.k>b.k;});Yq R a=1;a<m;a++){E2 x=e[a]U b=a Zh;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}Qp<m;a+=8,lp+=24)Jx{Yg u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((S*)lp)[16+i]=u?e[a+i].r:0;}}Jx lp[i]=NO,lp[8+i]=0,((S*)lp)[16+i]=0;lp+=24 T n*20<z2){q9=60;Yv}p8 V5;B E os[1024];B D oi[1024]V3 q=xx/2;q<n;q+=xx L z8[q]<=NO Ui m=fi(q,wp,os,oi);Z8<m;U1 p8.Z0 os Ql;}for(Zn q=xx/2;q<mq Y7;q+=xx)if(mq[q].sc>wp)p8.Z0 mq[q].sc);Zn rk=z2/xx;if(p8 Y7>rk+1){Qs+rk,Vw;bg=p8[rk];q9=I 4.,1.3*(Q8-bg)+1);Yv}if(wp<=-1e19f){q9=60;Yv}}C Zn sj=2*Zn(z2)+64*(K+16)+1024;if(cs Y7<sj)cs.Xc(sj),ci.Xc(sj);Zn nc=0;W yu=[&]Qy to){p8.Xt cs.Zy,cs.Zy+nc);Qs+to,Vw;bg=p8[to];Zn m=0 V3 c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>bg;}nc=m;}Qq<n;q++L z8[q]>NO)nc+=fi(q,bg,&cs[nc],&ci[nc]Q2 Kb);}Hs&x:mq)if(x.sc>bg){cs[nc]=x.sc;ci[nc++]=x.id;if(Kb)T nc>1.25*z2+64)yu(z2);ex+=nc X!nc){qk=-1;V Qz lg=8;Vk(1u<<lg)<nc*2)lg++;bc.Xt 1u<<lg,0);nx.Xc(nc);hk.Xc(nc);sk.Xc(nc);D m=0;Xf fd=ez;E mx=NO V3 c=0;c<nc;c++){C D id=ci[c],r=id&511;Kw[id>>9];Yr j=ag[r]X pc[r]){Zo z Yu Xg)z|=pm[r][Jz z)M}Qh>&t=nx[m]P Xg)t.b[w]=(s.b[w]|(r>>6==D(w)?1ull<<(r&63):0))&~qL[w];B C Zo mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,J0,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};Zo h=r*0xFF51AFD7ED558CCDull;R Xg)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=J0;D x=h>>(64-lg),tg=h&255;Xf v=s.v+LS[s.zu*LK+r]-cc*Jd*s.c2-fd;S at=-1 Zh;bc[x];x=(x+1)&((1u<<lg)-1)L(bc[x]&255)!=tg)M D i=(bc[x]>>8)-1;C Qh>&o=nx[i];Yg e=o.zu==S(r)P Xg)e&=o.b[w]==t.b[w]X e){at=i;Yv Qj at>=0){si++X v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=I mx,v);M}t.v=v;t.c2=s.c2+qR[j];t.qf=s.qf-Jd;t.zu=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=I mx,v);bc[x]=++m<<8|tg T!m){qk=-1;V;}x8=.7*x8+.3*Z.75,1-Y(m)/nc)X m>1.1*qS+64){p8.Xt sk.Zy,sk.Zy+m);Qs+qS,Vw;E c=p8[qS];D o=0 Zh D Zq<m;U1 if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}bl+=m;nx.Xc(m);ux[k].Xt hk.Zy,hk.Zy+m);ez=mx;xs.Uk(nx)P j:G.kn[k])if(ca[G.Ug==j)ca[G.H4 c=G.Zt;ca[c]=j;bi(LS+c*LK,L1[j],ag,K)T bp[k]Ws a=Z1;bo<WN>(G,k,xs);a=Z1-a;dx+=a;rs+=a;rw+=N-k-1;}}cv<WN>(xs);}Ks>Zz bo(xu&G,Jo,Zl<Qh>>&xs){Yr K=G.K;K3.mu,Ts=G.qN[Vd;Xf*K4,*be=G.be+k*G.KS;B E dl Xk U e4 Xk Y2(e4,512,-1)Wr if(Qm<=k&&Ju>k)e4[G.Ug=j;R Vu++)dl[r]=e4[r]<0?0:ln[r]-ly[r]+eu*E(G.xy*(G.fc[e4[r]]+G.rg[e4[r]]));Uy sc(xs Y7);E Q8=NO Qq<xs Y7;q++J3&s=xs[q];E x=s.v-cc*(s.c2-Ts)*s.qf+wbe*log(be[s.zu]+1e-30f)P e=He=s.b[e];b;b&=b-1)x+=dl[e*64+V1(b)];sc[q]=x;Q8=I Q8,x)J2 rn=0;B E
fn Xk;Uv(fn,0,Y0 fn);Uv(G.vq,0,Y0 G.vq);G.t0=0 Qq<xs Y7;q++Ws w=j8*(sc[q]-Q8)X w<-12)M w=exp(w)Ke&s=xs[q];rn+=w;G.vq[s.zu]+=w;G.t0+=w*s.c2;R e=He=s.b[e];b;b&=b-1)fn[e*64+V1(b)]+=w;}R Vu++)G.vq[r]/=rn;G.t0/=rn Y2(G.z2,N,1.)Wr if(Ju<=k)G.Kq=0;X1 Qm<=k)G.Kq=I 0.,1-fn[G.Ug/rn);G.k0=k;G.nh=Wy dt=G.t0-G.qN[Vd P m=k+1;m<=N;m++)G.qN[m]+=dt*Y(N-m)/(N-k-1.);G.dn(RR,RS,RT,kl);v9(G,k+1);}Ks>Zz cv(Zl<Qh>>&xs){Yp>id(xs Y7)V3 Zq<id Y7;U1 id[i]=i;S kp=min<S>(id Y7,60);X6(id.Zy,id.Zy+kp-1,id.Qe,Y3 a,S b Jp xs[a].v>xs[b].v;});qk=vr=-1;R q=0;q<kp;q++){Yp>r(N);D c=id[q];Yd=N;k--;){D x=ux[k][c];r[k]=x&511;c=x>>9 J2 g=0,e=0,t=0,co=jm Xb L k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*x9[r[k]];t+=qR[r[k]]J2 f=(jt+g)/(jt+100.*(V8))*100*exp(-co*qy-Hn*e)X f>vr)vr=f,jc=r,ds=g;if(co<=qP&&f>qk)qk=f,dw=r;}}Zz go(xu&G,S qS){G.K<=128?fx<2>(G,qS):G.K<=256?fx<4>(G,qS):fx<8>(G,qS);}};Xd KMX=.3;B xu gd;B sg bm;U3 e5(qc&xs,Y jy Ws sm=w3;w3=0;Yp>p(N);Xa)p[i]=i;sort(p.Zy,p.Qe,[]Y9 J x=lo[a]+hi[a],y=lo[b]+hi[b]U0 x<y||(x==y&&a<b);});gd.q6(1/(jt+88.*(V8))Q2 gd.K>(gd.pr.Xj?KMX+.2:KMX)*N)O bm.jd();gd.fe(p.Vi)H Q8=-1;Hx<6;z9++L z9){gd.fe(bm.jc.Vi);gd.k0=-1 Y2(gd.z2,N,1.);gd.bk(1/(jt+bm.ds));}gd.bj(20);gd.dn(z9?3:6,12,8,.6);bm.jy=z9?jy:0;R w=z9?30000:100;;w*=10){bm.go(gd,w)X!bm.jc.Xj||w>3000)Yv}if(bm.jc.Xj)Yv if(bm.qk>Q8){Q8=bm.qk;xs.jd(bm.dw);qp(xs)T(z9&&Q8>0)||Z1>jy)Yv if(bm.qk<0)gd.mu*=1.5;}bm.ux V5 X Q8>0)w3=sm;V Q8>0;}LX S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;X8 TL=atof(envs("ROUTE_TL","4.75"));RNG zk(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);fo();N W0;L0=zh();qP=zh();Qv.Xc(N);qR.Xc(N);x9.Xc(N);dz.Xc(N);jt=0;Xa){Qv[i]=w5();qR[i]=zh();x9[i]=zh();dz[i]=zh();jt+=Qv[i];jm+=x9[i]*L0+qR[i]*dz[i];}SR.Xt(Zn)N*N,0)Kc=Z vx(),100000u)Kc|=Z vx(),1000u)<<17;S qQ W0;xv.Xt N,{});kk.Xt N,{})P e=0;e<qQ;e++Ul W0-1,v W0-1;xv[u].Z0 v);kk[v].Z0 u);}lo.Xc(N);hi.Xc(N);Xa){lo[i]W0-1;hi[i]W0-1;}qA=jt+100.0*(V8);qy=Uj/Ja)qP;kb();Xa)yw[i]={S(qR Ql,Jf}H wq Yu a=0;a<N;a++Ws m Yu b=0;b<N;b++)m=I m,sv(a,b));wq+=m;}u3=I Uj,jt+0.7*wq);c5=.15;u8();jo(Uj/u3);z7();Yp>c3=k2([](S,S v Jp u4(v);}Q2 c3.Xj||!z6(c3)){Zl<Wx>ni(N,0);c3 V5;fp(ni,0,&c3)T!z6(c3))V 1;qc xs;xs.jd(c3);qp(xs)X N>=2 L N>=12&&!e5(xs,TL*.5))for(;xs.zd>qP&&Z1<TL*.9;){qc a=xs;ul(a,zk,Z TL*.96,Z1+TL*.065)Q2 a.zd<xs.zd)xs=a;}{S vs=0;Ue)vs+=hi[i]-lo[i];z5.x5=vs>.26*N*N&&qQ<2*N;Y vl=N>=150&&vs>.22*N*N&&qQ<3*N?.95:.95;uw=w3==0;cm(xs,zk,TL*(N<50?.962:vl),.7);xs=W6?xs:xo;if(N>=50&&!W6 Ws tm=Z1 X fm.n)fm.ut(xs,Z TL*.985,tm+TL*0.05));}}qc s=W6?xs:xo;fb(s,TL*0.994)X!W6&&Z1<TL){s=xo;fb(s,TL);}}Wf&kn=(!W6&&z6(xo.p)&&x0(xo.p)<=qP)?xo.p:xs.p;string er Xb){er+=to_string(kn[xg?V8-k:k]+1);er+=k+1<N?' ':'\n';}fputs(er.c_str(),stdout)U0 0;}
