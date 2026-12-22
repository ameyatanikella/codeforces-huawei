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
#define J for(int
#define S int
#define Q return
#define Ze static
#define G continue;
#define P const
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define X ;if(
#define Zm false;
#define M unsigned
#define F auto
#define Zp uint64_t
#define T s.p
#define Zr struct
#define Zs elapsed()
#define Zt (size_t
#define E [505]
#define Zv size_t
#define Zw qd&s
#define H bool
#define Zy i=0;i
#define Zz void
#define Z0 begin()
#define Z1 u=0;u<N;u++)
#define Z2 v=0;v<N;
#define Z3 .size()
#define Z4 inline
#define Z min(
#define U ){S
#define W Q Zm
#define O Zh<S
#define Z9 numeric_limits<Y>::infinity()
#define Ya Q true;
#define Yb P Zw,P qx&m
#define Yc P Zw
#define Yd Zw,P qx&m
#define Ye J Zy<N;i++)
#define Yf J k=0;k
#define Yg J Zy
#define Yh [&](S
#define Yi (S a,S b
#define Yj s.PO
#define Yk J j=0;j
#define Yl S a=m.a,b=m.b,c
#define Ym else
#define I ){if(
#define R ;S
#define Yp s.PP
#define L ;J
#define Yr S a
#define Ys s.q1
#define Yt J k
#define Yu 524287)
#define Yv while(
#define Yw sizeof(S)
#define Yx true;
#define Yy break;
#define Yz Y qe,Y qa
#define Y0 a=m.a,b=m.b,c
#define Y1 J a=0;a
#define Y2 Yv IN[IP]>='0'&&IN[IP]<='9'
#define K max(
#define Y4 Ze Zz
#define Y5 Ze Z4
#define Y6 T[k]
#define Y7 qw.qh
#define D ;}if(
#define Y9 constexpr S
#define Xa }if(
#define Xb __builtin_ctzll
#define Xc empty()
#define Xd )G S
#define Xe second
#define Xf int16_t
#define Xg front
#define V ;Y
#define Xi IN[IP]
#define Xj clamp(
#define Xk Ym if(
#define Xl Ze S
#define Xm s.qp
#define Xn &65535
#define Xo J Z2 v++
#define Xp ;}Ze
#define Xq 131071)
#define Xr .001
#define Xs Ze Y
#define Xt P Y
#define Xu )P{Q
#define Xv s.at
#define Xw u][v]
#define Xx m.c
#define Xy short
#define Xz .002*rv
#define X0 Ys[v]
#define X1 T[i
#define X2 s,m)
#define X3 >>17)
#define C m.a
#define X5 hi[v]
#define X6 RNG&qw
#define X7 .000002
#define X8 qw.qn()
#define X9 copy_n
#define Va r.qh
#define Vb qj.qk
#define Vc Zh<char>
#define Vd Xr+38*Z.01,Xm)
#define Ve qo+=m.dC;s.Gi+=m.ur
#define Vf s,m
#define Vg lo[v]
#define Vh x=T[a],y=T
#define Vi L a=0;a<N;
#define Vj first
#define Vk s.qo
#define Vl Yg<N;i++U
#define Vm (IN[IP++]-'0')
#define Vn U u
#define Vo ++U
#define Vp ql(s);
#define Vq s.Ei+=m.us;s.ku();
#define Vr P S
#define Vs Zw,qc&w
#define Vt Yj[b]-Yj[a]
#define Vu fill_n
#define Vv __builtin_ctz
#define Vw Yp[b]-Yp[a]
#define Vx swap
#define Vy )G Y
#define Vz qe,qa
#define V0 J Z2++v
#define V1 T.data()
#define V2 Yh i,S j
#define V3 Yg<N;++i
#define V4 qj.qn[u]
#define V5 ;}S
#define V6 (S)
#define V7 resize
#define V8 m.x3
#define V9 >>19)
#define Ua 1e-12
#define Ub Y5 H
#define Uc Yt=a;k<b;k++
#define Ud ){Y
#define Ue k+1]
#define Uf memcpy(
#define Ug hi[u]
#define Uh nth_element
#define Ui end()
#define Uj assign(N
#define Uk Xx+1
#define Ul qc::qu
#define Um jw[v]
#define Un S v){Q
#define Uo i][j]
#define Up 1ULL<<
#define Uq >>32)
#define Ur memmove(p
#define Us Yh a,S b
#define Ut v:x2[u]
#define Uu ;Yf<N;k++
#define Uv m.dC
#define Uw m.b
#define Ux P O>
#define Uy )if(
#define Uz a,b)
#define U0 ;}Ym
#define U1 r.qn()
#define U2 J u:z8[v]
#define U3 size
#define U4 0;Y
#define U5 S((
#define U6 lo[u]
#define U7 hg[v]
#define U8 u,v)
#define U9 xw.p.Xc
#define Wa Yg<x.n;i++
#define Wb Vs,RNG&r,Y zk,Yz
#define Wc T[g-1],v=T[g]R
#define Wd N-1
#define We qw.ni()
#define Wf Yi){Q(a<0||b<0)?
#define Wg J v
#define Wh )G if(
#define Wi a<0||b
#define Wj s,qw,m
#define Wk s.zq(C,Xx);
#define Wl 1./K 1.,vn+s.hf)
#define Wm x=T[p1],y=T[p2
#define Wn J Z1
#define Wo W S
#define Wp T.Z0
#define Wq Xr*Xm
#define Wr P Zj hk=0x1FFFFu;m.ur=U5 n1&hk
#define Ws back
#define Wt ;Q
#define Wu m.ur
#define Wv m.us
#define Ww Ys[u]
#define Wx =V6 zw()
#define Wy Xo)if(y4[v]
#define Wz jp(Vf,1,qe)
#define W0 y==x||y==x+1)W
#define W1 Vz,ze-1)){v3.tq
#define W2 reverse
#define W3 (Zj)
#define W4 Zk v)
#define W5 ;}Zz
#define W6 ){F
#define W7 S k
#define W8 E E
#define W9 >>16
#define Qa ~0ULL
#define Qb template<class
#define Qc i+1
#define Qd w.qs
#define Qe q8&&qf
#define Qf j4.qv
#define Qg p[k]
#define Qh L Z2++v
#define Qi N;++k
#define Qj pair<S,S
#define Qk b=0;b
#define Ql xu[1].vk
#define Qm U p1=C,p2=Xx
#define Qn sv(Uz*Xm-Xz(Uz
#define Qo U Y0=m.j,d=Uk
#define Qp Ys[yh[Va(jc)]]
#define Qq ;Wv=U5 n1 X3+(n2 X3+(n3 X3
#define Qr Wv+=U5 t X3+(z X3)-U5 l X3
#define Qs )X
#define Qt ;F
#define Qu Z 1.,
#define Qw =0;J
#define Qx [i])
#define Qy K 0.,yr.xa-wz)-vu-1.e-12
#define Qz zm*.075*.25*x0*pow(2./.075
#define Q0 ==0
#define Q1 (Y
#define Q2 1;if
#define Q3 T[j
#define Q4 w.qv
#define Q5 X1-1]
#define Q6 ]X v<0)W
#define Q7 Yc,RNG&r,qx&m
#define Q8 v=0;Y2)v=v*10
#define Q9 Zi Zv Zy<q Z3;i++)for(F
#define Ja qx m X!kg(Wj)Vy d=jp(Vf
#define Jb T0*pow(Tend/T0,q6)*exp(nh
#define Jc {Q
#define Jd Ze O
#define Je Y5 Y
#define Jf S(jw Qx,Xf(lo Qx,Xf(hi Qx
#define Jg Y qi
#define Jh ;copy
#define Ji ;}Y
#define Jj std::move
#define Jk qb[Xw
#define Jl p+x,Yw*y)
#define Jm ;Zj e=qb[x][y
#define Jn -U5 o1 X3+(o2 X3+(o3 X3
#define Jo Uw-C,y=Uk-Uw,t E X x
#define Jp jd>=0?jd:uc[X8&4095]/zk
#define Jq sizeof
#define Jr }CW Y4
#define Js 0;if
#define Jt };Zr
#define Ju zn&4096
#define Jv C=a;Uw
#define Jw Zi Zv Zy<Zt)N*N;i++)SR
#define Jx 0x9e3779b97f4a7c15ULL
#define Jy -Yj
#define Jz w.zb(m)
#define J0 SR[Zt)a*N+b]
#define J1 .wh(s,a,c,e)
#define J2 Yb U Y0=Xx,gl=b-a,gm
#define J3 Wu+=U5 t&Xq+(z&Xq)-U5
#define J4 end
#define J5 __builtin_popcountll
#define J6 begin
#define J7 Ze H
#define J8 -Yp
#define J9 K 0
#define Ka Zh<Y
#define Kb 0;S
#define Kc T[c
#define Kd Yc,X6
#define Ke qe=1.
#define Kf Yu-S
#define Kg V9-S
#define Kh qe*qy
#define Ki jw[u]
#define Kj 1]:N
#define Kk zq(0,Wd)
#define Kl J t=0;t
#define Km X!Q4)Vp Ya
#define Kn xu[0].vk
#define Ko w[Zt)a*n
#define Kp wl+(b-a)
#define Kq X7*v.e+v.ca
#define Kr w=0;w<he;w++
#define Ks u=0;u<N;++u
#define Kt t,Yw*x)U0{Uf t,Jl;Ur
#define Ku 56&15)<yg&&na)u=j2[(
#define Kv X1]
#define Kw TL*
#define Kx ;k++)
#define Ky zd,v)
#define Kz &&Vb>=4
#define K0 =Xv(Qc)
#define K1 [t-1]
#define K2 (zj&8191)Q0
#define K3 Zh<pair<string,O>>
#define K4 pe[x]+vq[y]
#define K5 ++va){V3 Ud qg=-1e6
#define K6 ;Wk s.Ve;Vq w.jq(Vf
#define K7 Q1)Gi*Xr;h8=Q1)Ei*Xr
#define K8 U5 o1&hk)+(o2&hk)+(o3
#define K9 {Uf t,p,Yw*x);Ur,Jl
#define Ha W V8=2;Jv=b;Xx=d-1
#define Hb ;J3 l&Xq+(h&Xq);Qr+
#define Hc __builtin_popcount
#define Hd }Q
#define He S u
#define Hf e.to
#define Hg 1)L
#define Hh T[a
#define Hi b-1
#define Hj i,j
#define Hk ww.n
#define Hl Zs>=qi
#define Hm kn.Zk{
#define Hn U3(xx)
#define Ho array<ll,3
#define Hp Yc,P qc&w
#define Hq vd.j6(s)
#define Hr x9(s);kx(s
#define Hs (k<64?a:b)
#define Ht i=Wd;i>=0;i--Vn=y6
#define Hu Vk+Uv,s.Gi+Wu,s.Ei
#define Hv I!(k&3)&&Zs>ky)Yy
#define Hw g[q[i]]Uy e.fh>Ua&&
#define Hx Uf p+y,Kt+y,p,Yw*x
#define Hy [i]-pe[j]:q0[Uo-vq
#define Hz ;Zj l=sr(x,v),h=sr
#define H0 ((v>=B0)-(u>=B0)))
#define H1 ve(B0-1,B0);v4(a-1
#define H2 s);xp();f4(qf);xd(
#define H3 V1+C,x=Jo<y)K9;Hx)
#define H4 ,z=sr(y,v)Hb(h X3)
Zr RNG{Zp s;explicit RNG(Zp x):s(x?x:88172645463325252ULL){}Zp qn(){s^=s<<13;s^=s>>7;s^=s<<17;Q s Ji ni()Jc(qn()>>11)*(1./9007199254740992.)V5 qh(S n)Jc V6(((qn()Uq*(Zp)W3 n)Uq;}};Ze P char*envs(P char*k,P char*d){P char*v=getenv(k)Wt v?v:d Xp Vc IN;Ze Zv IP=0;Y4 nj(){IN.V7(1<<22);Zv xv=0 Zi;;I xv==IN Z3)IN.V7(IN Z3*2);Zv r=fread(IN.data()+xv,1,IN Z3-xv,stdin)X r==0)Yy xv+=r;}IN.V7(xv);IN.Zk 0);}Y4 mb(){Yv Xi&&(Xi==' '||Xi=='\n'||Xi=='\r'||Xi=='\t'||Xi=='\v'||Xi=='\f'))IP++Xp ll zw(){mb();ll Q8+Vm;Q v Xp Zj ux(){mb();Zj Q8+W3 Vm;v*=1000;if(Xi=='.'){IP++;Zj zm=100;Y2){v+=zm*W3 Vm;zm/=10;}Hd v Xp Y fj(){mb()V Q8+Vm X Xi=='.'){IP++V f=.1;Y2){v+=Vm*f;f*=.1;}Hd v;}Xl N;Ze ll L0,B;Ze Ka>Qv;Ze Zh<ll>hg,jw,t8;Ze Zh<Zj>SR;Ze Zh<O>>x2,z8;Jd>lo,hi;Xs vn,h2;Y5 Zj sr Wf 0u:J0;}Je sv Wf.0:Q1)(J0&0x1FFFFu)*Xr;}Je rv Wf.0:Q1)(J0 X3*Xr;}Je mc(Y hf)Jc h2==0?.0:log(K vn+hf,Ua))Xp Y qy=1.;Je uy(Y hf,Y qp,Y dG I h2==0)Q.0;if(qp>1.||vn+hf+dG<1.)Q mc(hf+dG)-mc(hf)V x=dG*qp;if(x>=.05||x<=-.05)Q mc(hf+dG)-mc(hf)Wt x*(1.-x*(.5-x*(1./3.-x*.25)));}Je md(Y z Ud zc=z>-20.?z:-20.;zc=zc<.0?zc:.0;int32_t ks=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Uf&r,&ks,Jq r)V v=z>-20.?Q1)r:.0;Q z>=.0?1.:v Xp H zx;Ze ll pl;Ze ll z9(Ux&p){ll y5=0,c=pl;J a:p){c+=jw[a]*y5;y5+=hg[a];Hd c;}Y4 m7(Ux&p,ll&Gi,ll&Ei){Gi=Ei=0;Yf+1<N Kx{Zj v=SR[Zt)Qg*N+p[Ue];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y4 gc(Ux&p,Y&hf,Y&h8){ll Gi,Ei;m7(p,Gi,Ei);hf=K7 Xp Y me(Ux&p Ud hf,h8;gc(p,hf,h8)Wt mc(hf)-Q1)z9(p)/Q1)B-.002*h8 Xp H q5(Ux&p I(S)p Z3!=N)W O>q1(N,-1)Uu I Qg<0||Qg>=N||q1[Qg]!=-1)W q1[Qg]=k;}Wn{if(q1[u]<U6||q1[u]>Ug)W J Ut Uy q1[u]>=q1[v])W}Ya}Zr Data{S o,p;Xf e,l;};Ze Data fk E;Jd>y6;Xl pn=0;Ze Zh<Zp>pr,pd;Ub fl Yi)Jc(pr[Zt)a*pn+(b>>6)]>>(b&63))&1ULL;}Ub fm Yi){P Zp*da=&pd[Zt)a*pn],*ab=&pr[Zt)b*pn]L w=0;w<pn;++w)if(da[w]&ab[w])Ya W}Ub ps Yi)Jc a!=b&&!fl(Uz&&K lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!fm(Uz;Jr vo(){O>pt(N,0)L Z1 J Ut)pt[v]++;y6.clear();O>st;Wn if(!pt[u])st.Zk u);Yv!st.Xc Vn=st.Ws();st.pop_back();y6.Zk u)L Ut Uy--pt[v]Q0)st.W4 V5 he=(N+63)/64;pn=he;Zh<Zp>fn(Zt)N*he,0),e6(Zt)N*he,0)L Ht[i]L Ut){fn[Zt)u*he+v/64]|=Up(v%64)L Kr)fn[Zt)u*he+w]|=fn[Zt)v*he+w];}}Vl v=y6[i]L u:z8[v]){e6[Zt)v*he+u/64]|=Up(u%64)L Kr)e6[Zt)v*he+w]|=e6[Zt)u*he+w];}}pr=e6;pd=fn;F m8=[&](P Zh<Zp>&bs,He){O>uq;J Kr){Zp x=bs[Zt)u*he+w];Yv x U b=Xb(x);uq.Zk w*64+b);x&=x-1;}Hd uq;}L round=0;round<4;round++){H jh=Zm J Ht[i];O>d=m8(fn,u)X d.Xc)G O>hs;Wg:d)hs.Zk X5);sort(hs.Z0,hs.Ui)R qg=Ug Zi Zv k=0;k<hs Z3 Kx qg=Z qg,hs[k]-V6(k+1)Qs qg<Ug){Ug=qg;jh=Yx}}Vl v=y6[i];O>a=m8(e6,v)X a.Xc)G O>ls;J u:a)ls.Zk U6);sort(ls.rbegin(),ls.rend())R qg=Vg Zi Zv k=0;k<ls Z3 Kx qg=K qg,ls[k]+V6(k+1)Qs qg>Vg){Vg=qg;jh=Yx}Xa!jh)Yy}}J7 nk(P Vc&pw,S qz,O>*uq=nullptr){O>pt(N,0)L Z1 if(!pw[u])J Ut)pt[v]++;Zh<O>>mf(N+1);priority_queue<Qj>,Zh<Qj>>,greater<Qj>>>y7;F m9=Yh v,W7 I Vg<=k)y7.push({X5,v});Ym mf[Vg].W4;}L Z1 if(!pw[u]&&pt[u]Q0)m9(u,qz)L k=qz;k<N Kx{Wg:mf[k])y7.push({X5,v});mf[k].clear(Qs y7.Xc)W F[h,v]=y7.top();y7.pop(Qs h<k)W if(uq)uq->W4 L w:x2[v]Uy--pt[w]Q0)m9(w,k+1);}Ya}Qb fo,class gd>Jd>k4(fo pz,gd gf){O>p3(N),e1(N),zp;Vc pw(N)Qh){p3[v]=z8[v]Z3;++e1[X5];}Yf<Qi U qk=0,cj=k Zi;cj<N;++cj){qk+=e1[cj]X qk>=cj-k+1)Yy}S qg=-1,zd=k?zp.Ws():-1;Y qr=-Z9 Qh I pw[v]||p3[v]||Vg>k||X5>cj||X5<k Vy x=pz(Ky X x>qr){qg=v;qr=x;}Xa qg<0)Q{};zp.Zk qg);pw[qg]=1;--e1[hi[qg]]L v:x2[qg])--p3[v];
gf(qg);Hd zp Xp O>kt(P function<Y(S,S)>&pz)Jc k4(pz,[]V6{})Xp O>ji(Ux&np){O>jj(N)Uu)jj[np[k]]=k;Q kt(Yh,Un-Q1)jj[v];})Xp Y p4=1.;Je fp Yi)Jc sv(Uz-.002*p4*rv(Uz Xp Y zt(Un U7==0?1e18:Q1)Um/Q1)U7;}Zr ck{Zr h8{S to;Y fh;S yf;};Zh<Zh<h8>>g;O>d9,it;explicit ck(S n):g(n),d9(n),it(n){}Zz k5 Yi,Y c){g[a].Zk{b,c,V6 g[b]Z3});g[b].Zk{a,0,V6 g[a]Z3-1});}H bfs(S s,S t){fill(d9.Z0,d9.Ui,-1);d9[s]=0;O>q{s}Q9&e:Hw d9[Hf]<0){d9[Hf]=d9[q[i]]+1;q.Zk Hf);Hd d9[t]>=0 Ji e7(S v,S t,Y f I v==t)Q f;J&i=it[v];i<V6 g[v]Z3;i++){h8&e=g[v][i]X e.fh>Ua&&d9[Hf]==d9[v]+1 Ud d=e7(Hf,t,Z f,e.fh)Qs d>Ua){e.fh-=d;g[Hf][e.yf].fh+=d;Q d;}}Hd 0 Ji k6(S s,S t Ud f=0;Yv bfs(s,t)){fill(it.Z0,it.Ui,0);Yv Y d=e7(s,t,1e300))f+=d;Hd f;}Vc mg(S s){Vc p5(g Z3,0);O>q{s};p5[s]=1 Q9&e:Hw!p5[Hf]){p5[Hf]=1;q.Zk Hf);Hd p5;}};Jd>vz(P Vc&ta){O>zh(N,0)L Z2 v++Uy ta[v])U2 Uy ta[u])zh[v]++;priority_queue<pair<Y,S>>pq;Xo)if(ta[v]&&!zh[v])pq.push({zt(v),-v});O>uq;Yv!pq.Xc U v=-pq.top().Xe;pq.pop();uq.W4 L w:x2[v]Uy ta[w]&&--zh[w]Q0)pq.push({zt(w),-w});Hd uq;}CW Jd>y8(Jg){Vc y4(N,1)R k7=N;O>uq;Yv k7>0&&Zs<qi){O>tb;Wy){H ok=Yx U2 Uy y4[u]){ok=Zm Yy}if(ok)tb.W4 V5 y9=-1;Wg:tb)if(U7==0){y9=v;Yy}if(y9>=0){uq.Zk y9);y4[y9]=0;k7--;G}S td=tb[0]L v:tb)if(zt(v)>zt(td))td=v;Vc A(N,0);A[td]=1;Y vp=zt(td),zm=1;Wy)zm+=Um+vp*U7 L e8=0;e8<40;e8 Vo s=N,t=N+1;ck d(N+2)V q1=0;Wy Ud w=Um-vp*U7 X w>0){d.k5(s,v,w);q1+=w;}Xk w<0)d.k5(v,t,-w)L u:z8[v]Uy y4[u])d.k5(v,u,1e300)Ji f=d.k6(s,t)X q1-f<=1e-9*zm)Yy Vc zi=d.mg(s),hj(N,0)V sp=0,so=Kb gg=0;Wy&&zi[v]){hj[v]=1;sp+=Um;so+=U7;gg++D!gg||so<=0)Yy Y nl=sp/so;if(nl<=vp*(1+Ua))Yy vp=nl;A=hj;}O>part=vz(A)L v:part){uq.W4;y4[v]=0;k7--;}Xa k7>0)Wg:vz(y4))uq.W4 Wt uq;Jr mh(K3>&kn,X6,Jg){Zh<ll>wb(N*N),te(N)L Ks)V0){ll uz=K 0LL,U7*Ki-hg[u]*Um);wb[u*N+v]=uz;te[v]+=uz;}Xt gh[]={1,4,.3,12,2,.75,.1,30,1.5,6,.5,1000}Zi Y qe:gh I Zs>qi)Yy F jk=te;F qr=Yh zd,Un fp(Ky/p4-qe*Y(jk[v])/B+.04*We/N;}Qt gi=Yh u){V0)jk[v]-=wb[u*N+v];}Qt zp=k4(qr,gi)X q5(zp))Hm"joint",Jj(zp)});}}Jd>mi(P Ka>&w,S n,Y sign){Xt INF=Z9;Ka>u(n+1,0),v(n+1,0),mj(n+1);O>p(n+1,0),t9(n+1,0);Vc fr(n+Hg i=1;i<=n;i++){p[0]=i;S j0=0;fill(mj.Z0,mj.Ui,INF);fill(fr.Z0,fr.Ui,0);do{fr[j0]=1;S i0=p[j0],j1=U4 zu=INF;Xt*xx=&w[Zt)(i0-1)*n]L j=1;j<=n;j++Uy!fr[j]Ud k8=sign*xx[j-1]-u[i0]-v[j]X k8<mj[j]){mj[j]=k8;t9[j]=j0 D mj[j]<zu){zu=mj[j];j1=j;}}Yk<=n;j++Uy fr[j]){u[p[j]]+=zu;v[j]-=zu U0 mj[j]-=zu;j0=j1;}Yv p[j0]!=0);do{S j1=t9[j0];p[j0]=p[j1];j0=j1;}Yv j0);Hd p;}CW Jd>p6(Y&jl U n=N+1;Xt gj=-1e7;Ka>w(Zt)n*n,gj)Vi a++)J Qk<N;b++I!ps(Uz)G Ko+b]=fp(Uz;}Xo I Vg==0)w[Zt)N*n+v]=Js(X5==Wd)w[Zt)v*n+N]=0;}F p=mi(w,n,-1);O>ft(n)L j=1;j<=n;j++)ft[p[j]-1]=j-1;jl=0;Y1<n;a++)jl+=Ko+ft[a]];O>gk(n,-1)Qt cl=[&](){fill(gk.Z0,gk.Ui,-1)R c Qw s=0;s<n;s++Uy gk[s]<0 U x=s;Yv gk[x]<0){gk[x]=c;x=ft[x];}c++;Hd c;}R e9=cl();Yv e9>1 Ud qg=-Z9 R ba=-1,bb=-1;Y1<n;a++Ud wa=Ko+ft[a]]L b=a+1;b<n;b++Uy gk[a]!=gk[b]Ud g=Ko+ft[b]]+w[Zt)b*n+ft[a]]-wa-w[Zt)b*n+ft[b]]X g>qg){qg=g;ba=a;bb=b;}}}Vx(ft[ba],ft[bb]);e9=cl();}O>fa;J x=ft[N];x!=N;x=ft[x])fa.Zk x)Wt fa;}HX Zr qd{O>p,q1;Zh<ll>PO,PP;ll qo=0,Gi=0,Ei=U4 hf=0,h8=0,qp=1.;Zz ku(){hf=K7;qp=(vn+hf>=1.)?(1./(vn+hf)):2. W5 jb(Ux&perm){p=perm;q1.Uj,0);PO.Uj+1,0);PP.Uj+1,0);Kk;qo=z9(p);m7(p,Gi,Ei);ku()W5 zq(Yr,S c){Yt=a;k<=c Kx{q1[Qg]=k;PO[Ue=PO[k]+hg[Qg];PP[Ue=PP[k]+jw[Qg];}}Y h9(Xu mc(hf)-Q1)qo*qy-.002*h8 V5 at(W7 Xu(k<0||k>=N)?-1:Qg;}Jt qx{S x3=
0,a=0,b=0,c=0,ur=0,us=0,j=0;ll dC=0;};Y5 Zz jm(Yc,qx&m U Y0=Xx;S pa=Xv(a-1),x1=Hh],xb=T[Hi],y1=T[b],yc=Kc],nc=Xv(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wr)+(n2&hk)+(n3&hk))-K8&hk))Qq)Jn);ll OA=Vt,PA=Vw,OB=Yj[c+1]Jy[b],PB=Yp[c+1]J8[b];Uv=OB*PA-OA*PB;}Ub qt(J2=c-b+Q2(gl<=gm){Uc)J y:x2[Y6]U q=Ys[y]X q>=b&&q<=c)W}}Ym{Yt=b;k<=c Kx J x:z8[Y6]U q=Ys[x]X q>=a&&q<b)W}}Ya}Ub ut(J2=c-b+1;Uc)if(k+gm>hi[Y6])W Yt=b;k<=c;k++Uy k-gl<lo[Y6])W Q qt(X2;}Y5 Zz mk(Yd U*p=H3;Uf p,t,Yw*y);}Wk}Y5 Zz u0(Yc,qx&m Qm;S Wm],a=Xv(p1-1),b=T[p1+1],c=T[p2-1],d=Xv(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wr)+(n2&hk)+(n3&hk)+(n4&hk))-K8&hk)+(o4&hk))Qq+(n4 X3)Jn+(o4 X3);ll OM=Yj[p2]Jy[p1+1],PM=Yp[p2]J8[p1+1];Uv=(hg[y]-hg[x])*PM+hg[y]*jw[x]+OM*jw[x]-hg[x]*jw[y]-OM*jw[y];}Ub jy(Yb Qm,Wm]L z:x2[x]U q=Ys[z]X q>p1&&q<=p2)W}J z:z8[y]U q=Ys[z]X q>=p1&&q<p2)W}Ya}Ub k9(Yb Qm,Wm]X hi[x]<p2||lo[y]>p1)W Q jy(X2;}Y5 Zz fb(Yd){Vx(T[C],T[Xx]);Wk}Y5 S wc(X6 I N<=1)Q 1;Zp r=X8;Zj hi32=W3(r Uq,lo32=W3 r;S lim=(lo32<3435973837u)?Z Wd,12):(Wd)Wt 1+V6(((Zp)hi32*W3 lim)Uq Xp Zh<O>>zg;Jd>uu,jz;Xs pe E,vq E,q0 W8,ko,ml,p7;Xl ze;Xs cm W8,ra;Ze ll gn W8;Xl go E,fu E;Y4 mo(){Wn{S l=0,n=0;ll a E;Xo)if(u!=v I fl(U8||X5<=U6)++l;Xk!fl(v,u)&&Vg<Ug)a[n++]=U7*Ki-hg[u]*Um;}sort(a,a+n);ll*p=gn[u];p[l]=0;Yf<n;++k)p[l+Ue=p[l+k]+a[k]R x=go[u]=K l,U6),y=fu[u]=Z l+n,Ug);ll kv=*min_element(p+x,p+y+Hg k=x;k<=y Kx Qg-=kv;}Wn Xo U l=K go[u],go[v]-1),r=Z fu[u],fu[v]-1)X l>r){cm[Xw=1e5;G}F f=Yh k)Jc gn[u][k]+gn[v][Ue;};Yv l<r U m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Ym r=m;}cm[Xw=qy*f(l);}}Y4 kw(Y t){ko=.72;ml=.55;p7=.48;ze=4;J Ks)V0)q0[Xw=ps(U8?sv(U8*t-Xz(U8-ra*cm[Xw:-1e9;J va=0;va<ze;K5,Xe=qg;Yk<N;++j Ud q=va%2?q0[j]Hy[j]X q>qg)Xe=qg,qg=q;Xk q>Xe)Xe=q D qg<-10)qg=Js(Xe<-10)Xe=qg;Y&x=va%2?vq[i]:pe[i];x=.55*x+.45*(ml*Xe+(1-ml)*qg);}}}Y4 vb(Yc){J va=0;va<2;K5;Yk<N;++j I Ys[va%2?i:j]==1+Ys[va%2?j:i]Vy q=va%2?q0[j]Hy[j];qg=K q,qg)D qg<-10 Vy&x=va%2?vq[i]:pe[i];x=(x+qg)*.5;}}}Y4 xp(){zg.Uj,{})Vi++a W6&xx=zg[a]L Qk<N;++b)if(ps(Uz)xx.Zk b)R qk=Z 24,S(xx Z3));partial_sort(xx.Z0,xx.Z0+qk,xx.Ui,Yh x,S y)Jc q0[a][x]-ko*vq[x]>q0[a][y]-ko*vq[y];});xx.V7(qk);}uu.assign(Zt)N*24,0);jz.Uj,0)Vi++a){jz[a]=V6 zg[a]Z3 Jh(zg[a].Z0,zg[a].Ui,uu.Z0+Zt)a*24);}}Zr wd{S qn E[16];M char we E[16][16],xy E[16];Zz u1(){Ye Yk<qk;j Vo n=0;Yf<qk;k++Uy qn[i][k]>=0&&qn[i][k]!=qn[Uo)we[Uo[n++]=k;xy[Uo=n;}}S wf(S i,S j,M wg U n=xy[Uo;Q n?we[Uo[(wg*n)>>8]:j V5 qk=0,z3=0;Zz wh(Yc){V3)qn[Kv][z3]K0;z3=(z3+1)&15;qk=Z qk+1,16);u1();}};Ze wd qj;Xl zy E,z6 E;Xl wi E,j2 E,na;Xl rb,yg;Xs rc,kp;Y4 vr(Kd I N<4)Q;Xs ev E,fv E;Yg+1<N;++i U a=Kv,b=X1+1];ev[i]=Qn R fx=0;Yk<Vb;j++)fx+=qj.qn[a][j]==b;wi[a]=fx;ev[i]+=rc*(Xr+40*Xm)*fx/16.;fv[i]=ev[i];}na=0;wi[T.Ws()]=0;Yk<N;j++Uy wi[j]<rb)j2[na++]=j;S rd=((Wd)*58)/100;Uh(fv,fv+rd,fv+(Wd))V thr=fv[rd]R qz=0;V3 I Qc==N||ev[i]<thr||i-qz+1>=16||!Y7(16)){Yt=qz;k<=i;++k){zy[Y6]=i-k+1;z6[Y6]=k-qz+1;}qz=Qc;}}}Xl yh E,jc=0;Xs tf E;Y4 kx(Yc){Ze pair<Y,S>xa E;S n=0;Yf+1<Qi U a=Y6,b=T[Ue V v=Qn;xa[n++]={v-K v,tf[a])-p7*vq[b],a};}jc=K 1,Z n,N/10));Uh(xa,xa+jc-1,xa+n);Yg<jc;++i)yh[i]=xa[i].Xe Xp H kg(Kd,qx&m,M qf=0){Zp r0=X8;Zj b0=W3(r0 Uq,b1=W3 r0;if(N>=5&&b0<(qf?3650722201u:2018634629u)U x=V6(((Zp)b1*W3 N)Uq,y;{Vr xb=Ys[yh[((b1 W9)*W3 jc)W9]],msk=-
V6((jc!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vr px=T[x];P Zj cs=Z qf?qf:24u,W3 jz[px]);Zp r1=X8 R yl=Js(qf Kz&&(r1 Uq<1073741824u U v=qj.qn[px][Y7(Vb)Q6 y=X0;}Xk!cs||W3(r1 Uq<687194767u)y=V6(((Zp)W3 r1*W3 N)Uq;Ym{Zj k1=1u+W3(((Zp)W3 r1*cs)Uq R tg=uu[Zt)px*24+Y7(V6 k1)];y=Ys[tg&0xFFFF];yl=tg W9 D W0 Zp r2=X8 R glim=(qf||W3(r2 Uq<2576980378u)?Z 6,N):N;S vm=1+V6(((Zp)W3 r2*W3 glim)Uq;P H lt=x<y;H sd=(r2&1ULL)!=Js(yl&&((r2>>40)&3ULL))sd=(yl==2)X qf&&((r2>>42)&7ULL)<3ULL U clen=sd?zy[T[y]]:z6[px];vm=clen V5 a1=sd?x+1:J9,x-vm+1),b1p=sd?y:x+1,c1=sd?Z Wd,y+vm-1):y-1;S b2=sd?Z x,y+vm):K y+1,x-vm+1);V8=0;C=lt?a1:y;Uw=lt?b1p:b2;Xx=lt?c1:x;jm(X2;Ya}if(N>=3&&b1<1073741824u U p1=Y7(N),d=1+wc(qw),p2=p1+d;if(p2>=N)W V8=1;C=p1;Xx=p2;Uw=-1;u0(X2;Ya}Zj rl=W3(X8 Uq R xv=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)xv=4+Y7(5)R d=wc(qw),i=Y7(N);P H fw=(X8&1ULL)!=0;V8=0;C=fw?i:i-d;Uw=fw?i+xv:i;Xx=fw?i+xv+d-1:i+xv-Q2(C<0||Uw<=C||Xx<Uw||Xx>=N)W jm(X2;Ya}Ub four(Kd,qx&m,S qm,S wj){Zp r=X8 R x=Y7(N),y X(r&7)<2&&jc)x=Ys[yh[Y7(jc)]]R u=T[x]X(r&24)&&jz[u])y=Ys[uu[24*u+Y7(1+Y7(Z 12,jz[u])))]Xn];Xk(r&32)Kz U v=V4[Y7(Vb)Q6 y=X0 U0 y=Y7(N)X W0 Yr=Z x+1,y),c=K x+1,y)R p=1+Y7(qm),q=1+Y7(qm)X(r&192)Q0)p=zy[T[y]],q=z6[u]X((r>>12)&15)<(M)wj)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U0 b=a+p,d=c+q;if(Wi>=c||d>N)Ha;m.j=c;F cn=V2 U x=Xv(i-1),y=Xv(j-1),v=Xv(i),w=Xv(j)Hz(y,w),t=sr(x,w)H4;};cn(a,c);cn(b,d);Uv=(Yj[d]Jy[b])*(Yp[c]J8[a])-(Yp[d]J8[b])*(Yj[c]Jy[a]);Ya}Ub wk(Yb Qo;Uc)Wg:x2[Y6]Uy X0>=b&&X0<d)W Yt=c;k<d Kx Wg:z8[Y6]Uy X0>=b&&X0<c)W Ya}Ub fy(Yb Qo;Uc)if(k+d-b>hi[Y6])W Yt=c;k<d;k++Uy k+a-c<lo[Y6])Wo v8=d-c-(b-a)X v8)Yt=b;k<c;k++Uy k+v8<lo[Y6]||k+v8>hi[Y6])W Q wk(X2;}Y4 fc(Yd Qo;S wl E;F p=V1 Jh(p+a,p+b,wl)Jh(p+c,p+d,Kp);Ur+a+(d-c),p+b,(c-b)*Yw)Jh(wl,Kp,p+d-(b-a))Jh(Kp,Kp+(d-c),p+a);s.zq(a,d-1);}Ub jo(Yb)Jc V8==2?fy(X2:V8==0?ut(X2:k9(X2;}Y5 Zz xn(Yd I V8==2)fc(X2;Xk V8==0)mk(X2;Ym fb(X2;s.Ve;Vq}Je jp(Yb,S u2,Y Ke I u2==0)Q-Q1)Uv*qy;Xt v=uy(s.hf,Xm,Q1)Wu*Xr)-qe*Q1)Uv*qy-Q1)Wv*2e-6;Q(Vk+Uv>B&&Uv>0)?-Z9:v Xp Y p8(Kd,S u2 Ud mp=Kb gg Qw it=0;it<4000&&gg<600;it++){Ja,u2)X d<0&&isfinite(d)){mp+=-d;gg++;}Hd gg?(mp/gg)/.9:1e-6 Xp qd xw;Xs xq=-Z9;Y4 ql(Yc I Vk>B)Q;Y f=s.h9(Qs f>xq){xq=f;xw=s;}}Y4 wm(Zw,X6,Jg){qd p9=s;Y T0=p8(s,qw,0),h4=T0,zk=1./h4,qz=Zs Zi long it=0;Vk>B;it++I(it&255)Q0 Ud t=Zs X t>qi)Yy Y q6=(t-qz)/K 1e-9,qi-qz);h4=T0*pow(1e-4,q6);zk=1./h4;}Ja,0)X d<0&&We>=md(d*zk)Wh!jo(X2)G xn(X2 X Vk<p9.qo)p9=s;}s=Jj(p9);}Zr qc{Ze Y9 q2=1000000;H zr=Zm S qv=0,qs E={},hh E,za E;alignas(32)Xf re[528]{},rf[528]{},q0[528]{};Zz gp(Yc){Yf<Qi U&w=za[Y6];w=Xj w+(hh[k]?2:-1),4,20);}jb(s);Yf<Qi)qs[Ue=qs[k]+hh[k];qv=qs[N];}Xl qu(S v,W7)Jc K{0,Vg-k,k-X5})W5 pf(Yc,W7 U v=Y6;re[k]=Vg-k;rf[k]=k-X5;q0[k]=za[v];hh[k]=q0[k]*qu(v,k)W5 jb(Yc){Yf<Qi)pf(s,k)V5 zb(P qx&m Xu qv?qs[Uk]-qs[C]:0;}using h5=Xy __attribute__((__vector_size__(16)));Qb mq>H nd(S kl,S to,S sh,S&q9,mq&x4)P{if(kl>to)Ya S i=kl;Ze P h5 id={0,1,2,3,4,5,6,7};h5 mp{},y9{}Qt gq=[](P Xf*p){h5 v;Uf&v,p,Jq v)Wt v;}Zi;i<=to;i+=8){h5 x=gq(re+i)-Xy(sh),y=gq(rf+i)+Xy(sh);h5 d=x>y?x:y;d=d>y9?d:y9;if(i+7>to)d&=id<=Xy(to-i);h5 ky=d>Xy(8)X __builtin_memcmp(&ky,&y9,Jq ky))W mp+=d*gq(q0+i);}q9+=mp[0]+mp[1]+mp[2]+mp[3]+mp[4]+mp[5]+mp[6]+mp[7]Wt!x4(q9);}Qb mq>S zu(Yb,S j3,mq x4)P{if(zr)Q 0;P Yl=Xx;if(V8==2 U j=m.j,d=c+1,z=-j3 X!nd(a,Hi,d-b,z,x4)||!
nd(j,c,a-j,z,x4)||!nd(b,j-1,d-j-b+a,z,x4))Q q2;Q z D V8 U Vh[c],u=qu(x,c),v=qu(y,a)X K U8>8)Q q2;Q q0[a]*u+q0[c]*v-hh[a]-hh[c]V5 q9=-j3;if(rf[a]+c-b+1>8||re[b]+b-a>8)Q q2 X!nd(a,Hi,c-b+1,q9,x4)||!nd(b,c,a-b,q9,x4))Q q2;Q q9 W5 jq(Yb,S q9 I zr)Q;Vr gr=qv;qv+=q9;P Yr=C,c=Xx;if(V8==1){pf(s,a);pf(s,c)U0 Yt=a;k<=c;++k)pf(s,k)X qv){Yt=gr?a:0;k<=(gr?c:Wd);++k)qs[Ue=qs[k]+hh[k]X gr&&q9)Yt=c+2;k<=N Kx qs[k]+=q9;}}};Xs rg;Ze Xt wn=.253,rh=1.29,mr=1.16;Ze Xt drop=2.4;Y4 fz(Yc,He U i=Ww,qk=U4 r=1./(Vd)V xa[24],zm=.002+100.*Xm;S*xx=uu.data()+24*u;Wg:zg[u]U j=X0,p=Xv(j-1)V wo=sv(U8*Xm-Xz(U8,lost=sv(p,v)*Xm-Xz(p,v)R dv=Ul(v,i+(i<j)),du=Ul(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yj[j]Jy[Qc],pm=Yp[j]J8[Qc];dCv=U7*pm-Um*om;dCu=om*Ki-pm*hg[u]U0{ll om1=Yj[Qc]Jy[j+1],pm1=Yp[Qc]J8[j+1],om2=Yj[i]Jy[j],pm2=Yp[i]J8[j];dCv=om1*Um-pm1*U7;dCu=hg[u]*pm2-Ki*om2 Ji ri=zm*Z.5,.06*dv)+Xj.65*Y(dCv)*qy,-.5*zm,2.*zm)V rj=zm*Z.5,.06*du)+Xj.65*Y(dCu)*qy,-.5*zm,2.*zm)R tg=((ri<=rj?2:1)<<16)|v;Y ti=p<0?0:lost-pe[p]V qr=wo-rg*cm[Xw-p7*ti-(1-p7)*vq[v]*ko-Z ri,rj)-zm*(.25*abs(i-j)/N)X p>=0)qr-=kp*zm*(wi[p]/16.)X v==zg[u].Xg())qr+=.35*zm;Y z=wo*r,reg=z-(vq[v]+pe[u])*r,di=abs(Qc-j),rk=r*cm[Xw V pu=dCu*(r*qy),pv=dCv*(r*qy)V v0=Xj Z pu+.1*du,pv+.1*dv),-1.,3.)V j4=.29*Z 8.,.2*Z du,dv))-.74*Qu.2*du)-.54*Qu.2*dv)V j5=1.9*z+3.02*reg-1.16*K 0.,reg)-1.18*ti*r-1.37*Qu rk);j5+=j4-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zg[u].Xg());j5-=rh*(p>=0?wi[p]/16.:0.);j5-=mr*(.39*Xj pu,-1.,3.)+.25*Xj pv,-1.,3.)-.24*Xj Z pu,pv),-1.,2.)+.71*v0+.51*Xj v0,0.,2.));qr=(1.-wn)*qr*(r*4.9)+wn*j5-drop*(Qc==j)R k=qk++;Yv k&&xa[k-1]<qr){xa[k]=xa[k-1];xx[k]=xx[k-1];--k;}xa[k]=qr;xx[k]=tg;}}Xs vc(Yc Ud mp=.0;V0)mp+=abs(Y(U7)*Yp[N]-Y(Um)*Yj[N])*qy;Q Xj.003*N/(mp+.1),.45,4.);}Xl ym E[32],f2[25][32];Ze Zj qb W8;Y4 f3(He,M sh U cs=Z sh,(M)jz[u]);Yg<32;++i U h=f2[cs][i];ym[u][i]=cs?uu[u*24+h]:u;}}Y4 f4(M sh){Yg<=N;i++)qb[i][N]=qb[N][i]=0;Yt=1;k<=24;++k Ud rm=0,g=Kb j Qw i=1;i<=k;++i)g+=1./i;Yg<k;++i){rm+=g/k;g-=1./(Qc);Yv j<32&&(j+.5)<32*rm)f2[k][j++]=i;}}J Ks){f3(u,sh)Qh)Jk=(sr(U8&Xq+((sr(U8 X3<<19);}}Xl f5=2,GAP=6,f6=3;Ub rn(Kd,qx&m){Zp r=X8 R u=U5 Zp(Zj(r))*N)Uq X S(r>>Ku(r W9 Xn)*na)W9];Xk(r&3)Q0&&jc)u=yh[((r W9 Xn)*jc)W9]R id=0,x=Ww,e=ym[u][(r>>35)&31]R v=e Xn;if(U5 r>>47)&7)<f5 Kz){id=((r>>56)*Vb)>>8;v=V4[id]X v<0||Xv(x+1)==v){id=qj.wf(u,id,(r>>4)&255);v=V4[id Q6}e=v V5 y=X0 X W0 H zh=x<y;H zi=((e W9)&&((r>>40)&3))?H(e X3:H(r>>42&1)R vm=1+U5(r>>50 Xn)*GAP)>>14)X U5 r>>43)&7)<f6)vm=zi?zy[v]:z6[u];{if(zi?(x+S(zh)<Vg-8||x+S(zh)>X5+8):(y-S(zh)<U6-8||y-S(zh)>Ug+8))W Xa!(e W9)&&f5>S(r>>47&7)Kz U co=id;vm=Q2(zi){Yv y+vm<N&&qj.qn[T[y+vm-1]][co]==T[y+vm])++vm U0{Yv x>=vm&&qj.qn[T[x-vm]][co]==T[x+1-vm])++vm;}}S z=zi?y+vm:x+1-vm;Yr=C=zh?Z x+1,J9,z)):y;S b=Uw=zh?(zi?y:x+1):Z x,K y+1,z))R c=zh?K y,Z N,z)):x+1;Xx=c-1;S i=a?Hh-Kj,j=T[Hi],k=Kc-1],A=Hh],hh=T[b],hj=c==N?N:Kc];Zj g=qb[i][hh]+qb[j][hj]+qb[k][A],h=qb[i][A]+qb[j][hh]+qb[k][hj];Wu=S(g&Kf(h&Yu;Wv=S(g Kg(h V9;Uv=(Yj[c]Jy[b])*(Vw)-(Yp[c]J8[b])*(Vt);Ya}Xl pg E[6],xc E,nq;Xs ro,kh;Ze Xf ua W8;Y5 S ub(Yc,Yr,S c Vn=Hh-1],v=Kc-1],Vh[c]Wt ua[u][y]+ua[v][x]-ua[u][x]-ua[v][y];}Y4 wp(Yc,He U a=Ww+1,n=0,k[6]X a<N)J z=0;z<jz[u];z Vo b=Ys[uu[24*u+z]Xn]R d=abs(b-a)X!b||d<2 Xd v=T[Hi],Vh[b]R A=Ul(x,b)+Ul(y,a)R B=Ul(u,Hi)+Ul(v,a-1)R g=ub(s,Uz-S(ro*28000*Q1(d)/N+.16*Z 9,Z A,B)))Qs n>=6&&g<=
k[5]Xd t=Z n,5);Yv t&&k K1<g)k[t]=k K1,pg[u][t]=pg[u]K1,--t;k[t]=g;pg[u][t]=y;n=Z 6,n+1);}xc[u]=n;}Ub rp(Q7,S qm,S wj Vn=Va(N),x=Ww+1 X!xc[u]||x>=N)Wo y=Ys[pg[u][Va(1+Va(xc[u]))]]X x>y)Vx(x,y)X!x||x+1>=y)W Yr=0,b=0,c=0,d=U4 qg=-1e99;Yk<nq;j++){Zp w=U1 R i=1+U5(w Uq*qm)Uq R k=(w&15)<(M)wj?i:1+U5(w>>8 Xn)*qm)W9)R A=x-(w&16?i:0),hj=y-(w&16?k:0),B=A+i,hh=hj+k X!A||A<0||B>=hj||hh>=N Xd f=w&16?ub(s,A,hj):ub(s,B,hh);ll qo=(Yj[hh]Jy[B])*(Yp[hj]J8[A])-(Yp[hh]J8[B])*(Yj[hj]Jy[A])V q=f-qo*kh;if(q>qg)qg=q,a=A,b=B,c=hj,d=hh,Uv=qo D!a)Ha;m.j=c;F k5=V2 U x=Q5,y=Q3-1],v=Kv,w=Q3]Hz(y,w),t=sr(x,w)H4;};k5(a,c);k5(b,d);Ya}Xs uc[4096];Xl f7,f8;Ub fan(Q7,Y zk,Y qe,Y rq,Y&jd){Zp a=U1,b=U1 R u=U5 Zp(Zj(a))*N)Uq X S(a>>Ku(a W9 Xn)*na)W9];Xk!(a&3)&&jc)u=yh[((a W9 Xn)*jc)W9]R i=Ww+1,e=ym[u][a>>35&31],v=e Xn;if(S(a>>46&7)<f5 Kz){v=V4[(a>>56)*Vb>>8 Q6 e=v V5 j=X0 X i==j||i-1==j)W H zi=e W9&&(a>>40&3)?H(e X3:H(a>>42&1)X zi?Ul(v,i-(i>j))>8:Ul(u,j-(i<=j))>8)Wo x=i==N?N:Kv,y=!j?N:Q3-1];ll q=Yj[j]Jy[i],p=Yp[j]J8[i]V hc=qy*qe*p,h1=qy*qe*q;S vm=S(a>>43&7)<f6?(zi?zy[v]:z6[u]):1+U5(a>>50)*f8)>>14)R mn=i<j?(zi?j+1:0):j+1,mx=i<j?(zi?N:i-1):i-Q2(mn>mx)Wo k=zi?Z mx,j+vm):K mn,i-vm);Zj l=Jk,h=qb[u][x]+qb[y][v];Xt zm=Xm*Xr;Y th=1/zk,qg=Kb f9=-1;Kl<f7;t Vo w=k+(zi?t:-t)X w>mx||w<mn)w=zi?mn+t-1:mx-t+Q2(w<mn||w>mx)Yy S o=w?T[w-Kj,d=w<N?T[w]:N;Zj ge=l+qb[y][d]+qb[o][x],j3=h+qb[o][d]R dg=S(ge&Kf(j3&Yu,dr=S(ge Kg(j3 V9 V xl=uc[b&4095]*th;Y z=rq+dg*zm-dr*2e-6-(Yj[w]Jy Qx*hc+(Yp[w]J8 Qx*h1+xl;if(z>qg){qg=z;jd=xl;f9=w;Wu=dg;Wv=dr;Yy}b>>=12 D f9<0)W k=f9;C=Z{Hj,k});Xx=K{Hj,k})-1;Uw=i+j+k-C-Xx-1;Uv=(Yj[k]Jy Qx*p-(Yp[k]J8 Qx*q;Ya}Xl wq,yo;J7 lift(Yd,qc&w,Y xl,Yz,RNG&r U Y0=Uk;H q3=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)W Zp rr[8]={}Qt&xx=q3?pd:pr;F k5=Yh v W6*p=&xx[pn*v]L z=0;z<pn;z++)rr[z]|=p[z];}R l=q3?b:a,h=q3?c:b;Yt=q3?a:b;k<(q3?b:c)Kx k5(Y6)R p E,t E,n=0,f=0;H bc=yo&&Va(16)<yo;S km=-1;J d=0;d<h-l;d Vo k=q3?l+d:h-d-1,x=Y6;H bd=rr[x>>6]>>(x&63)&1 X!bd&&bc&&k==km){bd=Yx k5(x)D bd I n>=wq)W t[n++]=x;if(bc&&((q3?zy[x]:z6[x])>1))km=k+(q3?1:-1)U0 p[a+f++]=x D!n||!f)W if(q3){copy(Wp+a,Wp+b,p+a+f)Jh(t,t+n,p+c-n)U0{W2(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Jh(Wp+b,Wp+c,p+a+n)V5 dg=0,de=0,zu=-Jz,u=Xv(a-1),v=u;ll po=Yj[a],dc Qw i=a;i<=c;i Vo x=i==c?Xv(c):p[i],y=Xv(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xq-S(k&Xq;de+=S(j X3-S(k X3;u=x;v=y;if(i==c)Yy S d=Ul(x,i)X d>8)W zu+=d*w.za[x];dc+=(po-Yj[Ys[x]])*jw[x];po+=hg[x]D Vk+dc>B||dg*Wq-de*2e-6-qe*dc*qy+xl<=qa*zu)W copy(p+a,p+c,Wp+a);s.zq(a,c-1);Vk+=dc;s.Gi+=dg;s.Ei+=de;s.ku();w.jq(Vf,zu);Ya}Xs u3[65536],cp,u4;Xl rs,cq;J7 be(Q7,Y zk,Yz,Y&jd U a=(jc&&Va(4)Q0)?(Qp+1)%N:Va(N)R xv=Z N-a,Va(16)<cq?zy[Hh]]:1+Va(rs))R b=a+xv,Vh[Hi],ne=0,nf=N-xv;J i=a;i<b;i++Vn=Kv;ne=K ne,U6-i+a);nf=Z nf,Ug-i+a)L v:z8[u]Uy X0<a)ne=K ne,X0+Hg Ut Uy X0>=b)nf=Z nf,X0-xv)D ne>nf)Wo l=Xv(a-1),h=Xv(b)Qt qr=V2){Zj z=sr(Hj)Wt S(z&Xq*Xm*Xr-S(z X3*2.e-6;}V ko=Kh*(Vw),cr=Kh*(Vt)V c0=qr(l,x)+qr(y,h)-qr(l,h)-ko*Yj[a]+cr*Yp[a];M zz=U1 Xn;Y h4=cp/zk,ss=Kb q1=-1;Y qg=c0+h4*u4*u3[U1 Xn]-Z 2.e-3,qa*8)L k=ne;k<=nf+xv;k++I(k>=a&&k<=b)||(k<a?k:k-xv)<ne||(k<a?k:k-xv)>nf Xd i=Xv(k-1),j=Xv(k)V z=qr(i,x)+qr(y,j)-qr(Hj)-ko*Yj[k]+cr*Yp[k]V nx=u3[(zz+k)Xn]*h4;if(z+nx>qg)qg=z+nx,q1=k,ss=nx D q1<0)W C=Z a,q1);Xx=K b,q1)-1;Uw=q1<a?a:b;jm(X2;jd=K 0.,ss);Ya}Xl gs,ms E[12],nr E;Y4 xd(){Xo U n=U4 jj[12]L Z1{if
(q0[Xw<-1e6 Vy x=q0[Xw-ko*pe[u]R t=Z 11,n)X n==12&&x<=jj[11])G Yv t&&x>jj K1)jj[t]=jj K1,ms[v][t]=ms[v]K1,t--;jj[t]=x;ms[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xl mt;Xs vs,vt,wr;Xs tj,bf,bg,x5;Ze Ho>mu[24];Xl zv;Xl gt,ud;Xs tk;Xl nt W8;Xl ct,bh;Y5 Zz v9(Vs,P qx&m,S q9 I w.zr){xn(X2;Q V5*p=H3;Uf p,t,Yw*y)V5 gr=Q4;Q4+=q9;S qz=gr?Qd[C]:0;ll o=Yj[C],r=Yp[C]L k=C;k<=Xx;k Vo v=Y6;F&z=fk[v];X0=k;Yj[Ue=o+=z.o;Yp[Ue=r+=z.p;S l=w.re[k]=z.e-k,h=w.rf[k]=k-z.l,b=w.q0[k]=w.za[v];w.hh[k]=b*J9,K l,h));Qd[Ue=qz+=w.hh[k]D Q4 I!gr)fill(Qd+1,Qd+C+1,0)X!gr)fill(Qd+Xx+2,Qd+N+1,qz);Xk q9)Yt=Xx+2;k<=N Kx Qd[k]+=q9;}s.Ve;Vq}Zr u5{S xe E[16],z3=0;H j2=Zm Zz xr(){Wn Vu(xe[u],16,-Hg Z1 Kl<Vb;t Vo v=V4[t]X v>=0)xe[v][t]=u;}}Zr gu{S Hj,k;}R rt(Yc,S g,gu*pb,S ng I!j2||Vb<4)Q 0;Vr u=Wc m=0,l=0,r=0,j3[4],uq[4],t=z3;F gv=V2,W7 I i<j?(k<i||k>j):(k>j&&k<i))pb[m++]={Hj,k};}X++z3>=Vb)z3=0;F k5=V2,S t U a=Q5,b=Q3]R h=i-1,k=j+1;h=J9,i-z6[a]),k=Z N,j+zy[b]);gv(Hj,k);gv(Hj,h);};Y9 nu=2;J z=0;z<Vb;z++){t=(t+1==Vb?0:t+1)R a=xe[v][t],b=V4[t]X a==u||b==v Xd i=a==-1?-1:Ys[a]+1,j=b==-1?-1:Ys[b]X i==-1&&j==-1)G H p=l<nu&&a!=-1&&i!=g+1,q=r<nu&&b!=-1&&j+1!=g;J x=0;x<l;x++Uy j3[x]==a)p=Zm J x=0;x<r;x++Uy uq[x]==b)q=false X(p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gv(g,j,i)X p){j3[l++]=a;k5(i,g,t)D q){uq[r++]=b;k5(g,j,t)D l>=nu&&r>=nu)Yy}Q m;}}xo;Zr Tide{S at=2048,gw[32768]R xr(ll c,ll g,ll e)P{Zp t=c*Jx+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Q t>>49;}H tl(Yb,Y jr Xu at-gw[xr(Hu+Wv)]<=32 W5 j6(Yc){gw[xr(Vk,s.Gi,s.Ei)]=++at;}}vd;Xl cu[24][3],u6[24][3];Zr Relief{Y zf=0,bj=0,xg,j7,v1,kv=0;float z4 W8;Zz jb(){zf=0 W5 jq(Yc,Y q6){xg=Wq;j7=Vd V jk E;F bk=Yh u,S v){M e=Jk;Q pe[u]+vq[v]-(e&Yu*xg+(e V9*X7;};Yf<Wd Kx jk[k]=bk(Y6,T[Ue)R x=Wd-K 1,N/32);Uh(jk,jk+x,jk+Wd)V h=jk[x]+.035*j7 X!kv)kv=h;Ym kv+=.22*(h-kv);bj=K.03*j7,kv);zf=.855;zf*=Xj.958-q6,0.,.16)*6.25;v1=.70*j7;Wn Xo)z4[Xw=float(zf*Xj bk(U8-bj,0.,v1));}Z4 Y tn(S x,S y,S z,S A,S B,S hj Xu z4[x][B]+z4[y][hj]+z4[z][A]-z4[x][A]-z4[y][B]-z4[z][hj];}Z4 Y k5(Yb)P{if(!zf||V8)Q 0.;Yl=Xx;Q tn(a?Hh-Kj,T[Hi],Kc],Hh],T[b],c+1<N?Kc+Kj);}}xf;Zr cv{Zr Way{Xy a,b;S nw;Jt Ring{Way t9[2];};Ring mem W8;Zr tp{Xy Hj,x,y;};tp j6(Yb,S g U l=C,c=Uw,h=Uk;S zb=g==l?h:g==c?l:c,v2=g==l?c:g==c?h:l;Yr=T[g-1],b=T[g],x=Xv(zb-1),y=Xv(v2)Wt{(Xy)a,(Xy)b,(Xy)x,(Xy)y}W5 tq(tp u I zx)Vx(u.i,u.j),Vx(u.x,u.y)Qt&h=mem[u.i][u.j]R n=2;W7=0;Yv k<n-1&&(h.t9[k].a!=u.x||h.t9[k].b!=u.y))k++Zi;k;k--)h.t9[k]=h.t9[k-1];h.t9[0]={u.x,u.y,vd.at}V5 ny(Yc,S g,u5::gu*ng,S tc U a=T[g-1],b=T[g]Qt&h=zx?mem[b][a]:mem[a][b]R n=2;Wg=0;v<n;v++W6 q=h.t9[v]X!q.nw)Yy S x=q.a,y=q.b;if(zx)Vx(x,y)R i=x<0?0:Ys[x]+1,j=y<0?N:Ys[y]X i==g||j==g)G F k5=Yh p,S q,W7 I p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Q;if(p<q?(p<k&&k<q):(k<=q||k>=p))Q;if(k==q||k==p)Q;ng[tc++]={p,q,k};}X j<N)k5(g,j,i);Xk i>0)k5(i,g,j);Hd tc;}}v3;Zr Memo{Zr Cell{M xa;S nw;float pc;}ru[65536];M fd(Yb){M x=T[C]*509+T[Uw],y=T[Xx]*509+T[Uw-1];M z=(Xv(C-1)+1)*509+Xv(Uk)+1;Q x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}rw;Xl kz;Zr gx{Y u2=0;Zr bl{Yr,A,b,B0,Hj,na,nb,x,y,gy;qx m;Y ju;S wt(S j3)P{if(a<=j3&&j3<A)Q x+(j3-a)X b<=j3&&j3<B0)Q y+(j3-b)Wt j3-na*(j3>=A)-nb*(j3>=B0)+na*(j3>=i)+nb*(j3>=j);}H rx(Hp,Yz,Y pc,Y qg,H gz){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*(i>=B0)+nb*(j<i);y=j-na*(j>=A)-nb*(j>=B0)+na*(i<=j)Qt&O0=Yj;F&hc=Yp;ll ox=O0
[A]-O0[a],oy=O0[B0]-O0[b],px=hc[A]-hc[a],py=hc[B0]-hc[b]Qt bm=Yh u,S v,ll o,ll p)Jc(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*H0*p-(hc[v]-hc[u]-px*((v>=A)-(u>=A))-py*H0*o;};Uv=bm(a,i,ox,px)+bm(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=U4 js=0.;F bn=Yh k,S l,S f I k<0||l>=N)Q;He=Y6,v=T[l];M z=Jk;dg+=f*S(z&Yu;de+=f*S(z V9 X xf.zf)js+=f*xf.z4[Xw;}Qt v4=Us){bn(a,b,1);}Qt ve=Us){bn(a,b,-1);}X A==b){ve(a-1,a);ve(A-1,b);H1,B0)U0{ve(a-1,a);ve(A-1,A);ve(Hi,b);H1,A);v4(Hi,B0);}ve(i-1,i);v4(i-1,a);v4(B0-1,j)X i==j)v4(A-1,b);Ym ve(j-1,j),v4(j-1,b),v4(A-1,i);C=Z{a,b,Hj});Xx=K{A,B0,Hj})-1;Uw=A;Wu=dg;Wv=de;ju=pc+Wz+js;S n=-Jz X!gz&&(ju<=qg+qa*n||vd.tl(Vf,ju)))W F bo=Yh l,S r){Yt=l;k<r;k++Vn=Y6,p=wt(k)R d=w.qu(u,p)X d>8)W n+=d*w.za[u]L v:z8[u]Uy wt(X0)>=p)W J Ut Uy wt(X0)<=p)W}Ya}X!bo(a,A)||!bo(b,B0))Q false X!w.zr W6 ky=[]V6{W}L k=C;k<=Xx;I k==a){k=A;G}if(k==b){k=B0;G}S r=Uk;if(k<a)r=Z r,a)X k<b)r=Z r,b)X k<i)r=Z r,i)X k<j)r=Z r,j)X!w.nd(k,r-1,wt(k)-k,n,ky))W k=r;}}gy=n;ju-=qa*n;Ya}Zz zq(Yc,S*p)P{Yt=C;k<=Xx Kx p[wt(k)]=Y6;}};H g0(Vs,S g,Y pc,Yz,S ze I u2>.71)Wo u=Wc x6=2;S qm=Z nr[v],x6),g1=Z jz[u],x6);bl yp{},xh{}V top Qw v9=0;v9<2;v9++){H wo=v9==Q2(v9&&top>0)Yy J ix=0;ix<qm;ix Vo h3=Ys[ms[v][ix]]+1;J jx=0;jx<g1;jx Vo hb=Ys[uu[u*24+jx]Xn]X h3==hb||h3==g||hb==g)G{S ka=1,kb=1;Yr=wo?hb:g-ka,b=wo?h3-kb:g,A=a+ka,hh=b+kb,i=wo?g:hb,j=wo?g:h3;if(Wi<0||A>N||hh>N Wh wo&&A>=b&&hh>=a)G F bp=Yh q)Jc a<=q&&q<=A||b<=q&&q<=hh;}X bp(i)||bp(j))G xh.a=a;xh.A=A;xh.b=b;xh.B0=hh;xh.i=i;xh.j=j;H ok=xh.rx(s,w,Vz,pc,top,false)X!ok||xh.ju<=top||vd.tl(s,xh.m,xh.ju))G F&m=xh.m;Ho>xa{Hu+Wv}R h=ze;Yv h<=zv&&mu[h]!=xa)++h;if(h<=zv)G top=xh.ju;yp=xh;}}}Xa top<=0)W F&m=yp.m;S fa E;yp.zq(s,fa)Jh(fa+C,fa+Uk,Wp+C)K6,yp.gy);Ya}}two;J7 ph;Ze Y9 ry=5;J7 ki(Vs,P qx&m,Y pc,Yz,S ze I ze==zv)ph=false,kz=8;M xr=rw.fd(X2;F&bq=rw.ru[xr W9];float g2=pc;if(bq.nw&&bq.xa==xr&&vd.at-bq.nw<4800&&pc<=bq.pc+.024*x5)Wo j3=Jz;mu[ze]={Vk,s.Gi,s.Ei}Qt no=[]V6{W}R v=w.zu(Vf,j3,no)X v==w.q2)W v9(s,w,m,v);pc-=v*qa;S g3[3]={C,C+Uk-Uw,Uk}R g=-1;Y pj=1e5;F tr=Yh k I k<=0||k>=N)Q;S x=T[k-1],y=Y6 Jm]V z=(e&Yu*Wq-.002*((e V9*Xr)-pe[x]-vq[y]X z<pj)g=k,pj=z;}L t=0;t<3;t Vo k=g3[t];tr(k);cu[ze][t]=Xv(k-1);u6[ze][t]=Xv(k);}Yt=ze+1;k<=zv Kx Yk<3;j Vo x=cu[k][j]X x>=0&&Xv(Ys[x]+1)==u6[k][j])tr(Ys[x]+1)D g>0 Vn=Wc v1=Z jz[u],bh)R n=Z gs,nr[v])V qg=ze?-vt:0.,mv=U4 ue=ze?-vt-bf*x5:0.;Y ts=ze?bg*x5:0.;qx wu,uf;S rz=N,r3=N;P H yq=ze&&!ph;Y Xe=qg,js=0.;S x6=v1+n;S g4=x6?ct:Kb z0=0,xv=1;S a0=T[g-1],b0=T[g];Zj j3=qb[a0][b0];u5::gu xy[64]R tc=xo.rt(s,g,xy,ry);tc=v3.ny(s,g,xy,tc)L t=-tc;t<g4;t+=t<0?1:2 U z=v1==n?(z0>>1)+((z0&1)?v1:0):z0;S i=g,j=g;if(z<v1)j=Ys[uu[u*24+z]Xn];Ym i=Ys[ms[v][z-v1]]+1;S vm=xv X++z0==x6)z0=0,++xv;if(t<0)i=xy[~t].Hj=xy[~t].j,z0=0,xv=Q2(i==j||i==j+1)G Yr=Z Hj),b=K Hj)R xi=i==g?a0:Q5,yi=i==g?b0:i==N?N:Kv,xj=j==g?a0:j?Q3-Kj,yj=j==g?b0:Q3];Zj one=qb[xi][yj],two=j3+(i==g?qb[xj][yj]:qb[xi][yi]);ll po=Yj[i],pp=Yp[i],O2=Yj[j]-po,P2=Yp[j]-pp;S k0=i>j?K a+1,b-vm):J9,a-vm),k1=i>j?Z Hi,a+vm):Z N,b+vm)L zi=0;zi<(t<0?1:2);zi Vo k=t<0?xy[~t].k:zi?k1:k0;if(k==a||k==b)G qx h;S h6=h.a=Z a,k),hh=K b,k),hj=h.b=a+b+k-h6-hh;h.c=hh-Q2(h6==C&&hh-1==Xx&&hj==g3[1]Wh!w.zr&&(w.rf[h6]+hh-hj>8||w.re[hj]+hj-h6>8)Xd xk=k?T[k-Kj,yk=k<N?Y6:N;Zj A=one+qb[xj][yk]+qb[xk][yi],h0=two+qb[xk][yk];h.ur=S(A&Kf(h0&Yu;h.us=S(A Kg(h0 V9;h.dC=(Yj[k]-po)
*P2-(Yp[k]-pp)*O2;Y y4=pc+h.ur*Wq-X7*h.us-h.dC*Kh;S d=w.zb(h)V cw=Js(xf.zf I y4+qa*d+.72*x5<=ue)G y4+=cw=xf.tn(xi,xj,xk,yi,yj,yk)D y4+qa*d<=ue Xd p=w.zu(s,h,d,Yh z)Jc y4<=qa*z+ue;}Qs p==w.q2||y4<=qa*p+ue Vy v5=pc+jp(s,h,1,qe)+cw;Y jr=v5-qa*p;if(jr<=ue)G Ho>xa{Vk+h.dC,s.Gi+h.ur,s.Ei+h.us}R ix=ze;Yv ix<=zv&&mu[ix]!=xa)ix++X ix<=zv Wh jr>0 I vd.tl(s,h,jr)||!qt(s,h))G F xh=v3.j6(s,h,g)X ze&&kz){--kz;if(ki(s,w,h,p*qa,W1(xh);Ya}}v3.tq(xh);v9(s,w,h,p);Ya}{F g5=Yh x,S y I x==N||y==N)Q 0.;Y q=K4 Jm]Wt q-(e&Yu*Wq+.002*((e V9*Xr);}V ng=K{g5(xi,yj),g5(xj,yk),g5(xk,yi)});jr+=Z ts,tj*ng)X jr<=(yq?Xe:qg)Xd x=T[h6],y=T[hh-1]X gt-nt[x][y]<ud)jr-=tk*x5;if(jr<=(yq?Xe:qg)||!qt(s,h)Wh jr>qg I yq)uf=wu,Xe=qg,js=mv;qg=jr;wu=h;mv=v5;rz=x;r3=y;}Xk h.a!=wu.a||h.b!=wu.b||h.c!=wu.c){uf=h;Xe=jr;js=v5;}ue=K ue,(yq?Xe:qg)-ts);}}Xa wu.b){cv::tp t9=v3.j6(s,wu,g)X ki(s,w,wu,mv,W1(t9);Ya}nt[rz][r3]=gt;if(uf.b&&!ph){ph=Yx cv::tp t9=v3.j6(s,uf,g)X ki(s,w,uf,js,W1(t9);Ya}}Xa ze&&two.g0(s,w,g,pc,Vz,ze))Ya}qx nz;nz.a=C;nz.c=Xx;nz.b=g3[1];nz.dC=-Uv;nz.ur=-Wu;nz.us=-Wv;v9(s,w,nz,-v);bq={xr,vd.at,g2};W}Zr br{S p5=0,n E,zd E;Zz jq(Yc){++p5 Uu Vn=Y6,v=Xv(k+1)X n[u]&&zd[u]==v)n[u]++;Ym n[u]=1,zd[u]=v;}}Y zf Yi Xu n[a]&&zd[a]==b?Qu Y(n[a])/K p5,1)):0.;}}xz;Zr tt{using fi=Zp;Ze Y9 hk=3841,hd=8192,h7=12288,hb=4096;Zr Arc{Xy v,km;Jt cx{S wv,qn;Y ju;Jt Set{fi xa;S bt;ll x7;fi sig;Jt Map{Set jv[hk+1]R qk=Kb xx[hd]={};Xf Vj[4][hb],qn[4][hk+1];Zz jb(){qk=0;memset(xx,0,Jq(xx));memset(Vj,0,Jq Vj)V5 z3(fi x){M g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yv xx[g]&&jv[xx[g]].xa!=x)g=(g+1)&(hd-1)Wt g V5 k5(fi x,fi sig=0 U&i=xx[z3(x)]X!i){i=++qk;jv[i]={x,-1,0,sig}L Qk<4;b++W6&w=Vj[b][(sig>>(b*12))&(hb-1)];qn[b][i]=w;w=i;}Hd i;}}bv[2];cx r4[2][h7];Arc bw E[h7];Xf p[hk]E;fi xa[512],ks[hk],tag E,v6[hk]R n=Kb U3=3840;Y qz=.283,qn=qz;tt(){RNG r(93979)L z=0;z<512;z++){xa[z]=(U1&~511ull)|z;if(z<505)tag[z]=U1&~(fi(hb-1)<<((z&3)*12));}}Zz wh(Yc,Y q6 I q6<qn||n>=U3||n>=hk-1)Q;X9(V1,N,p[n++]);qn+=(.985-qz)/U3 W5 tu(Zw,Y ky,S x8=0,Y Ke){X9(V1,N,p[n])R r=n+1-x8;Vu(ks,r,0);Vu(v6,r,0);Map*x=bv,*y=bv+1;cx*u=r4[0],*v=r4[1];x->jb();x->jv[x->k5(0)].bt=0;u[0]={N,-1,0}V xg=Xm*Xr;Y qg=Ua;S J4=-1,n5=-1;Y jd=0;F w=Us){Zj h=qb[a][b]Wt(h&Yu*xg-(h V9*X7;}R by[hk]Uu Hv y->jb();Yk<r;j Vo v=p[j+x8][k];ks[j]^=xa[v];v6[j]^=tag[v];by[j]=y->k5(ks[j],v6[j])V5 q=Kb co=Y6,kp=k?T[k-Kj;jd+=w(kp,co)Jy[k]*jw[co]*qy*qe;J h=1;h<=x->qk;h++){Set&kl=x->jv[h]X kl.bt<0)G J Qk<4;b++)J t=y->Vj[b][(kl.sig>>(12*b))&(hb-1)];t;t=y->qn[b][t]){fi q9=kl.xa^y->jv[t].xa;S z=q9&511 X(z&3)!=b||z>=N||q9!=xa[z]||lo[z]>k||hi[z]<k Vy v5=-1e30;S arg Qw i=kl.bt;i>=0;i=u[i].qn Ud f=u[i].ju+w(u[i].wv,z)X f>v5)v5=f,arg=i;}v5-=kl.x7*jw[z]*qy*qe;Set&to=y->jv[t];to.x7=kl.x7+hg[z]X q>=h7)G bw[k][q]={(Xy)z,(Xy)arg};v[q]={z,to.bt,v5};to.bt=q;if(t==by[r-1]U zd=k+1<N?T[Ue:N;Y f=v5-jd+w(z,zd)-w(co,zd)X f>qg)qg=f,J4=k,n5=q;}++q;}Xa!q)Yy Vx(U8;Vx(x,y)D J4<0)Q;F yr=T;Yt=J4;k>=0;k--W6 a=bw[k][n5];n5=a.km;yr[k]=a.v D q5(yr)&&me(yr)>s.h9()+Ua I z9(yr)<=B)s.jb(yr),Vp Xk qe<2.5&&Zs<ky)tu(s,ky,x8,qe==1.?1.5:2.5);}}};Ze tt ww;Zr Flow{Zp tv E[8]={};Xf km E={},v0 E={}R tw=U4 v9=1.,nov=1.,wx=1.,wy=-1.;Zz ys(Yc,Y q4 U dif=0,k5=0,r5=0 Uu Vn=Y6,v=k==Wd?N:T[Ue;Zp&xx=tv[u][v/64],h=Up(v&63);dif+=v!=km[u];k5+=!(xx&h);xx|=h;r5+=Z 12,abs(v0[u]-k));v0[u]=k;km[u]=v D++tw==1)Q;Y z=dif+.03*N;v9+=.2*Q1(dif)/N-v9);nov+=.2*(k5/z-nov)V bx
=Xj r5/(9.*z)-(1.23-.46*q4),-.55,.55);wx=exp(.5625*bx)V g6=nov;if(wy<0&&q4<vs&&q4>=.18&&g6<.07){wy=q4;vs=q4;}}}k6;Zr bz{S zn=1,g7=12,r6=5;S r7=2048,wj=5;Y b3=.35,qz=.28;Zr b4{ll qo;Y xa;S cj,jr,bk,q9;Jt List{b4 a[16]R n,b5;Zz put(b4 q U j=n++;Yv j&&a[j-1].xa<q.xa)a[j]=a[j-1],--j;a[j]=q;}Jt n6{qx m;S mid=0,q9=U4 qr=0,xa=0;};Xs g8(Y amp,M wg,He,Un amp*u3[((wg^M(u*509+v))*0x9e3779b9u)W9];}H g9(Hp,S h,Yz,Y xl,Y n7,M wg,n6&yr){List zh[41],q3[41]R tx[2]={};Xt xg=Xm*Xr;P H cy=vn+s.hf>=1.;Vr f=T[h-1],t=T[h];M kv=qb[f][t]L zi=0;zi<2;zi Vo n=zi?N-h:h;F ea=zi?q3:zh;J kq=0;kq<=Z n-1,g7);kq Vo i=zi?h+kq:h-kq;He=zi?Kv:Q5 X Ul(u,h-1+zi)>8||(!kq&&zn==2))G F&q=ea[tx[zi]];q.n=0;q.b5=u X!kq)q.put({0,0,h,0,0,0});Ym J xv=1;xv<=Z n-kq,r6);xv Vo c=zi?i+xv:i-xv;qx m;C=zi?h:c;Uw=i;Xx=(zi?c:h)-1 X!qt(X2)Yy S q9=w.zu(Vf,Jz,[]V6{W}Qs q9==w.q2 Xd p=c?Kc-Kj,d=c<N?Kc]:N;M j3=qb[p][d]+qb[Q5][Kv];M j5=zi?qb[p][t]+qb[Q5][d]:qb[p][Kv]+qb[f][d]R g=S(j5&Kf(j3&Yu,r=S(j5 Kg(j3 V9;ll cz=(Yj[Uk]Jy Qx*(Yp[i]J8[C])-(Yp[Uk]J8 Qx*(Yj[i]Jy[C]);q.put({cz,g*xg-r*X7-cz*Kh-q9*qa,c,g,r,q9})D q.n)++tx[zi];}}Y1<tx[0];a++)J Qk<tx[1];b++W6&x=zh[a]Qt&y=q3[b]R u=x.b5,v=y.b5 X(u==f&&v==t)||(zn==3&&u!=f&&v!=t))G M e=Jk R g=S(e&Kf(kv&Yu,r=S(e Kg(kv V9 V vu=g*xg-r*X7+xl;Y wz=g8(n7,wg,U8 V ug=Qy;Wa W6&l=x.a[i]X cy&&l.xa+y.a[0].xa<ug)Yy Yk<y.n;j++W6&z=y.a[j]X cy&&l.xa+z.xa<ug)Yy qx m;C=l.cj;Xx=z.cj-1;Uw=Ww+1;m.j=X0;Wu=g+l.jr+z.jr;Wv=r+l.bk+z.bk;Uv=l.qo+z.qo;S q9=l.q9+z.q9;Y d=Wz-qa*q9;if(d+xl<=0 Vy qv=d+xl+wz;if(qv>yr.xa)yr={m,h,q9,d,qv},ug=Qy;}}Hd yr.mid!=0;}Y4 ty(Vs,P n6&yr W6&m=yr.m;S h=yr.mid;F b=Wp X Uw<h)rotate(b+C,b+Uw,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uk)K6,yr.q9);}H r8(Wb U h=1+Va(Wd)X jc&&Va(8)<wj)h=Z Wd,Qp+1);n6 a;M wg=U1 X!g9(s,w,h,Vz,uc[wg&4095]/zk,b3/zk,wg,a))W ty(s,w,a)Km}};Y4 x9(Yc){Y1<N;++a){tf[a]=-1e9;J c:zg[a])tf[a]=K tf[a],sv(a,c)*Xm-Xz(a,c)-p7*vq[c]);}}Y4 eb(Vs,M qf){zx=!zx;Vx(hg,jw);Vx(z8,x2);Vx(pr,pd);W2(y6.Z0,y6.Ui);Vl l=lo[i];lo[i]=Wd-hi[i];hi[i]=Wd-l;fk[i]={S(hg Qx,Jf};Vx(pe[i],vq Qx;xc[i]=0;Yk<i;j++){Vx(SR[i*N+j],SR[j*N+i]);Vx(ua[Uo,ua[j]Qx;Vx(cm[Uo,cm[j]Qx;Vx(q0[Uo,q0[j]Qx;Vx(nt[Uo,nt[j]Qx;}}Kl<Vb;t Vo a E;Vu(a,N,-Hg Z1{S v=V4[t]X v>=0)a[v]=u;}Wn V4[t]=a[u];}qj.u1()Qt r9=[&](qd&x){W2(x.p.Z0,x.p.Ui);x.Kk;};Vx(zy,z6)X xz.p5){br fv{};fv.p5=xz.p5;Vu(fv.zd,N,-1)Vi a Vo b=xz.zd[a]X b>=0)fv.zd[b]=a,fv.n[b]=xz.n[a];}xz=fv D k6.tw U j3 E;Vu(j3,N,N)Vi a++){j3[k6.km[a]]=a;k6.v0[a]=Wd-k6.v0[a];}X9(j3,N,k6.km)Vi a++){k6.tv[a][N/64]&=~(Up(N%64))L Qk<a;b++W6&x=k6.tv[a][b/64]Qt&y=k6.tv[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Up(b%64),y^=Up(a%64);}}}r9(s);r9(xw);w.jb(s)Uu)Qd[Ue=Qd[k]+w.hh[k];Yg<Hk;i++)W2(ww.p[i],ww.p[i]+N)R c2 E,c3 E;Wn{Yr=U6,b=Ug L v:z8[u])a=K a,X0+Hg Ut)b=Z b,X0-1);c2[u]=a;c3[u]=b;}Xt tn=.47,dis=.65,qo=.72;Wn Xo)if(q0[Xw>-100. U i=Ww,j=X0;F tz=Yh a,W7,S d U q1=k-(d<k)V ec=Y((Yj[k]Jy[d])*jw[a]-(Yp[k]J8[d])*hg[a])*qy;S vm=J9,K c2[a]-q1,q1-c3[a]))Wt qo*Xj ec,-.4*x5,2.*x5)+dis*x5*Qu.24*vm);}V rk=Z tz(u,j,i),tz(v,Qc,j));q0[Xw=sv(U8*Xm-Xz(U8-.075*cm[Xw-tn*(rk+x5*.55*abs(i-j)/N);}vb(H2);Hr)Xp Y9 u7=32,t0=5;Ze constexpr Y fe=.29,b6=1.3;J7 arch(Wb Vn=Va(N)X jc&&Va(3)Q0)u=yh[Va(jc)]R v=ym[u][Va(32)]Xn;if(Va(3)Q0&&nr[u]){v=u;u=ms[v][Va(Z nr[v],5))]V5 b=Ww+1,c=X0 X b+2>c)Wo l=Z b,1+Va(t0)),q=Z N-c,1+Va(t0)Qs Va(2))l=z6[u]X Va(2))q=zy[v]R a=b-l,d=c+q;if(a<0||d>N)Wo ne=K{b+1,U6-4,Vg
-5}),nf=Z{c-1,Ug+6,X5+5}Qs nf<ne)W ll h6=Vt,e2=Yj[d]Jy[c],hc=Vw,h1=Yp[d]J8[c]R Vh[d-1],i=a?Hh-Kj,j=d==N?N:T[d],f=T[b],t=Kc-1];M k5=qb[i][f]+qb[t][j]+Jk;M sub=qb[i][x]+qb[u][f]+qb[t][v]+qb[y][j]V wl=b6/zk;Y qg=0;bz::n6 yr;J h=ne;h<=nf;h Vo k=T[h-1],z=T[h];M A=k5+qb[k][x]+qb[y][z],B0=sub+qb[k][z];qx m;Jv=b;m.j=c;Xx=d-1;Wu=S(A&Kf(B0&Yu;Wv=S(A Kg(B0 V9;Uv=(Yj[h]Jy[b])*hc-(Yp[h]J8[b])*h6+(Yp[c]J8[h])*e2-(Yj[c]Jy[h])*h1;Y js=uc[U1&4095]*wl;Y ed=Wu*Xm*Xr-Wv*2.e-6-Uv*Kh+js;if(ed+qa*Jz<=qg)G qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;F no=[]V6{W}R zh=w.zu(s,p,w.zb(p),no)X zh==w.q2 Xd q3=w.zu(s,p2,w.zb(p2),no)X q3==w.q2 Vy q9=Wz+js-qa*(zh+q3)X q9<=qg||!qt(s,p)||!qt(s,p2))G qg=q9;yr={m,h,zh+q3,q9,q9}D!yr.mid)W bz::ty(s,w,yr)Km}Zr Drift{Xy lag[32]E;S at=U4 mw=-1;Y ys(Yc,S n,Y n8,S jh,Y uh,Y ko U u8=0,xr=at++%n;Vl u=Kv,v K0;u8+=lag[xr][u]!=v;lag[xr][u]=v D at<=n)Q 1.;Y u9=(u8+.05*N)/(jh+.05*N)V co=(N*(1.-exp(-uh*8192*n*.46/N))+.05*N)/(n8+.05*N)V rel=Xj u9/co,.35,2.5)X mw<0)mw=rel;mw+=.17*(rel-mw)Wt pow(mw,ko);}}t1;Zr Purse{Y c E,p E,ha E,bb E;Zz j5(){X9(pe,N,ha);X9(vq,N,bb);X9(pe,N,c);X9(vq,N,p)W5 b7(){X9(ha,N,pe);X9(bb,N,vq)W5 ee(Yc Ud v8=.05;Y wn=.92;Y damp=.1;J i=1;i<N;i++Vn=Q5,v=Kv;M q=Jk V ef=(q&Yu*Wq-(q V9*X7;Y err=ef-c[u]-p[v]V d=v8*Xj err,-x5,x5)V r=.5;c[u]+=r*d+damp*v8*(ha[u]-c[u]);p[v]+=(1.-r)*d+damp*v8*(bb[v]-p[v])Ji y=0;Ye{pe[i]=ha[i]+wn*(c[i]-ha Qx+y*.5;vq[i]=bb[i]+wn*(p[i]-bb Qx+y*.5;}}}ui;Zr Filter{Y uj=-.9926;H my(Yb,Y ed,Y xl,Y q6,Y zk,Y qe,Y mz,H paid,P qc&w,Y qa I ed+xl<mz-1.78*x5)W F jk=V2 I i<0||j==N)Q 0.;S x=Kv,y=Q3];M q=qb[x][y]Wt(K4-(q&Yu*Wq+(q V9*X7)/x5;};Yl=Uk;Y d0=jk(a-1,b),d1=jk(Hi,c),d2=jk(c-1,a)V h=K{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})V q=(ed+xl)/x5;Y xa=(.37025)*(1.)+(.1487)*(q6)+(1.2146)*(1./(zk*x5))+(.09235)*(Qu xl/x5))+(.4611)*(Z 2.,q))+(.2091)*(h)+(-.895)*(g)+(-.2493)*(Xj Uv*Kh/x5,-1.,1.))+(-.46725)*Q1(q6>=vs))V p0=jk(a-1,a),p1=jk(Hi,b),p2=jk(c-1,c);xa+=(1.4348)*(K{p0,p1,p2}));xa-=(.273175)+.9926;H b8=xa>=uj;uj=Xj uj+.0022*(b8-(.72*(.45+q6))*paid),-6.,2.)Wt b8;}}n9;Zr Shuttle{S p E,at E,m,b9 E={},db=0;ll A E={},hd E={Jt j8{S v[9],n=0;ll o=0,h=0,c=0;Zz k5(He){v[n++]=u;c+=o*Ki;o+=hg[u];h+=Ki;}}x;Zr e3{S g=0,e=0;ll m0=U4 ca=0;}t;S node(Yr Xu a<0||a>=m?N:p[a]W5 xr(){Yg<m;i++Vn=p[i];at[u]=i;A[Qc]=A[i]+hg[u];hd[Qc]=hd[i]+Ki;}Wa)at[x.v[i]]=-1;}e3 kg Yi,P j8&y)P{He=node(a-1),v=node(b)Qt dd=[&](P j8&r)Jc r.n?qb[u][r.v[0]]+qb[r.v[r.n-1]][v]:Jk;}Qt z4=[&](P j8&r W6&z=xf.z4;Q r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[Xw;};M l=dd(x),r=dd(y)Wt{t.g+S(l&Kf(r&Yu,t.e+S(l Kg(r V9,t.m0+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(hd[m]-hd[b]),t.ca+(xf.zf?z4(x)-z4(y):0.)}W5 yt Yi,P j8&y,P e3&v){Ur+a+x.n,p+b,(m-b)*Yw);Wa)b9[p[a+i]=x.v[i]]=db;m+=x.n-y.n;x=y;t=v;xr();}H nd(Wb){++db;S root=jc&&Va(2)?Qp:Va(N)R x6=4;m=N;x=j8{};t={0,0,Vk,0.};X9(V1,N,p);X9(Yj.data(),N+1,A);X9(Yp.data(),N+1,hd)R z3=0;e3 ju;j8 Vj;Y z5=-1e12;Yk<4;j Vo xv=1+Va(x6),a=Xj root+1-xv+Va(xv),0,N-xv);j8 y;Yg<xv;i++)y.k5(p[a+i]);e3 v=kg(a,a+xv,y)V qr=Wq*v.g-Kq+pe[p[a+xv-1]]+vq[p[a]]+.3*r.ni()/zk;if(qr>z5)z5=qr,Vj=y,ju=v,z3=a;}yt(z3,z3+Vj.n,Vj,ju)V xl=uc[U1&4095]/zk;J ze=0;ze<16;ze Vo pj=0,z5=m,f=x.v[0],l=x.v[x.n-1];Wa Vn=x.v[i]L a:z8[u])pj=K pj,at[a]+Hg b:x2[u]Uy at[b]>=0)z5=Z z5,at[b])D pj>z5+x6)Wo qg=-1,xs=-1,gy=U4 qr=-1.e12,ng=0;e3 v8,J4;j8 uq;S c4=5;F z7=Yh eg,S Ws){j8 y;J n=0;n<=x6;n Vo a=eg-Ws*
n,b=a+n;if(Wi>m)Yy if(n Vn=p[Ws?a:Hi]X b9[u]==db)Yy if(Ws){y=j8{}L q=a;q<b;q++)y.k5(p[q])U0 y.k5(u)D a>z5||b<pj||(!ze&&!n))G e3 v=kg(a,b,y)V b5=Wq*v.g-Kq+xl X!n Ud jr=uy(s.hf,Xm,Xr*v.g)-Kq+xl-(v.m0-Vk)*qy*qe;if(jr+Q4*qa<=ng||vd.at-vd.gw[vd.xr(v.m0,s.Gi+v.g,s.Ei+v.e)]<=32 Xd d=0 X!w.zr){Vl u=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.qu(u,i)X h>8){d=w.q2;Yy}d+=w.za[u]*h;}}jr-=qa*(d-Q4)X d!=w.q2&&jr>ng)ng=jr,xs=a,J4=v,gy=d;G}Y d=0 X!w.zr)Wa Vn=x.v[i],off=a+i;d+=w.za[u]*K{0,U6-off-n,off-Ug});}ll m0=t.m0+x.c+A[a]*x.h+(hd[m]-hd[b])*x.o+Z x.o*y.h,y.o*x.h)V xa=b5+pe[y.v[n-1]]+vq[y.v[0]]-Kh*(m0-Vk)-qa*d;if(xa<-.54*x5)G xa+=.26*r.ni()/zk;if(xa>qr)qg=a,uq=y,qr=xa,v8=v;}};z7(z3,0)X pj<=z5)z7(pj,0),z7(z5,1);Yg<Z c4,jz[l]);i Vo a=at[uu[l*24+i]Xn]X a>=0)z7(a,1);}Yg<Z c4,nr[f]);i Vo b=at[ms[f][i]]X b>=0)z7(b+1,0)D xs>=0){yt(xs,xs,j8{},J4);X9(p,N,V1);s.Gi+=J4.g;s.Ei+=J4.e;Vk=J4.m0;s.ku();s.Kk;qx h;h.c=Wd;w.jq(s,h,gy-Q4);Hq Km}if(qg<0)W z3=qg+x.n;yt(qg,qg+uq.n,uq,v8);}W}S batch(Vs,RNG&r,Y q6,Y zk,Yz I q6<.065||q6>.958)Q 0;Q nd(s,w,r,zk,Vz);}}cb;Zr e4{Ze Y9 zn=128;S z3=-1,xx=0,qk=U4 z5=-1.e50;Zr Gene{qd s;Y nh,x0,mw;H uk;Zz wh(P qd&q,Y a,Y c,Y e){s=q;nh=a;x0=c;mw=e;uk=zx W5 face(I uk!=zx){W2(Wp,T.Ui);s.Kk;uk=zx;}}}zo[5],ff;S qm(Xu zn&1?2:zn&2?4:3 V5 jt(Xu zn&4?3:zn&8?12:6 Ji open(Xu zn&16?.18:zn&32?.475:.325 Ji c5(Xu zn&64?.70:zn&128?.947:.827 Ji zb(Xu open()*(zn&256?.56:zn&512?1.:.806)Ji v2(Xu 1.-(1.-c5())*(zn&1024?1.7:.78)Ji jj(Hp,Yz Ud qo=s.h9()-(qe-1.)*Vk*qy X!w.zr)Yk<N;j++)qo-=w.za[Q3]]*w.qu(Q3],j)*qa X(zn&2048)&&xf.zf)J j=1;j<N;j++)qo+=xf.z4[Q3-1]][Q3]]Wt qo Ji walk(Y f,Vs,Y&a,Y&c,Y&e,Yz,Y zk,H&jh I!zn)Q f;Y pj=open(),hi=c5(),qz=zb(),xs=v2(Qs f<qz)Q f*pj/qz;Y wv=hi+(1.-hi)*(f-xs)/(1.-xs)X xx==jt())Q wv;S m=qm()R qv=jt()*(m+(Ju?m-1:0)Qs Ju)qv=Js(Ju)Yk<jt();j++)qv+=K 2,m-j*m/jt())Qt U3=Yh j)Jc Ju?K 2,m-j*m/jt()):m;}V x=(f-qz)/(xs-qz)*qv;if(z3<0){Yk<m;j++)zo[j]J1;z3=0;ff=zo[0];}H w0=x>=qk+1||f>=xs X(!(zn&8192)&&x-qk>.55)||w0 Ud q=s.h9()-(qe-1.)*Vk*qy-qa*Q4;if(q>z5){ff J1;z5=q;}Xa w0){++qk;if(zn&16384)zo[z3]J1;Ym zo[z3]=ff X++z3>=Hn||f>=xs U zp[5]V qr[5]R n=Hn;Yg<n;i++){zp[i]=i;zo[i].face();qr[i]=jj(zo[i].s,w,Vz)L j=i;j>0&&qr[zp[j]]>qr[zp[j-1]];j--)Vx(zp[j],zp[j-1])D f>=xs)xx=jt();Ym++xx;z3=Kb b=zp[0],t=zp[n-1]X xx==jt()I b)zo[0]=zo[b]X!(zn&32768)&&xq>=qr[b])zo[0].wh(xw,a,c,e)U0{if(!(zn&131072)&&(qr[b]-qr[t]>(zn&262144?5.:zn&524288?0.:1.4)/zk)){zo[t]=zo[b];zo[t].nh=Qu zo[t].nh+(zn&1048576?.39:.15))D(Ju)&&Hn<n&&b>=Hn)zo[t<Hn?t:0]=zo[b];}}F&g=zo[z3];g.face();s=g.s;a=g.nh;c=g.x0;e=g.mw;w.jb(s);Qd[0]=0;Ye Qd[Qc]=Qd[i]+w.hh[i];Q4=Qd[N];z5=-1.e50;jh=true X!Q4)ql(s)D xx==jt())Q K hi,wv)Wt pj+(hi-pj)*(xx+Xj x-qk,0.,1.))/jt();}}m1;Y4 eh(Zw,X6,Jg,Y b3=1.,Y mu0=.0 I b3>.5&&N>=50)kw(Wl);ui.j5();xf.jb()V vf=.12;Xt curve=.11,df=1,ul=.982,CH=.059,fade=.058;Vr zn=1,qm=4,wj=6;Xt ej=1.82,ya=.35,pEnd=.747;nq=2;ro=.6;Y qq=1./p4;kh=29000/(qq*100+.002);V3){xc[i]=0;Yk<N;++j)ua[Uo=S(kh*(qq*sv(Hj)-Xz(Hj)));}kh*=qy;Xt live=.874,f9=1.4,rho=.27,vp=.05;Y mw=-1;S cc E;Ye cc[Kv]K0 R yu=8;Vr GRate=256;cp=1.18;u4=1;rs=7;cq=5;if(N>=50)for(Y&d:u3 Ud u=(Y7(1048576)+.5)/1048576.;d=-log(-log(u));}tj=.82;bf=.34;bg=.7;x5=Vd;mt=12;wr=1.63;ct=30;bh=5;vs=.039;Xt ek=.76,gateW=1,cd=1.5;Vr fx=8;tk=.30;ud=3;Xt lose=2.52;gs=bh;if(gs&&N>=50)xd()V q4=0;Xt ramp=lose*1.875,c6=.018;Vr liftR=7;wq=4;yo=6;f7=4;f8=GAP;Yg<4096;i++)
uc[i]=-log((i+.5)/4096.);rb=13;yg=4;f5=2;GAP=6;f6=6;rc=1.5;kp=.06;rg=.05;P H dh=N>=20,q8=b3>.5;if(q8){Vb=qj.z3=0;Vu(zy,N,1);Vu(z6,N,1)Ji zm=Xr+38.*Z.01,Xm)V T0=dh?zm*(q8?.38:.135):b3*p8(s,qw,1)V Tend=dh?zm*.055:T0*1e-4;Y zk=1./T0,nh=.0;long zd=U4 qz=Zs,el=1./K 1e-9,qi-qz);Vp long z2=0,zj=0;qc j4;qd ff;Y z5=-Z9 R dd=0 Zi P F&xx:x2)dd+=S(xx Z3);P M qf=N<50?0u:(4*dd<N?6:13);Vr fq=15-zn;if(qf)f4(qf);H vv=Qe&&Vk<=B;if(vv){Vu(j4.za,N,4);j4.jb(s);j4.zr=Yx Wn if(U6||Ug!=Wd)j4.zr=Zm}Y x0=1.;S zs=0;Xt wb=(Qe)?vc(s):.0;Y qa=.0,Ke;F vg=[&](){vv=false X!Qf)Q;F p=ji(T)X q5(p)&&z9(p)<=B)s.jb(p);Ym s=xw;Qf=0;Vp}R yv=0,mid0=0,late0=U4 yb=.625;Y t2=.385;constexpr Y sens=.92,dj=1.1,dk=.28;Y9 tau=15;Ze bz ce;RNG dl(qw.s^0xabb195c18ULL);RNG grow(qw.s^0xc0371793ULL)Zi;;zj++I(zj&255)Q0 Ud t=Zs;gt=1+ud+S(zj>>10)X t>qi)Yy Y w1=(t-qz)*el;H jump=Zm Y q6=vv?m1.walk(w1,s,j4,nh,x0,mw,Vz,zk,jump):w1;q4=q6;if(jump){vf=q6;z5=-1.e60;zs=0;zd=z2;Ye cc[Kv]K0;t1.at=0;Vl u=Kv;k6.km[u]=Qc==N?N:X1+1];k6.v0[u]=i;}Hr);Hq;Ke+ya*wb*K 0.,1.-q6/pEnd);qa=Qz,q6*q6/(ul*ul));zk=1./(Jb));}two.u2=q6;mt=q6<.44?12:12;yu=q6<.42?10:11;f5=3+(q6<.45?-1:1)*Q2(vv&&w1>=t2&&w1<.956&&!(zj&16383)){t2+=.25;vf=q6;ui.b7();eb(s,j4,qf);xo.xr();ui.j5();z5=-1e20;F dm=[](F xx U km E;Vu(km,N,-1);Ye if(xx[i]>=0)km[xx[i]]=i;X9(km,N,xx);};dm(cc);Yf<Z tau,t1.at)Kx dm(t1.lag[k])D vv&&q6>=vf){vf=q6+.052;if(q6>=.12&&q6<.959)xf.jq(s,q6);Ym xf.zf=0. D vv&&!(zj&2047)){z2+=cb.batch(s,j4,grow,q6,zk,Vz)D vv&&q6>=fe&&!(zj&(u7-1)))Yk<K 1,256/u7);j++)z2+=arch(s,j4,qw,zk,Vz)X vv&&ce.zn&&q6>=ce.qz&&q6<.982&&!(zj&(ce.r7-1))&&ce.r8(s,j4,dl,zk,Vz))++z2;if(Qe&&q6>=.08+xz.p5*.15)xz.jq(s)X Qe&&!(zj&16383))k6.ys(s,q6)X Qe I!Hk&&w1>=ww.qn){ui.b7();kw(Xm);vb(H2);ui.j5();}ww.wh(s,w1)D Qe&&w1>=yb&&w1<.975&&!U9){yb+=.085;qd b=xw;Y f=xq;ww.tu(b,qi,J9,Hk-960)Qs xq>f+Ua&&xq-s.h9()+qa*Qf>(qe-1)*(xw.qo-Vk)*qy){s=xw;if(vv){Qf=0;j4.jb(s);}}Xa N>=20&&(zj&16383)Q0 I!zj||(zj&Xq==0)Hr)D qf I q6>=.03 I!(zj&4095))ui.ee(s)D K2)vr(s,qw)X q8&&(zj&4095)Q0 Ud f=s.h9(Qs f>z5){ff=s;z5=f D(zj&(xo.j2?32767:Xq)Q0 I xo.j2&&Vb==16 I!(yv%8))qj.z3=12+late0++%4;Xk!(yv%2))qj.z3=6+mid0++%6;Ym qj.z3=yv/2%6;}yv++;qj.wh(ff);xo.xr();z5=-Z9;}Xa(zj&511)Q0 Vn=U5 zj>>8)%N);fz(s,u);fz(s,(u+1)%N);wp(s,u);wp(s,(u+1)%N);f3(u,qf);f3((u+1)%N,qf)D q8)Ke+ya*wb*K.0,1.-q6/pEnd);Xk mu0>.0)Ke+mu0*K.0,1.-1.2*q6)D vv Ud u=q6/ul;if(u>=1.)vg();Ym{if(zj&&!Qf)++zs;if(zj&&K2){x0=Xj x0*exp(.10*(CH*.18-zs/32.)),.04,4.);zs=0 X!j4.zr&&(zj Xn)Q0)j4.gp(s);}qa=Qz,u*u);}Xa dh&&zj&&K2 Ud rate=(z2-zd)/8192.;Y decay=qf&&q8?fade:.01;Y uh=ej*(qf?1.2:1.)*(q8?.019:.003)*pow(decay,q6*(1+curve*(1-q6))*df)R yw=0;Vl&h=cc[Kv],v K0;yw+=h!=v;h=v Ji n8=N*(1-exp(-f9*uh*8192/N))V u9=yw/(n8+.02)X Qe){u9*=k6.wx;if(q6>=dk)u9*=dj*t1.ys(s,tau,n8,yw,uh,sens)D mw<0)mw=u9;mw+=(u9-mw)*rho;Y v8=Xj-vp*log(.025+live*mw+(1-live)*rate/(uh+1e-6)),-.06,.06);nh=Xj nh+v8,-1.8,1.);zd=z2;}zk=1./(Jb));}vt=wr/zk;qx m;Y jd=-Q2(qf&&zj%GRate==0 I!be(Wj,zk,qe,vv?qa:0,jd))G}Xk qf&&(qw.s>>60)<(M)zn I!((qw.s&7)?rp(Wj,qm,wj):four(Wj,qm,wj)))G}Xk qf&&U5 qw.s>>60))<zn+fq I V6(qw.s>>48&15)<yu I!fan(Wj,zk,Vz*Z 10,Qf),jd))G}Xk!rn(Wj))G}Xk!kg(Wj,qf)Vy d=Wz X vv){d+=xf.k5(X2 R j3=j4.zb(m)V xl=Jp;F dn=[&]Q1 mz I V8||q4<c6)Q;Y w2=xl*(lose+q4*q4*ramp)X q4>=vs+.01&&d+w2<=mz&&U5 qw.s>>34)&15)<fx I d+w2+cd*x5<=mz&&d+xl+1.78*x5<=mz)Q;F jk=Us I Wi>=N)Q 0.;S Vh[b]Jm]Wt K4-(e&Yu
*Wq+(e V9*X7;}V ng=K{jk(C-1,Uw),jk(Xx,C),jk(Uw-1,Uk)});w2=gateW*w2+ek*ng D n9.my(Vf,d,xl,q4,zk,qe,mz,d+w2>mz,j4,qa)&&qt(X2){zv=q4>=vs?mt:Js(ki(s,j4,m,d+xl,Vz,zv)){Hq;++z2 X!Qf)Vp}}}X d+xl+qa*j3<=0){dn(0);G}F x4=Yh x)Jc d+xl<=qa*x;}R q9=j4.zu(Vf,j3,x4)X q9==qc::q2||x4(q9)I!V8&&q4>=c6 U z0=T[C],z1=T[Uw]R gy=j4.zr?0:j4.q0[C]*j4.qu(z0,C+Uk-Uw)+j4.q0[Uw]*j4.qu(z1,C);dn(qa*(gy-j3));}G}if(vd.tl(Vf,d+xl-qa*q9)Wh!(V8==2?wk(X2:V8?jy(X2:qt(X2)I!V8&&S(qw.s>>50&15)<liftR&&lift(Vf,j4,xl,Vz,qw)){z2++X!Qf)Vp}G Xa!V8){v9(s,j4,m,q9)U0{xn(X2;j4.jq(Vf,q9);}Hq U0{if(d<0&&d+(Jp)<=0 Wh!jo(X2)G xn(X2;}z2++X!Qf&&(d>0||vv||qe!=1.)&&Vk<=B)Vp}ui.b7();vg();Vp jc=0 Xp uint16_t j9 W8;Xl zl=0;Y4 uv(I!Hk){zl=0;Q;}V3)memset(j9[i],0,Jq(uint16_t)*N)L r=0;r<Hk;++r){P Xf*xx=ww.p[r];Yf+1<Qi)j9[xx[k]][xx[Ue]++;}zl=Hk;}Je kc Yi I Wi<0||a>=N||b>=N||!zl)Q.0;Q Qu Y(j9[a][b])/zl);}LX Zr Band{using fi=Zp;Zr vw{fi a,b;vw operator&(vw x Xu{a&x.a,b&x.b};}vw operator|(vw x Xu{a|x.a,b|x.b}W5 fd(W7){Hs|=Up(k&63)W5 del(W7){Hs&=~(Up(k&63))V5 Vj(Xu a?Xb(a):64+Xb(b)V5 pop(I a U i=Xb(a);a&=a-1;Q i V5 i=Xb(b)+64;b&=Hi;Q i;}H has(W7 Xu(Hs>>(k&63))&1 V5 qk(Xu J5(a)+J5(b);}operator H(Xu a||b;}};Ze vw qs(S i)Jc{i<64?(Up i)-1:Qa,i<=64?0ULL:(Up(i-64))-1}Xp Y9 hk=128,hd=1<<16,he=1024,h7=24;Zr Job{S at,to,dq,fg,kl,zd,xv,qi;ll o,p;vw z8,em;Jt Line{vw y4,e1;S tm,zd;M hash;Y qr;Jt Ed{Y ed,f;M code;S src;Xy vx;Jt Back{Xy en,vx;}R qm=244,m2=15,x6=112,fh=6;Y je=1.;Y rk=.188,wz=.044,ds=.24,disp=.12;S m3[he*(h7+8)]V eo=.11,bins=126;Y dt[4096]V ep=.1,mix=1.37,yu=.81,grip=1;S brk E={}R tries=5,land=2;Y cf=1.04,dw=.6,wide=1.4;Qj>my(Kd U n=Z{N,126,x6/2+Y7(x6)}Qs We>=yu U qz=Y7(N-n+1)X Y7(5)Q0)qz=Y7(2)?0:N-n;Vu(brk,N,1)Wt{qz,qz+n}V5 qk=Z land,(n+10)/11)V j7=Vd,dx E,v5 E;S vh E,vu[2]R zh=N,q3 Qw i=1;i<N;i Vo a=Q5,b=X1]V ev=Qn;dx[i]=(ev-grip*(pe[a]+vq[b]))/j7+mix*(zl?kc(Uz:xz.zf(Uz);vh[i-1]=i;}dx[0]=.5;Y g=1.e6;S Vj=Y7(N),Xe=Y7(N)L r=0;r<tries;r Vo i=1+Y7(Wd),a=Q5 R e5=Z jz[a],14)X!e5 Xd u=zg[a][Y7(e5)]R j=Ww X!j||abs(j-i)<n/6||abs(j-i)>dw*N Vy b=dx[i]+dx[j]+(pe[a]+vq[u]-sv(a,u)*Xm+Xz(a,u))/j7;if(b<g)Vj=i,Xe=j,g=b;}vu[0]=Vj;vu[1]=Xe;Y fuzz=ep*(.5+We)V w=wide*Z N,K n,S(n*(1+We))))L i=1;i<N;++i U d=N;Yk<qk;j++)d=Z d,abs(i-vu[j]))V z=(d*qk-.42*n)/w;Y near=z;v5[i]=near+cf*dx[i]-fuzz*u3[X8 Xn];brk[i-1]=0;}Uh(vh,vh+n-1,vh+Wd,Us)Jc v5[a]<v5[b];});Yf<n-1;k Vo i=vh[k];zh=Z i,zh);q3=K i,q3);brk[i-1]=1;}zh=J9,zh-1);q3=Z N,q3+1)X zh<n/6)zh=Js(N-q3<n/6)q3=N;Q{zh,q3}V5 k2=0,tab[hd]={},loc[hd],own E,kd[hk],xt;M xa[hk]V qr[hk][hk],dy[hk],kp[hk],xg,j7;ll po[hk],pp[hk]R pi[hk];Job vx[hk];Ed we[he*(h7+8)];Line Xg[he],v2[he];Back c7[hk][he];Band(){RNG gen(212733)Zi F&x:xa)x=gen.qn()Ji w Yi)P{Zj e=qb[a][b]Wt(e&Yu*xg-(e V9*X7 W5 cg(Kd,S l,S r,H yf){j7=Vd;xg=Xm*Xr;S m=0;Vu(own,N,-Hg i=l;i<r;U j=Qc;Yv j<r&&!brk[j-1])++j;Job&z=vx[m++];z.at=i;z.to=j;i=j;}xt=m;if(yf)W2(vx,vx+m);po[0]=pp[0]=pi[0]=0;Yg<m;i++W6&z=vx[i]R a=z.at,b=z.to;S pj=0,z5=N;Uc Vn=Y6;own[u]=i;pj=K pj,U6-k+a);z5=Z z5,Ug-k+a);}z.xv=b-a;z.dq=yf?r-z5-z.xv:pj-l;z.fg=yf?r-pj-z.xv:z5-l;z.o=Vt;z.p=Vw X yf)Vx(z.o,z.p);z.kl=T[yf?Hi:a];z.zd=T[yf?a:Hi];po[Qc]=po[i]+z.o;pp[Qc]=pp[i]+z.p;pi[Qc]=pi[i]+z.xv;kd[i]=i;}sort(kd,kd+m,V2)Jc vx[i].fg<vx[j].fg;});Yg<m;i++)vx[kd[i]].qi=i;S zb=l?T[l-Kj,qn=r<N?T[r]:N;vx[m].zd=yf?qn:zb;vx[m].kl=yf?zb:qn;F er=Us)Jc yf?w(b,a):w(Uz;}L a=0;a<=m;a++Vn=vx[a].zd,b=a==m?
0:a+1,v=vx[b].kl;Y z=er(U8;kp[b]=z;dy[a]=(u==N||v==N)?z*.5:((1-ds)*.5*(z+(yf?vq[u]-pe[v]:pe[u]-vq[v]))+ds*(yf?vq[u]:pe[u]));}Yg<=m;i++){Job&d=vx[i];d.em={};d.z8={}X i<m)Yt=d.at;k<d.to;k Vo v=Y6 L a:(yf?x2[v]:z8[v])Uy own[a]>=0&&own[a]!=i)d.z8.fd(own[a])Ji jj[h7]R nn=0,ind[h7]R k=i==m?0:Qc;Yk<=m;j++Ud zu=er(d.zd,vx[j].kl)-kp[j]+dy[j?j-1:m]-dy[i];qr[Uo=zu/j7;if(zl&&j!=m&&j!=i&&j!=k Ud ns=yf?kc(vx[j].kl,d.zd):kc(d.zd,vx[j].kl)X ns>.01)zu+=.12*j7*ns D j==m||j==i||j==k Vy z=zu-disp*j7*(.014*abs(pi[k]-pi[j])+.2*Z 4,K{0,vx[j].dq-pi[k],pi[k]-vx[j].fg}))Qs nn==m2&&jj[nn-1]>=z Xd t=Z nn,m2-1);Yv t&&jj K1<z)jj[t]=jj K1,ind[t]=ind K1,--t;jj[t]=z;ind[t]=j;nn=Z nn+1,m2);}Yk<nn;j++)d.em.fd(ind[j]);}}Zz nq(Zw,X6,S l,S r,H yf,Y ky){cg(s,qw,l,r,yf)R m=xt;Line*x=Xg,*y=v2;x[0]={qs(m),qs(m),0,m,0,0}R n=1,qg=-1,ix=U4 z5=1.e-12,pj=-1.;S w3=0,id0=-1;Y ev=rk*j7*(.4+1.2*We),eta=wz*j7*1.7*We V nz=je*qy/j7;ev/=j7;eta/=j7;Yg<4096;i++)dt[i]=eta*u3[X8 Xn];Yf<m&&n;k++Hv S e5=0;k2++R yx[256]={}V floor=pj-eo;vw dz={~qs(k+1).a&qs(m).a,~qs(k+1).b&qs(m).b};Yk<n;j++W6&t=x[j];vw a=t.y4;S w=kd[t.e1.Vj()],yy=vx[w].fg,at=t.tm;if(yy<at Xd v=t.zd;vw u6={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u6.qk();vw vi=(u6|vx[v].em)&a;S kv=u6.Vj(Qs kv+1<m&&a.has(kv+1))vi.fd(kv+1)X yy==at)vi={},vi.fd(w);Yv vi U i=vi.pop()Qt&z=vx[i]X z.dq>at||z.fg<at||(i!=w&&yy<at+z.xv)||(z.z8&a)Xd g=gaps+S(i&&a.has(i-1))+S(a.has(Qc))-Q2(g>fh)G ll hj=Js(i!=kv){vw b=a&qs(i);Yv b Vn=b.Vj()R e;if(u<64){fi ks=(~b.a)&(Qa<<u)X ks){e=Xb(ks);b.a&=(Qa<<e)U0{e=64;b.a=0;}}Ym{fi ks=(~b.b)&(Qa<<(u-64));e=64+Xb(ks);b.b&=(Qa<<(e-64));}hj+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qr+qr[v][i]-hj*nz;vw wv=a;wv.del(i)X wv.a==dz.a&&wv.b==dz.b Ud qo=d+qr[i][Ue X qo>z5)z5=qo,qg=k,w3=j,id0=i;}M h=t.hash^xa[i]R b=(h+xa[i]*13585u)W9;Y fit=d-ev*g+dt[X8&4095]X fit<floor&&n>qm/2&&h!=0 Xd e;if(tab[b]==k2&&we[loc[b]].code==h&&we[loc[b]].vx==i){e=loc[b]X d<=we[e].ed)G yx[m3[e]]--U0 tab[b]=k2,loc[b]=e=e5++R bin=84+S(Xj(fit-pj)*bins,-84.,171.));yx[bin]++;m3[e]=bin;we[e]={d,fit,h,j,(Xy)i};}}S fh=qm,vy=255;Yv vy>0&&fh>yx[vy])fh-=yx[vy--]X e5>=qm)pj+=(vy-84)/bins;Ym pj=K-2.5,pj-.2);n=0;Y1<e5&&n<qm;a Vo b=m3[a]X b<vy||(b==vy&&--fh<0)Xd j=n++Qt&c=we[a]R i=c.vx;F&z=vx[i]Qt&t=y[j];t=x[c.src];c7[k][j]={(Xy)c.src,(Xy)i};t.qr=c.ed;t.y4.del(i);t.e1.del(z.qi);t.tm+=z.xv;t.zd=i;t.hash=c.code;}Vx(x,y)D qg>=0 U ids[hk];ids[qg]=id0;ix=w3;Yt=qg-1;k>=0;k--W6 z=c7[k][ix];ids[k]=z.vx;ix=z.en;}F p=T;Yr=yf?r-pi[qg+1]:l;Yf<=qg;k++W6&z=vx[ids[yf?qg-k:k]]L j=z.at;j<z.to;j++)p[a++]=Q3]D!q5(p))Q;if(z9(p)>B)je=Z 32.,je*1.35);Ym{je=K 1.,je*.91)X me(p)>s.h9()+1.e-12)s.jb(p),Vp}}}Zz ty(Zw,X6,Y ky){Yv Zs<ky W6[l,r]=my(s,qw)R a=r-l;nq(s,qw,l,l+a,Y7(2),ky);}}};Y4 d3(Zw,Jg){O>yd(N),w4(N);H vj=Yx Yv vj&&Zs<qi){vj=Zm Y1<N&&Zs<qi;a++)J xv=1;xv<=4;xv++)J dir=0;dir<2;dir++)J d=1;d<N;d++){qx m;V8=Js(dir==0){Jv=a+xv;Xx=Uw+d-1 U0{Uw=a;Xx=a+xv-1;C=a-d D C<0||Xx>=N||Uw>Xx)Yy jm(X2 X jp(Vf,1)>Ua&&jo(X2){xn(X2;vj=Yx}Xa Hl)Yy V3 U fs=N,lp=-1;Wg:x2[Kv])fs=Z fs,X0)L u:z8[Kv])lp=K lp,Ww);yd[i]=fs;w4[i]=lp;}Y1+2<N&&Zs<qi;++a U x=Hh],cMax=Z{Wd,hi[x],yd[a]-1})L c=a+2;c<=cMax;++c U y=Kc]X lo[y]>a||w4[c]>=a)G qx m{};V8=1;Jv=-1;Xx=c;u0(X2 X jp(Vf,1)>Ua&&k9(X2){xn(X2;vj=Yx Yy}}}}Vp}Y4 ja(qd&jf,Ux&zp){qd jg;jg.jb(zp);H d4=jf.qo>B?jg.qo<jf.qo:jg.qo<=B&&jg.h9()>jf.h9()+Ua;if(d4&&q5(zp)){jf=Jj(jg);ql(jf);}Jr w5(Zw,X6,S zh,
S q3,Y k3){Zr c8{O>vk,w6;Zh<ll>x7{0};}xu[2];O>c9(N,-1),jj(N,0)R zi=0;Vr nd=1+Y7(6)L k=zh;k<q3;U ky=Z q3,k+1+Y7(nd))Zi;k<ky;++k U v=Y6;c8&c=xu[zi];c9[v]=zi;c.vk.W4;jj[v]=S(c.vk Z3);c.x7.Zk c.x7.Ws()+U7);}zi^=1 D Ql.Xc)Q;J d=0;d<2;++d)Wg:xu[d].vk U yz=0;U2 Uy c9[u]==1-d)yz=K yz,jj[u]);xu[d].w6.Zk yz);}Vr n0=Kn Z3,n1=Ql Z3,um=2*(n1+1);Xt q7=-1e100;Ka>dp((n0+1)*um,q7);Zh<M char>xe(dp Z3,0);Vr zb=Xv(zh-1),v2=Xv(q3);Xt m4=Wl;F er=Yh u,Un m4*sv(U8-Xz(U8;};dp[0]=dp[1]=0;Yg<=n0;++i)Yk<=n1;++j U x8=i*um+2*j,k=zh+i+j;if(dp[x8]==q7&&dp[x8+1]==q7 Xd prev0=i?Kn[i-1]:zb,prev1=j?Ql[j-1]:zb;ll y5=L0+Yj[zh]+xu[0].x7[i]+xu[1].x7[j]L d=0;d<2;++d U h=d?j:i,other=d?i:j;P c8&c=xu[d]X h==S(c.vk Z3)||c.w6[h]>other Xd v=c.vk[h]X k<Vg||k>X5 Vy f0=dp[x8]+er(prev0,v),f1=dp[x8+1]+er(prev1,v)R pb=d?x8+3:x8+um;dp[pb]=K f0,f1)-k3*Y(y5*Um)/B;xe[pb]=f1>f0;}}S i=n0,j=n1,off=i*um+2*j;S d=dp[off+1]+er(Ql.Ws(),v2)>dp[off]+er(Kn.Ws(),v2);O>p=T;Yt=q3-1;k>=zh;--k U km=xe[i*um+2*j+d];Qg=d?Ql[--j]:Kn[--i];d=km;}ja(s,p);Jr ke(Zw,X6,S qm,S es,Y k3,Jg){Zr et{S J6,J4,un,m5;ll x7,qe;};Zh<et>xt;O>w3(N)Vi U b=Z N,a+1+Y7(es));et u{a,b,0,N,Vt,Vw}L h=a;h<b;++h U v=T[h];w3[v]=xt Z3;u.un=K u.un,Vg-(h-a));u.m5=Z u.m5,X5-(h-a));}xt.Zk u);a=b;}Vr n=xt Z3;qm=Z qm,n);Vr t3=1<<(qm-1),x6=2*qm,jv=t3*x6;Xt q7=-1e100;O>d5(n*qm,0)L Xg=0;Xg<n;++Xg)Kl<qm&&Xg+t<n;++t){P et&u=xt[Xg+t]L h=u.J6;h<u.J4;++h)J p:z8[T[h]]U n5=w3[p]X n5>=Xg&&n5!=Xg+t)d5[Xg*qm+t]|=1<<(n5-Xg);}}Xt xg=Wl;Ka>bn(n*(4*qm+1))L a=0;a<n;++a)J b=J9,a-2*qm);b<Z n,a+2*qm+1);++b U x=T[xt[a].J4-1],y=T[xt[b].J6];bn[a*(4*qm+1)+2*qm+b-a]=xg*sv(x,y)-Xz(x,y);}Ka>dp(jv,q7),qn(jv);Zh<M Xy>Ws((n+1)*jv);O>qk(t3),y2(1<<qm)L m=1;m<t3;++m)qk[m]=qk[m>>1]+(m&Hg m=1;m<(1<<qm);++m)y2[m]=(m&1)?1+y2[m>>1]:0;dp[qm-1]Qw kr=0;kr<n;++kr I(kr&7)Q0&&Hl)Q;fill(qn.Z0,qn.Ui,q7)L m=0;m<t3;++m U Xg=kr-qk[m]X Xg<0||Xg>=n Xd kf=m<<Q2(n-Xg<qm&&(kf>>(n-Xg))Xd q1=xt[Xg].J6;ll y5=L0+Yj[q1]L ks=kf;ks;ks&=ks-1){P F&u=xt[Xg+Vv(ks)];q1+=u.J4-u.J6;y5+=u.x7 V5 kj=((1<<Z qm,n-Xg))-1)&~kf Zi;kj;kj&=kj-1 U t=Vv(kj),b=Xg+t X(d5[Xg*qm+t]&~kf)||q1<xt[b].un||q1>xt[b].m5 Xd w7=kf|(1<<t),kq=y2[w7],pb=(w7>>(kq+1))*x6+qm+t-kq;Y qg=q7;S kp Qw z=0;z<x6;++z Ud v5=dp[m*x6+z]X v5==q7)G Yr=Xg+z-qm;if(a>=0)v5+=bn[a*(4*qm+1)+2*qm+b-a]X v5>qg){qg=v5;kp=m*x6+z;}Xa qg==q7)G qg-=k3*Y(y5*xt[b].qe)/B;if(qg>qn[pb]){qn[pb]=qg;Ws[(kr+1)*jv+pb]=kp;}}}dp.Vx(qn)V5 z=max_element(dp.Z0,dp.Z0+x6)-dp.Z0 X dp[z]==q7)Q;O>p(N)R J4=N;J kr=n;kr>0;--kr U Xg=kr-qk[z/x6],n5=Xg+z%x6-qm;P F&u=xt[n5];J4-=u.J4-u.J6 Jh(Wp+u.J6,Wp+u.J4,p.Z0+J4);z=Ws[kr*jv+z];}ja(s,p);Jr w8(Zw I N>18||Vk<=B)Q;Vr U3=1<<N;Zh<ll>y5(U3,L0),qg(U3,B+1);Zh<M char>xe(U3);O>yz(N,0)Qh)J p:z8[v])yz[v]|=1<<p;qg[0]Qw zz=0;zz<U3;++zz I zz)y5[zz]=y5[zz&(zz-1)]+hg[Vv(zz)]X qg[zz]>B Xd q1=Hc(zz)L zh=(U3-1)^zz;zh;zh&=zh-1 U v=Vv(zh)X(yz[v]&~zz)||q1<Vg||q1>X5)G ll qo=qg[zz]+y5[zz]*Um+U7*t8[v]R pb=zz|(1<<v)X qo<qg[pb]){qg[pb]=qo;xe[pb]=v;}}Xa qg.Ws()<=B){O>p(N)R zz=U3-1;Yt=Wd;k>=0;--k){Qg=xe[zz];zz^=1<<Qg;}s.jb(p);Vp}}CW J7 w9(Zw,Jg){O>zp(N),yz(N)Qh)U2)yz[v]|=1<<u;M eu=0;H y3=Zm F e7=[&](F&&self,W7,S zz,ll y5,ll qo,Y g,Y e)->Zz{if((++eu&4095)Q0&&Hl)y3=Yx if(y3||qo>B)Q;if(k==N Ud f=mc(g)-Y(qo)/B-.002*e;if(f>xq){s.jb(zp);Vp}Q;}V0 Uy!(zz&(1<<v))&&X5<k)Q;V0 I(zz&(1<<v))||(yz[v]&~zz)||Vg>k Xd zd=k?zp[k-1]:-1;zp[k]=v;self(self,k+1,zz|(1<<v),y5+U7,qo+Um*y5+t8[v]*U7,
g+sv(Ky,e+rv(Ky);}};e7(e7,0,0,L0,0,0,0)Wt!y3;Jr uw(Zw,Jg I N<=10||Hl)Q;Zh<O>>hj(N+1);Zh<ll>t4(N+1,L0)R ew=0;Yf<=Qi){V0 I X5<k)t4[k]+=U7;Xk Vg<k&&X5>=k)hj[k].W4;}ew=K ew,V6 hj[k]Z3)X ew>20)Q;}Zh<O>>uo(N+1,O>(N,-1));Yf<=Qi)J Qk<V6 hj[k]Z3;++b)uo[k][hj[k][b]]=b;F ma=[&]Q1 xg,Y qe)->O>{Zr St{Zj zz;Xf zd;Y v5;S xe;};Zh<Zh<pair<Xf,Xf>>>v6(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,.0,-1});Y9 d6=1<<20,m6=24000;Zh<Zp>d7(d6,Qa);O>ex(d6,-1),pk;pk.reserve(16384);Yf<Qi I(k&7)Q0&&Hl)Q{}R v7=0,kk=-1;O>elig;V0)if(Vg<=k&&X5>=k){elig.W4 X X5==k I uo[k][v]>=0)v7|=1<<uo[k][v];Ym kk=v;}}S szK=V6 hj[k]Z3,t5[22]L Qk<szK;++b)t5[b]=uo[Ue[hj[k][b]];Zr EI{S v,ob,nb;Zj ch;};Zh<EI>einf;Wg:elig){H blk=Zm Zj ch=0;U2 I Ug<k Xd bu=uo[k][u]X bu>=0)ch|=1u<<bu;Ym{blk=Yx Yy}Xa!blk)einf.Zk{v,uo[k][v],uo[Ue[v],ch});}F&curL=lay[k&1]Qt&vl=lay[!(k&1)];vl.clear()L q1:pk){d7[q1]=Qa;ex[q1]=-1;}pk.clear()L si=0;si<V6 curL Z3;++si){P St&st=curL[si];Zj ga=W3 v7&~st.zz;S gb=Hc(ga)+(kk>=0?1:0)X gb>1)G ll y5=t4[k];Zj mm=st.zz,proj=0;Yv mm U b=Vv(mm);mm&=mm-1;y5+=hg[hj[k][b]]R nb=t5[b]X nb>=0)proj|=1u<<nb;}for(P F&ei:einf U v=ei.v;if(ei.ob>=0&&((st.zz>>ei.ob)&1u)Wh gb==1 I kk>=0 I v!=kk)G}Xk ei.ob<0||!((ga>>ei.ob)&1u))G Xa(ei.ch&~st.zz)!=0)G Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)V lk=st.zd>=0?(xg*sv(st.Ky-Xz(st.Ky):.0;Y nv=st.v5+lk-qe*Y(y5*Um+U7*t8[v])*qy;Zp xa=((Zp)nm<<10)|(Zp)(v+1)R h=U5 xa*Jx)>>(64-20));Yv d7[h]!=Qa&&d7[h]!=xa)h=(h+1)&(d6-1)X d7[h]==Qa){d7[h]=xa;ex[h]=V6 vl Z3;pk.Zk h);vl.Zk{nm,(Xf)v,nv,si})U0{S ix=ex[h]X nv>vl[ix].v5){vl[ix].v5=nv;vl[ix].xe=si;}}}Xa vl.Xc)Q{}X vl Z3>m6){Uh(vl.Z0,vl.Z0+m6,vl.Ui,[](P St&a,P St&b)Jc a.v5>b.v5;});vl.V7(m6);}v6[Ue.reserve(vl Z3)Zi F&v:vl)v6[Ue.emplace_back(v.zd,v.xe);}F&fin=lay[N&1]X fin.Xc)Q{}R bi Qw i=1;i<V6 fin Z3;++i)if(fin[i].v5>fin[bi].v5)bi=i;O>ord(N)R ci=bi;Yt=N;k>=1;--k){ord[k-1]=v6[k][ci].Vj;ci=v6[k][ci].Xe;Hd ord;}V Ke;J it=0;it<5&&Zs<qi;++it Ud xg=1./K 1.,vn+(U9?s.hf:xw.hf))Qt p=ma(xg,qe)X p.Xc)Yy ll c=z9(p)V d8=xq;ja(s,p)X c>B)qe=Z 1e6,qe*2.5+.5);Xk qe>1.)qe=K 1.,.5*(1.+qe));Xk it>=1&&fabs(xq-d8)<Ua)Yy}}S main(){T_START=CK::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xt TL=atof(envs("ROUTE_TL","4.75"));RNG qw(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);nj();N Wx;L0=zw();B=zw();Qv.V7(N);hg.V7(N);jw.V7(N);t8.V7(N);vn=0;Ye{Qv[i]=fj();hg[i]=zw();jw[i]=zw();t8[i]=zw();vn+=Qv[i];pl+=jw[i]*L0+hg[i]*t8[i];}SR.assign(Zt)N*N,0)Jw[i]=Z ux(),100000u)Jw[i]|=Z ux(),1000u)<<17;S hk Wx;x2.Uj,{});z8.Uj,{})L e=0;e<hk;e++Vn Wx-1,v Wx-1;x2[u].W4;z8[v].Zk u);}lo.V7(N);hi.V7(N);Ye{lo[i]Wx-1;hi[i]Wx-1;}h2=vn+100.*(Wd);qy=1./Q1)B;vo();Ye fk[i]={S(hg Qx,Jf}V t6=0;Y1<N;a++Ud m Qw Qk<N;b++)m=K m,sv(Uz);t6+=m;}p4=K 1.,vn+.7*t6);ra=.15;mo();kw(1./p4);xp();K3>kn;O>ey=kt([](S,Un zt(v);}Qs ey.Xc||!q5(ey)){Vc none(N,0);ey.clear();nk(none,0,&ey);}Hm"edf",ey}Qs N>1)Hm"sidney",ji(y8(Z Kw.14,Zs+.55)))}Qs N>1)Hm"nn",kt([](S zd,Un zd<0?1e-9*zt(v):fp(Ky;})})V jl=Js(N>1&&N<=600)Hm"cc",ji(p6(jl))}Qs N>10)mh(kn,qw,Kw.13);qd k8;H ez=Zm Y ye=-Z9;ll xm=numeric_limits<ll>::K)Zi F&[name,p]:kn I!q5(p))G ll c=z9(p)V f=me(p);H e0=!ez||(c<=B&&(xm>B||f>ye))||(c>B&&xm>B&&c<xm)X e0){k8.jb(p);ez=Yx ye=f;xm=c;}Xa!ez I!q5(ey))Q 1;k8.jb(ey);}ql(k8);H exact=N<=10&&w9(k8,Kw.8)X N>=2&&!exact){w8(k8);uw(k8,Z Kw.25,Zs+.45)Qs k8.qo>B){ke(k8,qw,7,1,1e10,Kw.2)L va=0;va<8&&k8.qo>B
&&Zs<Kw.18;++va)w5(k8,qw,0,N,1e6)L t7=0;k8.qo>B&&Zs<Kw.96;++t7){qd z7=k8;if(t7%3==1){P F&p=kn[Y7(kn Z3)].Xe;if(q5(p))z7.jb(p);}wm(z7,qw,Z Kw.96,Zs+Kw.065)Qs z7.qo<k8.qo)k8=Jj(z7)X k8.qo>B)ke(k8,qw,7,1+Y7(5),1e10,Kw.96);}}ql(k8);{S up=0;V3)up+=hi[i]-lo[i];xo.j2=up>.26*N*N&&hk<2*N;Y ug=N>=150&&up>.22*N*N&&hk<3*N?.91:.82;eh(k8,qw,Kw(N<50?.962:ug),.7);k8=U9?k8:xw;if(N>=50&&!U9 Ud tm=Zs X Hk)ww.tu(k8,Z Kw.945,tm+Kw.05));uv()V preBF=xq;Ze Band w;w.ty(k8,qw,Kw.98)X Hk&&xq>preBF+Ua&&Zs<Kw.990){k8=xw;ww.tu(k8,Z Kw.992,Zs+Kw.015),J9,Hk-960));}}}qd s=U9?k8:xw;d3(s,Kw.994)X!U9&&Zs<TL){s=xw;d3(s,TL);}}Ux&uq=(!U9&&q5(xw.p)&&z9(xw.p)<=B)?xw.p:k8.p;string buf Uu){buf+=to_string(uq[zx?Wd-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)Wt 0;}
