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
#define P for(int
#define S int
#define Q return
#define M static
#define H continue;
#define L const
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define X ;if(
#define Zm false;
#define Zn unsigned
#define J auto
#define Zp uint64_t
#define Zq struct
#define U s.p
#define Zs elapsed()
#define Zt (size_t
#define E [505]
#define Zv size_t
#define Zw qd&s
#define Zx u=0;u<N;u++)
#define Zy void
#define O bool
#define Z0 i=0;i
#define Z1 v=0;v<N;
#define Z min(
#define Z3 s.PO
#define Z4 begin()
#define Z5 .size()
#define T ){S
#define Z7 M inline
#define W Q Zm
#define G Zh<S
#define Ya numeric_limits<Y>::infinity()
#define Yb L Zw
#define Yc Q true;
#define Yd Zw,L qz&m
#define Ye P k=0;k
#define Yf [&](S
#define Yg (S a,S b
#define Yh P Z0
#define Yi s.PP
#define Yj S a=m.a,b=m.b,c
#define Yk s.qy
#define I ){if(
#define R ;S
#define Yn else
#define Yo S a
#define F ;P
#define Yq 524287)
#define Yr P j=0;j
#define Ys P k
#define Yt L qz&m
#define Yu while(
#define Yv break;
#define Yw sizeof(S)
#define Yx true;
#define Yy P a=0;a
#define Yz a=m.a,b=m.b,c
#define K max(
#define Y1 M Zy
#define Y2 Yu IN[IP]>='0'&&IN[IP]<='9'
#define Y3 U[k]
#define Y4 qv.qh
#define Y5 .001+38*Z.01,s.qk)
#define Y6 s.qk
#define Y7 Y qf,Y qb
#define Y8 constexpr S
#define Y9 __builtin_ctzll
#define Xa empty()
#define Xb u][v]
#define Xc )H S
#define Xd second
#define Xe int16_t
#define Xf front
#define V ;Y
#define C ;}if(
#define Xi clamp(
#define Xj }if(
#define Xk P Z1 v++
#define Xl IN[IP]
#define Xm &65535
#define Xn Yn if(
#define Xo short
#define Xp M S
#define Xq .001
#define Xr Yh<N;i++
#define Xs 131071)
#define Xt M Y
#define Xu L Y
#define Xv Yk[v]
#define Xw m.c
#define Xx .000002
#define Xy s.at
#define Xz .002*rv
#define X0 s,m)
#define X1 >>17)
#define D m.a
#define X3 hi[v]
#define X4 F a=0;a<N;
#define X5 RNG&qv
#define X6 qv.qo()
#define X7 Z3[b]-Z3[a]
#define X8 Yi[b]-Yi[a]
#define X9 copy_n
#define Va U[i
#define Vb r.qh
#define Vc qj.ql
#define Vd Zh<char>
#define Ve qp+=m.dC;s.Gi+=m.uo
#define Vf s,m
#define Vg lo[v]
#define Vh x=U[a],y=U
#define Vi )H Y
#define Vj first
#define Vk (IN[IP++]-'0')
#define Vl T u
#define Vm qn(s);
#define Vn s.Ei+=m.up;s.kq();
#define Vo L S
#define Vp fill_n
#define Vq __builtin_ctz
#define Vr s.qp
#define Vs ++T
#define Vt ;}S
#define Vu Yb,Yt
#define Vv >>19)
#define Vw P Z1++v
#define Vx U.data()
#define Vy Yf i,S j
#define Vz Yh<N;++i
#define V0 qj.qo[u]
#define V1 Zw,qc&w,RNG&r,Y
#define V2 (S)
#define V3 resize
#define V4 swap
#define V5 m.xx
#define V6 Zw,qc&w
#define V7 1e-12
#define V8 Z7 O
#define V9 )L{Q
#define Ua Ys=a;k<b;k++
#define Ub k+1]
#define Uc memcpy(
#define Ud hi[u]
#define Ue nth_element
#define Uf >>32)
#define Ug ){Y
#define Uh assign(N
#define Ui Xw+1
#define Uj qc::qt
#define Uk qf,qb
#define Ul js[v]
#define Um S v){Q
#define Un i][j]
#define Uo U[g-1],v=U[g
#define Up 1ULL<<
#define Uq memmove(p
#define Ur Yf a,S b
#define Us v:xw[u]
#define Ut ;Ye<N;k++
#define Uu m.dC
#define Uv end()
#define Uw m.b
#define Ux a,b)
#define Uy L G>
#define Uz )if(
#define U0 ;}Yn
#define U1 r.qo()
#define U2 P u:z2[v]
#define U3 end
#define U4 P Zx
#define U5 S((
#define U6 lo[u]
#define U7 hh[v]
#define U8 u,v)
#define U9 xy.p.Xa
#define Wa Yh<x.n;i++
#define Wb Yk[u]
#define Wc qv.nj()
#define Wd Yg){Q(a<0||b<0)?
#define We P v
#define Wf N-1
#define Wg 0;Y
#define Wh )H if(
#define Wi a<0||b
#define Wj s,qv,m
#define Wk s.zu(D,Xw);
#define Wl 1./K 1.,vi+s.hg)
#define Wm x=U[p1],y=U[p2
#define Wn M G
#define Wo M O
#define Wp E E
#define Wq W S
#define Wr Xq*Y6
#define Ws a?U[a-1]:N
#define Wt L Zj hl=0x1FFFFu;m.uo=U5 n1&hl
#define Wu back
#define Wv ;Q
#define Ww m.uo
#define Wx m.up
#define Wy 1;if
#define Wz =V2 zt()
#define W0 Xk)if(y3[v]
#define W1 jk(Vf,1,qf)
#define W2 y==x||y==x+1)W
#define W3 Uk,zd-1)){vz.tl
#define W4 (Zj)
#define W5 Zk v)
#define W6 ;}Zy
#define W7 ){J
#define W8 float
#define W9 S k
#define Qa >>16
#define Qb ~0ULL
#define Qc template<class
#define Qd qa[Xb
#define Qe U.Z4
#define Qf q6&&qe
#define Qg j9.q8
#define Qh p[k]
#define Qi F Z1++v
#define Qj N;++k
#define Qk pair<S,S
#define Ql b=0;b
#define Qm xr[1].vg
#define Qn T p1=D,p2=Xw
#define Qo sv(Ux*Y6-Xz(Ux
#define Qp T Yz=m.j,d=Ui
#define Qq Yk[ye[Vb(x9)]]
#define Qr ;Wx=U5 n1 X1+(n2 X1+(n3 X1
#define Qs Wx+=U5 t X1+(z X1)-U5 l X1
#define Qt =0;P
#define Qu [i])
#define Qw K 0.,yo.z6-ww)-vs-1.e-12
#define Qx ==0
#define Qy (Y
#define Qz ;J
#define Q0 Va-1]
#define Q1 ]X v<0)W
#define Q2 X!w.q8)Vm Yc
#define Q3 Yb,RNG&r,qz&m
#define Q4 za.fix(x,y,z4
#define Q5 v=0;Y2)v=v*10
#define Q6 Zi Zv Z0<q Z5;i++)for(J
#define Q7 qz m X!j7(Wj)Vi d=jk(Vf
#define Q8 )X
#define Q9 Z7 Y
#define Ja Y qi
#define Jb ;copy
#define Jc std::move
#define Jd i+1
#define Je p+x,Yw*y)
#define Jf S(js Qu,Xe(lo Qu,Xe(hi Qu
#define Jg ;Zj e=qa[x][y
#define Jh -U5 o1 X1+(o2 X1+(o3 X1
#define Ji Yb,S g,vp::nw*ff,S tc
#define Jj Uw-D,y=Ui-Uw,t E X x
#define Jk X t>qi)Yv Y qw=(t-zb)
#define Jl ja>=0?ja:ua[X6&4095]/zs
#define Jm sizeof
#define Jn reverse
#define Jo {Q
#define Jp S u
#define Jq -Z3
#define Jr K 0
#define Js }CW Y1
#define Jt };Zq
#define Ju Z 1.,
#define Jv D=a;Uw
#define Jw U[b-1]
#define Jx tn&e=bj[Xb X e.e4!=va
#define Jy Zi Zv Z0<Zt)N*N;i++)SR
#define Jz 0x9e3779b97f4a7c15ULL
#define J0 -Yi
#define J1 w.zk(m)
#define J2 SR[Zt)a*N+b]
#define J3 Vu T Yz=Xw,gm=b-a,gn
#define J4 Ww+=U5 t&Xs+(z&Xs)-U5
#define J5 size
#define J6 __builtin_popcountll
#define J7 begin
#define J8 T v
#define J9 Zh<Y
#define Ka 0;if
#define Kb U[c
#define Kc Yb,X5
#define Kd Yq-S
#define Ke Vv-S
#define Kf qf*q1
#define Kg Vv*Xx
#define Kh zn.zl
#define Ki za.jr
#define Kj js[u]
#define Kk P t=0;t
#define Kl xr[0].vg
#define Km w[Zt)a*n
#define Kn wi+(b-a)
#define Ko Xx*v.e+v.ce
#define Kp w=0;w<he;w++
#define Kq u=0;u<N;++u
#define Kr t,Yw*x)U0{Uc t,Je;Uq
#define Ks 56&15)<yd&&na)u=jv[(
#define Kt TL*
#define Ku ;k++)
#define Kv zh,v)
#define Kw &&Vc>=4
#define Kx [t-1]
#define Ky (zf&8191)Qx
#define Kz Zh<pair<string,G>>
#define K0 pb[x]+vl[y]
#define K1 ++k7){Vz Ug qg=-1e6
#define K2 ;Wk s.Ve;Vn w.jl(Vf
#define K3 Qy)Gi*Xq;h9=Qy)Ei*Xq
#define K4 U5 o1&hl)+(o2&hl)+(o3
#define K5 {Uc t,p,Yw*x);Uq,Je
#define K6 W V5=2;Jv=b;Xw=d-1
#define K7 Vx+D,x=Jj<y)K5;Uc p
#define K8 ;J4 l&Xs+(h&Xs);Qs+
#define K9 __builtin_popcount
#define Ha }Q
#define Hb Z N
#define Hc e.to
#define Hd 0;S
#define He 1)F
#define Hf ]+qa
#define Hg i,j
#define Hh w.qu
#define Hi wt.n
#define Hj Zs>=qi
#define Hk kh.Zk{
#define Hl k-1]
#define Hm array<ll,3
#define Hn (k<64?a:b)
#define Ho i=Wf;i>=0;i--Vl=y5
#define Hp Vr+Uu,s.Gi+Ww,s.Ei
#define Hq I!(k&3)&&Zs>ks)Yv
#define Hr g[q[i]]Uz e.fe>V7&&
#define Hs [i]-pb[j]:qx[Un-vl
#define Ht ;Zj l=sr(x,v),h=sr
#define Hu ((v>=B0)-(u>=B0)))
#define Hv vb(B0-1,B0);v0(a-1
#define Hw s);xn();f2(qe);z7(
#define Hx ,z=sr(y,v)K8(h X1)
Zq RNG{Zp s;explicit RNG(Zp x):s(x?x:88172645463325252ULL){}Zp qo(){s^=s<<13;s^=s>>7;s^=s<<17;Q s;}Y nj()Jo(qo()>>11)*(1./9007199254740992.)Vt qh(S n)Jo V2(((qo()Uf*(Zp)W4 n)Uf;}};M L char*envs(L char*k,L char*d){L char*v=getenv(k)Wv v?v:d;}M Vd IN;M Zv IP=0;Y1 nk(){IN.V3(1<<22);Zv xs=0 Zi;;I xs==IN Z5)IN.V3(IN Z5*2);Zv r=fread(IN.data()+xs,1,IN Z5-xs,stdin)X r==0)Yv xs+=r;}IN.V3(xs);IN.Zk 0);}Y1 w6(){Yu Xl&&(Xl==' '||Xl=='\n'||Xl=='\r'||Xl=='\t'||Xl=='\v'||Xl=='\f'))IP++;}M ll zt(){w6();ll Q5+Vk;Q v;}M Zj ut(){w6();Zj Q5+W4 Vk;v*=1000;if(Xl=='.'){IP++;Zj zo=100;Y2){v+=zo*W4 Vk;zo/=10;}Ha v;}Xt fh(){w6()V Q5+Vk X Xl=='.'){IP++V f=.1;Y2){v+=Vk*f;f*=.1;}Ha v;}Xp N;M ll L0,B;M J9>Qv;M Zh<ll>hh,js,t5;M Zh<Zj>SR;M Zh<G>>xw,z2;Wn>lo,hi;Xt vi,h3;Z7 Zj sr Wd 0u:J2;}Q9 sv Wd.0:Qy)(J2&0x1FFFFu)*Xq;}Q9 rv Wd.0:Qy)(J2 X1*Xq;}Q9 w7(Y hg)Jo h3==0?.0:log(K vi+hg,V7));}Xt q1=1.;Q9 uu(Y hg,Y qk,Y dG I h3==0)Q.0;if(qk>1.||vi+hg+dG<1.)Q w7(hg+dG)-w7(hg)V x=dG*qk;if(x>=.05||x<=-.05)Q w7(hg+dG)-w7(hg)Wv x*(1.-x*(.5-x*(1./3.-x*.25)));}Q9 w8(Y z Ug zc=z>-20.?z:-20.;zc=zc<.0?zc:.0;int32_t ko=(int32_t)(12102203.0f*(W8)zc+1064986823.0f);W8 r;Uc&r,&ko,Jm r)V v=z>-20.?Qy)r:.0;Q z>=.0?1.:v;}Wo x6;M ll pf;M ll z3(Uy&p){ll y4=0,c=pf;P a:p){c+=js[a]*y4;y4+=hh[a];Ha c;}Y1 m3(Uy&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N Ku{Zj v=SR[Zt)Qh*N+p[Ub];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y1 gd(Uy&p,Y&hg,Y&h9){ll Gi,Ei;m3(p,Gi,Ei);hg=K3;}Xt w9(Uy&p Ug hg,h9;gd(p,hg,h9)Wv w7(hg)-Qy)z3(p)/Qy)B-.002*h9;}Wo q4(Uy&p I(S)p Z5!=N)W G>qy(N,-1)Ut I Qh<0||Qh>=N||qy[Qh]!=-1)W qy[Qh]=k;}U4{if(qy[u]<U6||qy[u]>Ud)W P Us Uz qy[u]>=qy[v])W}Yc}Zq Data{S o,p;Xe e,l;};M Data fi E;Wn>y5;Xp pg=0;M Zh<Zp>ph,v9;V8 fj Yg)Jo(ph[Zt)a*pg+(b>>6)]>>(b&63))&1ULL;}V8 fk Yg){L Zp*da=&v9[Zt)a*pg],*ab=&ph[Zt)b*pg]F w=0;w<pg;++w)if(da[w]&ab[w])Yc W}V8 pj Yg)Jo a!=b&&!fj(Ux&&K lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!fk(Ux;Js vj(){G>pk(N,0)F Zx P Us)pk[v]++;y5.clear();G>st;U4 if(!pk[u])st.Zk u);Yu!st.Xa Vl=st.Wu();st.pop_back();y5.Zk u)F Us Uz--pk[v]Qx)st.W5 Vt he=(N+63)/64;pg=he;Zh<Zp>fl(Zt)N*he,0),e7(Zt)N*he,0)F Ho[i]F Us){fl[Zt)u*he+v/64]|=Up(v%64)F Kp)fl[Zt)u*he+w]|=fl[Zt)v*he+w];}}Xr J8=y5[i]F u:z2[v]){e7[Zt)v*he+u/64]|=Up(u%64)F Kp)e7[Zt)v*he+w]|=e7[Zt)u*he+w];}}ph=e7;v9=fl;J m4=[&](L Zh<Zp>&bs,Jp){G>un;P Kp){Zp x=bs[Zt)u*he+w];Yu x T b=Y9(x);un.Zk w*64+b);x&=x-1;}Ha un;}F round=0;round<4;round++){O kz=Zm P Ho[i];G>d=m4(fl,u)X d.Xa)H G>hs;We:d)hs.Zk X3);sort(hs.Z4,hs.Uv)R qg=Ud Zi Zv k=0;k<hs Z5 Ku qg=Z qg,hs[k]-V2(k+1)Q8 qg<Ud){Ud=qg;kz=Yx}}Xr J8=y5[i];G>a=m4(e7,v)X a.Xa)H G>ls;P u:a)ls.Zk U6);sort(ls.rbegin(),ls.rend())R qg=Vg Zi Zv k=0;k<ls Z5 Ku qg=K qg,ls[k]+V2(k+1)Q8 qg>Vg){Vg=qg;kz=Yx}Xj!kz)Yv}}Wo np(L Vd&pl,S zb,G>*un=nullptr){G>pk(N,0)F Zx if(!pl[u])P Us)pk[v]++;Zh<G>>ma(N+1);priority_queue<Qk>,Zh<Qk>>,greater<Qk>>>y6;J m5=Yf v,W9 I Vg<=k)y6.push({X3,v});Yn ma[Vg].W5;}F Zx if(!pl[u]&&pk[u]Qx)m5(u,zb)F k=zb;k<N Ku{We:ma[k])y6.push({X3,v});ma[k].clear(Q8 y6.Xa)W J[h,v]=y6.top();y6.pop(Q8 h<k)W if(un)un->W5 F w:xw[v]Uz--pk[w]Qx)m5(w,k+1);}Yc}Qc fm,class gf>Wn>k2(fm pn,gf gg){G>pr(N),e3(N),x7;Vd pl(N)Qi){pr[v]=z2[v]Z5;++e3[X3];}Ye<Qj T ql=0,ne=k Zi;ne<N;++ne){ql+=e3[ne]X ql>=ne-k+1)Yv}S qg=-1,zh=k?x7.Wu():-1;Y qs=-Ya Qi I pl[v]||pr[v]||Vg>k||X3>ne||X3<k Vi x=pn(Kv X x>qs){qg=v;qs=x;}Xj qg<0)Q{};x7.Zk qg);pl[qg]=1;--e3[hi[qg]]F v:xw[qg])--pr[v];gg(qg);Ha
x7;}Wn>kp(L function<Y(S,S)>&pn)Jo k2(pn,[]V2{});}Wn>je(Uy&nq){G>jt(N)Ut)jt[nq[k]]=k;Q kp(Yf,Um-Qy)jt[v];});}Xt ps=1.;Q9 fn Yg)Jo sv(Ux-.002*ps*rv(Ux;}Xt zp(Um U7==0?1e18:Qy)Ul/Qy)U7;}Zq cm{Zq h9{S to;Y fe;S yb;};Zh<Zh<h9>>g;G>nf,it;explicit cm(S n):g(n),nf(n),it(n){}Zy k3 Yg,Y c){g[a].Zk{b,c,V2 g[b]Z5});g[b].Zk{a,0,V2 g[a]Z5-1});}O bfs(S s,S t){fill(nf.Z4,nf.Uv,-1);nf[s]=0;G>q{s}Q6&e:Hr nf[Hc]<0){nf[Hc]=nf[q[i]]+1;q.Zk Hc);Ha nf[t]>=0;}Y e8(S v,S t,Y f I v==t)Q f;P&i=it[v];i<V2 g[v]Z5;i++){h9&e=g[v][i]X e.fe>V7&&nf[Hc]==nf[v]+1 Ug d=e8(Hc,t,Z f,e.fe)Q8 d>V7){e.fe-=d;g[Hc][e.yb].fe+=d;Q d;}}Ha 0;}Y v4(S s,S t Ug f=0;Yu bfs(s,t)){fill(it.Z4,it.Uv,0);Yu Y d=e8(s,t,1e300))f+=d;Ha f;}Vd mb(S s){Vd pt(g Z5,0);G>q{s};pt[s]=1 Q6&e:Hr!pt[Hc]){pt[Hc]=1;q.Zk Hc);Ha pt;}};Wn>vx(L Vd&m6){G>q9(N,0)F Z1 v++Uz m6[v])U2 Uz m6[u])q9[v]++;priority_queue<pair<Y,S>>pq;Xk)if(m6[v]&&!q9[v])pq.push({zp(v),-v});G>un;Yu!pq.Xa J8=-pq.top().Xd;pq.pop();un.W5 F w:xw[v]Uz m6[w]&&--q9[w]Qx)pq.push({zp(w),-w});Ha un;}CW Wn>y7(Ja){Vd y3(N,1)R k4=N;G>un;Yu k4>0&&Zs<qi){G>m7;W0){O ok=Yx U2 Uz y3[u]){ok=Zm Yv}if(ok)m7.W5 Vt y8=-1;We:m7)if(U7==0){y8=v;Yv}if(y8>=0){un.Zk y8);y3[y8]=0;k4--;H}S m8=m7[0]F v:m7)if(zp(v)>zp(m8))m8=v;Vd A(N,0);A[m8]=1;Y vk=zp(m8),zo=1;W0)zo+=Ul+vk*U7 F e9=0;e9<40;e9 Vs s=N,t=N+1;cm d(N+2)V qy=0;W0 Ug w=Ul-vk*U7 X w>0){d.k3(s,v,w);qy+=w;}Xn w<0)d.k3(v,t,-w)F u:z2[v]Uz y3[u])d.k3(v,u,1e300);}Y f=d.v4(s,t)X qy-f<=1e-9*zo)Yv Vd zi=d.mb(s),hk(N,0)V sp=0,so=Hd gh=0;W0&&zi[v]){hk[v]=1;sp+=Ul;so+=U7;gh++C!gh||so<=0)Yv Y nl=sp/so;if(nl<=vk*(1+V7))Yv vk=nl;A=hk;}G>part=vx(A)F v:part){un.W5;y3[v]=0;k4--;}Xj k4>0)We:vx(y3))un.W5 Wv un;Js mc(Kz>&kh,X5,Ja){Zh<ll>m9(N*N),ta(N)F Kq)Vw){ll uv=K 0LL,U7*Kj-hh[u]*Ul);m9[u*N+v]=uv;ta[v]+=uv;}Xu gi[]={1,4,.3,12,2,.75,.1,30,1.5,6,.5,1000}Zi Y qf:gi I Zs>qi)Yv J jf=ta;J qs=Yf zh,Um fn(Kv/ps-qf*Y(jf[v])/B+.04*Wc/N;}Qz gj=Yf u){Vw)jf[v]-=m9[u*N+v];}Qz x7=k2(qs,gj)X q4(x7))Hk"joint",Jc(x7)});}}Wn>md(L J9>&w,S n,Y sign){Xu INF=Ya;J9>u(n+1,0),v(n+1,0),me(n+1);G>p(n+1,0),t6(n+1,0);Vd fo(n+He i=1;i<=n;i++){p[0]=i;S j0=0;fill(me.Z4,me.Uv,INF);fill(fo.Z4,fo.Uv,0);do{fo[j0]=1;S i0=p[j0],j1=Wg zq=INF;Xu*ki=&w[Zt)(i0-1)*n]F j=1;j<=n;j++Uz!fo[j]Ug k5=sign*ki[j-1]-u[i0]-v[j]X k5<me[j]){me[j]=k5;t6[j]=j0 C me[j]<zq){zq=me[j];j1=j;}}Yr<=n;j++Uz fo[j]){u[p[j]]+=zq;v[j]-=zq U0 me[j]-=zq;j0=j1;}Yu p[j0]!=0);do{S j1=t6[j0];p[j0]=p[j1];j0=j1;}Yu j0);Ha p;}CW Wn>pw(Y&jg T n=N+1;Xu gk=-1e7;J9>w(Zt)n*n,gk)X4 a++)P Ql<N;b++I!pj(Ux)H Km+b]=fn(Ux;}Xk I Vg==0)w[Zt)N*n+v]=Ka(X3==Wf)w[Zt)v*n+N]=0;}J p=md(w,n,-1);G>fp(n)F j=1;j<=n;j++)fp[p[j]-1]=j-1;jg=0;Yy<n;a++)jg+=Km+fp[a]];G>gl(n,-1)Qz cn=[&](){fill(gl.Z4,gl.Uv,-1)R c Qt s=0;s<n;s++Uz gl[s]<0 T x=s;Yu gl[x]<0){gl[x]=c;x=fp[x];}c++;Ha c;}R ra=cn();Yu ra>1 Ug qg=-Ya R ba=-1,bb=-1;Yy<n;a++Ug wa=Km+fp[a]]F b=a+1;b<n;b++Uz gl[a]!=gl[b]Ug g=Km+fp[b]]+w[Zt)b*n+fp[a]]-wa-w[Zt)b*n+fp[b]]X g>qg){qg=g;ba=a;bb=b;}}}V4(fp[ba],fp[bb]);ra=cn();}G>t7;P x=fp[N];x!=N;x=fp[x])t7.Zk x)Wv t7;}HX Zq qd{G>p,qy;Zh<ll>PO,PP;ll qp=0,Gi=0,Ei=Wg hg=0,h9=0,qk=1.;Zy kq(){hg=K3;qk=(vi+hg>=1.)?(1./(vi+hg)):2. W6 jh(Uy&perm){p=perm;qy.Uh,0);PO.Uh+1,0);PP.Uh+1,0);zu(0,Wf);qp=z3(p);m3(p,Gi,Ei);kq()W6 zu(Yo,S c){Ys=a;k<=c Ku{qy[Qh]=k;PO[Ub=PO[k]+hh[Qh];PP[Ub=PP[k]+js[Qh];}}Y h7(V9 w7(hg)-Qy)qp*q1-.002*h9 Vt at(W9 V9(k<0||k>=N)?-1:Qh;}Jt qz{S xx=0,a=0,b=
0,c=0,uo=0,up=0,j=0;ll dC=0;};Z7 Zy ji(Yb,qz&m T Yz=Xw;S pa=Xy(a-1),x1=U[a],xb=Jw,y1=U[b],yc=Kb],nc=Xy(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wt)+(n2&hl)+(n3&hl))-K4&hl))Qr)Jh);ll OA=X7,PA=X8,OB=Z3[c+1]Jq[b],PB=Yi[c+1]J0[b];Uu=OB*PA-OA*PB;}V8 qr(J3=c-b+Wy(gm<=gn){Ua)P y:xw[Y3]T q=Yk[y]X q>=b&&q<=c)W}}Yn{Ys=b;k<=c Ku P x:z2[Y3]T q=Yk[x]X q>=a&&q<b)W}}Yc}V8 uq(J3=c-b+1;Ua)if(k+gn>hi[Y3])W Ys=b;k<=c;k++Uz k-gm<lo[Y3])W Q qr(X0;}Z7 Zy mf(Yd T*p=K7+y,Kr+y,p,Yw*x);Uc p,t,Yw*y);}Wk}Z7 Zy uw(Yb,qz&m Qn;S Wm],a=Xy(p1-1),b=U[p1+1],c=U[p2-1],d=Xy(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wt)+(n2&hl)+(n3&hl)+(n4&hl))-K4&hl)+(o4&hl))Qr+(n4 X1)Jh+(o4 X1);ll OM=Z3[p2]Jq[p1+1],PM=Yi[p2]J0[p1+1];Uu=(hh[y]-hh[x])*PM+hh[y]*js[x]+OM*js[x]-hh[x]*js[y]-OM*js[y];}V8 ju(Vu Qn,Wm]F z:xw[x]T q=Yk[z]X q>p1&&q<=p2)W}P z:z2[y]T q=Yk[z]X q>=p1&&q<p2)W}Yc}V8 k6(Vu Qn,Wm]X hi[x]<p2||lo[y]>p1)W Q ju(X0;}Z7 Zy t8(Yd){V4(U[D],U[Xw]);Wk}Z7 S y9(X5 I N<=1)Q 1;Zp r=X6;Zj hi32=W4(r Uf,lo32=W4 r;S lim=(lo32<3435973837u)?Z Wf,12):(Wf)Wv 1+V2(((Zp)hi32*W4 lim)Uf;}M Zh<G>>zg;Wn>pz,jo;Xt pb E,vl E,qx Wp,kj,mg,p3;Xp zd;Xt co Wp,rb;M ll go Wp;Xp gp E,fr E;Y1 mh(){U4{S l=0,n=0;ll a E;Xk)if(u!=v I fj(U8||X3<=U6)++l;Xn!fj(v,u)&&Vg<Ud)a[n++]=U7*Kj-hh[u]*Ul;}sort(a,a+n);ll*p=go[u];p[l]=0;Ye<n;++k)p[l+Ub=p[l+k]+a[k]R x=gp[u]=K l,U6),y=fr[u]=Z l+n,Ud);ll x8=*min_element(p+x,p+y+He k=x;k<=y Ku Qh-=x8;}U4 Xk T l=K gp[u],gp[v]-1),r=Z fr[u],fr[v]-1)X l>r){co[Xb=1e5;H}J f=Yf k)Jo go[u][k]+go[v][Ub;};Yu l<r T m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yn r=m;}co[Xb=q1*f(l);}}Y1 kr(Y t){kj=.72;mg=.55;p3=.48;zd=4;P Kq)Vw)qx[Xb=pj(U8?sv(U8*t-Xz(U8-rb*co[Xb:-1e9;P k7=0;k7<zd;K1,Xd=qg;Yr<N;++j Ug q=k7%2?qx[j]Hs[j]X q>qg)Xd=qg,qg=q;Xn q>Xd)Xd=q C qg<-10)qg=Ka(Xd<-10)Xd=qg;Y&x=k7%2?vl[i]:pb[i];x=.55*x+.45*(mg*Xd+(1-mg)*qg);}}}Y1 k8(Yb){P k7=0;k7<2;K1;Yr<N;++j I Yk[k7%2?i:j]==1+Yk[k7%2?j:i]Vi q=k7%2?qx[j]Hs[j];qg=K q,qg)C qg<-10 Vi&x=k7%2?vl[i]:pb[i];x=(x+qg)*.5;}}}Y1 xn(){zg.Uh,{})X4++a W7&ki=zg[a]F Ql<N;++b)if(pj(Ux)ki.Zk b)R ql=Z 24,S(ki Z5));partial_sort(ki.Z4,ki.Z4+ql,ki.Uv,Yf x,S y)Jo qx[a][x]-kj*vl[x]>qx[a][y]-kj*vl[y];});ki.V3(ql);}pz.assign(Zt)N*24,0);jo.Uh,0)X4++a){jo[a]=V2 zg[a]Z5 Jb(zg[a].Z4,zg[a].Uv,pz.Z4+Zt)a*24);}}Zq wb{S qo E[16];Zn char wc E[16][16],xf E[16];Zy ux(){Xr)Yr<ql;j Vs n=0;Ye<ql;k++Uz qo[i][k]>=0&&qo[i][k]!=qo[Un)wc[Un[n++]=k;xf[Un=n;}}S wd(S i,S j,Zn we T n=xf[Un;Q n?wc[Un[(we*n)>>8]:j Vt ql=0,xt=0;Zy gq(Yb){Vz)qo[Va]][xt]=Xy(Jd);xt=(xt+1)&15;ql=Z ql+1,16);ux();}};M wb qj;Xp zv E,zy E;Xp wf E,jv E,na;Xp rc,yd;Xt rd,kk;Y1 vm(Kc I N<4)Q;Xt ev E,ft E;Yh+1<N;++i T a=Va],b=Va+1];ev[i]=Qo R fu=0;Yr<Vc;j++)fu+=qj.qo[a][j]==b;wf[a]=fu;ev[i]+=rd*(Xq+40*Y6)*fu/16.;ft[i]=ev[i];}na=0;wf[U.Wu()]=0;Yr<N;j++Uz wf[j]<rc)jv[na++]=j;S re=((Wf)*58)/100;Ue(ft,ft+re,ft+(Wf))V thr=ft[re]R zb=0;Vz I Jd==N||ev[i]<thr||i-zb+1>=16||!Y4(16)){Ys=zb;k<=i;++k){zv[Y3]=i-k+1;zy[Y3]=k-zb+1;}zb=Jd;}}}Xp ye E,x9=0;Xt tb E;Y1 p4(Yb){M pair<Y,S>z6 E;S n=0;Ye+1<Qj T a=Y3,b=U[Ub V v=Qo;z6[n++]={v-K v,tb[a])-p3*vl[b],a};}x9=K 1,Z n,N/10));Ue(z6,z6+x9-1,z6+n);Yh<x9;++i)ye[i]=z6[i].Xd;}Wo j7(Kc,qz&m,Zn qe=0){Zp r0=X6;Zj b0=W4(r0 Uf,b1=W4 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)T x=V2(((Zp)b1*W4 N)Uf,y;{Vo xb=Yk[ye[((b1 Qa)*W4 x9
)Qa]],msk=-V2((x9!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vo px=U[x];L Zj cs=Z qe?qe:24u,W4 jo[px]);Zp r1=X6 R yf=Ka(qe Kw&&(r1 Uf<1073741824u J8=qj.qo[px][Y4(Vc)Q1 y=Xv;}Xn!cs||W4(r1 Uf<687194767u)y=V2(((Zp)W4 r1*W4 N)Uf;Yn{Zj k1=1u+W4(((Zp)W4 r1*cs)Uf R td=pz[Zt)px*24+Y4(V2 k1)];y=Yk[td&0xFFFF];yf=td Qa C W2 Zp r2=X6 R glim=(qe||W4(r2 Uf<2576980378u)?Z 6,N):N;S ky=1+V2(((Zp)W4 r2*W4 glim)Uf;L O lt=x<y;O sd=(r2&1ULL)!=Ka(yf&&((r2>>40)&3ULL))sd=(yf==2)X qe&&((r2>>42)&7ULL)<3ULL T clen=sd?zv[U[y]]:zy[px];ky=clen Vt a1=sd?x+1:Jr,x-ky+1),b1p=sd?y:x+1,c1=sd?Z Wf,y+ky-1):y-1;S b2=sd?Z x,y+ky):K y+1,x-ky+1);V5=0;D=lt?a1:y;Uw=lt?b1p:b2;Xw=lt?c1:x;ji(X0;Yc}if(N>=3&&b1<1073741824u T p1=Y4(N),d=1+y9(qv),p2=p1+d;if(p2>=N)W V5=1;D=p1;Xw=p2;Uw=-1;uw(X0;Yc}Zj rl=W4(X6 Uf R xs=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)xs=4+Y4(5)R d=y9(qv),i=Y4(N);L O fw=(X6&1ULL)!=0;V5=0;D=fw?i:i-d;Uw=fw?i+xs:i;Xw=fw?i+xs+d-1:i+xs-Wy(D<0||Uw<=D||Xw<Uw||Xw>=N)W ji(X0;Yc}V8 four(Kc,qz&m,S qm,S wg){Zp r=X6 R x=Y4(N),y X(r&7)<2&&x9)x=Yk[ye[Y4(x9)]]R u=U[x]X(r&24)&&jo[u])y=Yk[pz[24*u+Y4(1+Y4(Z 12,jo[u])))]Xm];Xn(r&32)Kw J8=V0[Y4(Vc)Q1 y=Xv U0 y=Y4(N)X W2 Yo=Z x+1,y),c=K x+1,y)R p=1+Y4(qm),q=1+Y4(qm)X(r&192)Qx)p=zv[U[y]],q=zy[u]X((r>>12)&15)<(Zn)wg)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U0 b=a+p,d=c+q;if(Wi>=c||d>N)K6;m.j=c;J cp=Vy T x=Xy(i-1),y=Xy(j-1),v=Xy(i),w=Xy(j)Ht(y,w),t=sr(x,w)Hx;};cp(a,c);cp(b,d);Uu=(Z3[d]Jq[b])*(Yi[c]J0[a])-(Yi[d]J0[b])*(Z3[c]Jq[a]);Yc}V8 wh(Vu Qp;Ua)We:xw[Y3]Uz Xv>=b&&Xv<d)W Ys=c;k<d Ku We:z2[Y3]Uz Xv>=b&&Xv<c)W Yc}V8 fv(Vu Qp;Ua)if(k+d-b>hi[Y3])W Ys=c;k<d;k++Uz k+a-c<lo[Y3])Wq v5=d-c-(b-a)X v5)Ys=b;k<c;k++Uz k+v5<lo[Y3]||k+v5>hi[Y3])W Q wh(X0;}Y1 t9(Yd Qp;S wi E;J p=Vx Jb(p+a,p+b,wi)Jb(p+c,p+d,Kn);Uq+a+(d-c),p+b,(c-b)*Yw)Jb(wi,Kn,p+d-(b-a))Jb(Kn,Kn+(d-c),p+a);s.zu(a,d-1);}V8 jj(Vu)Jo V5==2?fv(X0:V5==0?uq(X0:k6(X0;}Z7 Zy xl(Yd I V5==2)t9(X0;Xn V5==0)mf(X0;Yn t8(X0;s.Ve;Vn}Q9 jk(Vu,S uy,Y qf=1. I uy==0)Q-Qy)Uu*q1;Xu v=uu(s.hg,Y6,Qy)Ww*Xq)-qf*Qy)Uu*q1-Qy)Wx*2e-6;Q(Vr+Uu>B&&Uu>0)?-Ya:v;}Xt p5(Kc,S uy Ug mi=Hd gh Qt it=0;it<4000&&gh<600;it++){Q7,uy)X d<0&&isfinite(d)){mi+=-d;gh++;}Ha gh?(mi/gh)/.9:1e-6;}M qd xy;Xt xz=-Ya;Y1 qn(Yb I Vr>B)Q;Y f=s.h7(Q8 f>xz){xz=f;xy=s;}}Y1 wj(Zw,X5,Ja){qd p6=s;Y T0=p5(s,qv,0),h5=T0,zs=1./h5,zb=Zs Zi long it=0;Vr>B;it++I(it&255)Qx Ug t=Zs Jk/K 1e-9,qi-zb);h5=T0*pow(1e-4,qw);zs=1./h5;}Q7,0)X d<0&&Wc>=w8(d*zs)Wh!jj(X0)H xl(X0 X Vr<p6.qp)p6=s;}s=Jc(p6);}Zq qc{M Y8 q0=1000000;O zw=Zm S q8=0,qu E={},hj E,zj E;alignas(32)Xe rf[528]{},rg[528]{},qx[528]{};Zy gr(Yb){Ye<Qj T&w=zj[Y3];w=Xi w+(hj[k]?2:-1),4,20);}jh(s);Ye<Qj)qu[Ub=qu[k]+hj[k];q8=qu[N];}Xp qt(S v,W9)Jo K{0,Vg-k,k-X3})W6 j8(Yb,W9 J8=Y3;rf[k]=Vg-k;rg[k]=k-X3;qx[k]=zj[v];hj[k]=qx[k]*qt(v,k)W6 jh(Yb){Ye<Qj)j8(s,k)Vt zk(Yt V9 q8?qu[Ui]-qu[D]:0;}using h6=Xo __attribute__((__vector_size__(16)));Qc mj>O ng(S kg,S to,S sh,S&q7,mj&x0)L{if(kg>to)Yc S i=kg;M L h6 id={0,1,2,3,4,5,6,7};h6 mi{},y8{}Qz gs=[](L Xe*p){h6 v;Uc&v,p,Jm v)Wv v;}Zi;i<=to;i+=8){h6 x=gs(rf+i)-Xo(sh),y=gs(rg+i)+Xo(sh);h6 d=x>y?x:y;d=d>y8?d:y8;if(i+7>to)d&=id<=Xo(to-i);h6 ks=d>Xo(8)X __builtin_memcmp(&ks,&y8,Jm ks))W mi+=d*gs(qx+i);}q7+=mi[0]+mi[1]+mi[2]+mi[3]+mi[4]+mi[5]+mi[6]+mi[7]Wv!x0(q7);}Qc mj>S zq(Vu,S jw,mj x0)L{if(zw)Q 0;L Yj=Xw;if(V5==2 T j=m.j,d=c+1,z=-jw X!ng(a,b-1,d-b,z,x0)||!ng(j,c,a-j,z,x0)||
!ng(b,j-1,d-j-b+a,z,x0))Q q0;Q z C V5 T Vh[c],u=qt(x,c),v=qt(y,a)X K U8>8)Q q0;Q qx[a]*u+qx[c]*v-hj[a]-hj[c]Vt q7=-jw;if(rg[a]+c-b+1>8||rf[b]+b-a>8)Q q0 X!ng(a,b-1,c-b+1,q7,x0)||!ng(b,c,a-b,q7,x0))Q q0;Q q7 W6 jl(Vu,S q7 I zw)Q;Vo gt=q8;q8+=q7;L Yo=D,c=Xw;if(V5==1){j8(s,a);j8(s,c)U0 Ys=a;k<=c;++k)j8(s,k)X q8){Ys=gt?a:0;k<=(gt?c:Wf);++k)qu[Ub=qu[k]+hj[k]X gt&&q7)Ys=c+2;k<=N Ku qu[k]+=q7;}}};Xt rh;M Xu wk=.253,ri=1.29,mk=1.16;M Xu drop=2.4;Y1 fx(Yb,Jp T i=Wb,ql=Wg r=1./(Y5)V z6[24],zo=.002+100.*Y6;S*ki=pz.data()+24*u;We:zg[u]T j=Xv,p=Xy(j-1)V wl=sv(U8*Y6-Xz(U8,lost=sv(p,v)*Y6-Xz(p,v)R dv=Uj(v,i+(i<j)),du=Uj(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z3[j]Jq[Jd],pm=Yi[j]J0[Jd];dCv=U7*pm-Ul*om;dCu=om*Kj-pm*hh[u]U0{ll om1=Z3[Jd]Jq[j+1],pm1=Yi[Jd]J0[j+1],om2=Z3[i]Jq[j],pm2=Yi[i]J0[j];dCv=om1*Ul-pm1*U7;dCu=hh[u]*pm2-Kj*om2;}Y rj=zo*Z.5,.06*dv)+Xi.65*Y(dCv)*q1,-.5*zo,2.*zo)V rk=zo*Z.5,.06*du)+Xi.65*Y(dCu)*q1,-.5*zo,2.*zo)R td=((rj<=rk?2:1)<<16)|v;Y te=p<0?0:lost-pb[p]V qs=wl-rh*co[Xb-p3*te-(1-p3)*vl[v]*kj-Z rj,rk)-zo*(.25*abs(i-j)/N)X p>=0)qs-=kk*zo*(wf[p]/16.)X v==zg[u].Xf())qs+=.35*zo;Y z=wl*r,reg=z-(vl[v]+pb[u])*r,di=abs(Jd-j),rm=r*co[Xb V pu=dCu*(r*q1),pv=dCv*(r*q1)V p7=Xi Z pu+.1*du,pv+.1*dv),-1.,3.)V j9=.29*Z 8.,.2*Z du,dv))-.74*Ju.2*du)-.54*Ju.2*dv)V jy=1.9*z+3.02*reg-1.16*K 0.,reg)-1.18*te*r-1.37*Ju rm);jy+=j9-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zg[u].Xf());jy-=ri*(p>=0?wf[p]/16.:0.);jy-=mk*(.39*Xi pu,-1.,3.)+.25*Xi pv,-1.,3.)-.24*Xi Z pu,pv),-1.,2.)+.71*p7+.51*Xi p7,0.,2.));qs=(1.-wk)*qs*(r*4.9)+wk*jy-drop*(Jd==j)R k=ql++;Yu k&&z6[Hl<qs){z6[k]=z6[Hl;ki[k]=ki[Hl;--k;}z6[k]=qs;ki[k]=td;}}Xt k9(Yb Ug mi=.0;Vw)mi+=abs(Y(U7)*Yi[N]-Y(Ul)*Z3[N])*q1;Q Xi.003*N/(mi+.1),.45,4.);}Xp yg E[32],fy[25][32];M Zj qa Wp;Y1 fz(Jp,Zn sh T cs=Z sh,(Zn)jo[u]);Yh<32;++i T h=fy[cs][i];yg[u][i]=cs?pz[u*24+h]:u;}}Y1 f2(Zn sh){Yh<=N;i++)qa[i][N]=qa[N][i]=0;Ys=1;k<=24;++k Ug rn=0,g=Hd j Qt i=1;i<=k;++i)g+=1./i;Yh<k;++i){rn+=g/k;g-=1./(Jd);Yu j<32&&(j+.5)<32*rn)fy[k][j++]=i;}}P Kq){fz(u,sh)Qi)Qd=(sr(U8&Xs+((sr(U8 X1<<19);}}Xp f3=2,GAP=6,f4=3;V8 ro(Kc,qz&m){Zp r=X6 R u=U5 Zp(Zj(r))*N)Uf X S(r>>Ks(r Qa Xm)*na)Qa];Xn(r&3)Qx&&x9)u=ye[((r Qa Xm)*x9)Qa]R id=0,x=Wb,e=yg[u][(r>>35)&31]R v=e Xm;if(U5 r>>47)&7)<f3 Kw){id=((r>>56)*Vc)>>8;v=V0[id]X v<0||Xy(x+1)==v){id=qj.wd(u,id,(r>>4)&255);v=V0[id Q1}e=v Vt y=Xv X W2 O q9=x<y;O zi=((e Qa)&&((r>>40)&3))?O(e X1:O(r>>42&1)R ky=1+U5(r>>50 Xm)*GAP)>>14)X U5 r>>43)&7)<f4)ky=zi?zv[v]:zy[u];{if(zi?(x+S(q9)<Vg-8||x+S(q9)>X3+8):(y-S(q9)<U6-8||y-S(q9)>Ud+8))W Xj!(e Qa)&&f3>S(r>>47&7)Kw T cq=id;ky=Wy(zi){Yu y+ky<N&&qj.qo[U[y+ky-1]][cq]==U[y+ky])++ky U0{Yu x>=ky&&qj.qo[U[x-ky]][cq]==U[x+1-ky])++ky;}}S z=zi?y+ky:x+1-ky;Yo=D=q9?Z x+1,Jr,z)):y;S b=Uw=q9?(zi?y:x+1):Z x,K y+1,z))R c=q9?K y,Hb,z)):x+1;Xw=c-1;S i=Ws,j=Jw,k=Kb-1],A=U[a],hj=U[b],hk=c==N?N:Kb];Zj g=qa[i][hj Hf[j][hk Hf[k][A],h=qa[i][A Hf[j][hj Hf[k][hk];Ww=S(g&Kd(h&Yq;Wx=S(g Ke(h Vv;Uu=(Z3[c]Jq[b])*(X8)-(Yi[c]J0[b])*(X7);Yc}Xp pc E[6],xc E,nt;Xt rp,kc;M Xe p8 Wp;Z7 S p9(Yb,Yo,S c Vl=U[a-1],v=Kb-1],Vh[c]Wv p8[u][y]+p8[v][x]-p8[u][x]-p8[v][y];}Y1 wm(Yb,Jp T a=Wb+1,n=0,k[6]X a<N)P z=0;z<jo[u];z Vs b=Yk[pz[24*u+z]Xm]R d=abs(b-a)X!b||d<2 Xc v=Jw,Vh[b]R A=Uj(x,b)+Uj(y,a)R B=Uj(u,b-1)+Uj(v,a-1)R g=p9(s,Ux-S(rp*28000*Qy(d)/N+.16*Z 9,Z A,B)))Q8 n>=6&&g<=k[5]Xc t=Z n,5);Yu t&&k Kx<g)k[t]=k
Kx,pc[u][t]=pc[u]Kx,--t;k[t]=g;pc[u][t]=y;n=Z 6,n+1);}xc[u]=n;}V8 rq(Q3,S qm,S wg Vl=Vb(N),x=Wb+1 X!xc[u]||x>=N)Wq y=Yk[pc[u][Vb(1+Vb(xc[u]))]]X x>y)V4(x,y)X!x||x+1>=y)W Yo=0,b=0,c=0,d=Wg qg=-1e99;Yr<nt;j++){Zp w=U1 R i=1+U5(w Uf*qm)Uf R k=(w&15)<(Zn)wg?i:1+U5(w>>8 Xm)*qm)Qa)R A=x-(w&16?i:0),hk=y-(w&16?k:0),B=A+i,hj=hk+k X!A||A<0||B>=hk||hj>=N Xc f=w&16?p9(s,A,hk):p9(s,B,hj);ll qp=(Z3[hj]Jq[B])*(Yi[hk]J0[A])-(Yi[hj]J0[B])*(Z3[hk]Jq[A])V q=f-qp*kc;if(q>qg)qg=q,a=A,b=B,c=hk,d=hj,Uu=qp C!a)K6;m.j=c;J k3=Vy T x=Q0,y=U[j-1],v=Va],w=U[j]Ht(y,w),t=sr(x,w)Hx;};k3(a,c);k3(b,d);Yc}Xt ua[4096];Xp f5,f6;V8 fan(Q3,Y zs,Y qf,Y rr,Y&ja){Zp a=U1,b=U1 R u=U5 Zp(Zj(a))*N)Uf X S(a>>Ks(a Qa Xm)*na)Qa];Xn!(a&3)&&x9)u=ye[((a Qa Xm)*x9)Qa]R i=Wb+1,e=yg[u][a>>35&31],v=e Xm;if(S(a>>46&7)<f3 Kw){v=V0[(a>>56)*Vc>>8 Q1 e=v Vt j=Xv X i==j||i-1==j)W O zi=e Qa&&(a>>40&3)?O(e X1:O(a>>42&1)X zi?Uj(v,i-(i>j))>8:Uj(u,j-(i<=j))>8)Wq x=i==N?N:Va],y=!j?N:U[j-1];ll q=Z3[j]Jq[i],p=Yi[j]J0[i]V hc=q1*qf*p,h2=q1*qf*q;S ky=S(a>>43&7)<f4?(zi?zv[v]:zy[u]):1+U5(a>>50)*f6)>>14)R mn=i<j?(zi?j+1:0):j+1,mx=i<j?(zi?N:i-1):i-Wy(mn>mx)Wq k=zi?Z mx,j+ky):K mn,i-ky);Zj l=Qd,h=qa[u][x Hf[y][v];Xu zo=Y6*Xq;Y th=1/zs,qg=Hd f7=-1;Kk<f5;t Vs w=k+(zi?t:-t)X w>mx||w<mn)w=zi?mn+t-1:mx-t+Wy(w<mn||w>mx)Yv S o=w?U[w-1]:N,d=w<N?U[w]:N;Zj ge=l+qa[y][d Hf[o][x],jw=h+qa[o][d]R dg=S(ge&Kd(jw&Yq,dr=S(ge Ke(jw Vv V xg=ua[b&4095]*th;Y z=rr+dg*zo-dr*2e-6-(Z3[w]Jq Qu*hc+(Yi[w]J0 Qu*h2+xg;if(z>qg){qg=z;ja=xg;f7=w;Ww=dg;Wx=dr;Yv}b>>=12 C f7<0)W k=f7;D=Z{Hg,k});Xw=K{Hg,k})-1;Uw=i+j+k-D-Xw-1;Uu=(Z3[k]Jq Qu*p-(Yi[k]J0 Qu*q;Yc}Xp wn,yh;Wo lift(Yd,qc&w,Y xg,Y7,RNG&r T Yz=Ui;O q2=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)W Zp rs[8]={}Qz&ki=q2?v9:ph;J k3=Yf v W7*p=&ki[pg*v]F z=0;z<pg;z++)rs[z]|=p[z];}R l=q2?b:a,h=q2?c:b;Ys=q2?a:b;k<(q2?b:c)Ku k3(Y3)R p E,t E,n=0,f=0;O f8=yh&&Vb(16)<yh;S kt=-1;P d=0;d<h-l;d Vs k=q2?l+d:h-d-1,x=Y3;O f9=rs[x>>6]>>(x&63)&1 X!f9&&f8&&k==kt){f9=Yx k3(x)C f9 I n>=wn)W t[n++]=x;if(f8&&((q2?zv[x]:zy[x])>1))kt=k+(q2?1:-1)U0 p[a+f++]=x C!n||!f)W if(q2){copy(Qe+a,Qe+b,p+a+f)Jb(t,t+n,p+c-n)U0{Jn(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Jb(Qe+b,Qe+c,p+a+n)Vt dg=0,de=0,zq=-J1,u=Xy(a-1),v=u;ll po=Z3[a],dc Qt i=a;i<=c;i Vs x=i==c?Xy(c):p[i],y=Xy(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xs-S(k&Xs;de+=S(j X1-S(k X1;u=x;v=y;if(i==c)Yv S d=Uj(x,i)X d>8)W zq+=d*w.zj[x];dc+=(po-Z3[Yk[x]])*js[x];po+=hh[x]C Vr+dc>B||dg*Wr-de*2e-6-qf*dc*q1+xg<=qb*zq)W copy(p+a,p+c,Qe+a);s.zu(a,c-1);Vr+=dc;s.Gi+=dg;s.Ei+=de;s.kq();w.jl(Vf,zq);Yc}Xt uz[65536],cr,u0;Xp rt,ct;Wo bc(Q3,Y zs,Y7,Y&ja T a=(x9&&Vb(4)Qx)?(Qq+1)%N:Vb(N)R xs=Hb-a,Vb(16)<ct?zv[U[a]]:1+Vb(rt))R b=a+xs,Vh[b-1],nh=0,ni=N-xs;P i=a;i<b;i++Vl=Va];nh=K nh,U6-i+a);ni=Z ni,Ud-i+a)F v:z2[u]Uz Xv<a)nh=K nh,Xv+He Us Uz Xv>=b)ni=Z ni,Xv-xs)C nh>ni)Wq l=Xy(a-1),h=Xy(b)Qz qs=Vy){Zj z=sr(Hg)Wv S(z&Xs*Y6*Xq-S(z X1*2.e-6;}V kj=Kf*(X8),cu=Kf*(X7)V c0=qs(l,x)+qs(y,h)-qs(l,h)-kj*Z3[a]+cu*Yi[a];Zn zx=U1 Xm;Y h5=cr/zs,ss=Hd qy=-1;Y qg=c0+h5*u0*uz[U1 Xm]-Z 2.e-3,qb*8)F k=nh;k<=ni+xs;k++I(k>=a&&k<=b)||(k<a?k:k-xs)<nh||(k<a?k:k-xs)>ni Xc i=Xy(k-1),j=Xy(k)V z=qs(i,x)+qs(y,j)-qs(Hg)-kj*Z3[k]+cu*Yi[k]V nx=uz[(zx+k)Xm]*h5;if(z+nx>qg)qg=z+nx,qy=k,ss=nx C qy<0)W D=Z a,qy);Xw=K b,qy)-1;Uw=qy<a?a:b;ji(X0;ja=K 0.,ss);Yc}Xp gu,wo E[12],nr E;Y1 z7(){Xk T n=Wg jt[12]F Zx{if(qx[Xb<-1e6 Vi x=qx[Xb-kj*
pb[u]R t=Z 11,n)X n==12&&x<=jt[11])H Yu t&&x>jt Kx)jt[t]=jt Kx,wo[v][t]=wo[v]Kx,t--;jt[t]=x;wo[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xp ml;Xt vn,vo,wp;Xt tf,bd,be,z4;M Hm>mo[24];Xp zr;Xp gv,ub;Xt tg;Xp nu Wp;Xp cv,bf;Z7 Zy v6(V6,Yt,S q7 I w.zw){xl(X0;Q Vt*p=K7+y,Kr+y,p,Yw*x);Uc p,t,Yw*y)Vt gt=w.q8;w.q8+=q7;S zb=gt?Hh[D]:0;ll o=Z3[D],r=Yi[D]F k=D;k<=Xw;k Vs v=Y3;J&z=fi[v];Xv=k;Z3[Ub=o+=z.o;Yi[Ub=r+=z.p;S l=w.rf[k]=z.e-k,h=w.rg[k]=k-z.l,b=w.qx[k]=w.zj[v];w.hj[k]=b*Jr,K l,h));Hh[Ub=zb+=w.hj[k]C w.q8 I!gt)fill(Hh+1,Hh+D+1,0)X!gt)fill(Hh+Xw+2,Hh+N+1,zb);Xn q7)Ys=Xw+2;k<=N Ku Hh[k]+=q7;}s.Ve;Vn}Zq vp{S z8 E[16],xt=0;O jv=Zm Zy xo(){U4 Vp(z8[u],16,-He Zx Kk<Vc;t Vs v=V0[t]X v>=0)z8[v][t]=u;}}Zq nw{S Hg,k;}R ru(Yb,S g,nw*v7,S ff I!jv||Vc<4)Q 0;Vo u=Uo]R m=0,l=0,r=0,jw[4],un[4],t=xt;J gw=Vy,W9 I i<j?(k<i||k>j):(k>j&&k<i))v7[m++]={Hg,k};}X++xt>=Vc)xt=0;J k3=Vy,S t T a=Q0,b=U[j]R h=i-1,k=j+1;h=Jr,i-zy[a]),k=Hb,j+zv[b]);gw(Hg,k);gw(Hg,h);};Y8 ny=2;P z=0;z<Vc;z++){t=(t+1==Vc?0:t+1)R a=z8[v][t],b=V0[t]X a==u||b==v Xc i=a==-1?-1:Yk[a]+1,j=b==-1?-1:Yk[b]X i==-1&&j==-1)H O p=l<ny&&a!=-1&&i!=g+1,q=r<ny&&b!=-1&&j+1!=g;P x=0;x<l;x++Uz jw[x]==a)p=Zm P x=0;x<r;x++Uz un[x]==b)q=false X(p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gw(g,j,i)X p){jw[l++]=a;k3(i,g,t)C q){un[r++]=b;k3(g,j,t)C l>=ny&&r>=ny)Yv}Q m;}}xm;Zq Tide{S at=2048,gx[32768]R xo(ll c,ll g,ll e)L{Zp t=c*Jz+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Q t>>49;}O ti(Vu,Y xp V9 at-gx[xo(Hp+Wx)]<=32 W6 ku(Yb){gx[xo(Vr,s.Gi,s.Ei)]=++at;}}vq;Xp cw[24][3],u1[24][3];Zq Relief{Y ze=0,bg=0,xd,z9,vy,x8=0;W8 zl Wp;Zy jh(){ze=0 W6 jl(Yb,Y qw){xd=Wr;z9=Y5 V jf E;J bh=Yf u,S v){Zn e=Qd;Q pb[u]+vl[v]-(e&Yq*xd+(e Kg;};Ye<Wf Ku jf[k]=bh(Y3,U[Ub)R x=Wf-K 1,N/32);Ue(jf,jf+x,jf+Wf)V h=jf[x]+.035*z9 X!x8)x8=h;Yn x8+=.22*(h-x8);bg=K.03*z9,x8);ze=.855;ze*=Xi.958-qw,0.,.16)*6.25;vy=.70*z9;U4 Xk)zl[Xb=W8(ze*Xi bh(U8-bg,0.,vy));}inline Y tj(S x,S y,S z,S A,S B,S hk V9 zl[x][B]+zl[y][hk]+zl[z][A]-zl[x][A]-zl[y][B]-zl[z][hk];}inline Y k3(Vu)L{if(!ze||V5)Q 0.;Yj=Xw;Q tj(Ws,Jw,Kb],U[a],U[b],c+1<N?Kb+1]:N);}}zn;Zq cx{Zq Way{Xo a,b;S nz;Jt Ring{Way t6[2];};Ring mem Wp;Zq tk{Xo Hg,x,y;};tk ku(Vu,S g T l=D,c=Uw,h=Ui;S zk=g==l?h:g==c?l:c,u2=g==l?c:g==c?h:l;Yo=U[g-1],b=U[g],x=Xy(zk-1),y=Xy(u2)Wv{(Xo)a,(Xo)b,(Xo)x,(Xo)y}W6 tl(tk u I x6)V4(u.i,u.j),V4(u.x,u.y)Qz&h=mem[u.i][u.j]R n=2;W9=0;Yu k<n-1&&(h.t6[k].a!=u.x||h.t6[k].b!=u.y))k++Zi;k;k--)h.t6[k]=h.t6[Hl;h.t6[0]={u.x,u.y,vq.at}Vt n5(Ji T a=U[g-1],b=U[g]Qz&h=x6?mem[b][a]:mem[a][b]R n=2;We=0;v<n;v++W7 q=h.t6[v]X!q.nz)Yv S x=q.a,y=q.b;if(x6)V4(x,y)R i=x<0?0:Yk[x]+1,j=y<0?N:Yk[y]X i==g||j==g)H J k3=Yf p,S q,W9 I p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Q;if(p<q?(p<k&&k<q):(k<=q||k>=p))Q;if(k==q||k==p)Q;ff[tc++]={p,q,k};}X j<N)k3(g,j,i);Xn i>0)k3(i,g,j);Ha tc;}}vz;Zq Memo{Zq Cell{Zn z6;S nz;W8 v8;}rw[65536];Zn fa(Vu){Zn x=U[D]*509+U[Uw],y=U[Xw]*509+U[Uw-1];Zn z=(Xy(D-1)+1)*509+Xy(Ui)+1;Q x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}rx;Zq n6{M Y8 jr=2;S va=0,gy=0;Zq tn{W8 xp;Xo mp,mq;S e4;};tn bj Wp;Y vr(Jp,S v,Y bk){Zn e=Qd;Q(e&Yq*Xq*bk-(e Kg W6 j8(Yb,Y qw I!jr||qw<.045||qw>.968)Q;va=++gy;S qm=jr&4?11:jr&8?4:7;S mr=jr&1?1:jr&2?7:3;Y z9=Y5 X4 a Vs p=Ws,x=U[a],l=0,h=N;P b=a+1;b<=Hb,a+mr);b Vs y=Jw,q=b<N?U[b]:N;l=K l,lo[y]+a+1-b);h=Z h,hi[y]+a+1-b)X l>h)Yv Y ne=vr(p,q,Y6)-
vr(p,x,Y6)-vr(y,q,Y6);ll o=X7,r=X8;J qp=Yf k){ll d=(Z3[k]Jq[a])*r-(Yi[k]J0[a])*o;S xt=k-(k>=b?b-a:0)R ky=Jr,K l-xt,xt-h))Wv Xi d*q1,-.3*z9,z9)+z9*Z.55,.056*ky);}V u3=0 X(jr&16)&&p<N&&q<N){u3=.61*(Kh[p][q]-Kh[p][x]-Kh[y][q]);}Yh<Z qm,nr[x]);i++Vl=wo[x][i],hd=Wb+Wy(hd>a&&hd<=b Vi n7=ne+u3+vr(u,x,Y6)V q9=qp(hd)F j=0;j<Z qm,jo[y]);j Vs v=pz[24*y+j]Xm,hf=Xv X u==v||(hf>=a&&hf<b)||qx[Xb<-100 Vi qs=n7+vr(y,v,Y6)-vr(u,v,Y6)X!(jr&32))qs-=.64*Z q9,qp(hf))+.18*z9*abs(hd-hf)/N;Jx||qs>e.xp)e={W8(qs),Xo(x),Xo(y),va};}}}}}Y fix(S x,S y,Y z9)L{if(!va)Q 0;L tn&e=bj[x][y]X e.e4!=va)Q 0;Q Xi Y(e.xp)+(jr&16?.12:.06)*z9,0.,.58*z9)Vt n8(Ji I!va||jr&1024)Q tc;Jp=Uo];L Jx)Q tc;Yo=Yk[e.mp],b=Yk[e.mq]+Wy(b<=a||(g>=a&&g<=b)||tc>=62)Q tc X!(jr&2048)&&b-a>9)Q tc X(jr&4096)&&e.xp<-.10*z4)Q tc;ff[tc++]={g,a,b}Wv tc;}}za;Xp kv;Zq gz{Y uy=0;Zq bl{Yo,A,b,B0,Hg,na,nb,x,y,g0;qz m;Y jp;S wq(S jw)L{if(a<=jw&&jw<A)Q x+(jw-a)X b<=jw&&jw<B0)Q y+(jw-b)Wv jw-na*(jw>=A)-nb*(jw>=B0)+na*(jw>=i)+nb*(jw>=j);}O ry(Yb,L qc&w,Y7,Y v8,Y qg,O g1){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*(i>=B0)+nb*(j<i);y=j-na*(j>=A)-nb*(j>=B0)+na*(i<=j)Qz&O0=Z3;J&hc=Yi;ll ox=O0[A]-O0[a],oy=O0[B0]-O0[b],px=hc[A]-hc[a],py=hc[B0]-hc[b]Qz bm=Yf u,S v,ll o,ll p)Jo(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*Hu*p-(hc[v]-hc[u]-px*((v>=A)-(u>=A))-py*Hu*o;};Uu=bm(a,i,ox,px)+bm(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=Wg jm=0.;J bn=Yf k,S l,S f I k<0||l>=N)Q;Jp=Y3,v=U[l];Zn z=Qd;dg+=f*S(z&Yq;de+=f*S(z Vv X zn.ze)jm+=f*Kh[Xb;}Qz v0=Ur){bn(a,b,1);}Qz vb=Ur){bn(a,b,-1);}X A==b){vb(a-1,a);vb(A-1,b);Hv,B0)U0{vb(a-1,a);vb(A-1,A);vb(b-1,b);Hv,A);v0(b-1,B0);}vb(i-1,i);v0(i-1,a);v0(B0-1,j)X i==j)v0(A-1,b);Yn vb(j-1,j),v0(j-1,b),v0(A-1,i);D=Z{a,b,Hg});Xw=K{A,B0,Hg})-1;Uw=A;Ww=dg;Wx=de;jp=v8+W1+jm;S n=-J1 X!g1&&(jp<=qg+qb*n||vq.ti(Vf,jp)))W J bo=Yf l,S r){Ys=l;k<r;k++Vl=Y3,p=wq(k)R d=w.qt(u,p)X d>8)W n+=d*w.zj[u]F v:z2[u]Uz wq(Xv)>=p)W P Us Uz wq(Xv)<=p)W}Yc}X!bo(a,A)||!bo(b,B0))Q false X!w.zw W7 ks=[]V2{W}F k=D;k<=Xw;I k==a){k=A;H}if(k==b){k=B0;H}S r=Ui;if(k<a)r=Z r,a)X k<b)r=Z r,b)X k<i)r=Z r,i)X k<j)r=Z r,j)X!w.ng(k,r-1,wq(k)-k,n,ks))W k=r;}}g0=n;jp-=qb*n;Yc}Zy zu(Yb,S*p)L{Ys=D;k<=Xw Ku p[wq(k)]=Y3;}};O g2(V6,S g,Y v8,Y7,S zd I uy>.71)Wq u=Uo]R x2=2;S qm=Z nr[v],x2),mr=Z jo[u],x2);bl yl{},xe{}V top Qt v6=0;v6<2;v6++){O wl=v6==Wy(v6&&top>0)Yv P ix=0;ix<qm;ix Vs h4=Yk[wo[v][ix]]+1;P jx=0;jx<mr;jx Vs hb=Yk[pz[u*24+jx]Xm]X h4==hb||h4==g||hb==g)H{S ka=1,kb=1;Yo=wl?hb:g-ka,b=wl?h4-kb:g,A=a+ka,hj=b+kb,i=wl?g:hb,j=wl?g:h4;if(Wi<0||A>N||hj>N Wh wl&&A>=b&&hj>=a)H J bp=Yf q)Jo a<=q&&q<=A||b<=q&&q<=hj;}X bp(i)||bp(j))H xe.a=a;xe.A=A;xe.b=b;xe.B0=hj;xe.i=i;xe.j=j;O ok=xe.ry(s,w,Uk,v8,top,false)X!ok||xe.jp<=top||vq.ti(s,xe.m,xe.jp))H J&m=xe.m;Hm>z6{Hp+Wx}R h=zd;Yu h<=zr&&mo[h]!=z6)++h;if(h<=zr)H top=xe.jp;yl=xe;}}}Xj top<=0)W J&m=yl.m;S t7 E;yl.zu(s,t7)Jb(t7+D,t7+Ui,Qe+D)K2,yl.g0);Yc}}two;Wo pd;M Y8 rz=5;Wo kd(V6,Yt,Y v8,Y7,S zd I zd==zr)pd=false,kv=8;Zn xo=rx.fa(X0;J&bq=rx.rw[xo Qa];W8 g3=v8;if(bq.nz&&bq.z6==xo&&vq.at-bq.nz<4800&&v8<=bq.v8+.024*z4)Wq jw=J1;mo[zd]={Vr,s.Gi,s.Ei}Qz no=[]V2{W}R v=w.zq(Vf,jw,no)X v==w.q0)W v6(s,w,m,v);v8-=v*qb;S g4[3]={D,D+Ui-Uw,Ui}R g=-1;Y u4=1e5;J tp=Yf k I k<=0||k>=N)Q;S x=U[Hl,y=Y3 Jg]V z=(e&Yq*Wr-.002*((e Vv*Xq)-pb[x]-vl[y]X Ki&64)z-=.54*Q4)X z<u4)g=k,u4=z;}F t=0;t<3;t Vs k=g4[t];tp(k);cw[zd][t]
=Xy(k-1);u1[zd][t]=Xy(k);}Ys=zd+1;k<=zr Ku Yr<3;j Vs x=cw[k][j]X x>=0&&Xy(Yk[x]+1)==u1[k][j])tp(Yk[x]+1)C g>0 Vl=Uo]R vy=Z jo[u],bf)R n=Z gu,nr[v])V qg=zd?-vo:0.,ms=Wg uc=zd?-vo-bd*z4:0.;Y tq=zd?be*z4:0.;qz wr,ud;S r3=N,r4=N;L O ym=zd&&!pd;Y Xd=qg,jm=0.;S x2=vy+n;S g5=x2?cv:Hd z0=0,xs=1;S a0=U[g-1],b0=U[g];Zj jw=qa[a0][b0];vp::nw xf[64]R tc=xm.ru(s,g,xf,rz);tc=vz.n5(s,g,xf,tc);tc=za.n8(s,g,xf,tc)F t=-tc;t<g5;t+=t<0?1:2 T z=vy==n?(z0>>1)+((z0&1)?vy:0):z0;S i=g,j=g;if(z<vy)j=Yk[pz[u*24+z]Xm];Yn i=Yk[wo[v][z-vy]]+1;S ky=xs X++z0==x2)z0=0,++xs;if(t<0)i=xf[~t].Hg=xf[~t].j,z0=0,xs=Wy(i==j||i==j+1)H Yo=Z Hg),b=K Hg)R xi=i==g?a0:Q0,yi=i==g?b0:i==N?N:Va],xj=j==g?a0:j?U[j-1]:N,yj=j==g?b0:U[j];Zj one=qa[xi][yj],two=jw+(i==g?qa[xj][yj]:qa[xi][yi]);ll po=Z3[i],pp=Yi[i],O2=Z3[j]-po,P2=Yi[j]-pp;S k0=i>j?K a+1,b-ky):Jr,a-ky),k1=i>j?Z b-1,a+ky):Hb,b+ky)F zi=0;zi<(t<0?1:2);zi Vs k=t<0?xf[~t].k:zi?k1:k0;if(k==a||k==b)H qz h;S hd=h.a=Z a,k),hj=K b,k),hk=h.b=a+b+k-hd-hj;h.c=hj-Wy(hd==D&&hj-1==Xw&&hk==g4[1]Wh!w.zw&&(w.rg[hd]+hj-hk>8||w.rf[hk]+hk-hd>8)Xc xk=k?U[Hl:N,yk=k<N?Y3:N;Zj A=one+qa[xj][yk Hf[xk][yi],h1=two+qa[xk][yk];h.uo=S(A&Kd(h1&Yq;h.up=S(A Ke(h1 Vv;h.dC=(Z3[k]-po)*P2-(Yi[k]-pp)*O2;Y y3=v8+h.uo*Wr-Xx*h.up-h.dC*Kf;S d=w.zk(h)V cy=Ka(zn.ze I y3+qb*d+.72*z4<=uc)H y3+=cy=zn.tj(xi,xj,xk,yi,yj,yk)C y3+qb*d<=uc Xc p=w.zq(s,h,d,Yf z)Jo y3<=qb*z+uc;}Q8 p==w.q0||y3<=qb*p+uc Vi v1=v8+jk(s,h,1,qf)+cy;Y xp=v1-qb*p;if(xp<=uc)H Hm>z6{Vr+h.dC,s.Gi+h.uo,s.Ei+h.up}R ix=zd;Yu ix<=zr&&mo[ix]!=z6)ix++X ix<=zr Wh xp>0 I vq.ti(s,h,xp)||!qr(s,h))H J xe=vz.ku(s,h,g)X zd&&kv){--kv;if(kd(s,w,h,p*qb,W3(xe);Yc}}vz.tl(xe);v6(s,w,h,p);Yc}{J g6=Yf x,S y I x==N||y==N)Q 0.;Y q=K0 Jg]V x8=q-(e&Yq*Wr+.002*((e Vv*Xq)X Ki&128)x8+=.52*Q4)X Ki&256)x8=K.59*x8,Q4))Wv x8;}V ff=K{g6(xi,yj),g6(xj,yk),g6(xk,yi)});xp+=Z tq,tf*ff)X xp<=(ym?Xd:qg)Xc x=U[hd],y=U[hj-1]X gv-nu[x][y]<ub)xp-=tg*z4;if(xp<=(ym?Xd:qg)||!qr(s,h)Wh xp>qg I ym)ud=wr,Xd=qg,jm=ms;qg=xp;wr=h;ms=v1;r3=x;r4=y;}Xn h.a!=wr.a||h.b!=wr.b||h.c!=wr.c){ud=h;Xd=xp;jm=v1;}uc=K uc,(ym?Xd:qg)-tq);}}Xj wr.b){cx::tk t6=vz.ku(s,wr,g)X kd(s,w,wr,ms,W3(t6);Yc}nu[r3][r4]=gv;if(ud.b&&!pd){pd=Yx cx::tk t6=vz.ku(s,ud,g)X kd(s,w,ud,jm,W3(t6);Yc}}Xj zd&&two.g2(s,w,g,v8,Uk,zd))Yc}qz bk;bk.a=D;bk.c=Xw;bk.b=g4[1];bk.dC=-Uu;bk.uo=-Ww;bk.up=-Wx;v6(s,w,bk,-v);bq={xo,vq.at,g3};W}Zq br{S pt=0,n E,zh E;Zy jl(Yb){++pt Ut Vl=Y3,v=Xy(k+1)X n[u]&&zh[u]==v)n[u]++;Yn n[u]=1,zh[u]=v;}}Y ze Yg V9 n[a]&&zh[a]==b?Ju Y(n[a])/K pt,1)):0.;}}xv;Zq tr{using fg=Zp;M Y8 hl=3841,hf=8192,h8=12288,hb=4096;Zq Arc{Xo v,kt;Jt cz{S mq,qo;Y jp;Jt Set{fg z6;S mp;ll x3;fg sig;Jt Map{Set jq[hl+1]R ql=Hd ki[hf]={};Xe Vj[4][hb],qo[4][hl+1];Zy jh(){ql=0;memset(ki,0,Jm(ki));memset(Vj,0,Jm Vj)Vt xt(fg x){Zn g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yu ki[g]&&jq[ki[g]].z6!=x)g=(g+1)&(hf-1)Wv g Vt k3(fg x,fg sig=0 T&i=ki[xt(x)]X!i){i=++ql;jq[i]={x,-1,0,sig}F Ql<4;b++W7&w=Vj[b][(sig>>(b*12))&(hb-1)];qo[b][i]=w;w=i;}Ha i;}}bt[2];cz r5[2][h8];Arc bv E[h8];Xe p[hl]E;fg z6[512],ko[hl],e4 E,v2[hl]R n=Hd J5=3840;Y zb=.283,qo=zb;tr(){RNG r(93979)F z=0;z<512;z++){z6[z]=(U1&~511ull)|z;if(z<505)e4[z]=U1&~(fg(hb-1)<<((z&3)*12));}}Zy gq(Yb,Y qw I qw<qo||n>=J5||n>=hl-1)Q;X9(Vx,N,p[n++]);qo+=(.985-zb)/J5 W6 ts(Zw,Y ks,S x4=0,Y qf=1.){X9(Vx,N,p[n])R r=n+1-x4;Vp(ko,r,0);Vp(v2,r,0);Map*x=bt,*y=bt+1;cz*u=r5[0],*v=r5[1];x->jh();x->jq[x->k3(0)].mp=0;u[0]=
{N,-1,0}V xd=Y6*Xq;Y qg=V7;S U3=-1,n9=-1;Y ja=0;J w=Ur){Zj h=qa[a][b]Wv(h&Yq*xd-(h Kg;}R by[hl]Ut Hq y->jh()F j=0;j<r;j Vs v=p[j+x4][k];ko[j]^=z6[v];v2[j]^=e4[v];by[j]=y->k3(ko[j],v2[j])Vt q=Hd cq=Y3,kk=k?U[Hl:N;ja+=w(kk,cq)Jq[k]*js[cq]*q1*qf;P h=1;h<=x->ql;h++){Set&kg=x->jq[h]X kg.mp<0)H P Ql<4;b++)P t=y->Vj[b][(kg.sig>>(12*b))&(hb-1)];t;t=y->qo[b][t]){fg q7=kg.z6^y->jq[t].z6;S z=q7&511 X(z&3)!=b||z>=N||q7!=z6[z]||lo[z]>k||hi[z]<k Vi v1=-1e30;S arg Qt i=kg.mp;i>=0;i=u[i].qo Ug f=u[i].jp+w(u[i].mq,z)X f>v1)v1=f,arg=i;}v1-=kg.x3*js[z]*q1*qf;Set&to=y->jq[t];to.x3=kg.x3+hh[z]X q>=h8)H bv[k][q]={(Xo)z,(Xo)arg};v[q]={z,to.mp,v1};to.mp=q;if(t==by[r-1]T zh=k+1<N?U[Ub:N;Y f=v1-ja+w(z,zh)-w(cq,zh)X f>qg)qg=f,U3=k,n9=q;}++q;}Xj!q)Yv V4(U8;V4(x,y)C U3<0)Q;J yo=U;Ys=U3;k>=0;k--W7 a=bv[k][n9];n9=a.kt;yo[k]=a.v C q4(yo)&&w9(yo)>s.h7()+V7 I z3(yo)<=B)s.jh(yo),Vm Xn qf<2.5&&Zs<ks)ts(s,ks,x4,qf==1.?1.5:2.5);}}};M tr wt;Zq Flow{Zp tt E[8]={};Xe kt E={},p7 E={}R tu=Wg v6=1.,nov=1.,wu=1.,wv=-1.;Zy yp(Yb,Y q3 T dif=0,k3=0,r6=0 Ut Vl=Y3,v=k==Wf?N:U[Ub;Zp&ki=tt[u][v/64],h=Up(v&63);dif+=v!=kt[u];k3+=!(ki&h);ki|=h;r6+=Z 12,abs(p7[u]-k));p7[u]=k;kt[u]=v C++tu==1)Q;Y z=dif+.03*N;v6+=.2*Qy(dif)/N-v6);nov+=.2*(k3/z-nov)V bw=Xi r6/(9.*z)-(1.23-.46*q3),-.55,.55);wu=exp(.5625*bw)V g7=nov;if(wv<0&&q3<vn&&q3>=.18&&g7<.07){wv=q3;vn=q3;}}}v4;Zq bx{S mt=1,g8=12,r7=5;S r8=2048,wg=5;Y bz=.35,zb=.28;Zq b3{ll qp;Y z6;S ne,xp,bh,q7;Jt List{b3 a[16]R n,b4;Zy put(b3 q T j=n++;Yu j&&a[j-1].z6<q.z6)a[j]=a[j-1],--j;a[j]=q;}Jt ca{qz m;S mid=0,q7=Wg qs=0,z6=0;};Xt g9(Y amp,Zn we,Jp,Um amp*uz[((we^Zn(u*509+v))*0x9e3779b9u)Qa];}O ea(Yb,L qc&w,S h,Y7,Y xg,Y cb,Zn we,ca&yo){List q9[41],q2[41]R tv[2]={};Xu xd=Y6*Xq;L O c2=vi+s.hg>=1.;Vo f=U[h-1],t=U[h];Zn x8=qa[f][t]F zi=0;zi<2;zi Vs n=zi?N-h:h;J eb=zi?q2:q9;P kl=0;kl<=Z n-1,g8);kl Vs i=zi?h+kl:h-kl;Jp=zi?Va]:Q0 X Uj(u,h-1+zi)>8||(!kl&&mt==2))H J&q=eb[tv[zi]];q.n=0;q.b4=u X!kl)q.put({0,0,h,0,0,0});Yn P xs=1;xs<=Z n-kl,r7);xs Vs c=zi?i+xs:i-xs;qz m;D=zi?h:c;Uw=i;Xw=(zi?c:h)-1 X!qr(X0)Yv S q7=w.zq(Vf,J1,[]V2{W}Q8 q7==w.q0 Xc p=c?Kb-1]:N,d=c<N?Kb]:N;Zn jw=qa[p][d Hf[Q0][Va]];Zn jy=zi?qa[p][t Hf[Q0][d]:qa[p][Va]Hf[f][d]R g=S(jy&Kd(jw&Yq,r=S(jy Ke(jw Vv;ll c3=(Z3[Ui]Jq Qu*(Yi[i]J0[D])-(Yi[Ui]J0 Qu*(Z3[i]Jq[D]);q.put({c3,g*xd-r*Xx-c3*Kf-q7*qb,c,g,r,q7})C q.n)++tv[zi];}}Yy<tv[0];a++)P Ql<tv[1];b++W7&x=q9[a]Qz&y=q2[b]R u=x.b4,v=y.b4 X(u==f&&v==t)||(mt==3&&u!=f&&v!=t))H Zn e=Qd R g=S(e&Kd(x8&Yq,r=S(e Ke(x8 Vv V vs=g*xd-r*Xx+xg;Y ww=g9(cb,we,U8 V ue=Qw;Wa W7&l=x.a[i]X c2&&l.z6+y.a[0].z6<ue)Yv Yr<y.n;j++W7&z=y.a[j]X c2&&l.z6+z.z6<ue)Yv qz m;D=l.ne;Xw=z.ne-1;Uw=Wb+1;m.j=Xv;Ww=g+l.xp+z.xp;Wx=r+l.bh+z.bh;Uu=l.qp+z.qp;S q7=l.q7+z.q7;Y d=W1-qb*q7;if(d+xg<=0 Vi q8=d+xg+ww;if(q8>yo.z6)yo={m,h,q7,d,q8},ue=Qw;}}Ha yo.mid!=0;}Y1 tw(V6,L ca&yo W7&m=yo.m;S h=yo.mid;J b=Qe X Uw<h)rotate(b+D,b+Uw,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ui)K2,yo.q7);}O r9(V1 zs,Y7 T h=1+Vb(Wf)X x9&&Vb(8)<wg)h=Z Wf,Qq+1);ca a;Zn we=U1 X!ea(s,w,h,Uk,ua[we&4095]/zs,bz/zs,we,a))W tw(s,w,a)Q2}};Y1 km(Yb){Yy<N;++a){tb[a]=-1e9;P c:zg[a])tb[a]=K tb[a],sv(a,c)*Y6-Xz(a,c)-p3*vl[c]);}}Y1 ec(V6,Zn qe){x6=!x6;V4(hh,js);V4(z2,xw);V4(ph,v9);Jn(y5.Z4,y5.Uv);Xr T l=lo[i];lo[i]=Wf-hi[i];hi[i]=Wf-l;fi[i]={S(hh Qu,Jf};V4(pb[i],vl Qu;xc[i]=0;Yr<i;j++){V4(SR[i*N+j],SR[j*N+i]);V4(p8[Un,p8[j]Qu;V4(co[Un,co[j]Qu;V4
(qx[Un,qx[j]Qu;V4(nu[Un,nu[j]Qu;}}Kk<Vc;t Vs a E;Vp(a,N,-He Zx{S v=V0[t]X v>=0)a[v]=u;}U4 V0[t]=a[u];}qj.ux()Qz ha=[&](qd&x){Jn(x.p.Z4,x.p.Uv);x.zu(0,Wf);};V4(zv,zy)X xv.pt){br ft{};ft.pt=xv.pt;Vp(ft.zh,N,-1)X4 a Vs b=xv.zh[a]X b>=0)ft.zh[b]=a,ft.n[b]=xv.n[a];}xv=ft C v4.tu T jw E;Vp(jw,N,N)X4 a++){jw[v4.kt[a]]=a;v4.p7[a]=Wf-v4.p7[a];}X9(jw,N,v4.kt)X4 a++){v4.tt[a][N/64]&=~(Up(N%64))F Ql<a;b++W7&x=v4.tt[a][b/64]Qz&y=v4.tt[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Up(b%64),y^=Up(a%64);}}}ha(s);ha(xy);w.jh(s)Ut)Hh[Ub=Hh[k]+w.hj[k];Yh<Hi;i++)Jn(wt.p[i],wt.p[i]+N)R c4 E,c5 E;U4{Yo=U6,b=Ud F v:z2[u])a=K a,Xv+He Us)b=Z b,Xv-1);c4[u]=a;c5[u]=b;}Xu tj=.47,dis=.65,qp=.72;U4 Xk)if(qx[Xb>-100. T i=Wb,j=Xv;J tx=Yf a,W9,S d T qy=k-(d<k)V ed=Y((Z3[k]Jq[d])*js[a]-(Yi[k]J0[d])*hh[a])*q1;S ky=Jr,K c4[a]-qy,qy-c5[a]))Wv qp*Xi ed,-.4*z4,2.*z4)+dis*z4*Ju.24*ky);}V rm=Z tx(u,j,i),tx(v,Jd,j));qx[Xb=sv(U8*Y6-Xz(U8-.075*co[Xb-tj*(rm+z4*.55*abs(i-j)/N);}k8(Hw);km(s);p4(s);}M Y8 u5=32,ty=5;M constexpr Y fb=.29,b5=1.3;Wo arch(V1 zs,Y7 Vl=Vb(N)X x9&&Vb(3)Qx)u=ye[Vb(x9)]R v=yg[u][Vb(32)]Xm;if(Vb(3)Qx&&nr[u]){v=u;u=wo[v][Vb(Z nr[v],5))]Vt b=Wb+1,c=Xv X b+2>c)Wq l=Z b,1+Vb(ty)),q=Hb-c,1+Vb(ty)Q8 Vb(2))l=zy[u]X Vb(2))q=zv[v]R a=b-l,d=c+q;if(a<0||d>N)Wq nh=K{b+1,U6-4,Vg-5}),ni=Z{c-1,Ud+6,X3+5}Q8 ni<nh)W ll hd=X7,h0=Z3[d]Jq[c],hc=X8,h2=Yi[d]J0[c]R Vh[d-1],i=Ws,j=d==N?N:U[d],f=U[b],t=Kb-1];Zn k3=qa[i][f Hf[t][j]+Qd;Zn sub=qa[i][x Hf[u][f Hf[t][v Hf[y][j]V wi=b5/zs;Y qg=0;bx::ca yo;P h=nh;h<=ni;h Vs k=U[h-1],z=U[h];Zn A=k3+qa[k][x Hf[y][z],B0=sub+qa[k][z];qz m;Jv=b;m.j=c;Xw=d-1;Ww=S(A&Kd(B0&Yq;Wx=S(A Ke(B0 Vv;Uu=(Z3[h]Jq[b])*hc-(Yi[h]J0[b])*hd+(Yi[c]J0[h])*h0-(Z3[c]Jq[h])*h2;Y jm=ua[U1&4095]*wi;Y ee=Ww*Y6*Xq-Wx*2.e-6-Uu*Kf+jm;if(ee+qb*J1<=qg)H qz p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;J no=[]V2{W}R q9=w.zq(s,p,w.zk(p),no)X q9==w.q0 Xc q2=w.zq(s,p2,w.zk(p2),no)X q2==w.q0 Vi q7=W1+jm-qb*(q9+q2)X q7<=qg||!qr(s,p)||!qr(s,p2))H qg=q7;yo={m,h,q9+q2,q7,q7}C!yo.mid)W bx::tw(s,w,yo)Q2}Zq Drift{Xo lag[32]E;S at=Wg b6=-1;Y yp(Yb,S n,Y cc,S kz,Y uf,Y kj T u6=0,xo=at++%n;Xr Vl=Va],v=Xy(Jd);u6+=lag[xo][u]!=v;lag[xo][u]=v C at<=n)Q 1.;Y u7=(u6+.05*N)/(kz+.05*N)V cq=(N*(1.-exp(-uf*8192*n*.46/N))+.05*N)/(cc+.05*N)V rel=Xi u7/cq,.35,2.5)X b6<0)b6=rel;b6+=.17*(rel-b6)Wv pow(b6,kj);}}b7;Zq Purse{Y c E,p E,bas E,bb E;Zy jy(){X9(pb,N,bas);X9(vl,N,bb);X9(pb,N,c);X9(vl,N,p)W6 b8(){X9(bas,N,pb);X9(bb,N,vl)W6 ef(Yb Ug v5=.05;Y wk=.92;Y damp=.1;P i=1;i<N;i++Vl=Q0,v=Va];Zn q=Qd V eg=(q&Yq*Wr-(q Kg;Y err=eg-c[u]-p[v]V d=v5*Xi err,-z4,z4)V r=.5;c[u]+=r*d+damp*v5*(bas[u]-c[u]);p[v]+=(1.-r)*d+damp*v5*(bb[v]-p[v]);}Y y=0;Xr){pb[i]=bas[i]+wk*(c[i]-bas Qu+y*.5;vl[i]=bb[i]+wk*(p[i]-bb Qu+y*.5;}}}ug;Zq Filter{Y uh=-.9926;O mu(Vu,Y ee,Y xg,Y qw,Y zs,Y qf,Y mv,O paid,L qc&w,Y qb I ee+xg<mv-1.78*z4)W J jf=Vy I i<0||j==N)Q 0.;S x=Va],y=U[j];Zn q=qa[x][y]Wv(K0-(q&Yq*Wr+(q Kg)/z4;};Yj=Ui;Y d0=jf(a-1,b),d1=jf(b-1,c),d2=jf(c-1,a)V h=K{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})V q=(ee+xg)/z4;Y z6=(.37025)*(1.)+(.1487)*(qw)+(1.2146)*(1./(zs*z4))+(.09235)*(Ju xg/z4))+(.4611)*(Z 2.,q))+(.2091)*(h)+(-.895)*(g)+(-.2493)*(Xi Uu*Kf/z4,-1.,1.))+(-.46725)*Qy(qw>=vn))V p0=jf(a-1,a),p1=jf(b-1,b),p2=jf(c-1,c);z6+=(1.4348)*(K{p0,p1,p2}));z6-=(.273175)+.9926;O b9=z6>=uh;uh=Xi uh+.0022*(b9-(.72*(.45+qw))*paid),-6.,2.)Wv b9;}}cd;Zq Shuttle{S p E
,at E,m,db E={},dd=0;ll A E={},hf E={Jt jz{S v[9],n=0;ll o=0,h=0,c=0;Zy k3(Jp){v[n++]=u;c+=o*Kj;o+=hh[u];h+=Kj;}}x;Zq e5{S g=0,e=0;ll mw=Wg ce=0;}t;S node(Yo V9 a<0||a>=m?N:p[a]W6 xo(){Yh<m;i++Vl=p[i];at[u]=i;A[Jd]=A[i]+hh[u];hf[Jd]=hf[i]+Kj;}Wa)at[x.v[i]]=-1;}e5 j7 Yg,L jz&y)L{Jp=node(a-1),v=node(b)Qz df=[&](L jz&r)Jo r.n?qa[u][r.v[0]Hf[r.v[r.n-1]][v]:Qd;}Qz zl=[&](L jz&r W7&z=Kh;Q r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[Xb;};Zn l=df(x),r=df(y)Wv{t.g+S(l&Kd(r&Yq,t.e+S(l Ke(r Vv,t.mw+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(hf[m]-hf[b]),t.ce+(zn.ze?zl(x)-zl(y):0.)}W6 yq Yg,L jz&y,L e5&v){Uq+a+x.n,p+b,(m-b)*Yw);Wa)db[p[a+i]=x.v[i]]=dd;m+=x.n-y.n;x=y;t=v;xo();}O ng(V1 zs,Y7){++dd;S root=x9&&Vb(2)?Qq:Vb(N)R x2=4;m=N;x=jz{};t={0,0,Vr,0.};X9(Vx,N,p);X9(Z3.data(),N+1,A);X9(Yi.data(),N+1,hf)R xt=0;e5 jp;jz Vj;Y xu=-1e12;Yr<4;j Vs xs=1+Vb(x2),a=Xi root+1-xs+Vb(xs),0,N-xs);jz y;Yh<xs;i++)y.k3(p[a+i]);e5 v=j7(a,a+xs,y)V qs=Wr*v.g-Ko+pb[p[a+xs-1]]+vl[p[a]]+.3*r.nj()/zs;if(qs>xu)xu=qs,Vj=y,jp=v,xt=a;}yq(xt,xt+Vj.n,Vj,jp)V xg=ua[U1&4095]/zs;P zd=0;zd<16;zd Vs u4=0,xu=m,f=x.v[0],l=x.v[x.n-1];Wa Vl=x.v[i]F a:z2[u])u4=K u4,at[a]+He b:xw[u]Uz at[b]>=0)xu=Z xu,at[b])C u4>xu+x2)Wq qg=-1,yr=-1,g0=Wg qs=-1.e12,ff=0;e5 v5,U3;jz un;S c6=5;J zz=Yf eh,S Wu){jz y;P n=0;n<=x2;n Vs a=eh-Wu*n,b=a+n;if(Wi>m)Yv if(n Vl=p[Wu?a:b-1]X db[u]==dd)Yv if(Wu){y=jz{}F q=a;q<b;q++)y.k3(p[q])U0 y.k3(u)C a>xu||b<u4||(!zd&&!n))H e5 v=j7(a,b,y)V b4=Wr*v.g-Ko+xg X!n Ug xp=uu(s.hg,Y6,Xq*v.g)-Ko+xg-(v.mw-Vr)*q1*qf;if(xp+w.q8*qb<=ff||vq.at-vq.gx[vq.xo(v.mw,s.Gi+v.g,s.Ei+v.e)]<=32 Xc d=0 X!w.zw){Xr Vl=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.qt(u,i)X h>8){d=w.q0;Yv}d+=w.zj[u]*h;}}xp-=qb*(d-w.q8)X d!=w.q0&&xp>ff)ff=xp,yr=a,U3=v,g0=d;H}Y d=0 X!w.zw)Wa Vl=x.v[i],off=a+i;d+=w.zj[u]*K{0,U6-off-n,off-Ud});}ll mw=t.mw+x.c+A[a]*x.h+(hf[m]-hf[b])*x.o+Z x.o*y.h,y.o*x.h)V z6=b4+pb[y.v[n-1]]+vl[y.v[0]]-Kf*(mw-Vr)-qb*d;if(z6<-.54*z4)H z6+=.26*r.nj()/zs;if(z6>qs)qg=a,un=y,qs=z6,v5=v;}};zz(xt,0)X u4<=xu)zz(u4,0),zz(xu,1);Yh<Z c6,jo[l]);i Vs a=at[pz[l*24+i]Xm]X a>=0)zz(a,1);}Yh<Z c6,nr[f]);i Vs b=at[wo[f][i]]X b>=0)zz(b+1,0)C yr>=0){yq(yr,yr,jz{},U3);X9(p,N,Vx);s.Gi+=U3.g;s.Ei+=U3.e;Vr=U3.mw;s.kq();s.zu(0,Wf);qz h;h.c=Wf;w.jl(s,h,g0-w.q8);vq.ku(s)Q2}if(qg<0)W xt=qg+x.n;yq(qg,qg+un.n,un,v5);}W}S batch(V1 qw,Y zs,Y7 I qw<.065||qw>.958)Q 0;Q ng(s,w,r,zs,Uk);}}cf;Y1 ej(Zw,X5,Ja,Y bz=1.,Y mu0=.0 I bz>.5&&N>=50)kr(Wl);ug.jy();zn.jh()V ui=.12;Xu curve=.11,dh=1,dj=.982,CH=.059,fade=.058;Vo mt=1,qm=4,wg=6;Xu ek=1.82,fc=.35,pEnd=.747;nt=2;rp=.6;Y qq=1./ps;kc=29000/(qq*100+.002);Vz){xc[i]=0;Yr<N;++j)p8[Un=S(kc*(qq*sv(Hg)-Xz(Hg)));}kc*=q1;Xu live=.874,f7=1.4,rho=.27,vk=.05;Y b6=-1;S el E;Xr)el[Va]]=Xy(Jd)R ys=8;Vo GRate=256;cr=1.18;u0=1;rt=7;ct=5;if(N>=50)for(Y&d:uz Ug u=(Y4(1048576)+.5)/1048576.;d=-log(-log(u));}tf=.82;bd=.34;be=.7;z4=Y5;ml=12;wp=1.63;cv=30;bf=5;vn=.039;Xu em=.76,gateW=1,cg=1.5;Vo fu=8;tg=.30;ub=3;Xu lose=2.52;gu=bf;if(gu&&N>=50)z7()V q3=0;Xu ramp=lose*1.875,c7=.018;Vo liftR=7;wn=4;yh=6;f5=4;f6=GAP;Yh<4096;i++)ua[i]=-log((i+.5)/4096.);rc=13;yd=4;f3=2;GAP=6;f4=6;rd=1.5;kk=.06;rh=.05;L O dk=N>=20,q6=bz>.5;if(q6){Vc=qj.xt=0;Vp(zv,N,1);Vp(zy,N,1);}Y zo=Xq+38.*Z.01,Y6)V T0=dk?zo*(q6?.38:.135):bz*p5(s,qv,1)V Tend=dk?zo*.055:T0*1e-4;Y zs=1./T0,adj=.0;long zh=Wg zb=Zs,en=1./K 1e-9,qi-zb);Vm long z5=0,zf=0;qc j9;qd peak;Y xu=-Ya R df=0 Zi L J&ki
:xw)df+=S(ki Z5);L Zn qe=N<50?0u:(4*df<N?6:13);Vo fq=15-mt;if(qe)f2(qe);O vt=Qf&&Vr<=B;if(vt){Vp(j9.zj,N,4);j9.jh(s);j9.zw=Yx U4 if(U6||Ud!=Wf)j9.zw=Zm}Y yt=1.;S xa=0;Xu m9=(Qf)?k9(s):.0;Y qb=.0,qf=1.;J vc=[&](){vt=false X!Qg)Q;J p=je(U)X q4(p)&&z3(p)<=B)s.jh(p);Yn s=xy;Qg=0;Vm}R yu=0,mid0=0,late0=Wg u8=.625;Y tz=.385;constexpr Y sens=.92,dl=1.1,dm=.28;Y8 tau=15;M bx ch;RNG dn(qv.s^0xabb195c18ULL);RNG grow(qv.s^0xc0371793ULL)Zi;;zf++I(zf&255)Qx Ug t=Zs;gv=1+ub+S(zf>>10)Jk*en;q3=qw;two.uy=qw;ml=qw<.44?12:12;ys=qw<.42?10:11;f3=3+(qw<.45?-1:1)*Wy(vt&&qw>=tz&&qw<.956&&!(zf&16383)){tz+=.25;ui=qw;ug.b8();ec(s,j9,qe);za.va=0;xm.xo();ug.jy();xu=-1e20;J dq=[](J ki T kt E;Vp(kt,N,-1);Xr)if(ki[i]>=0)kt[ki[i]]=i;X9(kt,N,ki);};dq(el);Ye<Z tau,b7.at)Ku dq(b7.lag[k])C vt&&qw>=ui){ui=qw+.052;if(qw>=.12&&qw<.959){zn.jl(s,qw)X Ki&512)U4 Xk)Kh[Xb=W8(K Y(Kh[Xb),.59*zn.ze*za.fix(u,v,z4)))U0 zn.ze=0. C vt&&!(zf&2047)){z5+=cf.batch(s,j9,grow,qw,zs,Uk)C vt&&Ki&&(!(zf&(Ki&8192?16383:Ki&16384?131071:65535))||!za.va))za.j8(s,qw)X vt&&qw>=fb&&!(zf&(u5-1)))Yr<K 1,256/u5);j++)z5+=arch(s,j9,qv,zs,Uk)X vt&&ch.mt&&qw>=ch.zb&&qw<.982&&!(zf&(ch.r8-1))&&ch.r9(s,j9,dn,zs,Uk))++z5;if(Qf&&qw>=.08+xv.pt*.15)xv.jl(s)X Qf&&!(zf&16383))v4.yp(s,qw)X Qf I!Hi&&qw>=wt.qo){ug.b8();kr(Y6);k8(Hw);ug.jy();}wt.gq(s,qw)C Qf&&qw>=u8&&qw<.975&&!U9){u8+=.085;qd b=xy;Y f=xz;wt.ts(b,qi,Jr,Hi-960)Q8 xz>f+V7&&xz-s.h7()+qb*Qg>(qf-1)*(xy.qp-Vr)*q1){s=xy;if(vt){Qg=0;j9.jh(s);}}Xj N>=20&&(zf&16383)Qx I!zf||(zf&Xs==0)km(s);p4(s)C qe I qw>=.03 I!(zf&4095))ug.ef(s)C Ky)vm(s,qv)X q6&&(zf&4095)Qx Ug f=s.h7(Q8 f>xu){peak=s;xu=f C(zf&(xm.jv?32767:Xs)Qx I xm.jv&&Vc==16 I!(yu%8))qj.xt=12+late0++%4;Xn!(yu%2))qj.xt=6+mid0++%6;Yn qj.xt=yu/2%6;}yu++;qj.gq(peak);xm.xo();xu=-Ya;}Xj(zf&511)Qx Vl=U5 zf>>8)%N);fx(s,u);fx(s,(u+1)%N);wm(s,u);wm(s,(u+1)%N);fz(u,qe);fz((u+1)%N,qe)C q6)qf=1.+fc*m9*K.0,1.-qw/pEnd);Xn mu0>.0)qf=1.+mu0*K.0,1.-1.2*qw)C vt Ug u=qw/dj;if(u>=1.)vc();Yn{if(zf&&!Qg)++xa;if(zf&&Ky){yt=Xi yt*exp(.10*(CH*.18-xa/32.)),.04,4.);xa=0 X!j9.zw&&(zf Xm)Qx)j9.gr(s);}qb=zo*.075*.25*yt*pow(2./.075,u*u);}Xj dk&&zf&&Ky Ug rate=(z5-zh)/8192.;Y decay=qe&&q6?fade:.01;Y uf=ek*(qe?1.2:1.)*(q6?.019:.003)*pow(decay,qw*(1+curve*(1-qw))*dh)R yv=0;Xr T&h=el[Va]],v=Xy(Jd);yv+=h!=v;h=v;}Y cc=N*(1-exp(-f7*uf*8192/N))V u7=yv/(cc+.02)X Qf){u7*=v4.wu;if(qw>=dm)u7*=dl*b7.yp(s,tau,cc,yv,uf,sens)C b6<0)b6=u7;b6+=(u7-b6)*rho;Y v5=Xi-vk*log(.025+live*b6+(1-live)*rate/(uf+1e-6)),-.06,.06);adj=Xi adj+v5,-1.8,1.);zh=z5;}zs=1./(T0*pow(Tend/T0,qw)*exp(adj));}vo=wp/zs;qz m;Y ja=-Wy(qe&&zf%GRate==0 I!bc(Wj,zs,qf,vt?qb:0,ja))H}Xn qe&&(qv.s>>60)<(Zn)mt I!((qv.s&7)?rq(Wj,qm,wg):four(Wj,qm,wg)))H}Xn qe&&U5 qv.s>>60))<mt+fq I V2(qv.s>>48&15)<ys I!fan(Wj,zs,Uk*Z 10,Qg),ja))H}Xn!ro(Wj))H}Xn!j7(Wj,qe)Vi d=W1 X vt){d+=zn.k3(X0 R jw=j9.zk(m)V xg=Jl;J ds=[&]Qy mv I V5||q3<c7)Q;Y wx=xg*(lose+q3*q3*ramp)X q3>=vn+.01&&d+wx<=mv&&U5 qv.s>>34)&15)<fu I d+wx+cg*z4<=mv&&d+xg+1.78*z4<=mv)Q;J jf=Ur I Wi>=N)Q 0.;S Vh[b]Jg]Wv K0-(e&Yq*Wr+(e Kg;}V ff=K{jf(D-1,Uw),jf(Xw,D),jf(Uw-1,Ui)});wx=gateW*wx+em*ff C cd.mu(Vf,d,xg,q3,zs,qf,mv,d+wx>mv,j9,qb)&&qr(X0){zr=q3>=vn?ml:Ka(kd(s,j9,m,d+xg,Uk,zr)){vq.ku(s);++z5 X!Qg)Vm}}}X d+xg+qb*jw<=0){ds(0);H}J x0=Yf x)Jo d+xg<=qb*x;}R q7=j9.zq(Vf,jw,x0)X q7==qc::q0||x0(q7)I!V5&&q3>=c7 T z0=U[D],z1=U[Uw]R g0=j9.zw?0:j9.qx[D]*j9.qt(z0,D+
Ui-Uw)+j9.qx[Uw]*j9.qt(z1,D);ds(qb*(g0-jw));}H}if(vq.ti(Vf,d+xg-qb*q7)Wh!(V5==2?wh(X0:V5?ju(X0:qr(X0)I!V5&&S(qv.s>>50&15)<liftR&&lift(Vf,j9,xg,Uk,qv)){z5++X!Qg)Vm}H Xj!V5){v6(s,j9,m,q7)U0{xl(X0;j9.jl(Vf,q7);}vq.ku(s)U0{if(d<0&&d+(Jl)<=0 Wh!jj(X0)H xl(X0;}z5++X!Qg&&(d>0||vt||qf!=1.)&&Vr<=B)Vm}ug.b8();vc();Vm x9=0;}M uint16_t j2 Wp;Xp zm=0;Y1 ur(I!Hi){zm=0;Q;}Vz)memset(j2[i],0,Jm(uint16_t)*N)F r=0;r<Hi;++r){L Xe*ki=wt.p[r];Ye+1<Qj)j2[ki[k]][ki[Ub]++;}zm=Hi;}Q9 j3 Yg I Wi<0||a>=N||b>=N||!zm)Q.0;Q Ju Y(j2[a][b])/zm);}LX Zq Band{using fg=Zp;Zq vu{fg a,b;vu operator&(vu x V9{a&x.a,b&x.b};}vu operator|(vu x V9{a|x.a,b|x.b}W6 fa(W9){Hn|=Up(k&63)W6 del(W9){Hn&=~(Up(k&63))Vt Vj(V9 a?Y9(a):64+Y9(b)Vt pop(I a T i=Y9(a);a&=a-1;Q i Vt i=Y9(b)+64;b&=b-1;Q i;}O has(W9 V9(Hn>>(k&63))&1 Vt ql(V9 J6(a)+J6(b);}operator O(V9 a||b;}};M vu qu(S i)Jo{i<64?(Up i)-1:Qb,i<=64?0ULL:(Up(i-64))-1};}M Y8 hl=128,hf=1<<16,he=1024,h8=24;Zq Job{S at,to,dt,fd,kg,zh,xs,qi;ll o,p;vu z2,eo;Jt Line{vu y3,e3;S tm,zh;Zn hash;Y qs;Jt Ed{Y ee,f;Zn code;S src;Xo vv;Jt Back{Xo ep,vv;}R qm=244,my=15,x2=112,fe=6;Y jb=1.;Y rm=.188,ww=.044,dw=.24,disp=.12;S mz[he*(h8+8)]V er=.11,bins=126;Y dx[4096]V es=.1,mix=1.37,ys=.81,grip=1;S brk E={}R tries=5,land=2;Y cj=1.04,dy=.6,wide=1.4;Qk>mu(Kc T n=Z{N,126,x2/2+Y4(x2)}Q8 Wc>=ys T zb=Y4(N-n+1)X Y4(5)Qx)zb=Y4(2)?0:N-n;Vp(brk,N,1)Wv{zb,zb+n}Vt ql=Z land,(n+10)/11)V z9=Y5,dz E,v1 E;S vd E,vs[2]R q9=N,q2 Qt i=1;i<N;i Vs a=Q0,b=Va]V ev=Qo;dz[i]=(ev-grip*(pb[a]+vl[b]))/z9+mix*(zm?j3(Ux:xv.ze(Ux);vd[i-1]=i;}dz[0]=.5;Y g=1.e6;S Vj=Y4(N),Xd=Y4(N)F r=0;r<tries;r Vs i=1+Y4(Wf),a=Q0 R e6=Z jo[a],14)X!e6 Xc u=zg[a][Y4(e6)]R j=Wb X!j||abs(j-i)<n/6||abs(j-i)>dy*N Vi b=dz[i]+dz[j]+(pb[a]+vl[u]-sv(a,u)*Y6+Xz(a,u))/z9;if(b<g)Vj=i,Xd=j,g=b;}vs[0]=Vj;vs[1]=Xd;Y fuzz=es*(.5+Wc)V w=wide*Hb,K n,S(n*(1+Wc))))F i=1;i<N;++i T d=N;Yr<ql;j++)d=Z d,abs(i-vs[j]))V z=(d*ql-.42*n)/w;Y near=z;v1[i]=near+cj*dz[i]-fuzz*uz[X6 Xm];brk[i-1]=0;}Ue(vd,vd+n-1,vd+Wf,Ur)Jo v1[a]<v1[b];});Ye<n-1;k Vs i=vd[k];q9=Z i,q9);q2=K i,q2);brk[i-1]=1;}q9=Jr,q9-1);q2=Hb,q2+1)X q9<n/6)q9=Ka(N-q2<n/6)q2=N;Q{q9,q2}Vt kw=0,tab[hf]={},loc[hf],own E,j4[hl],xq;Zn z6[hl]V qs[hl][hl],d3[hl],kk[hl],xd,z9;ll po[hl],pp[hl]R pi[hl];Job vv[hl];Ed wc[he*(h8+8)];Line Xf[he],u2[he];Back c8[hl][he];Band(){RNG gen(212733)Zi J&x:z6)x=gen.qo();}Y w Yg)L{Zj e=qa[a][b]Wv(e&Yq*xd-(e Kg W6 ck(Kc,S l,S r,O yb){z9=Y5;xd=Y6*Xq;S m=0;Vp(own,N,-He i=l;i<r;T j=Jd;Yu j<r&&!brk[j-1])++j;Job&z=vv[m++];z.at=i;z.to=j;i=j;}xq=m;if(yb)Jn(vv,vv+m);po[0]=pp[0]=pi[0]=0;Yh<m;i++W7&z=vv[i]R a=z.at,b=z.to;S u4=0,xu=N;Ua Vl=Y3;own[u]=i;u4=K u4,U6-k+a);xu=Z xu,Ud-k+a);}z.xs=b-a;z.dt=yb?r-xu-z.xs:u4-l;z.fd=yb?r-u4-z.xs:xu-l;z.o=X7;z.p=X8 X yb)V4(z.o,z.p);z.kg=U[yb?b-1:a];z.zh=U[yb?a:b-1];po[Jd]=po[i]+z.o;pp[Jd]=pp[i]+z.p;pi[Jd]=pi[i]+z.xs;j4[i]=i;}sort(j4,j4+m,Vy)Jo vv[i].fd<vv[j].fd;});Yh<m;i++)vv[j4[i]].qi=i;S zk=l?U[l-1]:N,qo=r<N?U[r]:N;vv[m].zh=yb?qo:zk;vv[m].kg=yb?zk:qo;J et=Ur)Jo yb?w(b,a):w(Ux;}F a=0;a<=m;a++Vl=vv[a].zh,b=a==m?0:a+1,v=vv[b].kg;Y z=et(U8;kk[b]=z;d3[a]=(u==N||v==N)?z*.5:((1-dw)*.5*(z+(yb?vl[u]-pb[v]:pb[u]-vl[v]))+dw*(yb?vl[u]:pb[u]));}Yh<=m;i++){Job&d=vv[i];d.eo={};d.z2={}X i<m)Ys=d.at;k<d.to;k Vs v=Y3 F a:(yb?xw[v]:z2[v])Uz own[a]>=0&&own[a]!=i)d.z2.fa(own[a]);}Y jt[h8]R nn=0,ind[h8]R k=i==m?0:Jd;Yr<=m;j++Ug zq=et(d.zh,vv[j].kg)-kk[j]+d3[j?j-1:m]-
d3[i];qs[Un=zq/z9;if(zm&&j!=m&&j!=i&&j!=k Ug ns=yb?j3(vv[j].kg,d.zh):j3(d.zh,vv[j].kg)X ns>.01)zq+=.12*z9*ns C j==m||j==i||j==k Vi z=zq-disp*z9*(.014*abs(pi[k]-pi[j])+.2*Z 4,K{0,vv[j].dt-pi[k],pi[k]-vv[j].fd}))Q8 nn==my&&jt[nn-1]>=z Xc t=Z nn,my-1);Yu t&&jt Kx<z)jt[t]=jt Kx,ind[t]=ind Kx,--t;jt[t]=z;ind[t]=j;nn=Z nn+1,my);}Yr<nn;j++)d.eo.fa(ind[j]);}}Zy nt(Zw,X5,S l,S r,O yb,Y ks){ck(s,qv,l,r,yb)R m=xq;Line*x=Xf,*y=u2;x[0]={qu(m),qu(m),0,m,0,0}R n=1,qg=-1,ix=Wg xu=1.e-12,u4=-1.;S wy=0,id0=-1;Y ev=rm*z9*(.4+1.2*Wc),eta=ww*z9*1.7*Wc V bk=jb*q1/z9;ev/=z9;eta/=z9;Yh<4096;i++)dx[i]=eta*uz[X6 Xm];Ye<m&&n;k++Hq S e6=0;kw++R yw[256]={}V floor=u4-er;vu d4={~qu(k+1).a&qu(m).a,~qu(k+1).b&qu(m).b}F j=0;j<n;j++W7&t=x[j];vu a=t.y3;S w=j4[t.e3.Vj()],yx=vv[w].fd,at=t.tm;if(yx<at Xc v=t.zh;vu u1={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u1.ql();vu ve=(u1|vv[v].eo)&a;S x8=u1.Vj(Q8 x8+1<m&&a.has(x8+1))ve.fa(x8+1)X yx==at)ve={},ve.fa(w);Yu ve T i=ve.pop()Qz&z=vv[i]X z.dt>at||z.fd<at||(i!=w&&yx<at+z.xs)||(z.z2&a)Xc g=gaps+S(i&&a.has(i-1))+S(a.has(Jd))-Wy(g>fe)H ll hk=Ka(i!=x8){vu b=a&qu(i);Yu b Vl=b.Vj()R e;if(u<64){fg ko=(~b.a)&(Qb<<u)X ko){e=Y9(ko);b.a&=(Qb<<e)U0{e=64;b.a=0;}}Yn{fg ko=(~b.b)&(Qb<<(u-64));e=64+Y9(ko);b.b&=(Qb<<(e-64));}hk+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qs+qs[v][i]-hk*bk;vu mq=a;mq.del(i)X mq.a==d4.a&&mq.b==d4.b Ug qp=d+qs[i][Ub X qp>xu)xu=qp,qg=k,wy=j,id0=i;}Zn h=t.hash^z6[i]R b=(h+z6[i]*13585u)Qa;Y fit=d-ev*g+dx[X6&4095]X fit<floor&&n>qm/2&&h!=0 Xc e;if(tab[b]==kw&&wc[loc[b]].code==h&&wc[loc[b]].vv==i){e=loc[b]X d<=wc[e].ee)H yw[mz[e]]--U0 tab[b]=kw,loc[b]=e=e6++R bin=84+S(Xi(fit-u4)*bins,-84.,171.));yw[bin]++;mz[e]=bin;wc[e]={d,fit,h,j,(Xo)i};}}S fe=qm,vw=255;Yu vw>0&&fe>yw[vw])fe-=yw[vw--]X e6>=qm)u4+=(vw-84)/bins;Yn u4=K-2.5,u4-.2);n=0;Yy<e6&&n<qm;a Vs b=mz[a]X b<vw||(b==vw&&--fe<0)Xc j=n++Qz&c=wc[a]R i=c.vv;J&z=vv[i]Qz&t=y[j];t=x[c.src];c8[k][j]={(Xo)c.src,(Xo)i};t.qs=c.ee;t.y3.del(i);t.e3.del(z.qi);t.tm+=z.xs;t.zh=i;t.hash=c.code;}V4(x,y)C qg>=0 T ids[hl];ids[qg]=id0;ix=wy;Ys=qg-1;k>=0;k--W7 z=c8[k][ix];ids[k]=z.vv;ix=z.ep;}J p=U;Yo=yb?r-pi[qg+1]:l;Ye<=qg;k++W7&z=vv[ids[yb?qg-k:k]]F j=z.at;j<z.to;j++)p[a++]=U[j]C!q4(p))Q;if(z3(p)>B)jb=Z 32.,jb*1.35);Yn{jb=K 1.,jb*.91)X w9(p)>s.h7()+1.e-12)s.jh(p),Vm}}}Zy tw(Zw,X5,Y ks){Yu Zs<ks W7[l,r]=mu(s,qv)R a=r-l;nt(s,qv,l,l+a,Y4(2),ks);}}};Y1 d5(Zw,Ja){G>u9(N),wz(N);O vf=Yx Yu vf&&Zs<qi){vf=Zm Yy<N&&Zs<qi;a++)P xs=1;xs<=4;xs++)P dir=0;dir<2;dir++)P d=1;d<N;d++){qz m;V5=Ka(dir==0){Jv=a+xs;Xw=Uw+d-1 U0{Uw=a;Xw=a+xs-1;D=a-d C D<0||Xw>=N||Uw>Xw)Yv ji(X0 X jk(Vf,1)>V7&&jj(X0){xl(X0;vf=Yx}Xj Hj)Yv Vz T fs=N,lp=-1;We:xw[Va]])fs=Z fs,Xv)F u:z2[Va]])lp=K lp,Wb);u9[i]=fs;wz[i]=lp;}Yy+2<N&&Zs<qi;++a T x=U[a],cMax=Z{Wf,hi[x],u9[a]-1})F c=a+2;c<=cMax;++c T y=Kb]X lo[y]>a||wz[c]>=a)H qz m{};V5=1;Jv=-1;Xw=c;uw(X0 X jk(Vf,1)>V7&&k6(X0){xl(X0;vf=Yx Yv}}}}Vm}Y1 x5(qd&jc,Uy&x7){qd jd;jd.jh(x7);O d6=jc.qp>B?jd.qp<jc.qp:jd.qp<=B&&jd.h7()>jc.h7()+V7;if(d6&&q4(x7)){jc=Jc(jd);qn(jc);}Js w0(Zw,X5,S q9,S q2,Y kx){Zq c9{G>vg,w1;Zh<ll>x3{0};}xr[2];G>ga(N,-1),jt(N,0)R zi=0;Vo ng=1+Y4(6)F k=q9;k<q2;T ks=Z q2,k+1+Y4(ng))Zi;k<ks;++k J8=Y3;c9&c=xr[zi];ga[v]=zi;c.vg.W5;jt[v]=S(c.vg Z5);c.x3.Zk c.x3.Wu()+U7);}zi^=1 C Qm.Xa)Q;P d=0;d<2;++d)We:xr[d].vg T yy=0;U2 Uz ga[u]==1-d)yy=K yy,jt[u]);xr[d].w1.Zk yy);}Vo n0=Kl Z5,n1=Qm Z5
,uj=2*(n1+1);Xu q5=-1e100;J9>dp((n0+1)*uj,q5);Zh<Zn char>z8(dp Z5,0);Vo zk=Xy(q9-1),u2=Xy(q2);Xu m0=Wl;J et=Yf u,Um m0*sv(U8-Xz(U8;};dp[0]=dp[1]=0;Yh<=n0;++i)Yr<=n1;++j T x4=i*uj+2*j,k=q9+i+j;if(dp[x4]==q5&&dp[x4+1]==q5 Xc prev0=i?Kl[i-1]:zk,prev1=j?Qm[j-1]:zk;ll y4=L0+Z3[q9]+xr[0].x3[i]+xr[1].x3[j]F d=0;d<2;++d T h=d?j:i,other=d?i:j;L c9&c=xr[d]X h==S(c.vg Z5)||c.w1[h]>other Xc v=c.vg[h]X k<Vg||k>X3 Vi f0=dp[x4]+et(prev0,v),f1=dp[x4+1]+et(prev1,v)R v7=d?x4+3:x4+uj;dp[v7]=K f0,f1)-kx*Y(y4*Ul)/B;z8[v7]=f1>f0;}}S i=n0,j=n1,off=i*uj+2*j;S d=dp[off+1]+et(Qm.Wu(),u2)>dp[off]+et(Kl.Wu(),u2);G>p=U;Ys=q2-1;k>=q9;--k T kt=z8[i*uj+2*j+d];Qh=d?Qm[--j]:Kl[--i];d=kt;}x5(s,p);Js j5(Zw,X5,S qm,S eu,Y kx,Ja){Zq ew{S J7,U3,uk,m1;ll x3,qf;};Zh<ew>xq;G>wy(N)X4 T b=Hb,a+1+Y4(eu));ew u{a,b,0,N,X7,X8}F h=a;h<b;++h J8=U[h];wy[v]=xq Z5;u.uk=K u.uk,Vg-(h-a));u.m1=Z u.m1,X3-(h-a));}xq.Zk u);a=b;}Vo n=xq Z5;qm=Z qm,n);Vo t0=1<<(qm-1),x2=2*qm,jq=t0*x2;Xu q5=-1e100;G>d7(n*qm,0)F Xf=0;Xf<n;++Xf)Kk<qm&&Xf+t<n;++t){L ew&u=xq[Xf+t]F h=u.J7;h<u.U3;++h)P p:z2[U[h]]T n9=wy[p]X n9>=Xf&&n9!=Xf+t)d7[Xf*qm+t]|=1<<(n9-Xf);}}Xu xd=Wl;J9>bn(n*(4*qm+1))F a=0;a<n;++a)P b=Jr,a-2*qm);b<Z n,a+2*qm+1);++b T x=U[xq[a].U3-1],y=U[xq[b].J7];bn[a*(4*qm+1)+2*qm+b-a]=xd*sv(x,y)-Xz(x,y);}J9>dp(jq,q5),qo(jq);Zh<Zn Xo>Wu((n+1)*jq);G>ql(t0),yz(1<<qm)F m=1;m<t0;++m)ql[m]=ql[m>>1]+(m&He m=1;m<(1<<qm);++m)yz[m]=(m&1)?1+yz[m>>1]:0;dp[qm-1]Qt kn=0;kn<n;++kn I(kn&7)Qx&&Hj)Q;fill(qo.Z4,qo.Uv,q5)F m=0;m<t0;++m T Xf=kn-ql[m]X Xf<0||Xf>=n Xc j6=m<<Wy(n-Xf<qm&&(j6>>(n-Xf))Xc qy=xq[Xf].J7;ll y4=L0+Z3[qy]F ko=j6;ko;ko&=ko-1){L J&u=xq[Xf+Vq(ko)];qy+=u.U3-u.J7;y4+=u.x3 Vt ke=((1<<Z qm,n-Xf))-1)&~j6 Zi;ke;ke&=ke-1 T t=Vq(ke),b=Xf+t X(d7[Xf*qm+t]&~j6)||qy<xq[b].uk||qy>xq[b].m1 Xc w2=j6|(1<<t),kl=yz[w2],v7=(w2>>(kl+1))*x2+qm+t-kl;Y qg=q5;S kk Qt z=0;z<x2;++z Ug v1=dp[m*x2+z]X v1==q5)H Yo=Xf+z-qm;if(a>=0)v1+=bn[a*(4*qm+1)+2*qm+b-a]X v1>qg){qg=v1;kk=m*x2+z;}Xj qg==q5)H qg-=kx*Y(y4*xq[b].qf)/B;if(qg>qo[v7]){qo[v7]=qg;Wu[(kn+1)*jq+v7]=kk;}}}dp.V4(qo)Vt z=max_element(dp.Z4,dp.Z4+x2)-dp.Z4 X dp[z]==q5)Q;G>p(N)R U3=N;P kn=n;kn>0;--kn T Xf=kn-ql[z/x2],n9=Xf+z%x2-qm;L J&u=xq[n9];U3-=u.U3-u.J7 Jb(Qe+u.J7,Qe+u.U3,p.Z4+U3);z=Wu[kn*jq+z];}x5(s,p);Js w3(Zw I N>18||Vr<=B)Q;Vo J5=1<<N;Zh<ll>y4(J5,L0),qg(J5,B+1);Zh<Zn char>z8(J5);G>yy(N,0)Qi)P p:z2[v])yy[v]|=1<<p;qg[0]Qt zx=0;zx<J5;++zx I zx)y4[zx]=y4[zx&(zx-1)]+hh[Vq(zx)]X qg[zx]>B Xc qy=K9(zx)F q9=(J5-1)^zx;q9;q9&=q9-1 J8=Vq(q9)X(yy[v]&~zx)||qy<Vg||qy>X3)H ll qp=qg[zx]+y4[zx]*Ul+U7*t5[v]R v7=zx|(1<<v)X qp<qg[v7]){qg[v7]=qp;z8[v7]=v;}}Xj qg.Wu()<=B){G>p(N)R zx=J5-1;Ys=Wf;k>=0;--k){Qh=z8[zx];zx^=1<<Qh;}s.jh(p);Vm}}CW Wo w4(Zw,Ja){G>x7(N),yy(N)Qi)U2)yy[v]|=1<<u;Zn ex=0;O y2=Zm J e8=[&](J&&self,W9,S zx,ll y4,ll qp,Y g,Y e)->Zy{if((++ex&4095)Qx&&Hj)y2=Yx if(y2||qp>B)Q;if(k==N Ug f=w7(g)-Y(qp)/B-.002*e;if(f>xz){s.jh(x7);Vm}Q;}Vw Uz!(zx&(1<<v))&&X3<k)Q;Vw I(zx&(1<<v))||(yy[v]&~zx)||Vg>k Xc zh=k?x7[Hl:-1;x7[k]=v;self(self,k+1,zx|(1<<v),y4+U7,qp+Ul*y4+t5[v]*U7,g+sv(Kv,e+rv(Kv);}};e8(e8,0,0,L0,0,0,0)Wv!y2;Js us(Zw,Ja I N<=10||Hj)Q;Zh<G>>hk(N+1);Zh<ll>t1(N+1,L0)R ey=0;Ye<=Qj){Vw I X3<k)t1[k]+=U7;Xn Vg<k&&X3>=k)hk[k].W5;}ey=K ey,V2 hk[k]Z5)X ey>20)Q;}Zh<G>>ul(N+1,G>(N,-1));Ye<=Qj)P Ql<V2 hk[k]Z5;++b)ul[k][hk[k][b]]=b;J w5=[&]Qy xd,Y qf)->G>{Zq St{Zj zx;Xe zh;Y v1;S z8;};Zh<Zh<pair<Xe,Xe>>>v2
(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,.0,-1});Y8 d8=1<<20,m2=24000;Zh<Zp>d9(d8,Qb);G>ez(d8,-1),pe;pe.reserve(16384);Ye<Qj I(k&7)Qx&&Hj)Q{}R v3=0,kf=-1;G>elig;Vw)if(Vg<=k&&X3>=k){elig.W5 X X3==k I ul[k][v]>=0)v3|=1<<ul[k][v];Yn kf=v;}}S szK=V2 hk[k]Z5,t2[22]F Ql<szK;++b)t2[b]=ul[Ub[hk[k][b]];Zq EI{S v,ob,nb;Zj cl;};Zh<EI>einf;We:elig){O blk=Zm Zj cl=0;U2 I Ud<k Xc bu=ul[k][u]X bu>=0)cl|=1u<<bu;Yn{blk=Yx Yv}Xj!blk)einf.Zk{v,ul[k][v],ul[Ub[v],cl});}J&curL=lay[k&1]Qz&vh=lay[!(k&1)];vh.clear()F qy:pe){d9[qy]=Qb;ez[qy]=-1;}pe.clear()F si=0;si<V2 curL Z5;++si){L St&st=curL[si];Zj gb=W4 v3&~st.zx;S gc=K9(gb)+(kf>=0?1:0)X gc>1)H ll y4=t1[k];Zj mm=st.zx,proj=0;Yu mm T b=Vq(mm);mm&=mm-1;y4+=hh[hk[k][b]]R nb=t2[b]X nb>=0)proj|=1u<<nb;}for(L J&ei:einf J8=ei.v;if(ei.ob>=0&&((st.zx>>ei.ob)&1u)Wh gc==1 I kf>=0 I v!=kf)H}Xn ei.ob<0||!((gb>>ei.ob)&1u))H Xj(ei.cl&~st.zx)!=0)H Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)V lk=st.zh>=0?(xd*sv(st.Kv-Xz(st.Kv):.0;Y nv=st.v1+lk-qf*Y(y4*Ul+U7*t5[v])*q1;Zp z6=((Zp)nm<<10)|(Zp)(v+1)R h=U5 z6*Jz)>>(64-20));Yu d9[h]!=Qb&&d9[h]!=z6)h=(h+1)&(d8-1)X d9[h]==Qb){d9[h]=z6;ez[h]=V2 vh Z5;pe.Zk h);vh.Zk{nm,(Xe)v,nv,si})U0{S ix=ez[h]X nv>vh[ix].v1){vh[ix].v1=nv;vh[ix].z8=si;}}}Xj vh.Xa)Q{}X vh Z5>m2){Ue(vh.Z4,vh.Z4+m2,vh.Uv,[](L St&a,L St&b)Jo a.v1>b.v1;});vh.V3(m2);}v2[Ub.reserve(vh Z5)Zi J&v:vh)v2[Ub.emplace_back(v.zh,v.z8);}J&fin=lay[N&1]X fin.Xa)Q{}R bi Qt i=1;i<V2 fin Z5;++i)if(fin[i].v1>fin[bi].v1)bi=i;G>ord(N)R ci=bi;Ys=N;k>=1;--k){ord[Hl=v2[k][ci].Vj;ci=v2[k][ci].Xd;Ha ord;}V qf=1.;P it=0;it<5&&Zs<qi;++it Ug xd=1./K 1.,vi+(U9?s.hg:xy.hg))Qz p=w5(xd,qf)X p.Xa)Yv ll c=z3(p)V nd=xz;x5(s,p)X c>B)qf=Z 1e6,qf*2.5+.5);Xn qf>1.)qf=K 1.,.5*(1.+qf));Xn it>=1&&fabs(xz-nd)<V7)Yv}}S main(){T_START=CK::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xu TL=atof(envs("ROUTE_TL","4.75"));RNG qv(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);nk();N Wz;L0=zt();B=zt();Qv.V3(N);hh.V3(N);js.V3(N);t5.V3(N);vi=0;Xr){Qv[i]=fh();hh[i]=zt();js[i]=zt();t5[i]=zt();vi+=Qv[i];pf+=js[i]*L0+hh[i]*t5[i];}SR.assign(Zt)N*N,0)Jy[i]=Z ut(),100000u)Jy[i]|=Z ut(),1000u)<<17;S hl Wz;xw.Uh,{});z2.Uh,{})F e=0;e<hl;e++Vl Wz-1,v Wz-1;xw[u].W5;z2[v].Zk u);}lo.V3(N);hi.V3(N);Xr){lo[i]Wz-1;hi[i]Wz-1;}h3=vi+100.*(Wf);q1=1./Qy)B;vj();Xr)fi[i]={S(hh Qu,Jf}V t3=0;Yy<N;a++Ug m Qt Ql<N;b++)m=K m,sv(Ux);t3+=m;}ps=K 1.,vi+.7*t3);rb=.15;mh();kr(1./ps);xn();Kz>kh;G>e0=kp([](S,Um zp(v);}Q8 e0.Xa||!q4(e0)){Vd none(N,0);e0.clear();np(none,0,&e0);}Hk"edf",e0}Q8 N>1)Hk"sidney",je(y7(Z Kt.14,Zs+.55)))}Q8 N>1)Hk"nn",kp([](S zh,Um zh<0?1e-9*zp(v):fn(Kv;})})V jg=Ka(N>1&&N<=600)Hk"cc",je(pw(jg))}Q8 N>10)mc(kh,qv,Kt.13);qd k5;O e1=Zm Y ya=-Ya;ll xh=numeric_limits<ll>::K)Zi J&[name,p]:kh I!q4(p))H ll c=z3(p)V f=w9(p);O e2=!e1||(c<=B&&(xh>B||f>ya))||(c>B&&xh>B&&c<xh)X e2){k5.jh(p);e1=Yx ya=f;xh=c;}Xj!e1 I!q4(e0))Q 1;k5.jh(e0);}qn(k5);O exact=N<=10&&w4(k5,Kt.8)X N>=2&&!exact){w3(k5);us(k5,Z Kt.25,Zs+.45)Q8 k5.qp>B){j5(k5,qv,7,1,1e10,Kt.2)F k7=0;k7<8&&k5.qp>B&&Zs<Kt.18;++k7)w0(k5,qv,0,N,1e6)F t4=0;k5.qp>B&&Zs<Kt.96;++t4){qd zz=k5;if(t4%3==1){L J&p=kh[Y4(kh Z5)].Xd;if(q4(p))zz.jh(p);}wj(zz,qv,Z Kt.96,Zs+Kt.065)Q8 zz.qp<k5.qp)k5=Jc(zz)X k5.qp>B)j5(k5,qv,7,1+Y4(5),1e10,Kt.96);}}qn(k5);{S um=0;Vz)um+=hi[i]-lo[i];xm.jv=um>.26*N*N&&hl<2*N;Y ue=N>=150&&um>.22*N*N&&hl<3*N?.91:.82;ej(k5,qv,Kt(N<50?.962
:ue),.7);k5=U9?k5:xy;if(N>=50&&!U9 Ug tm=Zs X Hi)wt.ts(k5,Z Kt.945,tm+Kt.05));ur()V preBF=xz;M Band w;w.tw(k5,qv,Kt.98)X Hi&&xz>preBF+V7&&Zs<Kt.990){k5=xy;wt.ts(k5,Z Kt.992,Zs+Kt.015),Jr,Hi-960));}}}qd s=U9?k5:xy;d5(s,Kt.994)X!U9&&Zs<TL){s=xy;d5(s,TL);}}Uy&un=(!U9&&q4(xy.p)&&z3(xy.p)<=B)?xy.p:k5.p;string buf Ut){buf+=to_string(un[x6?Wf-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)Wv 0;}
