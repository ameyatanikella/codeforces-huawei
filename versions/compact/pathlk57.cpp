#include<bits/stdc++.h>
#pragma GCC optimize("O1")
#define HX _Pragma("GCC optimize(\"O3\")")
#define LX _Pragma("GCC optimize(\"O1\")")
#define CW __attribute__((__optimize__("O1"),__noinline__))
using namespace std;using ll=long long;using CK=chrono::steady_clock;CK::time_point T_START;clock_t CPU_START;bool CPU_BUDGET;
#ifdef _WIN32
extern "C" __declspec(dllimport)int __stdcall GetProcessTimes(void*,void*,void*,void*,void*);
#endif
static double elapsed(){double w=chrono::duration<double>(CK::now()-T_START).count();if(!CPU_BUDGET)return w;
#ifdef _WIN32
static double t=-1,p=0,u=0;if(w-t>.005){uint64_t a=0,b=0,c=0,d=0;p=GetProcessTimes((void*)(intptr_t)-1,&a,&b,&c,&d)?(c+d)*1e-7:w;t=w;}u=max(u,p+(w-t));return max(u,.5*w);
#else
return max(double(clock()-CPU_START)/CLOCKS_PER_SEC,w*(4.75/4.82));
#endif
}
#define Y double
#define L for(int
#define S int
#define Q return
#define Ze static
#define W continue;
#define P const
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define Zl false;
#define X ;if(
#define M unsigned
#define Zo u=0;u<N;u++)
#define H auto
#define J [505]
#define Zr uint64_t
#define Zs struct
#define Zt elapsed()
#define U s.p
#define Zv (size_t
#define Zw v=0;v<N;
#define Zx size_t
#define Zy qd&s
#define Zz void
#define Z0 i=0;i
#define O bool
#define Z min(
#define Z3 begin()
#define Z4 .size()
#define Z5 inline
#define K Q Zl
#define V ){S
#define G Zh<S
#define Z9 numeric_limits<Y>::infinity()
#define Ya Q true;
#define Yb P Zy,P qx&m
#define Yc Zy,P qx&m
#define Yd P Zy
#define Ye L k=0;k
#define Yf L Z0
#define Yg (S a,S b
#define Yh s.PO
#define Yi [&](S
#define Yj L j=0;j
#define Yk S a=m.a,b=m.b,c
#define Yl L Zw v++)
#define F ;L
#define Yn s.PP
#define R ;S
#define Yp else
#define T ){if(
#define Yr S a
#define Ys s.qz
#define Yt L k
#define Yu 524287)
#define Yv while(
#define Yw sizeof(S)
#define Yx true;
#define Yy break;
#define Yz a=m.a,b=m.b,c
#define E max(
#define Y1 u][v]
#define Y2 Yv IN[IP]>='0'&&IN[IP]<='9'
#define Y3 Ze Zz
#define Y4 Ze Z5
#define Y5 U[k]
#define Y6 qw.qh
#define Y7 Y qf,Y qb
#define Y8 constexpr S
#define I ;Y
#define Xa __builtin_ctzll
#define Xb clamp(
#define Xc empty()
#define Xd )W S
#define Xe second
#define Xf int16_t
#define Xg front
#define C ;}if(
#define Xi }if(
#define Xj IN[IP]
#define Xk Yf<N;i++
#define Xl Yp if(
#define Xm .002*rv
#define Xn Ze S
#define Xo s.qn
#define Xp &65535
#define Xq .001
#define Xr ;}Ze
#define Xs 131071)
#define Xt Ze Y
#define Xu P Y
#define Xv m.c
#define Xw short
#define Xx s.at
#define Xy hi[v]
#define Xz Ys[v]
#define X0 s,m)
#define X1 >>17)
#define D m.a
#define X3 RNG&qw
#define X4 .000002
#define X5 qw.qm()
#define X6 lo[v]
#define X7 fill_n
#define X8 copy_n
#define X9 U[i
#define Va r.qh
#define Vb qj.qk
#define Vc Zh<char>
#define Vd Xq+38*Z.01,Xo)
#define Ve qr+=m.dC;s.Gi+=m.um
#define Vf s,m
#define Vg x=U[a],y=U
#define Vh F a=0;a<N;
#define Vi first
#define Vj a=0;a
#define Vk u,v)
#define Vl (IN[IP++]-'0')
#define Vm )W Y
#define Vn ql(s);
#define Vo s.Ei+=m.un;s.kp();
#define Vp P S
#define Vq )P{Q
#define Vr Yh[b]-Yh[a]
#define Vs __builtin_ctz
#define Vt V u
#define Vu Yn[b]-Yn[a]
#define Vv L Zw++v
#define Vw U.data()
#define Vx i][j]
#define Vy Yi i,S j
#define Vz Yf<N;++i
#define V0 qj.qm[u]
#define V1 Zy,qc&w,RNG&r,Y
#define V2 (S)
#define V3 resize
#define V4 swap
#define V5 ;}S
#define V6 ){Y
#define V7 m.xx
#define V8 >>19)
#define V9 hi[u]
#define Ua Zy,qc&w
#define Ub 1e-12
#define Uc Y4 O
#define Ud =0;L
#define Ue Yt=a;k<b;k++
#define Uf k+1]
#define Ug memcpy(
#define Uh 1./E 1.,kz+
#define Ui nth_element
#define Uj L Zo
#define Uk J J
#define Ul assign(N
#define Um Xv+1
#define Un s.qr
#define Uo qc::qs
#define Up qf,qb
#define Uq jp[v]
#define Ur S v){Q
#define Us 1ULL<<
#define Ut >>32)
#define Uu memmove(p
#define Uv v:xr[u]
#define Uw ;Ye<N;k++
#define Ux m.dC
#define Uy end()
#define Uz m.b
#define U0 lo[u]
#define U1 S v
#define U2 P G>
#define U3 )if(
#define U4 a,b)
#define U5 ;}Yp
#define U6 r.qm()
#define U7 end
#define U8 {Q
#define U9 ++V
#define Wa S((
#define Wb hf[v]
#define Wc xy.p.Xc
#define Wd Yf<x.n;i++
#define We U[g-1],v=U[g]R
#define Wf qw.nh()
#define Wg u:zw[v]
#define Wh sizeof
#define Wi L v
#define Wj N-1
#define Wk 0;Y
#define Wl )W if(
#define Wm a<0||b
#define Wn s,qw,m
#define Wo s.zr(D,Xv);
#define Wp x=U[p1],y=U[p2
#define Wq float
#define Wr F Zo
#define Ws K S
#define Wt Xq*Xo
#define Wu P Zj hk=0x1FFFFu;m.um=Wa n1&hk
#define Wv back
#define Ww ;}Zz
#define Wx m.um
#define Wy m.un
#define Wz ){H
#define W0 Ys[u]
#define W1 =V2 zq()
#define W2 Yl if(y2[v]
#define W3 ji(Vf,1,qf)
#define W4 y==x||y==x+1)K
#define W5 Up,za-1)){vv.tk
#define W6 ;Q
#define W7 (Zj)
#define W8 Zk v)
#define W9 S u
#define Qa S k
#define Qb >>16
#define Qc ~0ULL
#define Qd template<class
#define Qe U.Z3
#define Qf q6&&qe
#define Qg j8.q8
#define Qh p[k]
#define Qi F Zw++v
#define Qj N;++k
#define Qk pair<S,S
#define Ql b=0;b
#define Qm L t=0;t
#define Qn xp[1].vh
#define Qo V p1=D,p2=Xv
#define Qp sv(U4*Xo-Xm(U4
#define Qq V Yz=m.j,d=Um
#define Qr Ys[ye[Va(x7)]]
#define Qs ;Wy=Wa n1 X1+(n2 X1+(n3 X1
#define Qt Wy+=Wa t X1+(z X1)-Wa l X1
#define Qu ;H
#define Qw Z 1.,
#define Qx [i])
#define Qy E 0.,yo.z4-wu)-z6-1.e-12
#define Qz ==0
#define Q0 (Y
#define Q1 };Zs
#define Q2 1;if
#define Q3 X9-1]
#define Q4 ]X v<0)K
#define Q5 X!w.q8)Vn Ya
#define Q6 Yd,RNG&r,qx&m
#define Q7 v=0;Y2)v=v*10
#define Q8 Zi Zx Z0<q Z4;i++)for(H
#define Q9 qx m X!j7(Wn)Vm d=ji(Vf
#define Ja )X
#define Jb Ze G
#define Jc Y4 Y
#define Jd Y qi
#define Je ;copy
#define Jf S(jp Qx,Xf(lo Qx,Xf(hi Qx
#define Jg Yg)U8
#define Jh std::move
#define Ji d9[Y1
#define Jj i+1
#define Jk qa[Y1
#define Jl p+x,Yw*y)
#define Jm ;Zj e=qa[x][y
#define Jn -Wa o1 X1+(o2 X1+(o3 X1
#define Jo Uz-D,y=Um-Uz,t J X x
#define Jp X t>qi)Yy Y qy=(t-q9)
#define Jq x8>=0?x8:p8[X5&4095]/zp
#define Jr reverse
#define Js constexpr Y
#define Jt }CW Y3
#define Ju 0;if
#define Jv D=a;Uz
#define Jw Zi Zx Z0<Zv)N*N;i++)SR
#define Jx 0x9e3779b97f4a7c15ULL
#define Jy -Yh
#define Jz w.zj(m)
#define J0 SR[Zv)a*N+b]
#define J1 j=l;j<=h;j++
#define J2 Yb V Yz=Xv,gj=b-a,gk
#define J3 Wx+=Wa t&Xs+(z&Xs)-Wa
#define J4 size
#define J5 __builtin_popcountll
#define J6 begin
#define J7 V v
#define J8 Ze O
#define J9 -Yn
#define Ka E 0
#define Kb Zh<Y
#define Kc U[c
#define Kd qu[Y1
#define Ke sv(Vk
#define Kf Yd,X3
#define Kg Yu-S
#define Kh V8-S
#define Ki qf*q1
#define Kj jp[u]
#define Kk 1]:N
#define Kl xp[0].vh
#define Km w[Zv)a*n
#define Kn wh+(b-a)
#define Ko X4*v.e+v.cc
#define Kp w=0;w<he;w++
#define Kq u=0;u<N;++u
#define Kr t,Yw*x)U5{Ug t,Jl;Uu
#define Ks 56&15)<yd&&na)u=jv[(
#define Kt TL*
#define Ku i,j
#define Kv ;k++)
#define Kw zd,v)
#define Kx vt[u]
#define Ky &&Vb>=4
#define Kz [t-1]
#define K0 (zg&8191)Qz
#define K1 Zh<pair<string,G>>
#define K2 vt[x]+k8[y]
#define K3 ++k9){Vz V6 qg=-1e6
#define K4 ;Wo s.Ve;Vo w.jj(Vf
#define K5 Q0)Gi*Xq;h8=Q0)Ei*Xq
#define K6 Wa o1&hk)+(o2&hk)+(o3
#define K7 {Ug t,p,Yw*x);Uu,Jl
#define K8 K V7=2;Jv=b;Xv=d-1
#define K9 ;J3 l&Xs+(h&Xs);Qt+
#define Ha __builtin_popcount
#define Hb }Q
#define Hc ;}Y
#define Hd e.to
#define He 0;S
#define Hf U[a
#define Hg b-1
#define Hh ]+qa
#define Hi w.qv
#define Hj wq.n
#define Hk Zt>=qi
#define Hl kg.Zk{
#define Hm J={}
#define Hn array<ll,3
#define Ho Yj<N;j++
#define Hp (k<64?a:b)
#define Hq Jg(Wm<0)?.0:Q0)(J0
#define Hr i=Wj;i>=0;i--Vt=y4
#define Hs Un+Ux,s.Gi+Wx,s.Ei
#define Ht T!(k&3)&&Zt>kt)Yy
#define Hu g[q[i]]U3 e.fc>Ub&&
#define Hv Ug p+y,Kr+y,p,Yw*x
#define Hw [i]-vt[j]:qu[Vx-k8
#define Hx ;Zj l=sr(x,v),h=sr
#define Hy ((v>=B0)-(u>=B0)))
#define Hz vc(B0-1,B0);vw(a-1
#define H0 s);xl();fz(qe);z7(
#define H1 Vw+D,x=Jo<y)K7;Hv)
#define H2 ,z=sr(y,v)K9(h X1)
Zs RNG{Zr s;explicit RNG(Zr x):s(x?x:88172645463325252ULL){}Zr qm(){s^=s<<13;s^=s>>7;s^=s<<17;Q s Hc nh()U8(qm()>>11)*(1./9007199254740992.)V5 qh(S n)U8 V2(((qm()Ut*(Zr)W7 n)Ut;}};Ze P char*envs(P char*k,P char*d){P char*v=getenv(k)W6 v?v:d Xr Vc IN;Ze Zx IP=0;Y3 ni(){IN.V3(1<<22);Zx xq=0 Zi;;T xq==IN Z4)IN.V3(IN Z4*2);Zx r=fread(IN.data()+xq,1,IN Z4-xq,stdin)X r==0)Yy xq+=r;}IN.V3(xq);IN.Zk 0);}Y3 w4(){Yv Xj&&(Xj==' '||Xj=='\n'||Xj=='\r'||Xj=='\t'||Xj=='\v'||Xj=='\f'))IP++Xr ll zq(){w4();ll Q7+Vl;Q v Xr Zj us(){w4();Zj Q7+W7 Vl;v*=1000;if(Xj=='.'){IP++;Zj zm=100;Y2){v+=zm*W7 Vl;zm/=10;}Hb v Xr Y fe(){w4()I Q7+Vl X Xj=='.'){IP++I f=.1;Y2){v+=Vl*f;f*=.1;}Hb v;}Xn N;Ze ll L0,B;Ze Kb>Qv;Ze Zh<ll>hf,jp,t3;Ze Zh<Zj>SR;Ze Zh<G>>xr,zw;Jb>lo,hi;Xt kz,h2;Y4 Zj sr Jg(Wm<0)?0u:J0;}Jc sv Hq&0x1FFFFu)*Xq;}Jc rv Hq X1*Xq;}Jc w5(Y hg)U8 h2==0?.0:log(E kz+hg,Ub))Xr Y q1=1.;Jc ut(Y hg,Y qn,Y dG T h2==0)Q.0;if(qn>1.||kz+hg+dG<1.)Q w5(hg+dG)-w5(hg)I x=dG*qn;if(x>=.05||x<=-.05)Q w5(hg+dG)-w5(hg)W6 x*(1.-x*(.5-x*(1./3.-x*.25)));}Jc w6(Y z V6 zc=z>-20.?z:-20.;zc=zc<.0?zc:.0;int32_t kn=(int32_t)(12102203.0f*(Wq)zc+1064986823.0f);Wq r;Ug&r,&kn,Wh r)I v=z>-20.?Q0)r:.0;Q z>=.0?1.:v Xr O xh;Ze ll pc;Ze ll z2(U2&p){ll y3=0,c=pc;L a:p){c+=jp[a]*y3;y3+=hf[a];Hb c;}Y3 mz(U2&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N Kv{Zj v=SR[Zv)Qh*N+p[Uf];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y3 ga(U2&p,Y&hg,Y&h8){ll Gi,Ei;mz(p,Gi,Ei);hg=K5 Xr Y w7(U2&p V6 hg,h8;ga(p,hg,h8)W6 w5(hg)-Q0)z2(p)/Q0)B-.002*h8 Xr O q4(U2&p T(S)p Z4!=N)K G>qz(N,-1)Uw T Qh<0||Qh>=N||qz[Qh]!=-1)K qz[Qh]=k;}Uj{if(qz[u]<U0||qz[u]>V9)K L Uv U3 qz[u]>=qz[v])K}Ya}Zs Data{S o,p;Xf e,l;};Ze Data ff J;Jb>y4;Xn pd=0;Ze Zh<Zr>pe,v6;Uc m0 Jg(pe[Zv)a*pd+(b>>6)]>>(b&63))&1ULL;}Uc fg Yg){P Zr*da=&v6[Zv)a*pd],*ab=&pe[Zv)b*pd]F w=0;w<pd;++w)if(da[w]&ab[w])Ya K}Uc pf Jg a!=b&&!m0(U4&&E lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!fg(U4;Jt vj(){G>pg(N,0)Wr L Uv)pg[v]++;y4.clear();G>st;Uj if(!pg[u])st.Zk u);Yv!st.Xc Vt=st.Wv();st.pop_back();y4.Zk u)F Uv U3--pg[v]Qz)st.W8 V5 he=(N+63)/64;pd=he;Zh<Zr>fh(Zv)N*he,0),e4(Zv)N*he,0)F Hr[i]F Uv){fh[Zv)u*he+v/64]|=Us(v%64)F Kp)fh[Zv)u*he+w]|=fh[Zv)v*he+w];}}Xk J7=y4[i]F Wg){e4[Zv)v*he+u/64]|=Us(u%64)F Kp)e4[Zv)v*he+w]|=e4[Zv)u*he+w];}}pe=e4;v6=fh;H m1=[&](P Zh<Zr>&bs,W9){G>ul;L Kp){Zr x=bs[Zv)u*he+w];Yv x V b=Xa(x);ul.Zk w*64+b);x&=x-1;}Hb ul;}F round=0;round<4;round++){O k2=Zl L Hr[i];G>d=m1(fh,u)X d.Xc)W G>hs;Wi:d)hs.Zk Xy);sort(hs.Z3,hs.Uy)R qg=V9 Zi Zx k=0;k<hs Z4 Kv qg=Z qg,hs[k]-V2(k+1)Ja qg<V9){V9=qg;k2=Yx}}Xk J7=y4[i];G>a=m1(e4,v)X a.Xc)W G>ls;L u:a)ls.Zk U0);sort(ls.rbegin(),ls.rend())R qg=X6 Zi Zx k=0;k<ls Z4 Kv qg=E qg,ls[k]+V2(k+1)Ja qg>X6){X6=qg;k2=Yx}Xi!k2)Yy}}J8 nj(P Vc&ph,S q9,G>*ul=nullptr){G>pg(N,0)Wr if(!ph[u])L Uv)pg[v]++;Zh<G>>w8(N+1);priority_queue<Qk>,Zh<Qk>>,greater<Qk>>>y5;H m2=Yi v,Qa T X6<=k)y5.push({Xy,v});Yp w8[X6].W8;}Wr if(!ph[u]&&pg[u]Qz)m2(u,q9)F k=q9;k<N Kv{Wi:w8[k])y5.push({Xy,v});w8[k].clear(Ja y5.Xc)K H[h,v]=y5.top();y5.pop(Ja h<k)K if(ul)ul->W8 F w:xr[v]U3--pg[w]Qz)m2(w,k+1);}Ya}Qd fi,class gb>Jb>k3(fi pj,gb gc){G>pk(N),e1(N),x6;Vc ph(N)Qi){pk[v]=zw[v]Z4;++e1[Xy];}Ye<Qj V qk=0,cj=k Zi;cj<N;++cj){qk+=e1[cj]X qk>=cj-k+1)Yy}S qg=-1,zd=k?x6.Wv():-1;Y qt=-Z9 Qi T ph[v]||pk[v]||X6>k||Xy>cj||Xy<k Vm x=pj(Kw X x>qt){qg=v;qt=x;}Xi qg<0)Q{};x6.Zk qg);ph[qg]=1;--e1[hi[qg]]F v:xr[qg])--pk[v];gc(qg);Hb x6 Xr G>ko(P function<Y
(S,S)>&pj)U8 k3(pj,[]V2{})Xr G>jc(U2&nk){G>jq(N)Uw)jq[nk[k]]=k;Q ko(Yi,Ur-Q0)jq[v];})Xr Y pl=1.;Jc fj Jg sv(U4-.002*pl*rv(U4 Xr Y zn(Ur Wb==0?1e18:Q0)Uq/Q0)Wb;}Zs ck{Zs h8{S to;Y fc;S ya;};Zh<Zh<h8>>g;G>d8,it;explicit ck(S n):g(n),d8(n),it(n){}Zz k4 Yg,Y c){g[a].Zk{b,c,V2 g[b]Z4});g[b].Zk{a,0,V2 g[a]Z4-1});}O bfs(S s,S t){fill(d8.Z3,d8.Uy,-1);d8[s]=0;G>q{s}Q8&e:Hu d8[Hd]<0){d8[Hd]=d8[q[i]]+1;q.Zk Hd);Hb d8[t]>=0 Hc e5(U1,S t,Y f T v==t)Q f;L&i=it[v];i<V2 g[v]Z4;i++){h8&e=g[v][i]X e.fc>Ub&&d8[Hd]==d8[v]+1 V6 d=e5(Hd,t,Z f,e.fc)Ja d>Ub){e.fc-=d;g[Hd][e.ya].fc+=d;Q d;}}Hb 0 Hc v0(S s,S t V6 f=0;Yv bfs(s,t)){fill(it.Z3,it.Uy,0);Yv Y d=e5(s,t,1e300))f+=d;Hb f;}Vc w9(S s){Vc pn(g Z4,0);G>q{s};pn[s]=1 Q8&e:Hu!pn[Hd]){pn[Hd]=1;q.Zk Hd);Hb pn;}};Jb>vs(P Vc&m3){G>ze(N,0);Yl if(m3[v])L Wg U3 m3[u])ze[v]++;priority_queue<pair<Y,S>>pq;Yl if(m3[v]&&!ze[v])pq.push({zn(v),-v});G>ul;Yv!pq.Xc J7=-pq.top().Xe;pq.pop();ul.W8 F w:xr[v]U3 m3[w]&&--ze[w]Qz)pq.push({zn(w),-w});Hb ul;}CW Jb>y6(Jd){Vc y2(N,1)R k5=N;G>ul;Yv k5>0&&Zt<qi){G>m4;W2){O ok=Yx L Wg U3 y2[u]){ok=Zl Yy}if(ok)m4.W8 V5 y7=-1;Wi:m4)if(Wb==0){y7=v;Yy}if(y7>=0){ul.Zk y7);y2[y7]=0;k5--;W}S m5=m4[0]F v:m4)if(zn(v)>zn(m5))m5=v;Vc A(N,0);A[m5]=1;Y vk=zn(m5),zm=1;W2)zm+=Uq+vk*Wb F e6=0;e6<40;e6 U9 s=N,t=N+1;ck d(N+2)I qz=0;W2 V6 w=Uq-vk*Wb X w>0){d.k4(s,v,w);qz+=w;}Xl w<0)d.k4(v,t,-w)F Wg U3 y2[u])d.k4(v,u,1e300)Hc f=d.v0(s,t)X qz-f<=1e-9*zm)Yy Vc zf=d.w9(s),hj(N,0)I sp=0,so=He gd=0;W2&&zf[v]){hj[v]=1;sp+=Uq;so+=Wb;gd++C!gd||so<=0)Yy Y nl=sp/so;if(nl<=vk*(1+Ub))Yy vk=nl;A=hj;}G>part=vs(A)F v:part){ul.W8;y2[v]=0;k5--;}Xi k5>0)Wi:vs(y2))ul.W8 W6 ul;Jt ma(K1>&kg,X3,Jd){Zh<ll>m6(N*N),m7(N)F Kq)Vv){ll uu=E 0LL,Wb*Kj-hf[u]*Uq);m6[u*N+v]=uu;m7[v]+=uu;}Xu gf[]={1,4,.3,12,2,.75,.1,30,1.5,6,.5,1000}Zi Y qf:gf T Zt>qi)Yy H jd=m7;H qt=Yi zd,Ur fj(Kw/pl-qf*Y(jd[v])/B+.04*Wf/N;}Qu gg=Yi u){Vv)jd[v]-=m6[u*N+v];}Qu x6=k3(qt,gg)X q4(x6))Hl"joint",Jh(x6)});}}Jb>mb(P Kb>&w,S n,Y sign){Xu INF=Z9;Kb>u(n+1,0),v(n+1,0),mc(n+1);G>p(n+1,0),t4(n+1,0);Vc fk(n+1)F i=1;i<=n;i++){p[0]=i;S j0=0;fill(mc.Z3,mc.Uy,INF);fill(fk.Z3,fk.Uy,0);do{fk[j0]=1;S i0=p[j0],j1=Wk zh=INF;Xu*kh=&w[Zv)(i0-1)*n]F j=1;j<=n;j++U3!fk[j]V6 k6=sign*kh[j-1]-u[i0]-v[j]X k6<mc[j]){mc[j]=k6;t4[j]=j0 C mc[j]<zh){zh=mc[j];j1=j;}}Yj<=n;j++U3 fk[j]){u[p[j]]+=zh;v[j]-=zh U5 mc[j]-=zh;j0=j1;}Yv p[j0]!=0);do{S j1=t4[j0];p[j0]=p[j1];j0=j1;}Yv j0);Hb p;}CW Jb>pr(Y&je V n=N+1;Xu gh=-1e7;Kb>w(Zv)n*n,gh)Vh a++)L Ql<N;b++T!pf(U4)W Km+b]=fj(U4;}Yl{if(X6==0)w[Zv)N*n+v]=Ju(Xy==Wj)w[Zv)v*n+N]=0;}H p=mb(w,n,-1);G>fl(n)F j=1;j<=n;j++)fl[p[j]-1]=j-1;je Ud Vj<n;a++)je+=Km+fl[a]];G>gi(n,-1)Qu cl=[&](){fill(gi.Z3,gi.Uy,-1)R c Ud s=0;s<n;s++U3 gi[s]<0 V x=s;Yv gi[x]<0){gi[x]=c;x=fl[x];}c++;Hb c;}R e7=cl();Yv e7>1 V6 qg=-Z9 R ba=-1,bb=-1;L Vj<n;a++V6 wa=Km+fl[a]]F b=a+1;b<n;b++U3 gi[a]!=gi[b]V6 g=Km+fl[b]]+w[Zv)b*n+fl[a]]-wa-w[Zv)b*n+fl[b]]X g>qg){qg=g;ba=a;bb=b;}}}V4(fl[ba],fl[bb]);e7=cl();}G>t5;L x=fl[N];x!=N;x=fl[x])t5.Zk x)W6 t5;}HX Zs qd{G>p,qz;Zh<ll>PO,PP;ll qr=0,Gi=0,Ei=Wk hg=0,h8=0,qn=1.;Zz kp(){hg=K5;qn=(kz+hg>=1.)?(1./(kz+hg)):2. Ww xw(U2&perm){p=perm;qz.Ul,0);PO.Ul+1,0);PP.Ul+1,0);zr(0,Wj);qr=z2(p);mz(p,Gi,Ei);kp()Ww zr(Yr,S c){Yt=a;k<=c Kv{qz[Qh]=k;PO[Uf=PO[k]+hf[Qh];PP[Uf=PP[k]+jp[Qh];}}Y h6(Vq w5(hg)-Q0)qr*q1-.002*h8 V5 at(Qa Vq(k<0||k>=N)?-1:Qh;}Q1 qx{S xx=0,a=0,b=0,c=0,um=0,un=0,j=0;ll dC=
0;};Y4 Zz jf(Yd,qx&m V Yz=Xv;S pa=Xx(a-1),x1=Hf],xb=U[Hg],y1=U[b],yc=Kc],nc=Xx(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wu)+(n2&hk)+(n3&hk))-K6&hk))Qs)Jn);ll OA=Vr,PA=Vu,OB=Yh[c+1]Jy[b],PB=Yn[c+1]J9[b];Ux=OB*PA-OA*PB;}Uc qp(J2=c-b+Q2(gj<=gk){Ue)L y:xr[Y5]V q=Ys[y]X q>=b&&q<=c)K}}Yp{Yt=b;k<=c Kv L x:zw[Y5]V q=Ys[x]X q>=a&&q<b)K}}Ya}Uc uo(J2=c-b+1;Ue)if(k+gk>hi[Y5])K Yt=b;k<=c;k++U3 k-gj<lo[Y5])K Q qp(X0;}Y4 Zz md(Yc V*p=H1;Ug p,t,Yw*y);}Wo}Y4 Zz uv(Yd,qx&m Qo;S Wp],a=Xx(p1-1),b=U[p1+1],c=U[p2-1],d=Xx(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wu)+(n2&hk)+(n3&hk)+(n4&hk))-K6&hk)+(o4&hk))Qs+(n4 X1)Jn+(o4 X1);ll OM=Yh[p2]Jy[p1+1],PM=Yn[p2]J9[p1+1];Ux=(hf[y]-hf[x])*PM+hf[y]*jp[x]+OM*jp[x]-hf[x]*jp[y]-OM*jp[y];}Uc jr(Yb Qo,Wp]F z:xr[x]V q=Ys[z]X q>p1&&q<=p2)K}L z:zw[y]V q=Ys[z]X q>=p1&&q<p2)K}Ya}Uc k7(Yb Qo,Wp]X hi[x]<p2||lo[y]>p1)K Q jr(X0;}Y4 Zz t6(Yc){V4(U[D],U[Xv]);Wo}Y4 S y8(X3 T N<=1)Q 1;Zr r=X5;Zj hi32=W7(r Ut,lo32=W7 r;S lim=(lo32<3435973837u)?Z Wj,12):(Wj)W6 1+V2(((Zr)hi32*W7 lim)Ut Xr Zh<G>>zb;Jb>up,js;Xt vt J,k8 J,qu Uk,ki,me,ps;Xn za;Xt d9 Uk,e8;Ze ll np Uk;Xn nq J,m8 J;Y3 mf(){Uj{S l=0,n=0;ll a J;Yl if(u!=v T m0(Vk||Xy<=U0)++l;Xl!m0(v,u)&&X6<V9)a[n++]=Wb*Kj-hf[u]*Uq;}sort(a,a+n);ll*p=np[u];p[l]=0;Ye<n;++k)p[l+Uf=p[l+k]+a[k]R x=nq[u]=E l,U0),y=m8[u]=Z l+n,V9);ll kq=*min_element(p+x,p+y+1)F k=x;k<=y Kv Qh-=kq;}Uj L Zw v U9 l=E nq[u],nq[v]-1),r=Z m8[u],m8[v]-1)X l>r){Ji=1e5;W}H f=Yi k)U8 np[u][k]+np[v][Uf;};Yv l<r V m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yp r=m;}Ji=q1*f(l);}}Y3 kr(Y t){ki=.72;me=.55;ps=.48;za=4;L Kq)Vv)Kd=pf(Vk?Ke*t-Xm(Vk-e8*Ji:-1e9;L k9=0;k9<za;K3,Xe=qg;Yj<N;++j V6 q=k9%2?qu[j]Hw[j]X q>qg)Xe=qg,qg=q;Xl q>Xe)Xe=q C qg<-10)qg=Ju(Xe<-10)Xe=qg;Y&x=k9%2?k8[i]:vt[i];x=.55*x+.45*(me*Xe+(1-me)*qg);}}}Y3 va(Yd){L k9=0;k9<2;K3;Yj<N;++j T Ys[k9%2?i:j]==1+Ys[k9%2?j:i]Vm q=k9%2?qu[j]Hw[j];qg=E q,qg)C qg<-10 Vm&x=k9%2?k8[i]:vt[i];x=(x+qg)*.5;}}}Zs pt{Ze Y8 hd=24;using Row=array<Wq,hd>I z5,r,z6 J,jt J,m9 Uk,nt Uk;Y pw Uk,d J,a J;Y ks(W9,U1 Vq abs(z6[u]+1.-z6[v])/sqrt(1.+jt[u]+jt[v])Ww yb(V6 e9 Ud Zo{Y qg=0;Yl if(Kd>-100.)qg=E qg,Ke);e9+=qg;}r=Uh.917*e9);z5=Xq+38.*Z.01,r)I fn Hm,use J;Qm<6;t++){X7(use,N,0.)Wr{H*b=nt[u]R l=nq[u],h=m8[u]I qg=-1.e100;L J1 V6 gl=0.;if(t){L x:zw[u])gl+=1.-m9[x][j]F x:xr[u])gl+=m9[x][j+1];}b[j]=-2.65*np[u][j]*q1/z5-2.*gl-fn[j];qg=E qg,b[j])Hc z Ud J1)z+=b[j]=exp(E-28.,b[j]-qg))F J1)use[j]+=b[j]/=z;}Ho)fn[j]+=.66*log(.005+use[j])Wr{Y avg=0,ra=0;Ho){m9[u][j+1]=m9[u][j]+nt[u][j];avg+=j*nt[u][j];ra+=j*j*nt[u][j];}z6[u]=avg;jt[u]=E 0.,ra-avg*avg);}}Uj{d[u]=a[u]=1;Yl{pw[Y1=Ju(Kd<-100. Vm x=(Ke*r-Xm(Vk-Kx-k8[v]-.19*Ji)/z5;pw[Y1=exp(Xb x*14.-.47*ks(Vk,-24.,14.));}}Yf<6;i++){Uj{Y z=.0005;Yl z+=pw[Y1*a[v];d[u]=1./z Hc z J;X7(z,N,.0005)Wr Yl z[v]+=pw[Y1*d[u];Yl a[v]=1./z[v];}}Row fo(W9,U1)P{Y g=Ke*r/z5,e=-Xm(Vk/z5;Y x=g+e-(Kx+k8[v])/z5,y=Z 1.5,Ji/z5)I z=Z 6.,ks(Vk),zh=(z6[v]-1-z6[u])/N;Y w=V9-U0+1,h=Xy-X6+1;Y p=Xb pw[Y1*d[u]*a[v],1e-11,.999999)I s=sqrt(jt[u]+jt[v]+1.)/N;Y b=Qw abs(zh))I t[]={1.,g,e,x,Z.0,x),E 0.,x-.12),y,sqrt(y),z,z*z*.1,zh,b,Z w,h)/N,E w,h)/N,sqrt(Z w,h)/N),s,(h-w)/N,log(p),p,sqrt(p),-log(1.-p),Y(m0(v,u)),x*z,x*s};static_assert(Wh(t)==hd*Wh(Y));Row q;Yf<hd;i++)q[i]=Wq(t[i])W6 q;}Q1 gm{Wq ju Uk={};Zz xw(T N<50)Q;Ze pt b;b.yb();
Ze Js coef[pt::hd]={-1.8319432,.17749898,-.21911044,-.416854,-2.5525501,.41011205,-1.7329466,-1.6434024,.78913289,-6.1085592,.0082294123,-2.682303,-.67413209,.2479025,1.0860938,3.4955096,.0043030831,.87597756,-2.92076,4.0758953,.73000931,.92285502,-1.0013323,24.156985};Xk)Ho U3 qu[Vx>-100. Wz x=b.fo(Ku)I z Ud c=0;c<pt::hd;c++)z+=coef[c]*x[c]I p=1./(1.+exp(-z));ju[Vx=sqrt(p);}}Y qt(W9,U1 Vq xh?ju[v][u]:ju[Y1;}}fp;Y3 xl(){zb.Ul,{})Vh++a Wz&kh=zb[a]F Ql<N;++b)if(pf(U4)kh.Zk b)R qk=Z 24,S(kh Z4));partial_sort(kh.Z3,kh.Z3+qk,kh.Uy,Yi x,S y)U8 qu[a][x]-ki*k8[x]>qu[a][y]-ki*k8[y];});kh.V3(qk);}up.assign(Zv)N*24,0);js.Ul,0)Vh++a){js[a]=V2 zb[a]Z4 Je(zb[a].Z3,zb[a].Uy,up.Z3+Zv)a*24);}}Zs y9{S qm J[16];M char wb J[16][16],xu J[16];Zz uw(){Xk)Yj<qk;j U9 n=0;Ye<qk;k++U3 qm[i][k]>=0&&qm[i][k]!=qm[Vx)wb[Vx[n++]=k;xu[Vx=n;}}S wc(S i,S j,M wd V n=xu[Vx;Q n?wb[Vx[(wd*n)>>8]:j V5 qk=0,jg=0;Zz gn(Yd){Vz)qm[X9]][jg]=Xx(Jj);jg=(jg+1)&15;qk=Z qk+1,16);uw();}};Ze y9 qj;Xn zs J,zy J;Xn we J,jv J,na;Xn rb,yd;Xt rc,kj;Y3 vl(Kf T N<4)Q;Xt ev J,fr J;Yf+1<N;++i V a=X9],b=X9+1];ev[i]=Qp R ft=0;Yj<Vb;j++)ft+=qj.qm[a][j]==b;we[a]=ft;ev[i]+=rc*(Xq+40*Xo)*ft/16.;fr[i]=ev[i];}na=0;we[U.Wv()]=0;Ho U3 we[j]<rb)jv[na++]=j;S rd=((Wj)*58)/100;Ui(fr,fr+rd,fr+(Wj))I thr=fr[rd]R q9=0;Vz T Jj==N||ev[i]<thr||i-q9+1>=16||!Y6(16)){Yt=q9;k<=i;++k){zs[Y5]=i-k+1;zy[Y5]=k-q9+1;}q9=Jj;}}}Xn ye J,x7=0;Xt ta J;Y3 pz(Yd){Ze pair<Y,S>z4 J;S n=0;Ye+1<Qj V a=Y5,b=U[Uf I v=Qp;z4[n++]={v-E v,ta[a])-ps*k8[b],a};}x7=E 1,Z n,N/10));Ui(z4,z4+x7-1,z4+n);Yf<x7;++i)ye[i]=z4[i].Xe Xr O j7(Kf,qx&m,M qe=0){Zr r0=X5;Zj b0=W7(r0 Ut,b1=W7 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)V x=V2(((Zr)b1*W7 N)Ut,y;{Vp xb=Ys[ye[((b1 Qb)*W7 x7)Qb]],msk=-V2((x7!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vp px=U[x];P Zj cs=Z qe?qe:24u,W7 js[px]);Zr r1=X5 R yf=Ju(qe Ky&&(r1 Ut<1073741824u J7=qj.qm[px][Y6(Vb)Q4 y=Xz;}Xl!cs||W7(r1 Ut<687194767u)y=V2(((Zr)W7 r1*W7 N)Ut;Yp{Zj k1=1u+W7(((Zr)W7 r1*cs)Ut R tb=up[Zv)px*24+Y6(V2 k1)];y=Ys[tb&0xFFFF];yf=tb Qb C W4 Zr r2=X5 R glim=(qe||W7(r2 Ut<2576980378u)?Z 6,N):N;S ks=1+V2(((Zr)W7 r2*W7 glim)Ut;P O lt=x<y;O sd=(r2&1ULL)!=Ju(yf&&((r2>>40)&3ULL))sd=(yf==2)X qe&&((r2>>42)&7ULL)<3ULL V clen=sd?zs[U[y]]:zy[px];ks=clen V5 a1=sd?x+1:Ka,x-ks+1),b1p=sd?y:x+1,c1=sd?Z Wj,y+ks-1):y-1;S b2=sd?Z x,y+ks):E y+1,x-ks+1);V7=0;D=lt?a1:y;Uz=lt?b1p:b2;Xv=lt?c1:x;jf(X0;Ya}if(N>=3&&b1<1073741824u V p1=Y6(N),d=1+y8(qw),p2=p1+d;if(p2>=N)K V7=1;D=p1;Xv=p2;Uz=-1;uv(X0;Ya}Zj rl=W7(X5 Ut R xq=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)xq=4+Y6(5)R d=y8(qw),i=Y6(N);P O fw=(X5&1ULL)!=0;V7=0;D=fw?i:i-d;Uz=fw?i+xq:i;Xv=fw?i+xq+d-1:i+xq-Q2(D<0||Uz<=D||Xv<Uz||Xv>=N)K jf(X0;Ya}Uc four(Kf,qx&m,S qo,S wf){Zr r=X5 R x=Y6(N),y X(r&7)<2&&x7)x=Ys[ye[Y6(x7)]]R u=U[x]X(r&24)&&js[u])y=Ys[up[24*u+Y6(1+Y6(Z 12,js[u])))]Xp];Xl(r&32)Ky J7=V0[Y6(Vb)Q4 y=Xz U5 y=Y6(N)X W4 Yr=Z x+1,y),c=E x+1,y)R p=1+Y6(qo),q=1+Y6(qo)X(r&192)Qz)p=zs[U[y]],q=zy[u]X((r>>12)&15)<(M)wf)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U5 b=a+p,d=c+q;if(Wm>=c||d>N)K8;m.j=c;H cm=Vy V x=Xx(i-1),y=Xx(j-1),v=Xx(i),w=Xx(j)Hx(y,w),t=sr(x,w)H2;};cm(a,c);cm(b,d);Ux=(Yh[d]Jy[b])*(Yn[c]J9[a])-(Yn[d]J9[b])*(Yh[c]Jy[a]);Ya}Uc wg(Yb Qq;Ue)Wi:xr[Y5]U3 Xz>=b&&Xz<d)K Yt=c;k<d Kv Wi:zw[Y5]U3 Xz>=b&&Xz<c)K Ya}Uc fu(Yb Qq;Ue)if(k+d-b>hi[Y5])K Yt=c;k<d;k++U3 k+a-c<lo[Y5])Ws
v1=d-c-(b-a)X v1)Yt=b;k<c;k++U3 k+v1<lo[Y5]||k+v1>hi[Y5])K Q wg(X0;}Y3 t7(Yc Qq;S wh J;H p=Vw Je(p+a,p+b,wh)Je(p+c,p+d,Kn);Uu+a+(d-c),p+b,(c-b)*Yw)Je(wh,Kn,p+d-(b-a))Je(Kn,Kn+(d-c),p+a);s.zr(a,d-1);}Uc jh(Yb)U8 V7==2?fu(X0:V7==0?uo(X0:k7(X0;}Y4 Zz xf(Yc T V7==2)t7(X0;Xl V7==0)md(X0;Yp t6(X0;s.Ve;Vo}Jc ji(Yb,S ux,Y qf=1. T ux==0)Q-Q0)Ux*q1;Xu v=ut(s.hg,Xo,Q0)Wx*Xq)-qf*Q0)Ux*q1-Q0)Wy*2e-6;Q(Un+Ux>B&&Ux>0)?-Z9:v Xr Y p3(Kf,S ux V6 mg=He gd Ud it=0;it<4000&&gd<600;it++){Q9,ux)X d<0&&isfinite(d)){mg+=-d;gd++;}Hb gd?(mg/gd)/.9:1e-6 Xr qd xy;Xt xz=-Z9;Y3 ql(Yd T Un>B)Q;Y f=s.h6(Ja f>xz){xz=f;xy=s;}}Y3 wi(Zy,X3,Jd){qd p4=s;Y T0=p3(s,qw,0),h4=T0,zp=1./h4,q9=Zt Zi long it=0;Un>B;it++T(it&255)Qz V6 t=Zt Jp/E 1e-9,qi-q9);h4=T0*pow(1e-4,qy);zp=1./h4;}Q9,0)X d<0&&Wf>=w6(d*zp)Wl!jh(X0)W xf(X0 X Un<p4.qr)p4=s;}s=Jh(p4);}Zs qc{Ze Y8 q0=1000000;O zt=Zl S q8=0,qv Hm,hh J,zi J;alignas(32)Xf re[528]{},rf[528]{},qu[528]{};Zz go(Yd){Ye<Qj V&w=zi[Y5];w=Xb w+(hh[k]?2:-1),4,20);}xw(s);Ye<Qj)qv[Uf=qv[k]+hh[k];q8=qv[N];}Xn qs(U1,Qa)U8 E{0,X6-k,k-Xy})Ww v7(Yd,Qa J7=Y5;re[k]=X6-k;rf[k]=k-Xy;qu[k]=zi[v];hh[k]=qu[k]*qs(v,k)Ww xw(Yd){Ye<Qj)v7(s,k)V5 zj(P qx&m Vq q8?qv[Um]-qv[D]:0;}using h5=Xw __attribute__((__vector_size__(16)));Qd mh>O nd(S kf,S to,S sh,S&q7,mh&x0)P{if(kf>to)Ya S i=kf;Ze P h5 id={0,1,2,3,4,5,6,7};h5 mg{},y7{}Qu gp=[](P Xf*p){h5 v;Ug&v,p,Wh v)W6 v;}Zi;i<=to;i+=8){h5 x=gp(re+i)-Xw(sh),y=gp(rf+i)+Xw(sh);h5 d=x>y?x:y;d=d>y7?d:y7;if(i+7>to)d&=id<=Xw(to-i);h5 kt=d>Xw(8)X __builtin_memcmp(&kt,&y7,Wh kt))K mg+=d*gp(qu+i);}q7+=mg[0]+mg[1]+mg[2]+mg[3]+mg[4]+mg[5]+mg[6]+mg[7]W6!x0(q7);}Qd mh>S zh(Yb,S jw,mh x0)P{if(zt)Q 0;P Yk=Xv;if(V7==2 V j=m.j,d=c+1,z=-jw X!nd(a,Hg,d-b,z,x0)||!nd(j,c,a-j,z,x0)||!nd(b,j-1,d-j-b+a,z,x0))Q q0;Q z C V7 V Vg[c],u=qs(x,c),v=qs(y,a)X E Vk>8)Q q0;Q qu[a]*u+qu[c]*v-hh[a]-hh[c]V5 q7=-jw;if(rf[a]+c-b+1>8||re[b]+b-a>8)Q q0 X!nd(a,Hg,c-b+1,q7,x0)||!nd(b,c,a-b,q7,x0))Q q0;Q q7 Ww jj(Yb,S q7 T zt)Q;Vp gq=q8;q8+=q7;P Yr=D,c=Xv;if(V7==1){v7(s,a);v7(s,c)U5 Yt=a;k<=c;++k)v7(s,k)X q8){Yt=gq?a:0;k<=(gq?c:Wj);++k)qv[Uf=qv[k]+hh[k]X gq&&q7)Yt=c+2;k<=N Kv qv[k]+=q7;}}};Xt fn;Ze Xu wj=.253,rg=1.29,mi=1.16;Ze Xu drop=2.4;Y3 fv(Yd,W9 V i=W0,qk=Wk r=1./(Vd)I z4[24],zm=.002+100.*Xo;S*kh=up.data()+24*u;Wi:zb[u]V j=Xz,p=Xx(j-1)I wk=Ke*Xo-Xm(Vk,lost=sv(p,v)*Xo-Xm(p,v)R dv=Uo(v,i+(i<j)),du=Uo(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yh[j]Jy[Jj],pm=Yn[j]J9[Jj];dCv=Wb*pm-Uq*om;dCu=om*Kj-pm*hf[u]U5{ll om1=Yh[Jj]Jy[j+1],pm1=Yn[Jj]J9[j+1],om2=Yh[i]Jy[j],pm2=Yn[i]J9[j];dCv=om1*Uq-pm1*Wb;dCu=hf[u]*pm2-Kj*om2 Hc rh=zm*Z.5,.06*dv)+Xb.65*Y(dCv)*q1,-.5*zm,2.*zm)I ri=zm*Z.5,.06*du)+Xb.65*Y(dCu)*q1,-.5*zm,2.*zm)R tb=((rh<=ri?2:1)<<16)|v;Y td=p<0?0:lost-vt[p]I qt=wk-fn*Ji-ps*td-(1-ps)*k8[v]*ki-Z rh,ri)-zm*(.25*abs(i-j)/N)X p>=0)qt-=kj*zm*(we[p]/16.)X v==zb[u].Xg())qt+=.35*zm;Y z=wk*r,reg=z-(k8[v]+Kx)*r,di=abs(Jj-j),rj=r*Ji;Y pu=dCu*(r*q1),pv=dCv*(r*q1)I p5=Xb Z pu+.1*du,pv+.1*dv),-1.,3.)I j8=.29*Z 8.,.2*Z du,dv))-.74*Qw.2*du)-.54*Qw.2*dv)I jy=1.9*z+3.02*reg-1.16*E 0.,reg)-1.18*td*r-1.37*Qw rj);jy+=j8-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zb[u].Xg());jy-=rg*(p>=0?we[p]/16.:0.);jy-=mi*(.39*Xb pu,-1.,3.)+.25*Xb pv,-1.,3.)-.24*Xb Z pu,pv),-1.,2.)+.71*p5+.51*Xb p5,0.,2.));qt=(1.-wj)*qt*(r*4.9)+wj*jy-drop*(Jj==j)R k=qk++;Yv k&&z4[k-1]<qt){z4[k]=z4[k-1];kh[k]=kh[k-1];--k;}z4[k]=qt;kh[k]=tb;}}Xt vb(Yd V6 mg
=.0;Vv)mg+=abs(Y(Wb)*Yn[N]-Y(Uq)*Yh[N])*q1;Q Xb.003*N/(mg+.1),.45,4.);}Xn yg J[32],fx[25][32];Ze Zj qa Uk;Y3 fy(W9,M sh V cs=Z sh,(M)js[u]);Yf<32;++i V h=fx[cs][i];yg[u][i]=cs?up[u*24+h]:u;}}Y3 fz(M sh){Yf<=N;i++)qa[i][N]=qa[N][i]=0;Yt=1;k<=24;++k V6 rk=0,g=He j Ud i=1;i<=k;++i)g+=1./i;Yf<k;++i){rk+=g/k;g-=1./(Jj);Yv j<32&&(j+.5)<32*rk)fx[k][j++]=i;}}L Kq){fy(u,sh)Qi)Jk=(sr(Vk&Xs+((sr(Vk X1<<19);}}Xn f2=2,GAP=6,f3=3;Uc rm(Kf,qx&m){Zr r=X5 R u=Wa Zr(Zj(r))*N)Ut X S(r>>Ks(r Qb Xp)*na)Qb];Xl(r&3)Qz&&x7)u=ye[((r Qb Xp)*x7)Qb]R id=0,x=W0,e=yg[u][(r>>35)&31]R v=e Xp;if(Wa r>>47)&7)<f2 Ky){id=((r>>56)*Vb)>>8;v=V0[id]X v<0||Xx(x+1)==v){id=qj.wc(u,id,(r>>4)&255);v=V0[id Q4}e=v V5 y=Xz X W4 O ze=x<y;O zf=((e Qb)&&((r>>40)&3))?O(e X1:O(r>>42&1)R ks=1+Wa(r>>50 Xp)*GAP)>>14)X Wa r>>43)&7)<f3)ks=zf?zs[v]:zy[u];{if(zf?(x+S(ze)<X6-8||x+S(ze)>Xy+8):(y-S(ze)<U0-8||y-S(ze)>V9+8))K Xi!(e Qb)&&f2>S(r>>47&7)Ky V cn=id;ks=Q2(zf){Yv y+ks<N&&qj.qm[U[y+ks-1]][cn]==U[y+ks])++ks U5{Yv x>=ks&&qj.qm[U[x-ks]][cn]==U[x+1-ks])++ks;}}S z=zf?y+ks:x+1-ks;Yr=D=ze?Z x+1,Ka,z)):y;S b=Uz=ze?(zf?y:x+1):Z x,E y+1,z))R c=ze?E y,Z N,z)):x+1;Xv=c-1;S i=a?Hf-Kk,j=U[Hg],k=Kc-1],A=Hf],hh=U[b],hj=c==N?N:Kc];Zj g=qa[i][hh Hh[j][hj Hh[k][A],h=qa[i][A Hh[j][hh Hh[k][hj];Wx=S(g&Kg(h&Yu;Wy=S(g Kh(h V8;Ux=(Yh[c]Jy[b])*(Vu)-(Yn[c]J9[b])*(Vr);Ya}Xn v8 J[6],xc J,nu;Xt rn,j9;Ze Xf p6 Uk;Y4 S p7(Yd,Yr,S c Vt=Hf-1],v=Kc-1],Vg[c]W6 p6[u][y]+p6[v][x]-p6[u][x]-p6[v][y];}Y3 wl(Yd,W9 V a=W0+1,n=0,k[6]X a<N)L z=0;z<js[u];z U9 b=Ys[up[24*u+z]Xp]R d=abs(b-a)X!b||d<2 Xd v=U[Hg],Vg[b]R A=Uo(x,b)+Uo(y,a)R B=Uo(u,Hg)+Uo(v,a-1)R g=p7(s,U4-S(rn*28000*Q0(d)/N+.16*Z 9,Z A,B)))Ja n>=6&&g<=k[5]Xd t=Z n,5);Yv t&&k Kz<g)k[t]=k Kz,v8[u][t]=v8[u]Kz,--t;k[t]=g;v8[u][t]=y;n=Z 6,n+1);}xc[u]=n;}Uc ro(Q6,S qo,S wf Vt=Va(N),x=W0+1 X!xc[u]||x>=N)Ws y=Ys[v8[u][Va(1+Va(xc[u]))]]X x>y)V4(x,y)X!x||x+1>=y)K Yr=0,b=0,c=0,d=Wk qg=-1e99;Yj<nu;j++){Zr w=U6 R i=1+Wa(w Ut*qo)Ut R k=(w&15)<(M)wf?i:1+Wa(w>>8 Xp)*qo)Qb)R A=x-(w&16?i:0),hj=y-(w&16?k:0),B=A+i,hh=hj+k X!A||A<0||B>=hj||hh>=N Xd f=w&16?p7(s,A,hj):p7(s,B,hh);ll qr=(Yh[hh]Jy[B])*(Yn[hj]J9[A])-(Yn[hh]J9[B])*(Yh[hj]Jy[A])I q=f-qr*j9;if(q>qg)qg=q,a=A,b=B,c=hj,d=hh,Ux=qr C!a)K8;m.j=c;H k4=Vy V x=Q3,y=U[j-1],v=X9],w=U[j]Hx(y,w),t=sr(x,w)H2;};k4(a,c);k4(b,d);Ya}Xt p8[4096];Xn f4,f5;Uc fan(Q6,Y zp,Y qf,Y rp,Y&x8){Zr a=U6,b=U6 R u=Wa Zr(Zj(a))*N)Ut X S(a>>Ks(a Qb Xp)*na)Qb];Xl!(a&3)&&x7)u=ye[((a Qb Xp)*x7)Qb]R i=W0+1,e=yg[u][a>>35&31],v=e Xp;if(S(a>>46&7)<f2 Ky){v=V0[(a>>56)*Vb>>8 Q4 e=v V5 j=Xz X i==j||i-1==j)K O zf=e Qb&&(a>>40&3)?O(e X1:O(a>>42&1)X zf?Uo(v,i-(i>j))>8:Uo(u,j-(i<=j))>8)Ws x=i==N?N:X9],y=!j?N:U[j-1];ll q=Yh[j]Jy[i],p=Yn[j]J9[i]I hb=q1*qf*p,h1=q1*qf*q;S ks=S(a>>43&7)<f3?(zf?zs[v]:zy[u]):1+Wa(a>>50)*f5)>>14)R mn=i<j?(zf?j+1:0):j+1,mx=i<j?(zf?N:i-1):i-Q2(mn>mx)Ws k=zf?Z mx,j+ks):E mn,i-ks);Zj l=Jk,h=qa[u][x Hh[y][v];Xu zm=Xo*Xq;Y th=1/zp,qg=He f6=-1;Qm<f4;t U9 w=k+(zf?t:-t)X w>mx||w<mn)w=zf?mn+t-1:mx-t+Q2(w<mn||w>mx)Yy S o=w?U[w-Kk,d=w<N?U[w]:N;Zj ge=l+qa[y][d Hh[o][x],jw=h+qa[o][d]R dg=S(ge&Kg(jw&Yu,dr=S(ge Kh(jw V8 I xd=p8[b&4095]*th;Y z=rp+dg*zm-dr*2e-6-(Yh[w]Jy Qx*hb+(Yn[w]J9 Qx*h1+xd;if(z>qg){qg=z;x8=xd;f6=w;Wx=dg;Wy=dr;Yy}b>>=12 C f6<0)K k=f6;D=Z{Ku,k});Xv=E{Ku,k})-1;Uz=i+j+k-D-Xv-1;Ux=(Yh[k]Jy Qx*p-(Yn[k]J9 Qx*q;Ya}Xn wm,yh;J8 lift(Yc,qc&w,Y xd,Y7,RNG&r V Yz=Um;O q2=b-
a<c-b;if(Z b-a,c-b)>4||c-a<3)K Zr rq[8]={}Qu&kh=q2?v6:pe;H k4=Yi v Wz*p=&kh[pd*v]F z=0;z<pd;z++)rq[z]|=p[z];}R l=q2?b:a,h=q2?c:b;Yt=q2?a:b;k<(q2?b:c)Kv k4(Y5)R p J,t J,n=0,f=0;O jt=yh&&Va(16)<yh;S ku=-1;L d=0;d<h-l;d U9 k=q2?l+d:h-d-1,x=Y5;O f7=rq[x>>6]>>(x&63)&1 X!f7&&jt&&k==ku){f7=Yx k4(x)C f7 T n>=wm)K t[n++]=x;if(jt&&((q2?zs[x]:zy[x])>1))ku=k+(q2?1:-1)U5 p[a+f++]=x C!n||!f)K if(q2){copy(Qe+a,Qe+b,p+a+f)Je(t,t+n,p+c-n)U5{Jr(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Je(Qe+b,Qe+c,p+a+n)V5 dg=0,de=0,zh=-Jz,u=Xx(a-1),v=u;ll po=Yh[a],dc Ud i=a;i<=c;i U9 x=i==c?Xx(c):p[i],y=Xx(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xs-S(k&Xs;de+=S(j X1-S(k X1;u=x;v=y;if(i==c)Yy S d=Uo(x,i)X d>8)K zh+=d*w.zi[x];dc+=(po-Yh[Ys[x]])*jp[x];po+=hf[x]C Un+dc>B||dg*Wt-de*2e-6-qf*dc*q1+xd<=qb*zh)K copy(p+a,p+c,Qe+a);s.zr(a,c-1);Un+=dc;s.Gi+=dg;s.Ei+=de;s.kp();w.jj(Vf,zh);Ya}Xt uy[65536],co,uz;Xn rr,cp;J8 f8(Q6,Y zp,Y7,Y&x8 V a=(x7&&Va(4)Qz)?(Qr+1)%N:Va(N)R xq=Z N-a,Va(16)<cp?zs[Hf]]:1+Va(rr))R b=a+xq,Vg[Hg],ne=0,nf=N-xq;L i=a;i<b;i++Vt=X9];ne=E ne,U0-i+a);nf=Z nf,V9-i+a)F v:zw[u]U3 Xz<a)ne=E ne,Xz+1)F Uv U3 Xz>=b)nf=Z nf,Xz-xq)C ne>nf)Ws l=Xx(a-1),h=Xx(b)Qu qt=Vy){Zj z=sr(Ku)W6 S(z&Xs*Xo*Xq-S(z X1*2.e-6;}I ki=Ki*(Vu),cq=Ki*(Vr)I c0=qt(l,x)+qt(y,h)-qt(l,h)-ki*Yh[a]+cq*Yn[a];M zu=U6 Xp;Y h4=co/zp,ss=He qz=-1;Y qg=c0+h4*uz*uy[U6 Xp]-Z 2.e-3,qb*8)F k=ne;k<=nf+xq;k++T(k>=a&&k<=b)||(k<a?k:k-xq)<ne||(k<a?k:k-xq)>nf Xd i=Xx(k-1),j=Xx(k)I z=qt(i,x)+qt(y,j)-qt(Ku)-ki*Yh[k]+cq*Yn[k]I nx=uy[(zu+k)Xp]*h4;if(z+nx>qg)qg=z+nx,qz=k,ss=nx C qz<0)K D=Z a,qz);Xv=E b,qz)-1;Uz=qz<a?a:b;jf(X0;x8=E 0.,ss);Ya}Xn gr,mj J[12],nr J;Y3 z7(){L Zw v U9 n=Wk jq[12]Wr{if(Kd<-1e6 Vm x=Kd-ki*Kx R t=Z 11,n)X n==12&&x<=jq[11])W Yv t&&x>jq Kz)jq[t]=jq Kz,mj[v][t]=mj[v]Kz,t--;jq[t]=x;mj[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xn mk;Xt vm,vn,wn;Xt te,f9,bc,xs;Ze Hn>ml[24];Xn zo;Xn gs,p9;Xt tf;Xn nw Uk;Xn cr,bd;Y4 Zz v2(Ua,P qx&m,S q7 T w.zt){xf(X0;Q V5*p=H1;Ug p,t,Yw*y)V5 gq=w.q8;w.q8+=q7;S q9=gq?Hi[D]:0;ll o=Yh[D],r=Yn[D]F k=D;k<=Xv;k U9 v=Y5;H&z=ff[v];Xz=k;Yh[Uf=o+=z.o;Yn[Uf=r+=z.p;S l=w.re[k]=z.e-k,h=w.rf[k]=k-z.l,b=w.qu[k]=w.zi[v];w.hh[k]=b*Ka,E l,h));Hi[Uf=q9+=w.hh[k]C w.q8 T!gq)fill(Hi+1,Hi+D+1,0)X!gq)fill(Hi+Xv+2,Hi+N+1,q9);Xl q7)Yt=Xv+2;k<=N Kv Hi[k]+=q7;}s.Ve;Vo}Zs u0{S z8 J[16],jg=0;O jv=Zl Zz xm(){Uj X7(z8[u],16,-1)Wr Qm<Vb;t U9 v=V0[t]X v>=0)z8[v][t]=u;}}Zs gt{S Ku,k;}R rs(Yd,S g,gt*v3,S ng T!jv||Vb<4)Q 0;Vp u=We m=0,l=0,r=0,jw[4],ul[4],t=jg;H gu=Vy,Qa T i<j?(k<i||k>j):(k>j&&k<i))v3[m++]={Ku,k};}X++jg>=Vb)jg=0;H k4=Vy,S t V a=Q3,b=U[j]R h=i-1,k=j+1;h=Ka,i-zy[a]),k=Z N,j+zs[b]);gu(Ku,k);gu(Ku,h);};Y8 ny=2;L z=0;z<Vb;z++){t=(t+1==Vb?0:t+1)R a=z8[v][t],b=V0[t]X a==u||b==v Xd i=a==-1?-1:Ys[a]+1,j=b==-1?-1:Ys[b]X i==-1&&j==-1)W O p=l<ny&&a!=-1&&i!=g+1,q=r<ny&&b!=-1&&j+1!=g;L x=0;x<l;x++U3 jw[x]==a)p=Zl L x=0;x<r;x++U3 ul[x]==b)q=Zl if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gu(g,j,i)X p){jw[l++]=a;k4(i,g,t)C q){ul[r++]=b;k4(g,j,t)C l>=ny&&r>=ny)Yy}Q m;}}xg;Zs Tide{S at=2048,gv[32768]R xm(ll c,ll g,ll e)P{Zr t=c*Jx+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Q t>>49;}O tg(Yb,Y jk Vq at-gv[xm(Hs+Wy)]<=32 Ww kv(Yd){gv[xm(Un,s.Gi,s.Ei)]=++at;}}vo;Xn ct[24][3],u1[24][3];Zs Relief{Y zk=0,be=0,zv,z5,vu,kq=0;Wq zx Uk;Zz xw(){zk=0 Ww jj(Yd,Y qy){zv=Wt;z5=Vd I jd J;H bf=Yi u,U1){M e=
Jk;Q Kx+k8[v]-(e&Yu*zv+(e V8*X4;};Ye<Wj Kv jd[k]=bf(Y5,U[Uf)R x=Wj-E 1,N/32);Ui(jd,jd+x,jd+Wj)I h=jd[x]+.035*z5 X!kq)kq=h;Yp kq+=.22*(h-kq);be=E.03*z5,kq);zk=.855;zk*=Xb.958-qy,0.,.16)*6.25;vu=.70*z5;Uj Yl zx[Y1=Wq(zk*Xb bf(Vk-be,0.,vu));}Z5 Y ti(S x,S y,S z,S A,S B,S hj Vq zx[x][B]+zx[y][hj]+zx[z][A]-zx[x][A]-zx[y][B]-zx[z][hj];}Z5 Y k4(Yb)P{if(!zk||V7)Q 0.;Yk=Xv;Q ti(a?Hf-Kk,U[Hg],Kc],Hf],U[b],c+1<N?Kc+Kk);}}xn;Zs cu{Zs Way{Xw a,b;S nz;Q1 Ring{Way t4[2];};Ring mem Uk;Zs tj{Xw Ku,x,y;};tj kv(Yb,S g V l=D,c=Uz,h=Um;S zj=g==l?h:g==c?l:c,u2=g==l?c:g==c?h:l;Yr=U[g-1],b=U[g],x=Xx(zj-1),y=Xx(u2)W6{(Xw)a,(Xw)b,(Xw)x,(Xw)y}Ww tk(tj u T xh)V4(u.i,u.j),V4(u.x,u.y)Qu&h=mem[u.i][u.j]R n=2;Qa=0;Yv k<n-1&&(h.t4[k].a!=u.x||h.t4[k].b!=u.y))k++Zi;k;k--)h.t4[k]=h.t4[k-1];h.t4[0]={u.x,u.y,vo.at}V5 n5(Yd,S g,u0::gt*ng,S tc V a=U[g-1],b=U[g]Qu&h=xh?mem[b][a]:mem[a][b]R n=2;Wi=0;v<n;v++Wz q=h.t4[v]X!q.nz)Yy S x=q.a,y=q.b;if(xh)V4(x,y)R i=x<0?0:Ys[x]+1,j=y<0?N:Ys[y]X i==g||j==g)W H k4=Yi p,S q,Qa T p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Q;if(p<q?(p<k&&k<q):(k<=q||k>=p))Q;if(k==q||k==p)Q;ng[tc++]={p,q,k};}X j<N)k4(g,j,i);Xl i>0)k4(i,g,j);Hb tc;}}vv;Zs Memo{Zs Cell{M z4;S nz;Wq v4;}rt[65536];M t8(Yb){M x=U[D]*509+U[Uz],y=U[Xv]*509+U[Uz-1];M z=(Xx(D-1)+1)*509+Xx(Um)+1;Q x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}ru;Xn kw;Zs gw{Y ux=0;Zs bg{Yr,A,b,B0,Ku,na,nb,x,y,gx;qx m;Y jm;S wo(S jw)P{if(a<=jw&&jw<A)Q x+(jw-a)X b<=jw&&jw<B0)Q y+(jw-b)W6 jw-na*(jw>=A)-nb*(jw>=B0)+na*(jw>=i)+nb*(jw>=j);}O rw(Yd,P qc&w,Y7,Y v4,Y qg,O gy){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*(i>=B0)+nb*(j<i);y=j-na*(j>=A)-nb*(j>=B0)+na*(i<=j)Qu&O0=Yh;H&hb=Yn;ll ox=O0[A]-O0[a],oy=O0[B0]-O0[b],px=hb[A]-hb[a],py=hb[B0]-hb[b]Qu bh=Yi u,U1,ll o,ll p)U8(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*Hy*p-(hb[v]-hb[u]-px*((v>=A)-(u>=A))-py*Hy*o;};Ux=bh(a,i,ox,px)+bh(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=Wk jl=0.;H bj=Yi k,S l,S f T k<0||l>=N)Q;W9=Y5,v=U[l];M z=Jk;dg+=f*S(z&Yu;de+=f*S(z V8 X xn.zk)jl+=f*xn.zx[Y1;}Qu vw=[&]Yg){bj(a,b,1);}Qu vc=[&]Yg){bj(a,b,-1);}X A==b){vc(a-1,a);vc(A-1,b);Hz,B0)U5{vc(a-1,a);vc(A-1,A);vc(Hg,b);Hz,A);vw(Hg,B0);}vc(i-1,i);vw(i-1,a);vw(B0-1,j)X i==j)vw(A-1,b);Yp vc(j-1,j),vw(j-1,b),vw(A-1,i);D=Z{a,b,Ku});Xv=E{A,B0,Ku})-1;Uz=A;Wx=dg;Wy=de;jm=v4+W3+jl;S n=-Jz X!gy&&(jm<=qg+qb*n||vo.tg(Vf,jm)))K H bk=Yi l,S r){Yt=l;k<r;k++Vt=Y5,p=wo(k)R d=w.qs(u,p)X d>8)K n+=d*w.zi[u]F v:zw[u]U3 wo(Xz)>=p)K L Uv U3 wo(Xz)<=p)K}Ya}X!bk(a,A)||!bk(b,B0))K if(!w.zt Wz kt=[]V2{K}F k=D;k<=Xv;T k==a){k=A;W}if(k==b){k=B0;W}S r=Um;if(k<a)r=Z r,a)X k<b)r=Z r,b)X k<i)r=Z r,i)X k<j)r=Z r,j)X!w.nd(k,r-1,wo(k)-k,n,kt))K k=r;}}gx=n;jm-=qb*n;Ya}Zz zr(Yd,S*p)P{Yt=D;k<=Xv Kv p[wo(k)]=Y5;}};O gz(Ua,S g,Y v4,Y7,S za T ux>.71)Ws u=We x2=2;S qo=Z nr[v],x2),g0=Z js[u],x2);bg yl{},xa{}I top Ud v2=0;v2<2;v2++){O wk=v2==Q2(v2&&top>0)Yy L ix=0;ix<qo;ix U9 h3=Ys[mj[v][ix]]+1;L jx=0;jx<g0;jx U9 h9=Ys[up[u*24+jx]Xp]X h3==h9||h3==g||h9==g)W{S ka=1,kb=1;Yr=wk?h9:g-ka,b=wk?h3-kb:g,A=a+ka,hh=b+kb,i=wk?g:h9,j=wk?g:h3;if(Wm<0||A>N||hh>N Wl wk&&A>=b&&hh>=a)W H bl=Yi q)U8 a<=q&&q<=A||b<=q&&q<=hh;}X bl(i)||bl(j))W xa.a=a;xa.A=A;xa.b=b;xa.B0=hh;xa.i=i;xa.j=j;O ok=xa.rw(s,w,Up,v4,top,false)X!ok||xa.jm<=top||vo.tg(s,xa.m,xa.jm))W H&m=xa.m;Hn>z4{Hs+Wy}R h=za;Yv h<=zo&&ml[h]!=z4)++h;if(h<=zo)W top=xa.jm;yl=xa;}}}Xi top<=0)K
H&m=yl.m;S t5 J;yl.zr(s,t5)Je(t5+D,t5+Um,Qe+D)K4,yl.gx);Ya}}two;J8 v9;Ze Y8 rx=5;J8 kc(Ua,P qx&m,Y v4,Y7,S za T za==zo)v9=false,kw=8;M xm=ru.t8(X0;H&bm=ru.rt[xm Qb];Wq g1=v4;if(bm.nz&&bm.z4==xm&&vo.at-bm.nz<4800&&v4<=bm.v4+.024*xs)Ws jw=Jz;ml[za]={Un,s.Gi,s.Ei}Qu no=[]V2{K}R v=w.zh(Vf,jw,no)X v==w.q0)K v2(s,w,m,v);v4-=v*qb;S g2[3]={D,D+Um-Uz,Um}R g=-1;Y u3=1e5;H tl=Yi k T k<=0||k>=N)Q;S x=U[k-1],y=Y5 Jm]I z=(e&Yu*Wt-.002*((e V8*Xq)-vt[x]-k8[y]X z<u3)g=k,u3=z;}F t=0;t<3;t U9 k=g2[t];tl(k);ct[za][t]=Xx(k-1);u1[za][t]=Xx(k);}Yt=za+1;k<=zo Kv Yj<3;j U9 x=ct[k][j]X x>=0&&Xx(Ys[x]+1)==u1[k][j])tl(Ys[x]+1)C g>0 Vt=We vu=Z js[u],bd)R n=Z gr,nr[v])I qg=za?-vn:0.,mo=Wk ua=za?-vn-f9*xs:0.;Y tn=za?bc*xs:0.;qx wp,ub;S ry=N,rz=N;P O ym=za&&!v9;Y Xe=qg,jl=0.;S x2=vu+n;S g3=x2?cr:He z0=0,xq=1;S a0=U[g-1],b0=U[g];Zj jw=qa[a0][b0];u0::gt xu[64]R tc=xg.rs(s,g,xu,rx);tc=vv.n5(s,g,xu,tc)F t=-tc;t<g3;t+=t<0?1:2 V z=vu==n?(z0>>1)+((z0&1)?vu:0):z0;S i=g,j=g;if(z<vu)j=Ys[up[u*24+z]Xp];Yp i=Ys[mj[v][z-vu]]+1;S ks=xq X++z0==x2)z0=0,++xq;if(t<0)i=xu[~t].Ku=xu[~t].j,z0=0,xq=Q2(i==j||i==j+1)W Yr=Z Ku),b=E Ku)R xi=i==g?a0:Q3,yi=i==g?b0:i==N?N:X9],xj=j==g?a0:j?U[j-Kk,yj=j==g?b0:U[j];Zj one=qa[xi][yj],two=jw+(i==g?qa[xj][yj]:qa[xi][yi]);ll po=Yh[i],pp=Yn[i],O2=Yh[j]-po,P2=Yn[j]-pp;S k0=i>j?E a+1,b-ks):Ka,a-ks),k1=i>j?Z Hg,a+ks):Z N,b+ks)F zf=0;zf<(t<0?1:2);zf U9 k=t<0?xu[~t].k:zf?k1:k0;if(k==a||k==b)W qx h;S h7=h.a=Z a,k),hh=E b,k),hj=h.b=a+b+k-h7-hh;h.c=hh-Q2(h7==D&&hh-1==Xv&&hj==g2[1]Wl!w.zt&&(w.rf[h7]+hh-hj>8||w.re[hj]+hj-h7>8)Xd xk=k?U[k-Kk,yk=k<N?Y5:N;Zj A=one+qa[xj][yk Hh[xk][yi],h0=two+qa[xk][yk];h.um=S(A&Kg(h0&Yu;h.un=S(A Kh(h0 V8;h.dC=(Yh[k]-po)*P2-(Yn[k]-pp)*O2;Y y2=v4+h.um*Wt-X4*h.un-h.dC*Ki;S d=w.zj(h)I cv=Ju(xn.zk T y2+qb*d+.72*xs<=ua)W y2+=cv=xn.ti(xi,xj,xk,yi,yj,yk)C y2+qb*d<=ua Xd p=w.zh(s,h,d,Yi z)U8 y2<=qb*z+ua;}Ja p==w.q0||y2<=qb*p+ua Vm vx=v4+ji(s,h,1,qf)+cv;Y jk=vx-qb*p;if(jk<=ua)W Hn>z4{Un+h.dC,s.Gi+h.um,s.Ei+h.un}R ix=za;Yv ix<=zo&&ml[ix]!=z4)ix++X ix<=zo Wl jk>0 T vo.tg(s,h,jk)||!qp(s,h))W H xa=vv.kv(s,h,g)X za&&kw){--kw;if(kc(s,w,h,p*qb,W5(xa);Ya}}vv.tk(xa);v2(s,w,h,p);Ya}{H g4=Yi x,S y T x==N||y==N)Q 0.;Y q=K2 Jm]W6 q-(e&Yu*Wt+.002*((e V8*Xq);}I ng=E{g4(xi,yj),g4(xj,yk),g4(xk,yi)});jk+=Z tn,te*ng)X jk<=(ym?Xe:qg)Xd x=U[h7],y=U[hh-1]X gs-nw[x][y]<p9)jk-=tf*xs;if(jk<=(ym?Xe:qg)||!qp(s,h)Wl jk>qg T ym)ub=wp,Xe=qg,jl=mo;qg=jk;wp=h;mo=vx;ry=x;rz=y;}Xl h.a!=wp.a||h.b!=wp.b||h.c!=wp.c){ub=h;Xe=jk;jl=vx;}ua=E ua,(ym?Xe:qg)-tn);}}Xi wp.b){cu::tj t4=vv.kv(s,wp,g)X kc(s,w,wp,mo,W5(t4);Ya}nw[ry][rz]=gs;if(ub.b&&!v9){v9=Yx cu::tj t4=vv.kv(s,ub,g)X kc(s,w,ub,jl,W5(t4);Ya}}Xi za&&two.gz(s,w,g,v4,Up,za))Ya}qx n6;n6.a=D;n6.c=Xv;n6.b=g2[1];n6.dC=-Ux;n6.um=-Wx;n6.un=-Wy;v2(s,w,n6,-v);bm={xm,vo.at,g1};K}Zs bn{S pn=0,n J,zd J;Zz jj(Yd){++pn Uw Vt=Y5,v=Xx(k+1)X n[u]&&zd[u]==v)n[u]++;Yp n[u]=1,zd[u]=v;}}Y zk Yg Vq n[a]&&zd[a]==b?Qw Y(n[a])/E pn,1)):0.;}}xv;Zs tp{using fd=Zr;Ze Y8 hk=3841,hc=8192,hd=12288,h9=4096;Zs Arc{Xw v,ku;Q1 cw{S bo,qm;Y jm;Q1 Set{fd z4;S bp;ll x3;fd sig;Q1 Map{Set jo[hk+1]R qk=He kh[hc]={};Xf Vi[4][h9],qm[4][hk+1];Zz xw(){qk=0;memset(kh,0,Wh(kh));memset(Vi,0,Wh Vi)V5 jg(fd x){M g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yv kh[g]&&jo[kh[g]].z4!=x)g=(g+1)&(hc-1)W6 g V5 k4(fd x,fd sig=0 V&i=kh[jg(x)]X!i){i=++qk;jo[i]={x,-1,0,sig}F Ql<4;b++Wz&w=Vi[b][(sig>>(b*12))&(h9-1)]
;qm[b][i]=w;w=i;}Hb i;}}bq[2];cw r3[2][hd];Arc br J[hd];Xf p[hk]J;fd z4[512],kn[hk],tag J,vy[hk]R n=He J4=3840;Y q9=.283,qm=q9;tp(){RNG r(93979)F z=0;z<512;z++){z4[z]=(U6&~511ull)|z;if(z<505)tag[z]=U6&~(fd(h9-1)<<((z&3)*12));}}Zz gn(Yd,Y qy T qy<qm||n>=J4||n>=hk-1)Q;X8(Vw,N,p[n++]);qm+=(.985-q9)/J4 Ww tq(Zy,Y kt,S x4=0,Y qf=1.){X8(Vw,N,p[n])R r=n+1-x4;X7(kn,r,0);X7(vy,r,0);Map*x=bq,*y=bq+1;cw*u=r3[0],*v=r3[1];x->xw();x->jo[x->k4(0)].bp=0;u[0]={N,-1,0}I zv=Xo*Xq;Y qg=Ub;S U7=-1,n7=-1;Y x8=0;H w=[&]Yg){Zj h=qa[a][b]W6(h&Yu*zv-(h V8*X4;}R by[hk]Uw Ht y->xw();Yj<r;j U9 v=p[j+x4][k];kn[j]^=z4[v];vy[j]^=tag[v];by[j]=y->k4(kn[j],vy[j])V5 q=He cn=Y5,kj=k?U[k-Kk;x8+=w(kj,cn)Jy[k]*jp[cn]*q1*qf;L h=1;h<=x->qk;h++){Set&kf=x->jo[h]X kf.bp<0)W L Ql<4;b++)L t=y->Vi[b][(kf.sig>>(12*b))&(h9-1)];t;t=y->qm[b][t]){fd q7=kf.z4^y->jo[t].z4;S z=q7&511 X(z&3)!=b||z>=N||q7!=z4[z]||lo[z]>k||hi[z]<k Vm vx=-1e30;S arg Ud i=kf.bp;i>=0;i=u[i].qm V6 f=u[i].jm+w(u[i].bo,z)X f>vx)vx=f,arg=i;}vx-=kf.x3*jp[z]*q1*qf;Set&to=y->jo[t];to.x3=kf.x3+hf[z]X q>=hd)W br[k][q]={(Xw)z,(Xw)arg};v[q]={z,to.bp,vx};to.bp=q;if(t==by[r-1]V zd=k+1<N?U[Uf:N;Y f=vx-x8+w(z,zd)-w(cn,zd)X f>qg)qg=f,U7=k,n7=q;}++q;}Xi!q)Yy V4(Vk;V4(x,y)C U7<0)Q;H yo=U;Yt=U7;k>=0;k--Wz a=br[k][n7];n7=a.ku;yo[k]=a.v C q4(yo)&&w7(yo)>s.h6()+Ub T z2(yo)<=B)s.xw(yo),Vn Xl qf<2.5&&Zt<kt)tq(s,kt,x4,qf==1.?1.5:2.5);}}};Ze tp wq;Zs Flow{Zr tr J[8]={};Xf ku Hm,p5 Hm R ts=Wk v2=1.,nov=1.,wr=1.,wt=-1.;Zz yp(Yd,Y q3 V dif=0,k4=0,r4=0 Uw Vt=Y5,v=k==Wj?N:U[Uf;Zr&kh=tr[u][v/64],h=Us(v&63);dif+=v!=ku[u];k4+=!(kh&h);kh|=h;r4+=Z 12,abs(p5[u]-k));p5[u]=k;ku[u]=v C++ts==1)Q;Y z=dif+.03*N;v2+=.2*Q0(dif)/N-v2);nov+=.2*(k4/z-nov)I bt=Xb r4/(9.*z)-(1.23-.46*q3),-.55,.55);wr=exp(.5625*bt)I g5=nov;if(wt<0&&q3<vm&&q3>=.18&&g5<.07){wt=q3;vm=q3;}}}v0;Zs bv{S mp=1,g6=12,r5=5;S r6=2048,wf=5;Y bw=.35,q9=.28;Zs bx{ll qr;Y z4;S cj,jk,bf,q7;Q1 List{bx a[16]R n,pw;Zz put(bx q V j=n++;Yv j&&a[j-1].z4<q.z4)a[j]=a[j-1],--j;a[j]=q;}Q1 n8{qx m;S mid=0,q7=Wk qt=0,z4=0;};Xt g7(Y amp,M wd,W9,Ur amp*uy[((wd^M(u*509+v))*0x9e3779b9u)Qb];}O g8(Yd,P qc&w,S h,Y7,Y xd,Y n9,M wd,n8&yo){List ze[41],q2[41]R tt[2]={};Xu zv=Xo*Xq;P O cx=kz+s.hg>=1.;Vp f=U[h-1],t=U[h];M kq=qa[f][t]F zf=0;zf<2;zf U9 n=zf?N-h:h;H g9=zf?q2:ze;L kk=0;kk<=Z n-1,g6);kk U9 i=zf?h+kk:h-kk;W9=zf?X9]:Q3 X Uo(u,h-1+zf)>8||(!kk&&mp==2))W H&q=g9[tt[zf]];q.n=0;q.pw=u X!kk)q.put({0,0,h,0,0,0});Yp L xq=1;xq<=Z n-kk,r5);xq U9 c=zf?i+xq:i-xq;qx m;D=zf?h:c;Uz=i;Xv=(zf?c:h)-1 X!qp(X0)Yy S q7=w.zh(Vf,Jz,[]V2{K}Ja q7==w.q0 Xd p=c?Kc-Kk,d=c<N?Kc]:N;M jw=qa[p][d Hh[Q3][X9]];M jy=zf?qa[p][t Hh[Q3][d]:qa[p][X9]Hh[f][d]R g=S(jy&Kg(jw&Yu,r=S(jy Kh(jw V8;ll cy=(Yh[Um]Jy Qx*(Yn[i]J9[D])-(Yn[Um]J9 Qx*(Yh[i]Jy[D]);q.put({cy,g*zv-r*X4-cy*Ki-q7*qb,c,g,r,q7})C q.n)++tt[zf];}}L Vj<tt[0];a++)L Ql<tt[1];b++Wz&x=ze[a]Qu&y=q2[b]R u=x.pw,v=y.pw X(u==f&&v==t)||(mp==3&&u!=f&&v!=t))W M e=Jk R g=S(e&Kg(kq&Yu,r=S(e Kh(kq V8 I z6=g*zv-r*X4+xd;Y wu=g7(n9,wd,Vk I uc=Qy;Wd Wz&l=x.a[i]X cx&&l.z4+y.a[0].z4<uc)Yy Yj<y.n;j++Wz&z=y.a[j]X cx&&l.z4+z.z4<uc)Yy qx m;D=l.cj;Xv=z.cj-1;Uz=W0+1;m.j=Xz;Wx=g+l.jk+z.jk;Wy=r+l.bf+z.bf;Ux=l.qr+z.qr;S q7=l.q7+z.q7;Y d=W3-qb*q7;if(d+xd<=0 Vm q8=d+xd+wu;if(q8>yo.z4)yo={m,h,q7,d,q8},uc=Qy;}}Hb yo.mid!=0;}Y3 tu(Ua,P n8&yo Wz&m=yo.m;S h=yo.mid;H b=Qe X Uz<h)rotate(b+D,b+Uz,b+h)X m.j>h)rotate(b+h,b+m.j,b+Um
)K4,yo.q7);}O r7(V1 zp,Y7 V h=1+Va(Wj)X x7&&Va(8)<wf)h=Z Wj,Qr+1);n8 a;M wd=U6 X!g8(s,w,h,Up,p8[wd&4095]/zp,bw/zp,wd,a))K tu(s,w,a)Q5}};Y3 kl(Yd){L Vj<N;++a){ta[a]=-1e9;L c:zb[a])ta[a]=E ta[a],sv(a,c)*Xo-Xm(a,c)-ps*k8[c]);}}Y3 ea(Ua,M qe){xh=!xh;V4(hf,jp);V4(zw,xr);V4(pe,v6);Jr(y4.Z3,y4.Uy);Xk V l=lo[i];lo[i]=Wj-hi[i];hi[i]=Wj-l;ff[i]={S(hf Qx,Jf};V4(vt[i],k8 Qx;xc[i]=0;Yj<i;j++){V4(SR[i*N+j],SR[j*N+i]);V4(p6[Vx,p6[j]Qx;V4(d9[Vx,d9[j]Qx;V4(qu[Vx,qu[j]Qx;V4(nw[Vx,nw[j]Qx;}}Qm<Vb;t U9 a J;X7(a,N,-1)Wr{U1=V0[t]X v>=0)a[v]=u;}Uj V0[t]=a[u];}qj.uw()Qu r8=[&](qd&x){Jr(x.p.Z3,x.p.Uy);x.zr(0,Wj);};V4(zs,zy)X xv.pn){bn fr{};fr.pn=xv.pn;X7(fr.zd,N,-1)Vh a U9 b=xv.zd[a]X b>=0)fr.zd[b]=a,fr.n[b]=xv.n[a];}xv=fr C v0.ts V jw J;X7(jw,N,N)Vh a++){jw[v0.ku[a]]=a;v0.p5[a]=Wj-v0.p5[a];}X8(jw,N,v0.ku)Vh a++){v0.tr[a][N/64]&=~(Us(N%64))F Ql<a;b++Wz&x=v0.tr[a][b/64]Qu&y=v0.tr[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Us(b%64),y^=Us(a%64);}}}r8(s);r8(xy);w.xw(s)Uw)Hi[Uf=Hi[k]+w.hh[k];Yf<Hj;i++)Jr(wq.p[i],wq.p[i]+N)R cz J,c2 J;Uj{Yr=U0,b=V9 F v:zw[u])a=E a,Xz+1)F Uv)b=Z b,Xz-1);cz[u]=a;c2[u]=b;}Xu ti=.47,dis=.65,qr=.72;Uj Yl if(Kd>-100. V i=W0,j=Xz;H tv=Yi a,Qa,S d V qz=k-(d<k)I eb=Y((Yh[k]Jy[d])*jp[a]-(Yn[k]J9[d])*hf[a])*q1;S ks=Ka,E cz[a]-qz,qz-c2[a]))W6 qr*Xb eb,-.4*xs,2.*xs)+dis*xs*Qw.24*ks);}I rj=Z tv(u,j,i),tv(v,Jj,j));Kd=Ke*Xo-Xm(Vk-.075*Ji-ti*(rj+xs*.55*abs(i-j)/N);}va(H0);kl(s);pz(s)Xr Y8 u4=32,tw=5;Ze Js t9=.29,bz=1.3;J8 arch(V1 zp,Y7 Vt=Va(N)X x7&&Va(3)Qz)u=ye[Va(x7)]R v=yg[u][Va(32)]Xp;if(Va(3)Qz&&nr[u]){v=u;u=mj[v][Va(Z nr[v],5))]V5 b=W0+1,c=Xz X b+2>c)Ws l=Z b,1+Va(tw)),q=Z N-c,1+Va(tw)Ja Va(2))l=zy[u]X Va(2))q=zs[v]R a=b-l,d=c+q;if(a<0||d>N)Ws ne=E{b+1,U0-4,X6-5}),nf=Z{c-1,V9+6,Xy+5}Ja nf<ne)K ll h7=Vr,fm=Yh[d]Jy[c],hb=Vu,h1=Yn[d]J9[c]R Vg[d-1],i=a?Hf-Kk,j=d==N?N:U[d],f=U[b],t=Kc-1];M k4=qa[i][f Hh[t][j]+Jk;M sub=qa[i][x Hh[u][f Hh[t][v Hh[y][j]I wh=bz/zp;Y qg=0;bv::n8 yo;L h=ne;h<=nf;h U9 k=U[h-1],z=U[h];M A=k4+qa[k][x Hh[y][z],B0=sub+qa[k][z];qx m;Jv=b;m.j=c;Xv=d-1;Wx=S(A&Kg(B0&Yu;Wy=S(A Kh(B0 V8;Ux=(Yh[h]Jy[b])*hb-(Yn[h]J9[b])*h7+(Yn[c]J9[h])*fm-(Yh[c]Jy[h])*h1;Y jl=p8[U6&4095]*wh;Y ec=Wx*Xo*Xq-Wy*2.e-6-Ux*Ki+jl;if(ec+qb*Jz<=qg)W qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;H no=[]V2{K}R ze=w.zh(s,p,w.zj(p),no)X ze==w.q0 Xd q2=w.zh(s,p2,w.zj(p2),no)X q2==w.q0 Vm q7=W3+jl-qb*(ze+q2)X q7<=qg||!qp(s,p)||!qp(s,p2))W qg=q7;yo={m,h,ze+q2,q7,q7}C!yo.mid)K bv::tu(s,w,yo)Q5}Zs Drift{Xw lag[32]J;S at=Wk b3=-1;Y yp(Yd,S n,Y ca,S k2,Y ud,Y ki V u5=0,xm=at++%n;Xk Vt=X9],v=Xx(Jj);u5+=lag[xm][u]!=v;lag[xm][u]=v C at<=n)Q 1.;Y u6=(u5+.05*N)/(k2+.05*N)I cn=(N*(1.-exp(-ud*8192*n*.46/N))+.05*N)/(ca+.05*N)I rel=Xb u6/cn,.35,2.5)X b3<0)b3=rel;b3+=.17*(rel-b3)W6 pow(b3,ki);}}b4;Zs Purse{Y c J,p J,r9 J,bb J;Zz jy(){X8(vt,N,r9);X8(k8,N,bb);X8(vt,N,c);X8(k8,N,p)Ww b5(){X8(r9,N,vt);X8(bb,N,k8)Ww ed(Yd V6 v1=.05;Y wj=.92;Y ha=.1;L i=1;i<N;i++Vt=Q3,v=X9];M q=Jk;Y ee=(q&Yu*Wt-(q V8*X4;Y err=ee-c[u]-p[v]I d=v1*Xb err,-xs,xs)I r=.5;c[u]+=r*d+ha*v1*(r9[u]-c[u]);p[v]+=(1.-r)*d+ha*v1*(bb[v]-p[v])Hc y=0;Xk){vt[i]=r9[i]+wj*(c[i]-r9 Qx+y*.5;k8[i]=bb[i]+wj*(p[i]-bb Qx+y*.5;}}}ue;Zs Filter{Y uf=-.9926;O mq(Yb,Y ec,Y xd,Y qy,Y zp,Y qf,Y mr,O paid,P qc&w,Y qb T ec+xd<mr-1.78*xs)K H jd=Vy T i<0||j==N)Q 0.;S x=X9],y=U[j];M q=qa[x][y]W6(K2-(q&Yu*Wt+(q V8*X4)/xs;};Yk=Um;Y d0=jd(a-1,b),d1=jd(Hg
,c),d2=jd(c-1,a)I h=E{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})I q=(ec+xd)/xs;Y z4=(.37025)*(1.)+(.1487)*(qy)+(1.2146)*(1./(zp*xs))+(.09235)*(Qw xd/xs))+(.4611)*(Z 2.,q))+(.2091)*(h)+(-.895)*(g)+(-.2493)*(Xb Ux*Ki/xs,-1.,1.))+(-.46725)*Q0(qy>=vm))I p0=jd(a-1,a),p1=jd(Hg,b),p2=jd(c-1,c);z4+=(1.4348)*(E{p0,p1,p2}));z4-=(.273175)+.9926;O b6=z4>=uf;uf=Xb uf+.0022*(b6-(.72*(.45+qy))*paid),-6.,2.)W6 b6;}}cb;Zs Shuttle{S p J,at J,m,b7 Hm,b8=0;ll A Hm,hc J={Q1 jz{U1[9],n=0;ll o=0,h=0,c=0;Zz k4(W9){v[n++]=u;c+=o*Kj;o+=hf[u];h+=Kj;}}x;Zs e2{S g=0,e=0;ll ms=Wk cc=0;}t;S node(Yr Vq a<0||a>=m?N:p[a]Ww xm(){Yf<m;i++Vt=p[i];at[u]=i;A[Jj]=A[i]+hf[u];hc[Jj]=hc[i]+Kj;}Wd)at[x.v[i]]=-1;}e2 j7 Yg,P jz&y)P{W9=node(a-1),v=node(b)Qu b9=[&](P jz&r)U8 r.n?qa[u][r.v[0]Hh[r.v[r.n-1]][v]:Jk;}Qu zx=[&](P jz&r Wz&z=xn.zx;Q r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[Y1;};M l=b9(x),r=b9(y)W6{t.g+S(l&Kg(r&Yu,t.e+S(l Kh(r V8,t.ms+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(hc[m]-hc[b]),t.cc+(xn.zk?zx(x)-zx(y):0.)}Ww yq Yg,P jz&y,P e2&v){Uu+a+x.n,p+b,(m-b)*Yw);Wd)b7[p[a+i]=x.v[i]]=b8;m+=x.n-y.n;x=y;t=v;xm();}O nd(V1 zp,Y7){++b8;S root=x7&&Va(2)?Qr:Va(N)R x2=4;m=N;x=jz{};t={0,0,Un,0.};X8(Vw,N,p);X8(Yh.data(),N+1,A);X8(Yn.data(),N+1,hc)R jg=0;e2 jm;jz Vi;Y xt=-1e12;Yj<4;j U9 xq=1+Va(x2),a=Xb root+1-xq+Va(xq),0,N-xq);jz y;Yf<xq;i++)y.k4(p[a+i]);e2 v=j7(a,a+xq,y)I qt=Wt*v.g-Ko+vt[p[a+xq-1]]+k8[p[a]]+.3*r.nh()/zp;if(qt>xt)xt=qt,Vi=y,jm=v,jg=a;}yq(jg,jg+Vi.n,Vi,jm)I xd=p8[U6&4095]/zp;L za=0;za<16;za U9 u3=0,xt=m,f=x.v[0],l=x.v[x.n-1];Wd Vt=x.v[i]F a:zw[u])u3=E u3,at[a]+1)F b:xr[u]U3 at[b]>=0)xt=Z xt,at[b])C u3>xt+x2)Ws qg=-1,yr=-1,gx=Wk qt=-1.e12,ng=0;e2 v1,U7;jz ul;S c3=5;H zz=Yi ef,S Wv){jz y;L n=0;n<=x2;n U9 a=ef-Wv*n,b=a+n;if(Wm>m)Yy if(n Vt=p[Wv?a:Hg]X b7[u]==b8)Yy if(Wv){y=jz{}F q=a;q<b;q++)y.k4(p[q])U5 y.k4(u)C a>xt||b<u3||(!za&&!n))W e2 v=j7(a,b,y)I pw=Wt*v.g-Ko+xd X!n V6 jk=ut(s.hg,Xo,Xq*v.g)-Ko+xd-(v.ms-Un)*q1*qf;if(jk+w.q8*qb<=ng||vo.at-vo.gv[vo.xm(v.ms,s.Gi+v.g,s.Ei+v.e)]<=32 Xd d=0 X!w.zt){Xk Vt=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.qs(u,i)X h>8){d=w.q0;Yy}d+=w.zi[u]*h;}}jk-=qb*(d-w.q8)X d!=w.q0&&jk>ng)ng=jk,yr=a,U7=v,gx=d;W}Y d=0 X!w.zt)Wd Vt=x.v[i],off=a+i;d+=w.zi[u]*E{0,U0-off-n,off-V9});}ll ms=t.ms+x.c+A[a]*x.h+(hc[m]-hc[b])*x.o+Z x.o*y.h,y.o*x.h)I z4=pw+vt[y.v[n-1]]+k8[y.v[0]]-Ki*(ms-Un)-qb*d;if(z4<-.54*xs)W z4+=.26*r.nh()/zp;if(z4>qt)qg=a,ul=y,qt=z4,v1=v;}};zz(jg,0)X u3<=xt)zz(u3,0),zz(xt,1);Yf<Z c3,js[l]);i U9 a=at[up[l*24+i]Xp]X a>=0)zz(a,1);}Yf<Z c3,nr[f]);i U9 b=at[mj[f][i]]X b>=0)zz(b+1,0)C yr>=0){yq(yr,yr,jz{},U7);X8(p,N,Vw);s.Gi+=U7.g;s.Ei+=U7.e;Un=U7.ms;s.kp();s.zr(0,Wj);qx h;h.c=Wj;w.jj(s,h,gx-w.q8);vo.kv(s)Q5}if(qg<0)K jg=qg+x.n;yq(qg,qg+ul.n,ul,v1);}K}S batch(V1 qy,Y zp,Y7 T qy<.065||qy>.958)Q 0;Q nd(s,w,r,zp,Up);}}cd;Y3 eg(Zy,X3,Jd,Y bw=1.,Y mu0=.0 T bw>.5&&N>=50)kr(Uh s.hg));ue.jy();xn.xw()I ug=.12;Xu curve=.11,db=1,dd=.982,CH=.059,fade=.058;Vp mp=1,qo=4,wf=6;Xu eh=1.82,fa=.35,pEnd=.747;nu=2;rn=.6;Y qq=1./pl;j9=29000/(qq*100+.002);Vz){xc[i]=0;Yj<N;++j)p6[Vx=S(j9*(qq*sv(Ku)-Xm(Ku)));}j9*=q1;Xu live=.874,f6=1.4,rho=.27,vk=.05;Y b3=-1;S ej J;Xk)ej[X9]]=Xx(Jj)R ju=8;Vp GRate=256;co=1.18;uz=1;rr=7;cp=5;if(N>=50)for(Y&d:uy V6 u=(Y6(1048576)+.5)/1048576.;d=-log(-log(u));}te=.82;f9=.34;bc=.7;xs=Vd;mk=12;wn=1.63;cr=30;bd=5;vm=.039;Xu ek=.76,gateW=1,ce=1.5;Vp ft=8;tf=.30;p9=3;Xu lose=2.52;gr=bd;if(gr&&N>=50)
z7()I q3=0;Xu ramp=lose*1.875,c4=.018;Vp liftR=7;wm=4;yh=6;f4=4;f5=GAP;Yf<4096;i++)p8[i]=-log((i+.5)/4096.);rb=13;yd=4;f2=2;GAP=6;f3=6;rc=1.5;kj=.06;fn=.05;P O df=N>=20,q6=bw>.5;if(q6){Vb=qj.jg=0;X7(zs,N,1);X7(zy,N,1)Hc zm=Xq+38.*Z.01,Xo)I T0=df?zm*(q6?.38:.135):bw*p3(s,qw,1)I Tend=df?zm*.055:T0*1e-4;Y zp=1./T0,adj=.0;long zd=Wk q9=Zt,el=1./E 1e-9,qi-q9);Vn long z3=0,zg=0;qc j8;qd peak;Y xt=-Z9 R b9=0 Zi P H&kh:xr)b9+=S(kh Z4);P M qe=N<50?0u:(4*b9<N?6:13);Vp fq=15-mp;if(qe)fz(qe);O v5=Qf&&Un<=B;if(v5){X7(j8.zi,N,4);j8.xw(s);j8.zt=Yx Uj if(U0||V9!=Wj)j8.zt=Zl}Y ys=1.;S z9=0;Xu m6=(Qf)?vb(s):.0;Y qb=.0,qf=1.;H vd=[&](){v5=Zl if(!Qg)Q;H p=jc(U)X q4(p)&&z2(p)<=B)s.xw(p);Yp s=xy;Qg=0;Vn}R yt=0,mid0=0,late0=Wk u7=.625;Y tx=.385;Js sens=.92,dh=1.1,dj=.28;Y8 tau=15;Ze bv cf;RNG dk(qw.s^0xabb195c18ULL);RNG grow(qw.s^0xc0371793ULL)Zi;;zg++T(zg&255)Qz V6 t=Zt;gs=1+p9+S(zg>>10)Jp*el;q3=qy;two.ux=qy;mk=qy<.44?12:12;ju=qy<.42?10:11;f2=3+(qy<.45?-1:1)*Q2(v5&&qy>=tx&&qy<.956&&!(zg&16383)){tx+=.25;ug=qy;ue.b5();ea(s,j8,qe);xg.xm();ue.jy();xt=-1e20;H dl=[](H kh V ku J;X7(ku,N,-1);Xk)if(kh[i]>=0)ku[kh[i]]=i;X8(ku,N,kh);};dl(ej);Ye<Z tau,b4.at)Kv dl(b4.lag[k])C v5&&qy>=ug){ug=qy+.052;if(qy>=.12&&qy<.959){xn.jj(s,qy)I zv=.086*xs*Xb(.945-qy)*5.4,0.,1.)Wr Yl xn.zx[Y1+=Wq(zv*fp.qt(Vk)U5 xn.zk=0. C v5&&!(zg&2047)){z3+=cd.batch(s,j8,grow,qy,zp,Up)C v5&&qy>=t9&&!(zg&(u4-1)))Yj<E 1,256/u4);j++)z3+=arch(s,j8,qw,zp,Up)X v5&&cf.mp&&qy>=cf.q9&&qy<.982&&!(zg&(cf.r6-1))&&cf.r7(s,j8,dk,zp,Up))++z3;if(Qf&&qy>=.08+xv.pn*.15)xv.jj(s)X Qf&&!(zg&16383))v0.yp(s,qy)X Qf T!Hj&&qy>=wq.qm){ue.b5();kr(Xo);va(H0);ue.jy();}wq.gn(s,qy)C Qf&&qy>=u7&&qy<.975&&!Wc){u7+=.085;qd b=xy;Y f=xz;wq.tq(b,qi,Ka,Hj-960)Ja xz>f+Ub&&xz-s.h6()+qb*Qg>(qf-1)*(xy.qr-Un)*q1){s=xy;if(v5){Qg=0;j8.xw(s);}}Xi N>=20&&(zg&16383)Qz T!zg||(zg&Xs==0)kl(s);pz(s)C qe T qy>=.03 T!(zg&4095))ue.ed(s)C K0)vl(s,qw)X q6&&(zg&4095)Qz V6 f=s.h6(Ja f>xt){peak=s;xt=f C(zg&(xg.jv?32767:Xs)Qz T xg.jv&&Vb==16 T!(yt%8))qj.jg=12+late0++%4;Xl!(yt%2))qj.jg=6+mid0++%6;Yp qj.jg=yt/2%6;}yt++;qj.gn(peak);xg.xm();xt=-Z9;}Xi(zg&511)Qz Vt=Wa zg>>8)%N);fv(s,u);fv(s,(u+1)%N);wl(s,u);wl(s,(u+1)%N);fy(u,qe);fy((u+1)%N,qe)C q6)qf=1.+fa*m6*E.0,1.-qy/pEnd);Xl mu0>.0)qf=1.+mu0*E.0,1.-1.2*qy)C v5 V6 u=qy/dd;if(u>=1.)vd();Yp{if(zg&&!Qg)++z9;if(zg&&K0){ys=Xb ys*exp(.10*(CH*.18-z9/32.)),.04,4.);z9=0 X!j8.zt&&(zg Xp)Qz)j8.go(s);}qb=zm*.075*.25*ys*pow(2./.075,u*u);}Xi df&&zg&&K0 V6 rate=(z3-zd)/8192.;Y decay=qe&&q6?fade:.01;Y ud=eh*(qe?1.2:1.)*(q6?.019:.003)*pow(decay,qy*(1+curve*(1-qy))*db)R yu=0;Xk V&h=ej[X9]],v=Xx(Jj);yu+=h!=v;h=v Hc ca=N*(1-exp(-f6*ud*8192/N))I u6=yu/(ca+.02)X Qf){u6*=v0.wr;if(qy>=dj)u6*=dh*b4.yp(s,tau,ca,yu,ud,sens)C b3<0)b3=u6;b3+=(u6-b3)*rho;Y v1=Xb-vk*log(.025+live*b3+(1-live)*rate/(ud+1e-6)),-.06,.06);adj=Xb adj+v1,-1.8,1.);zd=z3;}zp=1./(T0*pow(Tend/T0,qy)*exp(adj));}vn=wn/zp;qx m;Y x8=-Q2(qe&&zg%GRate==0 T!f8(Wn,zp,qf,v5?qb:0,x8))W}Xl qe&&(qw.s>>60)<(M)mp T!((qw.s&7)?ro(Wn,qo,wf):four(Wn,qo,wf)))W}Xl qe&&Wa qw.s>>60))<mp+fq T V2(qw.s>>48&15)<ju T!fan(Wn,zp,Up*Z 10,Qg),x8))W}Xl!rm(Wn))W}Xl!j7(Wn,qe)Vm d=W3 X v5){d+=xn.k4(X0 R jw=j8.zj(m)I xd=Jq;H dm=[&]Q0 mr T V7||q3<c4)Q;Y wv=xd*(lose+q3*q3*ramp)X q3>=vm+.01&&d+wv<=mr&&Wa qw.s>>34)&15)<ft T d+wv+ce*xs<=mr&&d+xd+1.78*xs<=mr)Q;H jd=[&]Yg T Wm>=N)Q 0.;S Vg[b]Jm]W6 K2-(e&Yu*Wt+(e V8*X4;}I ng=E
{jd(D-1,Uz),jd(Xv,D),jd(Uz-1,Um)});wv=gateW*wv+ek*ng C cb.mq(Vf,d,xd,q3,zp,qf,mr,d+wv>mr,j8,qb)&&qp(X0){zo=q3>=vm?mk:Ju(kc(s,j8,m,d+xd,Up,zo)){vo.kv(s);++z3 X!Qg)Vn}}}X d+xd+qb*jw<=0){dm(0);W}H x0=Yi x)U8 d+xd<=qb*x;}R q7=j8.zh(Vf,jw,x0)X q7==qc::q0||x0(q7)T!V7&&q3>=c4 V z0=U[D],z1=U[Uz]R gx=j8.zt?0:j8.qu[D]*j8.qs(z0,D+Um-Uz)+j8.qu[Uz]*j8.qs(z1,D);dm(qb*(gx-jw));}W}if(vo.tg(Vf,d+xd-qb*q7)Wl!(V7==2?wg(X0:V7?jr(X0:qp(X0)T!V7&&S(qw.s>>50&15)<liftR&&lift(Vf,j8,xd,Up,qw)){z3++X!Qg)Vn}W Xi!V7){v2(s,j8,m,q7)U5{xf(X0;j8.jj(Vf,q7);}vo.kv(s)U5{if(d<0&&d+(Jq)<=0 Wl!jh(X0)W xf(X0;}z3++X!Qg&&(d>0||v5||qf!=1.)&&Un<=B)Vn}ue.b5();vd();Vn x7=0 Xr uint16_t j2 Uk;Xn zl=0;Y3 uq(T!Hj){zl=0;Q;}Vz)memset(j2[i],0,Wh(uint16_t)*N)F r=0;r<Hj;++r){P Xf*kh=wq.p[r];Ye+1<Qj)j2[kh[k]][kh[Uf]++;}zl=Hj;}Jc j3 Yg T Wm<0||a>=N||b>=N||!zl)Q.0;Q Qw Y(j2[a][b])/zl);}LX Zs Band{using fd=Zr;Zs vp{fd a,b;vp operator&(vp x Vq{a&x.a,b&x.b};}vp operator|(vp x Vq{a|x.a,b|x.b}Ww t8(Qa){Hp|=Us(k&63)Ww del(Qa){Hp&=~(Us(k&63))V5 Vi(Vq a?Xa(a):64+Xa(b)V5 pop(T a V i=Xa(a);a&=a-1;Q i V5 i=Xa(b)+64;b&=Hg;Q i;}O has(Qa Vq(Hp>>(k&63))&1 V5 qk(Vq J5(a)+J5(b);}operator O(Vq a||b;}};Ze vp qv(S i)U8{i<64?(Us i)-1:Qc,i<=64?0ULL:(Us(i-64))-1}Xr Y8 hk=128,hc=1<<16,he=1024,hd=24;Zs Job{S at,to,dn,fb,kf,zd,xq,qi;ll o,p;vp zw,em;Q1 Line{vp y2,e1;S tm,zd;M hash;Y qt;Q1 Ed{Y ec,f;M code;S src;Xw vq;Q1 Back{Xw en,vq;}R qo=244,mt=15,x2=112,fc=6;Y x9=1.;Y rj=.188,wu=.044,dq=.24,disp=.12;S mu[he*(hd+8)]I eo=.11,bins=126;Y ds[4096]I ep=.1,mix=1.37,ju=.81,grip=1;S brk Hm R tries=5,land=2;Y cg=1.04,dt=.6,wide=1.4;Qk>mq(Kf V n=Z{N,126,x2/2+Y6(x2)}Ja Wf>=ju V q9=Y6(N-n+1)X Y6(5)Qz)q9=Y6(2)?0:N-n;X7(brk,N,1)W6{q9,q9+n}V5 qk=Z land,(n+10)/11)I z5=Vd,dw J,vx J;S ve J,z6[2]R ze=N,q2 Ud i=1;i<N;i U9 a=Q3,b=X9]I ev=Qp;dw[i]=(ev-grip*(vt[a]+k8[b]))/z5+mix*(zl?j3(U4:xv.zk(U4);ve[i-1]=i;}dw[0]=.5;Y g=1.e6;S Vi=Y6(N),Xe=Y6(N)F r=0;r<tries;r U9 i=1+Y6(Wj),a=Q3 R e3=Z js[a],14)X!e3 Xd u=zb[a][Y6(e3)]R j=W0 X!j||abs(j-i)<n/6||abs(j-i)>dt*N Vm b=dw[i]+dw[j]+(vt[a]+k8[u]-sv(a,u)*Xo+Xm(a,u))/z5;if(b<g)Vi=i,Xe=j,g=b;}z6[0]=Vi;z6[1]=Xe;Y fuzz=ep*(.5+Wf)I w=wide*Z N,E n,S(n*(1+Wf))))F i=1;i<N;++i V d=N;Yj<qk;j++)d=Z d,abs(i-z6[j]))I z=(d*qk-.42*n)/w;Y near=z;vx[i]=near+cg*dw[i]-fuzz*uy[X5 Xp];brk[i-1]=0;}Ui(ve,ve+n-1,ve+Wj,[&]Jg vx[a]<vx[b];});Ye<n-1;k U9 i=ve[k];ze=Z i,ze);q2=E i,q2);brk[i-1]=1;}ze=Ka,ze-1);q2=Z N,q2+1)X ze<n/6)ze=Ju(N-q2<n/6)q2=N;Q{ze,q2}V5 kx=0,tab[hc]={},loc[hc],own J,j4[hk],xo;M z4[hk]I qt[hk][hk],dx[hk],kj[hk],zv,z5;ll po[hk],pp[hk]R pi[hk];Job vq[hk];Ed wb[he*(hd+8)];Line Xg[he],u2[he];Back c5[hk][he];Band(){RNG gen(212733)Zi H&x:z4)x=gen.qm()Hc w Yg)P{Zj e=qa[a][b]W6(e&Yu*zv-(e V8*X4 Ww yb(Kf,S l,S r,O ya){z5=Vd;zv=Xo*Xq;S m=0;X7(own,N,-1)F i=l;i<r;V j=Jj;Yv j<r&&!brk[j-1])++j;Job&z=vq[m++];z.at=i;z.to=j;i=j;}xo=m;if(ya)Jr(vq,vq+m);po[0]=pp[0]=pi[0]=0;Yf<m;i++Wz&z=vq[i]R a=z.at,b=z.to;S u3=0,xt=N;Ue Vt=Y5;own[u]=i;u3=E u3,U0-k+a);xt=Z xt,V9-k+a);}z.xq=b-a;z.dn=ya?r-xt-z.xq:u3-l;z.fb=ya?r-u3-z.xq:xt-l;z.o=Vr;z.p=Vu X ya)V4(z.o,z.p);z.kf=U[ya?Hg:a];z.zd=U[ya?a:Hg];po[Jj]=po[i]+z.o;pp[Jj]=pp[i]+z.p;pi[Jj]=pi[i]+z.xq;j4[i]=i;}sort(j4,j4+m,Vy)U8 vq[i].fb<vq[j].fb;});Yf<m;i++)vq[j4[i]].qi=i;S zj=l?U[l-Kk,qm=r<N?U[r]:N;vq[m].zd=ya?qm:zj;vq[m].kf=ya?zj:qm;H er=[&]Jg ya?w(b,a):w(U4;}F Vj<=m;a++Vt=vq[a].zd,b=a==m?0:a+1,v=vq[b].
kf;Y z=er(Vk;kj[b]=z;dx[a]=(u==N||v==N)?z*.5:((1-dq)*.5*(z+(ya?k8[u]-vt[v]:Kx-k8[v]))+dq*(ya?k8[u]:Kx));}Yf<=m;i++){Job&d=vq[i];d.em={};d.zw={}X i<m)Yt=d.at;k<d.to;k U9 v=Y5 F a:(ya?xr[v]:zw[v])U3 own[a]>=0&&own[a]!=i)d.zw.t8(own[a])Hc jq[hd]R nn=0,ind[hd]R k=i==m?0:Jj;Yj<=m;j++V6 zh=er(d.zd,vq[j].kf)-kj[j]+dx[j?j-1:m]-dx[i];qt[Vx=zh/z5;if(zl&&j!=m&&j!=i&&j!=k V6 ns=ya?j3(vq[j].kf,d.zd):j3(d.zd,vq[j].kf)X ns>.01)zh+=.12*z5*ns C j==m||j==i||j==k Vm z=zh-disp*z5*(.014*abs(pi[k]-pi[j])+.2*Z 4,E{0,vq[j].dn-pi[k],pi[k]-vq[j].fb}))Ja nn==mt&&jq[nn-1]>=z Xd t=Z nn,mt-1);Yv t&&jq Kz<z)jq[t]=jq Kz,ind[t]=ind Kz,--t;jq[t]=z;ind[t]=j;nn=Z nn+1,mt);}Yj<nn;j++)d.em.t8(ind[j]);}}Zz nu(Zy,X3,S l,S r,O ya,Y kt){yb(s,qw,l,r,ya)R m=xo;Line*x=Xg,*y=u2;x[0]={qv(m),qv(m),0,m,0,0}R n=1,qg=-1,ix=Wk xt=1.e-12,u3=-1.;S ww=0,id0=-1;Y ev=rj*z5*(.4+1.2*Wf),eta=wu*z5*1.7*Wf I n6=x9*q1/z5;ev/=z5;eta/=z5;Yf<4096;i++)ds[i]=eta*uy[X5 Xp];Ye<m&&n;k++Ht S e3=0;kx++R yv[256]={}I floor=u3-eo;vp dy={~qv(k+1).a&qv(m).a,~qv(k+1).b&qv(m).b};Yj<n;j++Wz&t=x[j];vp a=t.y2;S w=j4[t.e1.Vi()],yw=vq[w].fb,at=t.tm;if(yw<at Xd v=t.zd;vp u1={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u1.qk();vp vf=(u1|vq[v].em)&a;S kq=u1.Vi(Ja kq+1<m&&a.has(kq+1))vf.t8(kq+1)X yw==at)vf={},vf.t8(w);Yv vf V i=vf.pop()Qu&z=vq[i]X z.dn>at||z.fb<at||(i!=w&&yw<at+z.xq)||(z.zw&a)Xd g=gaps+S(i&&a.has(i-1))+S(a.has(Jj))-Q2(g>fc)W ll hj=Ju(i!=kq){vp b=a&qv(i);Yv b Vt=b.Vi()R e;if(u<64){fd kn=(~b.a)&(Qc<<u)X kn){e=Xa(kn);b.a&=(Qc<<e)U5{e=64;b.a=0;}}Yp{fd kn=(~b.b)&(Qc<<(u-64));e=64+Xa(kn);b.b&=(Qc<<(e-64));}hj+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qt+qt[v][i]-hj*n6;vp bo=a;bo.del(i)X bo.a==dy.a&&bo.b==dy.b V6 qr=d+qt[i][Uf X qr>xt)xt=qr,qg=k,ww=j,id0=i;}M h=t.hash^z4[i]R b=(h+z4[i]*13585u)Qb;Y fit=d-ev*g+ds[X5&4095]X fit<floor&&n>qo/2&&h!=0 Xd e;if(tab[b]==kx&&wb[loc[b]].code==h&&wb[loc[b]].vq==i){e=loc[b]X d<=wb[e].ec)W yv[mu[e]]--U5 tab[b]=kx,loc[b]=e=e3++R bin=84+S(Xb(fit-u3)*bins,-84.,171.));yv[bin]++;mu[e]=bin;wb[e]={d,fit,h,j,(Xw)i};}}S fc=qo,vr=255;Yv vr>0&&fc>yv[vr])fc-=yv[vr--]X e3>=qo)u3+=(vr-84)/bins;Yp u3=E-2.5,u3-.2);n Ud Vj<e3&&n<qo;a U9 b=mu[a]X b<vr||(b==vr&&--fc<0)Xd j=n++Qu&c=wb[a]R i=c.vq;H&z=vq[i]Qu&t=y[j];t=x[c.src];c5[k][j]={(Xw)c.src,(Xw)i};t.qt=c.ec;t.y2.del(i);t.e1.del(z.qi);t.tm+=z.xq;t.zd=i;t.hash=c.code;}V4(x,y)C qg>=0 V ids[hk];ids[qg]=id0;ix=ww;Yt=qg-1;k>=0;k--Wz z=c5[k][ix];ids[k]=z.vq;ix=z.en;}H p=U;Yr=ya?r-pi[qg+1]:l;Ye<=qg;k++Wz&z=vq[ids[ya?qg-k:k]]F j=z.at;j<z.to;j++)p[a++]=U[j]C!q4(p))Q;if(z2(p)>B)x9=Z 32.,x9*1.35);Yp{x9=E 1.,x9*.91)X w7(p)>s.h6()+1.e-12)s.xw(p),Vn}}}Zz tu(Zy,X3,Y kt){Yv Zt<kt Wz[l,r]=mq(s,qw)R a=r-l;nu(s,qw,l,l+a,Y6(2),kt);}}};Y3 dz(Zy,Jd){G>u8(N),wx(N);O vg=Yx Yv vg&&Zt<qi){vg=Zl L Vj<N&&Zt<qi;a++)L xq=1;xq<=4;xq++)L dir=0;dir<2;dir++)L d=1;d<N;d++){qx m;V7=Ju(dir==0){Jv=a+xq;Xv=Uz+d-1 U5{Uz=a;Xv=a+xq-1;D=a-d C D<0||Xv>=N||Uz>Xv)Yy jf(X0 X ji(Vf,1)>Ub&&jh(X0){xf(X0;vg=Yx}Xi Hk)Yy Vz V fs=N,lp=-1;Wi:xr[X9]])fs=Z fs,Xz)F u:zw[X9]])lp=E lp,W0);u8[i]=fs;wx[i]=lp;}L Vj+2<N&&Zt<qi;++a V x=Hf],cMax=Z{Wj,hi[x],u8[a]-1})F c=a+2;c<=cMax;++c V y=Kc]X lo[y]>a||wx[c]>=a)W qx m{};V7=1;Jv=-1;Xv=c;uv(X0 X ji(Vf,1)>Ub&&k7(X0){xf(X0;vg=Yx Yy}}}}Vn}Y3 x5(qd&ja,U2&x6){qd jb;jb.xw(x6);O d3=ja.qr>B?jb.qr<ja.qr:jb.qr<=B&&jb.h6()>ja.h6()+Ub;if(d3&&q4(x6)){ja=Jh(jb);ql(ja);}Jt wy(Zy,X3,S ze,S q2,Y ky
){Zs c6{G>vh,wz;Zh<ll>x3{0};}xp[2];G>c7(N,-1),jq(N,0)R zf=0;Vp nd=1+Y6(6)F k=ze;k<q2;V kt=Z q2,k+1+Y6(nd))Zi;k<kt;++k J7=Y5;c6&c=xp[zf];c7[v]=zf;c.vh.W8;jq[v]=S(c.vh Z4);c.x3.Zk c.x3.Wv()+Wb);}zf^=1 C Qn.Xc)Q;L d=0;d<2;++d)Wi:xp[d].vh V yx Ud Wg U3 c7[u]==1-d)yx=E yx,jq[u]);xp[d].wz.Zk yx);}Vp n0=Kl Z4,n1=Qn Z4,uh=2*(n1+1);Xu q5=-1e100;Kb>dp((n0+1)*uh,q5);Zh<M char>z8(dp Z4,0);Vp zj=Xx(ze-1),u2=Xx(q2);Xu mv=Uh s.hg)Qu er=Yi u,Ur mv*Ke-Xm(Vk;};dp[0]=dp[1]=0;Yf<=n0;++i)Yj<=n1;++j V x4=i*uh+2*j,k=ze+i+j;if(dp[x4]==q5&&dp[x4+1]==q5 Xd prev0=i?Kl[i-1]:zj,prev1=j?Qn[j-1]:zj;ll y3=L0+Yh[ze]+xp[0].x3[i]+xp[1].x3[j]F d=0;d<2;++d V h=d?j:i,other=d?i:j;P c6&c=xp[d]X h==S(c.vh Z4)||c.wz[h]>other Xd v=c.vh[h]X k<X6||k>Xy Vm f0=dp[x4]+er(prev0,v),f1=dp[x4+1]+er(prev1,v)R v3=d?x4+3:x4+uh;dp[v3]=E f0,f1)-ky*Y(y3*Uq)/B;z8[v3]=f1>f0;}}S i=n0,j=n1,off=i*uh+2*j;S d=dp[off+1]+er(Qn.Wv(),u2)>dp[off]+er(Kl.Wv(),u2);G>p=U;Yt=q2-1;k>=ze;--k V ku=z8[i*uh+2*j+d];Qh=d?Qn[--j]:Kl[--i];d=ku;}x5(s,p);Jt j5(Zy,X3,S qo,S es,Y ky,Jd){Zs et{S J6,U7,ui,mw;ll x3,qf;};Zh<et>xo;G>ww(N)Vh V b=Z N,a+1+Y6(es));et u{a,b,0,N,Vr,Vu}F h=a;h<b;++h J7=U[h];ww[v]=xo Z4;u.ui=E u.ui,X6-(h-a));u.mw=Z u.mw,Xy-(h-a));}xo.Zk u);a=b;}Vp n=xo Z4;qo=Z qo,n);Vp ty=1<<(qo-1),x2=2*qo,jo=ty*x2;Xu q5=-1e100;G>d4(n*qo,0)F Xg=0;Xg<n;++Xg)Qm<qo&&Xg+t<n;++t){P et&u=xo[Xg+t]F h=u.J6;h<u.U7;++h)L p:zw[U[h]]V n7=ww[p]X n7>=Xg&&n7!=Xg+t)d4[Xg*qo+t]|=1<<(n7-Xg);}}Xu zv=Uh s.hg);Kb>bj(n*(4*qo+1))F Vj<n;++a)L b=Ka,a-2*qo);b<Z n,a+2*qo+1);++b V x=U[xo[a].U7-1],y=U[xo[b].J6];bj[a*(4*qo+1)+2*qo+b-a]=zv*sv(x,y)-Xm(x,y);}Kb>dp(jo,q5),qm(jo);Zh<M Xw>Wv((n+1)*jo);G>qk(ty),yy(1<<qo)F m=1;m<ty;++m)qk[m]=qk[m>>1]+(m&1)F m=1;m<(1<<qo);++m)yy[m]=(m&1)?1+yy[m>>1]:0;dp[qo-1]Ud km=0;km<n;++km T(km&7)Qz&&Hk)Q;fill(qm.Z3,qm.Uy,q5)F m=0;m<ty;++m V Xg=km-qk[m]X Xg<0||Xg>=n Xd j6=m<<Q2(n-Xg<qo&&(j6>>(n-Xg))Xd qz=xo[Xg].J6;ll y3=L0+Yh[qz]F kn=j6;kn;kn&=kn-1){P H&u=xo[Xg+Vs(kn)];qz+=u.U7-u.J6;y3+=u.x3 V5 kd=((1<<Z qo,n-Xg))-1)&~j6 Zi;kd;kd&=kd-1 V t=Vs(kd),b=Xg+t X(d4[Xg*qo+t]&~j6)||qz<xo[b].ui||qz>xo[b].mw Xd w0=j6|(1<<t),kk=yy[w0],v3=(w0>>(kk+1))*x2+qo+t-kk;Y qg=q5;S kj Ud z=0;z<x2;++z V6 vx=dp[m*x2+z]X vx==q5)W Yr=Xg+z-qo;if(a>=0)vx+=bj[a*(4*qo+1)+2*qo+b-a]X vx>qg){qg=vx;kj=m*x2+z;}Xi qg==q5)W qg-=ky*Y(y3*xo[b].qf)/B;if(qg>qm[v3]){qm[v3]=qg;Wv[(km+1)*jo+v3]=kj;}}}dp.V4(qm)V5 z=max_element(dp.Z3,dp.Z3+x2)-dp.Z3 X dp[z]==q5)Q;G>p(N)R U7=N;L km=n;km>0;--km V Xg=km-qk[z/x2],n7=Xg+z%x2-qo;P H&u=xo[n7];U7-=u.U7-u.J6 Je(Qe+u.J6,Qe+u.U7,p.Z3+U7);z=Wv[km*jo+z];}x5(s,p);Jt w1(Zy T N>18||Un<=B)Q;Vp J4=1<<N;Zh<ll>y3(J4,L0),qg(J4,B+1);Zh<M char>z8(J4);G>yx(N,0)Qi)L p:zw[v])yx[v]|=1<<p;qg[0]Ud zu=0;zu<J4;++zu T zu)y3[zu]=y3[zu&(zu-1)]+hf[Vs(zu)]X qg[zu]>B Xd qz=Ha(zu)F ze=(J4-1)^zu;ze;ze&=ze-1 J7=Vs(ze)X(yx[v]&~zu)||qz<X6||qz>Xy)W ll qr=qg[zu]+y3[zu]*Uq+Wb*t3[v]R v3=zu|(1<<v)X qr<qg[v3]){qg[v3]=qr;z8[v3]=v;}}Xi qg.Wv()<=B){G>p(N)R zu=J4-1;Yt=Wj;k>=0;--k){Qh=z8[zu];zu^=1<<Qh;}s.xw(p);Vn}}CW J8 w2(Zy,Jd){G>x6(N),yx(N)Qi)L Wg)yx[v]|=1<<u;M eu=0;O yz=Zl H e5=[&](H&&self,Qa,S zu,ll y3,ll qr,Y g,Y e)->Zz{if((++eu&4095)Qz&&Hk)yz=Yx if(yz||qr>B)Q;if(k==N V6 f=w5(g)-Y(qr)/B-.002*e;if(f>xz){s.xw(x6);Vn}Q;}Vv U3!(zu&(1<<v))&&Xy<k)Q;Vv T(zu&(1<<v))||(yx[v]&~zu)||X6>k Xd zd=k?x6[k-1]:-1;x6[k]=v;self(self,k+1,zu|(1<<v),y3+Wb,qr+Uq*y3+t3[v]*Wb,g+sv(Kw,
e+rv(Kw);}};e5(e5,0,0,L0,0,0,0)W6!yz;Jt ur(Zy,Jd T N<=10||Hk)Q;Zh<G>>hj(N+1);Zh<ll>tz(N+1,L0)R ew=0;Ye<=Qj){Vv T Xy<k)tz[k]+=Wb;Xl X6<k&&Xy>=k)hj[k].W8;}ew=E ew,V2 hj[k]Z4)X ew>20)Q;}Zh<G>>uj(N+1,G>(N,-1));Ye<=Qj)L Ql<V2 hj[k]Z4;++b)uj[k][hj[k][b]]=b;H w3=[&]Q0 zv,Y qf)->G>{Zs St{Zj zu;Xf zd;Y vx;S z8;};Zh<Zh<pair<Xf,Xf>>>vy(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,.0,-1});Y8 d5=1<<20,my=24000;Zh<Zr>d6(d5,Qc);G>ex(d5,-1),pb;pb.reserve(16384);Ye<Qj T(k&7)Qz&&Hk)Q{}R vz=0,ke=-1;G>elig;Vv)if(X6<=k&&Xy>=k){elig.W8 X Xy==k T uj[k][v]>=0)vz|=1<<uj[k][v];Yp ke=v;}}S szK=V2 hj[k]Z4,t0[22]F Ql<szK;++b)t0[b]=uj[Uf[hj[k][b]];Zs EI{U1,ob,nb;Zj ch;};Zh<EI>einf;Wi:elig){O blk=Zl Zj ch Ud Wg T V9<k Xd bu=uj[k][u]X bu>=0)ch|=1u<<bu;Yp{blk=Yx Yy}Xi!blk)einf.Zk{v,uj[k][v],uj[Uf[v],ch});}H&curL=lay[k&1]Qu&vi=lay[!(k&1)];vi.clear()F qz:pb){d6[qz]=Qc;ex[qz]=-1;}pb.clear()F si=0;si<V2 curL Z4;++si){P St&st=curL[si];Zj c8=W7 vz&~st.zu;S c9=Ha(c8)+(ke>=0?1:0)X c9>1)W ll y3=tz[k];Zj mm=st.zu,proj=0;Yv mm V b=Vs(mm);mm&=mm-1;y3+=hf[hj[k][b]]R nb=t0[b]X nb>=0)proj|=1u<<nb;}for(P H&ei:einf J7=ei.v;if(ei.ob>=0&&((st.zu>>ei.ob)&1u)Wl c9==1 T ke>=0 T v!=ke)W}Xl ei.ob<0||!((c8>>ei.ob)&1u))W Xi(ei.ch&~st.zu)!=0)W Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)I lk=st.zd>=0?(zv*sv(st.Kw-Xm(st.Kw):.0;Y nv=st.vx+lk-qf*Y(y3*Uq+Wb*t3[v])*q1;Zr z4=((Zr)nm<<10)|(Zr)(v+1)R h=Wa z4*Jx)>>(64-20));Yv d6[h]!=Qc&&d6[h]!=z4)h=(h+1)&(d5-1)X d6[h]==Qc){d6[h]=z4;ex[h]=V2 vi Z4;pb.Zk h);vi.Zk{nm,(Xf)v,nv,si})U5{S ix=ex[h]X nv>vi[ix].vx){vi[ix].vx=nv;vi[ix].z8=si;}}}Xi vi.Xc)Q{}X vi Z4>my){Ui(vi.Z3,vi.Z3+my,vi.Uy,[](P St&a,P St&b)U8 a.vx>b.vx;});vi.V3(my);}vy[Uf.reserve(vi Z4)Zi H&v:vi)vy[Uf.emplace_back(v.zd,v.z8);}H&fin=lay[N&1]X fin.Xc)Q{}R bi Ud i=1;i<V2 fin Z4;++i)if(fin[i].vx>fin[bi].vx)bi=i;G>ord(N)R ci=bi;Yt=N;k>=1;--k){ord[k-1]=vy[k][ci].Vi;ci=vy[k][ci].Xe;Hb ord;}I qf=1.;L it=0;it<5&&Zt<qi;++it V6 zv=Uh(Wc?s.hg:xy.hg))Qu p=w3(zv,qf)X p.Xc)Yy ll c=z2(p)I d7=xz;x5(s,p)X c>B)qf=Z 1e6,qf*2.5+.5);Xl qf>1.)qf=E 1.,.5*(1.+qf));Xl it>=1&&fabs(xz-d7)<Ub)Yy}}S main(){T_START=CK::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xu TL=atof(envs("ROUTE_TL","4.75"));RNG qw(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);ni();N W1;L0=zq();B=zq();Qv.V3(N);hf.V3(N);jp.V3(N);t3.V3(N);kz=0;Xk){Qv[i]=fe();hf[i]=zq();jp[i]=zq();t3[i]=zq();kz+=Qv[i];pc+=jp[i]*L0+hf[i]*t3[i];}SR.assign(Zv)N*N,0)Jw[i]=Z us(),100000u)Jw[i]|=Z us(),1000u)<<17;S hk W1;xr.Ul,{});zw.Ul,{})F e=0;e<hk;e++Vt W1-1,v W1-1;xr[u].W8;zw[v].Zk u);}lo.V3(N);hi.V3(N);Xk){lo[i]W1-1;hi[i]W1-1;}h2=kz+100.*(Wj);q1=1./Q0)B;vj();Xk)ff[i]={S(hf Qx,Jf}I t1 Ud Vj<N;a++V6 m Ud Ql<N;b++)m=E m,sv(U4);t1+=m;}pl=E 1.,kz+.7*t1);e8=.15;mf();kr(1./pl);fp.xw();xl();K1>kg;G>ey=ko([](S,Ur zn(v);}Ja ey.Xc||!q4(ey)){Vc none(N,0);ey.clear();nj(none,0,&ey);}Hl"edf",ey}Ja N>1)Hl"sidney",jc(y6(Z Kt.14,Zt+.55)))}Ja N>1)Hl"nn",ko([](S zd,Ur zd<0?1e-9*zn(v):fj(Kw;})})I je=Ju(N>1&&N<=600)Hl"cc",jc(pr(je))}Ja N>10)ma(kg,qw,Kt.13);qd k6;O ez=Zl Y u9=-Z9;ll xe=numeric_limits<ll>::E)Zi H&[name,p]:kg T!q4(p))W ll c=z2(p)I f=w7(p);O e0=!ez||(c<=B&&(xe>B||f>u9))||(c>B&&xe>B&&c<xe)X e0){k6.xw(p);ez=Yx u9=f;xe=c;}Xi!ez T!q4(ey))Q 1;k6.xw(ey);}ql(k6);O exact=N<=10&&w2(k6,Kt.8)X N>=2&&!exact){w1(k6);ur(k6,Z Kt.25,Zt+.45)Ja k6.qr>B){j5(k6,qw,7,1,1e10,Kt.2)F k9=0;k9<8&&k6.qr>B&&Zt<Kt
.18;++k9)wy(k6,qw,0,N,1e6)F t2=0;k6.qr>B&&Zt<Kt.96;++t2){qd zz=k6;if(t2%3==1){P H&p=kg[Y6(kg Z4)].Xe;if(q4(p))zz.xw(p);}wi(zz,qw,Z Kt.96,Zt+Kt.065)Ja zz.qr<k6.qr)k6=Jh(zz)X k6.qr>B)j5(k6,qw,7,1+Y6(5),1e10,Kt.96);}}ql(k6);{S uk=0;Vz)uk+=hi[i]-lo[i];xg.jv=uk>.26*N*N&&hk<2*N;Y uc=N>=150&&uk>.22*N*N&&hk<3*N?.91:.82;eg(k6,qw,Kt(N<50?.962:uc),.7);k6=Wc?k6:xy;if(N>=50&&!Wc V6 tm=Zt X Hj)wq.tq(k6,Z Kt.945,tm+Kt.05));uq()I preBF=xz;Ze Band w;w.tu(k6,qw,Kt.98)X Hj&&xz>preBF+Ub&&Zt<Kt.990){k6=xy;wq.tq(k6,Z Kt.992,Zt+Kt.015),Ka,Hj-960));}}}qd s=Wc?k6:xy;dz(s,Kt.994)X!Wc&&Zt<TL){s=xy;dz(s,TL);}}U2&ul=(!Wc&&q4(xy.p)&&z2(xy.p)<=B)?xy.p:k6.p;string buf Uw){buf+=to_string(ul[xh?Wj-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)W6 0;}
