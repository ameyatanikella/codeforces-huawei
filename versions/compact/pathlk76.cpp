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
#define Z return
#define Ze static
#define O continue;
#define J const
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define Zl false;
#define X ;if(
#define C unsigned
#define E auto
#define Zp uint64_t
#define Zq struct
#define Zr elapsed()
#define U s.p
#define Zt (size_t
#define K [505]
#define Zv begin()
#define Zw size_t
#define Zx qd&s
#define Zy void
#define H bool
#define Z0 i=0;i
#define Z1 u=0;u<N;u++)
#define Z2 v=0;v<N;
#define Z3 .size()
#define Z4 inline
#define Q min(
#define W Z Zl
#define G Zh<S
#define I ){S
#define Z9 numeric_limits<Y>::infinity()
#define Ya Z true;
#define Yb J Zx,J qw&m
#define Yc J Zx
#define Yd Zx,J qw&m
#define Ye P k=0;k
#define Yf P Z0<N;i++)
#define Yg (S a,S b
#define Yh P Z0
#define Yi s.PO
#define Yj [&](S
#define Yk S a=m.a,b=m.b,c
#define Yl else
#define Ym s.PP
#define T ){if(
#define R ;S
#define Yp S a
#define Yq s.qy
#define L ;P
#define Ys P k
#define Yt 524287)
#define Yu while(
#define Yv P j=0;j
#define Yw true;
#define Yx sizeof(S)
#define Yy break;
#define Yz a=m.a,b=m.b,c
#define Y0 P a=0;a
#define F max(
#define Y2 Yu IN[IP]>='0'&&IN[IP]<='9'
#define Y3 Ze Zy
#define Y4 Ze Z4
#define Y5 U[k]
#define Y6 front
#define Y7 qv.qh
#define Y8 Y qf,Y qa
#define Y9 constexpr S
#define Xa __builtin_ctzll
#define Xb empty()
#define M }if(
#define Xd )O S
#define Xe second
#define Xf int16_t
#define V ;Y
#define Xh Yl if(
#define Xi IN[IP]
#define Xj clamp(
#define Xk Ze S
#define Xl s.qn
#define Xm &65535
#define Xn P Z2 v++
#define Xo ;}Ze
#define Xp 131071)
#define Xq .001
#define Xr Ze Y
#define Xs J Y
#define Xt s.at
#define Xu u][v]
#define Xv m.c
#define Xw short
#define Xx .002*rv
#define Xy Yq[v]
#define Xz s,m)
#define X0 >>17)
#define D m.a
#define X2 hi[v]
#define X3 RNG&qv
#define X4 .000002
#define X5 )J{Z
#define X6 U[i
#define X7 qv.qm()
#define X8 copy_n
#define X9 r.qh
#define Va qj.qk
#define Vb Zh<char>
#define Vc Xq+38*Q.01,Xl)
#define Vd qs+=m.dC;s.Gi+=m.uo
#define Ve end()
#define Vf s,m
#define Vg lo[v]
#define Vh Zx,qc&w
#define Vi x=U[a],y=U
#define Vj L a=0;a<N;
#define Vk first
#define Vl (IN[IP++]-'0')
#define Vm ql(s);
#define Vn s.Ei+=m.up;s.kp();
#define Vo ++I
#define Vp J S
#define Vq Yi[b]-Yi[a]
#define Vr fill_n
#define Vs __builtin_ctz
#define Vt I u
#define Vu Ym[b]-Ym[a]
#define Vv )O Y
#define Vw P Z2++v
#define Vx U.data()
#define Vy Yj i,S j
#define Vz Yh<N;++i
#define V0 qj.qm[u]
#define V1 (S)
#define V2 resize
#define V3 swap
#define V4 ;}S
#define V5 m.xz
#define V6 >>19)
#define V7 1e-12
#define V8 Y4 H
#define V9 k+1]
#define Ua zt)reverse(v.Zv,v.Ve)
#define Ub memcpy(
#define Uc ){Y
#define Ud hi[u]
#define Ue nth_element
#define Uf assign(N
#define Ug Xv+1
#define Uh s.qs
#define Ui qc::qt
#define Uj qf,qa
#define Uk jr[v]
#define Ul S v){Z
#define Um i][j]
#define Un y6,q7,ue
#define Uo reverse
#define Up 1ULL<<
#define Uq >>32)
#define Ur memmove(p
#define Us v:xx[u]
#define Ut Yh<N;i Vo
#define Uu )if(
#define Uv m.dC
#define Uw m.b
#define Ux J G>
#define Uy a,b)
#define Uz Ys=a;k<b;k
#define U0 ;}Yl
#define U1 S((
#define U2 ;k++)
#define U3 r.qm()
#define U4 P u:z4[v]
#define U5 lo[u]
#define U6 hg[v]
#define U7 u,v)
#define U8 xm.p.Xb
#define U9 Vh,RNG&r,Y zp,Y8
#define Wa U[g-1],v=U[g]R
#define Wb ;i Vo
#define Wc qv.nj()
#define Wd Yg){Z(a<0||b<0)?
#define We P v
#define Wf N-1
#define Wg 0;Y
#define Wh Yg){Z
#define Wi )O if(
#define Wj a<0||b
#define Wk s,qv,m
#define Wl s.zu(D,Xv);
#define Wm 1./F 1.,vj+s.hf)
#define Wn x=U[p1],y=U[p2
#define Wo P Z1
#define Wp W S
#define Wq Xq*Xl
#define Wr J Zj hk=0x1FFFFu;m.uo=U1 n1&hk
#define Ws back
#define Wt S k
#define Wu m.uo
#define Wv m.up
#define Ww Yq[u]
#define Wx =V1 zs()
#define Wy Xn)if(y5[v]
#define Wz jj(Vf,1,qf)
#define W0 y==x||y==x+1)W
#define W1 Uj,zd-1)){vy.tr
#define W2 ;Z
#define W3 ;M
#define W4 (Zj)
#define W5 Zk v)
#define W6 ;}Zy
#define W7 K K
#define W8 >>16
#define W9 ~0ULL
#define Qa template<class
#define Qb ){E
#define Qc U.Zv
#define Qd w.qp
#define Qe q8&&qe
#define Qf jw.q0
#define Qg p[k]
#define Qh L Z2++v
#define Qi N;++k
#define Qj pair<S,S
#define Qk b=0;b
#define Ql xr[1].vg
#define Qm I p1=D,p2=Xv
#define Qn sv(Uy*Xl-Xx(Uy
#define Qo I Yz=m.j,d=Ug
#define Qp Yq[yg[X9(x8)]]
#define Qq ;Wv=U1 n1 X0+(n2 X0+(n3 X0
#define Qr Wv+=U1 t X0+(z X0)-U1 l X0
#define Qs i+1
#define Qt =0;P
#define Qu [i])
#define Qw F 0.,yq.z6-wz)-vr-1.e-12
#define Qx zm*.075*.25*q7*pow(2./.075
#define Qy )X
#define Qz ==0
#define Q0 (Y
#define Q1 ;E
#define Q2 1;if
#define Q3 w.q0
#define Q4 X6-1]
#define Q5 ]X v<0)W
#define Q6 Yc,RNG&r,qw&m
#define Q7 v=0;Y2)v=v*10
#define Q8 Zi Zw Z0<q Z3;i++)for(E
#define Q9 qw m X!j9(Wk)Vv d=jj(Vf
#define Ja T0*pow(Tend/T0,q4)*exp(y6
#define Jb Ze G
#define Jc Y4 Y
#define Jd Y qi
#define Je ;copy
#define Jf S(jr Qu,Xf(lo Qu,Xf(hi Qu
#define Jg std::move
#define Jh qb[Xu
#define Ji p+x,Yx*y)
#define Jj ;Zj e=qb[x][y
#define Jk -U1 o1 X0+(o2 X0+(o3 X0
#define Jl Uw-D,y=Ug-Uw,t K X x
#define Jm x9>=0?x9:p9[X7&4095]/zp
#define Jn sizeof
#define Jo ;}Y
#define Jp }CW Y3
#define Jq };Zq
#define Jr Q 1.,
#define Js D=a;Uw
#define Jt Zi Zw Z0<Zt)N*N;i++)SR
#define Ju 0x9e3779b97f4a7c15ULL
#define Jv end
#define Jw -Yi
#define Jx w.zj(m)
#define Jy SR[Zt)a*N+b]
#define Jz Yb I Yz=Xv,gn=b-a,go
#define J0 Wu+=U1 t&Xp+(z&Xp)-U1
#define J1 size
#define J2 __builtin_popcountll
#define J3 begin
#define J4 Ze H
#define J5 -Ym
#define J6 F 0
#define J7 Zh<Y
#define J8 0;if
#define J9 U[c
#define Ka Yc,X3
#define Kb qf=1.
#define Kc Yt-S
#define Kd V6-S
#define Ke qf*q6
#define Kf -1;Y
#define Kg jr[u]
#define Kh 1]:N
#define Ki (b-a)
#define Kj P t=0;t
#define Kk X!Q3)Vm Ya
#define Kl xr[0].vg
#define Km w[Zt)a*n
#define Kn X4*v.e+v.cb
#define Ko w=0;w<he;w++
#define Kp u=0;u<N;++u
#define Kq t,Yx*x)U0{Ub t,Ji;Ur
#define Kr 56&15)<yf&&na)u=ju[(
#define Ks TL*
#define Kt zb,v)
#define Ku &&Va>=4
#define Kv =Xt(Qs)
#define Kw [t-1]
#define Kx (zh&8191)Qz
#define Ky Zh<pair<string,G>>
#define Kz pb[x]+vm[y]
#define K0 ++k6){Vz Uc qg=-1e6
#define K1 ;Wl s.Vd;Vn w.jk(Vf
#define K2 Q0)Gi*Xq;h9=Q0)Ei*Xq
#define K3 U1 o1&hk)+(o2&hk)+(o3
#define K4 {Ub t,p,Yx*x);Ur,Ji
#define K5 W V5=2;Js=b;Xv=d-1
#define K6 ;J0 l&Xp+(h&Xp);Qr+
#define K7 Vx+D,x=Jl<y)K4;Ub p
#define K8 __builtin_popcount
#define K9 }Z
#define Ha S u
#define Hb X6]
#define Hc e.to
#define Hd 0;S
#define He 1)L
#define Hf U[a
#define Hg b-1
#define Hh ]+qb
#define Hi i,j
#define Hj ww.n
#define Hk Zr>=qi
#define Hl kh.Zk{
#define Hm array<ll,3
#define Hn Yh<x.n
#define Ho v2(s,w
#define Hp k9.jz(s)
#define Hq x5(s);ks(s
#define Hr (k<64?a:b)
#define Hs i=Wf;i>=0;i--Vt=y8
#define Ht Uh+Uv,s.Gi+Wu,s.Ei
#define Hu k++T!(k&3)&&Zr>kt
#define Hv g[q[i]]Uu e.fh>V7&&
#define Hw [i]-pb[j]:qx[Um-vm
#define Hx ;Zj l=sr(x,v),h=sr
#define Hy ,z=sr(y,v)K6(h X0)
#define Hz ((v>=B0)-(u>=B0)))
#define H0 va(B0-1,B0);vz(a-1
#define H1 s);xl();f4(qe);z7(
Zq RNG{Zp s;explicit RNG(Zp x):s(x?x:88172645463325252ULL){}Zp qm(){s^=s<<13;s^=s>>7;s^=s<<17;Z s Jo nj(){Z(qm()>>11)*(1./9007199254740992.)V4 qh(S n){Z V1(((qm()Uq*(Zp)W4 n)Uq;}};Ze J char*envs(J char*k,J char*d){J char*v=getenv(k)W2 v?v:d Xo Vb IN;Ze Zw IP=0;Y3 nk(){IN.V2(1<<22);Zw xs=0 Zi;;T xs==IN Z3)IN.V2(IN Z3*2);Zw r=fread(IN.data()+xs,1,IN Z3-xs,stdin)X r==0)Yy xs+=r;}IN.V2(xs);IN.Zk 0);}Y3 mb(){Yu Xi&&(Xi==' '||Xi=='\n'||Xi=='\r'||Xi=='\t'||Xi=='\v'||Xi=='\f'))IP++Xo ll zs(){mb();ll Q7+Vl;Z v Xo Zj uu(){mb();Zj Q7+W4 Vl;v*=1000;if(Xi=='.'){IP++;Zj zm=100;Y2){v+=zm*W4 Vl;zm/=10;}K9 v Xo Y fj(){mb()V Q7+Vl X Xi=='.'){IP++V f=.1;Y2){v+=Vl*f;f*=.1;}K9 v;}Xk N;Ze ll L0,B;Ze J7>Qv;Ze Zh<ll>hg,jr,t9;Ze Zh<Zj>SR;Ze Zh<G>>xx,z4;Jb>lo,hi;Xr vj,h2;Y4 Zj sr Wd 0u:Jy;}Jc sv Wd.0:Q0)(Jy&0x1FFFFu)*Xq;}Jc rv Wd.0:Q0)(Jy X0*Xq;}Jc mc(Y hf){Z h2==0?.0:log(F vj+hf,V7))Xo Y q6=1.;Jc uv(Y hf,Y qn,Y dG T h2==0)Z.0;if(qn>1.||vj+hf+dG<1.)Z mc(hf+dG)-mc(hf)V x=dG*qn;if(x>=.05||x<=-.05)Z mc(hf+dG)-mc(hf)W2 x*(1.-x*(.5-x*(1./3.-x*.25)));}Jc md(Y z Uc zc=z>-20.?z:-20.;zc=zc<.0?zc:.0;int32_t kn=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Ub&r,&kn,Jn r)V v=z>-20.?Q0)r:.0;Z z>=.0?1.:v Xo H zt;Ze ll pg;Ze ll z5(Ux&p){ll y7=0,c=pg;P a:p){c+=jr[a]*y7;y7+=hg[a];K9 c;}Y3 m8(Ux&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N U2{Zj v=SR[Zt)Qg*N+p[V9];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y3 gf(Ux&p,Y&hf,Y&h9){ll Gi,Ei;m8(p,Gi,Ei);hf=K2 Xo Y me(Ux&p Uc hf,h9;gf(p,hf,h9)W2 mc(hf)-Q0)z5(p)/Q0)B-.002*h9 Xo H q3(Ux&p T(S)p Z3!=N)W G>qy(N,-1);Ye<N;k++T Qg<0||Qg>=N||qy[Qg]!=-1)W qy[Qg]=k;}Wo{if(qy[u]<U5||qy[u]>Ud)W P Us Uu qy[u]>=qy[v])W}Ya}Zq Data{S o,p;Xf e,l;};Ze Data fk K;Jb>y8;Xk ph=0;Ze Zh<Zp>pj,v9;V8 fl Wh(pj[Zt)a*ph+(b>>6)]>>(b&63))&1ULL;}V8 fm Yg){J Zp*da=&v9[Zt)a*ph],*ab=&pj[Zt)b*ph]L w=0;w<ph;++w)if(da[w]&ab[w])Ya W}V8 pk Wh a!=b&&!fl(Uy&&F lo[a]+1,lo[b])<=Q hi[a]+1,hi[b])&&!fm(Uy;Jp vk(){G>pl(N,0)L Z1 P Us)pl[v]++;y8.clear();G>st;Wo if(!pl[u])st.Zk u);Yu!st.Xb Vt=st.Ws();st.pop_back();y8.Zk u)L Us Uu--pl[v]Qz)st.W5 V4 he=(N+63)/64;ph=he;Zh<Zp>fn(Zt)N*he,0),e9(Zt)N*he,0)L Hs[i]L Us){fn[Zt)u*he+v/64]|=Up(v%64)L Ko)fn[Zt)u*he+w]|=fn[Zt)v*he+w];}}Ut v=y8[i]L u:z4[v]){e9[Zt)v*he+u/64]|=Up(u%64)L Ko)e9[Zt)v*he+w]|=e9[Zt)u*he+w];}}pj=e9;v9=fn;E m9=[&](J Zh<Zp>&bs,Ha){G>un;P Ko){Zp x=bs[Zt)u*he+w];Yu x I b=Xa(x);un.Zk w*64+b);x&=x-1;}K9 un;}L round=0;round<4;round++){H ky=Zl P Hs[i];G>d=m9(fn,u)X d.Xb)O G>hs;We:d)hs.Zk X2);sort(hs.Zv,hs.Ve)R qg=Ud Zi Zw k=0;k<hs Z3 U2 qg=Q qg,hs[k]-V1(k+1)Qy qg<Ud){Ud=qg;ky=Yw}}Ut v=y8[i];G>a=m9(e9,v)X a.Xb)O G>ls;P u:a)ls.Zk U5);sort(ls.rbegin(),ls.rend())R qg=Vg Zi Zw k=0;k<ls Z3 U2 qg=F qg,ls[k]+V1(k+1)Qy qg>Vg){Vg=qg;ky=Yw}M!ky)Yy}}J4 np(J Vb&pn,S za,G>*un=nullptr){G>pl(N,0)L Z1 if(!pn[u])P Us)pl[v]++;Zh<G>>mf(N+1);priority_queue<Qj>,Zh<Qj>>,greater<Qj>>>y9;E ta=Yj v,Wt T Vg<=k)y9.push({X2,v});Yl mf[Vg].W5;}L Z1 if(!pn[u]&&pl[u]Qz)ta(u,za)L k=za;k<N U2{We:mf[k])y9.push({X2,v});mf[k].clear(Qy y9.Xb)W E[h,v]=y9.top();y9.pop(Qy h<k)W if(un)un->W5 L w:xx[v]Uu--pl[w]Qz)ta(w,k+1);}Ya}Qa fo,class gg>Jb>kz(fo pr,gg gh){G>ps(N),e5(N),x7;Vb pn(N)Qh){ps[v]=z4[v]Z3;++e5[X2];}Ye<Qi I qk=0,cm=k Zi;cm<N;++cm){qk+=e5[cm]X qk>=cm-k+1)Yy}S qg=-1,zb=k?x7.Ws():Kf qu=-Z9 Qh T pn[v]||ps[v]||Vg>k||X2>cm||X2<k Vv x=pr(Kt X x>qu){qg=v;qu=x;}M qg<0)Z{};x7.Zk qg);pn[qg]=1;--e5[hi[qg]]L v:xx[qg])--ps[v];
gh(qg);K9 x7 Xo G>ko(J function<Y(S,S)>&pr){Z kz(pr,[]V1{})Xo G>jd(Ux&nq){G>xt(N);Ye<N U2 xt[nq[k]]=k;Z ko(Yj,Ul-Q0)xt[v];})Xo Y pt=1.;Jc fp Wh sv(Uy-.002*pt*rv(Uy Xo Y zo(Ul U6==0?1e18:Q0)Uk/Q0)U6;}Zq cn{Zq h9{S to;Y fh;S ye;};Zh<Zh<h9>>g;G>ne,it;explicit cn(S n):g(n),ne(n),it(n){}Zy k2 Yg,Y c){g[a].Zk{b,c,V1 g[b]Z3});g[b].Zk{a,0,V1 g[a]Z3-1});}H bfs(S s,S t){fill(ne.Zv,ne.Ve,-1);ne[s]=0;G>q{s}Q8&e:Hv ne[Hc]<0){ne[Hc]=ne[q[i]]+1;q.Zk Hc);K9 ne[t]>=0 Jo ra(S v,S t,Y f T v==t)Z f;P&i=it[v];i<V1 g[v]Z3;i++){h9&e=g[v][i]X e.fh>V7&&ne[Hc]==ne[v]+1 Uc d=ra(Hc,t,Q f,e.fh)Qy d>V7){e.fh-=d;g[Hc][e.ye].fh+=d;Z d;}}K9 0 Jo v4(S s,S t Uc f=0;Yu bfs(s,t)){fill(it.Zv,it.Ve,0);Yu Y d=ra(s,t,1e300))f+=d;K9 f;}Vb mg(S s){Vb pw(g Z3,0);G>q{s};pw[s]=1 Q8&e:Hv!pw[Hc]){pw[Hc]=1;q.Zk Hc);K9 pw;}};Jb>vw(J Vb&tb){G>zf(N,0)L Z2 v++Uu tb[v])U4 Uu tb[u])zf[v]++;priority_queue<pair<Y,S>>pq;Xn)if(tb[v]&&!zf[v])pq.push({zo(v),-v});G>un;Yu!pq.Xb I v=-pq.top().Xe;pq.pop();un.W5 L w:xx[v]Uu tb[w]&&--zf[w]Qz)pq.push({zo(w),-w});K9 un;}CW Jb>wb(Jd){Vb y5(N,1)R k3=N;G>un;Yu k3>0&&Zr<qi){G>td;Wy){H ok=Yw U4 Uu y5[u]){ok=Zl Yy}if(ok)td.W5 V4 wc=-1;We:td)if(U6==0){wc=v;Yy}if(wc>=0){un.Zk wc);y5[wc]=0;k3--;O}S te=td[0]L v:td)if(zo(v)>zo(te))te=v;Vb A(N,0);A[te]=1;Y vl=zo(te),zm=1;Wy)zm+=Uk+vl*U6 L rb=0;rb<40;rb Vo s=N,t=N+1;cn d(N+2)V qy=0;Wy Uc w=Uk-vl*U6 X w>0){d.k2(s,v,w);qy+=w;}Xh w<0)d.k2(v,t,-w)L u:z4[v]Uu y5[u])d.k2(v,u,1e300)Jo f=d.v4(s,t)X qy-f<=1e-9*zm)Yy Vb zg=d.mg(s),hj(N,0)V sp=0,so=Hd gi=0;Wy&&zg[v]){hj[v]=1;sp+=Uk;so+=U6;gi++W3!gi||so<=0)Yy Y nl=sp/so;if(nl<=vl*(1+V7))Yy vl=nl;A=hj;}G>part=vw(A)L v:part){un.W5;y5[v]=0;k3--;}M k3>0)We:vw(y5))un.W5 W2 un;Jp mh(Ky>&kh,X3,Jd){Zh<ll>wd(N*N),tf(N)L Kp)Vw){ll uw=F 0LL,U6*Kg-hg[u]*Uk);wd[u*N+v]=uw;tf[v]+=uw;}Xs gj[]={1,4,.3,12,2,.75,.1,30,1.5,6,.5,1000}Zi Y qf:gj T Zr>qi)Yy E je=tf;E qu=Yj zb,Ul fp(Kt/pt-qf*Y(je[v])/B+.04*Wc/N;}Q1 gk=Yj u){Vw)je[v]-=wd[u*N+v];}Q1 x7=kz(qu,gk)X q3(x7))Hl"joint",Jg(x7)});}}Jb>mi(J J7>&w,S n,Y sign){Xs INF=Z9;J7>u(n+1,0),v(n+1,0),mj(n+1);G>p(n+1,0),fa(n+1,0);Vb fr(n+He i=1;i<=n;i++){p[0]=i;S j0=0;fill(mj.Zv,mj.Ve,INF);fill(fr.Zv,fr.Ve,0);do{fr[j0]=1;S i0=p[j0],j1=Wg zq=INF;Xs*ki=&w[Zt)(i0-1)*n]L j=1;j<=n;j++Uu!fr[j]Uc k4=sign*ki[j-1]-u[i0]-v[j]X k4<mj[j]){mj[j]=k4;fa[j]=j0;M mj[j]<zq){zq=mj[j];j1=j;}}Yv<=n;j++Uu fr[j]){u[p[j]]+=zq;v[j]-=zq U0 mj[j]-=zq;j0=j1;}Yu p[j0]!=0);do{S j1=fa[j0];p[j0]=p[j1];j0=j1;}Yu j0);K9 p;}CW Jb>pz(Y&jf I n=N+1;Xs gl=-1e7;J7>w(Zt)n*n,gl)Vj a++)P Qk<N;b++T!pk(Uy)O Km+b]=fp(Uy;}Xn T Vg==0)w[Zt)N*n+v]=J8(X2==Wf)w[Zt)v*n+N]=0;}E p=mi(w,n,-1);G>ft(n)L j=1;j<=n;j++)ft[p[j]-1]=j-1;jf=0;Y0<n;a++)jf+=Km+ft[a]];G>gm(n,-1)Q1 co=[&](){fill(gm.Zv,gm.Ve,-1)R c Qt s=0;s<n;s++Uu gm[s]<0 I x=s;Yu gm[x]<0){gm[x]=c;x=ft[x];}c++;K9 c;}R rc=co();Yu rc>1 Uc qg=-Z9 R ba=-1,bb=-1;Y0<n;a++Uc wa=Km+ft[a]]L b=a+1;b<n;b++Uu gm[a]!=gm[b]Uc g=Km+ft[b]]+w[Zt)b*n+ft[a]]-wa-w[Zt)b*n+ft[b]]X g>qg){qg=g;ba=a;bb=b;}}}V3(ft[ba],ft[bb]);rc=co();}G>fb;P x=ft[N];x!=N;x=ft[x])fb.Zk x)W2 fb;}HX Zq qd{G>p,qy;Zh<ll>PO,PP;ll qs=0,Gi=0,Ei=Wg hf=0,h9=0,qn=1.;Zy kp(){hf=K2;qn=(vj+hf>=1.)?(1./(vj+hf)):2. W6 xy(Ux&perm){p=perm;qy.Uf,0);PO.Uf+1,0);PP.Uf+1,0);zu(0,Wf);qs=z5(p);m8(p,Gi,Ei);kp()W6 zu(Yp,S c){Ys=a;k<=c U2{qy[Qg]=k;PO[V9=PO[k]+hg[Qg];PP[V9=PP[k]+jr[Qg];}}Y h7(X5 mc(hf)-Q0)qs*q6-.002*h9 V4 at(Wt X5(k<0||k>=N)?-1:Qg;}Jq
qw{S xz=0,a=0,b=0,c=0,uo=0,up=0,j=0;ll dC=0;};Y4 Zy jg(Yc,qw&m I Yz=Xv;S pa=Xt(a-1),x1=Hf],xb=U[Hg],y1=U[b],yc=J9],nc=Xt(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wr)+(n2&hk)+(n3&hk))-K3&hk))Qq)Jk);ll OA=Vq,PA=Vu,OB=Yi[c+1]Jw[b],PB=Ym[c+1]J5[b];Uv=OB*PA-OA*PB;}V8 qr(Jz=c-b+Q2(gn<=go){Uz++)P y:xx[Y5]I q=Yq[y]X q>=b&&q<=c)W}}Yl{Ys=b;k<=c U2 P x:z4[Y5]I q=Yq[x]X q>=a&&q<b)W}}Ya}V8 uq(Jz=c-b+1;Uz++Uu k+go>hi[Y5])W Ys=b;k<=c;k++Uu k-gn<lo[Y5])W Z qr(Xz;}Y4 Zy mk(Yd I*p=K7+y,Kq+y,p,Yx*x);Ub p,t,Yx*y);}Wl}Y4 Zy ux(Yc,qw&m Qm;S Wn],a=Xt(p1-1),b=U[p1+1],c=U[p2-1],d=Xt(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wr)+(n2&hk)+(n3&hk)+(n4&hk))-K3&hk)+(o4&hk))Qq+(n4 X0)Jk+(o4 X0);ll OM=Yi[p2]Jw[p1+1],PM=Ym[p2]J5[p1+1];Uv=(hg[y]-hg[x])*PM+hg[y]*jr[x]+OM*jr[x]-hg[x]*jr[y]-OM*jr[y];}V8 js(Yb Qm,Wn]L z:xx[x]I q=Yq[z]X q>p1&&q<=p2)W}P z:z4[y]I q=Yq[z]X q>=p1&&q<p2)W}Ya}V8 k5(Yb Qm,Wn]X hi[x]<p2||lo[y]>p1)W Z js(Xz;}Y4 Zy fc(Yd){V3(U[D],U[Xv]);Wl}Y4 S we(X3 T N<=1)Z 1;Zp r=X7;Zj hi32=W4(r Uq,lo32=W4 r;S lim=(lo32<3435973837u)?Q Wf,12):(Wf)W2 1+V1(((Zp)hi32*W4 lim)Uq Xo Zh<G>>ze;Jb>ur,jt;Xr pb K,vm K,qx W7,kj,ml,p3;Xk zd;Xr cp W7,rd;Ze ll gp W7;Xk gq K,fu K;Y3 mo(){Wo{S l=0,n=0;ll a K;Xn)if(u!=v T fl(U7||X2<=U5)++l;Xh!fl(v,u)&&Vg<Ud)a[n++]=U6*Kg-hg[u]*Uk;}sort(a,a+n);ll*p=gp[u];p[l]=0;Ye<n;++k)p[l+V9=p[l+k]+a[k]R x=gq[u]=F l,U5),y=fu[u]=Q l+n,Ud);ll kq=*min_element(p+x,p+y+He k=x;k<=y U2 Qg-=kq;}Wo Xn I l=F gq[u],gq[v]-1),r=Q fu[u],fu[v]-1)X l>r){cp[Xu=1e5;O}E f=Yj k){Z gp[u][k]+gp[v][V9;};Yu l<r I m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yl r=m;}cp[Xu=q6*f(l);}}Y3 kr(Y t){kj=.72;ml=.55;p3=.48;zd=4;P Kp)Vw)qx[Xu=pk(U7?sv(U7*t-Xx(U7-rd*cp[Xu:-1e9;P k6=0;k6<zd;K0,Xe=qg;Yv<N;++j Uc q=k6%2?qx[j]Hw[j]X q>qg)Xe=qg,qg=q;Xh q>Xe)Xe=q;M qg<-10)qg=J8(Xe<-10)Xe=qg;Y&x=k6%2?vm[i]:pb[i];x=.55*x+.45*(ml*Xe+(1-ml)*qg);}}}Y3 k7(Yc){P k6=0;k6<2;K0;Yv<N;++j T Yq[k6%2?i:j]==1+Yq[k6%2?j:i]Vv q=k6%2?qx[j]Hw[j];qg=F q,qg)W3 qg<-10 Vv&x=k6%2?vm[i]:pb[i];x=(x+qg)*.5;}}}Y3 xl(){ze.Uf,{})Vj++a Qb&ki=ze[a]L Qk<N;++b)if(pk(Uy)ki.Zk b)R qk=Q 24,S(ki Z3));partial_sort(ki.Zv,ki.Zv+qk,ki.Ve,Yj x,S y){Z qx[a][x]-kj*vm[x]>qx[a][y]-kj*vm[y];});ki.V2(qk);}ur.assign(Zt)N*24,0);jt.Uf,0)Vj++a){jt[a]=V1 ze[a]Z3 Je(ze[a].Zv,ze[a].Ve,ur.Zv+Zt)a*24);}}Zq wf{S qm K[16];C char wg K[16][16],xv K[16];Zy uy(){Yf Yv<qk;j Vo n=0;Ye<qk;k++Uu qm[i][k]>=0&&qm[i][k]!=qm[Um)wg[Um[n++]=k;xv[Um=n;}}S wh(S i,S j,C wi I n=xv[Um;Z n?wg[Um[(wi*n)>>8]:j V4 qk=0,jh=0;Zy gr(Yc){Vz)qm[Hb][jh]Kv;jh=(jh+1)&15;qk=Q qk+1,16);uy();}};Ze wf qj;Xk zv K,z2 K;Xk wj K,ju K,na;Xk re,yf;Xr rf,kk;Y3 vn(Ka T N<4)Z;Xr ev K,fv K;Yh+1<N;++i I a=Hb,b=X6+1];ev[i]=Qn R fx=0;Yv<Va;j++)fx+=qj.qm[a][j]==b;wj[a]=fx;ev[i]+=rf*(Xq+40*Xl)*fx/16.;fv[i]=ev[i];}na=0;wj[U.Ws()]=0;Yv<N;j++Uu wj[j]<re)ju[na++]=j;S rg=((Wf)*58)/100;Ue(fv,fv+rg,fv+(Wf))V thr=fv[rg]R za=0;Vz T Qs==N||ev[i]<thr||i-za+1>=16||!Y7(16)){Ys=za;k<=i;++k){zv[Y5]=i-k+1;z2[Y5]=k-za+1;}za=Qs;}}}Xk yg K,x8=0;Xr tg K;Y3 ks(Yc){Ze pair<Y,S>z6 K;S n=0;Ye+1<Qi I a=Y5,b=U[V9 V v=Qn;z6[n++]={v-F v,tg[a])-p3*vm[b],a};}x8=F 1,Q n,N/10));Ue(z6,z6+x8-1,z6+n);Yh<x8;++i)yg[i]=z6[i].Xe Xo H j9(Ka,qw&m,C qe=0){Zp r0=X7;Zj b0=W4(r0 Uq,b1=W4 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)I x=V1(((Zp)b1*W4 N)Uq,y;{Vp xb=Yq
[yg[((b1 W8)*W4 x8)W8]],msk=-V1((x8!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vp px=U[x];J Zj cs=Q qe?qe:24u,W4 jt[px]);Zp r1=X7 R yh=J8(qe Ku&&(r1 Uq<1073741824u I v=qj.qm[px][Y7(Va)Q5 y=Xy;}Xh!cs||W4(r1 Uq<687194767u)y=V1(((Zp)W4 r1*W4 N)Uq;Yl{Zj k1=1u+W4(((Zp)W4 r1*cs)Uq R ti=ur[Zt)px*24+Y7(V1 k1)];y=Yq[ti&0xFFFF];yh=ti W8;M W0 Zp r2=X7 R glim=(qe||W4(r2 Uq<2576980378u)?Q 6,N):N;S vi=1+V1(((Zp)W4 r2*W4 glim)Uq;J H lt=x<y;H sd=(r2&1ULL)!=J8(yh&&((r2>>40)&3ULL))sd=(yh==2)X qe&&((r2>>42)&7ULL)<3ULL I clen=sd?zv[U[y]]:z2[px];vi=clen V4 a1=sd?x+1:J6,x-vi+1),b1p=sd?y:x+1,c1=sd?Q Wf,y+vi-1):y-1;S b2=sd?Q x,y+vi):F y+1,x-vi+1);V5=0;D=lt?a1:y;Uw=lt?b1p:b2;Xv=lt?c1:x;jg(Xz;Ya}if(N>=3&&b1<1073741824u I p1=Y7(N),d=1+we(qv),p2=p1+d;if(p2>=N)W V5=1;D=p1;Xv=p2;Uw=-1;ux(Xz;Ya}Zj rl=W4(X7 Uq R xs=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)xs=4+Y7(5)R d=we(qv),i=Y7(N);J H fw=(X7&1ULL)!=0;V5=0;D=fw?i:i-d;Uw=fw?i+xs:i;Xv=fw?i+xs+d-1:i+xs-Q2(D<0||Uw<=D||Xv<Uw||Xv>=N)W jg(Xz;Ya}V8 four(Ka,qw&m,S qo,S wk){Zp r=X7 R x=Y7(N),y X(r&7)<2&&x8)x=Yq[yg[Y7(x8)]]R u=U[x]X(r&24)&&jt[u])y=Yq[ur[24*u+Y7(1+Y7(Q 12,jt[u])))]Xm];Xh(r&32)Ku I v=V0[Y7(Va)Q5 y=Xy U0 y=Y7(N)X W0 Yp=Q x+1,y),c=F x+1,y)R p=1+Y7(qo),q=1+Y7(qo)X(r&192)Qz)p=zv[U[y]],q=z2[u]X((r>>12)&15)<(C)wk)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U0 b=a+p,d=c+q;if(Wj>=c||d>N)K5;m.j=c;E cq=Vy I x=Xt(i-1),y=Xt(j-1),v=Xt(i),w=Xt(j)Hx(y,w),t=sr(x,w)Hy;};cq(a,c);cq(b,d);Uv=(Yi[d]Jw[b])*(Ym[c]J5[a])-(Ym[d]J5[b])*(Yi[c]Jw[a]);Ya}V8 wl(Yb Qo;Uz++)We:xx[Y5]Uu Xy>=b&&Xy<d)W Ys=c;k<d U2 We:z4[Y5]Uu Xy>=b&&Xy<c)W Ya}V8 fy(Yb Qo;Uz++Uu k+d-b>hi[Y5])W Ys=c;k<d;k++Uu k+a-c<lo[Y5])Wp v5=d-c-Ki X v5)Ys=b;k<c;k++Uu k+v5<lo[Y5]||k+v5>hi[Y5])W Z wl(Xz;}Y3 fd(Yd Qo;S wm K;E p=Vx Je(p+a,p+b,wm)Je(p+c,p+d,wm+Ki);Ur+a+(d-c),p+b,(c-b)*Yx)Je(wm,wm+Ki,p+d-Ki)Je(wm+Ki,wm+Ki+(d-c),p+a);s.zu(a,d-1);}V8 ji(Yb){Z V5==2?fy(Xz:V5==0?uq(Xz:k5(Xz;}Y4 Zy xg(Yd T V5==2)fd(Xz;Xh V5==0)mk(Xz;Yl fc(Xz;s.Vd;Vn}Jc jj(Yb,S uz,Y Kb T uz==0)Z-Q0)Uv*q6;Xs v=uv(s.hf,Xl,Q0)Wu*Xq)-qf*Q0)Uv*q6-Q0)Wv*2e-6;Z(Uh+Uv>B&&Uv>0)?-Z9:v Xo Y p4(Ka,S uz Uc mp=Hd gi Qt it=0;it<4000&&gi<600;it++){Q9,uz)X d<0&&isfinite(d)){mp+=-d;gi++;}K9 gi?(mp/gi)/.9:1e-6 Xo qd xm;Xr zw=-Z9;Y3 ql(Yc T Uh>B)Z;Y f=s.h7(Qy f>zw){zw=f;xm=s;}}Y3 wn(Zx,X3,Jd){qd p5=s;Y T0=p4(s,qv,0),h4=T0,zp=1./h4,za=Zr Zi long it=0;Uh>B;it++T(it&255)Qz Uc t=Zr X t>qi)Yy Y q4=(t-za)/F 1e-9,qi-za);h4=T0*pow(1e-4,q4);zp=1./h4;}Q9,0)X d<0&&Wc>=md(d*zp)Wi!ji(Xz)O xg(Xz X Uh<p5.qs)p5=s;}s=Jg(p5);}Zq qc{Ze Y9 qz=1000000;H zx=Zl S q0=0,qp K={},hh K,zi K;alignas(32)Xf rh[528]{},ri[528]{},qx[528]{};Zy gs(Yc){Ye<Qi I&w=zi[Y5];w=Xj w+(hh[k]?2:-1),4,20);}xy(s);Ye<Qi)qp[V9=qp[k]+hh[k];q0=qp[N];}Xk qt(S v,Wt){Z F{0,Vg-k,k-X2})W6 pc(Yc,Wt I v=Y5;rh[k]=Vg-k;ri[k]=k-X2;qx[k]=zi[v];hh[k]=qx[k]*qt(v,k)W6 xy(Yc){Ye<Qi)pc(s,k)V4 zj(J qw&m X5 q0?qp[Ug]-qp[D]:0;}using h5=Xw __attribute__((__vector_size__(16)));Qa mq>H nf(S kg,S to,S sh,S&q9,mq&x0)J{if(kg>to)Ya S i=kg;Ze J h5 id={0,1,2,3,4,5,6,7};h5 mp{},wc{}Q1 gt=[](J Xf*p){h5 v;Ub&v,p,Jn v)W2 v;}Zi;i<=to;i+=8){h5 x=gt(rh+i)-Xw(sh),y=gt(ri+i)+Xw(sh);h5 d=x>y?x:y;d=d>wc?d:wc;if(i+7>to)d&=id<=Xw(to-i);h5 kt=d>Xw(8)X __builtin_memcmp(&kt,&wc,Jn kt))W mp+=d*gt(qx+i);}q9+=mp[0]+mp[1]+mp[2]+mp[3]+mp[4]+mp[5]+mp[6]+mp[7]W2!x0(q9);}Qa mq>S zq(Yb,S jv,mq x0)J{if(zx)Z 0;J Yk=Xv;if(V5==2 I j
=m.j,d=c+1,z=-jv X!nf(a,Hg,d-b,z,x0)||!nf(j,c,a-j,z,x0)||!nf(b,j-1,d-j-b+a,z,x0))Z qz;Z z;M V5 I Vi[c],u=qt(x,c),v=qt(y,a)X F U7>8)Z qz;Z qx[a]*u+qx[c]*v-hh[a]-hh[c]V4 q9=-jv;if(ri[a]+c-b+1>8||rh[b]+b-a>8)Z qz X!nf(a,Hg,c-b+1,q9,x0)||!nf(b,c,a-b,q9,x0))Z qz;Z q9 W6 jk(Yb,S q9 T zx)Z;Vp gu=q0;q0+=q9;J Yp=D,c=Xv;if(V5==1){pc(s,a);pc(s,c)U0 Ys=a;k<=c;++k)pc(s,k)X q0){Ys=gu?a:0;k<=(gu?c:Wf);++k)qp[V9=qp[k]+hh[k]X gu&&q9)Ys=c+2;k<=N U2 qp[k]+=q9;}}};Xr rj;Ze Xs wo=.253,rk=1.29,mr=1.16;Ze Xs drop=2.4;Y3 fz(Yc,Ha I i=Ww,qk=Wg r=1./(Vc)V z6[24],zm=.002+100.*Xl;S*ki=ur.data()+24*u;We:ze[u]I j=Xy,p=Xt(j-1)V wp=sv(U7*Xl-Xx(U7,lost=sv(p,v)*Xl-Xx(p,v)R dv=Ui(v,i+(i<j)),du=Ui(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yi[j]Jw[Qs],pm=Ym[j]J5[Qs];dCv=U6*pm-Uk*om;dCu=om*Kg-pm*hg[u]U0{ll om1=Yi[Qs]Jw[j+1],pm1=Ym[Qs]J5[j+1],om2=Yi[i]Jw[j],pm2=Ym[i]J5[j];dCv=om1*Uk-pm1*U6;dCu=hg[u]*pm2-Kg*om2 Jo rm=zm*Q.5,.06*dv)+Xj.65*Y(dCv)*q6,-.5*zm,2.*zm)V rn=zm*Q.5,.06*du)+Xj.65*Y(dCu)*q6,-.5*zm,2.*zm)R ti=((rm<=rn?2:1)<<16)|v;Y tj=p<0?0:lost-pb[p]V qu=wp-rj*cp[Xu-p3*tj-(1-p3)*vm[v]*kj-Q rm,rn)-zm*(.25*abs(i-j)/N)X p>=0)qu-=kk*zm*(wj[p]/16.)X v==ze[u].Y6())qu+=.35*zm;Y z=wp*r,reg=z-(vm[v]+pb[u])*r,di=abs(Qs-j),ro=r*cp[Xu V pu=dCu*(r*q6),pv=dCv*(r*q6)V p6=Xj Q pu+.1*du,pv+.1*dv),-1.,3.)V jw=.29*Q 8.,.2*Q du,dv))-.74*Jr.2*du)-.54*Jr.2*dv)V jy=1.9*z+3.02*reg-1.16*F 0.,reg)-1.18*tj*r-1.37*Jr ro);jy+=jw-.4*Q 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==ze[u].Y6());jy-=rk*(p>=0?wj[p]/16.:0.);jy-=mr*(.39*Xj pu,-1.,3.)+.25*Xj pv,-1.,3.)-.24*Xj Q pu,pv),-1.,2.)+.71*p6+.51*Xj p6,0.,2.));qu=(1.-wo)*qu*(r*4.9)+wo*jy-drop*(Qs==j)R k=qk++;Yu k&&z6[k-1]<qu){z6[k]=z6[k-1];ki[k]=ki[k-1];--k;}z6[k]=qu;ki[k]=ti;}}Xr k8(Yc Uc mp=.0;Vw)mp+=abs(Y(U6)*Ym[N]-Y(Uk)*Yi[N])*q6;Z Xj.003*N/(mp+.1),.45,4.);}Xk yl K[32],f2[25][32];Ze Zj qb W7;Y3 f3(Ha,C sh I cs=Q sh,(C)jt[u]);Yh<32;++i I h=f2[cs][i];yl[u][i]=cs?ur[u*24+h]:u;}}Y3 f4(C sh){Yh<=N;i++)qb[i][N]=qb[N][i]=0;Ys=1;k<=24;++k Uc rp=0,g=Hd j Qt i=1;i<=k;++i)g+=1./i;Yh<k;++i){rp+=g/k;g-=1./(Qs);Yu j<32&&(j+.5)<32*rp)f2[k][j++]=i;}}P Kp){f3(u,sh)Qh)Jh=(sr(U7&Xp+((sr(U7 X0<<19);}}Xk f5=2,GAP=6,f6=3;V8 rq(Ka,qw&m){Zp r=X7 R u=U1 Zp(Zj(r))*N)Uq X S(r>>Kr(r W8 Xm)*na)W8];Xh(r&3)Qz&&x8)u=yg[((r W8 Xm)*x8)W8]R id=0,x=Ww,e=yl[u][(r>>35)&31]R v=e Xm;if(U1 r>>47)&7)<f5 Ku){id=((r>>56)*Va)>>8;v=V0[id]X v<0||Xt(x+1)==v){id=qj.wh(u,id,(r>>4)&255);v=V0[id Q5}e=v V4 y=Xy X W0 H zf=x<y;H zg=((e W8)&&((r>>40)&3))?H(e X0:H(r>>42&1)R vi=1+U1(r>>50 Xm)*GAP)>>14)X U1 r>>43)&7)<f6)vi=zg?zv[v]:z2[u];{if(zg?(x+S(zf)<Vg-8||x+S(zf)>X2+8):(y-S(zf)<U5-8||y-S(zf)>Ud+8))W M!(e W8)&&f5>S(r>>47&7)Ku I cr=id;vi=Q2(zg){Yu y+vi<N&&qj.qm[U[y+vi-1]][cr]==U[y+vi])++vi U0{Yu x>=vi&&qj.qm[U[x-vi]][cr]==U[x+1-vi])++vi;}}S z=zg?y+vi:x+1-vi;Yp=D=zf?Q x+1,J6,z)):y;S b=Uw=zf?(zg?y:x+1):Q x,F y+1,z))R c=zf?F y,Q N,z)):x+1;Xv=c-1;S i=a?Hf-Kh,j=U[Hg],k=J9-1],A=Hf],hh=U[b],hj=c==N?N:J9];Zj g=qb[i][hh Hh[j][hj Hh[k][A],h=qb[i][A Hh[j][hh Hh[k][hj];Wu=S(g&Kc(h&Yt;Wv=S(g Kd(h V6;Uv=(Yi[c]Jw[b])*(Vu)-(Ym[c]J5[b])*(Vq);Ya}Xk pd K[6],xc K,nt;Xr rr,kc;Ze Xf p7 W7;Y4 S p8(Yc,Yp,S c Vt=Hf-1],v=J9-1],Vi[c]W2 p7[u][y]+p7[v][x]-p7[u][x]-p7[v][y];}Y3 wq(Yc,Ha I a=Ww+1,n=0,k[6]X a<N)P z=0;z<jt[u];z Vo b=Yq[ur[24*u+z]Xm]R d=abs Ki X!b||d<2 Xd v=U[Hg],Vi[b]R A=Ui(x,b)+Ui(y,a)R B=Ui(u,Hg)+Ui(v,a-1)R g=p8(s,Uy-S(rr*28000*Q0(
d)/N+.16*Q 9,Q A,B)))Qy n>=6&&g<=k[5]Xd t=Q n,5);Yu t&&k Kw<g)k[t]=k Kw,pd[u][t]=pd[u]Kw,--t;k[t]=g;pd[u][t]=y;n=Q 6,n+1);}xc[u]=n;}V8 rs(Q6,S qo,S wk Vt=X9(N),x=Ww+1 X!xc[u]||x>=N)Wp y=Yq[pd[u][X9(1+X9(xc[u]))]]X x>y)V3(x,y)X!x||x+1>=y)W Yp=0,b=0,c=0,d=Wg qg=-1e99;Yv<nt;j++){Zp w=U3 R i=1+U1(w Uq*qo)Uq R k=(w&15)<(C)wk?i:1+U1(w>>8 Xm)*qo)W8)R A=x-(w&16?i:0),hj=y-(w&16?k:0),B=A+i,hh=hj+k X!A||A<0||B>=hj||hh>=N Xd f=w&16?p8(s,A,hj):p8(s,B,hh);ll qs=(Yi[hh]Jw[B])*(Ym[hj]J5[A])-(Ym[hh]J5[B])*(Yi[hj]Jw[A])V q=f-qs*kc;if(q>qg)qg=q,a=A,b=B,c=hj,d=hh,Uv=qs;M!a)K5;m.j=c;E k2=Vy I x=Q4,y=U[j-1],v=Hb,w=U[j]Hx(y,w),t=sr(x,w)Hy;};k2(a,c);k2(b,d);Ya}Xr p9[4096];Xk f7,f8;V8 fan(Q6,Y zp,Y qf,Y rt,Y&x9){Zp a=U3,b=U3 R u=U1 Zp(Zj(a))*N)Uq X S(a>>Kr(a W8 Xm)*na)W8];Xh!(a&3)&&x8)u=yg[((a W8 Xm)*x8)W8]R i=Ww+1,e=yl[u][a>>35&31],v=e Xm;if(S(a>>46&7)<f5 Ku){v=V0[(a>>56)*Va>>8 Q5 e=v V4 j=Xy X i==j||i-1==j)W H zg=e W8&&(a>>40&3)?H(e X0:H(a>>42&1)X zg?Ui(v,i-(i>j))>8:Ui(u,j-(i<=j))>8)Wp x=i==N?N:Hb,y=!j?N:U[j-1];ll q=Yi[j]Jw[i],p=Ym[j]J5[i]V hc=q6*qf*p,h1=q6*qf*q;S vi=S(a>>43&7)<f6?(zg?zv[v]:z2[u]):1+U1(a>>50)*f8)>>14)R mn=i<j?(zg?j+1:0):j+1,mx=i<j?(zg?N:i-1):i-Q2(mn>mx)Wp k=zg?Q mx,j+vi):F mn,i-vi);Zj l=Jh,h=qb[u][x Hh[y][v];Xs zm=Xl*Xq;Y th=1/zp,qg=Hd f9=-1;Kj<f7;t Vo w=k+(zg?t:-t)X w>mx||w<mn)w=zg?mn+t-1:mx-t+Q2(w<mn||w>mx)Yy S o=w?U[w-Kh,d=w<N?U[w]:N;Zj ge=l+qb[y][d Hh[o][x],jv=h+qb[o][d]R dg=S(ge&Kc(jv&Yt,dr=S(ge Kd(jv V6 V xe=p9[b&4095]*th;Y z=rt+dg*zm-dr*2e-6-(Yi[w]Jw Qu*hc+(Ym[w]J5 Qu*h1+xe;if(z>qg){qg=z;x9=xe;f9=w;Wu=dg;Wv=dr;Yy}b>>=12;M f9<0)W k=f9;D=Q{Hi,k});Xv=F{Hi,k})-1;Uw=i+j+k-D-Xv-1;Uv=(Yi[k]Jw Qu*p-(Ym[k]J5 Qu*q;Ya}Xk wr,ym;J4 lift(Yd,qc&w,Y xe,Y8,RNG&r I Yz=Ug;H q1=b-a<c-b;if(Q b-a,c-b)>4||c-a<3)W Zp ru[8]={}Q1&ki=q1?v9:pj;E k2=Yj v Qb*p=&ki[ph*v]L z=0;z<ph;z++)ru[z]|=p[z];}R l=q1?b:a,h=q1?c:b;Ys=q1?a:b;k<(q1?b:c)U2 k2(Y5)R p K,t K,n=0,f=0;H bc=ym&&X9(16)<ym;S ku=-1;P d=0;d<h-l;d Vo k=q1?l+d:h-d-1,x=Y5;H bd=ru[x>>6]>>(x&63)&1 X!bd&&bc&&k==ku){bd=Yw k2(x)W3 bd T n>=wr)W t[n++]=x;if(bc&&((q1?zv[x]:z2[x])>1))ku=k+(q1?1:-1)U0 p[a+f++]=x;M!n||!f)W if(q1){copy(Qc+a,Qc+b,p+a+f)Je(t,t+n,p+c-n)U0{Uo(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Je(Qc+b,Qc+c,p+a+n)V4 dg=0,de=0,zq=-Jx,u=Xt(a-1),v=u;ll po=Yi[a],dc Qt i=a;i<=c Wb x=i==c?Xt(c):p[i],y=Xt(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xp-S(k&Xp;de+=S(j X0-S(k X0;u=x;v=y;if(i==c)Yy S d=Ui(x,i)X d>8)W zq+=d*w.zi[x];dc+=(po-Yi[Yq[x]])*jr[x];po+=hg[x]W3 Uh+dc>B||dg*Wq-de*2e-6-qf*dc*q6+xe<=qa*zq)W copy(p+a,p+c,Qc+a);s.zu(a,c-1);Uh+=dc;s.Gi+=dg;s.Ei+=de;s.kp();w.jk(Vf,zq);Ya}Xr u0[65536],ct,u1;Xk rw,cu;J4 be(Q6,Y zp,Y8,Y&x9 I a=(x8&&X9(4)Qz)?(Qp+1)%N:X9(N)R xs=Q N-a,X9(16)<cu?zv[Hf]]:1+X9(rw))R b=a+xs,Vi[Hg],ng=0,nh=N-xs;P i=a;i<b Wb u=Hb;ng=F ng,U5-i+a);nh=Q nh,Ud-i+a)L v:z4[u]Uu Xy<a)ng=F ng,Xy+He Us Uu Xy>=b)nh=Q nh,Xy-xs)W3 ng>nh)Wp l=Xt(a-1),h=Xt(b)Q1 qu=Vy){Zj z=sr(Hi)W2 S(z&Xp*Xl*Xq-S(z X0*2.e-6;}V kj=Ke*(Vu),cv=Ke*(Vq)V c0=qu(l,x)+qu(y,h)-qu(l,h)-kj*Yi[a]+cv*Ym[a];C zy=U3 Xm;Y h4=ct/zp,ss=Hd qy=Kf qg=c0+h4*u1*u0[U3 Xm]-Q 2.e-3,qa*8)L k=ng;k<=nh+xs;k++T(k>=a&&k<=b)||(k<a?k:k-xs)<ng||(k<a?k:k-xs)>nh Xd i=Xt(k-1),j=Xt(k)V z=qu(i,x)+qu(y,j)-qu(Hi)-kj*Yi[k]+cv*Ym[k]V nx=u0[(zy+k)Xm]*h4;if(z+nx>qg)qg=z+nx,qy=k,ss=nx;M qy<0)W D=Q a,qy);Xv=F b,qy)-1;Uw=qy<a?a:b;jg(Xz;x9=F 0.,ss);Ya}Xk gv,ms K[12],nr K
;Y3 z7(){Xn I n=Wg xt[12]L Z1{if(qx[Xu<-1e6 Vv x=qx[Xu-kj*pb[u]R t=Q 11,n)X n==12&&x<=xt[11])O Yu t&&x>xt Kw)xt[t]=xt Kw,ms[v][t]=ms[v]Kw,t--;xt[t]=x;ms[v][t]=u;n=Q 12,n+1);}nr[v]=n;}}Xk mt;Xr vo,vp,wt;Xr tk,bf,bg,xu;Ze Hm>mu[24];Xk zr;Xk gw,ua;Xr tl;Xk nu W7;Xk cw,bh;Y4 Zy v6(Vh,J qw&m,S q9 T w.zx){xg(Xz;Z V4*p=K7+y,Kq+y,p,Yx*x);Ub p,t,Yx*y)V4 gu=Q3;Q3+=q9;S za=gu?Qd[D]:0;ll o=Yi[D],r=Ym[D]L k=D;k<=Xv;k Vo v=Y5;E&z=fk[v];Xy=k;Yi[V9=o+=z.o;Ym[V9=r+=z.p;S l=w.rh[k]=z.e-k,h=w.ri[k]=k-z.l,b=w.qx[k]=w.zi[v];w.hh[k]=b*J6,F l,h));Qd[V9=za+=w.hh[k]W3 Q3 T!gu)fill(Qd+1,Qd+D+1,0)X!gu)fill(Qd+Xv+2,Qd+N+1,za);Xh q9)Ys=Xv+2;k<=N U2 Qd[k]+=q9;}s.Vd;Vn}Zq u2{S z8 K[16],jh=0;H ju=Zl Zy xn(){Wo Vr(z8[u],16,-He Z1 Kj<Va;t Vo v=V0[t]X v>=0)z8[v][t]=u;}}Zq gx{S Hi,k;}R rx(Yc,S g,gx*v7,S ni T!ju||Va<4)Z 0;Vp u=Wa m=0,l=0,r=0,jv[4],un[4],t=jh;E gy=Vy,Wt T i<j?(k<i||k>j):(k>j&&k<i))v7[m++]={Hi,k};}X++jh>=Va)jh=0;E k2=Vy,S t I a=Q4,b=U[j]R h=i-1,k=j+1;h=J6,i-z2[a]),k=Q N,j+zv[b]);gy(Hi,k);gy(Hi,h);};Y9 nw=2;P z=0;z<Va;z++){t=(t+1==Va?0:t+1)R a=z8[v][t],b=V0[t]X a==u||b==v Xd i=a==-1?-1:Yq[a]+1,j=b==-1?-1:Yq[b]X i==-1&&j==-1)O H p=l<nw&&a!=-1&&i!=g+1,q=r<nw&&b!=-1&&j+1!=g;P x=0;x<l;x++Uu jv[x]==a)p=Zl P x=0;x<r;x++Uu un[x]==b)q=Zl if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gy(g,j,i)X p){jv[l++]=a;k2(i,g,t)W3 q){un[r++]=b;k2(g,j,t)W3 l>=nw&&r>=nw)Yy}Z m;}}xh;Zq Tide{S at=2048,gz[32768]R xn(ll c,ll g,ll e)J{Zp t=c*Ju+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}H tn(Yb,Y jl X5 at-gz[xn(Ht+Wv)]<=32 W6 jz(Yc){gz[xn(Uh,s.Gi,s.Ei)]=++at;}}k9;Xk cx[24][3],u3[24][3];Zq Relief{Y zk=0,bj=0,xa,j2,vx,kq=0;float z9 W7;Zy xy(){zk=0 W6 jk(Yc,Y q4){xa=Wq;j2=Vc V je K;E bk=Yj u,S v){C e=Jh;Z pb[u]+vm[v]-(e&Yt*xa+(e V6*X4;};Ye<Wf U2 je[k]=bk(Y5,U[V9)R x=Wf-F 1,N/32);Ue(je,je+x,je+Wf)V h=je[x]+.035*j2 X!kq)kq=h;Yl kq+=.22*(h-kq);bj=F.03*j2,kq);zk=.855;zk*=Xj.958-q4,0.,.16)*6.25;vx=.70*j2;Wo Xn)z9[Xu=float(zk*Xj bk(U7-bj,0.,vx));}Z4 Y tp(S x,S y,S z,S A,S B,S hj X5 z9[x][B]+z9[y][hj]+z9[z][A]-z9[x][A]-z9[y][B]-z9[z][hj];}Z4 Y k2(Yb)J{if(!zk||V5)Z 0.;Yk=Xv;Z tp(a?Hf-Kh,U[Hg],J9],Hf],U[b],c+1<N?J9+Kh);}}x2;Zq cy{Zq Way{Xw a,b;S ny;Jq Ring{Way fa[2];};Ring mem W7;Zq tq{Xw Hi,x,y;};tq jz(Yb,S g I l=D,c=Uw,h=Ug;S zj=g==l?h:g==c?l:c,u4=g==l?c:g==c?h:l;Yp=U[g-1],b=U[g],x=Xt(zj-1),y=Xt(u4)W2{(Xw)a,(Xw)b,(Xw)x,(Xw)y}W6 tr(tq u T zt)V3(u.i,u.j),V3(u.x,u.y)Q1&h=mem[u.i][u.j]R n=2;Wt=0;Yu k<n-1&&(h.fa[k].a!=u.x||h.fa[k].b!=u.y))k++Zi;k;k--)h.fa[k]=h.fa[k-1];h.fa[0]={u.x,u.y,k9.at}V4 nz(Yc,S g,u2::gx*ni,S tc I a=U[g-1],b=U[g]Q1&h=zt?mem[b][a]:mem[a][b]R n=2;We=0;v<n;v++Qb q=h.fa[v]X!q.ny)Yy S x=q.a,y=q.b;if(zt)V3(x,y)R i=x<0?0:Yq[x]+1,j=y<0?N:Yq[y]X i==g||j==g)O E k2=Yj p,S q,Wt T p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;if(k==q||k==p)Z;ni[tc++]={p,q,k};}X j<N)k2(g,j,i);Xh i>0)k2(i,g,j);K9 tc;}}vy;Zq Memo{Zq Cell{C z6;S ny;float v8;}ry[65536];C fe(Yb){C x=U[D]*509+U[Uw],y=U[Xv]*509+U[Uw-1];C z=(Xt(D-1)+1)*509+Xt(Ug)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}rz;Xk kv;Zq g0{Y uz=0;Zq bl{Yp,A,b,B0,Hi,na,nb,x,y,g1;qw m;Y jo;S wu(S jv)J{if(a<=jv&&jv<A)Z x+(jv-a)X b<=jv&&jv<B0)Z y+(jv-b)W2 jv-na*(jv>=A)-nb*(jv>=B0)+na*(jv>=i)+nb*(jv>=j);}H r3(Yc,J qc&w,Y8,Y v8,Y qg,H g2){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*(i>=B0)+nb*(j<i);y=
j-na*(j>=A)-nb*(j>=B0)+na*(i<=j)Q1&O0=Yi;E&hc=Ym;ll ox=O0[A]-O0[a],oy=O0[B0]-O0[b],px=hc[A]-hc[a],py=hc[B0]-hc[b]Q1 bm=Yj u,S v,ll o,ll p){Z(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*Hz*p-(hc[v]-hc[u]-px*((v>=A)-(u>=A))-py*Hz*o;};Uv=bm(a,i,ox,px)+bm(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=Wg jm=0.;E bn=Yj k,S l,S f T k<0||l>=N)Z;Ha=Y5,v=U[l];C z=Jh;dg+=f*S(z&Yt;de+=f*S(z V6 X x2.zk)jm+=f*x2.z9[Xu;}Q1 vz=[&]Yg){bn(a,b,1);}Q1 va=[&]Yg){bn(a,b,-1);}X A==b){va(a-1,a);va(A-1,b);H0,B0)U0{va(a-1,a);va(A-1,A);va(Hg,b);H0,A);vz(Hg,B0);}va(i-1,i);vz(i-1,a);vz(B0-1,j)X i==j)vz(A-1,b);Yl va(j-1,j),vz(j-1,b),vz(A-1,i);D=Q{a,b,Hi});Xv=F{A,B0,Hi})-1;Uw=A;Wu=dg;Wv=de;jo=v8+Wz+jm;S n=-Jx X!g2&&(jo<=qg+qa*n||k9.tn(Vf,jo)))W E bo=Yj l,S r){Ys=l;k<r;k Vo u=Y5,p=wu(k)R d=w.qt(u,p)X d>8)W n+=d*w.zi[u]L v:z4[u]Uu wu(Xy)>=p)W P Us Uu wu(Xy)<=p)W}Ya}X!bo(a,A)||!bo(b,B0))W if(!w.zx Qb kt=[]V1{W}L k=D;k<=Xv;T k==a){k=A;O}if(k==b){k=B0;O}S r=Ug;if(k<a)r=Q r,a)X k<b)r=Q r,b)X k<i)r=Q r,i)X k<j)r=Q r,j)X!w.nf(k,r-1,wu(k)-k,n,kt))W k=r;}}g1=n;jo-=qa*n;Ya}Zy zu(Yc,S*p)J{Ys=D;k<=Xv U2 p[wu(k)]=Y5;}};H g3(Vh,S g,Y v8,Y8,S zd T uz>.71)Wp u=Wa xo=2;S qo=Q nr[v],xo),g4=Q jt[u],xo);bl yo{},xd{}V top Qt v6=0;v6<2;v6++){H wp=v6==Q2(v6&&top>0)Yy P ix=0;ix<qo;ix Vo h3=Yq[ms[v][ix]]+1;P jx=0;jx<g4;jx Vo hb=Yq[ur[u*24+jx]Xm]X h3==hb||h3==g||hb==g)O{S ka=1,kb=1;Yp=wp?hb:g-ka,b=wp?h3-kb:g,A=a+ka,hh=b+kb,i=wp?g:hb,j=wp?g:h3;if(Wj<0||A>N||hh>N Wi wp&&A>=b&&hh>=a)O E bp=Yj q){Z a<=q&&q<=A||b<=q&&q<=hh;}X bp(i)||bp(j))O xd.a=a;xd.A=A;xd.b=b;xd.B0=hh;xd.i=i;xd.j=j;H ok=xd.r3(s,w,Uj,v8,top,false)X!ok||xd.jo<=top||k9.tn(s,xd.m,xd.jo))O E&m=xd.m;Hm>z6{Ht+Wv}R h=zd;Yu h<=zr&&mu[h]!=z6)++h;if(h<=zr)O top=xd.jo;yo=xd;}}}M top<=0)W E&m=yo.m;S fb K;yo.zu(s,fb)Je(fb+D,fb+Ug,Qc+D)K1,yo.g1);Ya}}two;J4 pe;Ze Y9 r4=5;J4 kd(Vh,J qw&m,Y v8,Y8,S zd T zd==zr)pe=false,kv=8;C xn=rz.fe(Xz;E&bq=rz.ry[xn W8];float g5=v8;if(bq.ny&&bq.z6==xn&&k9.at-bq.ny<4800&&v8<=bq.v8+.024*xu)Wp jv=Jx;mu[zd]={Uh,s.Gi,s.Ei}Q1 no=[]V1{W}R v=w.zq(Vf,jv,no)X v==w.qz)W v6(s,w,m,v);v8-=v*qa;S g6[3]={D,D+Ug-Uw,Ug}R g=Kf u5=1e5;E ts=Yj k T k<=0||k>=N)Z;S x=U[k-1],y=Y5 Jj]V z=(e&Yt*Wq-.002*((e V6*Xq)-pb[x]-vm[y]X z<u5)g=k,u5=z;}L t=0;t<3;t Vo k=g6[t];ts(k);cx[zd][t]=Xt(k-1);u3[zd][t]=Xt(k);}Ys=zd+1;k<=zr U2 Yv<3;j Vo x=cx[k][j]X x>=0&&Xt(Yq[x]+1)==u3[k][j])ts(Yq[x]+1)W3 g>0 Vt=Wa vx=Q jt[u],bh)R n=Q gv,nr[v])V qg=zd?-vp:0.,mv=Wg ub=zd?-vp-bf*xu:0.;Y tt=zd?bg*xu:0.;qw wv,uc;S r5=N,r6=N;J H yp=zd&&!pe;Y Xe=qg,jm=0.;S xo=vx+n;S g7=xo?cw:Hd z0=0,xs=1;S a0=U[g-1],b0=U[g];Zj jv=qb[a0][b0];u2::gx xv[64]R tc=xh.rx(s,g,xv,r4);tc=vy.nz(s,g,xv,tc)L t=-tc;t<g7;t+=t<0?1:2 I z=vx==n?(z0>>1)+((z0&1)?vx:0):z0;S i=g,j=g;if(z<vx)j=Yq[ur[u*24+z]Xm];Yl i=Yq[ms[v][z-vx]]+1;S vi=xs X++z0==xo)z0=0,++xs;if(t<0)i=xv[~t].Hi=xv[~t].j,z0=0,xs=Q2(i==j||i==j+1)O Yp=Q Hi),b=F Hi)R xi=i==g?a0:Q4,yi=i==g?b0:i==N?N:Hb,xj=j==g?a0:j?U[j-Kh,yj=j==g?b0:U[j];Zj one=qb[xi][yj],two=jv+(i==g?qb[xj][yj]:qb[xi][yi]);ll po=Yi[i],pp=Ym[i],O2=Yi[j]-po,P2=Ym[j]-pp;S k0=i>j?F a+1,b-vi):J6,a-vi),k1=i>j?Q Hg,a+vi):Q N,b+vi)L zg=0;zg<(t<0?1:2);zg Vo k=t<0?xv[~t].k:zg?k1:k0;if(k==a||k==b)O qw h;S h6=h.a=Q a,k),hh=F b,k),hj=h.b=a+b+k-h6-hh;h.c=hh-Q2(h6==D&&hh-1==Xv&&hj==g6[1]Wi!w.zx&&(w.ri[h6]+hh-hj>8||w.rh[hj]+hj-h6>8)Xd xk=k?U[k-Kh,yk=k<N?Y5:N;Zj A=one+qb[xj][yk Hh[xk][yi],h0=two+qb
[xk][yk];h.uo=S(A&Kc(h0&Yt;h.up=S(A Kd(h0 V6;h.dC=(Yi[k]-po)*P2-(Ym[k]-pp)*O2;Y y5=v8+h.uo*Wq-X4*h.up-h.dC*Ke;S d=w.zj(h)V cz=J8(x2.zk T y5+qa*d+.72*xu<=ub)O y5+=cz=x2.tp(xi,xj,xk,yi,yj,yk)W3 y5+qa*d<=ub Xd p=w.zq(s,h,d,Yj z){Z y5<=qa*z+ub;}Qy p==w.qz||y5<=qa*p+ub Vv v0=v8+jj(s,h,1,qf)+cz;Y jl=v0-qa*p;if(jl<=ub)O Hm>z6{Uh+h.dC,s.Gi+h.uo,s.Ei+h.up}R ix=zd;Yu ix<=zr&&mu[ix]!=z6)ix++X ix<=zr Wi jl>0 T k9.tn(s,h,jl)||!qr(s,h))O E xd=vy.jz(s,h,g)X zd&&kv){--kv;if(kd(s,w,h,p*qa,W1(xd);Ya}}vy.tr(xd);v6(s,w,h,p);Ya}{E g8=Yj x,S y T x==N||y==N)Z 0.;Y q=Kz Jj]W2 q-(e&Yt*Wq+.002*((e V6*Xq);}V ni=F{g8(xi,yj),g8(xj,yk),g8(xk,yi)});jl+=Q tt,tk*ni)X jl<=(yp?Xe:qg)Xd x=U[h6],y=U[hh-1]X gw-nu[x][y]<ua)jl-=tl*xu;if(jl<=(yp?Xe:qg)||!qr(s,h)Wi jl>qg T yp)uc=wv,Xe=qg,jm=mv;qg=jl;wv=h;mv=v0;r5=x;r6=y;}Xh h.a!=wv.a||h.b!=wv.b||h.c!=wv.c){uc=h;Xe=jl;jm=v0;}ub=F ub,(yp?Xe:qg)-tt);}}M wv.b){cy::tq fa=vy.jz(s,wv,g)X kd(s,w,wv,mv,W1(fa);Ya}nu[r5][r6]=gw;if(uc.b&&!pe){pe=Yw cy::tq fa=vy.jz(s,uc,g)X kd(s,w,uc,jm,W1(fa);Ya}}M zd&&two.g3(s,w,g,v8,Uj,zd))Ya}qw n5;n5.a=D;n5.c=Xv;n5.b=g6[1];n5.dC=-Uv;n5.uo=-Wu;n5.up=-Wv;v6(s,w,n5,-v);bq={xn,k9.at,g5};W}Zq br{S pw=0,n K,zb K;Zy jk(Yc){++pw;Ye<N;k Vo u=Y5,v=Xt(k+1)X n[u]&&zb[u]==v)n[u]++;Yl n[u]=1,zb[u]=v;}}Y zk Yg X5 n[a]&&zb[a]==b?Jr Y(n[a])/F pw,1)):0.;}}xw;Zq tu{using fi=Zp;Ze Y9 hk=3841,hd=8192,h8=12288,hb=4096;Zq Arc{Xw v,ku;Jq c2{S bt,qm;Y jo;Jq Set{fi z6;S bv;ll x3;fi sig;Jq Map{Set jp[hk+1]R qk=Hd ki[hd]={};Xf Vk[4][hb],qm[4][hk+1];Zy xy(){qk=0;memset(ki,0,Jn(ki));memset(Vk,0,Jn Vk)V4 jh(fi x){C g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yu ki[g]&&jp[ki[g]].z6!=x)g=(g+1)&(hd-1)W2 g V4 k2(fi x,fi sig=0 I&i=ki[jh(x)]X!i){i=++qk;jp[i]={x,-1,0,sig}L Qk<4;b++Qb&w=Vk[b][(sig>>(b*12))&(hb-1)];qm[b][i]=w;w=i;}K9 i;}}bw[2];c2 r7[2][h8];Arc vq K[h8];Xf p[hk]K;fi z6[512],kn[hk],tag K,v1[hk]R n=Hd J1=3840;Y za=.283,qm=za;tu(){RNG r(93979)L z=0;z<512;z++){z6[z]=(U3&~511ull)|z;if(z<505)tag[z]=U3&~(fi(hb-1)<<((z&3)*12));}}Zy gr(Yc,Y q4 T q4<qm||n>=J1||n>=hk-1)Z;X8(Vx,N,p[n++]);qm+=(.985-za)/J1 W6 tv(Zx,Y kt,S x4=0,Y Kb){X8(Vx,N,p[n])R r=n+1-x4;Vr(kn,r,0);Vr(v1,r,0);Map*x=bw,*y=bw+1;c2*u=r7[0],*v=r7[1];x->xy();x->jp[x->k2(0)].bv=0;u[0]={N,-1,0}V xa=Xl*Xq;Y qg=V7;S Jv=-1,n6=Kf x9=0;E w=[&]Yg){Zj h=qb[a][b]W2(h&Yt*xa-(h V6*X4;}R by[hk];Ye<N;Hu)Yy y->xy()L j=0;j<r;j Vo v=p[j+x4][k];kn[j]^=z6[v];v1[j]^=tag[v];by[j]=y->k2(kn[j],v1[j])V4 q=Hd cr=Y5,kk=k?U[k-Kh;x9+=w(kk,cr)Jw[k]*jr[cr]*q6*qf;P h=1;h<=x->qk;h++){Set&kg=x->jp[h]X kg.bv<0)O P Qk<4;b++)P t=y->Vk[b][(kg.sig>>(12*b))&(hb-1)];t;t=y->qm[b][t]){fi q9=kg.z6^y->jp[t].z6;S z=q9&511 X(z&3)!=b||z>=N||q9!=z6[z]||lo[z]>k||hi[z]<k Vv v0=-1e30;S arg Qt i=kg.bv;i>=0;i=u[i].qm Uc f=u[i].jo+w(u[i].bt,z)X f>v0)v0=f,arg=i;}v0-=kg.x3*jr[z]*q6*qf;Set&to=y->jp[t];to.x3=kg.x3+hg[z]X q>=h8)O vq[k][q]={(Xw)z,(Xw)arg};v[q]={z,to.bv,v0};to.bv=q;if(t==by[r-1]I zb=k+1<N?U[V9:N;Y f=v0-x9+w(z,zb)-w(cr,zb)X f>qg)qg=f,Jv=k,n6=q;}++q;}M!q)Yy V3(U7;V3(x,y)W3 Jv<0)Z;E yq=U;Ys=Jv;k>=0;k--Qb a=vq[k][n6];n6=a.ku;yq[k]=a.v;M q3(yq)&&me(yq)>s.h7()+V7 T z5(yq)<=B)s.xy(yq),Vm Xh qf<2.5&&Zr<kt)tv(s,kt,x4,qf==1.?1.5:2.5);}}};Ze tu ww;Zq Flow{Zp tw K[8]={};Xf ku K={},p6 K={}R tx=Wg v6=1.,nov=1.,wx=1.,wy=-1.;Zy yr(Yc,Y q2 I dif=0,k2=0,r8=0;Ye<N;k Vo u=Y5,v=k==Wf?N:U[V9;Zp&ki=tw[u][v/64],h=Up(v&63);dif+=v!=ku[u];k2+=!(ki&h);ki|=h;r8+=Q 12,abs(p6[u]-k));p6[u
]=k;ku[u]=v;M++tx==1)Z;Y z=dif+.03*N;v6+=.2*Q0(dif)/N-v6);nov+=.2*(k2/z-nov)V bx=Xj r8/(9.*z)-(1.23-.46*q2),-.55,.55);wx=exp(.5625*bx)V g9=nov;if(wy<0&&q2<vo&&q2>=.18&&g9<.07){wy=q2;vo=q2;}}}v4;Zq bz{S mw=1,ea=12,r9=5;S ha=2048,wk=5;Y ys=.35,za=.28;Zq b3{ll qs;Y z6;S cm,jl,bk,q9;Jq List{b3 a[16]R n,b4;Zy put(b3 q I j=n++;Yu j&&a[j-1].z6<q.z6)a[j]=a[j-1],--j;a[j]=q;}Jq n7{qw m;S mid=0,q9=Wg qu=0,z6=0;};Xr eb(Y amp,C wi,Ha,Ul amp*u0[((wi^C(u*509+v))*0x9e3779b9u)W8];}H ec(Yc,J qc&w,S h,Y8,Y xe,Y n8,C wi,n7&yq){List zf[41],q1[41]R ty[2]={};Xs xa=Xl*Xq;J H c3=vj+s.hf>=1.;Vp f=U[h-1],t=U[h];C kq=qb[f][t]L zg=0;zg<2;zg Vo n=zg?N-h:h;E ed=zg?q1:zf;P kl=0;kl<=Q n-1,ea);kl Vo i=zg?h+kl:h-kl;Ha=zg?Hb:Q4 X Ui(u,h-1+zg)>8||(!kl&&mw==2))O E&q=ed[ty[zg]];q.n=0;q.b4=u X!kl)q.put({0,0,h,0,0,0});Yl P xs=1;xs<=Q n-kl,r9);xs Vo c=zg?i+xs:i-xs;qw m;D=zg?h:c;Uw=i;Xv=(zg?c:h)-1 X!qr(Xz)Yy S q9=w.zq(Vf,Jx,[]V1{W}Qy q9==w.qz Xd p=c?J9-Kh,d=c<N?J9]:N;C jv=qb[p][d Hh[Q4][Hb];C jy=zg?qb[p][t Hh[Q4][d]:qb[p][Hb Hh[f][d]R g=S(jy&Kc(jv&Yt,r=S(jy Kd(jv V6;ll c4=(Yi[Ug]Jw Qu*(Ym[i]J5[D])-(Ym[Ug]J5 Qu*(Yi[i]Jw[D]);q.put({c4,g*xa-r*X4-c4*Ke-q9*qa,c,g,r,q9})W3 q.n)++ty[zg];}}Y0<ty[0];a++)P Qk<ty[1];b++Qb&x=zf[a]Q1&y=q1[b]R u=x.b4,v=y.b4 X(u==f&&v==t)||(mw==3&&u!=f&&v!=t))O C e=Jh R g=S(e&Kc(kq&Yt,r=S(e Kd(kq V6 V vr=g*xa-r*X4+xe;Y wz=eb(n8,wi,U7 V ud=Qw;Hn;i++Qb&l=x.a[i]X c3&&l.z6+y.a[0].z6<ud)Yy Yv<y.n;j++Qb&z=y.a[j]X c3&&l.z6+z.z6<ud)Yy qw m;D=l.cm;Xv=z.cm-1;Uw=Ww+1;m.j=Xy;Wu=g+l.jl+z.jl;Wv=r+l.bk+z.bk;Uv=l.qs+z.qs;S q9=l.q9+z.q9;Y d=Wz-qa*q9;if(d+xe<=0 Vv q0=d+xe+wz;if(q0>yq.z6)yq={m,h,q9,d,q0},ud=Qw;}}K9 yq.mid!=0;}Y3 v2(Vh,J n7&yq Qb&m=yq.m;S h=yq.mid;E b=Qc X Uw<h)rotate(b+D,b+Uw,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ug)K1,yq.q9);}H drive(U9 I h=1+X9(Wf)X x8&&X9(8)<wk)h=Q Wf,Qp+1);n7 a;C wi=U3 X!ec(s,w,h,Uj,p9[wi&4095]/zp,ys/zp,wi,a))W Ho,a)Kk}};Y3 x5(Yc){Y0<N;++a){tg[a]=-1e9;P c:ze[a])tg[a]=F tg[a],sv(a,c)*Xl-Xx(a,c)-p3*vm[c]);}}Y3 ee(Vh,C qe){zt=!zt;V3(hg,jr);V3(z4,xx);V3(pj,v9);Uo(y8.Zv,y8.Ve);Ut l=lo[i];lo[i]=Wf-hi[i];hi[i]=Wf-l;fk[i]={S(hg Qu,Jf};V3(pb[i],vm Qu;xc[i]=0;Yv<i;j++){V3(SR[i*N+j],SR[j*N+i]);V3(p7[Um,p7[j]Qu;V3(cp[Um,cp[j]Qu;V3(qx[Um,qx[j]Qu;V3(nu[Um,nu[j]Qu;}}Kj<Va;t Vo a K;Vr(a,N,-He Z1{S v=V0[t]X v>=0)a[v]=u;}Wo V0[t]=a[u];}qj.uy()Q1 flip=[&](qd&x){Uo(x.p.Zv,x.p.Ve);x.zu(0,Wf);};V3(zv,z2)X xw.pw){br fv{};fv.pw=xw.pw;Vr(fv.zb,N,-1)Vj a Vo b=xw.zb[a]X b>=0)fv.zb[b]=a,fv.n[b]=xw.n[a];}xw=fv;M v4.tx I jv K;Vr(jv,N,N)Vj a++){jv[v4.ku[a]]=a;v4.p6[a]=Wf-v4.p6[a];}X8(jv,N,v4.ku)Vj a++){v4.tw[a][N/64]&=~(Up(N%64))L Qk<a;b++Qb&x=v4.tw[a][b/64]Q1&y=v4.tw[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Up(b%64),y^=Up(a%64);}}}flip(s);flip(xm);w.xy(s);Ye<N U2 Qd[V9=Qd[k]+w.hh[k];Yh<Hj;i++)Uo(ww.p[i],ww.p[i]+N)R c5 K,c6 K;Wo{Yp=U5,b=Ud L v:z4[u])a=F a,Xy+He Us)b=Q b,Xy-1);c5[u]=a;c6[u]=b;}Xs tp=.47,dis=.65,qs=.72;Wo Xn)if(qx[Xu>-100. I i=Ww,j=Xy;E tz=Yj a,Wt,S d I qy=k-(d<k)V ef=Y((Yi[k]Jw[d])*jr[a]-(Ym[k]J5[d])*hg[a])*q6;S vi=J6,F c5[a]-qy,qy-c6[a]))W2 qs*Xj ef,-.4*xu,2.*xu)+dis*xu*Jr.24*vi);}V ro=Q tz(u,j,i),tz(v,Qs,j));qx[Xu=sv(U7*Xl-Xx(U7-.075*cp[Xu-tp*(ro+xu*.55*abs(i-j)/N);}k7(H1);Hq)Xo Y9 u6=32,t0=5;Ze constexpr Y ff=.29,b5=1.3;J4 arch(U9 Vt=X9(N)X x8&&X9(3)Qz)u=yg[X9(x8)]R v=yl[u][X9(32)]Xm;if(X9(3)Qz&&nr[u]){v=u;u=ms[v][X9(Q nr[v],5))]V4 b=Ww+1,c=Xy X b+2>c)Wp l=Q
b,1+X9(t0)),q=Q N-c,1+X9(t0)Qy X9(2))l=z2[u]X X9(2))q=zv[v]R a=b-l,d=c+q;if(a<0||d>N)Wp ng=F{b+1,U5-4,Vg-5}),nh=Q{c-1,Ud+6,X2+5}Qy nh<ng)W ll h6=Vq,e6=Yi[d]Jw[c],hc=Vu,h1=Ym[d]J5[c]R Vi[d-1],i=a?Hf-Kh,j=d==N?N:U[d],f=U[b],t=J9-1];C k2=qb[i][f Hh[t][j]+Jh;C sub=qb[i][x Hh[u][f Hh[t][v Hh[y][j]V wm=b5/zp;Y qg=0;bz::n7 yq;P h=ng;h<=nh;h Vo k=U[h-1],z=U[h];C A=k2+qb[k][x Hh[y][z],B0=sub+qb[k][z];qw m;Js=b;m.j=c;Xv=d-1;Wu=S(A&Kc(B0&Yt;Wv=S(A Kd(B0 V6;Uv=(Yi[h]Jw[b])*hc-(Ym[h]J5[b])*h6+(Ym[c]J5[h])*e6-(Yi[c]Jw[h])*h1;Y jm=p9[U3&4095]*wm;Y eg=Wu*Xl*Xq-Wv*2.e-6-Uv*Ke+jm;if(eg+qa*Jx<=qg)O qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;E no=[]V1{W}R zf=w.zq(s,p,w.zj(p),no)X zf==w.qz Xd q1=w.zq(s,p2,w.zj(p2),no)X q1==w.qz Vv q9=Wz+jm-qa*(zf+q1)X q9<=qg||!qr(s,p)||!qr(s,p2))O qg=q9;yq={m,h,zf+q1,q9,q9}W3!yq.mid)W bz::Ho,yq)Kk}Zq Drift{Xw lag[32]K;S at=Wg ue=Kf yr(Yc,S n,Y n9,S ky,Y uf,Y kj I u7=0,xn=at++%n;Ut u=Hb,v Kv;u7+=lag[xn][u]!=v;lag[xn][u]=v;M at<=n)Z 1.;Y u8=(u7+.05*N)/(ky+.05*N)V cr=(N*(1.-exp(-uf*8192*n*.46/N))+.05*N)/(n9+.05*N)V rel=Xj u8/cr,.35,2.5)X ue<0)ue=rel;ue+=.17*(rel-ue)W2 pow(ue,kj);}}b6;Zq Purse{Y c K,p K,bas K,bb K;Zy jy(){X8(pb,N,bas);X8(vm,N,bb);X8(pb,N,c);X8(vm,N,p)W6 b7(){X8(bas,N,pb);X8(bb,N,vm)W6 eh(Yc Uc v5=.05;Y wo=.92;Y damp=.1;P i=1;i<N Wb u=Q4,v=Hb;C q=Jh V ej=(q&Yt*Wq-(q V6*X4;Y err=ej-c[u]-p[v]V d=v5*Xj err,-xu,xu)V r=.5;c[u]+=r*d+damp*v5*(bas[u]-c[u]);p[v]+=(1.-r)*d+damp*v5*(bb[v]-p[v])Jo y=0;Yf{pb[i]=bas[i]+wo*(c[i]-bas Qu+y*.5;vm[i]=bb[i]+wo*(p[i]-bb Qu+y*.5;}}}ug;Zq Filter{Y uh=-.9926;H my(Yb,Y eg,Y xe,Y q4,Y zp,Y qf,Y mz,H paid,J qc&w,Y qa T eg+xe<mz-1.78*xu)W E je=Vy T i<0||j==N)Z 0.;S x=Hb,y=U[j];C q=qb[x][y]W2(Kz-(q&Yt*Wq+(q V6*X4)/xu;};Yk=Ug;Y d0=je(a-1,b),d1=je(Hg,c),d2=je(c-1,a)V h=F{d0,d1,d2}),g=d0+d1+d2-h-Q{d0,d1,d2})V q=(eg+xe)/xu;Y z6=(.37025)*(1.)+(.1487)*(q4)+(1.2146)*(1./(zp*xu))+(.09235)*(Jr xe/xu))+(.4611)*(Q 2.,q))+(.2091)*(h)+(-.895)*(g)+(-.2493)*(Xj Uv*Ke/xu,-1.,1.))+(-.46725)*Q0(q4>=vo))V p0=je(a-1,a),p1=je(Hg,b),p2=je(c-1,c);z6+=(1.4348)*(F{p0,p1,p2}));z6-=(.273175)+.9926;H b8=z6>=uh;uh=Xj uh+.0022*(b8-(.72*(.45+q4))*paid),-6.,2.)W2 b8;}}ca;Zq Shuttle{S p K,at K,m,b9 K={},db=0;ll A K={},hd K={Jq j3{S v[9],n=0;ll o=0,h=0,c=0;Zy k2(Ha){v[n++]=u;c+=o*Kg;o+=hg[u];h+=Kg;}}x;Zq e7{S g=0,e=0;ll m0=Wg cb=0;}t;S node(Yp X5 a<0||a>=m?N:p[a]W6 xn(){Yh<m Wb u=p[i];at[u]=i;A[Qs]=A[i]+hg[u];hd[Qs]=hd[i]+Kg;}Hn;i++)at[x.v[i]]=-1;}e7 j9 Yg,J j3&y)J{Ha=node(a-1),v=node(b)Q1 dd=[&](J j3&r){Z r.n?qb[u][r.v[0]Hh[r.v[r.n-1]][v]:Jh;}Q1 z9=[&](J j3&r Qb&z=x2.z9;Z r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[Xu;};C l=dd(x),r=dd(y)W2{t.g+S(l&Kc(r&Yt,t.e+S(l Kd(r V6,t.m0+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(hd[m]-hd[b]),t.cb+(x2.zk?z9(x)-z9(y):0.)}W6 yt Yg,J j3&y,J e7&v){Ur+a+x.n,p+b,(m-b)*Yx);Hn;i++)b9[p[a+i]=x.v[i]]=db;m+=x.n-y.n;x=y;t=v;xn();}H nf(U9){++db;S m1=x8&&X9(2)?Qp:X9(N)R xo=4;m=N;x=j3{};t={0,0,Uh,0.};X8(Vx,N,p);X8(Yi.data(),N+1,A);X8(Ym.data(),N+1,hd)R jh=0;e7 jo;j3 Vk;Y xp=-1e12;Yv<4;j Vo xs=1+X9(xo),a=Xj m1+1-xs+X9(xs),0,N-xs);j3 y;Yh<xs;i++)y.k2(p[a+i]);e7 v=j9(a,a+xs,y)V qu=Wq*v.g-Kn+pb[p[a+xs-1]]+vm[p[a]]+.3*r.nj()/zp;if(qu>xp)xp=qu,Vk=y,jo=v,jh=a;}yt(jh,jh+Vk.n,Vk,jo)V xe=p9[U3&4095]/zp;P zd=0;zd<16;zd Vo u5=0,xp=m,f=x.v[0],l=x.v[x.n-1];Hn Wb u=x.v[i]L a:z4[u])u5=F u5,at[a]+He b:xx[u]Uu at[b]>=0)xp=Q xp,at[b])W3 u5>xp+xo)Wp
qg=-1,yu=-1,g1=Wg qu=-1.e12,ni=0;e7 v5,Jv;j3 un;S c7=5;E z3=Yj ek,S Ws){j3 y;P n=0;n<=xo;n Vo a=ek-Ws*n,b=a+n;if(Wj>m)Yy if(n Vt=p[Ws?a:Hg]X b9[u]==db)Yy if(Ws){y=j3{}L q=a;q<b;q++)y.k2(p[q])U0 y.k2(u)W3 a>xp||b<u5||(!zd&&!n))O e7 v=j9(a,b,y)V b4=Wq*v.g-Kn+xe X!n Uc jl=uv(s.hf,Xl,Xq*v.g)-Kn+xe-(v.m0-Uh)*q6*qf;if(jl+Q3*qa<=ni||k9.at-k9.gz[k9.xn(v.m0,s.Gi+v.g,s.Ei+v.e)]<=32 Xd d=0 X!w.zx){Ut u=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.qt(u,i)X h>8){d=w.qz;Yy}d+=w.zi[u]*h;}}jl-=qa*(d-Q3)X d!=w.qz&&jl>ni)ni=jl,yu=a,Jv=v,g1=d;O}Y d=0 X!w.zx)Hn Wb u=x.v[i],off=a+i;d+=w.zi[u]*F{0,U5-off-n,off-Ud});}ll m0=t.m0+x.c+A[a]*x.h+(hd[m]-hd[b])*x.o+Q x.o*y.h,y.o*x.h)V z6=b4+pb[y.v[n-1]]+vm[y.v[0]]-Ke*(m0-Uh)-qa*d;if(z6<-.54*xu)O z6+=.26*r.nj()/zp;if(z6>qu)qg=a,un=y,qu=z6,v5=v;}};z3(jh,0)X u5<=xp)z3(u5,0),z3(xp,1);Yh<Q c7,jt[l])Wb a=at[ur[l*24+i]Xm]X a>=0)z3(a,1);}Yh<Q c7,nr[f])Wb b=at[ms[f][i]]X b>=0)z3(b+1,0)W3 yu>=0){yt(yu,yu,j3{},Jv);X8(p,N,Vx);s.Gi+=Jv.g;s.Ei+=Jv.e;Uh=Jv.m0;s.kp();s.zu(0,Wf);qw h;h.c=Wf;w.jk(s,h,g1-Q3);Hp Kk}if(qg<0)W jh=qg+x.n;yt(qg,qg+un.n,un,v5);}W}S batch(Vh,RNG&r,Y q4,Y zp,Y8 T q4<.065||q4>.958)Z 0;Z nf(s,w,r,zp,Uj);}}cc;Zq ForkWalk{Ze Y9 jq=1024;Zq Way{G>v;Y ys,q7,ue;Zy cd(Yc,Y y6,Y c,Y e){v=U;if(Ua;ys=y6;q7=c;ue=e W6 v2(Vh,Y&y6,Y&c,Y&e T Ua;s.xy(v)X Ua;w.xy(s);Qd[0]=0;Yf Qd[Qs]=Qd[i]+w.hh[i];Q3=Qd[N];y6=ys;c=q7;e=ue;}}m1,vq;S w0=-1,el=Kf xt=-1e90,t1=-1e90;S qk(X5 jq&1?3:jq&2?5:2 Jo Zv J{Z jq&4?.31:jq&8?.62:jq&16?.72:jq&32?.54:.445 Jo Jv(X5 jq&64?.962:jq&128?.725:jq&256?.78:.854 Jo Y6(X5 Zv*(jq&512?.96:jq&1024?.58:.803)Jo xo(X5(1.-Y6()-(1.-Ve)*(jq&2048?1.24:.82))/qk()Jo df(Y m2,Vh,Y&y6,Y&q7,Y&ue,Y qa,H&ce T!jq)Z m2;S m=qk()V a=Zv,b=Ve,f=Y6(),d=xo(Qy m2<f)Z m2*a/f;Wt=Q m,U1 m2-f)/d))V t=k>=m?b+(m2-f-d*m)*(1.-b)/(1.-f-d*m):a+(m2-f-d*k)*Ki/d;if(t>1.)t=1.;if(w0<0){m1.cd(s,Un);t1=zw;w0=k;M w0>=m)Z t;Y dh=(m2-f)/d-w0 X(dh>.885&&!(jq&4096))||k!=w0 Uc r=s.h7()-Q3*F.003*xu,qa)X jq&8192)r-=Q3*qa;if(r>xt){xt=r;vq.cd(s,Un);el=w0;}M k==w0)Z t;w0=k;if(k==m&&!(jq&16384)&&zw>=xt){vq.cd(xm,Un);xt=zw;M k==m)vq.Ho,Un);Xh(jq&32768)&&zw>t1){Way t2;t2.cd(xm,m1.ys,m1.q7,m1.ue);t2.Ho,Un)U0 m1.Ho,Un);ce=Yw if(k<m&&(jq&131072))y6=Xj y6+.34,-1.8,1.)W2 t;}}forks;Y3 em(Zx,X3,Jd,Y ys=1.,Y mu0=.0 T ys>.5&&N>=50)kr(Wm);ug.jy();x2.xy()V vb=.12;Xs curve=.11,dj=1,ui=.982,CH=.059,fade=.058;Vp mw=1,qo=4,wk=6;Xs en=1.82,u9=.35,pEnd=.747;nt=2;rr=.6;Y qq=1./pt;kc=29000/(qq*100+.002);Vz){xc[i]=0;Yv<N;++j)p7[Um=S(kc*(qq*sv(Hi)-Xx(Hi)));}kc*=q6;Xs live=.874,f9=1.4,rho=.27,vl=.05;Y ue=-1;S cf K;Yf cf[Hb]Kv R yv=8;Vp GRate=256;ct=1.18;u1=1;rw=7;cu=5;if(N>=50)for(Y&d:u0 Uc u=(Y7(1048576)+.5)/1048576.;d=-log(-log(u));}tk=.82;bf=.34;bg=.7;xu=Vc;mt=12;wt=1.63;cw=30;bh=5;vo=.039;Xs eo=.76,gateW=1,cg=1.5;Vp fx=8;tl=.30;ua=3;Xs lose=2.52;gv=bh;if(gv&&N>=50)z7()V q2=0;Xs ramp=lose*1.875,c8=.018;Vp liftR=7;wr=4;ym=6;f7=4;f8=GAP;Yh<4096;i++)p9[i]=-log((i+.5)/4096.);re=13;yf=4;f5=2;GAP=6;f6=6;rf=1.5;kk=.06;rj=.05;J H dk=N>=20,q8=ys>.5;if(q8){Va=qj.jh=0;Vr(zv,N,1);Vr(z2,N,1)Jo zm=Xq+38.*Q.01,Xl)V T0=dk?zm*(q8?.38:.135):ys*p4(s,qv,1)V Tend=dk?zm*.055:T0*1e-4;Y zp=1./T0,y6=.0;long zb=Wg za=Zr,ep=1./F 1e-9,qi-za);Vm long zz=0,zh=0;qc jw;qd peak;Y xp=-Z9 R dd=0 Zi J E&ki:xx)dd+=S(ki Z3);J C qe=N<50?0u:(4*dd<N?6:13);Vp fq=15-mw;if(qe)f4(qe);H vs=Qe&&Uh<=B;if(vs){Vr(jw.zi,N,4);jw.xy(s);jw.zx=Yw Wo if(U5
||Ud!=Wf)jw.zx=Zl}Y q7=1.;S zn=0;Xs wd=(Qe)?k8(s):.0;Y qa=.0,Kb;E vc=[&](){vs=Zl if(!Qf)Z;E p=jd(U)X q3(p)&&z5(p)<=B)s.xy(p);Yl s=xm;Qf=0;Vm}R yw=0,mid0=0,late0=Wg ya=.625;Y t3=.385;constexpr Y sens=.92,dl=1.1,dm=.28;Y9 tau=15;Ze bz ch;RNG dn(qv.s^0xabb195c18ULL);RNG grow(qv.s^0xc0371793ULL)Zi;;zh++T(zh&255)Qz Uc t=Zr;gw=1+ua+S(zh>>10)X t>qi)Yy Y w1=(t-za)*ep;H ce=Zl Y q4=vs?forks.df(w1,s,jw,Un,qa,ce):w1;q2=q4;if(ce){vb=q4;xp=-1.e60;zn=0;zb=zz;Yf cf[Hb]Kv;Hq);Hp;Kb+u9*wd*F 0.,1.-q4/pEnd);qa=Qx,q4*q4/(ui*ui));zp=1./(Ja));}two.uz=q4;mt=q4<.44?12:12;yv=q4<.42?10:11;f5=3+(q4<.45?-1:1)*Q2(vs&&w1>=t3&&w1<.956&&!(zh&16383)){t3+=.25;vb=q4;ug.b7();ee(s,jw,qe);xh.xn();ug.jy();xp=-1e20;E dq=[](E ki I ku K;Vr(ku,N,-1);Yf if(ki[i]>=0)ku[ki[i]]=i;X8(ku,N,ki);};dq(cf);Ye<Q tau,b6.at)U2 dq(b6.lag[k])W3 vs&&q4>=vb){vb=q4+.052;if(q4>=.12&&q4<.959)x2.jk(s,q4);Yl x2.zk=0.;M vs&&!(zh&2047)){zz+=cc.batch(s,jw,grow,q4,zp,Uj)W3 vs&&q4>=ff&&!(zh&(u6-1)))Yv<F 1,256/u6);j++)zz+=arch(s,jw,qv,zp,Uj)X vs&&ch.mw&&q4>=ch.za&&q4<.982&&!(zh&(ch.ha-1))&&ch.drive(s,jw,dn,zp,Uj))++zz;if(Qe&&q4>=.08+xw.pw*.15)xw.jk(s)X Qe&&!(zh&16383))v4.yr(s,q4)X Qe T!Hj&&w1>=ww.qm){ug.b7();kr(Xl);k7(H1);ug.jy();}ww.gr(s,w1)W3 Qe&&w1>=ya&&w1<.975&&!U8){ya+=.085;qd b=xm;Y f=zw;ww.tv(b,qi,J6,Hj-960)Qy zw>f+V7&&zw-s.h7()+qa*Qf>(qf-1)*(xm.qs-Uh)*q6){s=xm;if(vs){Qf=0;jw.xy(s);}}M N>=20&&(zh&16383)Qz T!zh||(zh&Xp==0)Hq)W3 qe T q4>=.03 T!(zh&4095))ug.eh(s)W3 Kx)vn(s,qv)X q8&&(zh&4095)Qz Uc f=s.h7(Qy f>xp){peak=s;xp=f;M(zh&(xh.ju?32767:Xp)Qz T xh.ju&&Va==16 T!(yw%8))qj.jh=12+late0++%4;Xh!(yw%2))qj.jh=6+mid0++%6;Yl qj.jh=yw/2%6;}yw++;qj.gr(peak);xh.xn();xp=-Z9;}M(zh&511)Qz Vt=U1 zh>>8)%N);fz(s,u);fz(s,(u+1)%N);wq(s,u);wq(s,(u+1)%N);f3(u,qe);f3((u+1)%N,qe)W3 q8)Kb+u9*wd*F.0,1.-q4/pEnd);Xh mu0>.0)Kb+mu0*F.0,1.-1.2*q4)W3 vs Uc u=q4/ui;if(u>=1.)vc();Yl{if(zh&&!Qf)++zn;if(zh&&Kx){q7=Xj q7*exp(.10*(CH*.18-zn/32.)),.04,4.);zn=0 X!jw.zx&&(zh Xm)Qz)jw.gs(s);}qa=Qx,u*u);}M dk&&zh&&Kx Uc rate=(zz-zb)/8192.;Y decay=qe&&q8?fade:.01;Y uf=en*(qe?1.2:1.)*(q8?.019:.003)*pow(decay,q4*(1+curve*(1-q4))*dj)R yx=0;Ut&h=cf[Hb],v Kv;yx+=h!=v;h=v Jo n9=N*(1-exp(-f9*uf*8192/N))V u8=yx/(n9+.02)X Qe){u8*=v4.wx;if(q4>=dm)u8*=dl*b6.yr(s,tau,n9,yx,uf,sens)W3 ue<0)ue=u8;ue+=(u8-ue)*rho;Y v5=Xj-vl*log(.025+live*ue+(1-live)*rate/(uf+1e-6)),-.06,.06);y6=Xj y6+v5,-1.8,1.);zb=zz;}zp=1./(Ja));}vp=wt/zp;qw m;Y x9=-Q2(qe&&zh%GRate==0 T!be(Wk,zp,qf,vs?qa:0,x9))O}Xh qe&&(qv.s>>60)<(C)mw T!((qv.s&7)?rs(Wk,qo,wk):four(Wk,qo,wk)))O}Xh qe&&U1 qv.s>>60))<mw+fq T V1(qv.s>>48&15)<yv T!fan(Wk,zp,Uj*Q 10,Qf),x9))O}Xh!rq(Wk))O}Xh!j9(Wk,qe)Vv d=Wz X vs){d+=x2.k2(Xz R jv=jw.zj(m)V xe=Jm;E ds=[&]Q0 mz T V5||q2<c8)Z;Y w2=xe*(lose+q2*q2*ramp)X q2>=vo+.01&&d+w2<=mz&&U1 qv.s>>34)&15)<fx T d+w2+cg*xu<=mz&&d+xe+1.78*xu<=mz)Z;E je=[&]Yg T Wj>=N)Z 0.;S Vi[b]Jj]W2 Kz-(e&Yt*Wq+(e V6*X4;}V ni=F{je(D-1,Uw),je(Xv,D),je(Uw-1,Ug)});w2=gateW*w2+eo*ni;M ca.my(Vf,d,xe,q2,zp,qf,mz,d+w2>mz,jw,qa)&&qr(Xz){zr=q2>=vo?mt:J8(kd(s,jw,m,d+xe,Uj,zr)){Hp;++zz X!Qf)Vm}}}X d+xe+qa*jv<=0){ds(0);O}E x0=Yj x){Z d+xe<=qa*x;}R q9=jw.zq(Vf,jv,x0)X q9==qc::qz||x0(q9)T!V5&&q2>=c8 I z0=U[D],z1=U[Uw]R g1=jw.zx?0:jw.qx[D]*jw.qt(z0,D+Ug-Uw)+jw.qx[Uw]*jw.qt(z1,D);ds(qa*(g1-jv));}O}if(k9.tn(Vf,d+xe-qa*q9)Wi!(V5==2?wl(Xz:V5?js(Xz:qr(Xz)T!V5&&S(qv.s>>50&15)<liftR&&lift(Vf,jw,xe,Uj,qv)){zz++X!Qf)Vm}O M!V5)
{v6(s,jw,m,q9)U0{xg(Xz;jw.jk(Vf,q9);}Hp U0{if(d<0&&d+(Jm)<=0 Wi!ji(Xz)O xg(Xz;}zz++X!Qf&&(d>0||vs||qf!=1.)&&Uh<=B)Vm}ug.b7();vc();Vm x8=0 Xo uint16_t j4 W7;Xk zl=0;Y3 us(T!Hj){zl=0;Z;}Vz)memset(j4[i],0,Jn(uint16_t)*N)L r=0;r<Hj;++r){J Xf*ki=ww.p[r];Ye+1<Qi)j4[ki[k]][ki[V9]++;}zl=Hj;}Jc j5 Yg T Wj<0||a>=N||b>=N||!zl)Z.0;Z Jr Y(j4[a][b])/zl);}LX Zq Band{using fi=Zp;Zq vt{fi a,b;vt operator&(vt x X5{a&x.a,b&x.b};}vt operator|(vt x X5{a|x.a,b|x.b}W6 fe(Wt){Hr|=Up(k&63)W6 del(Wt){Hr&=~(Up(k&63))V4 Vk(X5 a?Xa(a):64+Xa(b)V4 pop(T a I i=Xa(a);a&=a-1;Z i V4 i=Xa(b)+64;b&=Hg;Z i;}H has(Wt X5(Hr>>(k&63))&1 V4 qk(X5 J2(a)+J2(b);}operator H(X5 a||b;}};Ze vt qp(S i){Z{i<64?(Up i)-1:W9,i<=64?0ULL:(Up(i-64))-1}Xo Y9 hk=128,hd=1<<16,he=1024,h8=24;Zq Job{S at,to,dt,fg,kg,zb,xs,qi;ll o,p;vt z4,er;Jq Line{vt y5,e5;S tm,zb;C hash;Y qu;Jq Ed{Y eg,f;C code;S src;Xw vu;Jq Back{Xw es,vu;}R qo=244,m3=15,xo=112,fh=6;Y ja=1.;Y ro=.188,wz=.044,dw=.24,disp=.12;S m4[he*(h8+8)]V et=.11,bins=126;Y dx[4096]V eu=.1,mix=1.37,yv=.81,grip=1;S brk K={}R tries=5,land=2;Y cj=1.04,dy=.6,wide=1.4;Qj>my(Ka I n=Q{N,126,xo/2+Y7(xo)}Qy Wc>=yv I za=Y7(N-n+1)X Y7(5)Qz)za=Y7(2)?0:N-n;Vr(brk,N,1)W2{za,za+n}V4 qk=Q land,(n+10)/11)V j2=Vc,dz K,v0 K;S vd K,vr[2]R zf=N,q1 Qt i=1;i<N Wb a=Q4,b=X6]V ev=Qn;dz[i]=(ev-grip*(pb[a]+vm[b]))/j2+mix*(zl?j5(Uy:xw.zk(Uy);vd[i-1]=i;}dz[0]=.5;Y g=1.e6;S Vk=Y7(N),Xe=Y7(N)L r=0;r<tries;r Vo i=1+Y7(Wf),a=Q4 R e8=Q jt[a],14)X!e8 Xd u=ze[a][Y7(e8)]R j=Ww X!j||abs(j-i)<n/6||abs(j-i)>dy*N Vv b=dz[i]+dz[j]+(pb[a]+vm[u]-sv(a,u)*Xl+Xx(a,u))/j2;if(b<g)Vk=i,Xe=j,g=b;}vr[0]=Vk;vr[1]=Xe;Y fuzz=eu*(.5+Wc)V w=wide*Q N,F n,S(n*(1+Wc))))L i=1;i<N;++i I d=N;Yv<qk;j++)d=Q d,abs(i-vr[j]))V z=(d*qk-.42*n)/w;Y near=z;v0[i]=near+cj*dz[i]-fuzz*u0[X7 Xm];brk[i-1]=0;}Ue(vd,vd+n-1,vd+Wf,[&]Wh v0[a]<v0[b];});Ye<n-1;k Vo i=vd[k];zf=Q i,zf);q1=F i,q1);brk[i-1]=1;}zf=J6,zf-1);q1=Q N,q1+1)X zf<n/6)zf=J8(N-q1<n/6)q1=N;Z{zf,q1}V4 kw=0,tab[hd]={},loc[hd],own K,j6[hk],xq;C z6[hk]V qu[hk][hk],d3[hk],kk[hk],xa,j2;ll po[hk],pp[hk]R pi[hk];Job vu[hk];Ed wg[he*(h8+8)];Line Y6[he],u4[he];Back c9[hk][he];Band(){RNG gen(212733)Zi E&x:z6)x=gen.qm()Jo w Yg)J{Zj e=qb[a][b]W2(e&Yt*xa-(e V6*X4 W6 ck(Ka,S l,S r,H ye){j2=Vc;xa=Xl*Xq;S m=0;Vr(own,N,-He i=l;i<r;I j=Qs;Yu j<r&&!brk[j-1])++j;Job&z=vu[m++];z.at=i;z.to=j;i=j;}xq=m;if(ye)Uo(vu,vu+m);po[0]=pp[0]=pi[0]=0;Yh<m;i++Qb&z=vu[i]R a=z.at,b=z.to;S u5=0,xp=N;Uz Vo u=Y5;own[u]=i;u5=F u5,U5-k+a);xp=Q xp,Ud-k+a);}z.xs=b-a;z.dt=ye?r-xp-z.xs:u5-l;z.fg=ye?r-u5-z.xs:xp-l;z.o=Vq;z.p=Vu X ye)V3(z.o,z.p);z.kg=U[ye?Hg:a];z.zb=U[ye?a:Hg];po[Qs]=po[i]+z.o;pp[Qs]=pp[i]+z.p;pi[Qs]=pi[i]+z.xs;j6[i]=i;}sort(j6,j6+m,Vy){Z vu[i].fg<vu[j].fg;});Yh<m;i++)vu[j6[i]].qi=i;S zj=l?U[l-Kh,qm=r<N?U[r]:N;vu[m].zb=ye?qm:zj;vu[m].kg=ye?zj:qm;E ew=[&]Wh ye?w(b,a):w(Uy;}L a=0;a<=m;a Vo u=vu[a].zb,b=a==m?0:a+1,v=vu[b].kg;Y z=ew(U7;kk[b]=z;d3[a]=(u==N||v==N)?z*.5:((1-dw)*.5*(z+(ye?vm[u]-pb[v]:pb[u]-vm[v]))+dw*(ye?vm[u]:pb[u]));}Yh<=m;i++){Job&d=vu[i];d.er={};d.z4={}X i<m)Ys=d.at;k<d.to;k Vo v=Y5 L a:(ye?xx[v]:z4[v])Uu own[a]>=0&&own[a]!=i)d.z4.fe(own[a])Jo xt[h8]R nn=0,ind[h8]R k=i==m?0:Qs;Yv<=m;j++Uc zq=ew(d.zb,vu[j].kg)-kk[j]+d3[j?j-1:m]-d3[i];qu[Um=zq/j2;if(zl&&j!=m&&j!=i&&j!=k Uc ns=ye?j5(vu[j].kg,d.zb):j5(d.zb,vu[j].kg)X ns>.01)zq+=.12*j2*ns;M j==m||j==i||j==k Vv z=zq-disp*j2*(.014*abs(pi[k]-pi[j])+.2*Q 4,F{0,vu
[j].dt-pi[k],pi[k]-vu[j].fg}))Qy nn==m3&&xt[nn-1]>=z Xd t=Q nn,m3-1);Yu t&&xt Kw<z)xt[t]=xt Kw,ind[t]=ind Kw,--t;xt[t]=z;ind[t]=j;nn=Q nn+1,m3);}Yv<nn;j++)d.er.fe(ind[j]);}}Zy nt(Zx,X3,S l,S r,H ye,Y kt){ck(s,qv,l,r,ye)R m=xq;Line*x=Y6,*y=u4;x[0]={qp(m),qp(m),0,m,0,0}R n=1,qg=-1,ix=Wg xp=1.e-12,u5=-1.;S w3=0,id0=Kf ev=ro*j2*(.4+1.2*Wc),eta=wz*j2*1.7*Wc V n5=ja*q6/j2;ev/=j2;eta/=j2;Yh<4096;i++)dx[i]=eta*u0[X7 Xm];Ye<m&&n;Hu)Yy S e8=0;kw++R yy[256]={}V floor=u5-et;vt d4={~qp(k+1).a&qp(m).a,~qp(k+1).b&qp(m).b}L j=0;j<n;j++Qb&t=x[j];vt a=t.y5;S w=j6[t.e5.Vk()],yz=vu[w].fg,at=t.tm;if(yz<at Xd v=t.zb;vt u3={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u3.qk();vt ve=(u3|vu[v].er)&a;S kq=u3.Vk(Qy kq+1<m&&a.has(kq+1))ve.fe(kq+1)X yz==at)ve={},ve.fe(w);Yu ve I i=ve.pop()Q1&z=vu[i]X z.dt>at||z.fg<at||(i!=w&&yz<at+z.xs)||(z.z4&a)Xd g=gaps+S(i&&a.has(i-1))+S(a.has(Qs))-Q2(g>fh)O ll hj=J8(i!=kq){vt b=a&qp(i);Yu b Vt=b.Vk()R e;if(u<64){fi kn=(~b.a)&(W9<<u)X kn){e=Xa(kn);b.a&=(W9<<e)U0{e=64;b.a=0;}}Yl{fi kn=(~b.b)&(W9<<(u-64));e=64+Xa(kn);b.b&=(W9<<(e-64));}hj+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qu+qu[v][i]-hj*n5;vt bt=a;bt.del(i)X bt.a==d4.a&&bt.b==d4.b Uc qs=d+qu[i][V9 X qs>xp)xp=qs,qg=k,w3=j,id0=i;}C h=t.hash^z6[i]R b=(h+z6[i]*13585u)W8;Y fit=d-ev*g+dx[X7&4095]X fit<floor&&n>qo/2&&h!=0 Xd e;if(tab[b]==kw&&wg[loc[b]].code==h&&wg[loc[b]].vu==i){e=loc[b]X d<=wg[e].eg)O yy[m4[e]]--U0 tab[b]=kw,loc[b]=e=e8++R bin=84+S(Xj(fit-u5)*bins,-84.,171.));yy[bin]++;m4[e]=bin;wg[e]={d,fit,h,j,(Xw)i};}}S fh=qo,vv=255;Yu vv>0&&fh>yy[vv])fh-=yy[vv--]X e8>=qo)u5+=(vv-84)/bins;Yl u5=F-2.5,u5-.2);n=0;Y0<e8&&n<qo;a Vo b=m4[a]X b<vv||(b==vv&&--fh<0)Xd j=n++Q1&c=wg[a]R i=c.vu;E&z=vu[i]Q1&t=y[j];t=x[c.src];c9[k][j]={(Xw)c.src,(Xw)i};t.qu=c.eg;t.y5.del(i);t.e5.del(z.qi);t.tm+=z.xs;t.zb=i;t.hash=c.code;}V3(x,y)W3 qg>=0 I ids[hk];ids[qg]=id0;ix=w3;Ys=qg-1;k>=0;k--Qb z=c9[k][ix];ids[k]=z.vu;ix=z.es;}E p=U;Yp=ye?r-pi[qg+1]:l;Ye<=qg U2{E&z=vu[ids[ye?qg-k:k]]L j=z.at;j<z.to;j++)p[a++]=U[j]W3!q3(p))Z;if(z5(p)>B)ja=Q 32.,ja*1.35);Yl{ja=F 1.,ja*.91)X me(p)>s.h7()+1.e-12)s.xy(p),Vm}}}Zy v2(Zx,X3,Y kt){Yu Zr<kt Qb[l,r]=my(s,qv)R a=r-l;nt(s,qv,l,l+a,Y7(2),kt);}}};Y3 d5(Zx,Jd){G>yb(N),w4(N);H vf=Yw Yu vf&&Zr<qi){vf=Zl Y0<N&&Zr<qi;a++)P xs=1;xs<=4;xs++)P dir=0;dir<2;dir++)P d=1;d<N;d++){qw m;V5=J8(dir==0){Js=a+xs;Xv=Uw+d-1 U0{Uw=a;Xv=a+xs-1;D=a-d;M D<0||Xv>=N||Uw>Xv)Yy jg(Xz X jj(Vf,1)>V7&&ji(Xz){xg(Xz;vf=Yw}M Hk)Yy Vz I fs=N,lp=-1;We:xx[Hb])fs=Q fs,Xy)L u:z4[Hb])lp=F lp,Ww);yb[i]=fs;w4[i]=lp;}Y0+2<N&&Zr<qi;++a I x=Hf],cMax=Q{Wf,hi[x],yb[a]-1})L c=a+2;c<=cMax;++c I y=J9]X lo[y]>a||w4[c]>=a)O qw m{};V5=1;Js=-1;Xv=c;ux(Xz X jj(Vf,1)>V7&&k5(Xz){xg(Xz;vf=Yw Yy}}}}Vm}Y3 x6(qd&jb,Ux&x7){qd jc;jc.xy(x7);H d6=jb.qs>B?jc.qs<jb.qs:jc.qs<=B&&jc.h7()>jb.h7()+V7;if(d6&&q3(x7)){jb=Jg(jc);ql(jb);}Jp w5(Zx,X3,S zf,S q1,Y kx){Zq ga{G>vg,w6;Zh<ll>x3{0};}xr[2];G>gb(N,-1),xt(N,0)R zg=0;Vp nf=1+Y7(6)L k=zf;k<q1;I kt=Q q1,k+1+Y7(nf))Zi;k<kt;++k I v=Y5;ga&c=xr[zg];gb[v]=zg;c.vg.W5;xt[v]=S(c.vg Z3);c.x3.Zk c.x3.Ws()+U6);}zg^=1;M Ql.Xb)Z;P d=0;d<2;++d)We:xr[d].vg I y2=0;U4 Uu gb[u]==1-d)y2=F y2,xt[u]);xr[d].w6.Zk y2);}Vp n0=Kl Z3,n1=Ql Z3,uj=2*(n1+1);Xs q5=-1e100;J7>dp((n0+1)*uj,q5);Zh<C char>z8(dp Z3,0);Vp zj=Xt(zf-1),u4=Xt(q1);Xs m5=Wm;E ew=Yj u,Ul m5*sv(U7-Xx(U7;};dp[0]=dp[1]=0;Yh<=n0;++i)Yv<=n1;++j I x4=i*uj+2*j,k=zf
+i+j;if(dp[x4]==q5&&dp[x4+1]==q5 Xd prev0=i?Kl[i-1]:zj,prev1=j?Ql[j-1]:zj;ll y7=L0+Yi[zf]+xr[0].x3[i]+xr[1].x3[j]L d=0;d<2;++d I h=d?j:i,t2=d?i:j;J ga&c=xr[d]X h==S(c.vg Z3)||c.w6[h]>t2 Xd v=c.vg[h]X k<Vg||k>X2 Vv f0=dp[x4]+ew(prev0,v),f1=dp[x4+1]+ew(prev1,v)R v7=d?x4+3:x4+uj;dp[v7]=F f0,f1)-kx*Y(y7*Uk)/B;z8[v7]=f1>f0;}}S i=n0,j=n1,off=i*uj+2*j;S d=dp[off+1]+ew(Ql.Ws(),u4)>dp[off]+ew(Kl.Ws(),u4);G>p=U;Ys=q1-1;k>=zf;--k I ku=z8[i*uj+2*j+d];Qg=d?Ql[--j]:Kl[--i];d=ku;}x6(s,p);Jp j7(Zx,X3,S qo,S ex,Y kx,Jd){Zq ey{S J3,Jv,uk,m6;ll x3,qf;};Zh<ey>xq;G>w3(N)Vj I b=Q N,a+1+Y7(ex));ey u{a,b,0,N,Vq,Vu}L h=a;h<b;++h I v=U[h];w3[v]=xq Z3;u.uk=F u.uk,Vg-(h-a));u.m6=Q u.m6,X2-(h-a));}xq.Zk u);a=b;}Vp n=xq Z3;qo=Q qo,n);Vp t4=1<<(qo-1),xo=2*qo,jp=t4*xo;Xs q5=-1e100;G>d7(n*qo,0)L Y6=0;Y6<n;++Y6)Kj<qo&&Y6+t<n;++t){J ey&u=xq[Y6+t]L h=u.J3;h<u.Jv;++h)P p:z4[U[h]]I n6=w3[p]X n6>=Y6&&n6!=Y6+t)d7[Y6*qo+t]|=1<<(n6-Y6);}}Xs xa=Wm;J7>bn(n*(4*qo+1))L a=0;a<n;++a)P b=J6,a-2*qo);b<Q n,a+2*qo+1);++b I x=U[xq[a].Jv-1],y=U[xq[b].J3];bn[a*(4*qo+1)+2*qo+b-a]=xa*sv(x,y)-Xx(x,y);}J7>dp(jp,q5),qm(jp);Zh<C Xw>Ws((n+1)*jp);G>qk(t4),y3(1<<qo)L m=1;m<t4;++m)qk[m]=qk[m>>1]+(m&He m=1;m<(1<<qo);++m)y3[m]=(m&1)?1+y3[m>>1]:0;dp[qo-1]Qt km=0;km<n;++km T(km&7)Qz&&Hk)Z;fill(qm.Zv,qm.Ve,q5)L m=0;m<t4;++m I Y6=km-qk[m]X Y6<0||Y6>=n Xd j8=m<<Q2(n-Y6<qo&&(j8>>(n-Y6))Xd qy=xq[Y6].J3;ll y7=L0+Yi[qy]L kn=j8;kn;kn&=kn-1){J E&u=xq[Y6+Vs(kn)];qy+=u.Jv-u.J3;y7+=u.x3 V4 ke=((1<<Q qo,n-Y6))-1)&~j8 Zi;ke;ke&=ke-1 I t=Vs(ke),b=Y6+t X(d7[Y6*qo+t]&~j8)||qy<xq[b].uk||qy>xq[b].m6 Xd w7=j8|(1<<t),kl=y3[w7],v7=(w7>>(kl+1))*xo+qo+t-kl;Y qg=q5;S kk Qt z=0;z<xo;++z Uc v0=dp[m*xo+z]X v0==q5)O Yp=Y6+z-qo;if(a>=0)v0+=bn[a*(4*qo+1)+2*qo+b-a]X v0>qg){qg=v0;kk=m*xo+z;}M qg==q5)O qg-=kx*Y(y7*xq[b].qf)/B;if(qg>qm[v7]){qm[v7]=qg;Ws[(km+1)*jp+v7]=kk;}}}dp.V3(qm)V4 z=max_element(dp.Zv,dp.Zv+xo)-dp.Zv X dp[z]==q5)Z;G>p(N)R Jv=N;P km=n;km>0;--km I Y6=km-qk[z/xo],n6=Y6+z%xo-qo;J E&u=xq[n6];Jv-=u.Jv-u.J3 Je(Qc+u.J3,Qc+u.Jv,p.Zv+Jv);z=Ws[km*jp+z];}x6(s,p);Jp w8(Zx T N>18||Uh<=B)Z;Vp J1=1<<N;Zh<ll>y7(J1,L0),qg(J1,B+1);Zh<C char>z8(J1);G>y2(N,0)Qh)P p:z4[v])y2[v]|=1<<p;qg[0]Qt zy=0;zy<J1;++zy T zy)y7[zy]=y7[zy&(zy-1)]+hg[Vs(zy)]X qg[zy]>B Xd qy=K8(zy)L zf=(J1-1)^zy;zf;zf&=zf-1 I v=Vs(zf)X(y2[v]&~zy)||qy<Vg||qy>X2)O ll qs=qg[zy]+y7[zy]*Uk+U6*t9[v]R v7=zy|(1<<v)X qs<qg[v7]){qg[v7]=qs;z8[v7]=v;}}M qg.Ws()<=B){G>p(N)R zy=J1-1;Ys=Wf;k>=0;--k){Qg=z8[zy];zy^=1<<Qg;}s.xy(p);Vm}}CW J4 w9(Zx,Jd){G>x7(N),y2(N)Qh)U4)y2[v]|=1<<u;C ez=0;H y4=Zl E ra=[&](E&&self,Wt,S zy,ll y7,ll qs,Y g,Y e)->Zy{if((++ez&4095)Qz&&Hk)y4=Yw if(y4||qs>B)Z;if(k==N Uc f=mc(g)-Y(qs)/B-.002*e;if(f>zw){s.xy(x7);Vm}Z;}Vw Uu!(zy&(1<<v))&&X2<k)Z;Vw T(zy&(1<<v))||(y2[v]&~zy)||Vg>k Xd zb=k?x7[k-1]:-1;x7[k]=v;self(self,k+1,zy|(1<<v),y7+U6,qs+Uk*y7+t9[v]*U6,g+sv(Kt,e+rv(Kt);}};ra(ra,0,0,L0,0,0,0)W2!y4;Jp ut(Zx,Jd T N<=10||Hk)Z;Zh<G>>hj(N+1);Zh<ll>t5(N+1,L0)R e0=0;Ye<=Qi){Vw T X2<k)t5[k]+=U6;Xh Vg<k&&X2>=k)hj[k].W5;}e0=F e0,V1 hj[k]Z3)X e0>20)Z;}Zh<G>>ul(N+1,G>(N,-1));Ye<=Qi)P Qk<V1 hj[k]Z3;++b)ul[k][hj[k][b]]=b;E ma=[&]Q0 xa,Y qf)->G>{Zq St{Zj zy;Xf zb;Y v0;S z8;};Zh<Zh<pair<Xf,Xf>>>v1(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,.0,-1});Y9 d8=1<<20,m7=24000;Zh<Zp>d9(d8,W9);G>e1(d8,-1),pf;pf.reserve(16384);Ye<Qi T(k&7)Qz&&Hk)Z{}R v3=0,kf=-1;G>elig;Vw)if(Vg<=k&&X2>=k){elig
.W5 X X2==k T ul[k][v]>=0)v3|=1<<ul[k][v];Yl kf=v;}}S szK=V1 hj[k]Z3,t6[22]L Qk<szK;++b)t6[b]=ul[V9[hj[k][b]];Zq EI{S v,ob,nb;Zj cl;};Zh<EI>einf;We:elig){H blk=Zl Zj cl=0;U4 T Ud<k Xd bu=ul[k][u]X bu>=0)cl|=1u<<bu;Yl{blk=Yw Yy}M!blk)einf.Zk{v,ul[k][v],ul[V9[v],cl});}E&curL=lay[k&1]Q1&vh=lay[!(k&1)];vh.clear()L qy:pf){d9[qy]=W9;e1[qy]=-1;}pf.clear()L si=0;si<V1 curL Z3;++si){J St&st=curL[si];Zj gc=W4 v3&~st.zy;S gd=K8(gc)+(kf>=0?1:0)X gd>1)O ll y7=t5[k];Zj mm=st.zy,proj=0;Yu mm I b=Vs(mm);mm&=mm-1;y7+=hg[hj[k][b]]R nb=t6[b]X nb>=0)proj|=1u<<nb;}for(J E&ei:einf I v=ei.v;if(ei.ob>=0&&((st.zy>>ei.ob)&1u)Wi gd==1 T kf>=0 T v!=kf)O}Xh ei.ob<0||!((gc>>ei.ob)&1u))O M(ei.cl&~st.zy)!=0)O Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)V lk=st.zb>=0?(xa*sv(st.Kt-Xx(st.Kt):.0;Y nv=st.v0+lk-qf*Y(y7*Uk+U6*t9[v])*q6;Zp z6=((Zp)nm<<10)|(Zp)(v+1)R h=U1 z6*Ju)>>(64-20));Yu d9[h]!=W9&&d9[h]!=z6)h=(h+1)&(d8-1)X d9[h]==W9){d9[h]=z6;e1[h]=V1 vh Z3;pf.Zk h);vh.Zk{nm,(Xf)v,nv,si})U0{S ix=e1[h]X nv>vh[ix].v0){vh[ix].v0=nv;vh[ix].z8=si;}}}M vh.Xb)Z{}X vh Z3>m7){Ue(vh.Zv,vh.Zv+m7,vh.Ve,[](J St&a,J St&b){Z a.v0>b.v0;});vh.V2(m7);}v1[V9.reserve(vh Z3)Zi E&v:vh)v1[V9.emplace_back(v.zb,v.z8);}E&fin=lay[N&1]X fin.Xb)Z{}R bi Qt i=1;i<V1 fin Z3;++i)if(fin[i].v0>fin[bi].v0)bi=i;G>ord(N)R ci=bi;Ys=N;k>=1;--k){ord[k-1]=v1[k][ci].Vk;ci=v1[k][ci].Xe;K9 ord;}V Kb;P it=0;it<5&&Zr<qi;++it Uc xa=1./F 1.,vj+(U8?s.hf:xm.hf))Q1 p=ma(xa,qf)X p.Xb)Yy ll c=z5(p)V nd=zw;x6(s,p)X c>B)qf=Q 1e6,qf*2.5+.5);Xh qf>1.)qf=F 1.,.5*(1.+qf));Xh it>=1&&fabs(zw-nd)<V7)Yy}}S main(){T_START=CK::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xs TL=atof(envs("ROUTE_TL","4.75"));RNG qv(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);nk();N Wx;L0=zs();B=zs();Qv.V2(N);hg.V2(N);jr.V2(N);t9.V2(N);vj=0;Yf{Qv[i]=fj();hg[i]=zs();jr[i]=zs();t9[i]=zs();vj+=Qv[i];pg+=jr[i]*L0+hg[i]*t9[i];}SR.assign(Zt)N*N,0)Jt[i]=Q uu(),100000u)Jt[i]|=Q uu(),1000u)<<17;S hk Wx;xx.Uf,{});z4.Uf,{})L e=0;e<hk;e Vo u Wx-1,v Wx-1;xx[u].W5;z4[v].Zk u);}lo.V2(N);hi.V2(N);Yf{lo[i]Wx-1;hi[i]Wx-1;}h2=vj+100.*(Wf);q6=1./Q0)B;vk();Yf fk[i]={S(hg Qu,Jf}V t7=0;Y0<N;a++Uc m Qt Qk<N;b++)m=F m,sv(Uy);t7+=m;}pt=F 1.,vj+.7*t7);rd=.15;mo();kr(1./pt);xl();Ky>kh;G>e2=ko([](S,Ul zo(v);}Qy e2.Xb||!q3(e2)){Vb none(N,0);e2.clear();np(none,0,&e2);}Hl"edf",e2}Qy N>1)Hl"sidney",jd(wb(Q Ks.14,Zr+.55)))}Qy N>1)Hl"nn",ko([](S zb,Ul zb<0?1e-9*zo(v):fp(Kt;})})V jf=J8(N>1&&N<=600)Hl"cc",jd(pz(jf))}Qy N>10)mh(kh,qv,Ks.13);qd k4;H e3=Zl Y yd=-Z9;ll xf=numeric_limits<ll>::F)Zi E&[name,p]:kh T!q3(p))O ll c=z5(p)V f=me(p);H e4=!e3||(c<=B&&(xf>B||f>yd))||(c>B&&xf>B&&c<xf)X e4){k4.xy(p);e3=Yw yd=f;xf=c;}M!e3 T!q3(e2))Z 1;k4.xy(e2);}ql(k4);H exact=N<=10&&w9(k4,Ks.8)X N>=2&&!exact){w8(k4);ut(k4,Q Ks.25,Zr+.45)Qy k4.qs>B){j7(k4,qv,7,1,1e10,Ks.2)L k6=0;k6<8&&k4.qs>B&&Zr<Ks.18;++k6)w5(k4,qv,0,N,1e6)L t8=0;k4.qs>B&&Zr<Ks.96;++t8){qd z3=k4;if(t8%3==1){J E&p=kh[Y7(kh Z3)].Xe;if(q3(p))z3.xy(p);}wn(z3,qv,Q Ks.96,Zr+Ks.065)Qy z3.qs<k4.qs)k4=Jg(z3)X k4.qs>B)j7(k4,qv,7,1+Y7(5),1e10,Ks.96);}}ql(k4);{S um=0;Vz)um+=hi[i]-lo[i];xh.ju=um>.26*N*N&&hk<2*N;Y ud=N>=150&&um>.22*N*N&&hk<3*N?.91:.82;em(k4,qv,Ks(N<50?.962:ud),.7);k4=U8?k4:xm;if(N>=50&&!U8 Uc tm=Zr X Hj)ww.tv(k4,Q Ks.945,tm+Ks.05));us()V preBF=zw;Ze Band w;w.v2(k4,qv,Ks.98)X Hj&&zw>preBF+V7&&Zr<Ks.990){k4=xm;ww.tv(k4,Q Ks.992,Zr+Ks.015
),J6,Hj-960));}}}qd s=U8?k4:xm;d5(s,Ks.994)X!U8&&Zr<TL){s=xm;d5(s,TL);}}Ux&un=(!U8&&q3(xm.p)&&z5(xm.p)<=B)?xm.p:k4.p;string buf;Ye<N U2{buf+=to_string(un[zt?Wf-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)W2 0;}
