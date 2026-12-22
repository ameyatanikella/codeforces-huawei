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
#define W continue;
#define P const
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define Zl false;
#define X ;if(
#define M unsigned
#define H auto
#define J [505]
#define Zq uint64_t
#define Zr u=0;u<N;u++)
#define Zs struct
#define Zt elapsed()
#define U s.p
#define Zv (size_t
#define Zw size_t
#define Zx v=0;v<N;
#define Zy qd&s
#define Zz void
#define Z0 i=0;i
#define O bool
#define Z min(
#define Z3 begin()
#define Z4 .size()
#define Z5 inline
#define K Q Zl
#define F ){S
#define G Zh<S
#define Z9 numeric_limits<Y>::infinity()
#define Ya Q true;
#define Yb P Zy,P qx&m
#define Yc Zy,P qx&m
#define Yd P Zy
#define Ye E k=0;k
#define Yf E Z0
#define Yg (S a,S b
#define Yh s.PO
#define Yi [&](S
#define Yj E j=0;j
#define Yk S a=m.a,b=m.b,c
#define V ;E
#define Ym s.PP
#define R ;S
#define Yo else
#define T ){if(
#define Yq E Zx v++)
#define Yr S a
#define Ys s.qy
#define Yt E k
#define Yu 524287)
#define Yv while(
#define Yw sizeof(S)
#define Yx true;
#define Yy break;
#define Yz a=m.a,b=m.b,c
#define L max(
#define Y1 E a=0;a
#define Y2 Yv IN[IP]>='0'&&IN[IP]<='9'
#define Y3 u][v]
#define Y4 Ze Zz
#define Y5 Ze Z5
#define Y6 U[k]
#define Y7 qw.qh
#define Y8 Y qf,Y qb
#define I ;Y
#define Xa constexpr S
#define Xb __builtin_ctzll
#define Xc empty()
#define Xd )W S
#define Xe second
#define Xf int16_t
#define Xg front
#define C ;}if(
#define Xi clamp(
#define Xj }if(
#define Xk IN[IP]
#define Xl Yf<N;i++
#define Xm Yo if(
#define Xn .002*rv
#define Xo Ze S
#define Xp s.qn
#define Xq &65535
#define Xr .001
#define Xs ;}Ze
#define Xt 131071)
#define Xu Ze Y
#define Xv P Y
#define Xw m.c
#define Xx short
#define Xy s.at
#define Xz hi[v]
#define X0 Ys[v]
#define X1 s,m)
#define X2 >>17)
#define D m.a
#define X4 RNG&qw
#define X5 .000002
#define X6 qw.qm()
#define X7 lo[v]
#define X8 fill_n
#define X9 copy_n
#define Va U[i
#define Vb r.qh
#define Vc qj.qk
#define Vd Zh<char>
#define Ve Xr+38*Z.01,Xp)
#define Vf qr+=m.dC;s.Gi+=m.um
#define Vg s,m
#define Vh x=U[a],y=U
#define Vi V a=0;a<N;
#define Vj first
#define Vk (IN[IP++]-'0')
#define Vl )W Y
#define Vm ql(s);
#define Vn s.Ei+=m.un;s.kp();
#define Vo P S
#define Vp )P{Q
#define Vq u,v)
#define Vr Yh[b]-Yh[a]
#define Vs __builtin_ctz
#define Vt F u
#define Vu Ym[b]-Ym[a]
#define Vv E Zx++v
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
#define V7 m.xw
#define V8 >>19)
#define V9 hi[u]
#define Ua Zy,qc&w
#define Ub 1e-12
#define Uc Y5 O
#define Ud Yt=a;k<b;k++
#define Ue k+1]
#define Uf memcpy(
#define Ug 1./L 1.,kz+
#define Uh nth_element
#define Ui E Zr
#define Uj J J
#define Uk assign(N
#define Ul Xw+1
#define Um s.qr
#define Un qc::qt
#define Uo qf,qb
#define Up jp[v]
#define Uq S v){Q
#define Ur 1ULL<<
#define Us >>32)
#define Ut memmove(p
#define Uu v:xr[u]
#define Uv ;Ye<N;k++
#define Uw m.dC
#define Ux )if(
#define Uy end()
#define Uz m.b
#define U0 lo[u]
#define U1 S v
#define U2 P G>
#define U3 a,b)
#define U4 =0;E
#define U5 r.qm()
#define U6 E u:zv[v]
#define U7 end
#define U8 {Q
#define U9 ++F
#define Wa S((
#define Wb hf[v]
#define Wc xx.p.Xc
#define Wd Yf<x.n;i++
#define We U[g-1],v=U[g]R
#define Wf ;}Yo
#define Wg qw.ng()
#define Wh sizeof
#define Wi E v
#define Wj N-1
#define Wk 0;Y
#define Wl zv[v]
#define Wm )W if(
#define Wn a<0||b
#define Wo s,qw,m
#define Wp s.zr(D,Xw);
#define Wq x=U[p1],y=U[p2
#define Wr K S
#define Ws Xr*Xp
#define Wt P Zj hk=0x1FFFFu;m.um=Wa n1&hk
#define Wu back
#define Wv ;}Zz
#define Ww m.um
#define Wx m.un
#define Wy ){H
#define Wz Ys[u]
#define W0 =V2 zq()
#define W1 Yq if(y2[v]
#define W2 ji(Vg,1,qf)
#define W3 y==x||y==x+1)K
#define W4 Uo,za-1)){vv.tl
#define W5 ;Q
#define W6 (Zj)
#define W7 Zk v)
#define W8 float
#define W9 V Zr
#define Qa S u
#define Qb S k
#define Qc >>16
#define Qd ~0ULL
#define Qe template<class
#define Qf U.Z3
#define Qg q6&&qe
#define Qh j8.q8
#define Qi p[k]
#define Qj V Zx++v
#define Qk N;++k
#define Ql pair<S,S
#define Qm b=0;b
#define Qn E t=0;t
#define Qo xp[1].vh
#define Qp F p1=D,p2=Xw
#define Qq sv(U3*Xp-Xn(U3
#define Qr F Yz=m.j,d=Ul
#define Qs Ys[ye[Vb(x7)]]
#define Qt ;Wx=Wa n1 X2+(n2 X2+(n3 X2
#define Qu Wx+=Wa t X2+(z X2)-Wa l X2
#define Qw ;H
#define Qx Z 1.,
#define Qy [i])
#define Qz L 0.,yo.z2-wu)-z4-1.e-12
#define Q0 ==0
#define Q1 (Y
#define Q2 };Zs
#define Q3 1;if
#define Q4 Va-1]
#define Q5 ]X v<0)K
#define Q6 X!w.q8)Vm Ya
#define Q7 Yd,RNG&r,qx&m
#define Q8 v=0;Y2)v=v*10
#define Q9 Zi Zw Z0<q Z4;i++)for(H
#define Ja qx m X!j7(Wo)Vl d=ji(Vg
#define Jb )X
#define Jc Ze G
#define Jd Y5 Y
#define Je Y qi
#define Jf S(jp Qy,Xf(lo Qy,Xf(hi Qy
#define Jg ;copy
#define Jh Yg)U8
#define Ji std::move
#define Jj d8[Y3
#define Jk i+1
#define Jl qa[Y3
#define Jm p+x,Yw*y)
#define Jn ;Zj e=qa[x][y
#define Jo -Wa o1 X2+(o2 X2+(o3 X2
#define Jp Uz-D,y=Ul-Uz,t J X x
#define Jq X t>qi)Yy Y q1=(t-q9)
#define Jr x8>=0?x8:p8[X6&4095]/zp
#define Js reverse
#define Jt constexpr Y
#define Ju }CW Y4
#define Jv 0;if
#define Jw D=a;Uz
#define Jx Zi Zw Z0<Zv)N*N;i++)SR
#define Jy 0x9e3779b97f4a7c15ULL
#define Jz -Yh
#define J0 w.zj(m)
#define J1 SR[Zv)a*N+b]
#define J2 j=l;j<=h;j++
#define J3 Yb F Yz=Xw,gj=b-a,gk
#define J4 Ww+=Wa t&Xt+(z&Xt)-Wa
#define J5 size
#define J6 __builtin_popcountll
#define J7 begin
#define J8 F v
#define J9 Ze O
#define Ka -Ym
#define Kb L 0
#define Kc Zh<Y
#define Kd U[c
#define Ke qu[Y3
#define Kf sv(Vq
#define Kg Yd,X4
#define Kh Yu-S
#define Ki V8-S
#define Kj qf*q0
#define Kk jp[u]
#define Kl 1]:N
#define Km xp[0].vh
#define Kn w[Zv)a*n
#define Ko wh+(b-a)
#define Kp X5*v.e+v.cc
#define Kq w=0;w<he;w++
#define Kr u=0;u<N;++u
#define Ks t,Yw*x)Wf{Uf t,Jm;Ut
#define Kt 56&15)<yd&&na)u=jv[(
#define Ku TL*
#define Kv i,j
#define Kw ;k++)
#define Kx zd,v)
#define Ky vt[u]
#define Kz &&Vc>=4
#define K0 [t-1]
#define K1 (zg&8191)Q0
#define K2 Zh<pair<string,G>>
#define K3 vt[x]+k8[y]
#define K4 ++k9){Vz V6 qg=-1e6
#define K5 ;Wp s.Vf;Vn w.jj(Vg
#define K6 Q1)Gi*Xr;h8=Q1)Ei*Xr
#define K7 Wa o1&hk)+(o2&hk)+(o3
#define K8 {Uf t,p,Yw*x);Ut,Jm
#define K9 K V7=2;Jw=b;Xw=d-1
#define Ha ;J4 l&Xt+(h&Xt);Qu+
#define Hb __builtin_popcount
#define Hc }Q
#define Hd ;}Y
#define He e.to
#define Hf 0;S
#define Hg U[a
#define Hh b-1
#define Hi ]+qa
#define Hj w.qv
#define Hk wq.n
#define Hl Zt>=qi
#define Hm kg.Zk{
#define Hn J={}
#define Ho array<ll,3
#define Hp Yj<N;j++
#define Hq (k<64?a:b)
#define Hr Jh(Wn<0)?.0:Q1)(J1
#define Hs i=Wj;i>=0;i--Vt=y4
#define Ht Um+Uw,s.Gi+Ww,s.Ei
#define Hu T!(k&3)&&Zt>kt)Yy
#define Hv g[q[i]]Ux e.fd>Ub&&
#define Hw Uf p+y,Ks+y,p,Yw*x
#define Hx [i]-vt[j]:qu[Vx-k8
#define Hy ;Zj l=sr(x,v),h=sr
#define Hz ((v>=B0)-(u>=B0)))
#define H0 vc(B0-1,B0);vw(a-1
#define H1 s);xl();fy(qe);z5(
#define H2 Vw+D,x=Jp<y)K8;Hw)
#define H3 ,z=sr(y,v)Ha(h X2)
Zs RNG{Zq s;explicit RNG(Zq x):s(x?x:88172645463325252ULL){}Zq qm(){s^=s<<13;s^=s>>7;s^=s<<17;Q s Hd ng()U8(qm()>>11)*(1./9007199254740992.)V5 qh(S n)U8 V2(((qm()Us*(Zq)W6 n)Us;}};Ze P char*envs(P char*k,P char*d){P char*v=getenv(k)W5 v?v:d Xs Vd IN;Ze Zw IP=0;Y4 nh(){IN.V3(1<<22);Zw xq=0 Zi;;T xq==IN Z4)IN.V3(IN Z4*2);Zw r=fread(IN.data()+xq,1,IN Z4-xq,stdin)X r==0)Yy xq+=r;}IN.V3(xq);IN.Zk 0);}Y4 w4(){Yv Xk&&(Xk==' '||Xk=='\n'||Xk=='\r'||Xk=='\t'||Xk=='\v'||Xk=='\f'))IP++Xs ll zq(){w4();ll Q8+Vk;Q v Xs Zj us(){w4();Zj Q8+W6 Vk;v*=1000;if(Xk=='.'){IP++;Zj zm=100;Y2){v+=zm*W6 Vk;zm/=10;}Hc v Xs Y ff(){w4()I Q8+Vk X Xk=='.'){IP++I f=.1;Y2){v+=Vk*f;f*=.1;}Hc v;}Xo N;Ze ll L0,B;Ze Kc>Qv;Ze Zh<ll>hf,jp,t4;Ze Zh<Zj>SR;Ze Zh<G>>xr,zv;Jc>lo,hi;Xu kz,h2;Y5 Zj sr Jh(Wn<0)?0u:J1;}Jd sv Hr&0x1FFFFu)*Xr;}Jd rv Hr X2*Xr;}Jd w5(Y hg)U8 h2==0?.0:log(L kz+hg,Ub))Xs Y q0=1.;Jd ut(Y hg,Y qn,Y dG T h2==0)Q.0;if(qn>1.||kz+hg+dG<1.)Q w5(hg+dG)-w5(hg)I x=dG*qn;if(x>=.05||x<=-.05)Q w5(hg+dG)-w5(hg)W5 x*(1.-x*(.5-x*(1./3.-x*.25)));}Jd w6(Y z V6 zc=z>-20.?z:-20.;zc=zc<.0?zc:.0;int32_t kn=(int32_t)(12102203.0f*(W8)zc+1064986823.0f);W8 r;Uf&r,&kn,Wh r)I v=z>-20.?Q1)r:.0;Q z>=.0?1.:v Xs O xh;Ze ll pc;Ze ll zy(U2&p){ll y3=0,c=pc;E a:p){c+=jp[a]*y3;y3+=hf[a];Hc c;}Y4 m0(U2&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N Kw{Zj v=SR[Zv)Qi*N+p[Ue];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y4 ga(U2&p,Y&hg,Y&h8){ll Gi,Ei;m0(p,Gi,Ei);hg=K6 Xs Y w7(U2&p V6 hg,h8;ga(p,hg,h8)W5 w5(hg)-Q1)zy(p)/Q1)B-.002*h8 Xs O q4(U2&p T(S)p Z4!=N)K G>qy(N,-1)Uv T Qi<0||Qi>=N||qy[Qi]!=-1)K qy[Qi]=k;}Ui{if(qy[u]<U0||qy[u]>V9)K E Uu Ux qy[u]>=qy[v])K}Ya}Zs Data{S o,p;Xf e,l;};Ze Data fg J;Jc>y4;Xo pd=0;Ze Zh<Zq>pe,v6;Uc m1 Jh(pe[Zv)a*pd+(b>>6)]>>(b&63))&1ULL;}Uc fh Yg){P Zq*da=&v6[Zv)a*pd],*ab=&pe[Zv)b*pd]V w=0;w<pd;++w)if(da[w]&ab[w])Ya K}Uc pf Jh a!=b&&!m1(U3&&L lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!fh(U3;Ju vj(){G>pg(N,0)W9 E Uu)pg[v]++;y4.clear();G>st;Ui if(!pg[u])st.Zk u);Yv!st.Xc Vt=st.Wu();st.pop_back();y4.Zk u)V Uu Ux--pg[v]Q0)st.W7 V5 he=(N+63)/64;pd=he;Zh<Zq>fi(Zv)N*he,0),e4(Zv)N*he,0)V Hs[i]V Uu){fi[Zv)u*he+v/64]|=Ur(v%64)V Kq)fi[Zv)u*he+w]|=fi[Zv)v*he+w];}}Xl J8=y4[i]V u:Wl){e4[Zv)v*he+u/64]|=Ur(u%64)V Kq)e4[Zv)v*he+w]|=e4[Zv)u*he+w];}}pe=e4;v6=fi;H m2=[&](P Zh<Zq>&bs,Qa){G>ul;E Kq){Zq x=bs[Zv)u*he+w];Yv x F b=Xb(x);ul.Zk w*64+b);x&=x-1;}Hc ul;}V round=0;round<4;round++){O k2=Zl E Hs[i];G>d=m2(fi,u)X d.Xc)W G>hs;Wi:d)hs.Zk Xz);sort(hs.Z3,hs.Uy)R qg=V9 Zi Zw k=0;k<hs Z4 Kw qg=Z qg,hs[k]-V2(k+1)Jb qg<V9){V9=qg;k2=Yx}}Xl J8=y4[i];G>a=m2(e4,v)X a.Xc)W G>ls;E u:a)ls.Zk U0);sort(ls.rbegin(),ls.rend())R qg=X7 Zi Zw k=0;k<ls Z4 Kw qg=L qg,ls[k]+V2(k+1)Jb qg>X7){X7=qg;k2=Yx}Xj!k2)Yy}}J9 ni(P Vd&ph,S q9,G>*ul=nullptr){G>pg(N,0)W9 if(!ph[u])E Uu)pg[v]++;Zh<G>>w8(N+1);priority_queue<Ql>,Zh<Ql>>,greater<Ql>>>y5;H m3=Yi v,Qb T X7<=k)y5.push({Xz,v});Yo w8[X7].W7;}W9 if(!ph[u]&&pg[u]Q0)m3(u,q9)V k=q9;k<N Kw{Wi:w8[k])y5.push({Xz,v});w8[k].clear(Jb y5.Xc)K H[h,v]=y5.top();y5.pop(Jb h<k)K if(ul)ul->W7 V w:xr[v]Ux--pg[w]Q0)m3(w,k+1);}Ya}Qe fj,class gb>Jc>k3(fj pj,gb gc){G>pk(N),e1(N),x6;Vd ph(N)Qj){pk[v]=Wl Z4;++e1[Xz];}Ye<Qk F qk=0,cj=k Zi;cj<N;++cj){qk+=e1[cj]X qk>=cj-k+1)Yy}S qg=-1,zd=k?x6.Wu():-1;Y qs=-Z9 Qj T ph[v]||pk[v]||X7>k||Xz>cj||Xz<k Vl x=pj(Kx X x>qs){qg=v;qs=x;}Xj qg<0)Q{};x6.Zk qg);ph[qg]=1;--e1[hi[qg]]V v:xr[qg])--pk[v];gc(qg);Hc x6 Xs G>ko(P function<Y
(S,S)>&pj)U8 k3(pj,[]V2{})Xs G>jc(U2&nj){G>jq(N)Uv)jq[nj[k]]=k;Q ko(Yi,Uq-Q1)jq[v];})Xs Y pl=1.;Jd fk Jh sv(U3-.002*pl*rv(U3 Xs Y zn(Uq Wb==0?1e18:Q1)Up/Q1)Wb;}Zs ck{Zs h8{S to;Y fd;S ya;};Zh<Zh<h8>>g;G>d7,it;explicit ck(S n):g(n),d7(n),it(n){}Zz k4 Yg,Y c){g[a].Zk{b,c,V2 g[b]Z4});g[b].Zk{a,0,V2 g[a]Z4-1});}O bfs(S s,S t){fill(d7.Z3,d7.Uy,-1);d7[s]=0;G>q{s}Q9&e:Hv d7[He]<0){d7[He]=d7[q[i]]+1;q.Zk He);Hc d7[t]>=0 Hd e5(U1,S t,Y f T v==t)Q f;E&i=it[v];i<V2 g[v]Z4;i++){h8&e=g[v][i]X e.fd>Ub&&d7[He]==d7[v]+1 V6 d=e5(He,t,Z f,e.fd)Jb d>Ub){e.fd-=d;g[He][e.ya].fd+=d;Q d;}}Hc 0 Hd v0(S s,S t V6 f=0;Yv bfs(s,t)){fill(it.Z3,it.Uy,0);Yv Y d=e5(s,t,1e300))f+=d;Hc f;}Vd w9(S s){Vd pn(g Z4,0);G>q{s};pn[s]=1 Q9&e:Hv!pn[He]){pn[He]=1;q.Zk He);Hc pn;}};Jc>vs(P Vd&m4){G>ze(N,0)V Zx v++Ux m4[v])U6 Ux m4[u])ze[v]++;priority_queue<pair<Y,S>>pq;Yq if(m4[v]&&!ze[v])pq.push({zn(v),-v});G>ul;Yv!pq.Xc J8=-pq.top().Xe;pq.pop();ul.W7 V w:xr[v]Ux m4[w]&&--ze[w]Q0)pq.push({zn(w),-w});Hc ul;}CW Jc>y6(Je){Vd y2(N,1)R k5=N;G>ul;Yv k5>0&&Zt<qi){G>m5;W1){O ok=Yx U6 Ux y2[u]){ok=Zl Yy}if(ok)m5.W7 V5 y7=-1;Wi:m5)if(Wb==0){y7=v;Yy}if(y7>=0){ul.Zk y7);y2[y7]=0;k5--;W}S m6=m5[0]V v:m5)if(zn(v)>zn(m6))m6=v;Vd A(N,0);A[m6]=1;Y vk=zn(m6),zm=1;W1)zm+=Up+vk*Wb V e6=0;e6<40;e6 U9 s=N,t=N+1;ck d(N+2)I qy=0;W1 V6 w=Up-vk*Wb X w>0){d.k4(s,v,w);qy+=w;}Xm w<0)d.k4(v,t,-w)V u:Wl Ux y2[u])d.k4(v,u,1e300)Hd f=d.v0(s,t)X qy-f<=1e-9*zm)Yy Vd zf=d.w9(s),hj(N,0)I sp=0,so=Hf gd=0;W1&&zf[v]){hj[v]=1;sp+=Up;so+=Wb;gd++C!gd||so<=0)Yy Y nl=sp/so;if(nl<=vk*(1+Ub))Yy vk=nl;A=hj;}G>part=vs(A)V v:part){ul.W7;y2[v]=0;k5--;}Xj k5>0)Wi:vs(y2))ul.W7 W5 ul;Ju ma(K2>&kg,X4,Je){Zh<ll>m7(N*N),m8(N)V Kr)Vv){ll uu=L 0LL,Wb*Kk-hf[u]*Up);m7[u*N+v]=uu;m8[v]+=uu;}Xv gf[]={1,4,.3,12,2,.75,.1,30,1.5,6,.5,1000}Zi Y qf:gf T Zt>qi)Yy H jd=m8;H qs=Yi zd,Uq fk(Kx/pl-qf*Y(jd[v])/B+.04*Wg/N;}Qw gg=Yi u){Vv)jd[v]-=m7[u*N+v];}Qw x6=k3(qs,gg)X q4(x6))Hm"joint",Ji(x6)});}}Jc>mb(P Kc>&w,S n,Y sign){Xv INF=Z9;Kc>u(n+1,0),v(n+1,0),mc(n+1);G>p(n+1,0),t5(n+1,0);Vd fl(n+1)V i=1;i<=n;i++){p[0]=i;S j0=0;fill(mc.Z3,mc.Uy,INF);fill(fl.Z3,fl.Uy,0);do{fl[j0]=1;S i0=p[j0],j1=Wk zh=INF;Xv*kh=&w[Zv)(i0-1)*n]V j=1;j<=n;j++Ux!fl[j]V6 k6=sign*kh[j-1]-u[i0]-v[j]X k6<mc[j]){mc[j]=k6;t5[j]=j0 C mc[j]<zh){zh=mc[j];j1=j;}}Yj<=n;j++Ux fl[j]){u[p[j]]+=zh;v[j]-=zh Wf mc[j]-=zh;j0=j1;}Yv p[j0]!=0);do{S j1=t5[j0];p[j0]=p[j1];j0=j1;}Yv j0);Hc p;}CW Jc>pr(Y&je F n=N+1;Xv gh=-1e7;Kc>w(Zv)n*n,gh)Vi a++)E Qm<N;b++T!pf(U3)W Kn+b]=fk(U3;}E Zx v++T X7==0)w[Zv)N*n+v]=Jv(Xz==Wj)w[Zv)v*n+N]=0;}H p=mb(w,n,-1);G>fm(n)V j=1;j<=n;j++)fm[p[j]-1]=j-1;je=0;Y1<n;a++)je+=Kn+fm[a]];G>gi(n,-1)Qw cl=[&](){fill(gi.Z3,gi.Uy,-1)R c U4 s=0;s<n;s++Ux gi[s]<0 F x=s;Yv gi[x]<0){gi[x]=c;x=fm[x];}c++;Hc c;}R e7=cl();Yv e7>1 V6 qg=-Z9 R ba=-1,bb=-1;Y1<n;a++V6 wa=Kn+fm[a]]V b=a+1;b<n;b++Ux gi[a]!=gi[b]V6 g=Kn+fm[b]]+w[Zv)b*n+fm[a]]-wa-w[Zv)b*n+fm[b]]X g>qg){qg=g;ba=a;bb=b;}}}V4(fm[ba],fm[bb]);e7=cl();}G>t6;E x=fm[N];x!=N;x=fm[x])t6.Zk x)W5 t6;}HX Zs qd{G>p,qy;Zh<ll>PO,PP;ll qr=0,Gi=0,Ei=Wk hg=0,h8=0,qn=1.;Zz kp(){hg=K6;qn=(kz+hg>=1.)?(1./(kz+hg)):2. Wv xv(U2&perm){p=perm;qy.Uk,0);PO.Uk+1,0);PP.Uk+1,0);zr(0,Wj);qr=zy(p);m0(p,Gi,Ei);kp()Wv zr(Yr,S c){Yt=a;k<=c Kw{qy[Qi]=k;PO[Ue=PO[k]+hf[Qi];PP[Ue=PP[k]+jp[Qi];}}Y h6(Vp w5(hg)-Q1)qr*q0-.002*h8 V5 at(Qb Vp(k<0||k>=N)?-1:Qi;}Q2 qx{S xw=0,a=0,b=0,c=0,um=0,un=0,j=0;ll dC
=0;};Y5 Zz jf(Yd,qx&m F Yz=Xw;S pa=Xy(a-1),x1=Hg],xb=U[Hh],y1=U[b],yc=Kd],nc=Xy(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wt)+(n2&hk)+(n3&hk))-K7&hk))Qt)Jo);ll OA=Vr,PA=Vu,OB=Yh[c+1]Jz[b],PB=Ym[c+1]Ka[b];Uw=OB*PA-OA*PB;}Uc qp(J3=c-b+Q3(gj<=gk){Ud)E y:xr[Y6]F q=Ys[y]X q>=b&&q<=c)K}}Yo{Yt=b;k<=c Kw E x:zv[Y6]F q=Ys[x]X q>=a&&q<b)K}}Ya}Uc uo(J3=c-b+1;Ud)if(k+gk>hi[Y6])K Yt=b;k<=c;k++Ux k-gj<lo[Y6])K Q qp(X1;}Y5 Zz md(Yc F*p=H2;Uf p,t,Yw*y);}Wp}Y5 Zz uv(Yd,qx&m Qp;S Wq],a=Xy(p1-1),b=U[p1+1],c=U[p2-1],d=Xy(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wt)+(n2&hk)+(n3&hk)+(n4&hk))-K7&hk)+(o4&hk))Qt+(n4 X2)Jo+(o4 X2);ll OM=Yh[p2]Jz[p1+1],PM=Ym[p2]Ka[p1+1];Uw=(hf[y]-hf[x])*PM+hf[y]*jp[x]+OM*jp[x]-hf[x]*jp[y]-OM*jp[y];}Uc jr(Yb Qp,Wq]V z:xr[x]F q=Ys[z]X q>p1&&q<=p2)K}E z:zv[y]F q=Ys[z]X q>=p1&&q<p2)K}Ya}Uc k7(Yb Qp,Wq]X hi[x]<p2||lo[y]>p1)K Q jr(X1;}Y5 Zz t7(Yc){V4(U[D],U[Xw]);Wp}Y5 S y8(X4 T N<=1)Q 1;Zq r=X6;Zj hi32=W6(r Us,lo32=W6 r;S lim=(lo32<3435973837u)?Z Wj,12):(Wj)W5 1+V2(((Zq)hi32*W6 lim)Us Xs Zh<G>>zb;Jc>up,js;Xu vt J,k8 J,qu Uj,ki,me,ps;Xo za;Xu d8 Uj,e8;Ze ll nk Uj;Xo np J,m9 J;Y4 mf(){Ui{S l=0,n=0;ll a J;Yq if(u!=v T m1(Vq||Xz<=U0)++l;Xm!m1(v,u)&&X7<V9)a[n++]=Wb*Kk-hf[u]*Up;}sort(a,a+n);ll*p=nk[u];p[l]=0;Ye<n;++k)p[l+Ue=p[l+k]+a[k]R x=np[u]=L l,U0),y=m9[u]=Z l+n,V9);ll kq=*min_element(p+x,p+y+1)V k=x;k<=y Kw Qi-=kq;}Ui E Zx v U9 l=L np[u],np[v]-1),r=Z m9[u],m9[v]-1)X l>r){Jj=1e5;W}H f=Yi k)U8 nk[u][k]+nk[v][Ue;};Yv l<r F m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yo r=m;}Jj=q0*f(l);}}Y4 kr(Y t){ki=.72;me=.55;ps=.48;za=4;E Kr)Vv)Ke=pf(Vq?Kf*t-Xn(Vq-e8*Jj:-1e9;E k9=0;k9<za;K4,Xe=qg;Yj<N;++j V6 q=k9%2?qu[j]Hx[j]X q>qg)Xe=qg,qg=q;Xm q>Xe)Xe=q C qg<-10)qg=Jv(Xe<-10)Xe=qg;Y&x=k9%2?k8[i]:vt[i];x=.55*x+.45*(me*Xe+(1-me)*qg);}}}Y4 va(Yd){E k9=0;k9<2;K4;Yj<N;++j T Ys[k9%2?i:j]==1+Ys[k9%2?j:i]Vl q=k9%2?qu[j]Hx[j];qg=L q,qg)C qg<-10 Vl&x=k9%2?k8[i]:vt[i];x=(x+qg)*.5;}}}Zs pt{Ze Xa hd=24;using Row=array<W8,hd>I z3,r,z4 J,jt J,ta Uj,nq Uj;Y pw Uj,d J,a J;Y ks(Qa,U1 Vp abs(z4[u]+1.-z4[v])/sqrt(1.+jt[u]+jt[v])Wv yb(V6 e9=0;Ui{Y qg=0;Yq if(Ke>-100.)qg=L qg,Kf);e9+=qg;}r=Ug.917*e9);z3=Xr+38.*Z.01,r)I fn Hn,use J;Qn<6;t++){X8(use,N,0.)W9{H*b=nq[u]R l=np[u],h=m9[u]I qg=-1.e100;E J2 V6 gl=0.;if(t){E x:zv[u])gl+=1.-ta[x][j]V x:xr[u])gl+=ta[x][j+1];}b[j]=-2.65*nk[u][j]*q0/z3-2.*gl-fn[j];qg=L qg,b[j])Hd z U4 J2)z+=b[j]=exp(L-28.,b[j]-qg))V J2)use[j]+=b[j]/=z;}Hp)fn[j]+=.66*log(.005+use[j])W9{Y avg=0,ra=0;Hp){ta[u][j+1]=ta[u][j]+nq[u][j];avg+=j*nq[u][j];ra+=j*j*nq[u][j];}z4[u]=avg;jt[u]=L 0.,ra-avg*avg);}}Ui{d[u]=a[u]=1;Yq{pw[Y3=Jv(Ke<-100. Vl x=(Kf*r-Xn(Vq-Ky-k8[v]-.19*Jj)/z3;pw[Y3=exp(Xi x*14.-.47*ks(Vq,-24.,14.));}}Yf<6;i++){Ui{Y z=.0005;Yq z+=pw[Y3*a[v];d[u]=1./z Hd z J;X8(z,N,.0005)W9 Yq z[v]+=pw[Y3*d[u]V Zx v++)a[v]=1./z[v];}}Row fo(Qa,U1)P{Y g=Kf*r/z3,e=-Xn(Vq/z3;Y x=g+e-(Ky+k8[v])/z3,y=Z 1.5,Jj/z3)I z=Z 6.,ks(Vq),zh=(z4[v]-1-z4[u])/N;Y w=V9-U0+1,h=Xz-X7+1;Y p=Xi pw[Y3*d[u]*a[v],1e-11,.999999)I s=sqrt(jt[u]+jt[v]+1.)/N;Y b=Qx abs(zh))I t[]={1.,g,e,x,Z.0,x),L 0.,x-.12),y,sqrt(y),z,z*z*.1,zh,b,Z w,h)/N,L w,h)/N,sqrt(Z w,h)/N),s,(h-w)/N,log(p),p,sqrt(p),-log(1.-p),Y(m1(v,u)),x*z,x*s};static_assert(Wh(t)==hd*Wh(Y));Row q;Yf<hd;i++)q[i]=W8(t[i])W5 q;}Q2 gm{W8 ju Uj={};Zz xv(T N<50)Q;Ze pt b;b
.yb();Ze Jt coef[pt::hd]={-1.8319432,.17749898,-.21911044,-.416854,-2.5525501,.41011205,-1.7329466,-1.6434024,.78913289,-6.1085592,.0082294123,-2.682303,-.67413209,.2479025,1.0860938,3.4955096,.0043030831,.87597756,-2.92076,4.0758953,.73000931,.92285502,-1.0013323,24.156985};Xl)Hp Ux qu[Vx>-100. Wy x=b.fo(Kv)I z U4 c=0;c<pt::hd;c++)z+=coef[c]*x[c]I p=1./(1.+exp(-z));ju[Vx=p;}}Y qs(Qa,U1 Vp xh?ju[v][u]:ju[Y3;}}mg;Y4 xl(){zb.Uk,{})Vi++a Wy&kh=zb[a]V Qm<N;++b)if(pf(U3)kh.Zk b)R qk=Z 24,S(kh Z4));partial_sort(kh.Z3,kh.Z3+qk,kh.Uy,Yi x,S y)U8 qu[a][x]-ki*k8[x]>qu[a][y]-ki*k8[y];});kh.V3(qk);}up.assign(Zv)N*24,0);js.Uk,0)Vi++a){js[a]=V2 zb[a]Z4 Jg(zb[a].Z3,zb[a].Uy,up.Z3+Zv)a*24);}}Zs y9{S qm J[16];M char wb J[16][16],xt J[16];Zz uw(){Xl)Yj<qk;j U9 n=0;Ye<qk;k++Ux qm[i][k]>=0&&qm[i][k]!=qm[Vx)wb[Vx[n++]=k;xt[Vx=n;}}S wc(S i,S j,M wd F n=xt[Vx;Q n?wb[Vx[(wd*n)>>8]:j V5 qk=0,jg=0;Zz gn(Yd){Vz)qm[Va]][jg]=Xy(Jk);jg=(jg+1)&15;qk=Z qk+1,16);uw();}};Ze y9 qj;Xo zs J,zw J;Xo we J,jv J,na;Xo rb,yd;Xu rc,kj;Y4 vl(Kg T N<4)Q;Xu ev J,fp J;Yf+1<N;++i F a=Va],b=Va+1];ev[i]=Qq R fr=0;Yj<Vc;j++)fr+=qj.qm[a][j]==b;we[a]=fr;ev[i]+=rc*(Xr+40*Xp)*fr/16.;fp[i]=ev[i];}na=0;we[U.Wu()]=0;Hp Ux we[j]<rb)jv[na++]=j;S rd=((Wj)*58)/100;Uh(fp,fp+rd,fp+(Wj))I thr=fp[rd]R q9=0;Vz T Jk==N||ev[i]<thr||i-q9+1>=16||!Y7(16)){Yt=q9;k<=i;++k){zs[Y6]=i-k+1;zw[Y6]=k-q9+1;}q9=Jk;}}}Xo ye J,x7=0;Xu tb J;Y4 pz(Yd){Ze pair<Y,S>z2 J;S n=0;Ye+1<Qk F a=Y6,b=U[Ue I v=Qq;z2[n++]={v-L v,tb[a])-ps*k8[b],a};}x7=L 1,Z n,N/10));Uh(z2,z2+x7-1,z2+n);Yf<x7;++i)ye[i]=z2[i].Xe Xs O j7(Kg,qx&m,M qe=0){Zq r0=X6;Zj b0=W6(r0 Us,b1=W6 r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)F x=V2(((Zq)b1*W6 N)Us,y;{Vo xb=Ys[ye[((b1 Qc)*W6 x7)Qc]],msk=-V2((x7!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vo px=U[x];P Zj cs=Z qe?qe:24u,W6 js[px]);Zq r1=X6 R yf=Jv(qe Kz&&(r1 Us<1073741824u J8=qj.qm[px][Y7(Vc)Q5 y=X0;}Xm!cs||W6(r1 Us<687194767u)y=V2(((Zq)W6 r1*W6 N)Us;Yo{Zj k1=1u+W6(((Zq)W6 r1*cs)Us R td=up[Zv)px*24+Y7(V2 k1)];y=Ys[td&0xFFFF];yf=td Qc C W3 Zq r2=X6 R glim=(qe||W6(r2 Us<2576980378u)?Z 6,N):N;S ks=1+V2(((Zq)W6 r2*W6 glim)Us;P O lt=x<y;O sd=(r2&1ULL)!=Jv(yf&&((r2>>40)&3ULL))sd=(yf==2)X qe&&((r2>>42)&7ULL)<3ULL F clen=sd?zs[U[y]]:zw[px];ks=clen V5 a1=sd?x+1:Kb,x-ks+1),b1p=sd?y:x+1,c1=sd?Z Wj,y+ks-1):y-1;S b2=sd?Z x,y+ks):L y+1,x-ks+1);V7=0;D=lt?a1:y;Uz=lt?b1p:b2;Xw=lt?c1:x;jf(X1;Ya}if(N>=3&&b1<1073741824u F p1=Y7(N),d=1+y8(qw),p2=p1+d;if(p2>=N)K V7=1;D=p1;Xw=p2;Uz=-1;uv(X1;Ya}Zj rl=W6(X6 Us R xq=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)xq=4+Y7(5)R d=y8(qw),i=Y7(N);P O fw=(X6&1ULL)!=0;V7=0;D=fw?i:i-d;Uz=fw?i+xq:i;Xw=fw?i+xq+d-1:i+xq-Q3(D<0||Uz<=D||Xw<Uz||Xw>=N)K jf(X1;Ya}Uc four(Kg,qx&m,S qo,S wf){Zq r=X6 R x=Y7(N),y X(r&7)<2&&x7)x=Ys[ye[Y7(x7)]]R u=U[x]X(r&24)&&js[u])y=Ys[up[24*u+Y7(1+Y7(Z 12,js[u])))]Xq];Xm(r&32)Kz J8=V0[Y7(Vc)Q5 y=X0 Wf y=Y7(N)X W3 Yr=Z x+1,y),c=L x+1,y)R p=1+Y7(qo),q=1+Y7(qo)X(r&192)Q0)p=zs[U[y]],q=zw[u]X((r>>12)&15)<(M)wf)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wf b=a+p,d=c+q;if(Wn>=c||d>N)K9;m.j=c;H cm=Vy F x=Xy(i-1),y=Xy(j-1),v=Xy(i),w=Xy(j)Hy(y,w),t=sr(x,w)H3;};cm(a,c);cm(b,d);Uw=(Yh[d]Jz[b])*(Ym[c]Ka[a])-(Ym[d]Ka[b])*(Yh[c]Jz[a]);Ya}Uc wg(Yb Qr;Ud)Wi:xr[Y6]Ux X0>=b&&X0<d)K Yt=c;k<d Kw Wi:zv[Y6]Ux X0>=b&&X0<c)K Ya}Uc ft(Yb Qr;Ud)if(k+d-b>hi[Y6])K Yt=c;k<d;k++Ux k+a-c<lo[Y6]
)Wr v1=d-c-(b-a)X v1)Yt=b;k<c;k++Ux k+v1<lo[Y6]||k+v1>hi[Y6])K Q wg(X1;}Y4 t8(Yc Qr;S wh J;H p=Vw Jg(p+a,p+b,wh)Jg(p+c,p+d,Ko);Ut+a+(d-c),p+b,(c-b)*Yw)Jg(wh,Ko,p+d-(b-a))Jg(Ko,Ko+(d-c),p+a);s.zr(a,d-1);}Uc jh(Yb)U8 V7==2?ft(X1:V7==0?uo(X1:k7(X1;}Y5 Zz xf(Yc T V7==2)t8(X1;Xm V7==0)md(X1;Yo t7(X1;s.Vf;Vn}Jd ji(Yb,S ux,Y qf=1. T ux==0)Q-Q1)Uw*q0;Xv v=ut(s.hg,Xp,Q1)Ww*Xr)-qf*Q1)Uw*q0-Q1)Wx*2e-6;Q(Um+Uw>B&&Uw>0)?-Z9:v Xs Y p3(Kg,S ux V6 mh=Hf gd U4 it=0;it<4000&&gd<600;it++){Ja,ux)X d<0&&isfinite(d)){mh+=-d;gd++;}Hc gd?(mh/gd)/.9:1e-6 Xs qd xx;Xu xy=-Z9;Y4 ql(Yd T Um>B)Q;Y f=s.h6(Jb f>xy){xy=f;xx=s;}}Y4 wi(Zy,X4,Je){qd p4=s;Y T0=p3(s,qw,0),h4=T0,zp=1./h4,q9=Zt Zi long it=0;Um>B;it++T(it&255)Q0 V6 t=Zt Jq/L 1e-9,qi-q9);h4=T0*pow(1e-4,q1);zp=1./h4;}Ja,0)X d<0&&Wg>=w6(d*zp)Wm!jh(X1)W xf(X1 X Um<p4.qr)p4=s;}s=Ji(p4);}Zs qc{Ze Xa qz=1000000;O zt=Zl S q8=0,qv Hn,hh J,zi J;alignas(32)Xf re[528]{},rf[528]{},qu[528]{};Zz go(Yd){Ye<Qk F&w=zi[Y6];w=Xi w+(hh[k]?2:-1),4,20);}xv(s);Ye<Qk)qv[Ue=qv[k]+hh[k];q8=qv[N];}Xo qt(U1,Qb)U8 L{0,X7-k,k-Xz})Wv v7(Yd,Qb J8=Y6;re[k]=X7-k;rf[k]=k-Xz;qu[k]=zi[v];hh[k]=qu[k]*qt(v,k)Wv xv(Yd){Ye<Qk)v7(s,k)V5 zj(P qx&m Vp q8?qv[Ul]-qv[D]:0;}using h5=Xx __attribute__((__vector_size__(16)));Qe mi>O d9(S kf,S to,S sh,S&q7,mi&xz)P{if(kf>to)Ya S i=kf;Ze P h5 id={0,1,2,3,4,5,6,7};h5 mh{},y7{}Qw gp=[](P Xf*p){h5 v;Uf&v,p,Wh v)W5 v;}Zi;i<=to;i+=8){h5 x=gp(re+i)-Xx(sh),y=gp(rf+i)+Xx(sh);h5 d=x>y?x:y;d=d>y7?d:y7;if(i+7>to)d&=id<=Xx(to-i);h5 kt=d>Xx(8)X __builtin_memcmp(&kt,&y7,Wh kt))K mh+=d*gp(qu+i);}q7+=mh[0]+mh[1]+mh[2]+mh[3]+mh[4]+mh[5]+mh[6]+mh[7]W5!xz(q7);}Qe mi>S zh(Yb,S jw,mi xz)P{if(zt)Q 0;P Yk=Xw;if(V7==2 F j=m.j,d=c+1,z=-jw X!d9(a,Hh,d-b,z,xz)||!d9(j,c,a-j,z,xz)||!d9(b,j-1,d-j-b+a,z,xz))Q qz;Q z C V7 F Vh[c],u=qt(x,c),v=qt(y,a)X L Vq>8)Q qz;Q qu[a]*u+qu[c]*v-hh[a]-hh[c]V5 q7=-jw;if(rf[a]+c-b+1>8||re[b]+b-a>8)Q qz X!d9(a,Hh,c-b+1,q7,xz)||!d9(b,c,a-b,q7,xz))Q qz;Q q7 Wv jj(Yb,S q7 T zt)Q;Vo gq=q8;q8+=q7;P Yr=D,c=Xw;if(V7==1){v7(s,a);v7(s,c)Wf Yt=a;k<=c;++k)v7(s,k)X q8){Yt=gq?a:0;k<=(gq?c:Wj);++k)qv[Ue=qv[k]+hh[k]X gq&&q7)Yt=c+2;k<=N Kw qv[k]+=q7;}}};Xu fn;Ze Xv wj=.253,rg=1.29,mj=1.16;Ze Xv drop=2.4;Y4 fu(Yd,Qa F i=Wz,qk=Wk r=1./(Ve)I z2[24],zm=.002+100.*Xp;S*kh=up.data()+24*u;Wi:zb[u]F j=X0,p=Xy(j-1)I wk=Kf*Xp-Xn(Vq,lost=sv(p,v)*Xp-Xn(p,v)R dv=Un(v,i+(i<j)),du=Un(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yh[j]Jz[Jk],pm=Ym[j]Ka[Jk];dCv=Wb*pm-Up*om;dCu=om*Kk-pm*hf[u]Wf{ll om1=Yh[Jk]Jz[j+1],pm1=Ym[Jk]Ka[j+1],om2=Yh[i]Jz[j],pm2=Ym[i]Ka[j];dCv=om1*Up-pm1*Wb;dCu=hf[u]*pm2-Kk*om2 Hd rh=zm*Z.5,.06*dv)+Xi.65*Y(dCv)*q0,-.5*zm,2.*zm)I ri=zm*Z.5,.06*du)+Xi.65*Y(dCu)*q0,-.5*zm,2.*zm)R td=((rh<=ri?2:1)<<16)|v;Y te=p<0?0:lost-vt[p]I qs=wk-fn*Jj-ps*te-(1-ps)*k8[v]*ki-Z rh,ri)-zm*(.25*abs(i-j)/N)X p>=0)qs-=kj*zm*(we[p]/16.)X v==zb[u].Xg())qs+=.35*zm;Y z=wk*r,reg=z-(k8[v]+Ky)*r,di=abs(Jk-j),rj=r*Jj I pu=dCu*(r*q0),pv=dCv*(r*q0)I p5=Xi Z pu+.1*du,pv+.1*dv),-1.,3.)I j8=.29*Z 8.,.2*Z du,dv))-.74*Qx.2*du)-.54*Qx.2*dv)I jy=1.9*z+3.02*reg-1.16*L 0.,reg)-1.18*te*r-1.37*Qx rj);jy+=j8-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zb[u].Xg());jy-=rg*(p>=0?we[p]/16.:0.);jy-=mj*(.39*Xi pu,-1.,3.)+.25*Xi pv,-1.,3.)-.24*Xi Z pu,pv),-1.,2.)+.71*p5+.51*Xi p5,0.,2.));qs=(1.-wj)*qs*(r*4.9)+wj*jy-drop*(Jk==j)R k=qk++;Yv k&&z2[k-1]<qs){z2[k]=z2[k-1];kh[k]=kh[k-1];--k;}z2[k]=qs;kh[k]=td;}}Xu vb(Yd V6
mh=.0;Vv)mh+=abs(Y(Wb)*Ym[N]-Y(Up)*Yh[N])*q0;Q Xi.003*N/(mh+.1),.45,4.);}Xo yg J[32],fv[25][32];Ze Zj qa Uj;Y4 fx(Qa,M sh F cs=Z sh,(M)js[u]);Yf<32;++i F h=fv[cs][i];yg[u][i]=cs?up[u*24+h]:u;}}Y4 fy(M sh){Yf<=N;i++)qa[i][N]=qa[N][i]=0;Yt=1;k<=24;++k V6 rk=0,g=Hf j U4 i=1;i<=k;++i)g+=1./i;Yf<k;++i){rk+=g/k;g-=1./(Jk);Yv j<32&&(j+.5)<32*rk)fv[k][j++]=i;}}E Kr){fx(u,sh)Qj)Jl=(sr(Vq&Xt+((sr(Vq X2<<19);}}Xo fz=2,GAP=6,f2=3;Uc rm(Kg,qx&m){Zq r=X6 R u=Wa Zq(Zj(r))*N)Us X S(r>>Kt(r Qc Xq)*na)Qc];Xm(r&3)Q0&&x7)u=ye[((r Qc Xq)*x7)Qc]R id=0,x=Wz,e=yg[u][(r>>35)&31]R v=e Xq;if(Wa r>>47)&7)<fz Kz){id=((r>>56)*Vc)>>8;v=V0[id]X v<0||Xy(x+1)==v){id=qj.wc(u,id,(r>>4)&255);v=V0[id Q5}e=v V5 y=X0 X W3 O ze=x<y;O zf=((e Qc)&&((r>>40)&3))?O(e X2:O(r>>42&1)R ks=1+Wa(r>>50 Xq)*GAP)>>14)X Wa r>>43)&7)<f2)ks=zf?zs[v]:zw[u];{if(zf?(x+S(ze)<X7-8||x+S(ze)>Xz+8):(y-S(ze)<U0-8||y-S(ze)>V9+8))K Xj!(e Qc)&&fz>S(r>>47&7)Kz F cn=id;ks=Q3(zf){Yv y+ks<N&&qj.qm[U[y+ks-1]][cn]==U[y+ks])++ks Wf{Yv x>=ks&&qj.qm[U[x-ks]][cn]==U[x+1-ks])++ks;}}S z=zf?y+ks:x+1-ks;Yr=D=ze?Z x+1,Kb,z)):y;S b=Uz=ze?(zf?y:x+1):Z x,L y+1,z))R c=ze?L y,Z N,z)):x+1;Xw=c-1;S i=a?Hg-Kl,j=U[Hh],k=Kd-1],A=Hg],hh=U[b],hj=c==N?N:Kd];Zj g=qa[i][hh Hi[j][hj Hi[k][A],h=qa[i][A Hi[j][hh Hi[k][hj];Ww=S(g&Kh(h&Yu;Wx=S(g Ki(h V8;Uw=(Yh[c]Jz[b])*(Vu)-(Ym[c]Ka[b])*(Vr);Ya}Xo v8 J[6],xc J,nu;Xu rn,j9;Ze Xf p6 Uj;Y5 S p7(Yd,Yr,S c Vt=Hg-1],v=Kd-1],Vh[c]W5 p6[u][y]+p6[v][x]-p6[u][x]-p6[v][y];}Y4 wl(Yd,Qa F a=Wz+1,n=0,k[6]X a<N)E z=0;z<js[u];z U9 b=Ys[up[24*u+z]Xq]R d=abs(b-a)X!b||d<2 Xd v=U[Hh],Vh[b]R A=Un(x,b)+Un(y,a)R B=Un(u,Hh)+Un(v,a-1)R g=p7(s,U3-S(rn*28000*Q1(d)/N+.16*Z 9,Z A,B)))Jb n>=6&&g<=k[5]Xd t=Z n,5);Yv t&&k K0<g)k[t]=k K0,v8[u][t]=v8[u]K0,--t;k[t]=g;v8[u][t]=y;n=Z 6,n+1);}xc[u]=n;}Uc ro(Q7,S qo,S wf Vt=Vb(N),x=Wz+1 X!xc[u]||x>=N)Wr y=Ys[v8[u][Vb(1+Vb(xc[u]))]]X x>y)V4(x,y)X!x||x+1>=y)K Yr=0,b=0,c=0,d=Wk qg=-1e99;Yj<nu;j++){Zq w=U5 R i=1+Wa(w Us*qo)Us R k=(w&15)<(M)wf?i:1+Wa(w>>8 Xq)*qo)Qc)R A=x-(w&16?i:0),hj=y-(w&16?k:0),B=A+i,hh=hj+k X!A||A<0||B>=hj||hh>=N Xd f=w&16?p7(s,A,hj):p7(s,B,hh);ll qr=(Yh[hh]Jz[B])*(Ym[hj]Ka[A])-(Ym[hh]Ka[B])*(Yh[hj]Jz[A])I q=f-qr*j9;if(q>qg)qg=q,a=A,b=B,c=hj,d=hh,Uw=qr C!a)K9;m.j=c;H k4=Vy F x=Q4,y=U[j-1],v=Va],w=U[j]Hy(y,w),t=sr(x,w)H3;};k4(a,c);k4(b,d);Ya}Xu p8[4096];Xo f3,f4;Uc fan(Q7,Y zp,Y qf,Y rp,Y&x8){Zq a=U5,b=U5 R u=Wa Zq(Zj(a))*N)Us X S(a>>Kt(a Qc Xq)*na)Qc];Xm!(a&3)&&x7)u=ye[((a Qc Xq)*x7)Qc]R i=Wz+1,e=yg[u][a>>35&31],v=e Xq;if(S(a>>46&7)<fz Kz){v=V0[(a>>56)*Vc>>8 Q5 e=v V5 j=X0 X i==j||i-1==j)K O zf=e Qc&&(a>>40&3)?O(e X2:O(a>>42&1)X zf?Un(v,i-(i>j))>8:Un(u,j-(i<=j))>8)Wr x=i==N?N:Va],y=!j?N:U[j-1];ll q=Yh[j]Jz[i],p=Ym[j]Ka[i]I hb=q0*qf*p,h1=q0*qf*q;S ks=S(a>>43&7)<f2?(zf?zs[v]:zw[u]):1+Wa(a>>50)*f4)>>14)R mn=i<j?(zf?j+1:0):j+1,mx=i<j?(zf?N:i-1):i-Q3(mn>mx)Wr k=zf?Z mx,j+ks):L mn,i-ks);Zj l=Jl,h=qa[u][x Hi[y][v];Xv zm=Xp*Xr;Y th=1/zp,qg=Hf f5=-1;Qn<f3;t U9 w=k+(zf?t:-t)X w>mx||w<mn)w=zf?mn+t-1:mx-t+Q3(w<mn||w>mx)Yy S o=w?U[w-Kl,d=w<N?U[w]:N;Zj ge=l+qa[y][d Hi[o][x],jw=h+qa[o][d]R dg=S(ge&Kh(jw&Yu,dr=S(ge Ki(jw V8 I xd=p8[b&4095]*th;Y z=rp+dg*zm-dr*2e-6-(Yh[w]Jz Qy*hb+(Ym[w]Ka Qy*h1+xd;if(z>qg){qg=z;x8=xd;f5=w;Ww=dg;Wx=dr;Yy}b>>=12 C f5<0)K k=f5;D=Z{Kv,k});Xw=L{Kv,k})-1;Uz=i+j+k-D-Xw-1;Uw=(Yh[k]Jz Qy*p-(Ym[k]Ka Qy*q;Ya}Xo wm,yh;J9 lift(Yc,qc&w,Y xd,Y8,RNG&r F Yz=Ul;O q2=
b-a<c-b;if(Z b-a,c-b)>4||c-a<3)K Zq rq[8]={}Qw&kh=q2?v6:pe;H k4=Yi v Wy*p=&kh[pd*v]V z=0;z<pd;z++)rq[z]|=p[z];}R l=q2?b:a,h=q2?c:b;Yt=q2?a:b;k<(q2?b:c)Kw k4(Y6)R p J,t J,n=0,f=0;O jt=yh&&Vb(16)<yh;S ku=-1;E d=0;d<h-l;d U9 k=q2?l+d:h-d-1,x=Y6;O f6=rq[x>>6]>>(x&63)&1 X!f6&&jt&&k==ku){f6=Yx k4(x)C f6 T n>=wm)K t[n++]=x;if(jt&&((q2?zs[x]:zw[x])>1))ku=k+(q2?1:-1)Wf p[a+f++]=x C!n||!f)K if(q2){copy(Qf+a,Qf+b,p+a+f)Jg(t,t+n,p+c-n)Wf{Js(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Jg(Qf+b,Qf+c,p+a+n)V5 dg=0,de=0,zh=-J0,u=Xy(a-1),v=u;ll po=Yh[a],dc U4 i=a;i<=c;i U9 x=i==c?Xy(c):p[i],y=Xy(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xt-S(k&Xt;de+=S(j X2-S(k X2;u=x;v=y;if(i==c)Yy S d=Un(x,i)X d>8)K zh+=d*w.zi[x];dc+=(po-Yh[Ys[x]])*jp[x];po+=hf[x]C Um+dc>B||dg*Ws-de*2e-6-qf*dc*q0+xd<=qb*zh)K copy(p+a,p+c,Qf+a);s.zr(a,c-1);Um+=dc;s.Gi+=dg;s.Ei+=de;s.kp();w.jj(Vg,zh);Ya}Xu uy[65536],co,uz;Xo rr,cp;J9 f7(Q7,Y zp,Y8,Y&x8 F a=(x7&&Vb(4)Q0)?(Qs+1)%N:Vb(N)R xq=Z N-a,Vb(16)<cp?zs[Hg]]:1+Vb(rr))R b=a+xq,Vh[Hh],nd=0,ne=N-xq;E i=a;i<b;i++Vt=Va];nd=L nd,U0-i+a);ne=Z ne,V9-i+a)V v:zv[u]Ux X0<a)nd=L nd,X0+1)V Uu Ux X0>=b)ne=Z ne,X0-xq)C nd>ne)Wr l=Xy(a-1),h=Xy(b)Qw qs=Vy){Zj z=sr(Kv)W5 S(z&Xt*Xp*Xr-S(z X2*2.e-6;}I ki=Kj*(Vu),cq=Kj*(Vr)I c0=qs(l,x)+qs(y,h)-qs(l,h)-ki*Yh[a]+cq*Ym[a];M zu=U5 Xq;Y h4=co/zp,ss=Hf qy=-1;Y qg=c0+h4*uz*uy[U5 Xq]-Z 2.e-3,qb*8)V k=nd;k<=ne+xq;k++T(k>=a&&k<=b)||(k<a?k:k-xq)<nd||(k<a?k:k-xq)>ne Xd i=Xy(k-1),j=Xy(k)I z=qs(i,x)+qs(y,j)-qs(Kv)-ki*Yh[k]+cq*Ym[k]I nx=uy[(zu+k)Xq]*h4;if(z+nx>qg)qg=z+nx,qy=k,ss=nx C qy<0)K D=Z a,qy);Xw=L b,qy)-1;Uz=qy<a?a:b;jf(X1;x8=L 0.,ss);Ya}Xo gr,mk J[12],nr J;Y4 z5(){E Zx v U9 n=Wk jq[12]W9{if(Ke<-1e6 Vl x=Ke-ki*Ky R t=Z 11,n)X n==12&&x<=jq[11])W Yv t&&x>jq K0)jq[t]=jq K0,mk[v][t]=mk[v]K0,t--;jq[t]=x;mk[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xo ml;Xu vm,vn,wn;Xu tf,f8,f9,xm;Ze Ho>mo[24];Xo zo;Xo gs,p9;Xu tg;Xo nw Uj;Xo cr,bc;Y5 Zz v2(Ua,P qx&m,S q7 T w.zt){xf(X1;Q V5*p=H2;Uf p,t,Yw*y)V5 gq=w.q8;w.q8+=q7;S q9=gq?Hj[D]:0;ll o=Yh[D],r=Ym[D]V k=D;k<=Xw;k U9 v=Y6;H&z=fg[v];X0=k;Yh[Ue=o+=z.o;Ym[Ue=r+=z.p;S l=w.re[k]=z.e-k,h=w.rf[k]=k-z.l,b=w.qu[k]=w.zi[v];w.hh[k]=b*Kb,L l,h));Hj[Ue=q9+=w.hh[k]C w.q8 T!gq)fill(Hj+1,Hj+D+1,0)X!gq)fill(Hj+Xw+2,Hj+N+1,q9);Xm q7)Yt=Xw+2;k<=N Kw Hj[k]+=q7;}s.Vf;Vn}Zs u0{S z6 J[16],jg=0;O jv=Zl Zz xn(){Ui X8(z6[u],16,-1)W9 Qn<Vc;t U9 v=V0[t]X v>=0)z6[v][t]=u;}}Zs gt{S Kv,k;}R rs(Yd,S g,gt*v3,S nf T!jv||Vc<4)Q 0;Vo u=We m=0,l=0,r=0,jw[4],ul[4],t=jg;H gu=Vy,Qb T i<j?(k<i||k>j):(k>j&&k<i))v3[m++]={Kv,k};}X++jg>=Vc)jg=0;H k4=Vy,S t F a=Q4,b=U[j]R h=i-1,k=j+1;h=Kb,i-zw[a]),k=Z N,j+zs[b]);gu(Kv,k);gu(Kv,h);};Xa ny=2;E z=0;z<Vc;z++){t=(t+1==Vc?0:t+1)R a=z6[v][t],b=V0[t]X a==u||b==v Xd i=a==-1?-1:Ys[a]+1,j=b==-1?-1:Ys[b]X i==-1&&j==-1)W O p=l<ny&&a!=-1&&i!=g+1,q=r<ny&&b!=-1&&j+1!=g;E x=0;x<l;x++Ux jw[x]==a)p=Zl E x=0;x<r;x++Ux ul[x]==b)q=Zl if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gu(g,j,i)X p){jw[l++]=a;k4(i,g,t)C q){ul[r++]=b;k4(g,j,t)C l>=ny&&r>=ny)Yy}Q m;}}xg;Zs Tide{S at=2048,gv[32768]R xn(ll c,ll g,ll e)P{Zq t=c*Jy+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Q t>>49;}O ti(Yb,Y jk Vp at-gv[xn(Ht+Wx)]<=32 Wv kv(Yd){gv[xn(Um,s.Gi,s.Ei)]=++at;}}vo;Xo ct[24][3],u1[24][3];Zs Relief{Y zk=0,bd=0,z9,z3,vu,kq=0;W8 z7 Uj;Zz xv(){zk=0 Wv jj(Yd,Y q1){z9=Ws;z3=Ve I jd J;H be=Yi u,U1){M e
=Jl;Q Ky+k8[v]-(e&Yu*z9+(e V8*X5;};Ye<Wj Kw jd[k]=be(Y6,U[Ue)R x=Wj-L 1,N/32);Uh(jd,jd+x,jd+Wj)I h=jd[x]+.035*z3 X!kq)kq=h;Yo kq+=.22*(h-kq);bd=L.03*z3,kq);zk=.855;zk*=Xi.958-q1,0.,.16)*6.25;vu=.70*z3;Ui Yq z7[Y3=W8(zk*Xi be(Vq-bd,0.,vu));}Z5 Y tj(S x,S y,S z,S A,S B,S hj Vp z7[x][B]+z7[y][hj]+z7[z][A]-z7[x][A]-z7[y][B]-z7[z][hj];}Z5 Y k4(Yb)P{if(!zk||V7)Q 0.;Yk=Xw;Q tj(a?Hg-Kl,U[Hh],Kd],Hg],U[b],c+1<N?Kd+Kl);}}x0;Zs cu{Zs Way{Xx a,b;S nz;Q2 Ring{Way t5[2];};Ring mem Uj;Zs tk{Xx Kv,x,y;};tk kv(Yb,S g F l=D,c=Uz,h=Ul;S zj=g==l?h:g==c?l:c,u2=g==l?c:g==c?h:l;Yr=U[g-1],b=U[g],x=Xy(zj-1),y=Xy(u2)W5{(Xx)a,(Xx)b,(Xx)x,(Xx)y}Wv tl(tk u T xh)V4(u.i,u.j),V4(u.x,u.y)Qw&h=mem[u.i][u.j]R n=2;Qb=0;Yv k<n-1&&(h.t5[k].a!=u.x||h.t5[k].b!=u.y))k++Zi;k;k--)h.t5[k]=h.t5[k-1];h.t5[0]={u.x,u.y,vo.at}V5 n5(Yd,S g,u0::gt*nf,S tc F a=U[g-1],b=U[g]Qw&h=xh?mem[b][a]:mem[a][b]R n=2;Wi=0;v<n;v++Wy q=h.t5[v]X!q.nz)Yy S x=q.a,y=q.b;if(xh)V4(x,y)R i=x<0?0:Ys[x]+1,j=y<0?N:Ys[y]X i==g||j==g)W H k4=Yi p,S q,Qb T p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Q;if(p<q?(p<k&&k<q):(k<=q||k>=p))Q;if(k==q||k==p)Q;nf[tc++]={p,q,k};}X j<N)k4(g,j,i);Xm i>0)k4(i,g,j);Hc tc;}}vv;Zs Memo{Zs Cell{M z2;S nz;W8 v4;}rt[65536];M t9(Yb){M x=U[D]*509+U[Uz],y=U[Xw]*509+U[Uz-1];M z=(Xy(D-1)+1)*509+Xy(Ul)+1;Q x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}ru;Xo kw;Zs gw{Y ux=0;Zs bf{Yr,A,b,B0,Kv,na,nb,x,y,gx;qx m;Y jm;S wo(S jw)P{if(a<=jw&&jw<A)Q x+(jw-a)X b<=jw&&jw<B0)Q y+(jw-b)W5 jw-na*(jw>=A)-nb*(jw>=B0)+na*(jw>=i)+nb*(jw>=j);}O rw(Yd,P qc&w,Y8,Y v4,Y qg,O gy){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*(i>=B0)+nb*(j<i);y=j-na*(j>=A)-nb*(j>=B0)+na*(i<=j)Qw&O0=Yh;H&hb=Ym;ll ox=O0[A]-O0[a],oy=O0[B0]-O0[b],px=hb[A]-hb[a],py=hb[B0]-hb[b]Qw bg=Yi u,U1,ll o,ll p)U8(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*Hz*p-(hb[v]-hb[u]-px*((v>=A)-(u>=A))-py*Hz*o;};Uw=bg(a,i,ox,px)+bg(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=Wk jl=0.;H bh=Yi k,S l,S f T k<0||l>=N)Q;Qa=Y6,v=U[l];M z=Jl;dg+=f*S(z&Yu;de+=f*S(z V8 X x0.zk)jl+=f*x0.z7[Y3;}Qw vw=[&]Yg){bh(a,b,1);}Qw vc=[&]Yg){bh(a,b,-1);}X A==b){vc(a-1,a);vc(A-1,b);H0,B0)Wf{vc(a-1,a);vc(A-1,A);vc(Hh,b);H0,A);vw(Hh,B0);}vc(i-1,i);vw(i-1,a);vw(B0-1,j)X i==j)vw(A-1,b);Yo vc(j-1,j),vw(j-1,b),vw(A-1,i);D=Z{a,b,Kv});Xw=L{A,B0,Kv})-1;Uz=A;Ww=dg;Wx=de;jm=v4+W2+jl;S n=-J0 X!gy&&(jm<=qg+qb*n||vo.ti(Vg,jm)))K H bj=Yi l,S r){Yt=l;k<r;k++Vt=Y6,p=wo(k)R d=w.qt(u,p)X d>8)K n+=d*w.zi[u]V v:zv[u]Ux wo(X0)>=p)K E Uu Ux wo(X0)<=p)K}Ya}X!bj(a,A)||!bj(b,B0))K if(!w.zt Wy kt=[]V2{K}V k=D;k<=Xw;T k==a){k=A;W}if(k==b){k=B0;W}S r=Ul;if(k<a)r=Z r,a)X k<b)r=Z r,b)X k<i)r=Z r,i)X k<j)r=Z r,j)X!w.d9(k,r-1,wo(k)-k,n,kt))K k=r;}}gx=n;jm-=qb*n;Ya}Zz zr(Yd,S*p)P{Yt=D;k<=Xw Kw p[wo(k)]=Y6;}};O gz(Ua,S g,Y v4,Y8,S za T ux>.71)Wr u=We x2=2;S qo=Z nr[v],x2),g0=Z js[u],x2);bf yl{},xa{}I top U4 v2=0;v2<2;v2++){O wk=v2==Q3(v2&&top>0)Yy E ix=0;ix<qo;ix U9 h3=Ys[mk[v][ix]]+1;E jx=0;jx<g0;jx U9 h9=Ys[up[u*24+jx]Xq]X h3==h9||h3==g||h9==g)W{S ka=1,kb=1;Yr=wk?h9:g-ka,b=wk?h3-kb:g,A=a+ka,hh=b+kb,i=wk?g:h9,j=wk?g:h3;if(Wn<0||A>N||hh>N Wm wk&&A>=b&&hh>=a)W H bk=Yi q)U8 a<=q&&q<=A||b<=q&&q<=hh;}X bk(i)||bk(j))W xa.a=a;xa.A=A;xa.b=b;xa.B0=hh;xa.i=i;xa.j=j;O ok=xa.rw(s,w,Uo,v4,top,false)X!ok||xa.jm<=top||vo.ti(s,xa.m,xa.jm))W H&m=xa.m;Ho>z2{Ht+Wx}R h=za;Yv h<=zo&&mo[h]!=z2)++h;if(h<=zo)W top=xa.jm;yl=xa;}}}Xj top<=0)
K H&m=yl.m;S t6 J;yl.zr(s,t6)Jg(t6+D,t6+Ul,Qf+D)K5,yl.gx);Ya}}two;J9 v9;Ze Xa rx=5;J9 kc(Ua,P qx&m,Y v4,Y8,S za T za==zo)v9=false,kw=8;M xn=ru.t9(X1;H&bl=ru.rt[xn Qc];W8 g1=v4;if(bl.nz&&bl.z2==xn&&vo.at-bl.nz<4800&&v4<=bl.v4+.024*xm)Wr jw=J0;mo[za]={Um,s.Gi,s.Ei}Qw no=[]V2{K}R v=w.zh(Vg,jw,no)X v==w.qz)K v2(s,w,m,v);v4-=v*qb;S g2[3]={D,D+Ul-Uz,Ul}R g=-1;Y u3=1e5;H tn=Yi k T k<=0||k>=N)Q;S x=U[k-1],y=Y6 Jn]I z=(e&Yu*Ws-.002*((e V8*Xr)-vt[x]-k8[y]+.19*xm*mg.qs(x,y)X z<u3)g=k,u3=z;}V t=0;t<3;t U9 k=g2[t];tn(k);ct[za][t]=Xy(k-1);u1[za][t]=Xy(k);}Yt=za+1;k<=zo Kw Yj<3;j U9 x=ct[k][j]X x>=0&&Xy(Ys[x]+1)==u1[k][j])tn(Ys[x]+1)C g>0 Vt=We vu=Z js[u],bc)R n=Z gr,nr[v])I qg=za?-vn:0.,mp=Wk ua=za?-vn-f8*xm:0.;Y tp=za?f9*xm:0.;qx wp,ub;S ry=N,rz=N;P O ym=za&&!v9;Y Xe=qg,jl=0.;S x2=vu+n;S g3=x2?cr:Hf z0=0,xq=1;S a0=U[g-1],b0=U[g];Zj jw=qa[a0][b0];u0::gt xt[64]R tc=xg.rs(s,g,xt,rx);tc=vv.n5(s,g,xt,tc)V t=-tc;t<g3;t+=t<0?1:2 F z=vu==n?(z0>>1)+((z0&1)?vu:0):z0;S i=g,j=g;if(z<vu)j=Ys[up[u*24+z]Xq];Yo i=Ys[mk[v][z-vu]]+1;S ks=xq X++z0==x2)z0=0,++xq;if(t<0)i=xt[~t].Kv=xt[~t].j,z0=0,xq=Q3(i==j||i==j+1)W Yr=Z Kv),b=L Kv)R xi=i==g?a0:Q4,yi=i==g?b0:i==N?N:Va],xj=j==g?a0:j?U[j-Kl,yj=j==g?b0:U[j];Zj one=qa[xi][yj],two=jw+(i==g?qa[xj][yj]:qa[xi][yi]);ll po=Yh[i],pp=Ym[i],O2=Yh[j]-po,P2=Ym[j]-pp;S k0=i>j?L a+1,b-ks):Kb,a-ks),k1=i>j?Z Hh,a+ks):Z N,b+ks)V zf=0;zf<(t<0?1:2);zf U9 k=t<0?xt[~t].k:zf?k1:k0;if(k==a||k==b)W qx h;S h7=h.a=Z a,k),hh=L b,k),hj=h.b=a+b+k-h7-hh;h.c=hh-Q3(h7==D&&hh-1==Xw&&hj==g2[1]Wm!w.zt&&(w.rf[h7]+hh-hj>8||w.re[hj]+hj-h7>8)Xd xk=k?U[k-Kl,yk=k<N?Y6:N;Zj A=one+qa[xj][yk Hi[xk][yi],h0=two+qa[xk][yk];h.um=S(A&Kh(h0&Yu;h.un=S(A Ki(h0 V8;h.dC=(Yh[k]-po)*P2-(Ym[k]-pp)*O2;Y y2=v4+h.um*Ws-X5*h.un-h.dC*Kj;S d=w.zj(h)I cv=Jv(x0.zk T y2+qb*d+.72*xm<=ua)W y2+=cv=x0.tj(xi,xj,xk,yi,yj,yk)C y2+qb*d<=ua Xd p=w.zh(s,h,d,Yi z)U8 y2<=qb*z+ua;}Jb p==w.qz||y2<=qb*p+ua Vl vx=v4+ji(s,h,1,qf)+cv;Y jk=vx-qb*p;if(jk<=ua)W Ho>z2{Um+h.dC,s.Gi+h.um,s.Ei+h.un}R ix=za;Yv ix<=zo&&mo[ix]!=z2)ix++X ix<=zo Wm jk>0 T vo.ti(s,h,jk)||!qp(s,h))W H xa=vv.kv(s,h,g)X za&&kw){--kw;if(kc(s,w,h,p*qb,W4(xa);Ya}}vv.tl(xa);v2(s,w,h,p);Ya}{H g4=Yi x,S y T x==N||y==N)Q 0.;Y q=K3 Jn]W5 q-(e&Yu*Ws+.002*((e V8*Xr)-.19*xm*mg.qs(x,y);}I nf=L{g4(xi,yj),g4(xj,yk),g4(xk,yi)});jk+=Z tp,tf*nf)X jk<=(ym?Xe:qg)Xd x=U[h7],y=U[hh-1]X gs-nw[x][y]<p9)jk-=tg*xm;if(jk<=(ym?Xe:qg)||!qp(s,h)Wm jk>qg T ym)ub=wp,Xe=qg,jl=mp;qg=jk;wp=h;mp=vx;ry=x;rz=y;}Xm h.a!=wp.a||h.b!=wp.b||h.c!=wp.c){ub=h;Xe=jk;jl=vx;}ua=L ua,(ym?Xe:qg)-tp);}}Xj wp.b){cu::tk t5=vv.kv(s,wp,g)X kc(s,w,wp,mp,W4(t5);Ya}nw[ry][rz]=gs;if(ub.b&&!v9){v9=Yx cu::tk t5=vv.kv(s,ub,g)X kc(s,w,ub,jl,W4(t5);Ya}}Xj za&&two.gz(s,w,g,v4,Uo,za))Ya}qx n6;n6.a=D;n6.c=Xw;n6.b=g2[1];n6.dC=-Uw;n6.um=-Ww;n6.un=-Wx;v2(s,w,n6,-v);bl={xn,vo.at,g1};K}Zs bm{S pn=0,n J,zd J;Zz jj(Yd){++pn Uv Vt=Y6,v=Xy(k+1)X n[u]&&zd[u]==v)n[u]++;Yo n[u]=1,zd[u]=v;}}Y zk Yg Vp n[a]&&zd[a]==b?Qx Y(n[a])/L pn,1)):0.;}}xu;Zs tq{using fe=Zq;Ze Xa hk=3841,hc=8192,hd=12288,h9=4096;Zs Arc{Xx v,ku;Q2 cw{S bn,qm;Y jm;Q2 Set{fe z2;S bo;ll x3;fe sig;Q2 Map{Set jo[hk+1]R qk=Hf kh[hc]={};Xf Vj[4][h9],qm[4][hk+1];Zz xv(){qk=0;memset(kh,0,Wh(kh));memset(Vj,0,Wh Vj)V5 jg(fe x){M g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yv kh[g]&&jo[kh[g]].z2!=x)g=(g+1)&(hc-1)W5 g V5 k4(fe x,fe sig=0 F&i=kh[jg(x)]X!i){i=++qk;jo[i]={x,-1,0,sig}V Qm
<4;b++Wy&w=Vj[b][(sig>>(b*12))&(h9-1)];qm[b][i]=w;w=i;}Hc i;}}bp[2];cw r3[2][hd];Arc bq J[hd];Xf p[hk]J;fe z2[512],kn[hk],tag J,vy[hk]R n=Hf J5=3840;Y q9=.283,qm=q9;tq(){RNG r(93979)V z=0;z<512;z++){z2[z]=(U5&~511ull)|z;if(z<505)tag[z]=U5&~(fe(h9-1)<<((z&3)*12));}}Zz gn(Yd,Y q1 T q1<qm||n>=J5||n>=hk-1)Q;X9(Vw,N,p[n++]);qm+=(.985-q9)/J5 Wv tr(Zy,Y kt,S x4=0,Y qf=1.){X9(Vw,N,p[n])R r=n+1-x4;X8(kn,r,0);X8(vy,r,0);Map*x=bp,*y=bp+1;cw*u=r3[0],*v=r3[1];x->xv();x->jo[x->k4(0)].bo=0;u[0]={N,-1,0}I z9=Xp*Xr;Y qg=Ub;S U7=-1,n7=-1;Y x8=0;H w=[&]Yg){Zj h=qa[a][b]W5(h&Yu*z9-(h V8*X5;}R by[hk]Uv Hu y->xv();Yj<r;j U9 v=p[j+x4][k];kn[j]^=z2[v];vy[j]^=tag[v];by[j]=y->k4(kn[j],vy[j])V5 q=Hf cn=Y6,kj=k?U[k-Kl;x8+=w(kj,cn)Jz[k]*jp[cn]*q0*qf;E h=1;h<=x->qk;h++){Set&kf=x->jo[h]X kf.bo<0)W E Qm<4;b++)E t=y->Vj[b][(kf.sig>>(12*b))&(h9-1)];t;t=y->qm[b][t]){fe q7=kf.z2^y->jo[t].z2;S z=q7&511 X(z&3)!=b||z>=N||q7!=z2[z]||lo[z]>k||hi[z]<k Vl vx=-1e30;S arg U4 i=kf.bo;i>=0;i=u[i].qm V6 f=u[i].jm+w(u[i].bn,z)X f>vx)vx=f,arg=i;}vx-=kf.x3*jp[z]*q0*qf;Set&to=y->jo[t];to.x3=kf.x3+hf[z]X q>=hd)W bq[k][q]={(Xx)z,(Xx)arg};v[q]={z,to.bo,vx};to.bo=q;if(t==by[r-1]F zd=k+1<N?U[Ue:N;Y f=vx-x8+w(z,zd)-w(cn,zd)X f>qg)qg=f,U7=k,n7=q;}++q;}Xj!q)Yy V4(Vq;V4(x,y)C U7<0)Q;H yo=U;Yt=U7;k>=0;k--Wy a=bq[k][n7];n7=a.ku;yo[k]=a.v C q4(yo)&&w7(yo)>s.h6()+Ub T zy(yo)<=B)s.xv(yo),Vm Xm qf<2.5&&Zt<kt)tr(s,kt,x4,qf==1.?1.5:2.5);}}};Ze tq wq;Zs Flow{Zq ts J[8]={};Xf ku Hn,p5 Hn R tt=Wk v2=1.,nov=1.,wr=1.,wt=-1.;Zz yp(Yd,Y q3 F dif=0,k4=0,r4=0 Uv Vt=Y6,v=k==Wj?N:U[Ue;Zq&kh=ts[u][v/64],h=Ur(v&63);dif+=v!=ku[u];k4+=!(kh&h);kh|=h;r4+=Z 12,abs(p5[u]-k));p5[u]=k;ku[u]=v C++tt==1)Q;Y z=dif+.03*N;v2+=.2*Q1(dif)/N-v2);nov+=.2*(k4/z-nov)I br=Xi r4/(9.*z)-(1.23-.46*q3),-.55,.55);wr=exp(.5625*br)I g5=nov;if(wt<0&&q3<vm&&q3>=.18&&g5<.07){wt=q3;vm=q3;}}}v0;Zs bt{S mq=1,g6=12,r5=5;S r6=2048,wf=5;Y bv=.35,q9=.28;Zs bw{ll qr;Y z2;S cj,jk,be,q7;Q2 List{bw a[16]R n,pw;Zz put(bw q F j=n++;Yv j&&a[j-1].z2<q.z2)a[j]=a[j-1],--j;a[j]=q;}Q2 n8{qx m;S mid=0,q7=Wk qs=0,z2=0;};Xu g7(Y amp,M wd,Qa,Uq amp*uy[((wd^M(u*509+v))*0x9e3779b9u)Qc];}O g8(Yd,P qc&w,S h,Y8,Y xd,Y n9,M wd,n8&yo){List ze[41],q2[41]R tu[2]={};Xv z9=Xp*Xr;P O cx=kz+s.hg>=1.;Vo f=U[h-1],t=U[h];M kq=qa[f][t]V zf=0;zf<2;zf U9 n=zf?N-h:h;H g9=zf?q2:ze;E kk=0;kk<=Z n-1,g6);kk U9 i=zf?h+kk:h-kk;Qa=zf?Va]:Q4 X Un(u,h-1+zf)>8||(!kk&&mq==2))W H&q=g9[tu[zf]];q.n=0;q.pw=u X!kk)q.put({0,0,h,0,0,0});Yo E xq=1;xq<=Z n-kk,r5);xq U9 c=zf?i+xq:i-xq;qx m;D=zf?h:c;Uz=i;Xw=(zf?c:h)-1 X!qp(X1)Yy S q7=w.zh(Vg,J0,[]V2{K}Jb q7==w.qz Xd p=c?Kd-Kl,d=c<N?Kd]:N;M jw=qa[p][d Hi[Q4][Va]];M jy=zf?qa[p][t Hi[Q4][d]:qa[p][Va]Hi[f][d]R g=S(jy&Kh(jw&Yu,r=S(jy Ki(jw V8;ll cy=(Yh[Ul]Jz Qy*(Ym[i]Ka[D])-(Ym[Ul]Ka Qy*(Yh[i]Jz[D]);q.put({cy,g*z9-r*X5-cy*Kj-q7*qb,c,g,r,q7})C q.n)++tu[zf];}}Y1<tu[0];a++)E Qm<tu[1];b++Wy&x=ze[a]Qw&y=q2[b]R u=x.pw,v=y.pw X(u==f&&v==t)||(mq==3&&u!=f&&v!=t))W M e=Jl R g=S(e&Kh(kq&Yu,r=S(e Ki(kq V8 I z4=g*z9-r*X5+xd;Y wu=g7(n9,wd,Vq I uc=Qz;Wd Wy&l=x.a[i]X cx&&l.z2+y.a[0].z2<uc)Yy Yj<y.n;j++Wy&z=y.a[j]X cx&&l.z2+z.z2<uc)Yy qx m;D=l.cj;Xw=z.cj-1;Uz=Wz+1;m.j=X0;Ww=g+l.jk+z.jk;Wx=r+l.be+z.be;Uw=l.qr+z.qr;S q7=l.q7+z.q7;Y d=W2-qb*q7;if(d+xd<=0 Vl q8=d+xd+wu;if(q8>yo.z2)yo={m,h,q7,d,q8},uc=Qz;}}Hc yo.mid!=0;}Y4 tv(Ua,P n8&yo Wy&m=yo.m;S h=yo.mid;H b=Qf X Uz<h)rotate(b+D,b+Uz,
b+h)X m.j>h)rotate(b+h,b+m.j,b+Ul)K5,yo.q7);}O r7(V1 zp,Y8 F h=1+Vb(Wj)X x7&&Vb(8)<wf)h=Z Wj,Qs+1);n8 a;M wd=U5 X!g8(s,w,h,Uo,p8[wd&4095]/zp,bv/zp,wd,a))K tv(s,w,a)Q6}};Y4 kl(Yd){Y1<N;++a){tb[a]=-1e9;E c:zb[a])tb[a]=L tb[a],sv(a,c)*Xp-Xn(a,c)-ps*k8[c]);}}Y4 ea(Ua,M qe){xh=!xh;V4(hf,jp);V4(zv,xr);V4(pe,v6);Js(y4.Z3,y4.Uy);Xl F l=lo[i];lo[i]=Wj-hi[i];hi[i]=Wj-l;fg[i]={S(hf Qy,Jf};V4(vt[i],k8 Qy;xc[i]=0;Yj<i;j++){V4(SR[i*N+j],SR[j*N+i]);V4(p6[Vx,p6[j]Qy;V4(d8[Vx,d8[j]Qy;V4(qu[Vx,qu[j]Qy;V4(nw[Vx,nw[j]Qy;}}Qn<Vc;t U9 a J;X8(a,N,-1)W9{U1=V0[t]X v>=0)a[v]=u;}Ui V0[t]=a[u];}qj.uw()Qw r8=[&](qd&x){Js(x.p.Z3,x.p.Uy);x.zr(0,Wj);};V4(zs,zw)X xu.pn){bm fp{};fp.pn=xu.pn;X8(fp.zd,N,-1)Vi a U9 b=xu.zd[a]X b>=0)fp.zd[b]=a,fp.n[b]=xu.n[a];}xu=fp C v0.tt F jw J;X8(jw,N,N)Vi a++){jw[v0.ku[a]]=a;v0.p5[a]=Wj-v0.p5[a];}X9(jw,N,v0.ku)Vi a++){v0.ts[a][N/64]&=~(Ur(N%64))V Qm<a;b++Wy&x=v0.ts[a][b/64]Qw&y=v0.ts[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Ur(b%64),y^=Ur(a%64);}}}r8(s);r8(xx);w.xv(s)Uv)Hj[Ue=Hj[k]+w.hh[k];Yf<Hk;i++)Js(wq.p[i],wq.p[i]+N)R cz J,c2 J;Ui{Yr=U0,b=V9 V v:zv[u])a=L a,X0+1)V Uu)b=Z b,X0-1);cz[u]=a;c2[u]=b;}Xv tj=.47,dis=.65,qr=.72;Ui Yq if(Ke>-100. F i=Wz,j=X0;H tw=Yi a,Qb,S d F qy=k-(d<k)I eb=Y((Yh[k]Jz[d])*jp[a]-(Ym[k]Ka[d])*hf[a])*q0;S ks=Kb,L cz[a]-qy,qy-c2[a]))W5 qr*Xi eb,-.4*xm,2.*xm)+dis*xm*Qx.24*ks);}I rj=Z tw(u,j,i),tw(v,Jk,j));Ke=Kf*Xp-Xn(Vq-.075*Jj-tj*(rj+xm*.55*abs(i-j)/N);}va(H1);kl(s);pz(s)Xs Xa u4=32,tx=5;Ze Jt fa=.29,bx=1.3;J9 arch(V1 zp,Y8 Vt=Vb(N)X x7&&Vb(3)Q0)u=ye[Vb(x7)]R v=yg[u][Vb(32)]Xq;if(Vb(3)Q0&&nr[u]){v=u;u=mk[v][Vb(Z nr[v],5))]V5 b=Wz+1,c=X0 X b+2>c)Wr l=Z b,1+Vb(tx)),q=Z N-c,1+Vb(tx)Jb Vb(2))l=zw[u]X Vb(2))q=zs[v]R a=b-l,d=c+q;if(a<0||d>N)Wr nd=L{b+1,U0-4,X7-5}),ne=Z{c-1,V9+6,Xz+5}Jb ne<nd)K ll h7=Vr,nt=Yh[d]Jz[c],hb=Vu,h1=Ym[d]Ka[c]R Vh[d-1],i=a?Hg-Kl,j=d==N?N:U[d],f=U[b],t=Kd-1];M k4=qa[i][f Hi[t][j]+Jl;M sub=qa[i][x Hi[u][f Hi[t][v Hi[y][j]I wh=bx/zp;Y qg=0;bt::n8 yo;E h=nd;h<=ne;h U9 k=U[h-1],z=U[h];M A=k4+qa[k][x Hi[y][z],B0=sub+qa[k][z];qx m;Jw=b;m.j=c;Xw=d-1;Ww=S(A&Kh(B0&Yu;Wx=S(A Ki(B0 V8;Uw=(Yh[h]Jz[b])*hb-(Ym[h]Ka[b])*h7+(Ym[c]Ka[h])*nt-(Yh[c]Jz[h])*h1;Y jl=p8[U5&4095]*wh;Y ec=Ww*Xp*Xr-Wx*2.e-6-Uw*Kj+jl;if(ec+qb*J0<=qg)W qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;H no=[]V2{K}R ze=w.zh(s,p,w.zj(p),no)X ze==w.qz Xd q2=w.zh(s,p2,w.zj(p2),no)X q2==w.qz Vl q7=W2+jl-qb*(ze+q2)X q7<=qg||!qp(s,p)||!qp(s,p2))W qg=q7;yo={m,h,ze+q2,q7,q7}C!yo.mid)K bt::tv(s,w,yo)Q6}Zs Drift{Xx lag[32]J;S at=Wk bz=-1;Y yp(Yd,S n,Y ca,S k2,Y ud,Y ki F u5=0,xn=at++%n;Xl Vt=Va],v=Xy(Jk);u5+=lag[xn][u]!=v;lag[xn][u]=v C at<=n)Q 1.;Y u6=(u5+.05*N)/(k2+.05*N)I cn=(N*(1.-exp(-ud*8192*n*.46/N))+.05*N)/(ca+.05*N)I rel=Xi u6/cn,.35,2.5)X bz<0)bz=rel;bz+=.17*(rel-bz)W5 pow(bz,ki);}}b3;Zs Purse{Y c J,p J,r9 J,bb J;Zz jy(){X9(vt,N,r9);X9(k8,N,bb);X9(vt,N,c);X9(k8,N,p)Wv b4(){X9(r9,N,vt);X9(bb,N,k8)Wv ed(Yd V6 v1=.05;Y wj=.92;Y ha=.1;E i=1;i<N;i++Vt=Q4,v=Va];M q=Jl I ee=(q&Yu*Ws-(q V8*X5;Y err=ee-c[u]-p[v]I d=v1*Xi err,-xm,xm)I r=.5;c[u]+=r*d+ha*v1*(r9[u]-c[u]);p[v]+=(1.-r)*d+ha*v1*(bb[v]-p[v])Hd y=0;Xl){vt[i]=r9[i]+wj*(c[i]-r9 Qy+y*.5;k8[i]=bb[i]+wj*(p[i]-bb Qy+y*.5;}}}ue;Zs Filter{Y uf=-.9926;O mr(Yb,Y ec,Y xd,Y q1,Y zp,Y qf,Y ms,O paid,P qc&w,Y qb T ec+xd<ms-1.78*xm)K H jd=Vy T i<0||j==N)Q 0.;S x=Va],y=U[j];M q=qa[x][y]W5(K3-(q&Yu*Ws+(q V8*X5)/xm;}
;Yk=Ul;Y d0=jd(a-1,b),d1=jd(Hh,c),d2=jd(c-1,a)I h=L{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})I q=(ec+xd)/xm;Y z2=(.37025)*(1.)+(.1487)*(q1)+(1.2146)*(1./(zp*xm))+(.09235)*(Qx xd/xm))+(.4611)*(Z 2.,q))+(.2091)*(h)+(-.895)*(g)+(-.2493)*(Xi Uw*Kj/xm,-1.,1.))+(-.46725)*Q1(q1>=vm))I p0=jd(a-1,a),p1=jd(Hh,b),p2=jd(c-1,c);z2+=(1.4348)*(L{p0,p1,p2}));z2-=(.273175)+.9926;O b5=z2>=uf;uf=Xi uf+.0022*(b5-(.72*(.45+q1))*paid),-6.,2.)W5 b5;}}cb;Zs Shuttle{S p J,at J,m,b6 Hn,b7=0;ll A Hn,hc J={Q2 jz{U1[9],n=0;ll o=0,h=0,c=0;Zz k4(Qa){v[n++]=u;c+=o*Kk;o+=hf[u];h+=Kk;}}x;Zs e2{S g=0,e=0;ll mt=Wk cc=0;}t;S node(Yr Vp a<0||a>=m?N:p[a]Wv xn(){Yf<m;i++Vt=p[i];at[u]=i;A[Jk]=A[i]+hf[u];hc[Jk]=hc[i]+Kk;}Wd)at[x.v[i]]=-1;}e2 j7 Yg,P jz&y)P{Qa=node(a-1),v=node(b)Qw b8=[&](P jz&r)U8 r.n?qa[u][r.v[0]Hi[r.v[r.n-1]][v]:Jl;}Qw z7=[&](P jz&r Wy&z=x0.z7;Q r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[Y3;};M l=b8(x),r=b8(y)W5{t.g+S(l&Kh(r&Yu,t.e+S(l Ki(r V8,t.mt+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(hc[m]-hc[b]),t.cc+(x0.zk?z7(x)-z7(y):0.)}Wv yq Yg,P jz&y,P e2&v){Ut+a+x.n,p+b,(m-b)*Yw);Wd)b6[p[a+i]=x.v[i]]=b7;m+=x.n-y.n;x=y;t=v;xn();}O d9(V1 zp,Y8){++b7;S root=x7&&Vb(2)?Qs:Vb(N)R x2=4;m=N;x=jz{};t={0,0,Um,0.};X9(Vw,N,p);X9(Yh.data(),N+1,A);X9(Ym.data(),N+1,hc)R jg=0;e2 jm;jz Vj;Y xs=-1e12;Yj<4;j U9 xq=1+Vb(x2),a=Xi root+1-xq+Vb(xq),0,N-xq);jz y;Yf<xq;i++)y.k4(p[a+i]);e2 v=j7(a,a+xq,y)I qs=Ws*v.g-Kp+vt[p[a+xq-1]]+k8[p[a]]+.3*r.ng()/zp;if(qs>xs)xs=qs,Vj=y,jm=v,jg=a;}yq(jg,jg+Vj.n,Vj,jm)I xd=p8[U5&4095]/zp;E za=0;za<16;za U9 u3=0,xs=m,f=x.v[0],l=x.v[x.n-1];Wd Vt=x.v[i]V a:zv[u])u3=L u3,at[a]+1)V b:xr[u]Ux at[b]>=0)xs=Z xs,at[b])C u3>xs+x2)Wr qg=-1,yr=-1,gx=Wk qs=-1.e12,nf=0;e2 v1,U7;jz ul;S c3=5;H zx=Yi ef,S Wu){jz y;E n=0;n<=x2;n U9 a=ef-Wu*n,b=a+n;if(Wn>m)Yy if(n Vt=p[Wu?a:Hh]X b6[u]==b7)Yy if(Wu){y=jz{}V q=a;q<b;q++)y.k4(p[q])Wf y.k4(u)C a>xs||b<u3||(!za&&!n))W e2 v=j7(a,b,y)I pw=Ws*v.g-Kp+xd X!n V6 jk=ut(s.hg,Xp,Xr*v.g)-Kp+xd-(v.mt-Um)*q0*qf;if(jk+w.q8*qb<=nf||vo.at-vo.gv[vo.xn(v.mt,s.Gi+v.g,s.Ei+v.e)]<=32 Xd d=0 X!w.zt){Xl Vt=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.qt(u,i)X h>8){d=w.qz;Yy}d+=w.zi[u]*h;}}jk-=qb*(d-w.q8)X d!=w.qz&&jk>nf)nf=jk,yr=a,U7=v,gx=d;W}Y d=0 X!w.zt)Wd Vt=x.v[i],off=a+i;d+=w.zi[u]*L{0,U0-off-n,off-V9});}ll mt=t.mt+x.c+A[a]*x.h+(hc[m]-hc[b])*x.o+Z x.o*y.h,y.o*x.h)I z2=pw+vt[y.v[n-1]]+k8[y.v[0]]-Kj*(mt-Um)-qb*d;if(z2<-.54*xm)W z2+=.26*r.ng()/zp;if(z2>qs)qg=a,ul=y,qs=z2,v1=v;}};zx(jg,0)X u3<=xs)zx(u3,0),zx(xs,1);Yf<Z c3,js[l]);i U9 a=at[up[l*24+i]Xq]X a>=0)zx(a,1);}Yf<Z c3,nr[f]);i U9 b=at[mk[f][i]]X b>=0)zx(b+1,0)C yr>=0){yq(yr,yr,jz{},U7);X9(p,N,Vw);s.Gi+=U7.g;s.Ei+=U7.e;Um=U7.mt;s.kp();s.zr(0,Wj);qx h;h.c=Wj;w.jj(s,h,gx-w.q8);vo.kv(s)Q6}if(qg<0)K jg=qg+x.n;yq(qg,qg+ul.n,ul,v1);}K}S batch(V1 q1,Y zp,Y8 T q1<.065||q1>.958)Q 0;Q d9(s,w,r,zp,Uo);}}cd;Y4 eg(Zy,X4,Je,Y bv=1.,Y mu0=.0 T bv>.5&&N>=50)kr(Ug s.hg));ue.jy();x0.xv()I ug=.12;Xv curve=.11,b9=1,db=.982,CH=.059,fade=.058;Vo mq=1,qo=4,wf=6;Xv eh=1.82,fb=.35,pEnd=.747;nu=2;rn=.6;Y qq=1./pl;j9=29000/(qq*100+.002);Vz){xc[i]=0;Yj<N;++j)p6[Vx=S(j9*(qq*sv(Kv)-Xn(Kv)));}j9*=q0;Xv live=.874,f5=1.4,rho=.27,vk=.05;Y bz=-1;S ej J;Xl)ej[Va]]=Xy(Jk)R ju=8;Vo GRate=256;co=1.18;uz=1;rr=7;cp=5;if(N>=50)for(Y&d:uy V6 u=(Y7(1048576)+.5)/1048576.;d=-log(-log(u));}tf=.82;f8=.34;f9=.7;xm=Ve;ml=12;wn=1.63;cr=30;bc=5;vm=.039;Xv ek=.76,gateW=1,ce=1.5;Vo fr=8;tg=.30;p9=3;Xv
lose=2.52;gr=bc;if(gr&&N>=50)z5()I q3=0;Xv ramp=lose*1.875,c4=.018;Vo liftR=7;wm=4;yh=6;f3=4;f4=GAP;Yf<4096;i++)p8[i]=-log((i+.5)/4096.);rb=13;yd=4;fz=2;GAP=6;f2=6;rc=1.5;kj=.06;fn=.05;P O dd=N>=20,q6=bv>.5;if(q6){Vc=qj.jg=0;X8(zs,N,1);X8(zw,N,1)Hd zm=Xr+38.*Z.01,Xp)I T0=dd?zm*(q6?.38:.135):bv*p3(s,qw,1)I Tend=dd?zm*.055:T0*1e-4;Y zp=1./T0,adj=.0;long zd=Wk q9=Zt,el=1./L 1e-9,qi-q9);Vm long zz=0,zg=0;qc j8;qd peak;Y xs=-Z9 R b8=0 Zi P H&kh:xr)b8+=S(kh Z4);P M qe=N<50?0u:(4*b8<N?6:13);Vo fq=15-mq;if(qe)fy(qe);O v5=Qg&&Um<=B;if(v5){X8(j8.zi,N,4);j8.xv(s);j8.zt=Yx Ui if(U0||V9!=Wj)j8.zt=Zl}Y ys=1.;S z8=0;Xv m7=(Qg)?vb(s):.0;Y qb=.0,qf=1.;H vd=[&](){v5=Zl if(!Qh)Q;H p=jc(U)X q4(p)&&zy(p)<=B)s.xv(p);Yo s=xx;Qh=0;Vm}R yt=0,mid0=0,late0=Wk u7=.625;Y ty=.385;Jt sens=.92,df=1.1,dh=.28;Xa tau=15;Ze bt cf;RNG dj(qw.s^0xabb195c18ULL);RNG grow(qw.s^0xc0371793ULL)Zi;;zg++T(zg&255)Q0 V6 t=Zt;gs=1+p9+S(zg>>10)Jq*el;q3=q1;two.ux=q1;ml=q1<.44?12:12;ju=q1<.42?10:11;fz=3+(q1<.45?-1:1)*Q3(v5&&q1>=ty&&q1<.956&&!(zg&16383)){ty+=.25;ug=q1;ue.b4();ea(s,j8,qe);xg.xn();ue.jy();xs=-1e20;H dk=[](H kh F ku J;X8(ku,N,-1);Xl)if(kh[i]>=0)ku[kh[i]]=i;X9(ku,N,kh);};dk(ej);Ye<Z tau,b3.at)Kw dk(b3.lag[k])C v5&&q1>=ug){ug=q1+.052;if(q1>=.12&&q1<.959)x0.jj(s,q1);Yo x0.zk=0. C v5&&!(zg&2047)){zz+=cd.batch(s,j8,grow,q1,zp,Uo)C v5&&q1>=fa&&!(zg&(u4-1)))Yj<L 1,256/u4);j++)zz+=arch(s,j8,qw,zp,Uo)X v5&&cf.mq&&q1>=cf.q9&&q1<.982&&!(zg&(cf.r6-1))&&cf.r7(s,j8,dj,zp,Uo))++zz;if(Qg&&q1>=.08+xu.pn*.15)xu.jj(s)X Qg&&!(zg&16383))v0.yp(s,q1)X Qg T!Hk&&q1>=wq.qm){ue.b4();kr(Xp);va(H1);ue.jy();}wq.gn(s,q1)C Qg&&q1>=u7&&q1<.975&&!Wc){u7+=.085;qd b=xx;Y f=xy;wq.tr(b,qi,Kb,Hk-960)Jb xy>f+Ub&&xy-s.h6()+qb*Qh>(qf-1)*(xx.qr-Um)*q0){s=xx;if(v5){Qh=0;j8.xv(s);}}Xj N>=20&&(zg&16383)Q0 T!zg||(zg&Xt==0)kl(s);pz(s)C qe T q1>=.03 T!(zg&4095))ue.ed(s)C K1)vl(s,qw)X q6&&(zg&4095)Q0 V6 f=s.h6(Jb f>xs){peak=s;xs=f C(zg&(xg.jv?32767:Xt)Q0 T xg.jv&&Vc==16 T!(yt%8))qj.jg=12+late0++%4;Xm!(yt%2))qj.jg=6+mid0++%6;Yo qj.jg=yt/2%6;}yt++;qj.gn(peak);xg.xn();xs=-Z9;}Xj(zg&511)Q0 Vt=Wa zg>>8)%N);fu(s,u);fu(s,(u+1)%N);wl(s,u);wl(s,(u+1)%N);fx(u,qe);fx((u+1)%N,qe)C q6)qf=1.+fb*m7*L.0,1.-q1/pEnd);Xm mu0>.0)qf=1.+mu0*L.0,1.-1.2*q1)C v5 V6 u=q1/db;if(u>=1.)vd();Yo{if(zg&&!Qh)++z8;if(zg&&K1){ys=Xi ys*exp(.10*(CH*.18-z8/32.)),.04,4.);z8=0 X!j8.zt&&(zg Xq)Q0)j8.go(s);}qb=zm*.075*.25*ys*pow(2./.075,u*u);}Xj dd&&zg&&K1 V6 rate=(zz-zd)/8192.;Y decay=qe&&q6?fade:.01;Y ud=eh*(qe?1.2:1.)*(q6?.019:.003)*pow(decay,q1*(1+curve*(1-q1))*b9)R yu=0;Xl F&h=ej[Va]],v=Xy(Jk);yu+=h!=v;h=v Hd ca=N*(1-exp(-f5*ud*8192/N))I u6=yu/(ca+.02)X Qg){u6*=v0.wr;if(q1>=dh)u6*=df*b3.yp(s,tau,ca,yu,ud,sens)C bz<0)bz=u6;bz+=(u6-bz)*rho;Y v1=Xi-vk*log(.025+live*bz+(1-live)*rate/(ud+1e-6)),-.06,.06);adj=Xi adj+v1,-1.8,1.);zd=zz;}zp=1./(T0*pow(Tend/T0,q1)*exp(adj));}vn=wn/zp;qx m;Y x8=-Q3(qe&&zg%GRate==0 T!f7(Wo,zp,qf,v5?qb:0,x8))W}Xm qe&&(qw.s>>60)<(M)mq T!((qw.s&7)?ro(Wo,qo,wf):four(Wo,qo,wf)))W}Xm qe&&Wa qw.s>>60))<mq+fq T V2(qw.s>>48&15)<ju T!fan(Wo,zp,Uo*Z 10,Qh),x8))W}Xm!rm(Wo))W}Xm!j7(Wo,qe)Vl d=W2 X v5){d+=x0.k4(X1 R jw=j8.zj(m)I xd=Jr;H dl=[&]Q1 ms T V7||q3<c4)Q;Y wv=xd*(lose+q3*q3*ramp)X q3>=vm+.01&&d+wv<=ms&&Wa qw.s>>34)&15)<fr T d+wv+ce*xm<=ms&&d+xd+1.78*xm<=ms)Q;H jd=[&]Yg T Wn>=N)Q 0.;S Vh[b]Jn]W5 K3-(e&Yu*Ws+(e V8*X5;}I nf=L{jd(D-1,Uz),jd(Xw,D),jd(Uz-1,Ul)});wv
=gateW*wv+ek*nf C cb.mr(Vg,d,xd,q3,zp,qf,ms,d+wv>ms,j8,qb)&&qp(X1){zo=q3>=vm?ml:Jv(kc(s,j8,m,d+xd,Uo,zo)){vo.kv(s);++zz X!Qh)Vm}}}X d+xd+qb*jw<=0){dl(0);W}H xz=Yi x)U8 d+xd<=qb*x;}R q7=j8.zh(Vg,jw,xz)X q7==qc::qz||xz(q7)T!V7&&q3>=c4 F z0=U[D],z1=U[Uz]R gx=j8.zt?0:j8.qu[D]*j8.qt(z0,D+Ul-Uz)+j8.qu[Uz]*j8.qt(z1,D);dl(qb*(gx-jw));}W}if(vo.ti(Vg,d+xd-qb*q7)Wm!(V7==2?wg(X1:V7?jr(X1:qp(X1)T!V7&&S(qw.s>>50&15)<liftR&&lift(Vg,j8,xd,Uo,qw)){zz++X!Qh)Vm}W Xj!V7){v2(s,j8,m,q7)Wf{xf(X1;j8.jj(Vg,q7);}vo.kv(s)Wf{if(d<0&&d+(Jr)<=0 Wm!jh(X1)W xf(X1;}zz++X!Qh&&(d>0||v5||qf!=1.)&&Um<=B)Vm}ue.b4();vd();Vm x7=0 Xs uint16_t j2 Uj;Xo zl=0;Y4 uq(T!Hk){zl=0;Q;}Vz)memset(j2[i],0,Wh(uint16_t)*N)V r=0;r<Hk;++r){P Xf*kh=wq.p[r];Ye+1<Qk)j2[kh[k]][kh[Ue]++;}zl=Hk;}Jd j3 Yg T Wn<0||a>=N||b>=N||!zl)Q.0;Q Qx Y(j2[a][b])/zl);}LX Zs Band{using fe=Zq;Zs vp{fe a,b;vp operator&(vp x Vp{a&x.a,b&x.b};}vp operator|(vp x Vp{a|x.a,b|x.b}Wv t9(Qb){Hq|=Ur(k&63)Wv del(Qb){Hq&=~(Ur(k&63))V5 Vj(Vp a?Xb(a):64+Xb(b)V5 pop(T a F i=Xb(a);a&=a-1;Q i V5 i=Xb(b)+64;b&=Hh;Q i;}O has(Qb Vp(Hq>>(k&63))&1 V5 qk(Vp J6(a)+J6(b);}operator O(Vp a||b;}};Ze vp qv(S i)U8{i<64?(Ur i)-1:Qd,i<=64?0ULL:(Ur(i-64))-1}Xs Xa hk=128,hc=1<<16,he=1024,hd=24;Zs Job{S at,to,dm,fc,kf,zd,xq,qi;ll o,p;vp zv,em;Q2 Line{vp y2,e1;S tm,zd;M hash;Y qs;Q2 Ed{Y ec,f;M code;S src;Xx vq;Q2 Back{Xx en,vq;}R qo=244,mu=15,x2=112,fd=6;Y x9=1.;Y rj=.188,wu=.044,dn=.24,disp=.12;S mv[he*(hd+8)]I eo=.11,bins=126;Y dq[4096]I ep=.1,mix=1.37,ju=.81,grip=1;S brk Hn R tries=5,land=2;Y cg=1.04,ds=.6,wide=1.4;Ql>mr(Kg F n=Z{N,126,x2/2+Y7(x2)}Jb Wg>=ju F q9=Y7(N-n+1)X Y7(5)Q0)q9=Y7(2)?0:N-n;X8(brk,N,1)W5{q9,q9+n}V5 qk=Z land,(n+10)/11)I z3=Ve,dt J,vx J;S ve J,z4[2]R ze=N,q2 U4 i=1;i<N;i U9 a=Q4,b=Va]I ev=Qq;dt[i]=(ev-grip*(vt[a]+k8[b]))/z3+mix*(zl?j3(U3:xu.zk(U3);ve[i-1]=i;}dt[0]=.5;Y g=1.e6;S Vj=Y7(N),Xe=Y7(N)V r=0;r<tries;r U9 i=1+Y7(Wj),a=Q4 R e3=Z js[a],14)X!e3 Xd u=zb[a][Y7(e3)]R j=Wz X!j||abs(j-i)<n/6||abs(j-i)>ds*N Vl b=dt[i]+dt[j]+(vt[a]+k8[u]-sv(a,u)*Xp+Xn(a,u))/z3;if(b<g)Vj=i,Xe=j,g=b;}z4[0]=Vj;z4[1]=Xe;Y fuzz=ep*(.5+Wg)I w=wide*Z N,L n,S(n*(1+Wg))))V i=1;i<N;++i F d=N;Yj<qk;j++)d=Z d,abs(i-z4[j]))I z=(d*qk-.42*n)/w;Y near=z;vx[i]=near+cg*dt[i]-fuzz*uy[X6 Xq];brk[i-1]=0;}Uh(ve,ve+n-1,ve+Wj,[&]Jh vx[a]<vx[b];});Ye<n-1;k U9 i=ve[k];ze=Z i,ze);q2=L i,q2);brk[i-1]=1;}ze=Kb,ze-1);q2=Z N,q2+1)X ze<n/6)ze=Jv(N-q2<n/6)q2=N;Q{ze,q2}V5 kx=0,tab[hc]={},loc[hc],own J,j4[hk],xo;M z2[hk]I qs[hk][hk],dw[hk],kj[hk],z9,z3;ll po[hk],pp[hk]R pi[hk];Job vq[hk];Ed wb[he*(hd+8)];Line Xg[he],u2[he];Back c5[hk][he];Band(){RNG gen(212733)Zi H&x:z2)x=gen.qm()Hd w Yg)P{Zj e=qa[a][b]W5(e&Yu*z9-(e V8*X5 Wv yb(Kg,S l,S r,O ya){z3=Ve;z9=Xp*Xr;S m=0;X8(own,N,-1)V i=l;i<r;F j=Jk;Yv j<r&&!brk[j-1])++j;Job&z=vq[m++];z.at=i;z.to=j;i=j;}xo=m;if(ya)Js(vq,vq+m);po[0]=pp[0]=pi[0]=0;Yf<m;i++Wy&z=vq[i]R a=z.at,b=z.to;S u3=0,xs=N;Ud Vt=Y6;own[u]=i;u3=L u3,U0-k+a);xs=Z xs,V9-k+a);}z.xq=b-a;z.dm=ya?r-xs-z.xq:u3-l;z.fc=ya?r-u3-z.xq:xs-l;z.o=Vr;z.p=Vu X ya)V4(z.o,z.p);z.kf=U[ya?Hh:a];z.zd=U[ya?a:Hh];po[Jk]=po[i]+z.o;pp[Jk]=pp[i]+z.p;pi[Jk]=pi[i]+z.xq;j4[i]=i;}sort(j4,j4+m,Vy)U8 vq[i].fc<vq[j].fc;});Yf<m;i++)vq[j4[i]].qi=i;S zj=l?U[l-Kl,qm=r<N?U[r]:N;vq[m].zd=ya?qm:zj;vq[m].kf=ya?zj:qm;H er=[&]Jh ya?w(b,a):w(U3;}V a=0;a<=m;a++Vt=vq[a].zd,b=a==m?0:a+1,v=vq[b].kf;Y z=er(Vq;kj[b]=z;dw[a]=(u==N||v
==N)?z*.5:((1-dn)*.5*(z+(ya?k8[u]-vt[v]:Ky-k8[v]))+dn*(ya?k8[u]:Ky));}Yf<=m;i++){Job&d=vq[i];d.em={};d.zv={}X i<m)Yt=d.at;k<d.to;k U9 v=Y6 V a:(ya?xr[v]:Wl)Ux own[a]>=0&&own[a]!=i)d.zv.t9(own[a])Hd jq[hd]R nn=0,ind[hd]R k=i==m?0:Jk;Yj<=m;j++V6 zh=er(d.zd,vq[j].kf)-kj[j]+dw[j?j-1:m]-dw[i];qs[Vx=zh/z3;if(zl&&j!=m&&j!=i&&j!=k V6 ns=ya?j3(vq[j].kf,d.zd):j3(d.zd,vq[j].kf)X ns>.01)zh+=.12*z3*ns C j==m||j==i||j==k Vl z=zh-disp*z3*(.014*abs(pi[k]-pi[j])+.2*Z 4,L{0,vq[j].dm-pi[k],pi[k]-vq[j].fc}))Jb nn==mu&&jq[nn-1]>=z Xd t=Z nn,mu-1);Yv t&&jq K0<z)jq[t]=jq K0,ind[t]=ind K0,--t;jq[t]=z;ind[t]=j;nn=Z nn+1,mu);}Yj<nn;j++)d.em.t9(ind[j]);}}Zz nu(Zy,X4,S l,S r,O ya,Y kt){yb(s,qw,l,r,ya)R m=xo;Line*x=Xg,*y=u2;x[0]={qv(m),qv(m),0,m,0,0}R n=1,qg=-1,ix=Wk xs=1.e-12,u3=-1.;S ww=0,id0=-1;Y ev=rj*z3*(.4+1.2*Wg),eta=wu*z3*1.7*Wg I n6=x9*q0/z3;ev/=z3;eta/=z3;Yf<4096;i++)dq[i]=eta*uy[X6 Xq];Ye<m&&n;k++Hu S e3=0;kx++R yv[256]={}I floor=u3-eo;vp dx={~qv(k+1).a&qv(m).a,~qv(k+1).b&qv(m).b};Yj<n;j++Wy&t=x[j];vp a=t.y2;S w=j4[t.e1.Vj()],yw=vq[w].fc,at=t.tm;if(yw<at Xd v=t.zd;vp u1={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u1.qk();vp vf=(u1|vq[v].em)&a;S kq=u1.Vj(Jb kq+1<m&&a.has(kq+1))vf.t9(kq+1)X yw==at)vf={},vf.t9(w);Yv vf F i=vf.pop()Qw&z=vq[i]X z.dm>at||z.fc<at||(i!=w&&yw<at+z.xq)||(z.zv&a)Xd g=gaps+S(i&&a.has(i-1))+S(a.has(Jk))-Q3(g>fd)W ll hj=Jv(i!=kq){vp b=a&qv(i);Yv b Vt=b.Vj()R e;if(u<64){fe kn=(~b.a)&(Qd<<u)X kn){e=Xb(kn);b.a&=(Qd<<e)Wf{e=64;b.a=0;}}Yo{fe kn=(~b.b)&(Qd<<(u-64));e=64+Xb(kn);b.b&=(Qd<<(e-64));}hj+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qs+qs[v][i]-hj*n6;vp bn=a;bn.del(i)X bn.a==dx.a&&bn.b==dx.b V6 qr=d+qs[i][Ue X qr>xs)xs=qr,qg=k,ww=j,id0=i;}M h=t.hash^z2[i]R b=(h+z2[i]*13585u)Qc;Y fit=d-ev*g+dq[X6&4095]X fit<floor&&n>qo/2&&h!=0 Xd e;if(tab[b]==kx&&wb[loc[b]].code==h&&wb[loc[b]].vq==i){e=loc[b]X d<=wb[e].ec)W yv[mv[e]]--Wf tab[b]=kx,loc[b]=e=e3++R bin=84+S(Xi(fit-u3)*bins,-84.,171.));yv[bin]++;mv[e]=bin;wb[e]={d,fit,h,j,(Xx)i};}}S fd=qo,vr=255;Yv vr>0&&fd>yv[vr])fd-=yv[vr--]X e3>=qo)u3+=(vr-84)/bins;Yo u3=L-2.5,u3-.2);n=0;Y1<e3&&n<qo;a U9 b=mv[a]X b<vr||(b==vr&&--fd<0)Xd j=n++Qw&c=wb[a]R i=c.vq;H&z=vq[i]Qw&t=y[j];t=x[c.src];c5[k][j]={(Xx)c.src,(Xx)i};t.qs=c.ec;t.y2.del(i);t.e1.del(z.qi);t.tm+=z.xq;t.zd=i;t.hash=c.code;}V4(x,y)C qg>=0 F ids[hk];ids[qg]=id0;ix=ww;Yt=qg-1;k>=0;k--Wy z=c5[k][ix];ids[k]=z.vq;ix=z.en;}H p=U;Yr=ya?r-pi[qg+1]:l;Ye<=qg;k++Wy&z=vq[ids[ya?qg-k:k]]V j=z.at;j<z.to;j++)p[a++]=U[j]C!q4(p))Q;if(zy(p)>B)x9=Z 32.,x9*1.35);Yo{x9=L 1.,x9*.91)X w7(p)>s.h6()+1.e-12)s.xv(p),Vm}}}Zz tv(Zy,X4,Y kt){Yv Zt<kt Wy[l,r]=mr(s,qw)R a=r-l;nu(s,qw,l,l+a,Y7(2),kt);}}};Y4 dy(Zy,Je){G>u8(N),wx(N);O vg=Yx Yv vg&&Zt<qi){vg=Zl Y1<N&&Zt<qi;a++)E xq=1;xq<=4;xq++)E dir=0;dir<2;dir++)E d=1;d<N;d++){qx m;V7=Jv(dir==0){Jw=a+xq;Xw=Uz+d-1 Wf{Uz=a;Xw=a+xq-1;D=a-d C D<0||Xw>=N||Uz>Xw)Yy jf(X1 X ji(Vg,1)>Ub&&jh(X1){xf(X1;vg=Yx}Xj Hl)Yy Vz F fs=N,lp=-1;Wi:xr[Va]])fs=Z fs,X0)V u:zv[Va]])lp=L lp,Wz);u8[i]=fs;wx[i]=lp;}Y1+2<N&&Zt<qi;++a F x=Hg],cMax=Z{Wj,hi[x],u8[a]-1})V c=a+2;c<=cMax;++c F y=Kd]X lo[y]>a||wx[c]>=a)W qx m{};V7=1;Jw=-1;Xw=c;uv(X1 X ji(Vg,1)>Ub&&k7(X1){xf(X1;vg=Yx Yy}}}}Vm}Y4 x5(qd&ja,U2&x6){qd jb;jb.xv(x6);O dz=ja.qr>B?jb.qr<ja.qr:jb.qr<=B&&jb.h6()>ja.h6()+Ub;if(dz&&q4(x6)){ja=Ji(jb);ql(ja);}Ju wy(Zy,X4,S ze,S q2,Y ky){Zs c6{G>vh,wz;Zh<ll>x3{0};}xp[2];G>c7(N,
-1),jq(N,0)R zf=0;Vo d9=1+Y7(6)V k=ze;k<q2;F kt=Z q2,k+1+Y7(d9))Zi;k<kt;++k J8=Y6;c6&c=xp[zf];c7[v]=zf;c.vh.W7;jq[v]=S(c.vh Z4);c.x3.Zk c.x3.Wu()+Wb);}zf^=1 C Qo.Xc)Q;E d=0;d<2;++d)Wi:xp[d].vh F yx U4 u:Wl Ux c7[u]==1-d)yx=L yx,jq[u]);xp[d].wz.Zk yx);}Vo n0=Km Z4,n1=Qo Z4,uh=2*(n1+1);Xv q5=-1e100;Kc>dp((n0+1)*uh,q5);Zh<M char>z6(dp Z4,0);Vo zj=Xy(ze-1),u2=Xy(q2);Xv mw=Ug s.hg)Qw er=Yi u,Uq mw*Kf-Xn(Vq;};dp[0]=dp[1]=0;Yf<=n0;++i)Yj<=n1;++j F x4=i*uh+2*j,k=ze+i+j;if(dp[x4]==q5&&dp[x4+1]==q5 Xd prev0=i?Km[i-1]:zj,prev1=j?Qo[j-1]:zj;ll y3=L0+Yh[ze]+xp[0].x3[i]+xp[1].x3[j]V d=0;d<2;++d F h=d?j:i,other=d?i:j;P c6&c=xp[d]X h==S(c.vh Z4)||c.wz[h]>other Xd v=c.vh[h]X k<X7||k>Xz Vl f0=dp[x4]+er(prev0,v),f1=dp[x4+1]+er(prev1,v)R v3=d?x4+3:x4+uh;dp[v3]=L f0,f1)-ky*Y(y3*Up)/B;z6[v3]=f1>f0;}}S i=n0,j=n1,off=i*uh+2*j;S d=dp[off+1]+er(Qo.Wu(),u2)>dp[off]+er(Km.Wu(),u2);G>p=U;Yt=q2-1;k>=ze;--k F ku=z6[i*uh+2*j+d];Qi=d?Qo[--j]:Km[--i];d=ku;}x5(s,p);Ju j5(Zy,X4,S qo,S es,Y ky,Je){Zs et{S J7,U7,ui,my;ll x3,qf;};Zh<et>xo;G>ww(N)Vi F b=Z N,a+1+Y7(es));et u{a,b,0,N,Vr,Vu}V h=a;h<b;++h J8=U[h];ww[v]=xo Z4;u.ui=L u.ui,X7-(h-a));u.my=Z u.my,Xz-(h-a));}xo.Zk u);a=b;}Vo n=xo Z4;qo=Z qo,n);Vo tz=1<<(qo-1),x2=2*qo,jo=tz*x2;Xv q5=-1e100;G>d3(n*qo,0)V Xg=0;Xg<n;++Xg)Qn<qo&&Xg+t<n;++t){P et&u=xo[Xg+t]V h=u.J7;h<u.U7;++h)E p:zv[U[h]]F n7=ww[p]X n7>=Xg&&n7!=Xg+t)d3[Xg*qo+t]|=1<<(n7-Xg);}}Xv z9=Ug s.hg);Kc>bh(n*(4*qo+1))V a=0;a<n;++a)E b=Kb,a-2*qo);b<Z n,a+2*qo+1);++b F x=U[xo[a].U7-1],y=U[xo[b].J7];bh[a*(4*qo+1)+2*qo+b-a]=z9*sv(x,y)-Xn(x,y);}Kc>dp(jo,q5),qm(jo);Zh<M Xx>Wu((n+1)*jo);G>qk(tz),yy(1<<qo)V m=1;m<tz;++m)qk[m]=qk[m>>1]+(m&1)V m=1;m<(1<<qo);++m)yy[m]=(m&1)?1+yy[m>>1]:0;dp[qo-1]U4 km=0;km<n;++km T(km&7)Q0&&Hl)Q;fill(qm.Z3,qm.Uy,q5)V m=0;m<tz;++m F Xg=km-qk[m]X Xg<0||Xg>=n Xd j6=m<<Q3(n-Xg<qo&&(j6>>(n-Xg))Xd qy=xo[Xg].J7;ll y3=L0+Yh[qy]V kn=j6;kn;kn&=kn-1){P H&u=xo[Xg+Vs(kn)];qy+=u.U7-u.J7;y3+=u.x3 V5 kd=((1<<Z qo,n-Xg))-1)&~j6 Zi;kd;kd&=kd-1 F t=Vs(kd),b=Xg+t X(d3[Xg*qo+t]&~j6)||qy<xo[b].ui||qy>xo[b].my Xd w0=j6|(1<<t),kk=yy[w0],v3=(w0>>(kk+1))*x2+qo+t-kk;Y qg=q5;S kj U4 z=0;z<x2;++z V6 vx=dp[m*x2+z]X vx==q5)W Yr=Xg+z-qo;if(a>=0)vx+=bh[a*(4*qo+1)+2*qo+b-a]X vx>qg){qg=vx;kj=m*x2+z;}Xj qg==q5)W qg-=ky*Y(y3*xo[b].qf)/B;if(qg>qm[v3]){qm[v3]=qg;Wu[(km+1)*jo+v3]=kj;}}}dp.V4(qm)V5 z=max_element(dp.Z3,dp.Z3+x2)-dp.Z3 X dp[z]==q5)Q;G>p(N)R U7=N;E km=n;km>0;--km F Xg=km-qk[z/x2],n7=Xg+z%x2-qo;P H&u=xo[n7];U7-=u.U7-u.J7 Jg(Qf+u.J7,Qf+u.U7,p.Z3+U7);z=Wu[km*jo+z];}x5(s,p);Ju w1(Zy T N>18||Um<=B)Q;Vo J5=1<<N;Zh<ll>y3(J5,L0),qg(J5,B+1);Zh<M char>z6(J5);G>yx(N,0)Qj)E p:Wl)yx[v]|=1<<p;qg[0]U4 zu=0;zu<J5;++zu T zu)y3[zu]=y3[zu&(zu-1)]+hf[Vs(zu)]X qg[zu]>B Xd qy=Hb(zu)V ze=(J5-1)^zu;ze;ze&=ze-1 J8=Vs(ze)X(yx[v]&~zu)||qy<X7||qy>Xz)W ll qr=qg[zu]+y3[zu]*Up+Wb*t4[v]R v3=zu|(1<<v)X qr<qg[v3]){qg[v3]=qr;z6[v3]=v;}}Xj qg.Wu()<=B){G>p(N)R zu=J5-1;Yt=Wj;k>=0;--k){Qi=z6[zu];zu^=1<<Qi;}s.xv(p);Vm}}CW J9 w2(Zy,Je){G>x6(N),yx(N)Qj)U6)yx[v]|=1<<u;M eu=0;O yz=Zl H e5=[&](H&&self,Qb,S zu,ll y3,ll qr,Y g,Y e)->Zz{if((++eu&4095)Q0&&Hl)yz=Yx if(yz||qr>B)Q;if(k==N V6 f=w5(g)-Y(qr)/B-.002*e;if(f>xy){s.xv(x6);Vm}Q;}Vv Ux!(zu&(1<<v))&&Xz<k)Q;Vv T(zu&(1<<v))||(yx[v]&~zu)||X7>k Xd zd=k?x6[k-1]:-1;x6[k]=v;self(self,k+1,zu|(1<<v),y3+Wb,qr+Up*y3+t4[v]*Wb,g+sv(Kx,e+rv(Kx);}};e5(e5,0,0,L0,0,0,0)W5!yz;Ju ur(Zy
,Je T N<=10||Hl)Q;Zh<G>>hj(N+1);Zh<ll>t0(N+1,L0)R ew=0;Ye<=Qk){Vv T Xz<k)t0[k]+=Wb;Xm X7<k&&Xz>=k)hj[k].W7;}ew=L ew,V2 hj[k]Z4)X ew>20)Q;}Zh<G>>uj(N+1,G>(N,-1));Ye<=Qk)E Qm<V2 hj[k]Z4;++b)uj[k][hj[k][b]]=b;H w3=[&]Q1 z9,Y qf)->G>{Zs St{Zj zu;Xf zd;Y vx;S z6;};Zh<Zh<pair<Xf,Xf>>>vy(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,.0,-1});Xa d4=1<<20,mz=24000;Zh<Zq>d5(d4,Qd);G>ex(d4,-1),pb;pb.reserve(16384);Ye<Qk T(k&7)Q0&&Hl)Q{}R vz=0,ke=-1;G>elig;Vv)if(X7<=k&&Xz>=k){elig.W7 X Xz==k T uj[k][v]>=0)vz|=1<<uj[k][v];Yo ke=v;}}S szK=V2 hj[k]Z4,t1[22]V Qm<szK;++b)t1[b]=uj[Ue[hj[k][b]];Zs EI{U1,ob,nb;Zj ch;};Zh<EI>einf;Wi:elig){O blk=Zl Zj ch U4 u:Wl T V9<k Xd bu=uj[k][u]X bu>=0)ch|=1u<<bu;Yo{blk=Yx Yy}Xj!blk)einf.Zk{v,uj[k][v],uj[Ue[v],ch});}H&curL=lay[k&1]Qw&vi=lay[!(k&1)];vi.clear()V qy:pb){d5[qy]=Qd;ex[qy]=-1;}pb.clear()V si=0;si<V2 curL Z4;++si){P St&st=curL[si];Zj c8=W6 vz&~st.zu;S c9=Hb(c8)+(ke>=0?1:0)X c9>1)W ll y3=t0[k];Zj mm=st.zu,proj=0;Yv mm F b=Vs(mm);mm&=mm-1;y3+=hf[hj[k][b]]R nb=t1[b]X nb>=0)proj|=1u<<nb;}for(P H&ei:einf J8=ei.v;if(ei.ob>=0&&((st.zu>>ei.ob)&1u)Wm c9==1 T ke>=0 T v!=ke)W}Xm ei.ob<0||!((c8>>ei.ob)&1u))W Xj(ei.ch&~st.zu)!=0)W Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)I lk=st.zd>=0?(z9*sv(st.Kx-Xn(st.Kx):.0;Y nv=st.vx+lk-qf*Y(y3*Up+Wb*t4[v])*q0;Zq z2=((Zq)nm<<10)|(Zq)(v+1)R h=Wa z2*Jy)>>(64-20));Yv d5[h]!=Qd&&d5[h]!=z2)h=(h+1)&(d4-1)X d5[h]==Qd){d5[h]=z2;ex[h]=V2 vi Z4;pb.Zk h);vi.Zk{nm,(Xf)v,nv,si})Wf{S ix=ex[h]X nv>vi[ix].vx){vi[ix].vx=nv;vi[ix].z6=si;}}}Xj vi.Xc)Q{}X vi Z4>mz){Uh(vi.Z3,vi.Z3+mz,vi.Uy,[](P St&a,P St&b)U8 a.vx>b.vx;});vi.V3(mz);}vy[Ue.reserve(vi Z4)Zi H&v:vi)vy[Ue.emplace_back(v.zd,v.z6);}H&fin=lay[N&1]X fin.Xc)Q{}R bi U4 i=1;i<V2 fin Z4;++i)if(fin[i].vx>fin[bi].vx)bi=i;G>ord(N)R ci=bi;Yt=N;k>=1;--k){ord[k-1]=vy[k][ci].Vj;ci=vy[k][ci].Xe;Hc ord;}I qf=1.;E it=0;it<5&&Zt<qi;++it V6 z9=Ug(Wc?s.hg:xx.hg))Qw p=w3(z9,qf)X p.Xc)Yy ll c=zy(p)I d6=xy;x5(s,p)X c>B)qf=Z 1e6,qf*2.5+.5);Xm qf>1.)qf=L 1.,.5*(1.+qf));Xm it>=1&&fabs(xy-d6)<Ub)Yy}}S main(){T_START=CK::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xv TL=atof(envs("ROUTE_TL","4.75"));RNG qw(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);nh();N W0;L0=zq();B=zq();Qv.V3(N);hf.V3(N);jp.V3(N);t4.V3(N);kz=0;Xl){Qv[i]=ff();hf[i]=zq();jp[i]=zq();t4[i]=zq();kz+=Qv[i];pc+=jp[i]*L0+hf[i]*t4[i];}SR.assign(Zv)N*N,0)Jx[i]=Z us(),100000u)Jx[i]|=Z us(),1000u)<<17;S hk W0;xr.Uk,{});zv.Uk,{})V e=0;e<hk;e++Vt W0-1,v W0-1;xr[u].W7;Wl.Zk u);}lo.V3(N);hi.V3(N);Xl){lo[i]W0-1;hi[i]W0-1;}h2=kz+100.*(Wj);q0=1./Q1)B;vj();Xl)fg[i]={S(hf Qy,Jf}I t2=0;Y1<N;a++V6 m U4 Qm<N;b++)m=L m,sv(U3);t2+=m;}pl=L 1.,kz+.7*t2);e8=.15;mf();kr(1./pl);mg.xv();xl();K2>kg;G>ey=ko([](S,Uq zn(v);}Jb ey.Xc||!q4(ey)){Vd none(N,0);ey.clear();ni(none,0,&ey);}Hm"edf",ey}Jb N>1)Hm"sidney",jc(y6(Z Ku.14,Zt+.55)))}Jb N>1)Hm"nn",ko([](S zd,Uq zd<0?1e-9*zn(v):fk(Kx;})})I je=Jv(N>1&&N<=600)Hm"cc",jc(pr(je))}Jb N>10)ma(kg,qw,Ku.13);qd k6;O ez=Zl Y u9=-Z9;ll xe=numeric_limits<ll>::L)Zi H&[name,p]:kg T!q4(p))W ll c=zy(p)I f=w7(p);O e0=!ez||(c<=B&&(xe>B||f>u9))||(c>B&&xe>B&&c<xe)X e0){k6.xv(p);ez=Yx u9=f;xe=c;}Xj!ez T!q4(ey))Q 1;k6.xv(ey);}ql(k6);O exact=N<=10&&w2(k6,Ku.8)X N>=2&&!exact){w1(k6);ur(k6,Z Ku.25,Zt+.45)Jb k6.qr>B){j5(k6,qw,7,1,1e10,Ku.2)V k9=0;k9<8&&k6.qr>B&&Zt<Ku.18;++k9)wy(k6,qw,0,N,1e6)V t3=0;k6.qr>B&&Zt<Ku
.96;++t3){qd zx=k6;if(t3%3==1){P H&p=kg[Y7(kg Z4)].Xe;if(q4(p))zx.xv(p);}wi(zx,qw,Z Ku.96,Zt+Ku.065)Jb zx.qr<k6.qr)k6=Ji(zx)X k6.qr>B)j5(k6,qw,7,1+Y7(5),1e10,Ku.96);}}ql(k6);{S uk=0;Vz)uk+=hi[i]-lo[i];xg.jv=uk>.26*N*N&&hk<2*N;Y uc=N>=150&&uk>.22*N*N&&hk<3*N?.91:.82;eg(k6,qw,Ku(N<50?.962:uc),.7);k6=Wc?k6:xx;if(N>=50&&!Wc V6 tm=Zt X Hk)wq.tr(k6,Z Ku.945,tm+Ku.05));uq()I preBF=xy;Ze Band w;w.tv(k6,qw,Ku.98)X Hk&&xy>preBF+Ub&&Zt<Ku.990){k6=xx;wq.tr(k6,Z Ku.992,Zt+Ku.015),Kb,Hk-960));}}}qd s=Wc?k6:xx;dy(s,Ku.994)X!Wc&&Zt<TL){s=xx;dy(s,TL);}}U2&ul=(!Wc&&q4(xx.p)&&zy(xx.p)<=B)?xx.p:k6.p;string buf Uv){buf+=to_string(ul[xh?Wj-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)W5 0;}
