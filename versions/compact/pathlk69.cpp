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
#define E for(int
#define S int
#define Q return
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
#define Zo uint64_t
#define P auto
#define Zq elapsed()
#define U s.p
#define Zs struct
#define Zt (size_t
#define L [505]
#define Zv size_t
#define Zw qd&s
#define H bool
#define Zy void
#define Zz u=0;u<N;u++)
#define Z0 begin()
#define Z1 i=0;i
#define Z2 v=0;v<N;
#define Z min(
#define Z4 .size()
#define Z5 inline
#define I ){S
#define W Q Zl
#define G Zh<S
#define Z9 numeric_limits<Y>::infinity()
#define Ya Q true;
#define Yb J Zw,J qx&m
#define Yc J Zw
#define Yd Zw,J qx&m
#define Ye E k=0;k
#define Yf [&](S
#define Yg (S a,S b
#define Yh s.PO
#define Yi S a=m.a,b=m.b,c
#define Yj else
#define Yk E Z1
#define Yl s.qz
#define R ;S
#define Yn s.PP
#define T ){if(
#define Yp S a
#define F ;E
#define Yr E j=0;j
#define Ys while(
#define Yt break;
#define Yu E k
#define Yv true;
#define Yw 524287)
#define Yx sizeof(S)
#define Yy Y qe,Y qa
#define Yz a=m.a,b=m.b,c
#define Y0 E a=0;a
#define Y1 __builtin_ctzll
#define Y2 Ys IN[IP]>='0'&&IN[IP]<='9'
#define Y3 Ze Zy
#define Y4 Ze Z5
#define K max(
#define Y6 U[k]
#define Y7 qw.qh
#define Y8 constexpr S
#define M }if(
#define Xa Zw,qc&w,RNG&r,Y zj,Yy
#define Xb empty()
#define Xc )O S
#define Xd second
#define Xe int16_t
#define Xf front
#define V ;Y
#define Xh Yj if(
#define Xi IN[IP]
#define Xj s.qo
#define Xk Ze S
#define Xl clamp(
#define Xm &65535
#define Xn E Z2 v++
#define Xo .001
#define Xp ;}Ze
#define Xq Yk<N;i++
#define Xr 131071)
#define Xs Ze Y
#define Xt J Y
#define Xu m.c
#define Xv s.at
#define Xw u][v]
#define Xx s,m)
#define Xy short
#define Xz .000002
#define X0 .002*rv
#define X1 r.qh
#define X2 Yl[v]
#define D m.a
#define X4 >>17)
#define X5 hi[v]
#define X6 RNG&qw
#define X7 U[i
#define X8 qw.qm()
#define X9 fill_n
#define Va copy_n
#define Vb qj.qk
#define Vc Zh<char>
#define Vd Xo+38*Z.01,Xj)
#define Ve qs+=m.dC;s.Gi+=m.p3
#define Vf )O Y
#define Vg lo[v]
#define Vh x=U[a],y=U
#define Vi ql(s);
#define Vj F a=0;a<N;
#define Vk first
#define Vl qe,qa
#define Vm qm()&4095]
#define Vn (IN[IP++]-'0')
#define Vo s.Ei+=m.p4;s.kv();
#define Vp J S
#define Vq qm()
#define Vr Yh[b]-Yh[a]
#define Vs __builtin_ctz
#define Vt I u
#define Vu Yn[b]-Yn[a]
#define Vv ;}S
#define Vw E Z2++v
#define Vx U.data()
#define Vy Yf i,S j
#define Vz Yk<N;++i
#define V0 qj.qm[u]
#define V1 (S)
#define V2 resize
#define V3 swap
#define V4 size
#define V5 m.xy
#define V6 >>19)
#define V7 hi[u]
#define V8 1e-12
#define V9 Y4 H
#define Ua 1ULL<<
#define Ub )J{Q
#define Uc Yu=a;k<b;k++
#define Ud xz(s,m,1,qe)
#define Ue k+1]
#define Uf memcpy(
#define Ug nth_element
#define Uh ){Y
#define Ui assign(N
#define Uj m.dC
#define Uk Xu+1
#define Ul s.qs
#define Um qc::qt
#define Un jw[v]
#define Uo S v){Q
#define Up i][j]
#define Uq memmove(p
#define Ur Yf a,S b
#define Us v:xr[u]
#define Ut ;Ye<N;k++
#define Uu >>32)
#define Uv m.b
#define Uw end()
#define Ux ;}Yj
#define Uy lo[u]
#define Uz X!w.q8)Vi Ya
#define U0 J G>
#define U1 )if(
#define U2 a,b)
#define U3 ++I
#define U4 E u:zy[v]
#define U5 end
#define U6 S((
#define U7 Xo*Xj
#define U8 hj[v]
#define U9 u,v)
#define Wa x2.p.Xb
#define Wb Yk<x.n;i++
#define Wc U[g-1],v=U[g]R
#define Wd N-1
#define We =0;E
#define Wf qw.nj()
#define Wg Yg){Q(a<0||b<0)?
#define Wh E v
#define Wi 0;Y
#define Wj m.p3
#define Wk m.p4
#define Wl )O if(
#define Wm s,qw,m
#define Wn s.zs(D,Xu);
#define Wo 1./K 1.,vn+s.hh)
#define Wp x=U[p1],y=U[p2
#define Wq E Zz
#define Wr ;M
#define Ws W S
#define Wt ~0ULL
#define Wu ;J Zj hm=0x1FFFFu;Wj=U6 n1&hm)
#define Wv back
#define Ww Yl[u]
#define Wx =V1 zr()
#define Wy Xn)if(y6[v]
#define Wz y==x||y==x+1)W
#define W0 Vl,za-1)){v1.tp
#define W1 ;Q
#define W2 (Zj)
#define W3 Zk v)
#define W4 ){P
#define W5 Zw,qc&w
#define W6 ;P
#define W7 S k
#define W8 L L
#define W9 >>16
#define Qa template<class
#define Qb ;}Zy
#define Qc 1;if
#define Qd U.Z0
#define Qe q9&&qf
#define Qf j5.q8
#define Qg p[k]
#define Qh F Z2++v
#define Qi N;++k
#define Qj pair<S,S
#define Qk b=0;b
#define Ql xq[1].vk
#define Qm I p1=D,p2=Xu
#define Qn sv(U2*Xj-X0(U2
#define Qo I Yz=m.j,d=Uk
#define Qp Yl[yf[X1(jc)]]
#define Qq ;Wk=U6 n1 X4+(n2 X4+(n3 X4
#define Qr Wk+=U6 t X4+(z X4)-U6 l X4
#define Qs [i])
#define Qt w.zi(m)
#define Qu K 0.,yr.z5-wx)-vu-1.e-12
#define Qw ==0
#define Qx (Y
#define Qy X7-1]
#define Qz ]X v<0)W
#define Q0 Yc,RNG&r,qx&m
#define Q1 v=0;Y2)v=v*10
#define Q2 Zi Zv Z1<q Z4;i++)for(P
#define Q3 {Q
#define Q4 )X
#define Q5 Ze G
#define Q6 Y4 Y
#define Q7 Y qi
#define Q8 ;copy
#define Q9 std::move
#define Ja i+1
#define Jb qb[Xw
#define Jc qe*q3
#define Jd zj,Vl
#define Je p+x,Yx*y)
#define Jf S(jw Qs,Xe(lo Qs,Xe(hi Qs
#define Jg ;Zj e=qb[x][y
#define Jh -U6 o1 X4+(o2 X4+(o3 X4
#define Ji Uv-D,y=Uk-Uv,t L X x
#define Jj qx m X!ki(Wm)Vf d=xz(s
#define Jk X t>qi)Yt Y q0=(t-q7)
#define Jl jd>=0?jd:vd[X8&4095]/zj
#define Jm sizeof
#define Jn reverse
#define Jo qx m
#define Jp }CW Y3
#define Jq };Zs
#define Jr Z 1.,
#define Js D=a;Uv
#define Jt ky.wr(s
#define Ju w.zo(s
#define Jv Zi Zv Z1<Zt)N*N;i++)SR
#define Jw 0x9e3779b97f4a7c15ULL
#define Jx -Yh
#define Jy SR[Zt)a*N+b]
#define Jz Yb I Yz=Xu,gm=b-a,gn
#define J0 Wj+=U6 t&Xr+(z&Xr)-U6
#define J1 __builtin_popcountll
#define J2 begin
#define J3 I v
#define J4 S u
#define J5 Ze H
#define J6 -Yn
#define J7 K 0
#define J8 Zh<Y
#define J9 0;if
#define Ka U[c
#define Kb Yc,X6
#define Kc Yw-S
#define Kd V6-S
#define Ke jw[u]
#define Kf 1]:N
#define Kg E t=0;t
#define Kh xq[0].vk
#define Ki w[Zt)a*n
#define Kj p7+(b-a)
#define Kk Xz*v.e+v.ca
#define Kl w=0;w<hg;w++
#define Km u=0;u<N;++u
#define Kn t,Yx*x)Ux{Uf t,Je;Uq
#define Ko 56&15)<ye&&na)u=j3[(
#define Kp ;Wn s.Ve;Vo w.jq(s,m
#define Kq TL*
#define Kr b-1
#define Ks )O P
#define Kt ;k++)
#define Ku zf,v)
#define Kv &&Vb>=4
#define Kw (s,w
#define Kx [t-1]
#define Ky (zb&8191)Qw
#define Kz Zh<pair<string,G>>
#define K0 pc[x]+vq[y]
#define K1 ++va){Vz Uh qg=-1e6
#define K2 Qx)Gi*Xo;hc=Qx)Ei*Xo
#define K3 U6 o1&hm)+(o2&hm)+(o3
#define K4 {Uf t,p,Yx*x);Uq,Je
#define K5 W V5=2;Js=b;Xu=d-1
#define K6 ;J0 l&Xr+(h&Xr);Qr+
#define K7 Vx+D,x=Ji<y)K4;Uf p
#define K8 __builtin_popcount
#define K9 }Q
#define Ha e.to
#define Hb 0;S
#define Hc 1)F
#define Hd U[a
#define He ]+qb
#define Hf i,j
#define Hg w.qu
#define Hh wu.n
#define Hi qw.s
#define Hj Zq>=qi
#define Hk kn.Zk{
#define Hl a<0||b
#define Hm array<ll,3
#define Hn &&!(zb&
#define Ho vd[r.Vm*p7
#define Hp (k<64?a:b)
#define Hq Xx X xz(s,m,1)>V8
#define Hr i=Wd;i>=0;i--Vt=y8
#define Hs Ul+Uj,s.Gi+Wj,s.Ei
#define Ht T!(k&3)&&Zq>jp)Yt
#define Hu g[q[i]]U1 e.ff>V8&&
#define Hv [i]-pc[j]:q1[Up-vq
#define Hw ;Zj l=sr(x,v),h=sr
#define Hx ,z=sr(y,v)K6(h X4)
#define Hy ((v>=B0)-(u>=B0)))
#define Hz vf(B0-1,B0);v2(a-1
#define H0 s);xl();f3(qf);z6(
Zs RNG{Zo s;explicit RNG(Zo x):s(x?x:88172645463325252ULL){}Zo Vq{s^=s<<13;s^=s>>7;s^=s<<17;Q s;}Y nj()Q3(Vq>>11)*(1./9007199254740992.)Vv qh(S n)Q3 V1(((Vq Uu*(Zo)W2 n)Uu;}};Ze J char*envs(J char*k,J char*d){J char*v=getenv(k)W1 v?v:d Xp Vc IN;Ze Zv IP=0;Y3 nk(){IN.V2(1<<22);Zv zz=0 Zi;;T zz==IN Z4)IN.V2(IN Z4*2);Zv r=fread(IN.data()+zz,1,IN Z4-zz,stdin)X r==0)Yt zz+=r;}IN.V2(zz);IN.Zk 0);}Y3 w8(){Ys Xi&&(Xi==' '||Xi=='\n'||Xi=='\r'||Xi=='\t'||Xi=='\v'||Xi=='\f'))IP++Xp ll zr(){w8();ll Q1+Vn;Q v Xp Zj uu(){w8();Zj Q1+W2 Vn;v*=1000;if(Xi=='.'){IP++;Zj zn=100;Y2){v+=zn*W2 Vn;zn/=10;}K9 v Xp Y fi(){w8()V Q1+Vn X Xi=='.'){IP++V f=.1;Y2){v+=Vn*f;f*=.1;}K9 v;}Xk N;Ze ll L0,B;Ze J8>Qv;Ze Zh<ll>hj,jw,t6;Ze Zh<Zj>SR;Ze Zh<G>>xr,zy;Q5>lo,hi;Xs vn,h3;Y4 Zj sr Wg 0u:Jy;}Q6 sv Wg.0:Qx)(Jy&0x1FFFFu)*Xo;}Q6 rv Wg.0:Qx)(Jy X4*Xo;}Q6 w9(Y hh)Q3 h3==0?.0:log(K vn+hh,V8))Xp Y q3=1.;Q6 uv(Y hh,Y qo,Y dG T h3==0)Q.0;if(qo>1.||vn+hh+dG<1.)Q w9(hh+dG)-w9(hh)V x=dG*qo;if(x>=.05||x<=-.05)Q w9(hh+dG)-w9(hh)W1 x*(1.-x*(.5-x*(1./3.-x*.25)));}Q6 ma(Y z Uh zc=z>-20.?z:-20.;zc=zc<.0?zc:.0;int32_t ks=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Uf&r,&ks,Jm r)V v=z>-20.?Qx)r:.0;Q z>=.0?1.:v Xp H x9;Ze ll ph;Ze ll z3(U0&p){ll y7=0,c=ph;E a:p){c+=jw[a]*y7;y7+=hj[a];K9 c;}Y3 m6(U0&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N Kt{Zj v=SR[Zt)Qg*N+p[Ue];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y3 gd(U0&p,Y&hh,Y&hc){ll Gi,Ei;m6(p,Gi,Ei);hh=K2 Xp Y mb(U0&p Uh hh,hc;gd(p,hh,hc)W1 w9(hh)-Qx)z3(p)/Qx)B-.002*hc Xp H q5(U0&p T(S)p Z4!=N)W G>qz(N,-1)Ut T Qg<0||Qg>=N||qz[Qg]!=-1)W qz[Qg]=k;}Wq{if(qz[u]<Uy||qz[u]>V7)W E Us U1 qz[u]>=qz[v])W}Ya}Zs Data{S o,p;Xe e,l;};Ze Data fj L;Q5>y8;Xk pj=0;Ze Zh<Zo>pk,pb;V9 fk Yg)Q3(pk[Zt)a*pj+(b>>6)]>>(b&63))&1ULL;}V9 fl Yg){J Zo*da=&pb[Zt)a*pj],*ab=&pk[Zt)b*pj]F w=0;w<pj;++w)if(da[w]&ab[w])Ya W}V9 pl Yg)Q3 a!=b&&!fk(U2&&K lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!fl(U2;Jp vo(){G>pn(N,0)F Zz E Us)pn[v]++;y8.clear();G>st;Wq if(!pn[u])st.Zk u);Ys!st.Xb Vt=st.Wv();st.pop_back();y8.Zk u)F Us U1--pn[v]Qw)st.W3 Vv hg=(N+63)/64;pj=hg;Zh<Zo>fm(Zt)N*hg,0),e6(Zt)N*hg,0)F Hr[i]F Us){fm[Zt)u*hg+v/64]|=Ua(v%64)F Kl)fm[Zt)u*hg+w]|=fm[Zt)v*hg+w];}}Xq J3=y8[i]F u:zy[v]){e6[Zt)v*hg+u/64]|=Ua(u%64)F Kl)e6[Zt)v*hg+w]|=e6[Zt)u*hg+w];}}pk=e6;pb=fm;P m7=[&](J Zh<Zo>&bs,J4){G>up;E Kl){Zo x=bs[Zt)u*hg+w];Ys x I b=Y1(x);up.Zk w*64+b);x&=x-1;}K9 up;}F round=0;round<4;round++){H k5=Zl E Hr[i];G>d=m7(fm,u)X d.Xb)O G>hs;Wh:d)hs.Zk X5);sort(hs.Z0,hs.Uw)R qg=V7 Zi Zv k=0;k<hs Z4 Kt qg=Z qg,hs[k]-V1(k+1)Q4 qg<V7){V7=qg;k5=Yv}}Xq J3=y8[i];G>a=m7(e6,v)X a.Xb)O G>ls;E u:a)ls.Zk Uy);sort(ls.rbegin(),ls.rend())R qg=Vg Zi Zv k=0;k<ls Z4 Kt qg=K qg,ls[k]+V1(k+1)Q4 qg>Vg){Vg=qg;k5=Yv}M!k5)Yt}}J5 np(J Vc&pr,S q7,G>*up=nullptr){G>pn(N,0)F Zz if(!pr[u])E Us)pn[v]++;Zh<G>>mc(N+1);priority_queue<Qj>,Zh<Qj>>,greater<Qj>>>y9;P m8=Yf v,W7 T Vg<=k)y9.push({X5,v});Yj mc[Vg].W3;}F Zz if(!pr[u]&&pn[u]Qw)m8(u,q7)F k=q7;k<N Kt{Wh:mc[k])y9.push({X5,v});mc[k].clear(Q4 y9.Xb)W P[h,v]=y9.top();y9.pop(Q4 h<k)W if(up)up->W3 F w:xr[v]U1--pn[w]Qw)m8(w,k+1);}Ya}Qa fn,class gf>Q5>k6(fn ps,gf gg){G>pt(N),e3(N),ja;Vc pr(N)Qh){pt[v]=zy[v]Z4;++e3[X5];}Ye<Qi I qk=0,ck=k Zi;ck<N;++ck){qk+=e3[ck]X qk>=ck-k+1)Yt}S qg=-1,zf=k?ja.Wv():-1;Y qv=-Z9 Qh T pr[v]||pt[v]||Vg>k||X5>ck||X5<k Vf x=ps(Ku X x>qv){qg=v;qv=x;}M qg<0)Q{};ja.Zk qg);pr[qg]=1;--e3[hi[qg]]F v:xr[qg])--pt[v];gg
(qg);K9 ja Xp G>kt(J function<Y(S,S)>&ps)Q3 k6(ps,[]V1{})Xp G>ji(U0&nq){G>jy(N)Ut)jy[nq[k]]=k;Q kt(Yf,Uo-Qx)jy[v];})Xp Y pw=1.;Q6 fo Yg)Q3 sv(U2-.002*pw*rv(U2 Xp Y zq(Uo U8==0?1e18:Qx)Un/Qx)U8;}Zs cl{Zs hc{S to;Y ff;S yd;};Zh<Zh<hc>>g;G>nf,it;explicit cl(S n):g(n),nf(n),it(n){}Zy k4 Yg,Y c){g[a].Zk{b,c,V1 g[b]Z4});g[b].Zk{a,0,V1 g[a]Z4-1});}H bfs(S s,S t){fill(nf.Z0,nf.Uw,-1);nf[s]=0;G>q{s}Q2&e:Hu nf[Ha]<0){nf[Ha]=nf[q[i]]+1;q.Zk Ha);K9 nf[t]>=0;}Y e7(S v,S t,Y f T v==t)Q f;E&i=it[v];i<V1 g[v]Z4;i++){hc&e=g[v][i]X e.ff>V8&&nf[Ha]==nf[v]+1 Uh d=e7(Ha,t,Z f,e.ff)Q4 d>V8){e.ff-=d;g[Ha][e.yd].ff+=d;Q d;}}K9 0;}Y v6(S s,S t Uh f=0;Ys bfs(s,t)){fill(it.Z0,it.Uw,0);Ys Y d=e7(s,t,1e300))f+=d;K9 f;}Vc md(S s){Vc ku(g Z4,0);G>q{s};ku[s]=1 Q2&e:Hu!ku[Ha]){ku[Ha]=1;q.Zk Ha);K9 ku;}};Q5>vz(J Vc&m9){G>zg(N,0)F Z2 v++U1 m9[v])U4 U1 m9[u])zg[v]++;priority_queue<pair<Y,S>>pq;Xn)if(m9[v]&&!zg[v])pq.push({zq(v),-v});G>up;Ys!pq.Xb J3=-pq.top().Xd;pq.pop();up.W3 F w:xr[v]U1 m9[w]&&--zg[w]Qw)pq.push({zq(w),-w});K9 up;}CW Q5>wb(Q7){Vc y6(N,1)R k7=N;G>up;Ys k7>0&&Zq<qi){G>ta;Wy){H ok=Yv U4 U1 y6[u]){ok=Zl Yt}if(ok)ta.W3 Vv wc=-1;Wh:ta)if(U8==0){wc=v;Yt}if(wc>=0){up.Zk wc);y6[wc]=0;k7--;O}S tb=ta[0]F v:ta)if(zq(v)>zq(tb))tb=v;Vc A(N,0);A[tb]=1;Y vp=zq(tb),zn=1;Wy)zn+=Un+vp*U8 F e8=0;e8<40;e8 U3 s=N,t=N+1;cl d(N+2)V qz=0;Wy Uh w=Un-vp*U8 X w>0){d.k4(s,v,w);qz+=w;}Xh w<0)d.k4(v,t,-w)F u:zy[v]U1 y6[u])d.k4(v,u,1e300);}Y f=d.v6(s,t)X qz-f<=1e-9*zn)Yt Vc zh=d.md(s),hl(N,0)V sp=0,so=Hb gh=0;Wy&&zh[v]){hl[v]=1;sp+=Un;so+=U8;gh++Wr!gh||so<=0)Yt Y nl=sp/so;if(nl<=vp*(1+V8))Yt vp=nl;A=hl;}G>part=vz(A)F v:part){up.W3;y6[v]=0;k7--;}M k7>0)Wh:vz(y6))up.W3 W1 up;Jp me(Kz>&kn,X6,Q7){Zh<ll>td(N*N),te(N)F Km)Vw){ll uw=K 0LL,U8*Ke-hj[u]*Un);td[u*N+v]=uw;te[v]+=uw;}Xt gi[]={1,4,.3,12,2,.75,.1,30,1.5,6,.5,1000}Zi Y qe:gi T Zq>qi)Yt P jj=te;P qv=Yf zf,Uo fo(Ku/pw-qe*Y(jj[v])/B+.04*Wf/N;}W6 gj=Yf u){Vw)jj[v]-=td[u*N+v];}W6 ja=k6(qv,gj)X q5(ja))Hk"joint",Q9(ja)});}}Q5>mf(J J8>&w,S n,Y sign){Xt INF=Z9;J8>u(n+1,0),v(n+1,0),mg(n+1);G>p(n+1,0),t7(n+1,0);Vc fp(n+Hc i=1;i<=n;i++){p[0]=i;S j0=0;fill(mg.Z0,mg.Uw,INF);fill(fp.Z0,fp.Uw,0);do{fp[j0]=1;S i0=p[j0],j1=Wi zo=INF;Xt*ko=&w[Zt)(i0-1)*n]F j=1;j<=n;j++U1!fp[j]Uh k8=sign*ko[j-1]-u[i0]-v[j]X k8<mg[j]){mg[j]=k8;t7[j]=j0;M mg[j]<zo){zo=mg[j];j1=j;}}Yr<=n;j++U1 fp[j]){u[p[j]]+=zo;v[j]-=zo Ux mg[j]-=zo;j0=j1;}Ys p[j0]!=0);do{S j1=t7[j0];p[j0]=p[j1];j0=j1;}Ys j0);K9 p;}CW Q5>pz(Y&jk I n=N+1;Xt gk=-1e7;J8>w(Zt)n*n,gk)Vj a++)E Qk<N;b++T!pl(U2)O Ki+b]=fo(U2;}Xn T Vg==0)w[Zt)N*n+v]=J9(X5==Wd)w[Zt)v*n+N]=0;}P p=mf(w,n,-1);G>fr(n)F j=1;j<=n;j++)fr[p[j]-1]=j-1;jk=0;Y0<n;a++)jk+=Ki+fr[a]];G>gl(n,-1)W6 cm=[&](){fill(gl.Z0,gl.Uw,-1)R c We s=0;s<n;s++U1 gl[s]<0 I x=s;Ys gl[x]<0){gl[x]=c;x=fr[x];}c++;K9 c;}R e9=cm();Ys e9>1 Uh qg=-Z9 R ba=-1,bb=-1;Y0<n;a++Uh wa=Ki+fr[a]]F b=a+1;b<n;b++U1 gl[a]!=gl[b]Uh g=Ki+fr[b]]+w[Zt)b*n+fr[a]]-wa-w[Zt)b*n+fr[b]]X g>qg){qg=g;ba=a;bb=b;}}}V3(fr[ba],fr[bb]);e9=cm();}G>t8;E x=fr[N];x!=N;x=fr[x])t8.Zk x)W1 t8;}HX Zs qd{G>p,qz;Zh<ll>PO,PP;ll qs=0,Gi=0,Ei=Wi hh=0,hc=0,qo=1.;Zy kv(){hh=K2;qo=(vn+hh>=1.)?(1./(vn+hh)):2. Qb jl(U0&perm){p=perm;qz.Ui,0);PO.Ui+1,0);PP.Ui+1,0);zs(0,Wd);qs=z3(p);m6(p,Gi,Ei);kv()Qb zs(Yp,S c){Yu=a;k<=c Kt{qz[Qg]=k;PO[Ue=PO[k]+hj[Qg];PP[Ue=PP[k]+jw[Qg];}}Y h7(Ub w9(hh)-Qx)qs*q3-.002*hc Vv at(W7 Ub(k<0||k>=N)?-1:Qg;}Jq qx{
S xy=0,a=0,b=0,c=0,p3=0,p4=0,j=0;ll dC=0;};Y4 Zy xh(Yc,qx&m I Yz=Xu;S pa=Xv(a-1),x1=Hd],xb=U[Kr],y1=U[b],yc=Ka],nc=Xv(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc)Wu+(n2&hm)+(n3&hm))-K3&hm))Qq)Jh);ll OA=Vr,PA=Vu,OB=Yh[c+1]Jx[b],PB=Yn[c+1]J6[b];Uj=OB*PA-OA*PB;}V9 qr(Jz=c-b+Qc(gm<=gn){Uc)E y:xr[Y6]I q=Yl[y]X q>=b&&q<=c)W}}Yj{Yu=b;k<=c Kt E x:zy[Y6]I q=Yl[x]X q>=a&&q<b)W}}Ya}V9 uq(Jz=c-b+1;Uc)if(k+gn>hi[Y6])W Yu=b;k<=c;k++U1 k-gm<lo[Y6])W Q qr(Xx;}Y4 Zy mh(Yd I*p=K7+y,Kn+y,p,Yx*x);Uf p,t,Yx*y);}Wn}Y4 Zy ux(Yc,qx&m Qm;S Wp],a=Xv(p1-1),b=U[p1+1],c=U[p2-1],d=Xv(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d)Wu+(n2&hm)+(n3&hm)+(n4&hm))-K3&hm)+(o4&hm))Qq+(n4 X4)Jh+(o4 X4);ll OM=Yh[p2]Jx[p1+1],PM=Yn[p2]J6[p1+1];Uj=(hj[y]-hj[x])*PM+hj[y]*jw[x]+OM*jw[x]-hj[x]*jw[y]-OM*jw[y];}V9 jz(Yb Qm,Wp]F z:xr[x]I q=Yl[z]X q>p1&&q<=p2)W}E z:zy[y]I q=Yl[z]X q>=p1&&q<p2)W}Ya}V9 k9(Yb Qm,Wp]X hi[x]<p2||lo[y]>p1)W Q jz(Xx;}Y4 Zy t9(Yd){V3(U[D],U[Xu]);Wn}Y4 S wd(X6 T N<=1)Q 1;Zo r=X8;Zj hi32=W2(r Uu,lo32=W2 r;S lim=(lo32<3435973837u)?Z Wd,12):(Wd)W1 1+V1(((Zo)hi32*W2 lim)Uu Xp Zh<G>>zd;Q5>ur,j2;Xs pc L,vq L,q1 W8,kp,mi,p5;Xk za;Xs cn W8,ra;Ze ll go W8;Xk gp L,ft L;Y3 mj(){Wq{S l=0,n=0;ll a L;Xn)if(u!=v T fk(U9||X5<=Uy)++l;Xh!fk(v,u)&&Vg<V7)a[n++]=U8*Ke-hj[u]*Un;}sort(a,a+n);ll*p=go[u];p[l]=0;Ye<n;++k)p[l+Ue=p[l+k]+a[k]R x=gp[u]=K l,Uy),y=ft[u]=Z l+n,V7);ll jb=*min_element(p+x,p+y+Hc k=x;k<=y Kt Qg-=jb;}Wq Xn I l=K gp[u],gp[v]-1),r=Z ft[u],ft[v]-1)X l>r){cn[Xw=1e5;O}P f=Yf k)Q3 go[u][k]+go[v][Ue;};Ys l<r I m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yj r=m;}cn[Xw=q3*f(l);}}Y3 kw(Y t){kp=.72;mi=.55;p5=.48;za=4;E Km)Vw)q1[Xw=pl(U9?sv(U9*t-X0(U9-ra*cn[Xw:-1e9;E va=0;va<za;K1,Xd=qg;Yr<N;++j Uh q=va%2?q1[j]Hv[j]X q>qg)Xd=qg,qg=q;Xh q>Xd)Xd=q;M qg<-10)qg=J9(Xd<-10)Xd=qg;Y&x=va%2?vq[i]:pc[i];x=.55*x+.45*(mi*Xd+(1-mi)*qg);}}}Y3 vb(Yc){E va=0;va<2;K1;Yr<N;++j T Yl[va%2?i:j]==1+Yl[va%2?j:i]Vf q=va%2?q1[j]Hv[j];qg=K q,qg)Wr qg<-10 Vf&x=va%2?vq[i]:pc[i];x=(x+qg)*.5;}}}Y3 xl(){zd.Ui,{})Vj++a W4&ko=zd[a]F Qk<N;++b)if(pl(U2)ko.Zk b)R qk=Z 24,S(ko Z4));partial_sort(ko.Z0,ko.Z0+qk,ko.Uw,Yf x,S y)Q3 q1[a][x]-kp*vq[x]>q1[a][y]-kp*vq[y];});ko.V2(qk);}ur.assign(Zt)N*24,0);j2.Ui,0)Vj++a){j2[a]=V1 zd[a]Z4 Q8(zd[a].Z0,zd[a].Uw,ur.Z0+Zt)a*24);}}Zs we{S qm L[16];C char wf L[16][16],xt L[16];Zy uy(){Xq)Yr<qk;j U3 n=0;Ye<qk;k++U1 qm[i][k]>=0&&qm[i][k]!=qm[Up)wf[Up[n++]=k;xt[Up=n;}}S wg(S i,S j,C wh I n=xt[Up;Q n?wf[Up[(wh*n)>>8]:j Vv qk=0,jm=0;Zy gq(Yc){Vz)qm[X7]][jm]=Xv(Ja);jm=(jm+1)&15;qk=Z qk+1,16);uy();}};Ze we qj;Xk zp L,zt L;Xk wi L,j3 L,na;Xk rb,ye;Xs rc,xu;Y3 vr(Kb T N<4)Q;Xs ev L,fu L;Yk+1<N;++i I a=X7],b=X7+1];ev[i]=Qn R fv=0;Yr<Vb;j++)fv+=qj.qm[a][j]==b;wi[a]=fv;ev[i]+=rc*(Xo+40*Xj)*fv/16.;fu[i]=ev[i];}na=0;wi[U.Wv()]=0;Yr<N;j++U1 wi[j]<rb)j3[na++]=j;S rd=((Wd)*58)/100;Ug(fu,fu+rd,fu+(Wd))V thr=fu[rd]R q7=0;Vz T Ja==N||ev[i]<thr||i-q7+1>=16||!Y7(16)){Yu=q7;k<=i;++k){zp[Y6]=i-k+1;zt[Y6]=k-q7+1;}q7=Ja;}}}Xk yf L,jc=0;Xs tf L;Y3 p6(Yc){Ze pair<Y,S>z5 L;S n=0;Ye+1<Qi I a=Y6,b=U[Ue V v=Qn;z5[n++]={v-K v,tf[a])-p5*vq[b],a};}jc=K 1,Z n,N/10));Ug(z5,z5+jc-1,z5+n);Yk<jc;++i)yf[i]=z5[i].Xd Xp H ki(Kb,qx&m,C qf=0){Zo r0=X8;Zj b0=W2(r0 Uu,b1=W2 r0;if(N>=5&&b0<(qf?3650722201u:2018634629u)I x=V1(((Zo)b1*W2 N)Uu,y;{Vp xb=Yl[yf[(
(b1 W9)*W2 jc)W9]],msk=-V1((jc!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vp px=U[x];J Zj cs=Z qf?qf:24u,W2 j2[px]);Zo r1=X8 R yg=J9(qf Kv&&(r1 Uu<1073741824u J3=qj.qm[px][Y7(Vb)Qz y=X2;}Xh!cs||W2(r1 Uu<687194767u)y=V1(((Zo)W2 r1*W2 N)Uu;Yj{Zj k1=1u+W2(((Zo)W2 r1*cs)Uu R tg=ur[Zt)px*24+Y7(V1 k1)];y=Yl[tg&0xFFFF];yg=tg W9;M Wz Zo r2=X8 R glim=(qf||W2(r2 Uu<2576980378u)?Z 6,N):N;S vm=1+V1(((Zo)W2 r2*W2 glim)Uu;J H lt=x<y;H sd=(r2&1ULL)!=J9(yg&&((r2>>40)&3ULL))sd=(yg==2)X qf&&((r2>>42)&7ULL)<3ULL I clen=sd?zp[U[y]]:zt[px];vm=clen Vv a1=sd?x+1:J7,x-vm+1),b1p=sd?y:x+1,c1=sd?Z Wd,y+vm-1):y-1;S b2=sd?Z x,y+vm):K y+1,x-vm+1);V5=0;D=lt?a1:y;Uv=lt?b1p:b2;Xu=lt?c1:x;xh(Xx;Ya}if(N>=3&&b1<1073741824u I p1=Y7(N),d=1+wd(qw),p2=p1+d;if(p2>=N)W V5=1;D=p1;Xu=p2;Uv=-1;ux(Xx;Ya}Zj rl=W2(X8 Uu R zz=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)zz=4+Y7(5)R d=wd(qw),i=Y7(N);J H fw=(X8&1ULL)!=0;V5=0;D=fw?i:i-d;Uv=fw?i+zz:i;Xu=fw?i+zz+d-1:i+zz-Qc(D<0||Uv<=D||Xu<Uv||Xu>=N)W xh(Xx;Ya}V9 four(Kb,qx&m,S qp,S wj){Zo r=X8 R x=Y7(N),y X(r&7)<2&&jc)x=Yl[yf[Y7(jc)]]R u=U[x]X(r&24)&&j2[u])y=Yl[ur[24*u+Y7(1+Y7(Z 12,j2[u])))]Xm];Xh(r&32)Kv J3=V0[Y7(Vb)Qz y=X2 Ux y=Y7(N)X Wz Yp=Z x+1,y),c=K x+1,y)R p=1+Y7(qp),q=1+Y7(qp)X(r&192)Qw)p=zp[U[y]],q=zt[u]X((r>>12)&15)<(C)wj)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Ux b=a+p,d=c+q;if(Hl>=c||d>N)K5;m.j=c;P co=Vy I x=Xv(i-1),y=Xv(j-1),v=Xv(i),w=Xv(j)Hw(y,w),t=sr(x,w)Hx;};co(a,c);co(b,d);Uj=(Yh[d]Jx[b])*(Yn[c]J6[a])-(Yn[d]J6[b])*(Yh[c]Jx[a]);Ya}V9 wk(Yb Qo;Uc)Wh:xr[Y6]U1 X2>=b&&X2<d)W Yu=c;k<d Kt Wh:zy[Y6]U1 X2>=b&&X2<c)W Ya}V9 fx(Yb Qo;Uc)if(k+d-b>hi[Y6])W Yu=c;k<d;k++U1 k+a-c<lo[Y6])Ws v7=d-c-(b-a)X v7)Yu=b;k<c;k++U1 k+v7<lo[Y6]||k+v7>hi[Y6])W Q wk(Xx;}Y3 fa(Yd Qo;S p7 L;P p=Vx Q8(p+a,p+b,p7)Q8(p+c,p+d,Kj);Uq+a+(d-c),p+b,(c-b)*Yx)Q8(p7,Kj,p+d-(b-a))Q8(Kj,Kj+(d-c),p+a);s.zs(a,d-1);}V9 jo(Yb)Q3 V5==2?fx(Xx:V5==0?uq(Xx:k9(Xx;}Y4 Zy xf(Yd T V5==2)fa(Xx;Xh V5==0)mh(Xx;Yj t9(Xx;s.Ve;Vo}Q6 xz(Yb,S uz,Y qe=1. T uz==0)Q-Qx)Uj*q3;Xt v=uv(s.hh,Xj,Qx)Wj*Xo)-qe*Qx)Uj*q3-Qx)Wk*2e-6;Q(Ul+Uj>B&&Uj>0)?-Z9:v Xp Y p8(Kb,S uz Uh mk=Hb gh We it=0;it<4000&&gh<600;it++){Jj,m,uz)X d<0&&isfinite(d)){mk+=-d;gh++;}K9 gh?(mk/gh)/.9:1e-6 Xp qd x2;Xs x3=-Z9;Y3 ql(Yc T Ul>B)Q;Y f=s.h7(Q4 f>x3){x3=f;x2=s;}}Y3 wl(Zw,X6,Q7){qd p9=s;Y T0=p8(s,qw,0),h5=T0,zj=1./h5,q7=Zq Zi long it=0;Ul>B;it++T(it&255)Qw Uh t=Zq Jk/K 1e-9,qi-q7);h5=T0*pow(1e-4,q0);zj=1./h5;}Jj,m,0)X d<0&&Wf>=ma(d*zj)Wl!jo(Xx)O xf(Xx X Ul<p9.qs)p9=s;}s=Q9(p9);}Zs qc{Ze Y8 qy=1000000;H zu=Zl S q8=0,qu L={},hk L,zk L;alignas(32)Xe re[528]{},rf[528]{},q1[528]{};Zy gr(Yc){Ye<Qi I&w=zk[Y6];w=Xl w+(hk[k]?2:-1),4,20);}jl(s);Ye<Qi)qu[Ue=qu[k]+hk[k];q8=qu[N];}Xk qt(S v,W7)Q3 K{0,Vg-k,k-X5})Qb pd(Yc,W7 J3=Y6;re[k]=Vg-k;rf[k]=k-X5;q1[k]=zk[v];hk[k]=q1[k]*qt(v,k)Qb jl(Yc){Ye<Qi)pd(s,k)Vv zi(J qx&m Ub q8?qu[Uk]-qu[D]:0;}using h6=Xy __attribute__((__vector_size__(16)));Qa ml>H fg(S km,S to,S sh,S&q2,ml&x4)J{if(km>to)Ya S i=km;Ze J h6 id={0,1,2,3,4,5,6,7};h6 mk{},wc{}W6 gs=[](J Xe*p){h6 v;Uf&v,p,Jm v)W1 v;}Zi;i<=to;i+=8){h6 x=gs(re+i)-Xy(sh),y=gs(rf+i)+Xy(sh);h6 d=x>y?x:y;d=d>wc?d:wc;if(i+7>to)d&=id<=Xy(to-i);h6 jp=d>Xy(8)X __builtin_memcmp(&jp,&wc,Jm jp))W mk+=d*gs(q1+i);}q2+=mk[0]+mk[1]+mk[2]+mk[3]+mk[4]+mk[5]+mk[6]+mk[7]W1!x4(q2);}Qa ml>S zo(Yb,S j4,ml x4)J{if(zu)Q 0;J Yi=Xu;if(V5==2 I j=m.j,d=c+1,z=-j4 X!fg(a,Kr,d-b,z,x4
)||!fg(j,c,a-j,z,x4)||!fg(b,j-1,d-j-b+a,z,x4))Q qy;Q z;M V5 I Vh[c],u=qt(x,c),v=qt(y,a)X K U9>8)Q qy;Q q1[a]*u+q1[c]*v-hk[a]-hk[c]Vv q2=-j4;if(rf[a]+c-b+1>8||re[b]+b-a>8)Q qy X!fg(a,Kr,c-b+1,q2,x4)||!fg(b,c,a-b,q2,x4))Q qy;Q q2 Qb jq(Yb,S q2 T zu)Q;Vp gt=q8;q8+=q2;J Yp=D,c=Xu;if(V5==1){pd(s,a);pd(s,c)Ux Yu=a;k<=c;++k)pd(s,k)X q8){Yu=gt?a:0;k<=(gt?c:Wd);++k)qu[Ue=qu[k]+hk[k]X gt&&q2)Yu=c+2;k<=N Kt qu[k]+=q2;}}};Xs rg;Ze Xt wm=.253,rh=1.29,mo=1.16;Ze Xt drop=2.4;Y3 fy(Yc,J4 I i=Ww,qk=Wi r=1./(Vd)V z5[24],zn=.002+100.*Xj;S*ko=ur.data()+24*u;Wh:zd[u]I j=X2,p=Xv(j-1)V wn=sv(U9*Xj-X0(U9,lost=sv(p,v)*Xj-X0(p,v)R dv=Um(v,i+(i<j)),du=Um(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yh[j]Jx[Ja],pm=Yn[j]J6[Ja];dCv=U8*pm-Un*om;dCu=om*Ke-pm*hj[u]Ux{ll om1=Yh[Ja]Jx[j+1],pm1=Yn[Ja]J6[j+1],om2=Yh[i]Jx[j],pm2=Yn[i]J6[j];dCv=om1*Un-pm1*U8;dCu=hj[u]*pm2-Ke*om2;}Y ri=zn*Z.5,.06*dv)+Xl.65*Y(dCv)*q3,-.5*zn,2.*zn)V rj=zn*Z.5,.06*du)+Xl.65*Y(dCu)*q3,-.5*zn,2.*zn)R tg=((ri<=rj?2:1)<<16)|v;Y ti=p<0?0:lost-pc[p]V qv=wn-rg*cn[Xw-p5*ti-(1-p5)*vq[v]*kp-Z ri,rj)-zn*(.25*abs(i-j)/N)X p>=0)qv-=xu*zn*(wi[p]/16.)X v==zd[u].Xf())qv+=.35*zn;Y z=wn*r,reg=z-(vq[v]+pc[u])*r,di=abs(Ja-j),rk=r*cn[Xw V pu=dCu*(r*q3),pv=dCv*(r*q3)V ua=Xl Z pu+.1*du,pv+.1*dv),-1.,3.)V j5=.29*Z 8.,.2*Z du,dv))-.74*Jr.2*du)-.54*Jr.2*dv)V j6=1.9*z+3.02*reg-1.16*K 0.,reg)-1.18*ti*r-1.37*Jr rk);j6+=j5-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zd[u].Xf());j6-=rh*(p>=0?wi[p]/16.:0.);j6-=mo*(.39*Xl pu,-1.,3.)+.25*Xl pv,-1.,3.)-.24*Xl Z pu,pv),-1.,2.)+.71*ua+.51*Xl ua,0.,2.));qv=(1.-wm)*qv*(r*4.9)+wm*j6-drop*(Ja==j)R k=qk++;Ys k&&z5[k-1]<qv){z5[k]=z5[k-1];ko[k]=ko[k-1];--k;}z5[k]=qv;ko[k]=tg;}}Xs vc(Yc Uh mk=.0;Vw)mk+=abs(Y(U8)*Yn[N]-Y(Un)*Yh[N])*q3;Q Xl.003*N/(mk+.1),.45,4.);}Xk yh L[32],fz[25][32];Ze Zj qb W8;Y3 f2(J4,C sh I cs=Z sh,(C)j2[u]);Yk<32;++i I h=fz[cs][i];yh[u][i]=cs?ur[u*24+h]:u;}}Y3 f3(C sh){Yk<=N;i++)qb[i][N]=qb[N][i]=0;Yu=1;k<=24;++k Uh rm=0,g=Hb j We i=1;i<=k;++i)g+=1./i;Yk<k;++i){rm+=g/k;g-=1./(Ja);Ys j<32&&(j+.5)<32*rm)fz[k][j++]=i;}}E Km){f2(u,sh)Qh)Jb=(sr(U9&Xr+((sr(U9 X4<<19);}}Xk f4=2,GAP=6,f5=3;V9 rn(Kb,qx&m){Zo r=X8 R u=U6 Zo(Zj(r))*N)Uu X S(r>>Ko(r W9 Xm)*na)W9];Xh(r&3)Qw&&jc)u=yf[((r W9 Xm)*jc)W9]R id=0,x=Ww,e=yh[u][(r>>35)&31]R v=e Xm;if(U6 r>>47)&7)<f4 Kv){id=((r>>56)*Vb)>>8;v=V0[id]X v<0||Xv(x+1)==v){id=qj.wg(u,id,(r>>4)&255);v=V0[id Qz}e=v Vv y=X2 X Wz H zg=x<y;H zh=((e W9)&&((r>>40)&3))?H(e X4:H(r>>42&1)R vm=1+U6(r>>50 Xm)*GAP)>>14)X U6 r>>43)&7)<f5)vm=zh?zp[v]:zt[u];{if(zh?(x+S(zg)<Vg-8||x+S(zg)>X5+8):(y-S(zg)<Uy-8||y-S(zg)>V7+8))W M!(e W9)&&f4>S(r>>47&7)Kv I cp=id;vm=Qc(zh){Ys y+vm<N&&qj.qm[U[y+vm-1]][cp]==U[y+vm])++vm Ux{Ys x>=vm&&qj.qm[U[x-vm]][cp]==U[x+1-vm])++vm;}}S z=zh?y+vm:x+1-vm;Yp=D=zg?Z x+1,J7,z)):y;S b=Uv=zg?(zh?y:x+1):Z x,K y+1,z))R c=zg?K y,Z N,z)):x+1;Xu=c-1;S i=a?Hd-Kf,j=U[Kr],k=Ka-1],A=Hd],hk=U[b],hl=c==N?N:Ka];Zj g=qb[i][hk He[j][hl He[k][A],h=qb[i][A He[j][hk He[k][hl];Wj=S(g&Kc(h&Yw;Wk=S(g Kd(h V6;Uj=(Yh[c]Jx[b])*(Vu)-(Yn[c]J6[b])*(Vr);Ya}Xk pe L[6],xc L,mp;Xs ro,kj;Ze Xe ub W8;Y4 S uc(Yc,Yp,S c Vt=Hd-1],v=Ka-1],Vh[c]W1 ub[u][y]+ub[v][x]-ub[u][x]-ub[v][y];}Y3 wo(Yc,J4 I a=Ww+1,n=0,k[6]X a<N)E z=0;z<j2[u];z U3 b=Yl[ur[24*u+z]Xm]R d=abs(b-a)X!b||d<2 Xc v=U[Kr],Vh[b]R A=Um(x,b)+Um(y,a)R B=Um(u,Kr)+Um(v,a-1)R g=uc(s,U2-S(ro*28000*Qx(d)/N+.16*Z 9,Z A,B)))Q4 n>=6&&g<=
k[5]Xc t=Z n,5);Ys t&&k Kx<g)k[t]=k Kx,pe[u][t]=pe[u]Kx,--t;k[t]=g;pe[u][t]=y;n=Z 6,n+1);}xc[u]=n;}V9 rp(Q0,S qp,S wj Vt=X1(N),x=Ww+1 X!xc[u]||x>=N)Ws y=Yl[pe[u][X1(1+X1(xc[u]))]]X x>y)V3(x,y)X!x||x+1>=y)W Yp=0,b=0,c=0,d=Wi qg=-1e99;Yr<mp;j++){Zo w=r.Vq R i=1+U6(w Uu*qp)Uu R k=(w&15)<(C)wj?i:1+U6(w>>8 Xm)*qp)W9)R A=x-(w&16?i:0),hl=y-(w&16?k:0),B=A+i,hk=hl+k X!A||A<0||B>=hl||hk>=N Xc f=w&16?uc(s,A,hl):uc(s,B,hk);ll qs=(Yh[hk]Jx[B])*(Yn[hl]J6[A])-(Yn[hk]J6[B])*(Yh[hl]Jx[A])V q=f-qs*kj;if(q>qg)qg=q,a=A,b=B,c=hl,d=hk,Uj=qs;M!a)K5;m.j=c;P k4=Vy I x=Qy,y=U[j-1],v=X7],w=U[j]Hw(y,w),t=sr(x,w)Hx;};k4(a,c);k4(b,d);Ya}Xs vd[4096];Xk f6,f7;V9 fan(Q0,Y zj,Y qe,Y rq,Y&jd){Zo a=r.Vq,b=r.Vq R u=U6 Zo(Zj(a))*N)Uu X S(a>>Ko(a W9 Xm)*na)W9];Xh!(a&3)&&jc)u=yf[((a W9 Xm)*jc)W9]R i=Ww+1,e=yh[u][a>>35&31],v=e Xm;if(S(a>>46&7)<f4 Kv){v=V0[(a>>56)*Vb>>8 Qz e=v Vv j=X2 X i==j||i-1==j)W H zh=e W9&&(a>>40&3)?H(e X4:H(a>>42&1)X zh?Um(v,i-(i>j))>8:Um(u,j-(i<=j))>8)Ws x=i==N?N:X7],y=!j?N:U[j-1];ll q=Yh[j]Jx[i],p=Yn[j]J6[i]V he=q3*qe*p,h2=q3*qe*q;S vm=S(a>>43&7)<f5?(zh?zp[v]:zt[u]):1+U6(a>>50)*f7)>>14)R mn=i<j?(zh?j+1:0):j+1,mx=i<j?(zh?N:i-1):i-Qc(mn>mx)Ws k=zh?Z mx,j+vm):K mn,i-vm);Zj l=Jb,h=qb[u][x He[y][v];Xt zn=Xj*Xo;Y th=1/zj,qg=Hb f8=-1;Kg<f6;t U3 w=k+(zh?t:-t)X w>mx||w<mn)w=zh?mn+t-1:mx-t+Qc(w<mn||w>mx)Yt S o=w?U[w-Kf,d=w<N?U[w]:N;Zj ge=l+qb[y][d He[o][x],j4=h+qb[o][d]R dg=S(ge&Kc(j4&Yw,dr=S(ge Kd(j4 V6 V zx=vd[b&4095]*th;Y z=rq+dg*zn-dr*2e-6-(Yh[w]Jx Qs*he+(Yn[w]J6 Qs*h2+zx;if(z>qg){qg=z;jd=zx;f8=w;Wj=dg;Wk=dr;Yt}b>>=12;M f8<0)W k=f8;D=Z{Hf,k});Xu=K{Hf,k})-1;Uv=i+j+k-D-Xu-1;Uj=(Yh[k]Jx Qs*p-(Yn[k]J6 Qs*q;Ya}Xk wp,yl;J5 lift(Yd,qc&w,Y zx,Yy,RNG&r I Yz=Uk;H qn=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)W Zo rr[8]={}W6&ko=qn?pb:pk;P k4=Yf v W4*p=&ko[pj*v]F z=0;z<pj;z++)rr[z]|=p[z];}R l=qn?b:a,h=qn?c:b;Yu=qn?a:b;k<(qn?b:c)Kt k4(Y6)R p L,t L,n=0,f=0;H ym=yl&&X1(16)<yl;S kx=-1;E d=0;d<h-l;d U3 k=qn?l+d:h-d-1,x=Y6;H f9=rr[x>>6]>>(x&63)&1 X!f9&&ym&&k==kx){f9=Yv k4(x)Wr f9 T n>=wp)W t[n++]=x;if(ym&&((qn?zp[x]:zt[x])>1))kx=k+(qn?1:-1)Ux p[a+f++]=x;M!n||!f)W if(qn){copy(Qd+a,Qd+b,p+a+f)Q8(t,t+n,p+c-n)Ux{Jn(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Q8(Qd+b,Qd+c,p+a+n)Vv dg=0,de=0,zo=-Qt,u=Xv(a-1),v=u;ll po=Yh[a],dc We i=a;i<=c;i U3 x=i==c?Xv(c):p[i],y=Xv(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xr-S(k&Xr;de+=S(j X4-S(k X4;u=x;v=y;if(i==c)Yt S d=Um(x,i)X d>8)W zo+=d*w.zk[x];dc+=(po-Yh[Yl[x]])*jw[x];po+=hj[x]Wr Ul+dc>B||dg*U7-de*2e-6-qe*dc*q3+zx<=qa*zo)W copy(p+a,p+c,Qd+a);s.zs(a,c-1);Ul+=dc;s.Gi+=dg;s.Ei+=de;s.kv();w.jq(s,m,zo);Ya}Xs u0[65536],cq,u1;Xk rs,cr;J5 bc(Q0,Y zj,Yy,Y&jd I a=(jc&&X1(4)Qw)?(Qp+1)%N:X1(N)R zz=Z N-a,X1(16)<cr?zp[Hd]]:1+X1(rs))R b=a+zz,Vh[Kr],ng=0,nh=N-zz;E i=a;i<b;i++Vt=X7];ng=K ng,Uy-i+a);nh=Z nh,V7-i+a)F v:zy[u]U1 X2<a)ng=K ng,X2+Hc Us U1 X2>=b)nh=Z nh,X2-zz)Wr ng>nh)Ws l=Xv(a-1),h=Xv(b)W6 qv=Vy){Zj z=sr(Hf)W1 S(z&Xr*Xj*Xo-S(z X4*2.e-6;}V kp=Jc*(Vu),ct=Jc*(Vr)V c0=qv(l,x)+qv(y,h)-qv(l,h)-kp*Yh[a]+ct*Yn[a];C zv=r.Vq Xm;Y h5=cq/zj,ss=Hb qz=-1;Y qg=c0+h5*u1*u0[r.Vq Xm]-Z 2.e-3,qa*8)F k=ng;k<=nh+zz;k++T(k>=a&&k<=b)||(k<a?k:k-zz)<ng||(k<a?k:k-zz)>nh Xc i=Xv(k-1),j=Xv(k)V z=qv(i,x)+qv(y,j)-qv(Hf)-kp*Yh[k]+ct*Yn[k]V nx=u0[(zv+k)Xm]*h5;if(z+nx>qg)qg=z+nx,qz=k,ss=nx;M qz<0)W D=Z a,qz);Xu=K b,qz)-1;Uv=qz<a?a:b;xh(Xx;jd=K 0.,ss);Ya}Xk gu,mq L[12],nr L;Y3 z6(){Xn I n
=Wi jy[12]F Zz{if(q1[Xw<-1e6 Vf x=q1[Xw-kp*pc[u]R t=Z 11,n)X n==12&&x<=jy[11])O Ys t&&x>jy Kx)jy[t]=jy Kx,mq[v][t]=mq[v]Kx,t--;jy[t]=x;mq[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xk yo;Xs vs,vt,wq;Xs tj,bd,be,xm;Ze Hm>mr[24];Xk ze;Xk gv,ud;Xs tk;Xk nt W8;Xk cu,bf;Y4 Zy ve(W5,J qx&m,S q2 T w.zu){xf(Xx;Q Vv*p=K7+y,Kn+y,p,Yx*x);Uf p,t,Yx*y)Vv gt=w.q8;w.q8+=q2;S q7=gt?Hg[D]:0;ll o=Yh[D],r=Yn[D]F k=D;k<=Xu;k U3 v=Y6;P&z=fj[v];X2=k;Yh[Ue=o+=z.o;Yn[Ue=r+=z.p;S l=w.re[k]=z.e-k,h=w.rf[k]=k-z.l,b=w.q1[k]=w.zk[v];w.hk[k]=b*J7,K l,h));Hg[Ue=q7+=w.hk[k]Wr w.q8 T!gt)fill(Hg+1,Hg+D+1,0)X!gt)fill(Hg+Xu+2,Hg+N+1,q7);Xh q2)Yu=Xu+2;k<=N Kt Hg[k]+=q2;}s.Ve;Vo}Zs u2{S z7 L[16],jm=0;H j3=Zl Zy xn(){Wq X9(z7[u],16,-Hc Zz Kg<Vb;t U3 v=V0[t]X v>=0)z7[v][t]=u;}}Zs gw{S Hf,k;}R rt(Yc,S g,gw*v8,S ni T!j3||Vb<4)Q 0;Vp u=Wc m=0,l=0,r=0,j4[4],up[4],t=jm;P gx=Vy,W7 T i<j?(k<i||k>j):(k>j&&k<i))v8[m++]={Hf,k};}X++jm>=Vb)jm=0;P k4=Vy,S t I a=Qy,b=U[j]R h=i-1,k=j+1;h=J7,i-zt[a]),k=Z N,j+zp[b]);gx(Hf,k);gx(Hf,h);};Y8 nu=2;E z=0;z<Vb;z++){t=(t+1==Vb?0:t+1)R a=z7[v][t],b=V0[t]X a==u||b==v Xc i=a==-1?-1:Yl[a]+1,j=b==-1?-1:Yl[b]X i==-1&&j==-1)O H p=l<nu&&a!=-1&&i!=g+1,q=r<nu&&b!=-1&&j+1!=g;E x=0;x<l;x++U1 j4[x]==a)p=Zl E x=0;x<r;x++U1 up[x]==b)q=Zl if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gx(g,j,i)X p){j4[l++]=a;k4(i,g,t)Wr q){up[r++]=b;k4(g,j,t)Wr l>=nu&&r>=nu)Yt}Q m;}}xg;Zs Tide{S at=2048,gy[32768]R xn(ll c,ll g,ll e)J{Zo t=c*Jw+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Q t>>49;}H wr(Yb,Y jr Ub at-gy[xn(Hs+Wk)]<=32 Qb j7(Yc){gy[xn(Ul,s.Gi,s.Ei)]=++at;}}ky;Xk cv[24][3],u3[24][3];Zs Relief{Y zl=0,bg=0,xa,j8,v0,jb=0;float z8 W8;Zy jl(){zl=0 Qb jq(Yc,Y q0){xa=U7;j8=Vd V jj L;P bh=Yf u,S v){C e=Jb;Q pc[u]+vq[v]-(e&Yw*xa+(e V6*Xz;};Ye<Wd Kt jj[k]=bh(Y6,U[Ue)R x=Wd-K 1,N/32);Ug(jj,jj+x,jj+Wd)V h=jj[x]+.035*j8 X!jb)jb=h;Yj jb+=.22*(h-jb);bg=K.03*j8,jb);zl=.855;zl*=Xl.958-q0,0.,.16)*6.25;v0=.70*j8;Wq Xn)z8[Xw=float(zl*Xl bh(U9-bg,0.,v0));}Z5 Y tl(S x,S y,S z,S A,S B,S hl Ub z8[x][B]+z8[y][hl]+z8[z][A]-z8[x][A]-z8[y][B]-z8[z][hl];}Z5 Y k4(Yb)J{if(!zl||V5)Q 0.;Yi=Xu;Q tl(a?Hd-Kf,U[Kr],Ka],Hd],U[b],c+1<N?Ka+Kf);}}xo;Zs cw{Zs Way{Xy a,b;S nw;Jq Ring{Way t7[2];};Ring mem W8;Zs tn{Xy Hf,x,y;};tn j7(Yb,S g I l=D,c=Uv,h=Uk;S zi=g==l?h:g==c?l:c,u4=g==l?c:g==c?h:l;Yp=U[g-1],b=U[g],x=Xv(zi-1),y=Xv(u4)W1{(Xy)a,(Xy)b,(Xy)x,(Xy)y}Qb tp(tn u T x9)V3(u.i,u.j),V3(u.x,u.y)W6&h=mem[u.i][u.j]R n=2;W7=0;Ys k<n-1&&(h.t7[k].a!=u.x||h.t7[k].b!=u.y))k++Zi;k;k--)h.t7[k]=h.t7[k-1];h.t7[0]={u.x,u.y,ky.at}Vv ny(Yc,S g,u2::gw*ni,S tc I a=U[g-1],b=U[g]W6&h=x9?mem[b][a]:mem[a][b]R n=2;Wh=0;v<n;v++W4 q=h.t7[v]X!q.nw)Yt S x=q.a,y=q.b;if(x9)V3(x,y)R i=x<0?0:Yl[x]+1,j=y<0?N:Yl[y]X i==g||j==g Ks k4=Yf p,S q,W7 T p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Q;if(p<q?(p<k&&k<q):(k<=q||k>=p))Q;if(k==q||k==p)Q;ni[tc++]={p,q,k};}X j<N)k4(g,j,i);Xh i>0)k4(i,g,j);K9 tc;}}v1;Zs Memo{Zs Cell{C z5;S nw;float v9;}ru[65536];C fb(Yb){C x=U[D]*509+U[Uv],y=U[Xu]*509+U[Uv-1];C z=(Xv(D-1)+1)*509+Xv(Uk)+1;Q x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}rw;Xk kz;Zs gz{Y uz=0;Zs bj{Yp,A,b,B0,Hf,na,nb,x,y,g0;Jo;Y jt;S xv(S j4)J{if(a<=j4&&j4<A)Q x+(j4-a)X b<=j4&&j4<B0)Q y+(j4-b)W1 j4-na*(j4>=A)-nb*(j4>=B0)+na*(j4>=i)+nb*(j4>=j);}H rx(Yc,J qc&w,Yy,Y v9,Y qg,H g1){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*(i>=B0)+nb*(j<i);y=j-na*(j>=A)-nb*
(j>=B0)+na*(i<=j)W6&O0=Yh;P&he=Yn;ll ox=O0[A]-O0[a],oy=O0[B0]-O0[b],px=he[A]-he[a],py=he[B0]-he[b]W6 bk=Yf u,S v,ll o,ll p)Q3(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*Hy*p-(he[v]-he[u]-px*((v>=A)-(u>=A))-py*Hy*o;};Uj=bk(a,i,ox,px)+bk(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=Wi js=0.;P bl=Yf k,S l,S f T k<0||l>=N)Q;J4=Y6,v=U[l];C z=Jb;dg+=f*S(z&Yw;de+=f*S(z V6 X xo.zl)js+=f*xo.z8[Xw;}W6 v2=Ur){bl(a,b,1);}W6 vf=Ur){bl(a,b,-1);}X A==b){vf(a-1,a);vf(A-1,b);Hz,B0)Ux{vf(a-1,a);vf(A-1,A);vf(Kr,b);Hz,A);v2(Kr,B0);}vf(i-1,i);v2(i-1,a);v2(B0-1,j)X i==j)v2(A-1,b);Yj vf(j-1,j),v2(j-1,b),v2(A-1,i);D=Z{a,b,Hf});Xu=K{A,B0,Hf})-1;Uv=A;Wj=dg;Wk=de;jt=v9+Ud+js;S n=-Qt X!g1&&(jt<=qg+qa*n||Jt,m,jt)))W P bm=Yf l,S r){Yu=l;k<r;k++Vt=Y6,p=xv(k)R d=w.qt(u,p)X d>8)W n+=d*w.zk[u]F v:zy[u]U1 xv(X2)>=p)W E Us U1 xv(X2)<=p)W}Ya}X!bm(a,A)||!bm(b,B0))W if(!w.zu W4 jp=[]V1{W}F k=D;k<=Xu;T k==a){k=A;O}if(k==b){k=B0;O}S r=Uk;if(k<a)r=Z r,a)X k<b)r=Z r,b)X k<i)r=Z r,i)X k<j)r=Z r,j)X!w.fg(k,r-1,xv(k)-k,n,jp))W k=r;}}g0=n;jt-=qa*n;Ya}Zy zs(Yc,S*p)J{Yu=D;k<=Xu Kt p[xv(k)]=Y6;}};H g2(W5,S g,Y v9,Yy,S za T uz>.71)Ws u=Wc x5=2;S qp=Z nr[v],x5),g3=Z j2[u],x5);bj yp{},xd{}V top We ve=0;ve<2;ve++){H wn=ve==Qc(ve&&top>0)Yt E ix=0;ix<qp;ix U3 h4=Yl[mq[v][ix]]+1;E jx=0;jx<g3;jx U3 hd=Yl[ur[u*24+jx]Xm]X h4==hd||h4==g||hd==g)O{S ka=1,kb=1;Yp=wn?hd:g-ka,b=wn?h4-kb:g,A=a+ka,hk=b+kb,i=wn?g:hd,j=wn?g:h4;if(Hl<0||A>N||hk>N Wl wn&&A>=b&&hk>=a Ks bn=Yf q)Q3 a<=q&&q<=A||b<=q&&q<=hk;}X bn(i)||bn(j))O xd.a=a;xd.A=A;xd.b=b;xd.B0=hk;xd.i=i;xd.j=j;H ok=xd.rx Kw,Vl,v9,top,false)X!ok||xd.jt<=top||Jt,xd.m,xd.jt)Ks&m=xd.m;Hm>z5{Hs+Wk}R h=za;Ys h<=ze&&mr[h]!=z5)++h;if(h<=ze)O top=xd.jt;yp=xd;}}}M top<=0)W P&m=yp.m;S t8 L;yp.zs(s,t8)Q8(t8+D,t8+Uk,Qd+D)Kp,yp.g0);Ya}}two;J5 pf;Ze Y8 ry=5;J5 je(W5,J qx&m,Y v9,Yy,S za T za==ze)pf=false,kz=8;C xn=rw.fb(Xx;P&bo=rw.ru[xn W9];float g4=v9;if(bo.nw&&bo.z5==xn&&ky.at-bo.nw<4800&&v9<=bo.v9+.024*xm)Ws j4=Qt;mr[za]={Ul,s.Gi,s.Ei}W6 no=[]V1{W}R v=Ju,m,j4,no)X v==w.qy)W ve Kw,m,v);v9-=v*qa;S g5[3]={D,D+Uk-Uv,Uk}R g=-1;Y u5=1e5;P tq=Yf k T k<=0||k>=N)Q;S x=U[k-1],y=Y6 Jg]V z=(e&Yw*U7-.002*((e V6*Xo)-pc[x]-vq[y]X z<u5)g=k,u5=z;}F t=0;t<3;t U3 k=g5[t];tq(k);cv[za][t]=Xv(k-1);u3[za][t]=Xv(k);}Yu=za+1;k<=ze Kt Yr<3;j U3 x=cv[k][j]X x>=0&&Xv(Yl[x]+1)==u3[k][j])tq(Yl[x]+1)Wr g>0 Vt=Wc v0=Z j2[u],bf)R n=Z gu,nr[v])V qg=za?-vt:0.,ms=Wi ue=za?-vt-bd*xm:0.;Y tr=za?be*xm:0.;qx wt,uf;S rz=N,r3=N;J H yq=za&&!pf;Y Xd=qg,js=0.;S x5=v0+n;S g6=x5?cu:Hb z0=0,zz=1;S a0=U[g-1],b0=U[g];Zj j4=qb[a0][b0];u2::gw xt[64]R tc=xg.rt(s,g,xt,ry);tc=v1.ny(s,g,xt,tc)F t=-tc;t<g6;t+=t<0?1:2 I z=v0==n?(z0>>1)+((z0&1)?v0:0):z0;S i=g,j=g;if(z<v0)j=Yl[ur[u*24+z]Xm];Yj i=Yl[mq[v][z-v0]]+1;S vm=zz X++z0==x5)z0=0,++zz;if(t<0)i=xt[~t].Hf=xt[~t].j,z0=0,zz=Qc(i==j||i==j+1)O Yp=Z Hf),b=K Hf)R xi=i==g?a0:Qy,yi=i==g?b0:i==N?N:X7],xj=j==g?a0:j?U[j-Kf,yj=j==g?b0:U[j];Zj one=qb[xi][yj],two=j4+(i==g?qb[xj][yj]:qb[xi][yi]);ll po=Yh[i],pp=Yn[i],O2=Yh[j]-po,P2=Yn[j]-pp;S k0=i>j?K a+1,b-vm):J7,a-vm),k1=i>j?Z Kr,a+vm):Z N,b+vm)F zh=0;zh<(t<0?1:2);zh U3 k=t<0?xt[~t].k:zh?k1:k0;if(k==a||k==b)O qx h;S h8=h.a=Z a,k),hk=K b,k),hl=h.b=a+b+k-h8-hk;h.c=hk-Qc(h8==D&&hk-1==Xu&&hl==g5[1]Wl!w.zu&&(w.rf[h8]+hk-hl>8||w.re[hl]+hl-h8>8)Xc xk=k?U[k-Kf,yk=k<N?Y6:N;Zj A=one+qb[xj][yk He[xk][yi],h1=two+qb[xk][yk];h.p3=S(A&Kc(h1&Yw;h.p4=S(A Kd(
h1 V6;h.dC=(Yh[k]-po)*P2-(Yn[k]-pp)*O2;Y y6=v9+h.p3*U7-Xz*h.p4-h.dC*Jc;S d=w.zi(h)V cx=J9(xo.zl T y6+qa*d+.72*xm<=ue)O y6+=cx=xo.tl(xi,xj,xk,yi,yj,yk)Wr y6+qa*d<=ue Xc p=Ju,h,d,Yf z)Q3 y6<=qa*z+ue;}Q4 p==w.qy||y6<=qa*p+ue Vf v3=v9+xz(s,h,1,qe)+cx;Y jr=v3-qa*p;if(jr<=ue)O Hm>z5{Ul+h.dC,s.Gi+h.p3,s.Ei+h.p4}R ix=za;Ys ix<=ze&&mr[ix]!=z5)ix++X ix<=ze Wl jr>0 T Jt,h,jr)||!qr(s,h)Ks xd=v1.j7(s,h,g)X za&&kz){--kz;if(je Kw,h,p*qa,W0(xd);Ya}}v1.tp(xd);ve Kw,h,p);Ya}{P g7=Yf x,S y T x==N||y==N)Q 0.;Y q=K0 Jg]W1 q-(e&Yw*U7+.002*((e V6*Xo);}V ni=K{g7(xi,yj),g7(xj,yk),g7(xk,yi)});jr+=Z tr,tj*ni)X jr<=(yq?Xd:qg)Xc x=U[h8],y=U[hk-1]X gv-nt[x][y]<ud)jr-=tk*xm;if(jr<=(yq?Xd:qg)||!qr(s,h)Wl jr>qg T yq)uf=wt,Xd=qg,js=ms;qg=jr;wt=h;ms=v3;rz=x;r3=y;}Xh h.a!=wt.a||h.b!=wt.b||h.c!=wt.c){uf=h;Xd=jr;js=v3;}ue=K ue,(yq?Xd:qg)-tr);}}M wt.b){cw::tn t7=v1.j7(s,wt,g)X je Kw,wt,ms,W0(t7);Ya}nt[rz][r3]=gv;if(uf.b&&!pf){pf=Yv cw::tn t7=v1.j7(s,uf,g)X je Kw,uf,js,W0(t7);Ya}}M za&&two.g2 Kw,g,v9,Vl,za))Ya}qx nz;nz.a=D;nz.c=Xu;nz.b=g5[1];nz.dC=-Uj;nz.p3=-Wj;nz.p4=-Wk;ve Kw,nz,-v);bo={xn,ky.at,g4};W}Zs bp{S ku=0,n L,zf L;Zy jq(Yc){++ku Ut Vt=Y6,v=Xv(k+1)X n[u]&&zf[u]==v)n[u]++;Yj n[u]=1,zf[u]=v;}}Y zl Yg Ub n[a]&&zf[a]==b?Jr Y(n[a])/K ku,1)):0.;}}xw;Zs ts{using fh=Zo;Ze Y8 hm=3841,hf=8192,h9=12288,hd=4096;Zs Arc{Xy v,kx;Jq cy{S bq,qm;Y jt;Jq Set{fh z5;S mt;ll x6;fh sig;Jq Map{Set ju[hm+1]R qk=Hb ko[hf]={};Xe Vk[4][hd],qm[4][hm+1];Zy jl(){qk=0;memset(ko,0,Jm(ko));memset(Vk,0,Jm Vk)Vv jm(fh x){C g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Ys ko[g]&&ju[ko[g]].z5!=x)g=(g+1)&(hf-1)W1 g Vv k4(fh x,fh sig=0 I&i=ko[jm(x)]X!i){i=++qk;ju[i]={x,-1,0,sig}F Qk<4;b++W4&w=Vk[b][(sig>>(b*12))&(hd-1)];qm[b][i]=w;w=i;}K9 i;}}br[2];cy r4[2][h9];Arc j9 L[h9];Xe p[hm]L;fh z5[512],ks[hm],tag L,v4[hm]R n=Hb V4=3840;Y q7=.283,qm=q7;ts(){RNG r(93979)F z=0;z<512;z++){z5[z]=(r.Vq&~511ull)|z;if(z<505)tag[z]=r.Vq&~(fh(hd-1)<<((z&3)*12));}}Zy gq(Yc,Y q0 T q0<qm||n>=V4||n>=hm-1)Q;Va(Vx,N,p[n++]);qm+=(.985-q7)/V4 Qb tt(Zw,Y jp,S x7=0,Y qe=1.){Va(Vx,N,p[n])R r=n+1-x7;X9(ks,r,0);X9(v4,r,0);Map*x=br,*y=br+1;cy*u=r4[0],*v=r4[1];x->jl();x->ju[x->k4(0)].mt=0;u[0]={N,-1,0}V xa=Xj*Xo;Y qg=V8;S U5=-1,n5=-1;Y jd=0;P w=Ur){Zj h=qb[a][b]W1(h&Yw*xa-(h V6*Xz;}R by[hm]Ut Ht y->jl()F j=0;j<r;j U3 v=p[j+x7][k];ks[j]^=z5[v];v4[j]^=tag[v];by[j]=y->k4(ks[j],v4[j])Vv q=Hb cp=Y6,xu=k?U[k-Kf;jd+=w(xu,cp)Jx[k]*jw[cp]*q3*qe;E h=1;h<=x->qk;h++){Set&km=x->ju[h]X km.mt<0)O E Qk<4;b++)E t=y->Vk[b][(km.sig>>(12*b))&(hd-1)];t;t=y->qm[b][t]){fh q2=km.z5^y->ju[t].z5;S z=q2&511 X(z&3)!=b||z>=N||q2!=z5[z]||lo[z]>k||hi[z]<k Vf v3=-1e30;S arg We i=km.mt;i>=0;i=u[i].qm Uh f=u[i].jt+w(u[i].bq,z)X f>v3)v3=f,arg=i;}v3-=km.x6*jw[z]*q3*qe;Set&to=y->ju[t];to.x6=km.x6+hj[z]X q>=h9)O j9[k][q]={(Xy)z,(Xy)arg};v[q]={z,to.mt,v3};to.mt=q;if(t==by[r-1]I zf=k+1<N?U[Ue:N;Y f=v3-jd+w(z,zf)-w(cp,zf)X f>qg)qg=f,U5=k,n5=q;}++q;}M!q)Yt V3(U9;V3(x,y)Wr U5<0)Q;P yr=U;Yu=U5;k>=0;k--W4 a=j9[k][n5];n5=a.kx;yr[k]=a.v;M q5(yr)&&mb(yr)>s.h7()+V8 T z3(yr)<=B)s.jl(yr),Vi Xh qe<2.5&&Zq<jp)tt(s,jp,x7,qe==1.?1.5:2.5);}}};Ze ts wu;Zs Flow{Zo tu L[8]={};Xe kx L={},ua L={}R tv=Wi ve=1.,nov=1.,wv=1.,ww=-1.;Zy ys(Yc,Y q4 I dif=0,k4=0,r5=0 Ut Vt=Y6,v=k==Wd?N:U[Ue;Zo&ko=tu[u][v/64],h=Ua(v&63);dif+=v!=kx[u];k4+=!(ko&h);ko|=h;r5+=Z 12,abs(ua[u]-k));ua[u]=k;kx[u]=v;M++tv==1)Q;Y z=dif+.03*N;ve+=.2*Qx(dif)/N-ve);nov+=.2*(k4
/z-nov)V bt=Xl r5/(9.*z)-(1.23-.46*q4),-.55,.55);wv=exp(.5625*bt)V g8=nov;if(ww<0&&q4<vs&&q4>=.18&&g8<.07){ww=q4;vs=q4;}}}v6;Zs bv{S z4=1,g9=12,r6=5;S r7=2048,wj=5;Y bw=.35,q7=.28;Zs bx{ll qs;Y z5;S ck,jr,bh,q2;Jq List{bx a[16]R n,bz;Zy put(bx q I j=n++;Ys j&&a[j-1].z5<q.z5)a[j]=a[j-1],--j;a[j]=q;}Jq n6{Jo;S mid=0,q2=Wi qv=0,z5=0;};Xs ea(Y amp,C wh,J4,Uo amp*u0[((wh^C(u*509+v))*0x9e3779b9u)W9];}H eb(Yc,J qc&w,S h,Yy,Y zx,Y n7,C wh,n6&yr){List zg[41],qn[41]R tw[2]={};Xt xa=Xj*Xo;J H cz=vn+s.hh>=1.;Vp f=U[h-1],t=U[h];C jb=qb[f][t]F zh=0;zh<2;zh U3 n=zh?N-h:h;P ec=zh?qn:zg;E jv=0;jv<=Z n-1,g9);jv U3 i=zh?h+jv:h-jv;J4=zh?X7]:Qy X Um(u,h-1+zh)>8||(!jv&&z4==2)Ks&q=ec[tw[zh]];q.n=0;q.bz=u X!jv)q.put({0,0,h,0,0,0});Yj E zz=1;zz<=Z n-jv,r6);zz U3 c=zh?i+zz:i-zz;Jo;D=zh?h:c;Uv=i;Xu=(zh?c:h)-1 X!qr(Xx)Yt S q2=Ju,m,Qt,[]V1{W}Q4 q2==w.qy Xc p=c?Ka-Kf,d=c<N?Ka]:N;C j4=qb[p][d He[Qy][X7]];C j6=zh?qb[p][t He[Qy][d]:qb[p][X7]He[f][d]R g=S(j6&Kc(j4&Yw,r=S(j6 Kd(j4 V6;ll c2=(Yh[Uk]Jx Qs*(Yn[i]J6[D])-(Yn[Uk]J6 Qs*(Yh[i]Jx[D]);q.put({c2,g*xa-r*Xz-c2*Jc-q2*qa,c,g,r,q2})Wr q.n)++tw[zh];}}Y0<tw[0];a++)E Qk<tw[1];b++W4&x=zg[a]W6&y=qn[b]R u=x.bz,v=y.bz X(u==f&&v==t)||(z4==3&&u!=f&&v!=t))O C e=Jb R g=S(e&Kc(jb&Yw,r=S(e Kd(jb V6 V vu=g*xa-r*Xz+zx;Y wx=ea(n7,wh,U9 V ug=Qu;Wb W4&l=x.a[i]X cz&&l.z5+y.a[0].z5<ug)Yt Yr<y.n;j++W4&z=y.a[j]X cz&&l.z5+z.z5<ug)Yt Jo;D=l.ck;Xu=z.ck-1;Uv=Ww+1;m.j=X2;Wj=g+l.jr+z.jr;Wk=r+l.bh+z.bh;Uj=l.qs+z.qs;S q2=l.q2+z.q2;Y d=Ud-qa*q2;if(d+zx<=0 Vf q8=d+zx+wx;if(q8>yr.z5)yr={m,h,q2,d,q8},ug=Qu;}}K9 yr.mid!=0;}Y3 tx(W5,J n6&yr W4&m=yr.m;S h=yr.mid;P b=Qd X Uv<h)rotate(b+D,b+Uv,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uk)Kp,yr.q2);}H r8(Xa I h=1+X1(Wd)X jc&&X1(8)<wj)h=Z Wd,Qp+1);n6 a;C wh=r.Vq X!eb Kw,h,Vl,vd[wh&4095]/zj,bw/zj,wh,a))W tx Kw,a)Uz}};Y3 kq(Yc){Y0<N;++a){tf[a]=-1e9;E c:zd[a])tf[a]=K tf[a],sv(a,c)*Xj-X0(a,c)-p5*vq[c]);}}Y3 ed(W5,C qf){x9=!x9;V3(hj,jw);V3(zy,xr);V3(pk,pb);Jn(y8.Z0,y8.Uw);Xq I l=lo[i];lo[i]=Wd-hi[i];hi[i]=Wd-l;fj[i]={S(hj Qs,Jf};V3(pc[i],vq Qs;xc[i]=0;Yr<i;j++){V3(SR[i*N+j],SR[j*N+i]);V3(ub[Up,ub[j]Qs;V3(cn[Up,cn[j]Qs;V3(q1[Up,q1[j]Qs;V3(nt[Up,nt[j]Qs;}}Kg<Vb;t U3 a L;X9(a,N,-Hc Zz{S v=V0[t]X v>=0)a[v]=u;}Wq V0[t]=a[u];}qj.uy()W6 r9=[&](qd&x){Jn(x.p.Z0,x.p.Uw);x.zs(0,Wd);};V3(zp,zt)X xw.ku){bp fu{};fu.ku=xw.ku;X9(fu.zf,N,-1)Vj a U3 b=xw.zf[a]X b>=0)fu.zf[b]=a,fu.n[b]=xw.n[a];}xw=fu;M v6.tv I j4 L;X9(j4,N,N)Vj a++){j4[v6.kx[a]]=a;v6.ua[a]=Wd-v6.ua[a];}Va(j4,N,v6.kx)Vj a++){v6.tu[a][N/64]&=~(Ua(N%64))F Qk<a;b++W4&x=v6.tu[a][b/64]W6&y=v6.tu[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Ua(b%64),y^=Ua(a%64);}}}r9(s);r9(x2);w.jl(s)Ut)Hg[Ue=Hg[k]+w.hk[k];Yk<Hh;i++)Jn(wu.p[i],wu.p[i]+N)R c3 L,c4 L;Wq{Yp=Uy,b=V7 F v:zy[u])a=K a,X2+Hc Us)b=Z b,X2-1);c3[u]=a;c4[u]=b;}Xt tl=.47,dis=.65,qs=.72;Wq Xn)if(q1[Xw>-100. I i=Ww,j=X2;P ty=Yf a,W7,S d I qz=k-(d<k)V mu=Y((Yh[k]Jx[d])*jw[a]-(Yn[k]J6[d])*hj[a])*q3;S vm=J7,K c3[a]-qz,qz-c4[a]))W1 qs*Xl mu,-.4*xm,2.*xm)+dis*xm*Jr.24*vm);}V rk=Z ty(u,j,i),ty(v,Ja,j));q1[Xw=sv(U9*Xj-X0(U9-.075*cn[Xw-tl*(rk+xm*.55*abs(i-j)/N);}vb(H0);kq(s);p6(s)Xp Y8 u6=32,tz=5;Ze constexpr Y fc=.29,b3=1.3;J5 arch(Xa Vt=X1(N)X jc&&X1(3)Qw)u=yf[X1(jc)]R v=yh[u][X1(32)]Xm;if(X1(3)Qw&&nr[u]){v=u;u=mq[v][X1(Z nr[v],5))]Vv b=Ww+1,c=X2 X b+2>c)Ws l=Z b,1+X1(tz)),q=Z N-c,1+X1(tz)Q4 X1(2))l=zt[u]X X1(2))q=zp[v]R a=b-l,d=c+q;if(a<0||
d>N)Ws ng=K{b+1,Uy-4,Vg-5}),nh=Z{c-1,V7+6,X5+5}Q4 nh<ng)W ll h8=Vr,h0=Yh[d]Jx[c],he=Vu,h2=Yn[d]J6[c]R Vh[d-1],i=a?Hd-Kf,j=d==N?N:U[d],f=U[b],t=Ka-1];C k4=qb[i][f He[t][j]+Jb;C sub=qb[i][x He[u][f He[t][v He[y][j]V p7=b3/zj;Y qg=0;bv::n6 yr;E h=ng;h<=nh;h U3 k=U[h-1],z=U[h];C A=k4+qb[k][x He[y][z],B0=sub+qb[k][z];Jo;Js=b;m.j=c;Xu=d-1;Wj=S(A&Kc(B0&Yw;Wk=S(A Kd(B0 V6;Uj=(Yh[h]Jx[b])*he-(Yn[h]J6[b])*h8+(Yn[c]J6[h])*h0-(Yh[c]Jx[h])*h2;Y js=Ho;Y ee=Wj*Xj*Xo-Wk*2.e-6-Uj*Jc+js;if(ee+qa*Qt<=qg)O qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;P no=[]V1{W}R zg=Ju,p,w.zi(p),no)X zg==w.qy Xc qn=Ju,p2,w.zi(p2),no)X qn==w.qy Vf q2=Ud+js-qa*(zg+qn)X q2<=qg||!qr(s,p)||!qr(s,p2))O qg=q2;yr={m,h,zg+qn,q2,q2}Wr!yr.mid)W bv::tx Kw,yr)Uz}Zs Drift{Xy lag[32]L;S at=Wi b4=-1;Y ys(Yc,S n,Y n8,S k5,Y uh,Y kp I u7=0,xn=at++%n;Xq Vt=X7],v=Xv(Ja);u7+=lag[xn][u]!=v;lag[xn][u]=v;M at<=n)Q 1.;Y u8=(u7+.05*N)/(k5+.05*N)V cp=(N*(1.-exp(-uh*8192*n*.46/N))+.05*N)/(n8+.05*N)V rel=Xl u8/cp,.35,2.5)X b4<0)b4=rel;b4+=.17*(rel-b4)W1 pow(b4,kp);}}b5;Zs Purse{Y c L,p L,ha L,bb L;Zy j6(){Va(pc,N,ha);Va(vq,N,bb);Va(pc,N,c);Va(vq,N,p)Qb b6(){Va(ha,N,pc);Va(bb,N,vq)Qb ef(Yc Uh v7=.05;Y wm=.92;Y hb=.1;E i=1;i<N;i++Vt=Qy,v=X7];C q=Jb V eg=(q&Yw*U7-(q V6*Xz;Y err=eg-c[u]-p[v]V d=v7*Xl err,-xm,xm)V r=.5;c[u]+=r*d+hb*v7*(ha[u]-c[u]);p[v]+=(1.-r)*d+hb*v7*(bb[v]-p[v]);}Y y=0;Xq){pc[i]=ha[i]+wm*(c[i]-ha Qs+y*.5;vq[i]=bb[i]+wm*(p[i]-bb Qs+y*.5;}}}ui;Zs Filter{Y uj=-.9926;H mv(Yb,Y ee,Y zx,Y q0,Y zj,Y qe,Y mw,H paid,J qc&w,Y qa T ee+zx<mw-1.78*xm)W P jj=Vy T i<0||j==N)Q 0.;S x=X7],y=U[j];C q=qb[x][y]W1(K0-(q&Yw*U7+(q V6*Xz)/xm;};Yi=Uk;Y d0=jj(a-1,b),d1=jj(Kr,c),d2=jj(c-1,a)V h=K{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})V q=(ee+zx)/xm;Y z5=(.37025)*(1.)+(.1487)*(q0)+(1.2146)*(1./(zj*xm))+(.09235)*(Jr zx/xm))+(.4611)*(Z 2.,q))+(.2091)*(h)+(-.895)*(g)+(-.2493)*(Xl Uj*Jc/xm,-1.,1.))+(-.46725)*Qx(q0>=vs))V p0=jj(a-1,a),p1=jj(Kr,b),p2=jj(c-1,c);z5+=(1.4348)*(K{p0,p1,p2}));z5-=(.273175)+.9926;H b7=z5>=uj;uj=Xl uj+.0022*(b7-(.72*(.45+q0))*paid),-6.,2.)W1 b7;}}n9;Zs Shuttle{S p L,at L,m,b8 L={},b9=0;ll A L={},hf L={Jq kc{S v[9],n=0;ll o=0,h=0,c=0;Zy k4(J4){v[n++]=u;c+=o*Ke;o+=hj[u];h+=Ke;}}x;Zs e4{S g=0,e=0;ll my=Wi ca=0;}t;S node(Yp Ub a<0||a>=m?N:p[a]Qb xn(){Yk<m;i++Vt=p[i];at[u]=i;A[Ja]=A[i]+hj[u];hf[Ja]=hf[i]+Ke;}Wb)at[x.v[i]]=-1;}e4 ki Yg,J kc&y)J{J4=node(a-1),v=node(b)W6 db=[&](J kc&r)Q3 r.n?qb[u][r.v[0]He[r.v[r.n-1]][v]:Jb;}W6 z8=[&](J kc&r W4&z=xo.z8;Q r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[Xw;};C l=db(x),r=db(y)W1{t.g+S(l&Kc(r&Yw,t.e+S(l Kd(r V6,t.my+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(hf[m]-hf[b]),t.ca+(xo.zl?z8(x)-z8(y):0.)}Qb yt Yg,J kc&y,J e4&v){Uq+a+x.n,p+b,(m-b)*Yx);Wb)b8[p[a+i]=x.v[i]]=b9;m+=x.n-y.n;x=y;t=v;xn();}H fg(Xa){++b9;S root=jc&&X1(2)?Qp:X1(N)R x5=4;m=N;x=kc{};t={0,0,Ul,0.};Va(Vx,N,p);Va(Yh.data(),N+1,A);Va(Yn.data(),N+1,hf)R jm=0;e4 jt;kc Vk;Y xs=-1e12;Yr<4;j U3 zz=1+X1(x5),a=Xl root+1-zz+X1(zz),0,N-zz);kc y;Yk<zz;i++)y.k4(p[a+i]);e4 v=ki(a,a+zz,y)V qv=U7*v.g-Kk+pc[p[a+zz-1]]+vq[p[a]]+.3*r.nj()/zj;if(qv>xs)xs=qv,Vk=y,jt=v,jm=a;}yt(jm,jm+Vk.n,Vk,jt)V zx=vd[r.Vm/zj;E za=0;za<16;za U3 u5=0,xs=m,f=x.v[0],l=x.v[x.n-1];Wb Vt=x.v[i]F a:zy[u])u5=K u5,at[a]+Hc b:xr[u]U1 at[b]>=0)xs=Z xs,at[b])Wr u5>xs+x5)Ws qg=-1,yu=-1,g0=Wi qv=-1.e12,ni=0;e4 v7,U5;kc up;S c5=5;P z2=Yf eh,S Wv){kc y;E n=0;n<=x5;n U3 a=eh-Wv*n,
b=a+n;if(Hl>m)Yt if(n Vt=p[Wv?a:Kr]X b8[u]==b9)Yt if(Wv){y=kc{}F q=a;q<b;q++)y.k4(p[q])Ux y.k4(u)Wr a>xs||b<u5||(!za&&!n))O e4 v=ki(a,b,y)V bz=U7*v.g-Kk+zx X!n Uh jr=uv(s.hh,Xj,Xo*v.g)-Kk+zx-(v.my-Ul)*q3*qe;if(jr+w.q8*qa<=ni||ky.at-ky.gy[ky.xn(v.my,s.Gi+v.g,s.Ei+v.e)]<=32 Xc d=0 X!w.zu){Xq Vt=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.qt(u,i)X h>8){d=w.qy;Yt}d+=w.zk[u]*h;}}jr-=qa*(d-w.q8)X d!=w.qy&&jr>ni)ni=jr,yu=a,U5=v,g0=d;O}Y d=0 X!w.zu)Wb Vt=x.v[i],off=a+i;d+=w.zk[u]*K{0,Uy-off-n,off-V7});}ll my=t.my+x.c+A[a]*x.h+(hf[m]-hf[b])*x.o+Z x.o*y.h,y.o*x.h)V z5=bz+pc[y.v[n-1]]+vq[y.v[0]]-Jc*(my-Ul)-qa*d;if(z5<-.54*xm)O z5+=.26*r.nj()/zj;if(z5>qv)qg=a,up=y,qv=z5,v7=v;}};z2(jm,0)X u5<=xs)z2(u5,0),z2(xs,1);Yk<Z c5,j2[l]);i U3 a=at[ur[l*24+i]Xm]X a>=0)z2(a,1);}Yk<Z c5,nr[f]);i U3 b=at[mq[f][i]]X b>=0)z2(b+1,0)Wr yu>=0){yt(yu,yu,kc{},U5);Va(p,N,Vx);s.Gi+=U5.g;s.Ei+=U5.e;Ul=U5.my;s.kv();s.zs(0,Wd);qx h;h.c=Wd;w.jq(s,h,g0-w.q8);ky.j7(s)Uz}if(qg<0)W jm=qg+x.n;yt(qg,qg+up.n,up,v7);}W}S batch(W5,RNG&r,Y q0,Y zj,Yy T q0<.065||q0>.958)Q 0;Q fg Kw,r,Jd);}}cb;Zs c6{Ze Y8 z4=24736;S ku L,V4=0,mz[1010],xv[1010];H q7=Yv S runs=0;Zy push(J4 T xv[u]>=0)mz[xv[u]]=mz[--V4],xv[mz[V4]]=xv[u];xv[u]=V4;mz[V4++]=u Vv take(Yc,RNG&r T q7){q7=Zl X9(xv,1010,-1);X9(ku,N,-2)Wr!V4||(runs&3)==1 I jv=X1(N)F j=0;j<N;j U3 x=(j+jv)%N;S y=Xv(Yl[x]+1)X ku[x]!=y){push(2*x)X y>=0)push(2*y+1);ku[x]=y;}}M!V4||(z4&1024))Q X1(2*N)R k=z4&2048?X1(V4):V4-1;S x=mz[k];xv[x]=-Qc(k!=--V4)xv[mz[k]=mz[V4]]=k;Q x;}template<H qn>H mp(Xa,S mt I h=Yl[mt]+(qn?0:1)R ym=z4&1?4:z4&2?20:z4&4?N:9;S dd=2*N;Zo jp[8]={}W6 df=Yf j I at=qn?Wd-Yl[j]:Yl[j];jp[at>>6]|=Ua(at&63);}V p7=(z4&8?.45:z4&16?1.7:.92)/zj;Y zx=Ho;Y qg=z4&32?-.23*xm:0;qx j9;S q2 We zz=1;zz<=ym;zz U3 b=qn?h-zz:h+zz;if(b<=0||b>=N)Yt S l=qn?b:Kr,x=U[l];if constexpr(qn){E j:zy[x])df(j);dd=Z dd,l-lo[x]+8)Ux{E j:xr[x])df(j);dd=Z dd,hi[x]-l+8)Vv jb=qn?N-b:b,top=N-jb;S ix=jb>>6;Zo cc=jp[ix]&(Wt<<(jb&63));Ys!cc&&ix+1<(N+63)/64)cc=jp[++ix]X cc)top=(ix<<6)+Y1(cc)-jb;if(z4&64)top=Z top,24);top=Z top,dd)X!(z4&128)&&zz>4&&zz!=(qn?zt[U[h-1]]:zp[U[h]])&&X1(3))O H wy=Zl E z=1;z<=top;z U3 i=qn?b-z:b+z-1,u=X7]X qn?i+zz>V7+8:i-zz<Uy-8)Yt Jo;D=qn?i:h;Uv=b;Xu=qn?h-1:i;xh(Xx R xu=Qt V inc=Wj*U7-Wk*Xz-Uj*Jc;if(z4&256)zx=Ho;if(inc+zx+xu*qa+(z4&512?0.:.57*xm)<=qg Vf x0=(z4&512?0.:xo.k4(Xx)+zx;if(inc+x0+xu*qa<=qg Ks dh=Yf mu)Q3 inc+x0<=qg+qa*mu;}R p=Ju,m,xu,dh)X p==w.qy||dh(p)Vf m0=Ud+x0-p*qa;if(m0<=qg||Jt,m,m0))O j9=m;qg=m0;q2=p;wy=Yv}if(wy&&qg>0&&!(z4&4096))Yt M!j9.b)W if(qg<=0||(z4&8192)){ze=yo;if(je Kw,j9,qg+q2*qa,Vl,ze)){}Xh qg<=0)W Yj ve Kw,j9,q2)Ux ve Kw,j9,q2);ky.j7(s)Uz}H fg(Xa){++runs;S t=take(s,r)X t&1)Q mp<true>Kw,r,Jd,t>>1)W1 mp<false>Kw,r,Jd,t>>1);}}xx;Y3 ej(Zw,X6,Q7,Y bw=1.,Y mu0=.0 T bw>.5&&N>=50)kw(Wo);ui.j6();xo.jl()V uk=.12;Xt curve=.11,dj=1,dk=.982,CH=.059,fade=.058;Vp z4=1,qp=4,wj=6;Xt ek=1.82,fd=.35,pEnd=.747;mp=2;ro=.6;Y qq=1./pw;kj=29000/(qq*100+.002);Vz){xc[i]=0;Yr<N;++j)ub[Up=S(kj*(qq*sv(Hf)-X0(Hf)));}kj*=q3;Xt live=.874,f8=1.4,rho=.27,vp=.05;Y b4=-1;S el L;Xq)el[X7]]=Xv(Ja)R yv=8;Vp GRate=256;cq=1.18;u1=1;rs=7;cr=5;if(N>=50)for(Y&d:u0 Uh u=(Y7(1048576)+.5)/1048576.;d=-log(-log(u));}tj=.82;bd=.34;be=.7;xm=Vd;yo=12;wq=1.63;cu=30;bf=5;vs=.039;Xt em=.76,gateW=1,cd=1.5;Vp fv=8;tk=.30;ud=3;Xt lose=2.52;gu=bf;if(gu&&N>=50)z6()V q4=0;Xt ramp=lose*1.875,c7=.018;
Vp liftR=7;wp=4;yl=6;f6=4;f7=GAP;Yk<4096;i++)vd[i]=-log((i+.5)/4096.);rb=13;ye=4;f4=2;GAP=6;f5=6;rc=1.5;xu=.06;rg=.05;J H dl=N>=20,q9=bw>.5;if(q9){Vb=qj.jm=0;X9(zp,N,1);X9(zt,N,1);}Y zn=Xo+38.*Z.01,Xj)V T0=dl?zn*(q9?.38:.135):bw*p8(s,qw,1)V Tend=dl?zn*.055:T0*1e-4;Y zj=1./T0,adj=.0;long zf=Wi q7=Zq,en=1./K 1e-9,qi-q7);Vi long zw=0,zb=0;qc j5;qd peak;Y xs=-Z9 R db=0 Zi J P&ko:xr)db+=S(ko Z4);J C qf=N<50?0u:(4*db<N?6:13);Vp fq=15-z4;if(qf)f3(qf);H vv=Qe&&Ul<=B;if(vv){X9(j5.zk,N,4);j5.jl(s);j5.zu=Yv Wq if(Uy||V7!=Wd)j5.zu=Zl}Y yw=1.;S z9=0;Xt td=(Qe)?vc(s):.0;Y qa=.0,qe=1.;P vg=[&](){vv=Zl if(!Qf)Q;P p=ji(U)X q5(p)&&z3(p)<=B)s.jl(p);Yj s=x2;Qf=0;Vi}R yx=0,mid0=0,late0=Wi u9=.625;Y t0=.385;constexpr Y sens=.92,dm=1.1,dn=.28;Y8 tau=15;RNG ce(Hi^0xcd5718a391ULL);Ze bv cf;RNG dq(Hi^0xabb195c18ULL);RNG grow(Hi^0xc0371793ULL)Zi;;zb++T(zb&255)Qw Uh t=Zq;gv=1+ud+S(zb>>10)Jk*en;q4=q0;two.uz=q0;yo=q0<.44?12:12;yv=q0<.42?10:11;f4=3+(q0<.45?-1:1)*Qc(vv&&q0>=t0&&q0<.956 Hn 16383)){t0+=.25;uk=q0;ui.b6();ed(s,j5,qf);xg.xn();ui.j6();xs=-1e20;P ds=[](P ko I kx L;X9(kx,N,-1);Xq)if(ko[i]>=0)kx[ko[i]]=i;Va(kx,N,ko);};ds(el);Ye<Z tau,b5.at)Kt ds(b5.lag[k])Wr vv&&q0>=uk){uk=q0+.052;if(q0>=.12&&q0<.959)xo.jq(s,q0);Yj xo.zl=0.;M vv Hn 2047)){zw+=cb.batch(s,j5,grow,q0,Jd)Wr vv&&xx.z4&&q0>.12&&q0<.963 Hn(xx.z4&16384?1023:xx.z4&32768?16383:4095))){zw+=xx.fg(s,j5,ce,Jd)Wr vv&&q0>=fc Hn(u6-1)))Yr<K 1,256/u6);j++)zw+=arch(s,j5,qw,Jd)X vv&&cf.z4&&q0>=cf.q7&&q0<.982 Hn(cf.r7-1))&&cf.r8(s,j5,dq,Jd))++zw;if(Qe&&q0>=.08+xw.ku*.15)xw.jq(s)X Qe Hn 16383))v6.ys(s,q0)X Qe T!Hh&&q0>=wu.qm){ui.b6();kw(Xj);vb(H0);ui.j6();}wu.gq(s,q0)Wr Qe&&q0>=u9&&q0<.975&&!Wa){u9+=.085;qd b=x2;Y f=x3;wu.tt(b,qi,J7,Hh-960)Q4 x3>f+V8&&x3-s.h7()+qa*Qf>(qe-1)*(x2.qs-Ul)*q3){s=x2;if(vv){Qf=0;j5.jl(s);}}M N>=20&&(zb&16383)Qw T!zb||(zb&Xr==0)kq(s);p6(s)Wr qf T q0>=.03 T!(zb&4095))ui.ef(s)Wr Ky)vr(s,qw)X q9&&(zb&4095)Qw Uh f=s.h7(Q4 f>xs){peak=s;xs=f;M(zb&(xg.j3?32767:Xr)Qw T xg.j3&&Vb==16 T!(yx%8))qj.jm=12+late0++%4;Xh!(yx%2))qj.jm=6+mid0++%6;Yj qj.jm=yx/2%6;}yx++;qj.gq(peak);xg.xn();xs=-Z9;}M(zb&511)Qw Vt=U6 zb>>8)%N);fy(s,u);fy(s,(u+1)%N);wo(s,u);wo(s,(u+1)%N);f2(u,qf);f2((u+1)%N,qf)Wr q9)qe=1.+fd*td*K.0,1.-q0/pEnd);Xh mu0>.0)qe=1.+mu0*K.0,1.-1.2*q0)Wr vv Uh u=q0/dk;if(u>=1.)vg();Yj{if(zb&&!Qf)++z9;if(zb&&Ky){yw=Xl yw*exp(.10*(CH*.18-z9/32.)),.04,4.);z9=0 X!j5.zu&&(zb Xm)Qw)j5.gr(s);}qa=zn*.075*.25*yw*pow(2./.075,u*u);}M dl&&zb&&Ky Uh rate=(zw-zf)/8192.;Y decay=qf&&q9?fade:.01;Y uh=ek*(qf?1.2:1.)*(q9?.019:.003)*pow(decay,q0*(1+curve*(1-q0))*dj)R yy=0;Xq I&h=el[X7]],v=Xv(Ja);yy+=h!=v;h=v;}Y n8=N*(1-exp(-f8*uh*8192/N))V u8=yy/(n8+.02)X Qe){u8*=v6.wv;if(q0>=dn)u8*=dm*b5.ys(s,tau,n8,yy,uh,sens)Wr b4<0)b4=u8;b4+=(u8-b4)*rho;Y v7=Xl-vp*log(.025+live*b4+(1-live)*rate/(uh+1e-6)),-.06,.06);adj=Xl adj+v7,-1.8,1.);zf=zw;}zj=1./(T0*pow(Tend/T0,q0)*exp(adj));}vt=wq/zj;Jo;Y jd=-Qc(qf&&zb%GRate==0 T!bc(Wm,zj,qe,vv?qa:0,jd))O}Xh qf&&(Hi>>60)<(C)z4 T!((Hi&7)?rp(Wm,qp,wj):four(Wm,qp,wj)))O}Xh qf&&U6 Hi>>60))<z4+fq T V1(Hi>>48&15)<yv T!fan(Wm,Jd*Z 10,Qf),jd))O}Xh!rn(Wm))O}Xh!ki(Wm,qf)Vf d=Ud X vv){d+=xo.k4(Xx R j4=j5.zi(m)V zx=Jl;P dt=[&]Qx mw T V5||q4<c7)Q;Y wz=zx*(lose+q4*q4*ramp)X q4>=vs+.01&&d+wz<=mw&&U6 Hi>>34)&15)<fv T d+wz+cd*xm<=mw&&d+zx+1.78*xm<=mw)Q;P jj=Ur T Hl>=N)Q 0.;S Vh[b]Jg]W1 K0-(e&Yw*U7+(e V6*Xz;}V ni=K{jj(D-1,Uv),jj(Xu
,D),jj(Uv-1,Uk)});wz=gateW*wz+em*ni;M n9.mv(s,m,d,zx,q4,zj,qe,mw,d+wz>mw,j5,qa)&&qr(Xx){ze=q4>=vs?yo:J9(je(s,j5,m,d+zx,Vl,ze)){ky.j7(s);++zw X!Qf)Vi}}}X d+zx+qa*j4<=0){dt(0);O}P x4=Yf x)Q3 d+zx<=qa*x;}R q2=j5.zo(s,m,j4,x4)X q2==qc::qy||x4(q2)T!V5&&q4>=c7 I z0=U[D],z1=U[Uv]R g0=j5.zu?0:j5.q1[D]*j5.qt(z0,D+Uk-Uv)+j5.q1[Uv]*j5.qt(z1,D);dt(qa*(g0-j4));}O}if(Jt,m,d+zx-qa*q2)Wl!(V5==2?wk(Xx:V5?jz(Xx:qr(Xx)T!V5&&S(Hi>>50&15)<liftR&&lift(s,m,j5,zx,Vl,qw)){zw++X!Qf)Vi}O M!V5){ve(s,j5,m,q2)Ux{xf(Xx;j5.jq(s,m,q2);}ky.j7(s)Ux{if(d<0&&d+(Jl)<=0 Wl!jo(Xx)O xf(Xx;}zw++X!Qf&&(d>0||vv||qe!=1.)&&Ul<=B)Vi}ui.b6();vg();Vi jc=0 Xp uint16_t kd W8;Xk zm=0;Y3 us(T!Hh){zm=0;Q;}Vz)memset(kd[i],0,Jm(uint16_t)*N)F r=0;r<Hh;++r){J Xe*ko=wu.p[r];Ye+1<Qi)kd[ko[k]][ko[Ue]++;}zm=Hh;}Q6 ke Yg T Hl<0||a>=N||b>=N||!zm)Q.0;Q Jr Y(kd[a][b])/zm);}LX Zs Band{using fh=Zo;Zs vw{fh a,b;vw operator&(vw x Ub{a&x.a,b&x.b};}vw operator|(vw x Ub{a|x.a,b|x.b}Qb fb(W7){Hp|=Ua(k&63)Qb del(W7){Hp&=~(Ua(k&63))Vv Vk(Ub a?Y1(a):64+Y1(b)Vv pop(T a I i=Y1(a);a&=a-1;Q i Vv i=Y1(b)+64;b&=Kr;Q i;}H has(W7 Ub(Hp>>(k&63))&1 Vv qk(Ub J1(a)+J1(b);}operator H(Ub a||b;}};Ze vw qu(S i)Q3{i<64?(Ua i)-1:Wt,i<=64?0ULL:(Ua(i-64))-1}Xp Y8 hm=128,hf=1<<16,hg=1024,h9=24;Zs Job{S at,to,dw,fe,km,zf,zz,qi;ll o,p;vw zy,eo;Jq Line{vw y6,e3;S tm,zf;C hash;Y qv;Jq Ed{Y ee,f;C code;S src;Xy vx;Jq Back{Xy ep,vx;}R qp=244,m1=15,x5=112,ff=6;Y jf=1.;Y rk=.188,wx=.044,dx=.24,disp=.12;S m2[hg*(h9+8)]V er=.11,bins=126;Y dy[4096]V es=.1,mix=1.37,yv=.81,grip=1;S brk L={}R tries=5,land=2;Y cg=1.04,dz=.6,wide=1.4;Qj>mv(Kb I n=Z{N,126,x5/2+Y7(x5)}Q4 Wf>=yv I q7=Y7(N-n+1)X Y7(5)Qw)q7=Y7(2)?0:N-n;X9(brk,N,1)W1{q7,q7+n}Vv qk=Z land,(n+10)/11)V j8=Vd,d3 L,v3 L;S vh L,vu[2]R zg=N,qn We i=1;i<N;i U3 a=Qy,b=X7]V ev=Qn;d3[i]=(ev-grip*(pc[a]+vq[b]))/j8+mix*(zm?ke(U2:xw.zl(U2);vh[i-1]=i;}d3[0]=.5;Y g=1.e6;S Vk=Y7(N),Xd=Y7(N)F r=0;r<tries;r U3 i=1+Y7(Wd),a=Qy R e5=Z j2[a],14)X!e5 Xc u=zd[a][Y7(e5)]R j=Ww X!j||abs(j-i)<n/6||abs(j-i)>dz*N Vf b=d3[i]+d3[j]+(pc[a]+vq[u]-sv(a,u)*Xj+X0(a,u))/j8;if(b<g)Vk=i,Xd=j,g=b;}vu[0]=Vk;vu[1]=Xd;Y fuzz=es*(.5+Wf)V w=wide*Z N,K n,S(n*(1+Wf))))F i=1;i<N;++i I d=N;Yr<qk;j++)d=Z d,abs(i-vu[j]))V z=(d*qk-.42*n)/w;Y near=z;v3[i]=near+cg*d3[i]-fuzz*u0[X8 Xm];brk[i-1]=0;}Ug(vh,vh+n-1,vh+Wd,Ur)Q3 v3[a]<v3[b];});Ye<n-1;k U3 i=vh[k];zg=Z i,zg);qn=K i,qn);brk[i-1]=1;}zg=J7,zg-1);qn=Z N,qn+1)X zg<n/6)zg=J9(N-qn<n/6)qn=N;Q{zg,qn}Vv k2=0,tab[hf]={},loc[hf],own L,kf[hm],xp;C z5[hm]V qv[hm][hm],d4[hm],xu[hm],xa,j8;ll po[hm],pp[hm]R pi[hm];Job vx[hm];Ed wf[hg*(h9+8)];Line Xf[hg],u4[hg];Back c8[hm][hg];Band(){RNG gen(212733)Zi P&x:z5)x=gen.Vq;}Y w Yg)J{Zj e=qb[a][b]W1(e&Yw*xa-(e V6*Xz Qb ch(Kb,S l,S r,H yd){j8=Vd;xa=Xj*Xo;S m=0;X9(own,N,-Hc i=l;i<r;I j=Ja;Ys j<r&&!brk[j-1])++j;Job&z=vx[m++];z.at=i;z.to=j;i=j;}xp=m;if(yd)Jn(vx,vx+m);po[0]=pp[0]=pi[0]=0;Yk<m;i++W4&z=vx[i]R a=z.at,b=z.to;S u5=0,xs=N;Uc Vt=Y6;own[u]=i;u5=K u5,Uy-k+a);xs=Z xs,V7-k+a);}z.zz=b-a;z.dw=yd?r-xs-z.zz:u5-l;z.fe=yd?r-u5-z.zz:xs-l;z.o=Vr;z.p=Vu X yd)V3(z.o,z.p);z.km=U[yd?Kr:a];z.zf=U[yd?a:Kr];po[Ja]=po[i]+z.o;pp[Ja]=pp[i]+z.p;pi[Ja]=pi[i]+z.zz;kf[i]=i;}sort(kf,kf+m,Vy)Q3 vx[i].fe<vx[j].fe;});Yk<m;i++)vx[kf[i]].qi=i;S zi=l?U[l-Kf,qm=r<N?U[r]:N;vx[m].zf=yd?qm:zi;vx[m].km=yd?zi:qm;P et=Ur)Q3 yd?w(b,a):w(U2;}F a=0;a<=m;a++Vt=vx[a].zf,b=a==m?0:a+1,v=vx[b].km;Y z=et(U9;xu[
b]=z;d4[a]=(u==N||v==N)?z*.5:((1-dx)*.5*(z+(yd?vq[u]-pc[v]:pc[u]-vq[v]))+dx*(yd?vq[u]:pc[u]));}Yk<=m;i++){Job&d=vx[i];d.eo={};d.zy={}X i<m)Yu=d.at;k<d.to;k U3 v=Y6 F a:(yd?xr[v]:zy[v])U1 own[a]>=0&&own[a]!=i)d.zy.fb(own[a]);}Y jy[h9]R nn=0,ind[h9]R k=i==m?0:Ja;Yr<=m;j++Uh zo=et(d.zf,vx[j].km)-xu[j]+d4[j?j-1:m]-d4[i];qv[Up=zo/j8;if(zm&&j!=m&&j!=i&&j!=k Uh ns=yd?ke(vx[j].km,d.zf):ke(d.zf,vx[j].km)X ns>.01)zo+=.12*j8*ns;M j==m||j==i||j==k Vf z=zo-disp*j8*(.014*abs(pi[k]-pi[j])+.2*Z 4,K{0,vx[j].dw-pi[k],pi[k]-vx[j].fe}))Q4 nn==m1&&jy[nn-1]>=z Xc t=Z nn,m1-1);Ys t&&jy Kx<z)jy[t]=jy Kx,ind[t]=ind Kx,--t;jy[t]=z;ind[t]=j;nn=Z nn+1,m1);}Yr<nn;j++)d.eo.fb(ind[j]);}}Zy mp(Zw,X6,S l,S r,H yd,Y jp){ch(s,qw,l,r,yd)R m=xp;Line*x=Xf,*y=u4;x[0]={qu(m),qu(m),0,m,0,0}R n=1,qg=-1,ix=Wi xs=1.e-12,u5=-1.;S w0=0,id0=-1;Y ev=rk*j8*(.4+1.2*Wf),eta=wx*j8*1.7*Wf V nz=jf*q3/j8;ev/=j8;eta/=j8;Yk<4096;i++)dy[i]=eta*u0[X8 Xm];Ye<m&&n;k++Ht S e5=0;k2++R yz[256]={}V floor=u5-er;vw d5={~qu(k+1).a&qu(m).a,~qu(k+1).b&qu(m).b}F j=0;j<n;j++W4&t=x[j];vw a=t.y6;S w=kf[t.e3.Vk()],y2=vx[w].fe,at=t.tm;if(y2<at Xc v=t.zf;vw u3={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u3.qk();vw vi=(u3|vx[v].eo)&a;S jb=u3.Vk(Q4 jb+1<m&&a.has(jb+1))vi.fb(jb+1)X y2==at)vi={},vi.fb(w);Ys vi I i=vi.pop()W6&z=vx[i]X z.dw>at||z.fe<at||(i!=w&&y2<at+z.zz)||(z.zy&a)Xc g=gaps+S(i&&a.has(i-1))+S(a.has(Ja))-Qc(g>ff)O ll hl=J9(i!=jb){vw b=a&qu(i);Ys b Vt=b.Vk()R e;if(u<64){fh ks=(~b.a)&(Wt<<u)X ks){e=Y1(ks);b.a&=(Wt<<e)Ux{e=64;b.a=0;}}Yj{fh ks=(~b.b)&(Wt<<(u-64));e=64+Y1(ks);b.b&=(Wt<<(e-64));}hl+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qv+qv[v][i]-hl*nz;vw bq=a;bq.del(i)X bq.a==d5.a&&bq.b==d5.b Uh qs=d+qv[i][Ue X qs>xs)xs=qs,qg=k,w0=j,id0=i;}C h=t.hash^z5[i]R b=(h+z5[i]*13585u)W9;Y fit=d-ev*g+dy[X8&4095]X fit<floor&&n>qp/2&&h!=0 Xc e;if(tab[b]==k2&&wf[loc[b]].code==h&&wf[loc[b]].vx==i){e=loc[b]X d<=wf[e].ee)O yz[m2[e]]--Ux tab[b]=k2,loc[b]=e=e5++R bin=84+S(Xl(fit-u5)*bins,-84.,171.));yz[bin]++;m2[e]=bin;wf[e]={d,fit,h,j,(Xy)i};}}S ff=qp,vy=255;Ys vy>0&&ff>yz[vy])ff-=yz[vy--]X e5>=qp)u5+=(vy-84)/bins;Yj u5=K-2.5,u5-.2);n=0;Y0<e5&&n<qp;a U3 b=m2[a]X b<vy||(b==vy&&--ff<0)Xc j=n++W6&c=wf[a]R i=c.vx;P&z=vx[i]W6&t=y[j];t=x[c.src];c8[k][j]={(Xy)c.src,(Xy)i};t.qv=c.ee;t.y6.del(i);t.e3.del(z.qi);t.tm+=z.zz;t.zf=i;t.hash=c.code;}V3(x,y)Wr qg>=0 I ids[hm];ids[qg]=id0;ix=w0;Yu=qg-1;k>=0;k--W4 z=c8[k][ix];ids[k]=z.vx;ix=z.ep;}P p=U;Yp=yd?r-pi[qg+1]:l;Ye<=qg;k++W4&z=vx[ids[yd?qg-k:k]]F j=z.at;j<z.to;j++)p[a++]=U[j]Wr!q5(p))Q;if(z3(p)>B)jf=Z 32.,jf*1.35);Yj{jf=K 1.,jf*.91)X mb(p)>s.h7()+1.e-12)s.jl(p),Vi}}}Zy tx(Zw,X6,Y jp){Ys Zq<jp W4[l,r]=mv(s,qw)R a=r-l;mp(s,qw,l,l+a,Y7(2),jp);}}};Y3 d6(Zw,Q7){G>ya(N),w1(N);H vj=Yv Ys vj&&Zq<qi){vj=Zl Y0<N&&Zq<qi;a++)E zz=1;zz<=4;zz++)E dir=0;dir<2;dir++)E d=1;d<N;d++){Jo;V5=J9(dir==0){Js=a+zz;Xu=Uv+d-1 Ux{Uv=a;Xu=a+zz-1;D=a-d;M D<0||Xu>=N||Uv>Xu)Yt xh(Hq&&jo(Xx){xf(Xx;vj=Yv}M Hj)Yt Vz I fs=N,lp=-1;Wh:xr[X7]])fs=Z fs,X2)F u:zy[X7]])lp=K lp,Ww);ya[i]=fs;w1[i]=lp;}Y0+2<N&&Zq<qi;++a I x=Hd],cMax=Z{Wd,hi[x],ya[a]-1})F c=a+2;c<=cMax;++c I y=Ka]X lo[y]>a||w1[c]>=a)O Jo{};V5=1;Js=-1;Xu=c;ux(Hq&&k9(Xx){xf(Xx;vj=Yv Yt}}}}Vi}Y3 x8(qd&jg,U0&ja){qd jh;jh.jl(ja);H d7=jg.qs>B?jh.qs<jg.qs:jh.qs<=B&&jh.h7()>jg.h7()+V8;if(d7&&q5(ja)){jg=Q9(jh);ql(jg);}Jp w2(Zw,X6,S zg,S qn,Y k3){Zs c9{G>vk,w3;Zh<ll>x6{0};}xq[2];G>ga(N
,-1),jy(N,0)R zh=0;Vp fg=1+Y7(6)F k=zg;k<qn;I jp=Z qn,k+1+Y7(fg))Zi;k<jp;++k J3=Y6;c9&c=xq[zh];ga[v]=zh;c.vk.W3;jy[v]=S(c.vk Z4);c.x6.Zk c.x6.Wv()+U8);}zh^=1;M Ql.Xb)Q;E d=0;d<2;++d)Wh:xq[d].vk I y3=0;U4 U1 ga[u]==1-d)y3=K y3,jy[u]);xq[d].w3.Zk y3);}Vp n0=Kh Z4,n1=Ql Z4,ul=2*(n1+1);Xt q6=-1e100;J8>dp((n0+1)*ul,q6);Zh<C char>z7(dp Z4,0);Vp zi=Xv(zg-1),u4=Xv(qn);Xt m3=Wo W6 et=Yf u,Uo m3*sv(U9-X0(U9;};dp[0]=dp[1]=0;Yk<=n0;++i)Yr<=n1;++j I x7=i*ul+2*j,k=zg+i+j;if(dp[x7]==q6&&dp[x7+1]==q6 Xc prev0=i?Kh[i-1]:zi,prev1=j?Ql[j-1]:zi;ll y7=L0+Yh[zg]+xq[0].x6[i]+xq[1].x6[j]F d=0;d<2;++d I h=d?j:i,other=d?i:j;J c9&c=xq[d]X h==S(c.vk Z4)||c.w3[h]>other Xc v=c.vk[h]X k<Vg||k>X5 Vf f0=dp[x7]+et(prev0,v),f1=dp[x7+1]+et(prev1,v)R v8=d?x7+3:x7+ul;dp[v8]=K f0,f1)-k3*Y(y7*Un)/B;z7[v8]=f1>f0;}}S i=n0,j=n1,off=i*ul+2*j;S d=dp[off+1]+et(Ql.Wv(),u4)>dp[off]+et(Kh.Wv(),u4);G>p=U;Yu=qn-1;k>=zg;--k I kx=z7[i*ul+2*j+d];Qg=d?Ql[--j]:Kh[--i];d=kx;}x8(s,p);Jp kg(Zw,X6,S qp,S eu,Y k3,Q7){Zs ew{S J2,U5,um,m4;ll x6,qe;};Zh<ew>xp;G>w0(N)Vj I b=Z N,a+1+Y7(eu));ew u{a,b,0,N,Vr,Vu}F h=a;h<b;++h J3=U[h];w0[v]=xp Z4;u.um=K u.um,Vg-(h-a));u.m4=Z u.m4,X5-(h-a));}xp.Zk u);a=b;}Vp n=xp Z4;qp=Z qp,n);Vp t1=1<<(qp-1),x5=2*qp,ju=t1*x5;Xt q6=-1e100;G>d8(n*qp,0)F Xf=0;Xf<n;++Xf)Kg<qp&&Xf+t<n;++t){J ew&u=xp[Xf+t]F h=u.J2;h<u.U5;++h)E p:zy[U[h]]I n5=w0[p]X n5>=Xf&&n5!=Xf+t)d8[Xf*qp+t]|=1<<(n5-Xf);}}Xt xa=Wo;J8>bl(n*(4*qp+1))F a=0;a<n;++a)E b=J7,a-2*qp);b<Z n,a+2*qp+1);++b I x=U[xp[a].U5-1],y=U[xp[b].J2];bl[a*(4*qp+1)+2*qp+b-a]=xa*sv(x,y)-X0(x,y);}J8>dp(ju,q6),qm(ju);Zh<C Xy>Wv((n+1)*ju);G>qk(t1),y4(1<<qp)F m=1;m<t1;++m)qk[m]=qk[m>>1]+(m&Hc m=1;m<(1<<qp);++m)y4[m]=(m&1)?1+y4[m>>1]:0;dp[qp-1]We kr=0;kr<n;++kr T(kr&7)Qw&&Hj)Q;fill(qm.Z0,qm.Uw,q6)F m=0;m<t1;++m I Xf=kr-qk[m]X Xf<0||Xf>=n Xc kh=m<<Qc(n-Xf<qp&&(kh>>(n-Xf))Xc qz=xp[Xf].J2;ll y7=L0+Yh[qz]F ks=kh;ks;ks&=ks-1){J P&u=xp[Xf+Vs(ks)];qz+=u.U5-u.J2;y7+=u.x6 Vv kk=((1<<Z qp,n-Xf))-1)&~kh Zi;kk;kk&=kk-1 I t=Vs(kk),b=Xf+t X(d8[Xf*qp+t]&~kh)||qz<xp[b].um||qz>xp[b].m4 Xc w4=kh|(1<<t),jv=y4[w4],v8=(w4>>(jv+1))*x5+qp+t-jv;Y qg=q6;S xu We z=0;z<x5;++z Uh v3=dp[m*x5+z]X v3==q6)O Yp=Xf+z-qp;if(a>=0)v3+=bl[a*(4*qp+1)+2*qp+b-a]X v3>qg){qg=v3;xu=m*x5+z;}M qg==q6)O qg-=k3*Y(y7*xp[b].qe)/B;if(qg>qm[v8]){qm[v8]=qg;Wv[(kr+1)*ju+v8]=xu;}}}dp.V3(qm)Vv z=max_element(dp.Z0,dp.Z0+x5)-dp.Z0 X dp[z]==q6)Q;G>p(N)R U5=N;E kr=n;kr>0;--kr I Xf=kr-qk[z/x5],n5=Xf+z%x5-qp;J P&u=xp[n5];U5-=u.U5-u.J2 Q8(Qd+u.J2,Qd+u.U5,p.Z0+U5);z=Wv[kr*ju+z];}x8(s,p);Jp w5(Zw T N>18||Ul<=B)Q;Vp V4=1<<N;Zh<ll>y7(V4,L0),qg(V4,B+1);Zh<C char>z7(V4);G>y3(N,0)Qh)E p:zy[v])y3[v]|=1<<p;qg[0]We zv=0;zv<V4;++zv T zv)y7[zv]=y7[zv&(zv-1)]+hj[Vs(zv)]X qg[zv]>B Xc qz=K8(zv)F zg=(V4-1)^zv;zg;zg&=zg-1 J3=Vs(zg)X(y3[v]&~zv)||qz<Vg||qz>X5)O ll qs=qg[zv]+y7[zv]*Un+U8*t6[v]R v8=zv|(1<<v)X qs<qg[v8]){qg[v8]=qs;z7[v8]=v;}}M qg.Wv()<=B){G>p(N)R zv=V4-1;Yu=Wd;k>=0;--k){Qg=z7[zv];zv^=1<<Qg;}s.jl(p);Vi}}CW J5 w6(Zw,Q7){G>ja(N),y3(N)Qh)U4)y3[v]|=1<<u;C ex=0;H y5=Zl P e7=[&](P&&self,W7,S zv,ll y7,ll qs,Y g,Y e)->Zy{if((++ex&4095)Qw&&Hj)y5=Yv if(y5||qs>B)Q;if(k==N Uh f=w9(g)-Y(qs)/B-.002*e;if(f>x3){s.jl(ja);Vi}Q;}Vw U1!(zv&(1<<v))&&X5<k)Q;Vw T(zv&(1<<v))||(y3[v]&~zv)||Vg>k Xc zf=k?ja[k-1]:-1;ja[k]=v;self(self,k+1,zv|(1<<v),y7+U8,qs+Un*y7+t6[v]*U8,g+sv(Ku,e+rv(Ku);}};e7(e7,0,0,L0,0,0,0)W1!y5;Jp ut(Zw,Q7 T N
<=10||Hj)Q;Zh<G>>hl(N+1);Zh<ll>t2(N+1,L0)R ey=0;Ye<=Qi){Vw T X5<k)t2[k]+=U8;Xh Vg<k&&X5>=k)hl[k].W3;}ey=K ey,V1 hl[k]Z4)X ey>20)Q;}Zh<G>>un(N+1,G>(N,-1));Ye<=Qi)E Qk<V1 hl[k]Z4;++b)un[k][hl[k][b]]=b;P w7=[&]Qx xa,Y qe)->G>{Zs St{Zj zv;Xe zf;Y v3;S z7;};Zh<Zh<pair<Xe,Xe>>>v4(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,.0,-1});Y8 d9=1<<20,m5=24000;Zh<Zo>nd(d9,Wt);G>ez(d9,-1),pg;pg.reserve(16384);Ye<Qi T(k&7)Qw&&Hj)Q{}R v5=0,kl=-1;G>elig;Vw)if(Vg<=k&&X5>=k){elig.W3 X X5==k T un[k][v]>=0)v5|=1<<un[k][v];Yj kl=v;}}S szK=V1 hl[k]Z4,t3[22]F Qk<szK;++b)t3[b]=un[Ue[hl[k][b]];Zs EI{S v,ob,nb;Zj cj;};Zh<EI>einf;Wh:elig){H blk=Zl Zj cj=0;U4 T V7<k Xc bu=un[k][u]X bu>=0)cj|=1u<<bu;Yj{blk=Yv Yt}M!blk)einf.Zk{v,un[k][v],un[Ue[v],cj});}P&curL=lay[k&1]W6&vl=lay[!(k&1)];vl.clear()F qz:pg){nd[qz]=Wt;ez[qz]=-1;}pg.clear()F si=0;si<V1 curL Z4;++si){J St&st=curL[si];Zj gb=W2 v5&~st.zv;S gc=K8(gb)+(kl>=0?1:0)X gc>1)O ll y7=t2[k];Zj mm=st.zv,proj=0;Ys mm I b=Vs(mm);mm&=mm-1;y7+=hj[hl[k][b]]R nb=t3[b]X nb>=0)proj|=1u<<nb;}for(J P&ei:einf J3=ei.v;if(ei.ob>=0&&((st.zv>>ei.ob)&1u)Wl gc==1 T kl>=0 T v!=kl)O}Xh ei.ob<0||!((gb>>ei.ob)&1u))O M(ei.cj&~st.zv)!=0)O Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)V lk=st.zf>=0?(xa*sv(st.Ku-X0(st.Ku):.0;Y nv=st.v3+lk-qe*Y(y7*Un+U8*t6[v])*q3;Zo z5=((Zo)nm<<10)|(Zo)(v+1)R h=U6 z5*Jw)>>(64-20));Ys nd[h]!=Wt&&nd[h]!=z5)h=(h+1)&(d9-1)X nd[h]==Wt){nd[h]=z5;ez[h]=V1 vl Z4;pg.Zk h);vl.Zk{nm,(Xe)v,nv,si})Ux{S ix=ez[h]X nv>vl[ix].v3){vl[ix].v3=nv;vl[ix].z7=si;}}}M vl.Xb)Q{}X vl Z4>m5){Ug(vl.Z0,vl.Z0+m5,vl.Uw,[](J St&a,J St&b)Q3 a.v3>b.v3;});vl.V2(m5);}v4[Ue.reserve(vl Z4)Zi P&v:vl)v4[Ue.emplace_back(v.zf,v.z7);}P&fin=lay[N&1]X fin.Xb)Q{}R bi We i=1;i<V1 fin Z4;++i)if(fin[i].v3>fin[bi].v3)bi=i;G>ord(N)R ci=bi;Yu=N;k>=1;--k){ord[k-1]=v4[k][ci].Vk;ci=v4[k][ci].Xd;K9 ord;}V qe=1.;E it=0;it<5&&Zq<qi;++it Uh xa=1./K 1.,vn+(Wa?s.hh:x2.hh))W6 p=w7(xa,qe)X p.Xb)Yt ll c=z3(p)V ne=x3;x8(s,p)X c>B)qe=Z 1e6,qe*2.5+.5);Xh qe>1.)qe=K 1.,.5*(1.+qe));Xh it>=1&&fabs(x3-ne)<V8)Yt}}S main(){T_START=CK::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xt TL=atof(envs("ROUTE_TL","4.75"));RNG qw(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);nk();N Wx;L0=zr();B=zr();Qv.V2(N);hj.V2(N);jw.V2(N);t6.V2(N);vn=0;Xq){Qv[i]=fi();hj[i]=zr();jw[i]=zr();t6[i]=zr();vn+=Qv[i];ph+=jw[i]*L0+hj[i]*t6[i];}SR.assign(Zt)N*N,0)Jv[i]=Z uu(),100000u)Jv[i]|=Z uu(),1000u)<<17;S hm Wx;xr.Ui,{});zy.Ui,{})F e=0;e<hm;e++Vt Wx-1,v Wx-1;xr[u].W3;zy[v].Zk u);}lo.V2(N);hi.V2(N);Xq){lo[i]Wx-1;hi[i]Wx-1;}h3=vn+100.*(Wd);q3=1./Qx)B;vo();Xq)fj[i]={S(hj Qs,Jf}V t4=0;Y0<N;a++Uh m We Qk<N;b++)m=K m,sv(U2);t4+=m;}pw=K 1.,vn+.7*t4);ra=.15;mj();kw(1./pw);xl();Kz>kn;G>e0=kt([](S,Uo zq(v);}Q4 e0.Xb||!q5(e0)){Vc none(N,0);e0.clear();np(none,0,&e0);}Hk"edf",e0}Q4 N>1)Hk"sidney",ji(wb(Z Kq.14,Zq+.55)))}Q4 N>1)Hk"nn",kt([](S zf,Uo zf<0?1e-9*zq(v):fo(Ku;})})V jk=J9(N>1&&N<=600)Hk"cc",ji(pz(jk))}Q4 N>10)me(kn,qw,Kq.13);qd k8;H e1=Zl Y yb=-Z9;ll xe=numeric_limits<ll>::K)Zi P&[name,p]:kn T!q5(p))O ll c=z3(p)V f=mb(p);H e2=!e1||(c<=B&&(xe>B||f>yb))||(c>B&&xe>B&&c<xe)X e2){k8.jl(p);e1=Yv yb=f;xe=c;}M!e1 T!q5(e0))Q 1;k8.jl(e0);}ql(k8);H exact=N<=10&&w6(k8,Kq.8)X N>=2&&!exact){w5(k8);ut(k8,Z Kq.25,Zq+.45)Q4 k8.qs>B){kg(k8,qw,7,1,1e10,Kq.2)F va=0;va<8&&k8.qs>B&&Zq<Kq.18;++va)w2(k8,qw,0,N,1e6)F t5=0;k8.qs>B&&Zq<Kq.96
;++t5){qd z2=k8;if(t5%3==1){J P&p=kn[Y7(kn Z4)].Xd;if(q5(p))z2.jl(p);}wl(z2,qw,Z Kq.96,Zq+Kq.065)Q4 z2.qs<k8.qs)k8=Q9(z2)X k8.qs>B)kg(k8,qw,7,1+Y7(5),1e10,Kq.96);}}ql(k8);{S uo=0;Vz)uo+=hi[i]-lo[i];xg.j3=uo>.26*N*N&&hm<2*N;Y ug=N>=150&&uo>.22*N*N&&hm<3*N?.91:.82;ej(k8,qw,Kq(N<50?.962:ug),.7);k8=Wa?k8:x2;if(N>=50&&!Wa Uh tm=Zq X Hh)wu.tt(k8,Z Kq.945,tm+Kq.05));us()V preBF=x3;Ze Band w;w.tx(k8,qw,Kq.98)X Hh&&x3>preBF+V8&&Zq<Kq.990){k8=x2;wu.tt(k8,Z Kq.992,Zq+Kq.015),J7,Hh-960));}}}qd s=Wa?k8:x2;d6(s,Kq.994)X!Wa&&Zq<TL){s=x2;d6(s,TL);}}U0&up=(!Wa&&q5(x2.p)&&z3(x2.p)<=B)?x2.p:k8.p;string buf Ut){buf+=to_string(up[x9?Wd-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)W1 0;}
