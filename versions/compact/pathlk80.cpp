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
#define Ze static
#define H continue;
#define E const
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define Zl false;
#define X ;if(
#define M unsigned
#define K auto
#define Zp uint64_t
#define I s.p
#define Zr struct
#define Zs elapsed()
#define Zt (size_t
#define J [505]
#define Zv size_t
#define Zw qd&s
#define Zx void
#define O bool
#define Zz u=0;u<N;u++)
#define Z min(
#define Z1 begin()
#define Z2 i=0;i
#define Z3 v=0;v<N;
#define Z4 .size()
#define U ){if(
#define W Q Zl
#define T ){S
#define Z8 Ze inline
#define D Zh<S
#define Ya numeric_limits<Y>::infinity()
#define Yb E Zw,E qu&m
#define Yc Q true;
#define Yd Zw,E qu&m
#define Ye E Zw
#define Yf P k=0;k
#define Yg (S a,S b
#define Yh s.PO
#define Yi s.qx
#define Yj [&](S
#define Yk S a=m.a,b=m.b,c
#define Yl else
#define Ym P Z2
#define R ;S
#define Yo P j=0;j
#define Yp S a
#define Yq s.PP
#define L ;P
#define Ys P k
#define Yt 524287)
#define Yu while(
#define Yv true;
#define Yw break;
#define Yx sizeof(S)
#define Yy a=m.a,b=m.b,c
#define Yz P a=0;a
#define F max(
#define Y1 S u
#define Y2 Yu IN[IP]>='0'&&IN[IP]<='9'
#define Y3 Ze Zx
#define Y4 constexpr S
#define Y5 Y qf,Y qa
#define Y6 r.qe
#define Y7 I[k]
#define Y8 qw.qe
#define C ;}if(
#define Xa )H S
#define Xb }if(
#define Xc __builtin_ctzll
#define Xd empty()
#define V ;Y
#define Xf second
#define Xg int16_t
#define Xh front
#define Xi &65535
#define Xj s.at
#define Xk IN[IP]
#define Xl Yl if(
#define Xm short
#define Xn Ze S
#define Xo clamp(
#define Xp m.c
#define Xq s.qo
#define Xr P Z3 v++
#define Xs Ym<N;i++
#define Xt 131071)
#define Xu s,m)
#define Xv .001
#define Xw Ze Y
#define Xx E Y
#define G m.a
#define Xz qj.qk
#define X0 Yi[v]
#define X1 .002*rv
#define X2 u][v]
#define X3 Zw,qc&w,RNG&r,Y zo,Y5
#define X4 I[i
#define X5 >>17)
#define X6 hi[v]
#define X7 RNG&qw
#define X8 .000002
#define X9 qw.qm()
#define Va qj.qm[u]
#define Vb copy_n
#define Vc Zh<char>
#define Vd Xv+38*Z.01,Xq)
#define Ve qr+=m.dC;s.Gi+=m.ur
#define Vf lo[v]
#define Vg x=I[a],y=I
#define Vh L a=0;a<N;
#define Vi first
#define Vj T u
#define Vk (IN[IP++]-'0')
#define Vl s.qr
#define Vm ql(s);
#define Vn s.Ei+=m.us;s.kv();
#define Vo qz.z8
#define Vp Zw,qc&w
#define Vq Yh[b]-Yh[a]
#define Vr fill_n
#define Vs __builtin_ctz
#define Vt Ye,RNG
#define Vu Yq[b]-Yq[a]
#define Vv (S)
#define Vw E S
#define Vx )H Y
#define Vy Xp+1
#define Vz qf,qa
#define V0 P Z3++v
#define V1 I.data()
#define V2 Yj i,S j
#define V3 Ym<N;++i
#define V4 resize
#define V5 swap
#define V6 ;}S
#define V7 m.b
#define V8 m.x0
#define V9 >>19)
#define Ua 1e-12
#define Ub Z8 O
#define Uc )E{Q
#define Ud Ys=a;k<b;k++
#define Ue k+1]
#define Uf x2(s,m,1,qf)
#define Ug memcpy(
#define Uh hi[u]
#define Ui nth_element
#define Uj >>32)
#define Uk ){Y
#define Ul assign(N
#define Um qc::qs
#define Un jy[v]
#define Uo S v){Q
#define Up i][j]
#define Uq 1ULL<<
#define Ur memmove(p
#define Us r.qm()
#define Ut v:xz[u]
#define Uu ;Yf<N;k++
#define Uv m.dC
#define Uw end()
#define Ux ;}Yl
#define Uy a,b)
#define Uz E D>
#define U0 )if(
#define U1 Yi[u]
#define U2 a<0||b
#define U3 )H if(
#define U4 P u:zz[v]
#define U5 uu[Y6(xt)]
#define U6 end
#define U7 S((
#define U8 lo[u]
#define U9 hh[v]
#define Wa u,v)
#define Wb x3.p.Xd
#define Wc ]X v<0)W
#define Wd Ym<x.n;i++
#define We yp[v][Y6(Z nr[v]
#define Wf I[g-1],v=I[g]R
#define Wg qw.nh()
#define Wh P v
#define Wi T v
#define Wj ++T
#define Wk N-1
#define Wl 0;Y
#define Wm Yg){Q
#define Wn s,qw,m
#define Wo s.zt(G,Xp);
#define Wp 1./F 1.,vm+s.hg)
#define Wq x=I[p1],y=I[p2
#define Wr Ze D
#define Ws Ze O
#define Wt P Zz
#define Wu ;}Zx
#define Wv ){K
#define Ww Xv*Xq
#define Wx E Zj hl=0x1FFFFu;m.ur=U7 n1&hl
#define Wy back
#define Wz m.ur
#define W0 m.us
#define W1 =Vv zs()
#define W2 Xr)if(y8[v]
#define W3 y==x||y==x+1)W
#define W4 Vz,ze-1)){v2.tk
#define W5 ;Q
#define W6 ){Q
#define W7 (Zj)
#define W8 Zk v)
#define W9 X4-1]
#define Qa )X
#define Qb S k
#define Qc Y qh
#define Qd J J
#define Qe >>16
#define Qf W S
#define Qg ~0ULL
#define Qh template<class
#define Qi I.Z1
#define Qj zb&&qg
#define Qk j4.q9
#define Ql p[k]
#define Qm L Z3++v
#define Qn N;++k
#define Qo pair<S,S
#define Qp b=0;b
#define Qq xs[1].vj
#define Qr T p1=G,p2=Xp
#define Qs sv(Uy*Xq-X1(Uy
#define Qt T Yy=m.j,d=Vy
#define Qu ;W0=U7 n1 X5+(n2 X5+(n3 X5
#define Qw W0+=U7 t X5+(z X5)-U7 l X5
#define Qx ==0
#define Qy =0;P
#define Qz [i])
#define Q0 w.q7(m)
#define Q1 F 0.,yt.z4-wz)-vu-1.e-12
#define Q2 4095
#define Q3 (Y
#define Q4 ;K
#define Q5 qu&m
#define Q6 1;if
#define Q7 X!w.q9)Vm Yc
#define Q8 v=0;Y2)v=v*10
#define Q9 Zi Zv Z2<q Z4;i++)for(K
#define Ja Z8 Y
#define Jb push(
#define Jc ;copy
#define Jd std::move
#define Je i+1
#define Jf S(jy Qz,Xg(lo Qz,Xg(hi Qz
#define Jg qb[X2
#define Jh kk.jq(s)
#define Ji p+x,Yx*y)
#define Jj ;Zj e=qb[x][y
#define Jk -U7 o1 X5+(o2 X5+(o3 X5
#define Jl V7-G,y=Vy-V7,t J X x
#define Jm qu m X!xx(Wn)Vx d=x2(s
#define Jn X t>qh)Yw Y q0=(t-zf)
#define Jo sizeof
#define Jp reverse
#define Jq F 0
#define Jr qu m
#define Js }CW Y3
#define Jt 0;if
#define Ju };Zr
#define Jv Z 1.,
#define Jw jb[u]
#define Jx G=a;V7
#define Jy kk.wu(s
#define Jz []Vv{W
#define J0 w.zk(s
#define J1 Zi Zv Z2<Zt)N*N;i++)SR
#define J2 0x9e3779b97f4a7c15ULL
#define J3 -Yh
#define J4 J={}
#define J5 SR[Zt)a*N+b]
#define J6 Yb T Yy=Xp,gk=b-a,gl
#define J7 Wz+=U7 t&Xt+(z&Xt)-U7
#define J8 jc>=0?jc:v0[X9&Q2]/zo
#define J9 size
#define Ka __builtin_popcountll
#define Kb begin
#define Kc -Yq
#define Kd Ze Y4
#define Ke Zh<Y
#define Kf I[c
#define Kg Ye,X7
#define Kh Yt-S
#define Ki V9-S
#define Kj qf*q2
#define Kk jy[u]
#define Kl 1]:N
#define Km P t=0;t
#define Kn xs[0].vj
#define Ko w[Zt)a*n
#define Kp wn+(b-a)
#define Kq X8*v.e+v.n9
#define Kr w=0;w<hf;w++
#define Ks u=0;u<N;++u
#define Kt t,Yx*x)Ux{Ug t,Ji;Ur
#define Ku 56&15)<yl&&na)u=j3[(
#define Kv ;Wo s.Ve;Vn w.jo(s,m
#define Kw }Q
#define Kx &&Zs
#define Ky X4]
#define Kz TL*
#define K0 ;k++)
#define K1 zi,v)
#define K2 &&Xz>=4
#define K3 [t-1]
#define K4 (zg&8191)Qx
#define K5 Zh<pair<string,D>>
#define K6 pc[x]+vp[y]
#define K7 ++vb){V3 Uk qi=-1e6
#define K8 Q3)Gi*Xv;hb=Q3)Ei*Xv
#define K9 U7 o1&hl)+(o2&hl)+(o3
#define Ha {Ug t,p,Yx*x);Ur,Ji
#define Hb W V8=2;Jx=b;Xp=d-1
#define Hc ;J7 l&Xt+(h&Xt);Qw+
#define Hd __builtin_popcount
#define He Z N
#define Hf e.to
#define Hg 0;S
#define Hh 1)L
#define Hi I[a
#define Hj b-1
#define Hk I[j
#define Hl i,j
#define Hm w.qt
#define Hn ww.n
#define Ho qw.s
#define Hp kl.Zk{
#define Hq Y6(2)
#define Hr array<ll,3
#define Hs &&!(zg&
#define Ht (k<64?a:b)
#define Hu Xu X x2(s,m,1)>Ua
#define Hv Wm(U2<0)?.0:Q3)(J5
#define Hw i=Wk;i>=0;i--Vj=wb
#define Hx Vl+Uv,s.Gi+Wz,s.Ei
#define Hy ua[u][Y6(32)]Xi;if
#define Hz g[q[i]]U0 e.fd>Ua&&
#define H0 Ug p+y,Kt+y,p,Yx*x
#define H1 [i]-pc[j]:q1[Up-vp
#define H2 ;Zj l=sr(x,v),h=sr
#define H3 V1+G,x=Jl<y)Ha;H0)
#define H4 ,z=sr(y,v)Hc(h X5)
#define H5 ((v>=B0)-(u>=B0)))
#define H6 ve(B0-1,B0);v3(a-1
#define H7 s);xo();fz(qg);z5(
Zr RNG{Zp s;explicit RNG(Zp x):s(x?x:88172645463325252ULL){}Zp qm(){s^=s<<13;s^=s>>7;s^=s<<17;Q s;}Y nh(W6(qm()>>11)*(1./9007199254740992.)V6 qe(S n W6 Vv(((qm()Uj*(Zp)W7 n)Uj;}};Ze E char*envs(E char*k,E char*d){E char*v=getenv(k)W5 v?v:d;}Ze Vc IN;Ze Zv IP=0;Y3 ni(){IN.V4(1<<22);Zv xa=0 Zi;;U xa==IN Z4)IN.V4(IN Z4*2);Zv r=fread(IN.data()+xa,1,IN Z4-xa,stdin)X r==0)Yw xa+=r;}IN.V4(xa);IN.Zk 0);}Y3 w9(){Yu Xk&&(Xk==' '||Xk=='\n'||Xk=='\r'||Xk=='\t'||Xk=='\v'||Xk=='\f'))IP++;}Ze ll zs(){w9();ll Q8+Vk;Q v;}Ze Zj ux(){w9();Zj Q8+W7 Vk;v*=1000;if(Xk=='.'){IP++;Zj zp=100;Y2){v+=zp*W7 Vk;zp/=10;}Kw v;}Xw fg(){w9()V Q8+Vk X Xk=='.'){IP++V f=.1;Y2){v+=Vk*f;f*=.1;}Kw v;}Xn N;Ze ll L0,B;Ze Ke>Qv;Ze Zh<ll>hh,jy,t3;Ze Zh<Zj>SR;Ze Zh<D>>xz,zz;Wr>lo,hi;Xw vm,h3;Z8 Zj sr Wm(U2<0)?0u:J5;}Ja sv Hv&0x1FFFFu)*Xv;}Ja rv Hv X5*Xv;}Ja ma(Y hg W6 h3==0?.0:log(F vm+hg,Ua));}Xw q2=1.;Ja uy(Y hg,Y qo,Y dG U h3==0)Q.0;if(qo>1.||vm+hg+dG<1.)Q ma(hg+dG)-ma(hg)V x=dG*qo;if(x>=.05||x<=-.05)Q ma(hg+dG)-ma(hg)W5 x*(1.-x*(.5-x*(1./3.-x*.25)));}Ja mb(Y z Uk zc=z>-20.?z:-20.;zc=zc<.0?zc:.0;int32_t kt=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Ug&r,&kt,Jo r)V v=z>-20.?Q3)r:.0;Q z>=.0?1.:v;}Ws x9;Ze ll ph;Ze ll z2(Uz&p){ll y9=0,c=ph;P a:p){c+=jy[a]*y9;y9+=hh[a];Kw c;}Y3 m3(Uz&p,ll&Gi,ll&Ei){Gi=Ei=0;Yf+1<N K0{Zj v=SR[Zt)Ql*N+p[Ue];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y3 gb(Uz&p,Y&hg,Y&hb){ll Gi,Ei;m3(p,Gi,Ei);hg=K8;}Xw mc(Uz&p Uk hg,hb;gb(p,hg,hb)W5 ma(hg)-Q3)z2(p)/Q3)B-.002*hb;}Ws q5(Uz&p U(S)p Z4!=N)W D>qx(N,-1)Uu U Ql<0||Ql>=N||qx[Ql]!=-1)W qx[Ql]=k;}Wt{if(qx[u]<U8||qx[u]>Uh)W P Ut U0 qx[u]>=qx[v])W}Yc}Zr Data{S o,p;Xg e,l;};Ze Data fh J;Wr>wb;Xn pj=0;Ze Zh<Zp>pk,pb;Ub fi Wm(pk[Zt)a*pj+(b>>6)]>>(b&63))&1ULL;}Ub fj Yg){E Zp*da=&pb[Zt)a*pj],*ab=&pk[Zt)b*pj]L w=0;w<pj;++w)if(da[w]&ab[w])Yc W}Ub pl Wm a!=b&&!fi(Uy&&F lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!fj(Uy;Js vn(){D>pn(N,0)L Zz P Ut)pn[v]++;wb.clear();D>st;Wt if(!pn[u])st.Zk u);Yu!st.Xd Vj=st.Wy();st.pop_back();wb.Zk u)L Ut U0--pn[v]Qx)st.W8 V6 hf=(N+63)/64;pj=hf;Zh<Zp>fk(Zt)N*hf,0),e7(Zt)N*hf,0)L Hw[i]L Ut){fk[Zt)u*hf+v/64]|=Uq(v%64)L Kr)fk[Zt)u*hf+w]|=fk[Zt)v*hf+w];}}Xs Wi=wb[i]L u:zz[v]){e7[Zt)v*hf+u/64]|=Uq(u%64)L Kr)e7[Zt)v*hf+w]|=e7[Zt)u*hf+w];}}pk=e7;pb=fk;K m4=[&](E Zh<Zp>&bs,Y1){D>uq;P Kr){Zp x=bs[Zt)u*hf+w];Yu x T b=Xc(x);uq.Zk w*64+b);x&=x-1;}Kw uq;}L round=0;round<4;round++){O k6=Zl P Hw[i];D>d=m4(fk,u)X d.Xd)H D>hs;Wh:d)hs.Zk X6);sort(hs.Z1,hs.Uw)R qi=Uh Zi Zv k=0;k<hs Z4 K0 qi=Z qi,hs[k]-Vv(k+1)Qa qi<Uh){Uh=qi;k6=Yv}}Xs Wi=wb[i];D>a=m4(e7,v)X a.Xd)H D>ls;P u:a)ls.Zk U8);sort(ls.rbegin(),ls.rend())R qi=Vf Zi Zv k=0;k<ls Z4 K0 qi=F qi,ls[k]+Vv(k+1)Qa qi>Vf){Vf=qi;k6=Yv}Xb!k6)Yw}}Ws nj(E Vc&pr,S zf,D>*uq=nullptr){D>pn(N,0)L Zz if(!pr[u])P Ut)pn[v]++;Zh<D>>md(N+1);priority_queue<Qo>,Zh<Qo>>,greater<Qo>>>wc;K m5=Yj v,Qb U Vf<=k)wc.Jb{X6,v});Yl md[Vf].W8;}L Zz if(!pr[u]&&pn[u]Qx)m5(u,zf)L k=zf;k<N K0{Wh:md[k])wc.Jb{X6,v});md[k].clear(Qa wc.Xd)W K[h,v]=wc.top();wc.pop(Qa h<k)W if(uq)uq->W8 L w:xz[v]U0--pn[w]Qx)m5(w,k+1);}Yc}Qh fl,class gc>Wr>k7(fl ps,gc gd){D>pt(N),e3(N),ja;Vc pr(N)Qm){pt[v]=zz[v]Z4;++e3[X6];}Yf<Qn T qk=0,ch=k Zi;ch<N;++ch){qk+=e3[ch]X qk>=ch-k+1)Yw}S qi=-1,zi=k?ja.Wy():-1;Y qv=-Ya Qm U pr[v]||pt[v]||Vf>k||X6>ch||X6<k Vx x=ps(K1 X x>qv){qi=v;qv=x;}Xb qi<0)Q{};ja.Zk qi);pr[qi]=1;--e3[hi[qi]]L v:xz[qi])--pt[v];gd(qi);Kw ja;}Wr>ku(E function
<Y(S,S)>&ps W6 k7(ps,[]Vv{});}Wr>jh(Uz&nk){D>jz(N)Uu)jz[nk[k]]=k;Q ku(Yj,Uo-Q3)jz[v];});}Xw pw=1.;Ja fm Wm sv(Uy-.002*pw*rv(Uy;}Xw zr(Uo U9==0?1e18:Q3)Un/Q3)U9;}Zr cj{Zr hb{S to;Y fd;S yh;};Zh<Zh<hb>>g;D>nd,it;explicit cj(S n):g(n),nd(n),it(n){}Zx k5 Yg,Y c){g[a].Zk{b,c,Vv g[b]Z4});g[b].Zk{a,0,Vv g[a]Z4-1});}O bfs(S s,S t){fill(nd.Z1,nd.Uw,-1);nd[s]=0;D>q{s}Q9&e:Hz nd[Hf]<0){nd[Hf]=nd[q[i]]+1;q.Zk Hf);Kw nd[t]>=0;}Y e8(S v,S t,Y f U v==t)Q f;P&i=it[v];i<Vv g[v]Z4;i++){hb&e=g[v][i]X e.fd>Ua&&nd[Hf]==nd[v]+1 Uk d=e8(Hf,t,Z f,e.fd)Qa d>Ua){e.fd-=d;g[Hf][e.yh].fd+=d;Q d;}}Kw 0;}Y v7(S s,S t Uk f=0;Yu bfs(s,t)){fill(it.Z1,it.Uw,0);Yu Y d=e8(s,t,1e300))f+=d;Kw f;}Vc me(S s){Vc pz(g Z4,0);D>q{s};pz[s]=1 Q9&e:Hz!pz[Hf]){pz[Hf]=1;q.Zk Hf);Kw pz;}};Wr>vz(E Vc&m6){D>zj(N,0)L Z3 v++U0 m6[v])U4 U0 m6[u])zj[v]++;priority_queue<pair<Y,S>>pq;Xr)if(m6[v]&&!zj[v])pq.Jb{zr(v),-v});D>uq;Yu!pq.Xd Wi=-pq.top().Xf;pq.pop();uq.W8 L w:xz[v]U0 m6[w]&&--zj[w]Qx)pq.Jb{zr(w),-w});Kw uq;}CW Wr>wd(Qc){Vc y8(N,1)R k8=N;D>uq;Yu k8>0 Kx<qh){D>m7;W2){O ok=Yv U4 U0 y8[u]){ok=Zl Yw}if(ok)m7.W8 V6 we=-1;Wh:m7)if(U9==0){we=v;Yw}if(we>=0){uq.Zk we);y8[we]=0;k8--;H}S m8=m7[0]L v:m7)if(zr(v)>zr(m8))m8=v;Vc A(N,0);A[m8]=1;Y vo=zr(m8),zp=1;W2)zp+=Un+vo*U9 L e9=0;e9<40;e9 Wj s=N,t=N+1;cj d(N+2)V qx=0;W2 Uk w=Un-vo*U9 X w>0){d.k5(s,v,w);qx+=w;}Xl w<0)d.k5(v,t,-w)L u:zz[v]U0 y8[u])d.k5(v,u,1e300);}Y f=d.v7(s,t)X qx-f<=1e-9*zp)Yw Vc q6=d.me(s),hk(N,0)V sp=0,so=Hg gf=0;W2&&q6[v]){hk[v]=1;sp+=Un;so+=U9;gf++C!gf||so<=0)Yw Y nl=sp/so;if(nl<=vo*(1+Ua))Yw vo=nl;A=hk;}D>part=vz(A)L v:part){uq.W8;y8[v]=0;k8--;}Xb k8>0)Wh:vz(y8))uq.W8 W5 uq;Js mf(K5>&kl,X7,Qc){Zh<ll>m9(N*N),ta(N)L Ks)V0){ll uz=F 0LL,U9*Kk-hh[u]*Un);m9[u*N+v]=uz;ta[v]+=uz;}Xx gg[]={1,4,.3,12,2,.75,.1,30,1.5,6,.5,1000}Zi Y qf:gg U Zs>qh)Yw K ji=ta;K qv=Yj zi,Uo fm(K1/pw-qf*Y(ji[v])/B+.04*Wg/N;}Q4 gh=Yj u){V0)ji[v]-=m9[u*N+v];}Q4 ja=k7(qv,gh)X q5(ja))Hp"joint",Jd(ja)});}}Wr>mg(E Ke>&w,S n,Y sign){Xx INF=Ya;Ke>u(n+1,0),v(n+1,0),mh(n+1);D>p(n+1,0),t4(n+1,0);Vc fn(n+Hh i=1;i<=n;i++){p[0]=i;S j0=0;fill(mh.Z1,mh.Uw,INF);fill(fn.Z1,fn.Uw,0);do{fn[j0]=1;S i0=p[j0],j1=Wl zk=INF;Xx*km=&w[Zt)(i0-1)*n]L j=1;j<=n;j++U0!fn[j]Uk k9=sign*km[j-1]-u[i0]-v[j]X k9<mh[j]){mh[j]=k9;t4[j]=j0 C mh[j]<zk){zk=mh[j];j1=j;}}Yo<=n;j++U0 fn[j]){u[p[j]]+=zk;v[j]-=zk Ux mh[j]-=zk;j0=j1;}Yu p[j0]!=0);do{S j1=t4[j0];p[j0]=p[j1];j0=j1;}Yu j0);Kw p;}CW Wr>p3(Y&jj T n=N+1;Xx gi=-1e7;Ke>w(Zt)n*n,gi)Vh a++)P Qp<N;b++U!pl(Uy)H Ko+b]=fm(Uy;}Xr U Vf==0)w[Zt)N*n+v]=Jt(X6==Wk)w[Zt)v*n+N]=0;}K p=mg(w,n,-1);D>fo(n)L j=1;j<=n;j++)fo[p[j]-1]=j-1;jj=0;Yz<n;a++)jj+=Ko+fo[a]];D>gj(n,-1)Q4 ck=[&](){fill(gj.Z1,gj.Uw,-1)R c Qy s=0;s<n;s++U0 gj[s]<0 T x=s;Yu gj[x]<0){gj[x]=c;x=fo[x];}c++;Kw c;}R ra=ck();Yu ra>1 Uk qi=-Ya R ba=-1,bb=-1;Yz<n;a++Uk wa=Ko+fo[a]]L b=a+1;b<n;b++U0 gj[a]!=gj[b]Uk g=Ko+fo[b]]+w[Zt)b*n+fo[a]]-wa-w[Zt)b*n+fo[b]]X g>qi){qi=g;ba=a;bb=b;}}}V5(fo[ba],fo[bb]);ra=ck();}D>t5;P x=fo[N];x!=N;x=fo[x])t5.Zk x)W5 t5;}HX Zr qd{D>p,qx;Zh<ll>PO,PP;ll qr=0,Gi=0,Ei=Wl hg=0,hb=0,qo=1.;Zx kv(){hg=K8;qo=(vm+hg>=1.)?(1./(vm+hg)):2. Wu jk(Uz&perm){p=perm;qx.Ul,0);PO.Ul+1,0);PP.Ul+1,0);zt(0,Wk);qr=z2(p);m3(p,Gi,Ei);kv()Wu zt(Yp,S c){Ys=a;k<=c K0{qx[Ql]=k;PO[Ue=PO[k]+hh[Ql];PP[Ue=PP[k]+jy[Ql];}}Y h8(Uc ma(hg)-Q3)qr*q2-.002*hb V6 at(Qb Uc(k<0||k>=N)?-1:Ql;}Ju qu{S x0=0,a=0,b=0,c=0,ur=0,us=0,j=0;ll dC=0;};Z8
Zx xn(Ye,Q5 T Yy=Xp;S pa=Xj(a-1),x1=Hi],xb=I[Hj],y1=I[b],yc=Kf],nc=Xj(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wx)+(n2&hl)+(n3&hl))-K9&hl))Qu)Jk);ll OA=Vq,PA=Vu,OB=Yh[c+1]J3[b],PB=Yq[c+1]Kc[b];Uv=OB*PA-OA*PB;}Ub qn(J6=c-b+Q6(gk<=gl){Ud)P y:xz[Y7]T q=Yi[y]X q>=b&&q<=c)W}}Yl{Ys=b;k<=c K0 P x:zz[Y7]T q=Yi[x]X q>=a&&q<b)W}}Yc}Ub ut(J6=c-b+1;Ud)if(k+gl>hi[Y7])W Ys=b;k<=c;k++U0 k-gk<lo[Y7])W Q qn(Xu;}Z8 Zx mi(Yd T*p=H3;Ug p,t,Yx*y);}Wo}Z8 Zx u0(Ye,Q5 Qr;S Wq],a=Xj(p1-1),b=I[p1+1],c=I[p2-1],d=Xj(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wx)+(n2&hl)+(n3&hl)+(n4&hl))-K9&hl)+(o4&hl))Qu+(n4 X5)Jk+(o4 X5);ll OM=Yh[p2]J3[p1+1],PM=Yq[p2]Kc[p1+1];Uv=(hh[y]-hh[x])*PM+hh[y]*jy[x]+OM*jy[x]-hh[x]*jy[y]-OM*jy[y];}Ub j2(Yb Qr,Wq]L z:xz[x]T q=Yi[z]X q>p1&&q<=p2)W}P z:zz[y]T q=Yi[z]X q>=p1&&q<p2)W}Yc}Ub va(Yb Qr,Wq]X hi[x]<p2||lo[y]>p1)W Q j2(Xu;}Z8 Zx t6(Yd){V5(I[G],I[Xp]);Wo}Z8 S wf(X7 U N<=1)Q 1;Zp r=X9;Zj hi32=W7(r Uj,lo32=W7 r;S lim=(lo32<3435973837u)?Z Wk,12):(Wk)W5 1+Vv(((Zp)hi32*W7 lim)Uj;}Ze Zh<D>>zh;Wr>p4,jb;Xw pc J,vp J,q1 Qd,kn,mj,p5;Xn ze;Xw cl Qd,rb;Ze ll gm Qd;Xn gn J,fp J;Y3 mk(){Wt{S l=0,n=0;ll a J;Xr)if(u!=v U fi(Wa||X6<=U8)++l;Xl!fi(v,u)&&Vf<Uh)a[n++]=U9*Kk-hh[u]*Un;}sort(a,a+n);ll*p=gm[u];p[l]=0;Yf<n;++k)p[l+Ue=p[l+k]+a[k]R x=gn[u]=F l,U8),y=fp[u]=Z l+n,Uh);ll kw=*min_element(p+x,p+y+Hh k=x;k<=y K0 Ql-=kw;}Wt Xr T l=F gn[u],gn[v]-1),r=Z fp[u],fp[v]-1)X l>r){cl[X2=1e5;H}K f=Yj k W6 gm[u][k]+gm[v][Ue;};Yu l<r T m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yl r=m;}cl[X2=q2*f(l);}}Y3 kx(Y t){kn=.72;mj=.55;p5=.48;ze=4;P Ks)V0)q1[X2=pl(Wa?sv(Wa*t-X1(Wa-rb*cl[X2:-1e9;P vb=0;vb<ze;K7,Xf=qi;Yo<N;++j Uk q=vb%2?q1[j]H1[j]X q>qi)Xf=qi,qi=q;Xl q>Xf)Xf=q C qi<-10)qi=Jt(Xf<-10)Xf=qi;Y&x=vb%2?vp[i]:pc[i];x=.55*x+.45*(mj*Xf+(1-mj)*qi);}}}Y3 vc(Ye){P vb=0;vb<2;K7;Yo<N;++j U Yi[vb%2?i:j]==1+Yi[vb%2?j:i]Vx q=vb%2?q1[j]H1[j];qi=F q,qi)C qi<-10 Vx&x=vb%2?vp[i]:pc[i];x=(x+qi)*.5;}}}Y3 xo(){zh.Ul,{})Vh++a Wv&km=zh[a]L Qp<N;++b)if(pl(Uy)km.Zk b)R qk=Z 24,S(km Z4));partial_sort(km.Z1,km.Z1+qk,km.Uw,Yj x,S y W6 q1[a][x]-kn*vp[x]>q1[a][y]-kn*vp[y];});km.V4(qk);}p4.assign(Zt)N*24,0);jb.Ul,0)Vh++a){jb[a]=Vv zh[a]Z4 Jc(zh[a].Z1,zh[a].Uw,p4.Z1+Zt)a*24);}}Zr wg{S qm J[16];M char wh J[16][16],xw J[16];Zx u1(){Xs)Yo<qk;j Wj n=0;Yf<qk;k++U0 qm[i][k]>=0&&qm[i][k]!=qm[Up)wh[Up[n++]=k;xw[Up=n;}}S wi(S i,S j,M wj T n=xw[Up;Q n?wh[Up[(wj*n)>>8]:j V6 qk=0,jl=0;Zx go(Ye){V3)qm[Ky][jl]=Xj(Je);jl=(jl+1)&15;qk=Z qk+1,16);u1();}};Ze wg qj;Xn zq J,zu J;Xn wk J,j3 J,na;Xn rc,yl;Xw rd,ko;Y3 vq(Kg U N<4)Q;Xw ev J,fr J;Ym+1<N;++i T a=Ky,b=X4+1];ev[i]=Qs R ft=0;Yo<Xz;j++)ft+=qj.qm[a][j]==b;wk[a]=ft;ev[i]+=rd*(Xv+40*Xq)*ft/16.;fr[i]=ev[i];}na=0;wk[I.Wy()]=0;Yo<N;j++U0 wk[j]<rc)j3[na++]=j;S re=((Wk)*58)/100;Ui(fr,fr+re,fr+(Wk))V thr=fr[re]R zf=0;V3 U Je==N||ev[i]<thr||i-zf+1>=16||!Y8(16)){Ys=zf;k<=i;++k){zq[Y7]=i-k+1;zu[Y7]=k-zf+1;}zf=Je;}}}Xn uu J,xt=0;Xw tb J;Y3 p6(Ye){Ze pair<Y,S>z4 J;S n=0;Yf+1<Qn T a=Y7,b=I[Ue V v=Qs;z4[n++]={v-F v,tb[a])-p5*vp[b],a};}xt=F 1,Z n,N/10));Ui(z4,z4+xt-1,z4+n);Ym<xt;++i)uu[i]=z4[i].Xf;}Ws xx(Kg,Q5,M qg=0){Zp r0=X9;Zj b0=W7(r0 Uj,b1=W7 r0;if(N>=5&&b0<(qg?3650722201u:2018634629u)T x=Vv(((Zp)b1*W7 N)Uj,y;{Vw xb=Yi[uu[((b1 Qe)*W7 xt)Qe]],msk=-Vv((xt!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk
)|(x&~msk);}Vw px=I[x];E Zj cs=Z qg?qg:24u,W7 jb[px]);Zp r1=X9 R ym=Jt(qg K2&&(r1 Uj<1073741824u Wi=qj.qm[px][Y8(Xz)Wc y=X0;}Xl!cs||W7(r1 Uj<687194767u)y=Vv(((Zp)W7 r1*W7 N)Uj;Yl{Zj k1=1u+W7(((Zp)W7 r1*cs)Uj R td=p4[Zt)px*24+Y8(Vv k1)];y=Yi[td&0xFFFF];ym=td Qe C W3 Zp r2=X9 R glim=(qg||W7(r2 Uj<2576980378u)?Z 6,N):N;S vl=1+Vv(((Zp)W7 r2*W7 glim)Uj;E O lt=x<y;O sd=(r2&1ULL)!=Jt(ym&&((r2>>40)&3ULL))sd=(ym==2)X qg&&((r2>>42)&7ULL)<3ULL T clen=sd?zq[I[y]]:zu[px];vl=clen V6 a1=sd?x+1:Jq,x-vl+1),b1p=sd?y:x+1,c1=sd?Z Wk,y+vl-1):y-1;S b2=sd?Z x,y+vl):F y+1,x-vl+1);V8=0;G=lt?a1:y;V7=lt?b1p:b2;Xp=lt?c1:x;xn(Xu;Yc}if(N>=3&&b1<1073741824u T p1=Y8(N),d=1+wf(qw),p2=p1+d;if(p2>=N)W V8=1;G=p1;Xp=p2;V7=-1;u0(Xu;Yc}Zj rl=W7(X9 Uj R xa=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)xa=4+Y8(5)R d=wf(qw),i=Y8(N);E O fw=(X9&1ULL)!=0;V8=0;G=fw?i:i-d;V7=fw?i+xa:i;Xp=fw?i+xa+d-1:i+xa-Q6(G<0||V7<=G||Xp<V7||Xp>=N)W xn(Xu;Yc}Ub four(Kg,Q5,S qp,S wl){Zp r=X9 R x=Y8(N),y X(r&7)<2&&xt)x=Yi[uu[Y8(xt)]]R u=I[x]X(r&24)&&Jw)y=Yi[p4[24*u+Y8(1+Y8(Z 12,Jw)))]Xi];Xl(r&32)K2 Wi=Va[Y8(Xz)Wc y=X0 Ux y=Y8(N)X W3 Yp=Z x+1,y),c=F x+1,y)R p=1+Y8(qp),q=1+Y8(qp)X(r&192)Qx)p=zq[I[y]],q=zu[u]X((r>>12)&15)<(M)wl)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Ux b=a+p,d=c+q;if(U2>=c||d>N)Hb;m.j=c;K cm=V2 T x=Xj(i-1),y=Xj(j-1),v=Xj(i),w=Xj(j)H2(y,w),t=sr(x,w)H4;};cm(a,c);cm(b,d);Uv=(Yh[d]J3[b])*(Yq[c]Kc[a])-(Yq[d]Kc[b])*(Yh[c]J3[a]);Yc}Ub wm(Yb Qt;Ud)Wh:xz[Y7]U0 X0>=b&&X0<d)W Ys=c;k<d K0 Wh:zz[Y7]U0 X0>=b&&X0<c)W Yc}Ub fu(Yb Qt;Ud)if(k+d-b>hi[Y7])W Ys=c;k<d;k++U0 k+a-c<lo[Y7])Qf v8=d-c-(b-a)X v8)Ys=b;k<c;k++U0 k+v8<lo[Y7]||k+v8>hi[Y7])W Q wm(Xu;}Y3 t7(Yd Qt;S wn J;K p=V1 Jc(p+a,p+b,wn)Jc(p+c,p+d,Kp);Ur+a+(d-c),p+b,(c-b)*Yx)Jc(wn,Kp,p+d-(b-a))Jc(Kp,Kp+(d-c),p+a);s.zt(a,d-1);}Ub jm(Yb W6 V8==2?fu(Xu:V8==0?ut(Xu:va(Xu;}Z8 Zx xh(Yd U V8==2)t7(Xu;Xl V8==0)mi(Xu;Yl t6(Xu;s.Ve;Vn}Ja x2(Yb,S u2,Y qf=1. U u2==0)Q-Q3)Uv*q2;Xx v=uy(s.hg,Xq,Q3)Wz*Xv)-qf*Q3)Uv*q2-Q3)W0*2e-6;Q(Vl+Uv>B&&Uv>0)?-Ya:v;}Xw p7(Kg,S u2 Uk ml=Hg gf Qy it=0;it<4000&&gf<600;it++){Jm,m,u2)X d<0&&isfinite(d)){ml+=-d;gf++;}Kw gf?(ml/gf)/.9:1e-6;}Ze qd x3;Xw x4=-Ya;Y3 ql(Ye U Vl>B)Q;Y f=s.h8(Qa f>x4){x4=f;x3=s;}}Y3 wo(Zw,X7,Qc){qd p8=s;Y T0=p7(s,qw,0),h5=T0,zo=1./h5,zf=Zs Zi long it=0;Vl>B;it++U(it&255)Qx Uk t=Zs Jn/F 1e-9,qh-zf);h5=T0*pow(1e-4,q0);zo=1./h5;}Jm,m,0)X d<0&&Wg>=mb(d*zo)U3!jm(Xu)H xh(Xu X Vl<p8.qr)p8=s;}s=Jd(p8);}Zr qc{Kd qy=1000000;O zv=Zl S q9=0,qt J4,hj J,zl J;alignas(32)Xg rf[528]{},rg[528]{},q1[528]{};Zx gp(Ye){Yf<Qn T&w=zl[Y7];w=Xo w+(hj[k]?2:-1),4,20);}jk(s);Yf<Qn)qt[Ue=qt[k]+hj[k];q9=qt[N];}Xn qs(S v,Qb W6 F{0,Vf-k,k-X6})Wu pd(Ye,Qb Wi=Y7;rf[k]=Vf-k;rg[k]=k-X6;q1[k]=zl[v];hj[k]=q1[k]*qs(v,k)Wu jk(Ye){Yf<Qn)pd(s,k)V6 q7(E Q5 Uc q9?qt[Vy]-qt[G]:0;}using h6=Xm __attribute__((__vector_size__(16)));Qh mo>O fe(S kj,S to,S sh,S&zd,mo&x5)E{if(kj>to)Yc S i=kj;Ze E h6 id={0,1,2,3,4,5,6,7};h6 ml{},we{}Q4 gq=[](E Xg*p){h6 v;Ug&v,p,Jo v)W5 v;}Zi;i<=to;i+=8){h6 x=gq(rf+i)-Xm(sh),y=gq(rg+i)+Xm(sh);h6 d=x>y?x:y;d=d>we?d:we;if(i+7>to)d&=id<=Xm(to-i);h6 ky=d>Xm(8)X __builtin_memcmp(&ky,&we,Jo ky))W ml+=d*gq(q1+i);}zd+=ml[0]+ml[1]+ml[2]+ml[3]+ml[4]+ml[5]+ml[6]+ml[7]W5!x5(zd);}Qh mo>S zk(Yb,S jv,mo x5)E{if(zv)Q 0;E Yk=Xp;if(V8==2 T j=m.j,d=c+1,z=-jv X!fe(a,Hj,d-b,z,x5)||!fe(j,c,a-j,z,x5)||!fe(b,j-1,d-j-b+a,z,x5))Q qy;Q z C V8 T Vg[c],u=qs(x,c),v
=qs(y,a)X F Wa>8)Q qy;Q q1[a]*u+q1[c]*v-hj[a]-hj[c]V6 zd=-jv;if(rg[a]+c-b+1>8||rf[b]+b-a>8)Q qy X!fe(a,Hj,c-b+1,zd,x5)||!fe(b,c,a-b,zd,x5))Q qy;Q zd Wu jo(Yb,S zd U zv)Q;Vw gr=q9;q9+=zd;E Yp=G,c=Xp;if(V8==1){pd(s,a);pd(s,c)Ux Ys=a;k<=c;++k)pd(s,k)X q9){Ys=gr?a:0;k<=(gr?c:Wk);++k)qt[Ue=qt[k]+hj[k]X gr&&zd)Ys=c+2;k<=N K0 qt[k]+=zd;}}};Xw rh;Ze Xx wp=.253,ri=1.29,mp=1.16;Ze Xx drop=2.4;Y3 fv(Ye,Y1 T i=U1,qk=Wl r=1./(Vd)V z4[24],zp=.002+100.*Xq;S*km=p4.data()+24*u;Wh:zh[u]T j=X0,p=Xj(j-1)V wq=sv(Wa*Xq-X1(Wa,lost=sv(p,v)*Xq-X1(p,v)R dv=Um(v,i+(i<j)),du=Um(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yh[j]J3[Je],pm=Yq[j]Kc[Je];dCv=U9*pm-Un*om;dCu=om*Kk-pm*hh[u]Ux{ll om1=Yh[Je]J3[j+1],pm1=Yq[Je]Kc[j+1],om2=Yh[i]J3[j],pm2=Yq[i]Kc[j];dCv=om1*Un-pm1*U9;dCu=hh[u]*pm2-Kk*om2;}Y rj=zp*Z.5,.06*dv)+Xo.65*Y(dCv)*q2,-.5*zp,2.*zp)V rk=zp*Z.5,.06*du)+Xo.65*Y(dCu)*q2,-.5*zp,2.*zp)R td=((rj<=rk?2:1)<<16)|v;Y te=p<0?0:lost-pc[p]V qv=wq-rh*cl[X2-p5*te-(1-p5)*vp[v]*kn-Z rj,rk)-zp*(.25*abs(i-j)/N)X p>=0)qv-=ko*zp*(wk[p]/16.)X v==zh[u].Xh())qv+=.35*zp;Y z=wq*r,reg=z-(vp[v]+pc[u])*r,di=abs(Je-j),rm=r*cl[X2 V pu=dCu*(r*q2),pv=dCv*(r*q2)V p9=Xo Z pu+.1*du,pv+.1*dv),-1.,3.)V j4=.29*Z 8.,.2*Z du,dv))-.74*Jv.2*du)-.54*Jv.2*dv)V j5=1.9*z+3.02*reg-1.16*F 0.,reg)-1.18*te*r-1.37*Jv rm);j5+=j4-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zh[u].Xh());j5-=ri*(p>=0?wk[p]/16.:0.);j5-=mp*(.39*Xo pu,-1.,3.)+.25*Xo pv,-1.,3.)-.24*Xo Z pu,pv),-1.,2.)+.71*p9+.51*Xo p9,0.,2.));qv=(1.-wp)*qv*(r*4.9)+wp*j5-drop*(Je==j)R k=qk++;Yu k&&z4[k-1]<qv){z4[k]=z4[k-1];km[k]=km[k-1];--k;}z4[k]=qv;km[k]=td;}}Xw vd(Ye Uk ml=.0;V0)ml+=abs(Y(U9)*Yq[N]-Y(Un)*Yh[N])*q2;Q Xo.003*N/(ml+.1),.45,4.);}Xn ua J[32],fx[25][32];Ze Zj qb Qd;Y3 fy(Y1,M sh T cs=Z sh,(M)Jw);Ym<32;++i T h=fx[cs][i];ua[u][i]=cs?p4[u*24+h]:u;}}Y3 fz(M sh){Ym<=N;i++)qb[i][N]=qb[N][i]=0;Ys=1;k<=24;++k Uk rn=0,g=Hg j Qy i=1;i<=k;++i)g+=1./i;Ym<k;++i){rn+=g/k;g-=1./(Je);Yu j<32&&(j+.5)<32*rn)fx[k][j++]=i;}}P Ks){fy(u,sh)Qm)Jg=(sr(Wa&Xt+((sr(Wa X5<<19);}}Xn f2=2,GAP=6,f3=3;Ub ro(Kg,Q5){Zp r=X9 R u=U7 Zp(Zj(r))*N)Uj X S(r>>Ku(r Qe Xi)*na)Qe];Xl(r&3)Qx&&xt)u=uu[((r Qe Xi)*xt)Qe]R id=0,x=U1,e=ua[u][(r>>35)&31]R v=e Xi;if(U7 r>>47)&7)<f2 K2){id=((r>>56)*Xz)>>8;v=Va[id]X v<0||Xj(x+1)==v){id=qj.wi(u,id,(r>>4)&255);v=Va[id Wc}e=v V6 y=X0 X W3 O zj=x<y;O q6=((e Qe)&&((r>>40)&3))?O(e X5:O(r>>42&1)R vl=1+U7(r>>50 Xi)*GAP)>>14)X U7 r>>43)&7)<f3)vl=q6?zq[v]:zu[u];{if(q6?(x+S(zj)<Vf-8||x+S(zj)>X6+8):(y-S(zj)<U8-8||y-S(zj)>Uh+8))W Xb!(e Qe)&&f2>S(r>>47&7)K2 T cn=id;vl=Q6(q6){Yu y+vl<N&&qj.qm[I[y+vl-1]][cn]==I[y+vl])++vl Ux{Yu x>=vl&&qj.qm[I[x-vl]][cn]==I[x+1-vl])++vl;}}S z=q6?y+vl:x+1-vl;Yp=G=zj?Z x+1,Jq,z)):y;S b=V7=zj?(q6?y:x+1):Z x,F y+1,z))R c=zj?F y,He,z)):x+1;Xp=c-1;S i=a?Hi-Kl,j=I[Hj],k=Kf-1],A=Hi],hj=I[b],hk=c==N?N:Kf];Zj g=qb[i][hj]+qb[j][hk]+qb[k][A],h=qb[i][A]+qb[j][hj]+qb[k][hk];Wz=S(g&Kh(h&Yt;W0=S(g Ki(h V9;Uv=(Yh[c]J3[b])*(Vu)-(Yq[c]Kc[b])*(Vq);Yc}Xn pe J[6],xc J,np;Xw rp,kg;Ze Xg kp Qd;Z8 S ub(Ye,Yp,S c Vj=Hi-1],v=Kf-1],Vg[c]W5 kp[u][y]+kp[v][x]-kp[u][x]-kp[v][y];}Y3 wr(Ye,Y1 T a=U1+1,n=0,k[6]X a<N)P z=0;z<Jw;z Wj b=Yi[p4[24*u+z]Xi]R d=abs(b-a)X!b||d<2 Xa v=I[Hj],Vg[b]R A=Um(x,b)+Um(y,a)R B=Um(u,Hj)+Um(v,a-1)R g=ub(s,Uy-S(rp*28000*Q3(d)/N+.16*Z 9,Z A,B)))Qa n>=6&&g<=k[5]Xa t=Z n,5);Yu t&&k K3<g)k[t]=k K3,pe[u][t]=pe[u]K3,--t;k[t]=g;pe[u][t]=y;n=Z 6,n+
1);}xc[u]=n;}Ub rq(Vt&r,Q5,S qp,S wl Vj=Y6(N),x=U1+1 X!xc[u]||x>=N)Qf y=Yi[pe[u][Y6(1+Y6(xc[u]))]]X x>y)V5(x,y)X!x||x+1>=y)W Yp=0,b=0,c=0,d=Wl qi=-1e99;Yo<np;j++){Zp w=Us R i=1+U7(w Uj*qp)Uj R k=(w&15)<(M)wl?i:1+U7(w>>8 Xi)*qp)Qe)R A=x-(w&16?i:0),hk=y-(w&16?k:0),B=A+i,hj=hk+k X!A||A<0||B>=hk||hj>=N Xa f=w&16?ub(s,A,hk):ub(s,B,hj);ll qr=(Yh[hj]J3[B])*(Yq[hk]Kc[A])-(Yq[hj]Kc[B])*(Yh[hk]J3[A])V q=f-qr*kg;if(q>qi)qi=q,a=A,b=B,c=hk,d=hj,Uv=qr C!a)Hb;m.j=c;K k5=V2 T x=W9,y=Hk-1],v=Ky,w=Hk]H2(y,w),t=sr(x,w)H4;};k5(a,c);k5(b,d);Yc}Xw v0[4096];Xn f4,f5;Ub fan(Vt&r,Q5,Y zo,Y qf,Y rr,Y&jc){Zp a=Us,b=Us R u=U7 Zp(Zj(a))*N)Uj X S(a>>Ku(a Qe Xi)*na)Qe];Xl!(a&3)&&xt)u=uu[((a Qe Xi)*xt)Qe]R i=U1+1,e=ua[u][a>>35&31],v=e Xi;if(S(a>>46&7)<f2 K2){v=Va[(a>>56)*Xz>>8 Wc e=v V6 j=X0 X i==j||i-1==j)W O q6=e Qe&&(a>>40&3)?O(e X5:O(a>>42&1)X q6?Um(v,i-(i>j))>8:Um(u,j-(i<=j))>8)Qf x=i==N?N:Ky,y=!j?N:Hk-1];ll q=Yh[j]J3[i],p=Yq[j]Kc[i]V hd=q2*qf*p,h2=q2*qf*q;S vl=S(a>>43&7)<f3?(q6?zq[v]:zu[u]):1+U7(a>>50)*f5)>>14)R mn=i<j?(q6?j+1:0):j+1,mx=i<j?(q6?N:i-1):i-Q6(mn>mx)W Qb=q6?Z mx,j+vl):F mn,i-vl);Zj l=Jg,h=qb[u][x]+qb[y][v];Xx zp=Xq*Xv;Y th=1/zo,qi=Hg f6=-1;Km<f4;t Wj w=k+(q6?t:-t)X w>mx||w<mn)w=q6?mn+t-1:mx-t+Q6(w<mn||w>mx)Yw S o=w?I[w-Kl,d=w<N?I[w]:N;Zj ge=l+qb[y][d]+qb[o][x],jv=h+qb[o][d]R dg=S(ge&Kh(jv&Yt,dr=S(ge Ki(jv V9 V xf=v0[b&Q2]*th;Y z=rr+dg*zp-dr*2e-6-(Yh[w]J3 Qz*hd+(Yq[w]Kc Qz*h2+xf;if(z>qi){qi=z;jc=xf;f6=w;Wz=dg;W0=dr;Yw}b>>=12 C f6<0)W k=f6;G=Z{Hl,k});Xp=F{Hl,k})-1;V7=i+j+k-G-Xp-1;Uv=(Yh[k]J3 Qz*p-(Yq[k]Kc Qz*q;Yc}Xn wt,yo;Ws lift(Yd,qc&w,Y xf,Y5,RNG&r T Yy=Vy;O q3=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)W Zp t8[8]={}Q4&km=q3?pb:pk;K k5=Yj v Wv*p=&km[pj*v]L z=0;z<pj;z++)t8[z]|=p[z];}R l=q3?b:a,h=q3?c:b;Ys=q3?a:b;k<(q3?b:c)K0 k5(Y7)R p J,t J,n=0,f=0;O f7=yo&&Y6(16)<yo;S kz=-1;P d=0;d<h-l;d Wj k=q3?l+d:h-d-1,x=Y7;O f8=t8[x>>6]>>(x&63)&1 X!f8&&f7&&k==kz){f8=Yv k5(x)C f8 U n>=wt)W t[n++]=x;if(f7&&((q3?zq[x]:zu[x])>1))kz=k+(q3?1:-1)Ux p[a+f++]=x C!n||!f)W if(q3){copy(Qi+a,Qi+b,p+a+f)Jc(t,t+n,p+c-n)Ux{Jp(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Jc(Qi+b,Qi+c,p+a+n)V6 dg=0,de=0,zk=-Q0,u=Xj(a-1),v=u;ll po=Yh[a],dc Qy i=a;i<=c;i Wj x=i==c?Xj(c):p[i],y=Xj(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xt-S(k&Xt;de+=S(j X5-S(k X5;u=x;v=y;if(i==c)Yw S d=Um(x,i)X d>8)W zk+=d*w.zl[x];dc+=(po-Yh[Yi[x]])*jy[x];po+=hh[x]C Vl+dc>B||dg*Ww-de*2e-6-qf*dc*q2+xf<=qa*zk)W copy(p+a,p+c,Qi+a);s.zt(a,c-1);Vl+=dc;s.Gi+=dg;s.Ei+=de;s.kv();w.jo(s,m,zk);Yc}Xw u3[65536],co,u4;Xn rs,cp;Ws f9(Vt&r,Q5,Y zo,Y5,Y&jc T a=(xt&&Y6(4)Qx)?(Yi[U5]+1)%N:Y6(N)R xa=He-a,Y6(16)<cp?zq[Hi]]:1+Y6(rs))R b=a+xa,Vg[Hj],ne=0,nf=N-xa;P i=a;i<b;i++Vj=Ky;ne=F ne,U8-i+a);nf=Z nf,Uh-i+a)L v:zz[u]U0 X0<a)ne=F ne,X0+Hh Ut U0 X0>=b)nf=Z nf,X0-xa)C ne>nf)Qf l=Xj(a-1),h=Xj(b)Q4 qv=V2){Zj z=sr(Hl)W5 S(z&Xt*Xq*Xv-S(z X5*2.e-6;}V kn=Kj*(Vu),cq=Kj*(Vq)V c0=qv(l,x)+qv(y,h)-qv(l,h)-kn*Yh[a]+cq*Yq[a];M zw=Us Xi;Y h5=co/zo,ss=Hg qx=-1;Y qi=c0+h5*u4*u3[Us Xi]-Z 2.e-3,qa*8)L k=ne;k<=nf+xa;k++U(k>=a&&k<=b)||(k<a?k:k-xa)<ne||(k<a?k:k-xa)>nf Xa i=Xj(k-1),j=Xj(k)V z=qv(i,x)+qv(y,j)-qv(Hl)-kn*Yh[k]+cq*Yq[k]V nx=u3[(zw+k)Xi]*h5;if(z+nx>qi)qi=z+nx,qx=k,ss=nx C qx<0)W G=Z a,qx);Xp=F b,qx)-1;V7=qx<a?a:b;xn(Xu;jc=F 0.,ss);Yc}Xn gs,yp J[12],nr J;Y3 z5(){Xr T n=Wl jz[12]L Zz{if(q1[X2<-1e6 Vx x=q1[X2-kn*pc[u]R t=Z 11,n)X n==12&&x<=jz[11])H Yu t
&&x>jz K3)jz[t]=jz K3,yp[v][t]=yp[v]K3,t--;jz[t]=x;yp[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xn yq;Xw vr,xl,uc;Xw tf,bc,bd,xu;Ze Hr>mq[24];Xn za;Xn gt,ud;Xw tg;Xn nq Qd;Xn cr,be;Z8 Zx vs(Vp,E Q5,S zd U w.zv){xh(Xu;Q V6*p=H3;Ug p,t,Yx*y)V6 gr=w.q9;w.q9+=zd;S zf=gr?Hm[G]:0;ll o=Yh[G],r=Yq[G]L k=G;k<=Xp;k++Wi=Y7;K&z=fh[v];X0=k;Yh[Ue=o+=z.o;Yq[Ue=r+=z.p;S l=w.rf[k]=z.e-k,h=w.rg[k]=k-z.l,b=w.q1[k]=w.zl[v];w.hj[k]=b*Jq,F l,h));Hm[Ue=zf+=w.hj[k]C w.q9 U!gr)fill(Hm+1,Hm+G+1,0)X!gr)fill(Hm+Xp+2,Hm+N+1,zf);Xl zd)Ys=Xp+2;k<=N K0 Hm[k]+=zd;}s.Ve;Vn}Zr u5{S z6 J[16],jl=0;O j3=Zl Zx z3(){Wt Vr(z6[u],16,-Hh Zz Km<Xz;t++Wi=Va[t]X v>=0)z6[v][t]=u;}}Zr gu{S Hl,k;}R rt(Ye,S g,gu*v9,S ng U!j3||Xz<4)Q 0;E Y1=Wf m=0,l=0,r=0,jv[4],uq[4],t=jl;K gv=V2,Qb U i<j?(k<i||k>j):(k>j&&k<i))v9[m++]={Hl,k};}X++jl>=Xz)jl=0;K k5=V2,S t T a=W9,b=Hk]R h=i-1,k=j+1;h=Jq,i-zu[a]),k=He,j+zq[b]);gv(Hl,k);gv(Hl,h);};Y4 nt=2;P z=0;z<Xz;z++){t=(t+1==Xz?0:t+1)R a=z6[v][t],b=Va[t]X a==u||b==v Xa i=a==-1?-1:Yi[a]+1,j=b==-1?-1:Yi[b]X i==-1&&j==-1)H O p=l<nt&&a!=-1&&i!=g+1,q=r<nt&&b!=-1&&j+1!=g;P x=0;x<l;x++U0 jv[x]==a)p=Zl P x=0;x<r;x++U0 uq[x]==b)q=Zl if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gv(g,j,i)X p){jv[l++]=a;k5(i,g,t)C q){uq[r++]=b;k5(g,j,t)C l>=nt&&r>=nt)Yw}Q m;}}xm;Zr Tide{S at=2048,gw[32768]R z3(ll c,ll g,ll e)E{Zp t=c*J2+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Q t>>49;}O wu(Yb,Y jp Uc at-gw[z3(Hx+W0)]<=32 Wu jq(Ye){gw[z3(Vl,s.Gi,s.Ei)]=++at;}}kk;Xn u6[24][3],u7[24][3];Zr Relief{Y zm=0,bf=0,xd,j6,v1,kw=0;float z7 Qd;Zx jk(){zm=0 Wu jo(Ye,Y q0){xd=Ww;j6=Vd V ji J;K bg=Yj u,S v){M e=Jg;Q pc[u]+vp[v]-(e&Yt*xd+(e V9*X8;};Yf<Wk K0 ji[k]=bg(Y7,I[Ue)R x=Wk-F 1,N/32);Ui(ji,ji+x,ji+Wk)V h=ji[x]+.035*j6 X!kw)kw=h;Yl kw+=.22*(h-kw);bf=F.03*j6,kw);zm=.855;zm*=Xo.958-q0,0.,.16)*6.25;v1=.70*j6;Wt Xr)z7[X2=float(zm*Xo bg(Wa-bf,0.,v1));}inline Y ti(S x,S y,S z,S A,S B,S hk Uc z7[x][B]+z7[y][hk]+z7[z][A]-z7[x][A]-z7[y][B]-z7[z][hk];}inline Y k5(Yb)E{if(!zm||V8)Q 0.;Yk=Xp;Q ti(a?Hi-Kl,I[Hj],Kf],Hi],I[b],c+1<N?Kf+Kl);}}xp;Zr ct{Zr Way{Xm a,b;S nu;Ju Ring{Way t4[2];};Ring mem Qd;Zr tj{Xm Hl,x,y;};tj jq(Yb,S g T l=G,c=V7,h=Vy;S q7=g==l?h:g==c?l:c,u8=g==l?c:g==c?h:l;Yp=I[g-1],b=I[g],x=Xj(q7-1),y=Xj(u8)W5{(Xm)a,(Xm)b,(Xm)x,(Xm)y}Wu tk(tj u U x9)V5(u.i,u.j),V5(u.x,u.y)Q4&h=mem[u.i][u.j]R n=2;Qb=0;Yu k<n-1&&(h.t4[k].a!=u.x||h.t4[k].b!=u.y))k++Zi;k;k--)h.t4[k]=h.t4[k-1];h.t4[0]={u.x,u.y,kk.at}V6 nw(Ye,S g,u5::gu*ng,S tc T a=I[g-1],b=I[g]Q4&h=x9?mem[b][a]:mem[a][b]R n=2;Wh=0;v<n;v++Wv q=h.t4[v]X!q.nu)Yw S x=q.a,y=q.b;if(x9)V5(x,y)R i=x<0?0:Yi[x]+1,j=y<0?N:Yi[y]X i==g||j==g)H K k5=Yj p,S q,Qb U p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Q;if(p<q?(p<k&&k<q):(k<=q||k>=p))Q;if(k==q||k==p)Q;ng[tc++]={p,q,k};}X j<N)k5(g,j,i);Xl i>0)k5(i,g,j);Kw tc;}}v2;Zr Memo{Zr Cell{M z4;S nu;float jw;}ru[65536];M t9(Yb){M x=I[G]*509+I[V7],y=I[Xp]*509+I[V7-1];M z=(Xj(G-1)+1)*509+Xj(Vy)+1;Q x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}rw;Xn k2;Zr gx{Y u2=0;Zr bh{Yp,A,b,B0,Hl,na,nb,x,y,gy;Jr;Y jt;S wv(S jv)E{if(a<=jv&&jv<A)Q x+(jv-a)X b<=jv&&jv<B0)Q y+(jv-b)W5 jv-na*(jv>=A)-nb*(jv>=B0)+na*(jv>=i)+nb*(jv>=j);}O rx(Ye,E qc&w,Y5,Y jw,Y qi,O gz){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*(i>=B0)+nb*(j<i);y=j-na*(j>=A)-nb*(j>=B0)+na*(i<=j)Q4&O0=Yh;K&hd=Yq;ll ox=O0[A]-O0[a],oy=O0[B0]-O0[b],px=hd[A]-hd[a],py=hd[B0]-hd[b]Q4 bj=
Yj u,S v,ll o,ll p W6(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*H5*p-(hd[v]-hd[u]-px*((v>=A)-(u>=A))-py*H5*o;};Uv=bj(a,i,ox,px)+bj(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=Wl jr=0.;K bk=Yj k,S l,S f U k<0||l>=N)Q;Y1=Y7,v=I[l];M z=Jg;dg+=f*S(z&Yt;de+=f*S(z V9 X xp.zm)jr+=f*xp.z7[X2;}Q4 v3=[&]Yg){bk(a,b,1);}Q4 ve=[&]Yg){bk(a,b,-1);}X A==b){ve(a-1,a);ve(A-1,b);H6,B0)Ux{ve(a-1,a);ve(A-1,A);ve(Hj,b);H6,A);v3(Hj,B0);}ve(i-1,i);v3(i-1,a);v3(B0-1,j)X i==j)v3(A-1,b);Yl ve(j-1,j),v3(j-1,b),v3(A-1,i);G=Z{a,b,Hl});Xp=F{A,B0,Hl})-1;V7=A;Wz=dg;W0=de;jt=jw+Uf+jr;S n=-Q0 X!gz&&(jt<=qi+qa*n||Jy,m,jt)))W K bl=Yj l,S r){Ys=l;k<r;k++Vj=Y7,p=wv(k)R d=w.qs(u,p)X d>8)W n+=d*w.zl[u]L v:zz[u]U0 wv(X0)>=p)W P Ut U0 wv(X0)<=p)W}Yc}X!bl(a,A)||!bl(b,B0))W if(!w.zv Wv ky=Jz}L k=G;k<=Xp;U k==a){k=A;H}if(k==b){k=B0;H}S r=Vy;if(k<a)r=Z r,a)X k<b)r=Z r,b)X k<i)r=Z r,i)X k<j)r=Z r,j)X!w.fe(k,r-1,wv(k)-k,n,ky))W k=r;}}gy=n;jt-=qa*n;Yc}Zx zt(Ye,S*p)E{Ys=G;k<=Xp K0 p[wv(k)]=Y7;}};O g0(Vp,S g,Y jw,Y5,S ze U u2>.71)W Y1=Wf xq=2;S qp=Z nr[v],xq),g1=Z Jw,xq);bh j7{},xe{}V top Qy vs=0;vs<2;vs++){O wq=vs==Q6(vs&&top>0)Yw P ix=0;ix<qp;ix Wj h4=Yi[yp[v][ix]]+1;P jx=0;jx<g1;jx Wj hc=Yi[p4[u*24+jx]Xi]X h4==hc||h4==g||hc==g)H{S ka=1,kb=1;Yp=wq?hc:g-ka,b=wq?h4-kb:g,A=a+ka,hj=b+kb,i=wq?g:hc,j=wq?g:h4;if(U2<0||A>N||hj>N U3 wq&&A>=b&&hj>=a)H K bm=Yj q W6 a<=q&&q<=A||b<=q&&q<=hj;}X bm(i)||bm(j))H xe.a=a;xe.A=A;xe.b=b;xe.B0=hj;xe.i=i;xe.j=j;O ok=xe.rx(s,w,Vz,jw,top,false)X!ok||xe.jt<=top||Jy,xe.m,xe.jt))H K&m=xe.m;Hr>z4{Hx+W0}R h=ze;Yu h<=za&&mq[h]!=z4)++h;if(h<=za)H top=xe.jt;j7=xe;}}}Xb top<=0)W K&m=j7.m;S t5 J;j7.zt(s,t5)Jc(t5+G,t5+Vy,Qi+G)Kv,j7.gy);Yc}}two;Zr Impact{Kd z8=2;Zr Hit{Xm g2,mr;};Hit g3 J[8]R qk J4,vt[256]={},n=0;Zx push Yg,S c U U2<0||c<0)Q;S&z=qk[a]X z&&g3[a][(z-1)&7].g2==b)Q;g3[a][z++&7]={(Xm)b,(Xm)c}Wu cu(Yb T a=Xj(G-1),b=I[V7-1],c=I[Xp]X a<0||Vy==N)Q;vt[n++&255]=a;Jb a,b,I[V7]);Jb b,c,I[Vy]);Jb c,a,I[G]Qa z8&2){Jb a,c,I[Vy]);Jb b,a,I[G]);Jb c,b,I[V7]);}}Hit ms(Y1,RNG&r U!qk[u])Q{-1,-1}W5 g3[u][(qk[u]-1-Y6(Z qk[u],8)))&7];}}qz;Ws pf;Kd ry=5;Ws jd(Vp,E Q5,Y jw,Y5,S ze U ze==za)pf=false,k2=8;M z3=rw.t9(Xu;K&bn=rw.ru[z3 Qe];float g4=jw;if(bn.nu&&bn.z4==z3&&kk.at-bn.nu<4800&&jw<=bn.jw+.024*xu)Qf jv=Q0;mq[ze]={Vl,s.Gi,s.Ei}Q4 no=Jz}R v=J0,m,jv,no)X v==w.qy)W vs(s,w,m,v);jw-=v*qa;S g5[3]={G,G+Vy-V7,Vy}R g=-1;Y u9=1e5;K tl=Yj k U k<=0||k>=N)Q;S x=I[k-1],y=Y7 Jj]V z=(e&Yt*Ww-.002*((e V9*Xv)-pc[x]-vp[y]X z<u9)g=k,u9=z;}L t=0;t<3;t Wj k=g5[t];tl(k);u6[ze][t]=Xj(k-1);u7[ze][t]=Xj(k);}Ys=ze+1;k<=za K0 Yo<3;j Wj x=u6[k][j]X x>=0&&Xj(Yi[x]+1)==u7[k][j])tl(Yi[x]+1)C g>0 Vj=Wf v1=Z Jw,be)R n=Z gs,nr[v])V qi=ze?-xl:0.,mt=Wl ue=ze?-xl-bc*xu:0.;Y tn=ze?bd*xu:0.;qu yr,uf;S rz=N,r3=N;E O ys=ze&&!pf;Y Xf=qi,jr=0.;S xq=v1+n;S g6=xq?cr:Hg z0=0,xa=1;S a0=I[g-1],b0=I[g];Zj jv=qb[a0][b0];u5::gu xw[64]R tc=xm.rt(s,g,xw,ry);tc=v2.nw(s,g,xw,tc)L t=-tc;t<g6;t+=t<0?1:2 T z=v1==n?(z0>>1)+((z0&1)?v1:0):z0;S i=g,j=g;if(z<v1)j=Yi[p4[u*24+z]Xi];Yl i=Yi[yp[v][z-v1]]+1;S vl=xa X++z0==xq)z0=0,++xa;if(t<0)i=xw[~t].Hl=xw[~t].j,z0=0,xa=Q6(i==j||i==j+1)H Yp=Z Hl),b=F Hl)R xi=i==g?a0:W9,yi=i==g?b0:i==N?N:Ky,xj=j==g?a0:j?Hk-Kl,yj=j==g?b0:Hk];Zj one=qb[xi][yj],two=jv+(i==g?qb[xj][yj]:qb[xi][yi]);ll po=Yh[i],pp=Yq[i],O2=Yh[j]-po,P2=Yq[j]-pp;S k0=i>j?F a+1,b-vl):Jq,a-vl),k1=i>j?Z Hj,a
+vl):He,b+vl)L q6=0;q6<(t<0?1:2);q6 Wj k=t<0?xw[~t].k:q6?k1:k0;if(k==a||k==b)H qu h;S h7=h.a=Z a,k),hj=F b,k),hk=h.b=a+b+k-h7-hj;h.c=hj-Q6(h7==G&&hj-1==Xp&&hk==g5[1]U3!w.zv&&(w.rg[h7]+hj-hk>8||w.rf[hk]+hk-h7>8)Xa xk=k?I[k-Kl,yk=k<N?Y7:N;Zj A=one+qb[xj][yk]+qb[xk][yi],h1=two+qb[xk][yk];h.ur=S(A&Kh(h1&Yt;h.us=S(A Ki(h1 V9;h.dC=(Yh[k]-po)*P2-(Yq[k]-pp)*O2;Y y8=jw+h.ur*Ww-X8*h.us-h.dC*Kj;S d=w.q7(h)V cv=Jt(xp.zm U y8+qa*d+.72*xu<=ue)H y8+=cv=xp.ti(xi,xj,xk,yi,yj,yk)C y8+qa*d<=ue Xa p=J0,h,d,Yj z W6 y8<=qa*z+ue;}Qa p==w.qy||y8<=qa*p+ue Vx v4=jw+x2(s,h,1,qf)+cv;Y jp=v4-qa*p;if(jp<=ue)H Hr>z4{Vl+h.dC,s.Gi+h.ur,s.Ei+h.us}R ix=ze;Yu ix<=za&&mq[ix]!=z4)ix++X ix<=za U3 jp>0 U Jy,h,jp)||!qn(s,h))H K xe=v2.jq(s,h,g)X ze&&k2){--k2;if(jd(s,w,h,p*qa,W4(xe);Yc}}v2.tk(xe);vs(s,w,h,p);Yc}{K g7=Yj x,S y U x==N||y==N)Q 0.;Y q=K6 Jj]W5 q-(e&Yt*Ww+.002*((e V9*Xv);}V ng=F{g7(xi,yj),g7(xj,yk),g7(xk,yi)});jp+=Z tn,tf*ng)X jp<=(ys?Xf:qi)Xa x=I[h7],y=I[hj-1]X gt-nq[x][y]<ud)jp-=tg*xu;if(jp<=(ys?Xf:qi)||!qn(s,h)U3 jp>qi U ys)uf=yr,Xf=qi,jr=mt;qi=jp;yr=h;mt=v4;rz=x;r3=y;}Xl h.a!=yr.a||h.b!=yr.b||h.c!=yr.c){uf=h;Xf=jp;jr=v4;}ue=F ue,(ys?Xf:qi)-tn);}}Xb yr.b U(Vo&4)&&!(z3&3))qz.cu(s,yr);ct::tj t4=v2.jq(s,yr,g)X jd(s,w,yr,mt,W4(t4);Yc}nq[rz][r3]=gt;if(uf.b&&!pf){pf=Yv ct::tj t4=v2.jq(s,uf,g)X jd(s,w,uf,jr,W4(t4);Yc}}Xb ze&&two.g0(s,w,g,jw,Vz,ze))Yc}qu ny;ny.a=G;ny.c=Xp;ny.b=g5[1];ny.dC=-Uv;ny.ur=-Wz;ny.us=-W0;vs(s,w,ny,-v)X Vo&&!(Vo&4)&&(ze==za||(Vo&8))&&!(z3&(Vo&16?0:7)))qz.cu(Xu;bn={z3,kk.at,g4};W}Zr bo{S pz=0,n J,zi J;Zx jo(Ye){++pz Uu Vj=Y7,v=Xj(k+1)X n[u]&&zi[u]==v)n[u]++;Yl n[u]=1,zi[u]=v;}}Y zm Yg Uc n[a]&&zi[a]==b?Jv Y(n[a])/F pz,1)):0.;}}xy;Zr tp{using ff=Zp;Kd hl=3841,he=8192,h9=12288,hc=4096;Zr Arc{Xm v,kz;Ju cw{S bp,qm;Y jt;Ju Set{ff z4;S mr;ll x6;ff sig;Ju Map{Set ju[hl+1]R qk=Hg km[he]={};Xg Vi[4][hc],qm[4][hl+1];Zx jk(){qk=0;memset(km,0,Jo(km));memset(Vi,0,Jo Vi)V6 jl(ff x){M g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yu km[g]&&ju[km[g]].z4!=x)g=(g+1)&(he-1)W5 g V6 k5(ff x,ff sig=0 T&i=km[jl(x)]X!i){i=++qk;ju[i]={x,-1,0,sig}L Qp<4;b++Wv&w=Vi[b][(sig>>(b*12))&(hc-1)];qm[b][i]=w;w=i;}Kw i;}}bq[2];cw r4[2][h9];Arc br J[h9];Xg p[hl]J;ff z4[512],kt[hl],tag J,v5[hl]R n=Hg J9=3840;Y zf=.283,qm=zf;tp(){RNG r(93979)L z=0;z<512;z++){z4[z]=(Us&~511ull)|z;if(z<505)tag[z]=Us&~(ff(hc-1)<<((z&3)*12));}}Zx go(Ye,Y q0 U q0<qm||n>=J9||n>=hl-1)Q;Vb(V1,N,p[n++]);qm+=(.985-zf)/J9 Wu tq(Zw,Y ky,S x7=0,Y qf=1.){Vb(V1,N,p[n])R r=n+1-x7;Vr(kt,r,0);Vr(v5,r,0);Map*x=bq,*y=bq+1;cw*u=r4[0],*v=r4[1];x->jk();x->ju[x->k5(0)].mr=0;u[0]={N,-1,0}V xd=Xq*Xv;Y qi=Ua;S U6=-1,nz=-1;Y jc=0;K w=[&]Yg){Zj h=qb[a][b]W5(h&Yt*xd-(h V9*X8;}R by[hl]Uu U!(k&3)Kx>ky)Yw y->jk();Yo<r;j++Wi=p[j+x7][k];kt[j]^=z4[v];v5[j]^=tag[v];by[j]=y->k5(kt[j],v5[j])V6 q=Hg cn=Y7,ko=k?I[k-Kl;jc+=w(ko,cn)J3[k]*jy[cn]*q2*qf;P h=1;h<=x->qk;h++){Set&kj=x->ju[h]X kj.mr<0)H P Qp<4;b++)P t=y->Vi[b][(kj.sig>>(12*b))&(hc-1)];t;t=y->qm[b][t]){ff zd=kj.z4^y->ju[t].z4;S z=zd&511 X(z&3)!=b||z>=N||zd!=z4[z]||lo[z]>k||hi[z]<k Vx v4=-1e30;S arg Qy i=kj.mr;i>=0;i=u[i].qm Uk f=u[i].jt+w(u[i].bp,z)X f>v4)v4=f,arg=i;}v4-=kj.x6*jy[z]*q2*qf;Set&to=y->ju[t];to.x6=kj.x6+hh[z]X q>=h9)H br[k][q]={(Xm)z,(Xm)arg};v[q]={z,to.mr,v4};to.mr=q;if(t==by[r-1]T zi=k+1<N?I[Ue:N;Y f=v4-jc+w(z,zi)-w(cn,zi)X f>qi)qi=f,U6=k,nz=q;}++q;}Xb!q)Yw V5(Wa;V5(x,y)C U6<0)Q;K yt=I;Ys=U6;k>=0;k--Wv a=br[k][nz];nz=a.kz;yt[k]
=a.v C q5(yt)&&mc(yt)>s.h8()+Ua U z2(yt)<=B)s.jk(yt),Vm Xl qf<2.5 Kx<ky)tq(s,ky,x7,qf==1.?1.5:2.5);}}};Ze tp ww;Zr Flow{Zp tr J[8]={};Xg kz J4,p9 J4 R ts=Wl vs=1.,nov=1.,wx=1.,wy=-1.;Zx yu(Ye,Y q4 T dif=0,k5=0,r5=0 Uu Vj=Y7,v=k==Wk?N:I[Ue;Zp&km=tr[u][v/64],h=Uq(v&63);dif+=v!=kz[u];k5+=!(km&h);km|=h;r5+=Z 12,abs(p9[u]-k));p9[u]=k;kz[u]=v C++ts==1)Q;Y z=dif+.03*N;vs+=.2*Q3(dif)/N-vs);nov+=.2*(k5/z-nov)V bt=Xo r5/(9.*z)-(1.23-.46*q4),-.55,.55);wx=exp(.5625*bt)V g8=nov;if(wy<0&&q4<vr&&q4>=.18&&g8<.07){wy=q4;vr=q4;}}}v7;Zr bv{S z8=1,g9=12,r6=5;S r7=2048,wl=5;Y bw=.35,zf=.28;Zr bx{ll qr;Y z4;S ch,jp,bg,zd;Ju List{bx a[16]R n,bz;Zx put(bx q T j=n++;Yu j&&a[j-1].z4<q.z4)a[j]=a[j-1],--j;a[j]=q;}Ju n5{Jr;S mid=0,zd=Wl qv=0,z4=0;};Xw ea(Y amp,M wj,Y1,Uo amp*u3[((wj^M(u*509+v))*0x9e3779b9u)Qe];}O eb(Ye,E qc&w,S h,Y5,Y xf,Y n6,M wj,n5&yt){List zj[41],q3[41]R tt[2]={};Xx xd=Xq*Xv;E O cx=vm+s.hg>=1.;Vw f=I[h-1],t=I[h];M kw=qb[f][t]L q6=0;q6<2;q6 Wj n=q6?N-h:h;K ec=q6?q3:zj;P kq=0;kq<=Z n-1,g9);kq Wj i=q6?h+kq:h-kq;Y1=q6?Ky:W9 X Um(u,h-1+q6)>8||(!kq&&z8==2))H K&q=ec[tt[q6]];q.n=0;q.bz=u X!kq)q.put({0,0,h,0,0,0});Yl P xa=1;xa<=Z n-kq,r6);xa Wj c=q6?i+xa:i-xa;Jr;G=q6?h:c;V7=i;Xp=(q6?c:h)-1 X!qn(Xu)Yw S zd=J0,m,Q0,Jz}Qa zd==w.qy Xa p=c?Kf-Kl,d=c<N?Kf]:N;M jv=qb[p][d]+qb[W9][Ky];M j5=q6?qb[p][t]+qb[W9][d]:qb[p][Ky]+qb[f][d]R g=S(j5&Kh(jv&Yt,r=S(j5 Ki(jv V9;ll cy=(Yh[Vy]J3 Qz*(Yq[i]Kc[G])-(Yq[Vy]Kc Qz*(Yh[i]J3[G]);q.put({cy,g*xd-r*X8-cy*Kj-zd*qa,c,g,r,zd})C q.n)++tt[q6];}}Yz<tt[0];a++)P Qp<tt[1];b++Wv&x=zj[a]Q4&y=q3[b]R u=x.bz,v=y.bz X(u==f&&v==t)||(z8==3&&u!=f&&v!=t))H M e=Jg R g=S(e&Kh(kw&Yt,r=S(e Ki(kw V9 V vu=g*xd-r*X8+xf;Y wz=ea(n6,wj,Wa V ug=Q1;Wd Wv&l=x.a[i]X cx&&l.z4+y.a[0].z4<ug)Yw Yo<y.n;j++Wv&z=y.a[j]X cx&&l.z4+z.z4<ug)Yw Jr;G=l.ch;Xp=z.ch-1;V7=U1+1;m.j=X0;Wz=g+l.jp+z.jp;W0=r+l.bg+z.bg;Uv=l.qr+z.qr;S zd=l.zd+z.zd;Y d=Uf-qa*zd;if(d+xf<=0 Vx q9=d+xf+wz;if(q9>yt.z4)yt={m,h,zd,d,q9},ug=Q1;}}Kw yt.mid!=0;}Y3 tu(Vp,E n5&yt Wv&m=yt.m;S h=yt.mid;K b=Qi X V7<h)rotate(b+G,b+V7,b+h)X m.j>h)rotate(b+h,b+m.j,b+Vy)Kv,yt.zd);}O r8(X3 T h=1+Y6(Wk)X xt&&Y6(8)<wl)h=Z Wk,Yi[U5]+1);n5 a;M wj=Us X!eb(s,w,h,Vz,v0[wj&Q2]/zo,bw/zo,wj,a))W tu(s,w,a)Q7}};Y3 kr(Ye){Yz<N;++a){tb[a]=-1e9;P c:zh[a])tb[a]=F tb[a],sv(a,c)*Xq-X1(a,c)-p5*vp[c]);}}Y3 ed(Vp,M qg){x9=!x9;V5(hh,jy);V5(zz,xz);V5(pk,pb);Jp(wb.Z1,wb.Uw);Xs T l=lo[i];lo[i]=Wk-hi[i];hi[i]=Wk-l;fh[i]={S(hh Qz,Jf};V5(pc[i],vp Qz;xc[i]=0;Yo<i;j++){V5(SR[i*N+j],SR[j*N+i]);V5(kp[Up,kp[j]Qz;V5(cl[Up,cl[j]Qz;V5(q1[Up,q1[j]Qz;V5(nq[Up,nq[j]Qz;}}Km<Xz;t Wj a J;Vr(a,N,-Hh Zz{S v=Va[t]X v>=0)a[v]=u;}Wt Va[t]=a[u];}qj.u1()Q4 r9=[&](qd&x){Jp(x.p.Z1,x.p.Uw);x.zt(0,Wk);};V5(zq,zu)X xy.pz){bo fr{};fr.pz=xy.pz;Vr(fr.zi,N,-1)Vh a Wj b=xy.zi[a]X b>=0)fr.zi[b]=a,fr.n[b]=xy.n[a];}xy=fr C v7.ts T jv J;Vr(jv,N,N)Vh a++){jv[v7.kz[a]]=a;v7.p9[a]=Wk-v7.p9[a];}Vb(jv,N,v7.kz)Vh a++){v7.tr[a][N/64]&=~(Uq(N%64))L Qp<a;b++Wv&x=v7.tr[a][b/64]Q4&y=v7.tr[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Uq(b%64),y^=Uq(a%64);}}}r9(s);r9(x3);w.jk(s)Uu)Hm[Ue=Hm[k]+w.hj[k];Ym<Hn;i++)Jp(ww.p[i],ww.p[i]+N)R cz J,c2 J;Wt{Yp=U8,b=Uh L v:zz[u])a=F a,X0+Hh Ut)b=Z b,X0-1);cz[u]=a;c2[u]=b;}Xx ti=.47,dis=.65,qr=.72;Wt Xr)if(q1[X2>-100. T i=U1,j=X0;K tv=Yj a,Qb,S d T qx=k-(d<k)V ee=Y((Yh[k]J3[d])*jy[a]-(Yq[k]Kc[d])*hh[a])*q2;S vl=Jq,F cz[a]-qx,qx-c2[a]))W5 qr*Xo ee,-.4*xu,2.
*xu)+dis*xu*Jv.24*vl);}V rm=Z tv(u,j,i),tv(v,Je,j));q1[X2=sv(Wa*Xq-X1(Wa-.075*cl[X2-ti*(rm+xu*.55*abs(i-j)/N);}vc(H7);kr(s);p6(s);}Kd ya=32,tw=5;Ze constexpr Y fa=.29,b3=1.3;Ws arch(X3 Vj=Y6(N)X xt&&Y6(3)Qx)u=U5 R v=Hy(Y6(3)Qx&&nr[u]){v=u;u=We,5))]V6 b=U1+1,c=X0 X b+2>c)Qf l=Z b,1+Y6(tw)),q=He-c,1+Y6(tw)Qa Hq)l=zu[u]X Hq)q=zq[v]R a=b-l,d=c+q;if(a<0||d>N)Qf ne=F{b+1,U8-4,Vf-5}),nf=Z{c-1,Uh+6,X6+5}Qa nf<ne)W ll h7=Vq,h0=Yh[d]J3[c],hd=Vu,h2=Yq[d]Kc[c]R Vg[d-1],i=a?Hi-Kl,j=d==N?N:I[d],f=I[b],t=Kf-1];M k5=qb[i][f]+qb[t][j]+Jg;M sub=qb[i][x]+qb[u][f]+qb[t][v]+qb[y][j]V wn=b3/zo;Y qi=0;bv::n5 yt;P h=ne;h<=nf;h Wj k=I[h-1],z=I[h];M A=k5+qb[k][x]+qb[y][z],B0=sub+qb[k][z];Jr;Jx=b;m.j=c;Xp=d-1;Wz=S(A&Kh(B0&Yt;W0=S(A Ki(B0 V9;Uv=(Yh[h]J3[b])*hd-(Yq[h]Kc[b])*h7+(Yq[c]Kc[h])*h0-(Yh[c]J3[h])*h2;Y jr=v0[Us&Q2]*wn;Y ef=Wz*Xq*Xv-W0*2.e-6-Uv*Kj+jr;if(ef+qa*Q0<=qi)H qu p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;K no=Jz}R zj=J0,p,w.q7(p),no)X zj==w.qy Xa q3=J0,p2,w.q7(p2),no)X q3==w.qy Vx zd=Uf+jr-qa*(zj+q3)X zd<=qi||!qn(s,p)||!qn(s,p2))H qi=zd;yt={m,h,zj+q3,zd,zd}C!yt.mid)W bv::tu(s,w,yt)Q7}Zr Drift{Xm lag[32]J;S at=Wl b4=-1;Y yu(Ye,S n,Y n7,S k6,Y uh,Y kn T yb=0,z3=at++%n;Xs Vj=Ky,v=Xj(Je);yb+=lag[z3][u]!=v;lag[z3][u]=v C at<=n)Q 1.;Y yd=(yb+.05*N)/(k6+.05*N)V cn=(N*(1.-exp(-uh*8192*n*.46/N))+.05*N)/(n7+.05*N)V rel=Xo yd/cn,.35,2.5)X b4<0)b4=rel;b4+=.17*(rel-b4)W5 pow(b4,kn);}}b5;Zr Purse{Y c J,p J,ha J,bb J;Zx j5(){Vb(pc,N,ha);Vb(vp,N,bb);Vb(pc,N,c);Vb(vp,N,p)Wu b6(){Vb(ha,N,pc);Vb(bb,N,vp)Wu ms(Ye Uk v8=.05;Y wp=.92;Y damp=.1;P i=1;i<N;i++Vj=W9,v=Ky;M q=Jg V eg=(q&Yt*Ww-(q V9*X8;Y err=eg-c[u]-p[v]V d=v8*Xo err,-xu,xu)V r=.5;c[u]+=r*d+damp*v8*(ha[u]-c[u]);p[v]+=(1.-r)*d+damp*v8*(bb[v]-p[v]);}Y y=0;Xs){pc[i]=ha[i]+wp*(c[i]-ha Qz+y*.5;vp[i]=bb[i]+wp*(p[i]-bb Qz+y*.5;}}}ui;Zr Filter{Y uj=-.9926;O mu(Yb,Y ef,Y xf,Y q0,Y zo,Y qf,Y mv,O paid,E qc&w,Y qa U ef+xf<mv-1.78*xu)W K ji=V2 U i<0||j==N)Q 0.;S x=Ky,y=Hk];M q=qb[x][y]W5(K6-(q&Yt*Ww+(q V9*X8)/xu;};Yk=Vy;Y d0=ji(a-1,b),d1=ji(Hj,c),d2=ji(c-1,a)V h=F{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})V q=(ef+xf)/xu;Y z4=(.37025)*(1.)+(.1487)*(q0)+(1.2146)*(1./(zo*xu))+(.09235)*(Jv xf/xu))+(.4611)*(Z 2.,q))+(.2091)*(h)+(-.895)*(g)+(-.2493)*(Xo Uv*Kj/xu,-1.,1.))+(-.46725)*Q3(q0>=vr))V p0=ji(a-1,a),p1=ji(Hj,b),p2=ji(c-1,c);z4+=(1.4348)*(F{p0,p1,p2}));z4-=(.273175)+.9926;O b7=z4>=uj;uj=Xo uj+.0022*(b7-(.72*(.45+q0))*paid),-6.,2.)W5 b7;}}n8;Zr Shuttle{S p J,at J,m,b8 J4,b9=0;ll A J4,he J={Ju j8{S v[9],n=0;ll o=0,h=0,c=0;Zx k5(Y1){v[n++]=u;c+=o*Kk;o+=hh[u];h+=Kk;}}x;Zr e4{S g=0,e=0;ll mw=Wl n9=0;}t;S node(Yp Uc a<0||a>=m?N:p[a]Wu z3(){Ym<m;i++Vj=p[i];at[u]=i;A[Je]=A[i]+hh[u];he[Je]=he[i]+Kk;}Wd)at[x.v[i]]=-1;}e4 xx Yg,E j8&y)E{Y1=node(a-1),v=node(b)Q4 db=[&](E j8&r W6 r.n?qb[u][r.v[0]]+qb[r.v[r.n-1]][v]:Jg;}Q4 z7=[&](E j8&r Wv&z=xp.z7;Q r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[X2;};M l=db(x),r=db(y)W5{t.g+S(l&Kh(r&Yt,t.e+S(l Ki(r V9,t.mw+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(he[m]-he[b]),t.n9+(xp.zm?z7(x)-z7(y):0.)}Wu yv Yg,E j8&y,E e4&v){Ur+a+x.n,p+b,(m-b)*Yx);Wd)b8[p[a+i]=x.v[i]]=b9;m+=x.n-y.n;x=y;t=v;z3();}O fe(X3){++b9;S root=xt&&Hq?Yi[U5]:Y6(N)R xq=4;m=N;x=j8{};t={0,0,Vl,0.};Vb(V1,N,p);Vb(Yh.data(),N+1,A);Vb(Yq.data(),N+1,he)R jl=0;e4 jt;j8 Vi;Y xv=-1e12;Yo<4;j Wj xa=1+Y6(xq),a=Xo root+1-xa+Y6(xa),0,N-xa);j8 y;Ym<xa;i++)y.k5(p[a+i]);e4 v=xx(a,a+xa,y)
V qv=Ww*v.g-Kq+pc[p[a+xa-1]]+vp[p[a]]+.3*r.nh()/zo;if(qv>xv)xv=qv,Vi=y,jt=v,jl=a;}yv(jl,jl+Vi.n,Vi,jt)V xf=v0[Us&Q2]/zo;P ze=0;ze<16;ze Wj u9=0,xv=m,f=x.v[0],l=x.v[x.n-1];Wd Vj=x.v[i]L a:zz[u])u9=F u9,at[a]+Hh b:xz[u]U0 at[b]>=0)xv=Z xv,at[b])C u9>xv+xq)Qf qi=-1,yw=-1,gy=Wl qv=-1.e12,ng=0;e4 v8,U6;j8 uq;S c3=5;K zy=Yj eh,S Wy){j8 y;P n=0;n<=xq;n Wj a=eh-Wy*n,b=a+n;if(U2>m)Yw if(n Vj=p[Wy?a:Hj]X b8[u]==b9)Yw if(Wy){y=j8{}L q=a;q<b;q++)y.k5(p[q])Ux y.k5(u)C a>xv||b<u9||(!ze&&!n))H e4 v=xx(a,b,y)V bz=Ww*v.g-Kq+xf X!n Uk jp=uy(s.hg,Xq,Xv*v.g)-Kq+xf-(v.mw-Vl)*q2*qf;if(jp+w.q9*qa<=ng||kk.at-kk.gw[kk.z3(v.mw,s.Gi+v.g,s.Ei+v.e)]<=32 Xa d=0 X!w.zv){Xs Vj=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.qs(u,i)X h>8){d=w.qy;Yw}d+=w.zl[u]*h;}}jp-=qa*(d-w.q9)X d!=w.qy&&jp>ng)ng=jp,yw=a,U6=v,gy=d;H}Y d=0 X!w.zv)Wd Vj=x.v[i],off=a+i;d+=w.zl[u]*F{0,U8-off-n,off-Uh});}ll mw=t.mw+x.c+A[a]*x.h+(he[m]-he[b])*x.o+Z x.o*y.h,y.o*x.h)V z4=bz+pc[y.v[n-1]]+vp[y.v[0]]-Kj*(mw-Vl)-qa*d;if(z4<-.54*xu)H z4+=.26*r.nh()/zo;if(z4>qv)qi=a,uq=y,qv=z4,v8=v;}};zy(jl,0)X u9<=xv)zy(u9,0),zy(xv,1);Ym<Z c3,jb[l]);i Wj a=at[p4[l*24+i]Xi]X a>=0)zy(a,1);}Ym<Z c3,nr[f]);i Wj b=at[yp[f][i]]X b>=0)zy(b+1,0)C yw>=0){yv(yw,yw,j8{},U6);Vb(p,N,V1);s.Gi+=U6.g;s.Ei+=U6.e;Vl=U6.mw;s.kv();s.zt(0,Wk);qu h;h.c=Wk;w.jo(s,h,gy-w.q9);Jh Q7}if(qi<0)W jl=qi+x.n;yv(qi,qi+uq.n,uq,v8);}W}S batch(Vp,RNG&r,Y q0,Y zo,Y5 U q0<.065||q0>.958)Q 0;Q fe(s,w,r,zo,Vz);}}ca;Zr Circuit{Kd plan=8;S at J,uk=0,n=0,u6 J;qd t8;qc e5;Zx js(Y1 U u>=0&&at[u]!=uk)at[u]=uk,u6[n++]=u Wu ej(Vt&r){++uk;n=Jt(qz.n&&!(Vo&32))js(qz.vt[(qz.n-1-Y6(Z 256,qz.n)))&255]);Yl js(xt?U5:Y6(N))R xq=He,Vo&64?10:Vo&128?52:20)L t=0;n<xq&&t<n;t++Vj=u6[t],a=U1,v=Xj(a+1);{js(v);js(Xj(a-1))C Vo&&!(Vo&256))Yo<4;j++Wv h=qz.ms(u,r)X h.g2>=0){js(h.g2);js(Xj(Yi[h.mr]-1));}}Yo<((Vo&512)?1:3);j++U Jw T y=p4[24*u+Y6(Z 6,Jw))]Xi;js(Xj(Yi[y]-1))C v>=0&&nr[v])js(We,6))])C Xz T y=Va[Y6(Xz)]X y>=0)js(Xj(Yi[y]-1));}}}O xx(Vt&r,Q5 Vj=u6[Y6(n)],i=U1+1,j;if(i<N&&nr[Ky]&&Hq Wi=Ky;j=i;i=Yi[We,7))]]+1 Ux{S v=Hy(Xz&&Y6(6)Qx)v=Va[Y6(Xz)Wc j=X0 C i==j||i==j+1)W O q6=Hq R xa=Hq?1:Hq?1+Y6(5):q6?zq[Hk]]:zu[W9]X i<j){G=q6?i:Jq,i-xa);V7=q6?j:i;Xp=(q6?Z j+xa,N):j)-1 Ux{G=j;V7=q6?Z i-1,j+xa):F j+1,i-xa);Xp=i-1 C V7==G||V7>Xp)W xn(Xu;Yc}S fe(X3,Qc){ej(s,r)R dd=Vo&2048?512:Vo&4096?2048:1024;S c4=0,j7=0;t8=s;e5=w;K kp=[&](W6 s.h8()-qa*w.q9-(qf-1.)*Vl*q2;}V top=kp()V jv=xl;{Yf<dd;++k U!(k&255)Kx>qh)Yw Y t=(Vo&131072?2.65:Vo&262144?1.27:1.78)/zo;t*=F.12,1.-Y(k)/dd);Jr X!xx(s,r,m)Xa q7=Q0 V zk=Uf V jw=zk+v0[Us&Q2]*t;jw+=xp.k5(Xu X jw+q7*qa<=-.28*xu||!qn(Xu Xa d=J0,m,q7,Jz}Qa d==w.qy U3 jw>d*qa U Jy,m,jw-qa*d))H vs(s,w,m,d)Ux{xl=t*uc;za=yq X!jd(s,w,m,jw,Vz,za))H}++c4;Jh X!w.q9)ql(s)V q=kp(Qa q>top){t8=s;e5=w;j7=c4;top=q;}}}s=t8;w=e5;xl=jv;if(j7){Jh;Kw!!j7;}}cb;Y3 ek(Zw,X7,Qc,Y bw=1.,Y mu0=.0 U bw>.5&&N>=50)kx(Wp);ui.j5();xp.jk()V ul=.12;Xx curve=.11,df=1,dh=.982,CH=.059,fade=.058;Vw z8=1,qp=4,wl=6;Xx el=1.82,fb=.35,pEnd=.747;np=2;rp=.6;Y qq=1./pw;kg=29000/(qq*100+.002);V3){xc[i]=0;Yo<N;++j)kp[Up=S(kg*(qq*sv(Hl)-X1(Hl)));}kg*=q2;Xx live=.874,f6=1.4,rho=.27,vo=.05;Y b4=-1;S em J;Xs)em[Ky]=Xj(Je)R yx=8;Vw GRate=256;co=1.18;u4=1;rs=7;cp=5;if(N>=50)for(Y&d:u3 Uk u=(Y8(1048576)+.5)/1048576.;d=-log(-log(u));}tf=.82;bc=.34;bd=.7;xu=Vd;yq=12;uc=1.63;cr=30;be=5;vr=.039;Xx en=.76,gateW=1,cc=1.5;Vw ft=8;tg=.30
;ud=3;Xx lose=2.52;gs=be;if(gs&&N>=50)z5()V q4=0;Xx ramp=lose*1.875,c5=.018;Vw liftR=7;wt=4;yo=6;f4=4;f5=GAP;Ym<4096;i++)v0[i]=-log((i+.5)/4096.);rc=13;yl=4;f2=2;GAP=6;f3=6;rd=1.5;ko=.06;rh=.05;E O dj=N>=20,zb=bw>.5;if(zb){Xz=qj.jl=0;Vr(zq,N,1);Vr(zu,N,1);}Y zp=Xv+38.*Z.01,Xq)V T0=dj?zp*(zb?.38:.135):bw*p7(s,qw,1)V Tend=dj?zp*.055:T0*1e-4;Y zo=1./T0,g3=.0;long zi=Wl zf=Zs,eo=1./F 1e-9,qh-zf);Vm long zx=0,zg=0;qc j4;qd peak;Y xv=-Ya R db=0 Zi E K&km:xz)db+=S(km Z4);E M qg=N<50?0u:(4*db<N?6:13);Vw fq=15-z8;if(qg)fz(qg);O vv=Qj&&Vl<=B;if(vv){Vr(j4.zl,N,4);j4.jk(s);j4.zv=Yv Wt if(U8||Uh!=Wk)j4.zv=Zl}Y yy=1.;S z9=0;Xx m9=(Qj)?vd(s):.0;Y qa=.0,qf=1.;K vf=[&](){vv=Zl if(!Qk)Q;K p=jh(I)X q5(p)&&z2(p)<=B)s.jk(p);Yl s=x3;Qk=0;Vm}R yz=0,mid0=0,late0=Wl ye=.625;Y tx=.385;constexpr Y sens=.92,dk=1.1,dl=.28;Y4 tau=15;RNG my(Ho^0xd6b88aa9476ULL);Ze bv cd;RNG dm(Ho^0xabb195c18ULL);RNG grow(Ho^0xc0371793ULL)Zi;;zg++U(zg&255)Qx Uk t=Zs;gt=1+ud+S(zg>>10)Jn*eo;q4=q0;two.u2=q0;yq=q0<.44?12:12;yx=q0<.42?10:11;f2=3+(q0<.45?-1:1)*Q6(vv&&q0>=tx&&q0<.956 Hs 16383)){tx+=.25;ul=q0;ui.b6();ed(s,j4,qg);xm.z3();ui.j5();xv=-1e20;K dn=[](K km T kz J;Vr(kz,N,-1);Xs)if(km[i]>=0)kz[km[i]]=i;Vb(kz,N,km);};dn(em);Yf<Z tau,b5.at)K0 dn(b5.lag[k])C vv&&q0>=ul){ul=q0+.052;if(q0>=.12&&q0<.959)xp.jo(s,q0);Yl xp.zm=0. C vv Hs 2047)){zx+=ca.batch(s,j4,grow,q0,zo,Vz)C vv&&q0>.12&&q0<.958 Hs(Vo&1048576?Q2:16383)))zx+=cb.fe(s,j4,my,zo,Vz,qh)X vv&&q0>=fa Hs(ya-1)))Yo<F 1,256/ya);j++)zx+=arch(s,j4,qw,zo,Vz)X vv&&cd.z8&&q0>=cd.zf&&q0<.982 Hs(cd.r7-1))&&cd.r8(s,j4,dm,zo,Vz))++zx;if(Qj&&q0>=.08+xy.pz*.15)xy.jo(s)X Qj Hs 16383))v7.yu(s,q0)X Qj U!Hn&&q0>=ww.qm){ui.b6();kx(Xq);vc(H7);ui.j5();}ww.go(s,q0)C Qj&&q0>=ye&&q0<.975&&!Wb){ye+=.085;qd b=x3;Y f=x4;ww.tq(b,qh,Jq,Hn-960)Qa x4>f+Ua&&x4-s.h8()+qa*Qk>(qf-1)*(x3.qr-Vl)*q2){s=x3;if(vv){Qk=0;j4.jk(s);}}Xb N>=20&&(zg&16383)Qx U!zg||(zg&Xt==0)kr(s);p6(s)C qg U q0>=.03 U!(zg&Q2))ui.ms(s)C K4)vq(s,qw)X zb&&(zg&Q2)Qx Uk f=s.h8(Qa f>xv){peak=s;xv=f C(zg&(xm.j3?32767:Xt)Qx U xm.j3&&Xz==16 U!(yz%8))qj.jl=12+late0++%4;Xl!(yz%2))qj.jl=6+mid0++%6;Yl qj.jl=yz/2%6;}yz++;qj.go(peak);xm.z3();xv=-Ya;}Xb(zg&511)Qx Vj=U7 zg>>8)%N);fv(s,u);fv(s,(u+1)%N);wr(s,u);wr(s,(u+1)%N);fy(u,qg);fy((u+1)%N,qg)C zb)qf=1.+fb*m9*F.0,1.-q0/pEnd);Xl mu0>.0)qf=1.+mu0*F.0,1.-1.2*q0)C vv Uk u=q0/dh;if(u>=1.)vf();Yl{if(zg&&!Qk)++z9;if(zg&&K4){yy=Xo yy*exp(.10*(CH*.18-z9/32.)),.04,4.);z9=0 X!j4.zv&&(zg Xi)Qx)j4.gp(s);}qa=zp*.075*.25*yy*pow(2./.075,u*u);}Xb dj&&zg&&K4 Uk rate=(zx-zi)/8192.;Y decay=qg&&zb?fade:.01;Y uh=el*(qg?1.2:1.)*(zb?.019:.003)*pow(decay,q0*(1+curve*(1-q0))*df)R y2=0;Xs T&h=em[Ky],v=Xj(Je);y2+=h!=v;h=v;}Y n7=N*(1-exp(-f6*uh*8192/N))V yd=y2/(n7+.02)X Qj){yd*=v7.wx;if(q0>=dl)yd*=dk*b5.yu(s,tau,n7,y2,uh,sens)C b4<0)b4=yd;b4+=(yd-b4)*rho;Y v8=Xo-vo*log(.025+live*b4+(1-live)*rate/(uh+1e-6)),-.06,.06);g3=Xo g3+v8,-1.8,1.);zi=zx;}zo=1./(T0*pow(Tend/T0,q0)*exp(g3));}xl=uc/zo;Jr;Y jc=-Q6(qg&&zg%GRate==0 U!f9(Wn,zo,qf,vv?qa:0,jc))H}Xl qg&&(Ho>>60)<(M)z8 U!((Ho&7)?rq(Wn,qp,wl):four(Wn,qp,wl)))H}Xl qg&&U7 Ho>>60))<z8+fq U Vv(Ho>>48&15)<yx U!fan(Wn,zo,Vz*Z 10,Qk),jc))H}Xl!ro(Wn))H}Xl!xx(Wn,qg)Vx d=Uf X vv){d+=xp.k5(Xu R jv=j4.q7(m)V xf=J8;K dq=[&]Q3 mv U V8||q4<c5)Q;Y w0=xf*(lose+q4*q4*ramp)X q4>=vr+.01&&d+w0<=mv&&U7 Ho>>34)&15)<ft U d+w0+cc*xu<=mv&&d+xf+1.78*xu<=mv)Q;K ji=[&]Yg U U2>=N)Q 0.
;S Vg[b]Jj]W5 K6-(e&Yt*Ww+(e V9*X8;}V ng=F{ji(G-1,V7),ji(Xp,G),ji(V7-1,Vy)});w0=gateW*w0+en*ng C n8.mu(s,m,d,xf,q4,zo,qf,mv,d+w0>mv,j4,qa)&&qn(Xu){za=q4>=vr?yq:Jt(jd(s,j4,m,d+xf,Vz,za)){Jh;++zx X!Qk)Vm}}}X d+xf+qa*jv<=0){dq(0);H}K x5=Yj x W6 d+xf<=qa*x;}R zd=j4.zk(s,m,jv,x5)X zd==qc::qy||x5(zd)U!V8&&q4>=c5 T z0=I[G],z1=I[V7]R gy=j4.zv?0:j4.q1[G]*j4.qs(z0,G+Vy-V7)+j4.q1[V7]*j4.qs(z1,G);dq(qa*(gy-jv));}H}if(Jy,m,d+xf-qa*zd)U3!(V8==2?wm(Xu:V8?j2(Xu:qn(Xu)U!V8&&S(Ho>>50&15)<liftR&&lift(s,m,j4,xf,Vz,qw)){zx++X!Qk)Vm}H Xb!V8){vs(s,j4,m,zd)Ux{xh(Xu;j4.jo(s,m,zd);}Jh Ux{if(d<0&&d+(J8)<=0 U3!jm(Xu)H xh(Xu;}zx++X!Qk&&(d>0||vv||qf!=1.)&&Vl<=B)Vm}ui.b6();vf();Vm xt=0;}Ze uint16_t j9 Qd;Xn zn=0;Y3 uv(U!Hn){zn=0;Q;}V3)memset(j9[i],0,Jo(uint16_t)*N)L r=0;r<Hn;++r){E Xg*km=ww.p[r];Yf+1<Qn)j9[km[k]][km[Ue]++;}zn=Hn;}Ja kc Yg U U2<0||a>=N||b>=N||!zn)Q.0;Q Jv Y(j9[a][b])/zn);}LX Zr Band{using ff=Zp;Zr vw{ff a,b;vw operator&(vw x Uc{a&x.a,b&x.b};}vw operator|(vw x Uc{a|x.a,b|x.b}Wu t9(Qb){Ht|=Uq(k&63)Wu del(Qb){Ht&=~(Uq(k&63))V6 Vi(Uc a?Xc(a):64+Xc(b)V6 pop(U a T i=Xc(a);a&=a-1;Q i V6 i=Xc(b)+64;b&=Hj;Q i;}O has(Qb Uc(Ht>>(k&63))&1 V6 qk(Uc Ka(a)+Ka(b);}operator O(Uc a||b;}};Ze vw qt(S i W6{i<64?(Uq i)-1:Qg,i<=64?0ULL:(Uq(i-64))-1};}Kd hl=128,he=1<<16,hf=1024,h9=24;Zr Job{S at,to,ds,fc,kj,zi,xa,qh;ll o,p;vw zz,ep;Ju Line{vw y8,e3;S tm,zi;M hash;Y qv;Ju Ed{Y ef,f;M code;S src;Xm vx;Ju Back{Xm er,vx;}R qp=244,mz=15,xq=112,fd=6;Y je=1.;Y rm=.188,wz=.044,dt=.24,disp=.12;S m0[hf*(h9+8)]V es=.11,bins=126;Y dw[4096]V et=.1,mix=1.37,yx=.81,grip=1;S brk J4 R tries=5,land=2;Y ce=1.04,dx=.6,wide=1.4;Qo>mu(Kg T n=Z{N,126,xq/2+Y8(xq)}Qa Wg>=yx T zf=Y8(N-n+1)X Y8(5)Qx)zf=Y8(2)?0:N-n;Vr(brk,N,1)W5{zf,zf+n}V6 qk=Z land,(n+10)/11)V j6=Vd,dy J,v4 J;S vg J,vu[2]R zj=N,q3 Qy i=1;i<N;i Wj a=W9,b=X4]V ev=Qs;dy[i]=(ev-grip*(pc[a]+vp[b]))/j6+mix*(zn?kc(Uy:xy.zm(Uy);vg[i-1]=i;}dy[0]=.5;Y g=1.e6;S Vi=Y8(N),Xf=Y8(N)L r=0;r<tries;r Wj i=1+Y8(Wk),a=W9 R e6=Z jb[a],14)X!e6)H Y1=zh[a][Y8(e6)]R j=U1 X!j||abs(j-i)<n/6||abs(j-i)>dx*N Vx b=dy[i]+dy[j]+(pc[a]+vp[u]-sv(a,u)*Xq+X1(a,u))/j6;if(b<g)Vi=i,Xf=j,g=b;}vu[0]=Vi;vu[1]=Xf;Y fuzz=et*(.5+Wg)V w=wide*He,F n,S(n*(1+Wg))))L i=1;i<N;++i T d=N;Yo<qk;j++)d=Z d,abs(i-vu[j]))V z=(d*qk-.42*n)/w;Y near=z;v4[i]=near+ce*dy[i]-fuzz*u3[X9 Xi];brk[i-1]=0;}Ui(vg,vg+n-1,vg+Wk,[&]Wm v4[a]<v4[b];});Yf<n-1;k Wj i=vg[k];zj=Z i,zj);q3=F i,q3);brk[i-1]=1;}zj=Jq,zj-1);q3=He,q3+1)X zj<n/6)zj=Jt(N-q3<n/6)q3=N;Q{zj,q3}V6 k3=0,e5[he]={},loc[he],own J,kd[hl],xr;M z4[hl]V qv[hl][hl],dz[hl],ko[hl],xd,j6;ll po[hl],pp[hl]R pi[hl];Job vx[hl];Ed wh[hf*(h9+8)];Line Xh[hf],u8[hf];Back c6[hl][hf];Band(){RNG gen(212733)Zi K&x:z4)x=gen.qm();}Y w Yg)E{Zj e=qb[a][b]W5(e&Yt*xd-(e V9*X8 Wu cf(Kg,S l,S r,O yh){j6=Vd;xd=Xq*Xv;S m=0;Vr(own,N,-Hh i=l;i<r;T j=Je;Yu j<r&&!brk[j-1])++j;Job&z=vx[m++];z.at=i;z.to=j;i=j;}xr=m;if(yh)Jp(vx,vx+m);po[0]=pp[0]=pi[0]=0;Ym<m;i++Wv&z=vx[i]R a=z.at,b=z.to;S u9=0,xv=N;Ud Vj=Y7;own[u]=i;u9=F u9,U8-k+a);xv=Z xv,Uh-k+a);}z.xa=b-a;z.ds=yh?r-xv-z.xa:u9-l;z.fc=yh?r-u9-z.xa:xv-l;z.o=Vq;z.p=Vu X yh)V5(z.o,z.p);z.kj=I[yh?Hj:a];z.zi=I[yh?a:Hj];po[Je]=po[i]+z.o;pp[Je]=pp[i]+z.p;pi[Je]=pi[i]+z.xa;kd[i]=i;}sort(kd,kd+m,V2 W6 vx[i].fc<vx[j].fc;});Ym<m;i++)vx[kd[i]].qh=i;S q7=l?I[l-Kl,qm=r<N?I[r]:N;vx[m].zi=yh?qm:q7;vx[m].kj=yh?q7:qm;K eu=[&]Wm yh?w(b,a):w(Uy;}L a=0;a<=m;a++Vj
=vx[a].zi,b=a==m?0:a+1,v=vx[b].kj;Y z=eu(Wa;ko[b]=z;dz[a]=(u==N||v==N)?z*.5:((1-dt)*.5*(z+(yh?vp[u]-pc[v]:pc[u]-vp[v]))+dt*(yh?vp[u]:pc[u]));}Ym<=m;i++){Job&d=vx[i];d.ep={};d.zz={}X i<m)Ys=d.at;k<d.to;k++Wi=Y7 L a:(yh?xz[v]:zz[v])U0 own[a]>=0&&own[a]!=i)d.zz.t9(own[a]);}Y jz[h9]R nn=0,ind[h9]R k=i==m?0:Je;Yo<=m;j++Uk zk=eu(d.zi,vx[j].kj)-ko[j]+dz[j?j-1:m]-dz[i];qv[Up=zk/j6;if(zn&&j!=m&&j!=i&&j!=k Uk ns=yh?kc(vx[j].kj,d.zi):kc(d.zi,vx[j].kj)X ns>.01)zk+=.12*j6*ns C j==m||j==i||j==k Vx z=zk-disp*j6*(.014*abs(pi[k]-pi[j])+.2*Z 4,F{0,vx[j].ds-pi[k],pi[k]-vx[j].fc}))Qa nn==mz&&jz[nn-1]>=z Xa t=Z nn,mz-1);Yu t&&jz K3<z)jz[t]=jz K3,ind[t]=ind K3,--t;jz[t]=z;ind[t]=j;nn=Z nn+1,mz);}Yo<nn;j++)d.ep.t9(ind[j]);}}Zx np(Zw,X7,S l,S r,O yh,Y ky){cf(s,qw,l,r,yh)R m=xr;Line*x=Xh,*y=u8;x[0]={qt(m),qt(m),0,m,0,0}R n=1,qi=-1,ix=Wl xv=1.e-12,u9=-1.;S w1=0,id0=-1;Y ev=rm*j6*(.4+1.2*Wg),eta=wz*j6*1.7*Wg V ny=je*q2/j6;ev/=j6;eta/=j6;Ym<4096;i++)dw[i]=eta*u3[X9 Xi];Yf<m&&n;k++U!(k&3)Kx>ky)Yw S e6=0;k3++R y3[256]={}V floor=u9-es;vw d3={~qt(k+1).a&qt(m).a,~qt(k+1).b&qt(m).b};Yo<n;j++Wv&t=x[j];vw a=t.y8;S w=kd[t.e3.Vi()],y4=vx[w].fc,at=t.tm;if(y4<at Xa v=t.zi;vw u7={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u7.qk();vw vh=(u7|vx[v].ep)&a;S kw=u7.Vi(Qa kw+1<m&&a.has(kw+1))vh.t9(kw+1)X y4==at)vh={},vh.t9(w);Yu vh T i=vh.pop()Q4&z=vx[i]X z.ds>at||z.fc<at||(i!=w&&y4<at+z.xa)||(z.zz&a)Xa g=gaps+S(i&&a.has(i-1))+S(a.has(Je))-Q6(g>fd)H ll hk=Jt(i!=kw){vw b=a&qt(i);Yu b Vj=b.Vi()R e;if(u<64){ff kt=(~b.a)&(Qg<<u)X kt){e=Xc(kt);b.a&=(Qg<<e)Ux{e=64;b.a=0;}}Yl{ff kt=(~b.b)&(Qg<<(u-64));e=64+Xc(kt);b.b&=(Qg<<(e-64));}hk+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qv+qv[v][i]-hk*ny;vw bp=a;bp.del(i)X bp.a==d3.a&&bp.b==d3.b Uk qr=d+qv[i][Ue X qr>xv)xv=qr,qi=k,w1=j,id0=i;}M h=t.hash^z4[i]R b=(h+z4[i]*13585u)Qe;Y fit=d-ev*g+dw[X9&Q2]X fit<floor&&n>qp/2&&h!=0 Xa e;if(e5[b]==k3&&wh[loc[b]].code==h&&wh[loc[b]].vx==i){e=loc[b]X d<=wh[e].ef)H y3[m0[e]]--Ux e5[b]=k3,loc[b]=e=e6++R bin=84+S(Xo(fit-u9)*bins,-84.,171.));y3[bin]++;m0[e]=bin;wh[e]={d,fit,h,j,(Xm)i};}}S fd=qp,vy=255;Yu vy>0&&fd>y3[vy])fd-=y3[vy--]X e6>=qp)u9+=(vy-84)/bins;Yl u9=F-2.5,u9-.2);n=0;Yz<e6&&n<qp;a Wj b=m0[a]X b<vy||(b==vy&&--fd<0)Xa j=n++Q4&c=wh[a]R i=c.vx;K&z=vx[i]Q4&t=y[j];t=x[c.src];c6[k][j]={(Xm)c.src,(Xm)i};t.qv=c.ef;t.y8.del(i);t.e3.del(z.qh);t.tm+=z.xa;t.zi=i;t.hash=c.code;}V5(x,y)C qi>=0 T ids[hl];ids[qi]=id0;ix=w1;Ys=qi-1;k>=0;k--Wv z=c6[k][ix];ids[k]=z.vx;ix=z.er;}K p=I;Yp=yh?r-pi[qi+1]:l;Yf<=qi;k++Wv&z=vx[ids[yh?qi-k:k]]L j=z.at;j<z.to;j++)p[a++]=Hk]C!q5(p))Q;if(z2(p)>B)je=Z 32.,je*1.35);Yl{je=F 1.,je*.91)X mc(p)>s.h8()+1.e-12)s.jk(p),Vm}}}Zx tu(Zw,X7,Y ky){Yu Zs<ky Wv[l,r]=mu(s,qw)R a=r-l;np(s,qw,l,l+a,Y8(2),ky);}}};Y3 d4(Zw,Qc){D>yf(N),w2(N);O vi=Yv Yu vi Kx<qh){vi=Zl Yz<N Kx<qh;a++)P xa=1;xa<=4;xa++)P dir=0;dir<2;dir++)P d=1;d<N;d++){Jr;V8=Jt(dir==0){Jx=a+xa;Xp=V7+d-1 Ux{V7=a;Xp=a+xa-1;G=a-d C G<0||Xp>=N||V7>Xp)Yw xn(Hu&&jm(Xu){xh(Xu;vi=Yv}Xb Zs>=qh)Yw V3 T fs=N,lp=-1;Wh:xz[Ky])fs=Z fs,X0)L u:zz[Ky])lp=F lp,U1);yf[i]=fs;w2[i]=lp;}Yz+2<N Kx<qh;++a T x=Hi],cMax=Z{Wk,hi[x],yf[a]-1})L c=a+2;c<=cMax;++c T y=Kf]X lo[y]>a||w2[c]>=a)H Jr{};V8=1;Jx=-1;Xp=c;u0(Hu&&va(Xu){xh(Xu;vi=Yv Yw}}}}Vm}Y3 x8(qd&jf,Uz&ja){qd jg;jg.jk(ja);O d5=jf.qr>B?jg.qr<jf.qr:jg.qr<=B&&jg.h8()>jf.h8()+Ua;if(d5&&q5(ja)){jf=Jd(jg);ql(jf);}Js w3(Zw,X7,S zj,S q3
,Y k4){Zr c7{D>vj,w4;Zh<ll>x6{0};}xs[2];D>c8(N,-1),jz(N,0)R q6=0;Vw fe=1+Y8(6)L k=zj;k<q3;T ky=Z q3,k+1+Y8(fe))Zi;k<ky;++k Wi=Y7;c7&c=xs[q6];c8[v]=q6;c.vj.W8;jz[v]=S(c.vj Z4);c.x6.Zk c.x6.Wy()+U9);}q6^=1 C Qq.Xd)Q;P d=0;d<2;++d)Wh:xs[d].vj T y5=0;U4 U0 c8[u]==1-d)y5=F y5,jz[u]);xs[d].w4.Zk y5);}Vw n0=Kn Z4,n1=Qq Z4,um=2*(n1+1);Xx q8=-1e100;Ke>dp((n0+1)*um,q8);Zh<M char>z6(dp Z4,0);Vw q7=Xj(zj-1),u8=Xj(q3);Xx m1=Wp;K eu=Yj u,Uo m1*sv(Wa-X1(Wa;};dp[0]=dp[1]=0;Ym<=n0;++i)Yo<=n1;++j T x7=i*um+2*j,k=zj+i+j;if(dp[x7]==q8&&dp[x7+1]==q8 Xa prev0=i?Kn[i-1]:q7,prev1=j?Qq[j-1]:q7;ll y9=L0+Yh[zj]+xs[0].x6[i]+xs[1].x6[j]L d=0;d<2;++d T h=d?j:i,other=d?i:j;E c7&c=xs[d]X h==S(c.vj Z4)||c.w4[h]>other Xa v=c.vj[h]X k<Vf||k>X6 Vx f0=dp[x7]+eu(prev0,v),f1=dp[x7+1]+eu(prev1,v)R v9=d?x7+3:x7+um;dp[v9]=F f0,f1)-k4*Y(y9*Un)/B;z6[v9]=f1>f0;}}S i=n0,j=n1,off=i*um+2*j;S d=dp[off+1]+eu(Qq.Wy(),u8)>dp[off]+eu(Kn.Wy(),u8);D>p=I;Ys=q3-1;k>=zj;--k T kz=z6[i*um+2*j+d];Ql=d?Qq[--j]:Kn[--i];d=kz;}x8(s,p);Js ke(Zw,X7,S qp,S ew,Y k4,Qc){Zr ex{S Kb,U6,un,vt;ll x6,qf;};Zh<ex>xr;D>w1(N)Vh T b=He,a+1+Y8(ew));ex u{a,b,0,N,Vq,Vu}L h=a;h<b;++h Wi=I[h];w1[v]=xr Z4;u.un=F u.un,Vf-(h-a));u.vt=Z u.vt,X6-(h-a));}xr.Zk u);a=b;}Vw n=xr Z4;qp=Z qp,n);Vw ty=1<<(qp-1),xq=2*qp,ju=ty*xq;Xx q8=-1e100;D>d6(n*qp,0)L Xh=0;Xh<n;++Xh)Km<qp&&Xh+t<n;++t){E ex&u=xr[Xh+t]L h=u.Kb;h<u.U6;++h)P p:zz[I[h]]T nz=w1[p]X nz>=Xh&&nz!=Xh+t)d6[Xh*qp+t]|=1<<(nz-Xh);}}Xx xd=Wp;Ke>bk(n*(4*qp+1))L a=0;a<n;++a)P b=Jq,a-2*qp);b<Z n,a+2*qp+1);++b T x=I[xr[a].U6-1],y=I[xr[b].Kb];bk[a*(4*qp+1)+2*qp+b-a]=xd*sv(x,y)-X1(x,y);}Ke>dp(ju,q8),qm(ju);Zh<M Xm>Wy((n+1)*ju);D>qk(ty),y6(1<<qp)L m=1;m<ty;++m)qk[m]=qk[m>>1]+(m&Hh m=1;m<(1<<qp);++m)y6[m]=(m&1)?1+y6[m>>1]:0;dp[qp-1]Qy ks=0;ks<n;++ks U(ks&7)Qx Kx>=qh)Q;fill(qm.Z1,qm.Uw,q8)L m=0;m<ty;++m T Xh=ks-qk[m]X Xh<0||Xh>=n Xa kf=m<<Q6(n-Xh<qp&&(kf>>(n-Xh))Xa qx=xr[Xh].Kb;ll y9=L0+Yh[qx]L kt=kf;kt;kt&=kt-1){E K&u=xr[Xh+Vs(kt)];qx+=u.U6-u.Kb;y9+=u.x6 V6 kh=((1<<Z qp,n-Xh))-1)&~kf Zi;kh;kh&=kh-1 T t=Vs(kh),b=Xh+t X(d6[Xh*qp+t]&~kf)||qx<xr[b].un||qx>xr[b].vt Xa w5=kf|(1<<t),kq=y6[w5],v9=(w5>>(kq+1))*xq+qp+t-kq;Y qi=q8;S ko Qy z=0;z<xq;++z Uk v4=dp[m*xq+z]X v4==q8)H Yp=Xh+z-qp;if(a>=0)v4+=bk[a*(4*qp+1)+2*qp+b-a]X v4>qi){qi=v4;ko=m*xq+z;}Xb qi==q8)H qi-=k4*Y(y9*xr[b].qf)/B;if(qi>qm[v9]){qm[v9]=qi;Wy[(ks+1)*ju+v9]=ko;}}}dp.V5(qm)V6 z=max_element(dp.Z1,dp.Z1+xq)-dp.Z1 X dp[z]==q8)Q;D>p(N)R U6=N;P ks=n;ks>0;--ks T Xh=ks-qk[z/xq],nz=Xh+z%xq-qp;E K&u=xr[nz];U6-=u.U6-u.Kb Jc(Qi+u.Kb,Qi+u.U6,p.Z1+U6);z=Wy[ks*ju+z];}x8(s,p);Js w6(Zw U N>18||Vl<=B)Q;Vw J9=1<<N;Zh<ll>y9(J9,L0),qi(J9,B+1);Zh<M char>z6(J9);D>y5(N,0)Qm)P p:zz[v])y5[v]|=1<<p;qi[0]Qy zw=0;zw<J9;++zw U zw)y9[zw]=y9[zw&(zw-1)]+hh[Vs(zw)]X qi[zw]>B Xa qx=Hd(zw)L zj=(J9-1)^zw;zj;zj&=zj-1 Wi=Vs(zj)X(y5[v]&~zw)||qx<Vf||qx>X6)H ll qr=qi[zw]+y9[zw]*Un+U9*t3[v]R v9=zw|(1<<v)X qr<qi[v9]){qi[v9]=qr;z6[v9]=v;}}Xb qi.Wy()<=B){D>p(N)R zw=J9-1;Ys=Wk;k>=0;--k){Ql=z6[zw];zw^=1<<Ql;}s.jk(p);Vm}}CW Ws w7(Zw,Qc){D>ja(N),y5(N)Qm)U4)y5[v]|=1<<u;M uk=0;O y7=Zl K e8=[&](K&&self,Qb,S zw,ll y9,ll qr,Y g,Y e)->Zx{if((++uk&Q2)Qx Kx>=qh)y7=Yv if(y7||qr>B)Q;if(k==N Uk f=ma(g)-Y(qr)/B-.002*e;if(f>x4){s.jk(ja);Vm}Q;}V0 U0!(zw&(1<<v))&&X6<k)Q;V0 U(zw&(1<<v))||(y5[v]&~zw)||Vf>k Xa zi=k?ja[k-1]:-1;ja[k]=v;self(self,k+1,zw|(1<<v),y9+U9,qr+Un*y9+t3[v]*U9,g+sv(K1,e
+rv(K1);}};e8(e8,0,0,L0,0,0,0)W5!y7;Js uw(Zw,Qc U N<=10||Zs>=qh)Q;Zh<D>>hk(N+1);Zh<ll>tz(N+1,L0)R ey=0;Yf<=Qn){V0 U X6<k)tz[k]+=U9;Xl Vf<k&&X6>=k)hk[k].W8;}ey=F ey,Vv hk[k]Z4)X ey>20)Q;}Zh<D>>uo(N+1,D>(N,-1));Yf<=Qn)P Qp<Vv hk[k]Z4;++b)uo[k][hk[k][b]]=b;K w8=[&]Q3 xd,Y qf)->D>{Zr St{Zj zw;Xg zi;Y v4;S z6;};Zh<Zh<pair<Xg,Xg>>>v5(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,.0,-1});Y4 d7=1<<20,m2=24000;Zh<Zp>d8(d7,Qg);D>ez(d7,-1),pg;pg.reserve(16384);Yf<Qn U(k&7)Qx Kx>=qh)Q{}R v6=0,ki=-1;D>elig;V0)if(Vf<=k&&X6>=k){elig.W8 X X6==k U uo[k][v]>=0)v6|=1<<uo[k][v];Yl ki=v;}}S szK=Vv hk[k]Z4,t0[22]L Qp<szK;++b)t0[b]=uo[Ue[hk[k][b]];Zr EI{S v,ob,nb;Zj cg;};Zh<EI>einf;Wh:elig){O blk=Zl Zj cg=0;U4 U Uh<k Xa bu=uo[k][u]X bu>=0)cg|=1u<<bu;Yl{blk=Yv Yw}Xb!blk)einf.Zk{v,uo[k][v],uo[Ue[v],cg});}K&curL=lay[k&1]Q4&vk=lay[!(k&1)];vk.clear()L qx:pg){d8[qx]=Qg;ez[qx]=-1;}pg.clear()L si=0;si<Vv curL Z4;++si){E St&st=curL[si];Zj c9=W7 v6&~st.zw;S ga=Hd(c9)+(ki>=0?1:0)X ga>1)H ll y9=tz[k];Zj mm=st.zw,proj=0;Yu mm T b=Vs(mm);mm&=mm-1;y9+=hh[hk[k][b]]R nb=t0[b]X nb>=0)proj|=1u<<nb;}for(E K&ei:einf Wi=ei.v;if(ei.ob>=0&&((st.zw>>ei.ob)&1u)U3 ga==1 U ki>=0 U v!=ki)H}Xl ei.ob<0||!((c9>>ei.ob)&1u))H Xb(ei.cg&~st.zw)!=0)H Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)V lk=st.zi>=0?(xd*sv(st.K1-X1(st.K1):.0;Y nv=st.v4+lk-qf*Y(y9*Un+U9*t3[v])*q2;Zp z4=((Zp)nm<<10)|(Zp)(v+1)R h=U7 z4*J2)>>(64-20));Yu d8[h]!=Qg&&d8[h]!=z4)h=(h+1)&(d7-1)X d8[h]==Qg){d8[h]=z4;ez[h]=Vv vk Z4;pg.Zk h);vk.Zk{nm,(Xg)v,nv,si})Ux{S ix=ez[h]X nv>vk[ix].v4){vk[ix].v4=nv;vk[ix].z6=si;}}}Xb vk.Xd)Q{}X vk Z4>m2){Ui(vk.Z1,vk.Z1+m2,vk.Uw,[](E St&a,E St&b W6 a.v4>b.v4;});vk.V4(m2);}v5[Ue.reserve(vk Z4)Zi K&v:vk)v5[Ue.emplace_back(v.zi,v.z6);}K&fin=lay[N&1]X fin.Xd)Q{}R bi Qy i=1;i<Vv fin Z4;++i)if(fin[i].v4>fin[bi].v4)bi=i;D>ord(N)R ci=bi;Ys=N;k>=1;--k){ord[k-1]=v5[k][ci].Vi;ci=v5[k][ci].Xf;Kw ord;}V qf=1.;P it=0;it<5 Kx<qh;++it Uk xd=1./F 1.,vm+(Wb?s.hg:x3.hg))Q4 p=w8(xd,qf)X p.Xd)Yw ll c=z2(p)V d9=x4;x8(s,p)X c>B)qf=Z 1e6,qf*2.5+.5);Xl qf>1.)qf=F 1.,.5*(1.+qf));Xl it>=1&&fabs(x4-d9)<Ua)Yw}}S main(){T_START=CK::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xx TL=atof(envs("ROUTE_TL","4.75"));RNG qw(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);ni();N W1;L0=zs();B=zs();Qv.V4(N);hh.V4(N);jy.V4(N);t3.V4(N);vm=0;Xs){Qv[i]=fg();hh[i]=zs();jy[i]=zs();t3[i]=zs();vm+=Qv[i];ph+=jy[i]*L0+hh[i]*t3[i];}SR.assign(Zt)N*N,0)J1[i]=Z ux(),100000u)J1[i]|=Z ux(),1000u)<<17;S hl W1;xz.Ul,{});zz.Ul,{})L e=0;e<hl;e++Vj W1-1,v W1-1;xz[u].W8;zz[v].Zk u);}lo.V4(N);hi.V4(N);Xs){lo[i]W1-1;hi[i]W1-1;}h3=vm+100.*(Wk);q2=1./Q3)B;vn();Xs)fh[i]={S(hh Qz,Jf}V t1=0;Yz<N;a++Uk m Qy Qp<N;b++)m=F m,sv(Uy);t1+=m;}pw=F 1.,vm+.7*t1);rb=.15;mk();kx(1./pw);xo();K5>kl;D>e0=ku([](S,Uo zr(v);}Qa e0.Xd||!q5(e0)){Vc none(N,0);e0.clear();nj(none,0,&e0);}Hp"edf",e0}Qa N>1)Hp"sidney",jh(wd(Z Kz.14,Zs+.55)))}Qa N>1)Hp"nn",ku([](S zi,Uo zi<0?1e-9*zr(v):fm(K1;})})V jj=Jt(N>1&&N<=600)Hp"cc",jh(p3(jj))}Qa N>10)mf(kl,qw,Kz.13);qd k9;O e1=Zl Y yg=-Ya;ll xg=numeric_limits<ll>::F)Zi K&[name,p]:kl U!q5(p))H ll c=z2(p)V f=mc(p);O e2=!e1||(c<=B&&(xg>B||f>yg))||(c>B&&xg>B&&c<xg)X e2){k9.jk(p);e1=Yv yg=f;xg=c;}Xb!e1 U!q5(e0))Q 1;k9.jk(e0);}ql(k9);O exact=N<=10&&w7(k9,Kz.8)X N>=2&&!exact){w6(k9);uw(k9,Z Kz.25,Zs+.45)Qa k9.qr>B){ke(k9,qw,7,1,1e10,Kz.2)L vb=0;vb<8&&k9.qr>B
Kx<Kz.18;++vb)w3(k9,qw,0,N,1e6)L t2=0;k9.qr>B Kx<Kz.96;++t2){qd zy=k9;if(t2%3==1){E K&p=kl[Y8(kl Z4)].Xf;if(q5(p))zy.jk(p);}wo(zy,qw,Z Kz.96,Zs+Kz.065)Qa zy.qr<k9.qr)k9=Jd(zy)X k9.qr>B)ke(k9,qw,7,1+Y8(5),1e10,Kz.96);}}ql(k9);{S up=0;V3)up+=hi[i]-lo[i];xm.j3=up>.26*N*N&&hl<2*N;Y ug=N>=150&&up>.22*N*N&&hl<3*N?.91:.82;ek(k9,qw,Kz(N<50?.962:ug),.7);k9=Wb?k9:x3;if(N>=50&&!Wb Uk tm=Zs X Hn)ww.tq(k9,Z Kz.945,tm+Kz.05));uv()V preBF=x4;Ze Band w;w.tu(k9,qw,Kz.98)X Hn&&x4>preBF+Ua Kx<Kz.990){k9=x3;ww.tq(k9,Z Kz.992,Zs+Kz.015),Jq,Hn-960));}}}qd s=Wb?k9:x3;d4(s,Kz.994)X!Wb Kx<TL){s=x3;d4(s,TL);}}Uz&uq=(!Wb&&q5(x3.p)&&z2(x3.p)<=B)?x3.p:k9.p;string buf Uu){buf+=to_string(uq[x9?Wk-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)W5 0;}
