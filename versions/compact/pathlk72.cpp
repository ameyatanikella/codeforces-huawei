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
#define H continue;
#define P const
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define Zl false;
#define X ;if(
#define M unsigned
#define J auto
#define Zp uint64_t
#define Zq elapsed()
#define U s.p
#define Zs struct
#define Zt (size_t
#define K [505]
#define Zv size_t
#define Zw qd&s
#define Zx void
#define W bool
#define Zz u=0;u<N;u++)
#define Z0 begin()
#define Z1 i=0;i
#define Z min(
#define Z3 v=0;v<N;
#define Z4 .size()
#define Z5 inline
#define G Q Zl
#define V ){S
#define O Zh<S
#define Z9 numeric_limits<Y>::infinity()
#define Ya Q true;
#define Yb P Zw
#define Yc Zw,P qw&m
#define Yd E k=0;k
#define Ye (S a,S b
#define Yf s.PO
#define Yg [&](S
#define Yh s.qy
#define Yi S a=m.a,b=m.b,c
#define Yj E Z1
#define Yk else
#define I ){if(
#define R ;S
#define Yn s.PP
#define Yo S a
#define T ;E
#define Yq E k
#define Yr E j=0;j
#define Ys 524287)
#define Yt P qw&m
#define Yu while(
#define Yv true;
#define Yw break;
#define Yx sizeof(S)
#define Yy a=m.a,b=m.b,c
#define Yz E a=0;a
#define F max(
#define Y1 )H S
#define Y2 Yu IN[IP]>='0'&&IN[IP]<='9'
#define Y3 Ze Zx
#define Y4 Ze Z5
#define Y5 Y qe,Y qa
#define Y6 U[k]
#define Y7 qv.qf
#define C ;}if(
#define Y9 r.qf
#define Xa }if(
#define Xb __builtin_ctzll
#define Xc empty()
#define L ;Y
#define Xe second
#define Xf int16_t
#define Xg front
#define Xh &65535
#define Xi IN[IP]
#define Xj constexpr S
#define Xk Yk if(
#define Xl Ze S
#define Xm clamp(
#define Xn s.at
#define Xo s.qo
#define Xp E Z3 v++
#define Xq ;}Ze
#define Xr Yj<N;i++
#define Xs 131071)
#define Xt .001
#define Xu m.c
#define Xv Ze Y
#define Xw P Y
#define Xx qj.qk
#define Xy s,m)
#define Xz Yh[v]
#define X0 short
#define D m.a
#define X2 .002*rv
#define X3 u][v]
#define X4 Zw,qc&w,RNG&r,Y zn,Y5
#define X5 U[i
#define X6 >>17)
#define X7 hi[v]
#define X8 RNG&qv
#define X9 s,m
#define Va .000002
#define Vb qv.qm()
#define Vc qj.qm[u]
#define Vd copy_n
#define Ve Zh<char>
#define Vf Xt+38*Z.01,Xo)
#define Vg qr+=m.dC;s.Gi+=m.uo
#define Vh lo[v]
#define Vi x=U[a],y=U
#define Vj T a=0;a<N;
#define Vk first
#define Vl V u
#define Vm (IN[IP++]-'0')
#define Vn s.qr
#define Vo ql(s);
#define Vp s.Ei+=m.up;s.ks();
#define Vq P S
#define Vr Zw,qc&w
#define Vs Yf[b]-Yf[a]
#define Vt fill_n
#define Vu __builtin_ctz
#define Vv Yn[b]-Yn[a]
#define Vw (S)
#define Vx )H Y
#define Vy Yb,Yt
#define Vz qe,qa
#define V0 E Z3++v
#define V1 U.data()
#define V2 Yg i,S j
#define V3 Yj<N;++i
#define V4 resize
#define V5 swap
#define V6 ;}S
#define V7 m.xy
#define V8 >>19)
#define V9 1e-12
#define Ua Y4 W
#define Ub )P{Q
#define Uc Yq=a;k<b;k++
#define Ud k+1]
#define Ue memcpy(
#define Uf m.b
#define Ug hi[u]
#define Uh nth_element
#define Ui ){Y
#define Uj assign(N
#define Uk Xu+1
#define Ul qc::qs
#define Um ju[v]
#define Un S v){Q
#define Uo i][j]
#define Up 1ULL<<
#define Uq >>32)
#define Ur memmove(p
#define Us r.qm()
#define Ut v:xx[u]
#define Uu ;Yd<N;k++
#define Uv m.dC
#define Uw xz(X9,1,qe)
#define Ux end()
#define Uy ;}Yk
#define Uz Yb,RNG&r,qw&m
#define U0 P O>
#define U1 )if(
#define U2 a,b)
#define U3 Yh[u]
#define U4 )H if(
#define U5 E u:zy[v]
#define U6 ur[Y9(xr)]
#define U7 end
#define U8 S((
#define U9 lo[u]
#define Wa hh[v]
#define Wb u,v)
#define Wc x0.p.Xc
#define Wd ]X v<0)G
#define We Yj<x.n;i++
#define Wf yl[v][Y9(Z nr[v]
#define Wg U[g-1],v=U[g]R
#define Wh qv.nf()
#define Wi Ye){Q(a<0||b<0)?
#define Wj E v
#define Wk V v
#define Wl ++V
#define Wm N-1
#define Wn 0;Y
#define Wo s,qv,m
#define Wp s.zs(D,Xu);
#define Wq 1./F 1.,vj+s.hg)
#define Wr x=U[p1],y=U[p2
#define Ws E Zz
#define Wt G S
#define Wu Xt*Xo
#define Wv P Zj hl=0x1FFFFu;m.uo=U8 n1&hl
#define Ww back
#define Wx m.uo
#define Wy m.up
#define Wz =Vw zr()
#define W0 Xp)if(y4[v]
#define W1 y==x||y==x+1)G
#define W2 Vz,zd-1)){vz.tg
#define W3 (Zj)
#define W4 Zk v)
#define W5 ;}Zx
#define W6 ){J
#define W7 X5-1]
#define W8 ;Q
#define W9 S k
#define Qa Y qh
#define Qb K K
#define Qc >>16
#define Qd ~0ULL
#define Qe template<class
#define Qf U.Z0
#define Qg q9&&qg
#define Qh jz.q8
#define Qi p[k]
#define Qj T Z3++v
#define Qk N;++k
#define Ql pair<S,S
#define Qm b=0;b
#define Qn (ze&16383)
#define Qo xq[1].vg
#define Qp V p1=D,p2=Xu
#define Qq sv(U2*Xo-X2(U2
#define Qr V Yy=m.j,d=Uk
#define Qs ;Wy=U8 n1 X6+(n2 X6+(n3 X6
#define Qt Wy+=U8 t X6+(z X6)-U8 l X6
#define Qu )X
#define Qw ==0
#define Qx =0;E
#define Qy [i])
#define Qz w.q6(m)
#define Q0 F 0.,yp.z2-ww)-vq-1.e-12
#define Q1 (Y
#define Q2 ;J
#define Q3 ){Q
#define Q4 1;if
#define Q5 X!w.q8)Vo Ya
#define Q6 v=0;Y2)v=v*10
#define Q7 Zi Zv Z1<q Z4;i++)for(J
#define Q8 qw m X!xv(Wo)Vx d=xz(X9
#define Q9 Ze O
#define Ja Y4 Y
#define Jb ;copy
#define Jc std::move
#define Jd i+1
#define Je qb[X3
#define Jf S(ju Qy,Xf(lo Qy,Xf(hi Qy
#define Jg kh.jo(s)
#define Jh p+x,Yx*y)
#define Ji ;Zj e=qb[x][y
#define Jj -U8 o1 X6+(o2 X6+(o3 X6
#define Jk Uf-D,y=Uk-Uf,t K X x
#define Jl X t>qh)Yw Y qz=(t-zb)
#define Jm ja>=0?ja:vx[Vb&4095]/zn
#define Jn sizeof
#define Jo 4095
#define Jp reverse
#define Jq F 0
#define Jr }CW Y3
#define Js };Zs
#define Jt Z 1.,
#define Ju x9[u]
#define Jv D=a;Uf
#define Jw []Vw{G
#define Jx Zi Zv Z1<Zt)N*N;i++)SR
#define Jy 0x9e3779b97f4a7c15ULL
#define Jz -Yf
#define J0 SR[Zt)a*N+b]
#define J1 Vy V Yy=Xu,gh=b-a,gi
#define J2 Wx+=U8 t&Xs+(z&Xs)-U8
#define J3 size
#define J4 __builtin_popcountll
#define J5 begin
#define J6 S u
#define J7 Ze W
#define J8 -Yn
#define J9 Zh<Y
#define Ka ;}Q
#define Kb 0;if
#define Kc U[c
#define Kd Yb,X8
#define Ke Ys-S
#define Kf V8-S
#define Kg qe*q1
#define Kh ju[u]
#define Ki 1]:N
#define Kj E t=0;t
#define Kk xq[0].vg
#define Kl w[Zt)a*n
#define Km wj+(b-a)
#define Kn Va*v.e+v.n7
#define Ko w=0;w<hf;w++
#define Kp u=0;u<N;++u
#define Kq t,Yx*x)Uy{Ue t,Jh;Ur
#define Kr 56&15)<yf&&na)u=jy[(
#define Ks &&Zq
#define Kt X5]
#define Ku TL*
#define Kv ;k++)
#define Kw zh,v)
#define Kx &&Xx>=4
#define Ky [t-1]
#define Kz (ze&8191)Qw
#define K0 Zh<pair<string,O>>
#define K1 v8[x]+vm[y]
#define K2 ++k8){V3 Ui qi=-1e6
#define K3 ;Wp s.Vg;Vp w.jl(X9
Zs RNG{Zp s;explicit RNG(Zp x):s(x?x:88172645463325252ULL){}Zp qm(){s^=s<<13;s^=s>>7;s^=s<<17;Q s;}Y nf(Q3(qm()>>11)*(1./9007199254740992.)V6 qf(S n Q3 Vw(((qm()Uq*(Zp)W3 n)Uq;}};Ze P char*envs(P char*k,P char*d){P char*v=getenv(k)W8 v?v:d Xq Ve IN;Ze Zv IP=0;Y3 ng(){IN.V4(1<<22);Zv z7=0 Zi;;I z7==IN Z4)IN.V4(IN Z4*2);Zv r=fread(IN.data()+z7,1,IN Z4-z7,stdin)X r==0)Yw z7+=r;}IN.V4(z7);IN.Zk 0);}Y3 w6(){Yu Xi&&(Xi==' '||Xi=='\n'||Xi=='\r'||Xi=='\t'||Xi=='\v'||Xi=='\f'))IP++Xq ll zr(){w6();ll Q6+Vm;Q v Xq Zj uu(){w6();Zj Q6+W3 Vm;v*=1000;if(Xi=='.'){IP++;Zj zo=100;Y2){v+=zo*W3 Vm;zo/=10;}}Q v Xq Y fd(){w6()L Q6+Vm X Xi=='.'){IP++L f=.1;Y2){v+=Vm*f;f*=.1;}}Q v;}Xl N;Ze ll L0,B;Ze J9>Qv;Ze Zh<ll>hh,ju,t0;Ze Zh<Zj>SR;Ze Zh<O>>xx,zy;Q9>lo,hi;Xv vj,h3;Y4 Zj sr Wi 0u:J0;}Ja sv Wi.0:Q1)(J0&0x1FFFFu)*Xt;}Ja rv Wi.0:Q1)(J0 X6*Xt;}Ja w7(Y hg Q3 h3==0?.0:log(F vj+hg,V9))Xq Y q1=1.;Ja uv(Y hg,Y qo,Y dG I h3==0)Q.0;if(qo>1.||vj+hg+dG<1.)Q w7(hg+dG)-w7(hg)L x=dG*qo;if(x>=.05||x<=-.05)Q w7(hg+dG)-w7(hg)W8 x*(1.-x*(.5-x*(1./3.-x*.25)));}Ja w8(Y z Ui zc=z>-20.?z:-20.;zc=zc<.0?zc:.0;int32_t kq=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Ue&r,&kq,Jn r)L v=z>-20.?Q1)r:.0;Q z>=.0?1.:v Xq W x7;Ze ll pe;Ze ll zz(U0&p){ll y5=0,c=pe;E a:p){c+=ju[a]*y5;y5+=hh[a]Ka c;}Y3 m0(U0&p,ll&Gi,ll&Ei){Gi=Ei=0;Yd+1<N Kv{Zj v=SR[Zt)Qi*N+p[Ud];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y3 c8(U0&p,Y&hg,Y&hc){ll Gi,Ei;m0(p,Gi,Ei);hg=Q1)Gi*Xt;hc=Q1)Ei*Xt Xq Y w9(U0&p Ui hg,hc;c8(p,hg,hc)W8 w7(hg)-Q1)zz(p)/Q1)B-.002*hc Xq W q4(U0&p I(S)p Z4!=N)G O>qy(N,-1)Uu I Qi<0||Qi>=N||qy[Qi]!=-1)G qy[Qi]=k;}Ws{if(qy[u]<U9||qy[u]>Ug)G E Ut U1 qy[u]>=qy[v])G}Ya}Zs Data{S o,p;Xf e,l;};Ze Data fe K;Q9>y6;Xl pf=0;Ze Zh<Zp>pg,v7;Ua ff Ye Q3(pg[Zt)a*pf+(b>>6)]>>(b&63))&1ULL;}Ua fg Ye){P Zp*da=&v7[Zt)a*pf],*ab=&pg[Zt)b*pf]T w=0;w<pf;++w)if(da[w]&ab[w])Ya G}Ua ph Ye Q3 a!=b&&!ff(U2&&F lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!fg(U2;Jr vk(){O>pj(N,0)T Zz E Ut)pj[v]++;y6.clear();O>st;Ws if(!pj[u])st.Zk u);Yu!st.Xc Vl=st.Ww();st.pop_back();y6.Zk u)T Ut U1--pj[v]Qw)st.W4 V6 hf=(N+63)/64;pf=hf;Zh<Zp>fh(Zt)N*hf,0),e3(Zt)N*hf,0)T i=Wm;i>=0;i--Vl=y6[i]T Ut){fh[Zt)u*hf+v/64]|=Up(v%64)T Ko)fh[Zt)u*hf+w]|=fh[Zt)v*hf+w];}}Xr Wk=y6[i]T u:zy[v]){e3[Zt)v*hf+u/64]|=Up(u%64)T Ko)e3[Zt)v*hf+w]|=e3[Zt)u*hf+w];}}pg=e3;v7=fh;J m1=[&](P Zh<Zp>&bs,J6){O>un;E Ko){Zp x=bs[Zt)u*hf+w];Yu x V b=Xb(x);un.Zk w*64+b);x&=x-1;}}Q un;}T round=0;round<4;round++){W k3=Zl E i=Wm;i>=0;i--Vl=y6[i];O>d=m1(fh,u)X d.Xc)H O>hs;Wj:d)hs.Zk X7);sort(hs.Z0,hs.Ux)R qi=Ug Zi Zv k=0;k<hs Z4 Kv qi=Z qi,hs[k]-Vw(k+1)Qu qi<Ug){Ug=qi;k3=Yv}}Xr Wk=y6[i];O>a=m1(e3,v)X a.Xc)H O>ls;E u:a)ls.Zk U9);sort(ls.rbegin(),ls.rend())R qi=Vh Zi Zv k=0;k<ls Z4 Kv qi=F qi,ls[k]+Vw(k+1)Qu qi>Vh){Vh=qi;k3=Yv}Xa!k3)Yw}}J7 nh(P Ve&pk,S zb,O>*un=nullptr){O>pj(N,0)T Zz if(!pk[u])E Ut)pj[v]++;Zh<O>>ma(N+1);priority_queue<Ql>,Zh<Ql>>,greater<Ql>>>y7;J m2=Yg v,W9 I Vh<=k)y7.push({X7,v});Yk ma[Vh].W4;}T Zz if(!pk[u]&&pj[u]Qw)m2(u,zb)T k=zb;k<N Kv{Wj:ma[k])y7.push({X7,v});ma[k].clear(Qu y7.Xc)G J[h,v]=y7.top();y7.pop(Qu h<k)G if(un)un->W4 T w:xx[v]U1--pj[w]Qw)m2(w,k+1);}Ya}Qe fi,class c9>Q9>k4(fi pl,c9 ga){O>pn(N),ez(N),x8;Ve pk(N)Qj){pn[v]=zy[v]Z4;++ez[X7];}Yd<Qk V qk=0,cf=k Zi;cf<N;++cf){qk+=ez[cf]X qk>=cf-k+1)Yw}S qi=-1,zh=k?x8.Ww():-1;Y qu=-Z9 Qj I pk[v]||pn[v]||Vh>k||X7>cf||X7<k Vx x=pl(Kw X x>qu){qi=v;qu=x;}Xa qi<0)Q{
};x8.Zk qi);pk[qi]=1;--ez[hi[qi]]T v:xx[qi])--pn[v];ga(qi)Ka x8 Xq O>kr(P function<Y(S,S)>&pl Q3 k4(pl,[]Vw{})Xq O>jf(U0&ni){O>jv(N)Uu)jv[ni[k]]=k;Q kr(Yg,Un-Q1)jv[v];})Xq Y pr=1.;Ja fj Ye Q3 sv(U2-.002*pr*rv(U2 Xq Y zq(Un Wa==0?1e18:Q1)Um/Q1)Wa;}Zs cg{Zs hc{S to;Y fa;S ye;};Zh<Zh<hc>>g;O>d8,it;explicit cg(S n):g(n),d8(n),it(n){}Zx k2 Ye,Y c){g[a].Zk{b,c,Vw g[b]Z4});g[b].Zk{a,0,Vw g[a]Z4-1});}W bfs(S s,S t){fill(d8.Z0,d8.Ux,-1);d8[s]=0;O>q{s}Q7&e:g[q[i]]U1 e.fa>V9&&d8[e.to]<0){d8[e.to]=d8[q[i]]+1;q.Zk e.to)Ka d8[t]>=0;}Y e4(S v,S t,Y f I v==t)Q f;E&i=it[v];i<Vw g[v]Z4;i++){hc&e=g[v][i]X e.fa>V9&&d8[e.to]==d8[v]+1 Ui d=e4(e.to,t,Z f,e.fa)Qu d>V9){e.fa-=d;g[e.to][e.ye].fa+=d;Q d;}}}Q 0;}Y v4(S s,S t Ui f=0;Yu bfs(s,t)){fill(it.Z0,it.Ux,0);Yu Y d=e4(s,t,1e300))f+=d Ka f;}Ve mb(S s){Ve ps(g Z4,0);O>q{s};ps[s]=1 Q7&e:g[q[i]]U1 e.fa>V9&&!ps[e.to]){ps[e.to]=1;q.Zk e.to)Ka ps;}};Q9>vw(P Ve&m3){O>zi(N,0)T Z3 v++U1 m3[v])U5 U1 m3[u])zi[v]++;priority_queue<pair<Y,S>>pq;Xp)if(m3[v]&&!zi[v])pq.push({zq(v),-v});O>un;Yu!pq.Xc Wk=-pq.top().Xe;pq.pop();un.W4 T w:xx[v]U1 m3[w]&&--zi[w]Qw)pq.push({zq(w),-w})Ka un;}CW Q9>y8(Qa){Ve y4(N,1)R k5=N;O>un;Yu k5>0 Ks<qh){O>m4;W0){W ok=Yv U5 U1 y4[u]){ok=Zl Yw}if(ok)m4.W4 V6 y9=-1;Wj:m4)if(Wa==0){y9=v;Yw}if(y9>=0){un.Zk y9);y4[y9]=0;k5--;H}S m5=m4[0]T v:m4)if(zq(v)>zq(m5))m5=v;Ve A(N,0);A[m5]=1;Y vl=zq(m5),zo=1;W0)zo+=Um+vl*Wa T e5=0;e5<40;e5 Wl s=N,t=N+1;cg d(N+2)L qy=0;W0 Ui w=Um-vl*Wa X w>0){d.k2(s,v,w);qy+=w;}Xk w<0)d.k2(v,t,-w)T u:zy[v]U1 y4[u])d.k2(v,u,1e300);}Y f=d.v4(s,t)X qy-f<=1e-9*zo)Yw Ve q5=d.mb(s),hk(N,0)L sp=0,so=0;S gb=0;W0&&q5[v]){hk[v]=1;sp+=Um;so+=Wa;gb++C!gb||so<=0)Yw Y nl=sp/so;if(nl<=vl*(1+V9))Yw vl=nl;A=hk;}O>part=vw(A)T v:part){un.W4;y4[v]=0;k5--;}Xa k5>0)Wj:vw(y4))un.W4 W8 un;Jr mc(K0>&ki,X8,Qa){Zh<ll>m6(N*N),m7(N)T Kp)V0){ll uw=F 0LL,Wa*Kh-hh[u]*Um);m6[u*N+v]=uw;m7[v]+=uw;}Xw gc[]={1,4,.3,12,2,.75,.1,30,1.5,6,.5,1000}Zi Y qe:gc I Zq>qh)Yw J jg=m7;J qu=Yg zh,Un fj(Kw/pr-qe*Y(jg[v])/B+.04*Wh/N;}Q2 gd=Yg u){V0)jg[v]-=m6[u*N+v];}Q2 x8=k4(qu,gd)X q4(x8))ki.Zk{"joint",Jc(x8)});}}Q9>md(P J9>&w,S n,Y sign){Xw INF=Z9;J9>u(n+1,0),v(n+1,0),me(n+1);O>p(n+1,0),t1(n+1,0);Ve fk(n+1)T i=1;i<=n;i++){p[0]=i;S j0=0;fill(me.Z0,me.Ux,INF);fill(fk.Z0,fk.Ux,0);do{fk[j0]=1;S i0=p[j0],j1=Wn zj=INF;Xw*kj=&w[Zt)(i0-1)*n]T j=1;j<=n;j++U1!fk[j]Ui k6=sign*kj[j-1]-u[i0]-v[j]X k6<me[j]){me[j]=k6;t1[j]=j0 C me[j]<zj){zj=me[j];j1=j;}}Yr<=n;j++U1 fk[j]){u[p[j]]+=zj;v[j]-=zj Uy me[j]-=zj;j0=j1;}Yu p[j0]!=0);do{S j1=t1[j0];p[j0]=p[j1];j0=j1;}Yu j0)Ka p;}CW Q9>pt(Y&jh V n=N+1;Xw gf=-1e7;J9>w(Zt)n*n,gf)Vj a++)E Qm<N;b++I!ph(U2)H Kl+b]=fj(U2;}Xp I Vh==0)w[Zt)N*n+v]=Kb(X7==Wm)w[Zt)v*n+N]=0;}J p=md(w,n,-1);O>fl(n)T j=1;j<=n;j++)fl[p[j]-1]=j-1;jh=0;Yz<n;a++)jh+=Kl+fl[a]];O>gg(n,-1)Q2 ch=[&](){fill(gg.Z0,gg.Ux,-1)R c Qx s=0;s<n;s++U1 gg[s]<0 V x=s;Yu gg[x]<0){gg[x]=c;x=fl[x];}c++Ka c;}R e6=ch();Yu e6>1 Ui qi=-Z9 R ba=-1,bb=-1;Yz<n;a++Ui wa=Kl+fl[a]]T b=a+1;b<n;b++U1 gg[a]!=gg[b]Ui g=Kl+fl[b]]+w[Zt)b*n+fl[a]]-wa-w[Zt)b*n+fl[b]]X g>qi){qi=g;ba=a;bb=b;}}}V5(fl[ba],fl[bb]);e6=ch();}O>t2;E x=fl[N];x!=N;x=fl[x])t2.Zk x)W8 t2;}HX Zs qd{O>p,qy;Zh<ll>PO,PP;ll qr=0,Gi=0,Ei=Wn hg=0,hc=0,qo=1.;Zx ks(){hg=Q1)Gi*Xt;hc=Q1)Ei*Xt;qo=(vj+hg>=1.)?(1./(vj+hg)):2. W5 ji(U0&perm){p=perm;qy.Uj,0);PO.Uj+1,0);PP.Uj+1,0);zs(0,Wm);qr=zz(p);m0(p,Gi,Ei);ks()W5 zs(Yo,S c){Yq
=a;k<=c Kv{qy[Qi]=k;PO[Ud=PO[k]+hh[Qi];PP[Ud=PP[k]+ju[Qi];}}Y h8(Ub w7(hg)-Q1)qr*q1-.002*hc V6 at(W9 Ub(k<0||k>=N)?-1:Qi;}Js qw{S xy=0,a=0,b=0,c=0,uo=0,up=0,j=0;ll dC=0;};Y4 Zx xh(Yb,qw&m V Yy=Xu;S pa=Xn(a-1),x1=U[a],xb=U[b-1],y1=U[b],yc=Kc],nc=Xn(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wv)+(n2&hl)+(n3&hl))-U8 o1&hl)+(o2&hl)+(o3&hl))Qs)Jj);ll OA=Vs,PA=Vv,OB=Yf[c+1]Jz[b],PB=Yn[c+1]J8[b];Uv=OB*PA-OA*PB;}Ua qn(J1=c-b+Q4(gh<=gi){Uc)E y:xx[Y6]V q=Yh[y]X q>=b&&q<=c)G}}Yk{Yq=b;k<=c Kv E x:zy[Y6]V q=Yh[x]X q>=a&&q<b)G}}Ya}Ua uq(J1=c-b+1;Uc)if(k+gi>hi[Y6])G Yq=b;k<=c;k++U1 k-gh<lo[Y6])G Q qn(Xy;}Y4 Zx mf(Yc V*p=V1+D,x=Jk<y){Ue t,p,Yx*x);Ur,Jh;Ue p+y,Kq+y,p,Yx*x);Ue p,t,Yx*y);}Wp}Y4 Zx ux(Yb,qw&m Qp;S Wr],a=Xn(p1-1),b=U[p1+1],c=U[p2-1],d=Xn(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wv)+(n2&hl)+(n3&hl)+(n4&hl))-U8 o1&hl)+(o2&hl)+(o3&hl)+(o4&hl))Qs+(n4 X6)Jj+(o4 X6);ll OM=Yf[p2]Jz[p1+1],PM=Yn[p2]J8[p1+1];Uv=(hh[y]-hh[x])*PM+hh[y]*ju[x]+OM*ju[x]-hh[x]*ju[y]-OM*ju[y];}Ua jw(Vy Qp,Wr]T z:xx[x]V q=Yh[z]X q>p1&&q<=p2)G}E z:zy[y]V q=Yh[z]X q>=p1&&q<p2)G}Ya}Ua k7(Vy Qp,Wr]X hi[x]<p2||lo[y]>p1)G Q jw(Xy;}Y4 Zx t3(Yc){V5(U[D],U[Xu]);Wp}Y4 S wb(X8 I N<=1)Q 1;Zp r=Vb;Zj hi32=W3(r Uq,lo32=W3 r;S lim=(lo32<3435973837u)?Z Wm,12):(Wm)W8 1+Vw(((Zp)hi32*W3 lim)Uq Xq Zh<O>>zf;Q9>pw,x9;Xv v8 K,vm K,q0 Qb,kk,mg,pz;Xl zd;Xv cj Qb,e7;Ze ll gj Qb;Xl gk K,fm K;Y3 mh(){Ws{S l=0,n=0;ll a K;Xp)if(u!=v I ff(Wb||X7<=U9)++l;Xk!ff(v,u)&&Vh<Ug)a[n++]=Wa*Kh-hh[u]*Um;}sort(a,a+n);ll*p=gj[u];p[l]=0;Yd<n;++k)p[l+Ud=p[l+k]+a[k]R x=gk[u]=F l,U9),y=fm[u]=Z l+n,Ug);ll kt=*min_element(p+x,p+y+1)T k=x;k<=y Kv Qi-=kt;}Ws Xp V l=F gk[u],gk[v]-1),r=Z fm[u],fm[v]-1)X l>r){cj[X3=1e5;H}J f=Yg k Q3 gj[u][k]+gj[v][Ud;};Yu l<r V m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yk r=m;}cj[X3=q1*f(l);}}Y3 ku(Y t){kk=.72;mg=.55;pz=.48;zd=4;E Kp)V0)q0[X3=ph(Wb?sv(Wb*t-X2(Wb-e7*cj[X3:-1e9;E k8=0;k8<zd;K2,Xe=qi;Yr<N;++j Ui q=k8%2?q0[j][i]-v8[j]:q0[Uo-vm[j]X q>qi)Xe=qi,qi=q;Xk q>Xe)Xe=q C qi<-10)qi=Kb(Xe<-10)Xe=qi;Y&x=k8%2?vm[i]:v8[i];x=.55*x+.45*(mg*Xe+(1-mg)*qi);}}}Y3 k9(Yb){E k8=0;k8<2;K2;Yr<N;++j I Yh[k8%2?i:j]==1+Yh[k8%2?j:i]Vx q=k8%2?q0[j][i]-v8[j]:q0[Uo-vm[j];qi=F q,qi)C qi<-10 Vx&x=k8%2?vm[i]:v8[i];x=(x+qi)*.5;}}}Y3 xl(){zf.Uj,{})Vj++a W6&kj=zf[a]T Qm<N;++b)if(ph(U2)kj.Zk b)R qk=Z 24,S(kj Z4));partial_sort(kj.Z0,kj.Z0+qk,kj.Ux,Yg x,S y Q3 q0[a][x]-kk*vm[x]>q0[a][y]-kk*vm[y];});kj.V4(qk);}pw.assign(Zt)N*24,0);x9.Uj,0)Vj++a){x9[a]=Vw zf[a]Z4 Jb(zf[a].Z0,zf[a].Ux,pw.Z0+Zt)a*24);}}Zs wc{S qm K[16];M char wd K[16][16],xu K[16];Zx uy(){Xr)Yr<qk;j Wl n=0;Yd<qk;k++U1 qm[i][k]>=0&&qm[i][k]!=qm[Uo)wd[Uo[n++]=k;xu[Uo=n;}}S we(S i,S j,M wf V n=xu[Uo;Q n?wd[Uo[(wf*n)>>8]:j V6 qk=0,jj=0;Zx gl(Yb){V3)qm[Kt][jj]=Xn(Jd);jj=(jj+1)&15;qk=Z qk+1,16);uy();}};Ze wc qj;Xl zp K,zt K;Xl wg K,jy K,na;Xl e8,yf;Xv e9,kl;Y3 vn(Kd I N<4)Q;Xv ev K,fn K;Yj+1<N;++i V a=Kt,b=X5+1];ev[i]=Qq R fo=0;Yr<Xx;j++)fo+=qj.qm[a][j]==b;wg[a]=fo;ev[i]+=e9*(Xt+40*Xo)*fo/16.;fn[i]=ev[i];}na=0;wg[U.Ww()]=0;Yr<N;j++U1 wg[j]<e8)jy[na++]=j;S ra=((Wm)*58)/100;Uh(fn,fn+ra,fn+(Wm))L thr=fn[ra]R zb=0;V3 I Jd==N||ev[i]<thr||i-zb+1>=16||!Y7(16)){Yq=zb;k<=i;++k){zp[Y6]=i-k+1;zt[Y6]=k-zb+1;}zb=Jd;}}}Xl ur K,xr=0;Xv m8 K;Y3 p3(Yb){Ze pair<Y,S>z2 K;S n=0;Yd+1<Qk V a=Y6,b=U[Ud L v=Qq;z2[n++]
={v-F v,m8[a])-pz*vm[b],a};}xr=F 1,Z n,N/10));Uh(z2,z2+xr-1,z2+n);Yj<xr;++i)ur[i]=z2[i].Xe Xq W xv(Kd,qw&m,M qg=0){Zp r0=Vb;Zj b0=W3(r0 Uq,b1=W3 r0;if(N>=5&&b0<(qg?3650722201u:2018634629u)V x=Vw(((Zp)b1*W3 N)Uq,y;{Vq xb=Yh[ur[((b1 Qc)*W3 xr)Qc]],msk=-Vw((xr!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vq px=U[x];P Zj cs=Z qg?qg:24u,W3 x9[px]);Zp r1=Vb R yg=Kb(qg Kx&&(r1 Uq<1073741824u Wk=qj.qm[px][Y7(Xx)Wd y=Xz;}Xk!cs||W3(r1 Uq<687194767u)y=Vw(((Zp)W3 r1*W3 N)Uq;Yk{Zj k1=1u+W3(((Zp)W3 r1*cs)Uq R m9=pw[Zt)px*24+Y7(Vw k1)];y=Yh[m9&0xFFFF];yg=m9 Qc C W1 Zp r2=Vb R glim=(qg||W3(r2 Uq<2576980378u)?Z 6,N):N;S vi=1+Vw(((Zp)W3 r2*W3 glim)Uq;P W lt=x<y;W sd=(r2&1ULL)!=Kb(yg&&((r2>>40)&3ULL))sd=(yg==2)X qg&&((r2>>42)&7ULL)<3ULL V clen=sd?zp[U[y]]:zt[px];vi=clen V6 a1=sd?x+1:Jq,x-vi+1),b1p=sd?y:x+1,c1=sd?Z Wm,y+vi-1):y-1;S b2=sd?Z x,y+vi):F y+1,x-vi+1);V7=0;D=lt?a1:y;Uf=lt?b1p:b2;Xu=lt?c1:x;xh(Xy;Ya}if(N>=3&&b1<1073741824u V p1=Y7(N),d=1+wb(qv),p2=p1+d;if(p2>=N)G V7=1;D=p1;Xu=p2;Uf=-1;ux(Xy;Ya}Zj rl=W3(Vb Uq R z7=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)z7=4+Y7(5)R d=wb(qv),i=Y7(N);P W fw=(Vb&1ULL)!=0;V7=0;D=fw?i:i-d;Uf=fw?i+z7:i;Xu=fw?i+z7+d-1:i+z7-Q4(D<0||Uf<=D||Xu<Uf||Xu>=N)G xh(Xy;Ya}Ua four(Kd,qw&m,S qp,S wh){Zp r=Vb R x=Y7(N),y X(r&7)<2&&xr)x=Yh[ur[Y7(xr)]]R u=U[x]X(r&24)&&Ju)y=Yh[pw[24*u+Y7(1+Y7(Z 12,Ju)))]Xh];Xk(r&32)Kx Wk=Vc[Y7(Xx)Wd y=Xz Uy y=Y7(N)X W1 Yo=Z x+1,y),c=F x+1,y)R p=1+Y7(qp),q=1+Y7(qp)X(r&192)Qw)p=zp[U[y]],q=zt[u]X((r>>12)&15)<(M)wh)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Uy b=a+p,d=c+q;if(a<0||b>=c||d>N)G V7=2;Jv=b;Xu=d-1;m.j=c;J ck=V2 V x=Xn(i-1),y=Xn(j-1),v=Xn(i),w=Xn(j);Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);J2 l&Xs+(h&Xs);Qt+(h X6);};ck(a,c);ck(b,d);Uv=(Yf[d]Jz[b])*(Yn[c]J8[a])-(Yn[d]J8[b])*(Yf[c]Jz[a]);Ya}Ua wi(Vy Qr;Uc)Wj:xx[Y6]U1 Xz>=b&&Xz<d)G Yq=c;k<d Kv Wj:zy[Y6]U1 Xz>=b&&Xz<c)G Ya}Ua fp(Vy Qr;Uc)if(k+d-b>hi[Y6])G Yq=c;k<d;k++U1 k+a-c<lo[Y6])Wt v5=d-c-(b-a)X v5)Yq=b;k<c;k++U1 k+v5<lo[Y6]||k+v5>hi[Y6])G Q wi(Xy;}Y3 t4(Yc Qr;S wj K;J p=V1 Jb(p+a,p+b,wj)Jb(p+c,p+d,Km);Ur+a+(d-c),p+b,(c-b)*Yx)Jb(wj,Km,p+d-(b-a))Jb(Km,Km+(d-c),p+a);s.zs(a,d-1);}Ua jk(Vy Q3 V7==2?fp(Xy:V7==0?uq(Xy:k7(Xy;}Y4 Zx xe(Yc I V7==2)t4(Xy;Xk V7==0)mf(Xy;Yk t3(Xy;s.Vg;Vp}Ja xz(Vy,S uz,Y qe=1. I uz==0)Q-Q1)Uv*q1;Xw v=uv(s.hg,Xo,Q1)Wx*Xt)-qe*Q1)Uv*q1-Q1)Wy*2e-6;Q(Vn+Uv>B&&Uv>0)?-Z9:v Xq Y p4(Kd,S uz Ui mi=0;S gb Qx it=0;it<4000&&gb<600;it++){Q8,uz)X d<0&&isfinite(d)){mi+=-d;gb++;}}Q gb?(mi/gb)/.9:1e-6 Xq qd x0;Xv x2=-Z9;Y3 ql(Yb I Vn>B)Q;Y f=s.h8(Qu f>x2){x2=f;x0=s;}}Y3 wk(Zw,X8,Qa){qd p5=s;Y T0=p4(s,qv,0),h5=T0,zn=1./h5,zb=Zq Zi long it=0;Vn>B;it++I(it&255)Qw Ui t=Zq Jl/F 1e-9,qh-zb);h5=T0*pow(1e-4,qz);zn=1./h5;}Q8,0)X d<0&&Wh>=w8(d*zn)U4!jk(Xy)H xe(Xy X Vn<p5.qr)p5=s;}s=Jc(p5);}Zs qc{Ze Xj qx=1000000;W zu=Zl S q8=0,qt K={},hj K,zk K;alignas(32)Xf rb[528]{},rc[528]{},q0[528]{};Zx gm(Yb){Yd<Qk V&w=zk[Y6];w=Xm w+(hj[k]?2:-1),4,20);}ji(s);Yd<Qk)qt[Ud=qt[k]+hj[k];q8=qt[N];}Xl qs(S v,W9 Q3 F{0,Vh-k,k-X7})W5 v9(Yb,W9 Wk=Y6;rb[k]=Vh-k;rc[k]=k-X7;q0[k]=zk[v];hj[k]=q0[k]*qs(v,k)W5 ji(Yb){Yd<Qk)v9(s,k)V6 q6(Yt Ub q8?qt[Uk]-qt[D]:0;}using h6=X0 __attribute__((__vector_size__(16)));Qe mj>W fb(S kg,S to,S sh,S&za,mj&x3)P{if(kg>to)Ya S i=kg;Ze P h6 id={0,1,2,3,4,5,6,7};h6 mi{},y9{}Q2 gn=[](P Xf*p){h6 v;Ue&v,p,Jn v)W8 v;}Zi;i<=to;i+=8){h6 x=gn(rb+i)-X0(sh),y=gn
(rc+i)+X0(sh);h6 d=x>y?x:y;d=d>y9?d:y9;if(i+7>to)d&=id<=X0(to-i);h6 kv=d>X0(8)X __builtin_memcmp(&kv,&y9,Jn kv))G mi+=d*gn(q0+i);}za+=mi[0]+mi[1]+mi[2]+mi[3]+mi[4]+mi[5]+mi[6]+mi[7]W8!x3(za);}Qe mj>S zj(Vy,S js,mj x3)P{if(zu)Q 0;P Yi=Xu;if(V7==2 V j=m.j,d=c+1,z=-js X!fb(a,b-1,d-b,z,x3)||!fb(j,c,a-j,z,x3)||!fb(b,j-1,d-j-b+a,z,x3))Q qx;Q z C V7 V Vi[c],u=qs(x,c),v=qs(y,a)X F Wb>8)Q qx;Q q0[a]*u+q0[c]*v-hj[a]-hj[c]V6 za=-js;if(rc[a]+c-b+1>8||rb[b]+b-a>8)Q qx X!fb(a,b-1,c-b+1,za,x3)||!fb(b,c,a-b,za,x3))Q qx;Q za W5 jl(Vy,S za I zu)Q;Vq go=q8;q8+=za;P Yo=D,c=Xu;if(V7==1){v9(s,a);v9(s,c)Uy Yq=a;k<=c;++k)v9(s,k)X q8){Yq=go?a:0;k<=(go?c:Wm);++k)qt[Ud=qt[k]+hj[k]X go&&za)Yq=c+2;k<=N Kv qt[k]+=za;}}};Xv rd;Ze Xw wl=.253,re=1.29,mk=1.16;Ze Xw drop=2.4;Y3 fr(Yb,J6 V i=U3,qk=Wn r=1./(Vf)L z2[24],zo=.002+100.*Xo;S*kj=pw.data()+24*u;Wj:zf[u]V j=Xz,p=Xn(j-1)L wm=sv(Wb*Xo-X2(Wb,lost=sv(p,v)*Xo-X2(p,v)R dv=Ul(v,i+(i<j)),du=Ul(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yf[j]Jz[Jd],pm=Yn[j]J8[Jd];dCv=Wa*pm-Um*om;dCu=om*Kh-pm*hh[u]Uy{ll om1=Yf[Jd]Jz[j+1],pm1=Yn[Jd]J8[j+1],om2=Yf[i]Jz[j],pm2=Yn[i]J8[j];dCv=om1*Um-pm1*Wa;dCu=hh[u]*pm2-Kh*om2;}Y rf=zo*Z.5,.06*dv)+Xm.65*Y(dCv)*q1,-.5*zo,2.*zo)L rg=zo*Z.5,.06*du)+Xm.65*Y(dCu)*q1,-.5*zo,2.*zo)R m9=((rf<=rg?2:1)<<16)|v;Y ta=p<0?0:lost-v8[p]L qu=wm-rd*cj[X3-pz*ta-(1-pz)*vm[v]*kk-Z rf,rg)-zo*(.25*abs(i-j)/N)X p>=0)qu-=kl*zo*(wg[p]/16.)X v==zf[u].Xg())qu+=.35*zo;Y z=wm*r,reg=z-(vm[v]+v8[u])*r,di=abs(Jd-j),rh=r*cj[X3 L pu=dCu*(r*q1),pv=dCv*(r*q1)L p6=Xm Z pu+.1*du,pv+.1*dv),-1.,3.)L jz=.29*Z 8.,.2*Z du,dv))-.74*Jt.2*du)-.54*Jt.2*dv)L j2=1.9*z+3.02*reg-1.16*F 0.,reg)-1.18*ta*r-1.37*Jt rh);j2+=jz-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zf[u].Xg());j2-=re*(p>=0?wg[p]/16.:0.);j2-=mk*(.39*Xm pu,-1.,3.)+.25*Xm pv,-1.,3.)-.24*Xm Z pu,pv),-1.,2.)+.71*p6+.51*Xm p6,0.,2.));qu=(1.-wl)*qu*(r*4.9)+wl*j2-drop*(Jd==j)R k=qk++;Yu k&&z2[k-1]<qu){z2[k]=z2[k-1];kj[k]=kj[k-1];--k;}z2[k]=qu;kj[k]=m9;}}Xv va(Yb Ui mi=.0;V0)mi+=abs(Y(Wa)*Yn[N]-Y(Um)*Yf[N])*q1;Q Xm.003*N/(mi+.1),.45,4.);}Xl p7 K[32],ft[25][32];Ze Zj qb Qb;Y3 fu(J6,M sh V cs=Z sh,(M)Ju);Yj<32;++i V h=ft[cs][i];p7[u][i]=cs?pw[u*24+h]:u;}}Y3 fv(M sh){Yj<=N;i++)qb[i][N]=qb[N][i]=0;Yq=1;k<=24;++k Ui ri=0,g=0;S j Qx i=1;i<=k;++i)g+=1./i;Yj<k;++i){ri+=g/k;g-=1./(Jd);Yu j<32&&(j+.5)<32*ri)ft[k][j++]=i;}}E Kp){fu(u,sh)Qj)Je=(sr(Wb&Xs+((sr(Wb X6<<19);}}Xl fx=2,GAP=6,fy=3;Ua rj(Kd,qw&m){Zp r=Vb R u=U8 Zp(Zj(r))*N)Uq X S(r>>Kr(r Qc Xh)*na)Qc];Xk(r&3)Qw&&xr)u=ur[((r Qc Xh)*xr)Qc]R id=0,x=U3,e=p7[u][(r>>35)&31]R v=e Xh;if(U8 r>>47)&7)<fx Kx){id=((r>>56)*Xx)>>8;v=Vc[id]X v<0||Xn(x+1)==v){id=qj.we(u,id,(r>>4)&255);v=Vc[id Wd}e=v V6 y=Xz X W1 W zi=x<y;W q5=((e Qc)&&((r>>40)&3))?W(e X6:W(r>>42&1)R vi=1+U8(r>>50 Xh)*GAP)>>14)X U8 r>>43)&7)<fy)vi=q5?zp[v]:zt[u];{if(q5?(x+S(zi)<Vh-8||x+S(zi)>X7+8):(y-S(zi)<U9-8||y-S(zi)>Ug+8))G Xa!(e Qc)&&fx>S(r>>47&7)Kx V cl=id;vi=Q4(q5){Yu y+vi<N&&qj.qm[U[y+vi-1]][cl]==U[y+vi])++vi Uy{Yu x>=vi&&qj.qm[U[x-vi]][cl]==U[x+1-vi])++vi;}}S z=q5?y+vi:x+1-vi;Yo=D=zi?Z x+1,Jq,z)):y;S b=Uf=zi?(q5?y:x+1):Z x,F y+1,z))R c=zi?F y,Z N,z)):x+1;Xu=c-1;S i=a?U[a-Ki,j=U[b-1],k=Kc-1],A=U[a],hj=U[b],hk=c==N?N:Kc];Zj g=qb[i][hj]+qb[j][hk]+qb[k][A],h=qb[i][A]+qb[j][hj]+qb[k][hk];Wx=S(g&Ke(h&Ys;Wy=S(g Kf(h V8;Uv=(Yf[c]Jz[b])*(Vv)-(Yn[c]J8[b])*(Vs);Ya}Xl pb K[6],xc K,nj;Xv rk,kd;Ze Xf km Qb;Y4
S p8(Yb,Yo,S c Vl=U[a-1],v=Kc-1],Vi[c]W8 km[u][y]+km[v][x]-km[u][x]-km[v][y];}Y3 wn(Yb,J6 V a=U3+1,n=0,k[6]X a<N)E z=0;z<Ju;z Wl b=Yh[pw[24*u+z]Xh]R d=abs(b-a)X!b||d<2 Y1 v=U[b-1],Vi[b]R A=Ul(x,b)+Ul(y,a)R B=Ul(u,b-1)+Ul(v,a-1)R g=p8(s,U2-S(rk*28000*Q1(d)/N+.16*Z 9,Z A,B)))Qu n>=6&&g<=k[5]Y1 t=Z n,5);Yu t&&k Ky<g)k[t]=k Ky,pb[u][t]=pb[u]Ky,--t;k[t]=g;pb[u][t]=y;n=Z 6,n+1);}xc[u]=n;}Ua rm(Uz,S qp,S wh Vl=Y9(N),x=U3+1 X!xc[u]||x>=N)Wt y=Yh[pb[u][Y9(1+Y9(xc[u]))]]X x>y)V5(x,y)X!x||x+1>=y)G Yo=0,b=0,c=0,d=Wn qi=-1e99;Yr<nj;j++){Zp w=Us R i=1+U8(w Uq*qp)Uq R k=(w&15)<(M)wh?i:1+U8(w>>8 Xh)*qp)Qc)R A=x-(w&16?i:0),hk=y-(w&16?k:0),B=A+i,hj=hk+k X!A||A<0||B>=hk||hj>=N Y1 f=w&16?p8(s,A,hk):p8(s,B,hj);ll qr=(Yf[hj]Jz[B])*(Yn[hk]J8[A])-(Yn[hj]J8[B])*(Yf[hk]Jz[A])L q=f-qr*kd;if(q>qi)qi=q,a=A,b=B,c=hk,d=hj,Uv=qr C!a)G V7=2;Jv=b;Xu=d-1;m.j=c;J k2=V2 V x=W7,y=U[j-1],v=Kt,w=U[j];Zj l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);J2 l&Xs+(h&Xs);Qt+(h X6);};k2(a,c);k2(b,d);Ya}Xv vx[4096];Xl fz,f2;Ua fan(Uz,Y zn,Y qe,Y rn,Y&ja){Zp a=Us,b=Us R u=U8 Zp(Zj(a))*N)Uq X S(a>>Kr(a Qc Xh)*na)Qc];Xk!(a&3)&&xr)u=ur[((a Qc Xh)*xr)Qc]R i=U3+1,e=p7[u][a>>35&31],v=e Xh;if(S(a>>46&7)<fx Kx){v=Vc[(a>>56)*Xx>>8 Wd e=v V6 j=Xz X i==j||i-1==j)G W q5=e Qc&&(a>>40&3)?W(e X6:W(a>>42&1)X q5?Ul(v,i-(i>j))>8:Ul(u,j-(i<=j))>8)Wt x=i==N?N:Kt,y=!j?N:U[j-1];ll q=Yf[j]Jz[i],p=Yn[j]J8[i]L hd=q1*qe*p,h2=q1*qe*q;S vi=S(a>>43&7)<fy?(q5?zp[v]:zt[u]):1+U8(a>>50)*f2)>>14)R mn=i<j?(q5?j+1:0):j+1,mx=i<j?(q5?N:i-1):i-Q4(mn>mx)Wt k=q5?Z mx,j+vi):F mn,i-vi);Zj l=Je,h=qb[u][x]+qb[y][v];Xw zo=Xo*Xt;Y th=1/zn,qi=0;S f3=-1;Kj<fz;t Wl w=k+(q5?t:-t)X w>mx||w<mn)w=q5?mn+t-1:mx-t+Q4(w<mn||w>mx)Yw S o=w?U[w-Ki,d=w<N?U[w]:N;Zj ge=l+qb[y][d]+qb[o][x],js=h+qb[o][d]R dg=S(ge&Ke(js&Ys,dr=S(ge Kf(js V8 L xa=vx[b&Jo]*th;Y z=rn+dg*zo-dr*2e-6-(Yf[w]Jz Qy*hd+(Yn[w]J8 Qy*h2+xa;if(z>qi){qi=z;ja=xa;f3=w;Wx=dg;Wy=dr;Yw}b>>=12 C f3<0)G k=f3;D=Z{i,j,k});Xu=F{i,j,k})-1;Uf=i+j+k-D-Xu-1;Uv=(Yf[k]Jz Qy*p-(Yn[k]J8 Qy*q;Ya}Xl wo,yh;J7 lift(Yc,qc&w,Y xa,Y5,RNG&r V Yy=Uk;W q2=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)G Zp t5[8]={}Q2&kj=q2?v7:pg;J k2=Yg v W6*p=&kj[pf*v]T z=0;z<pf;z++)t5[z]|=p[z];}R l=q2?b:a,h=q2?c:b;Yq=q2?a:b;k<(q2?b:c)Kv k2(Y6)R p K,t K,n=0,f=0;W f4=yh&&Y9(16)<yh;S kw=-1;E d=0;d<h-l;d Wl k=q2?l+d:h-d-1,x=Y6;W f5=t5[x>>6]>>(x&63)&1 X!f5&&f4&&k==kw){f5=Yv k2(x)C f5 I n>=wo)G t[n++]=x;if(f4&&((q2?zp[x]:zt[x])>1))kw=k+(q2?1:-1)Uy p[a+f++]=x C!n||!f)G if(q2){copy(Qf+a,Qf+b,p+a+f)Jb(t,t+n,p+c-n)Uy{Jp(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Jb(Qf+b,Qf+c,p+a+n)V6 dg=0,de=0,zj=-Qz,u=Xn(a-1),v=u;ll po=Yf[a],dc Qx i=a;i<=c;i Wl x=i==c?Xn(c):p[i],y=Xn(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xs-S(k&Xs;de+=S(j X6-S(k X6;u=x;v=y;if(i==c)Yw S d=Ul(x,i)X d>8)G zj+=d*w.zk[x];dc+=(po-Yf[Yh[x]])*ju[x];po+=hh[x]C Vn+dc>B||dg*Wu-de*2e-6-qe*dc*q1+xa<=qa*zj)G copy(p+a,p+c,Qf+a);s.zs(a,c-1);Vn+=dc;s.Gi+=dg;s.Ei+=de;s.ks();w.jl(X9,zj);Ya}Xv u0[65536],cm,u1;Xl ro,cn;J7 f6(Uz,Y zn,Y5,Y&ja V a=(xr&&Y9(4)Qw)?(Yh[U6]+1)%N:Y9(N)R z7=Z N-a,Y9(16)<cn?zp[U[a]]:1+Y9(ro))R b=a+z7,Vi[b-1],d9=0,nd=N-z7;E i=a;i<b;i++Vl=Kt;d9=F d9,U9-i+a);nd=Z nd,Ug-i+a)T v:zy[u]U1 Xz<a)d9=F d9,Xz+1)T Ut U1 Xz>=b)nd=Z nd,Xz-z7)C d9>nd)Wt l=Xn(a-1),h=Xn(b)Q2 qu=V2){Zj z=sr(i,j)W8 S(z&Xs*Xo*Xt-S(z X6*2.e-6;}L kk=Kg*(Vv),co=Kg*(Vs)L c0=qu(l,x)+qu(y,h)-qu(l,h)-kk*Yf[a]+co*Yn[a
];M zv=Us Xh;Y h5=cm/zn,ss=0;S qy=-1;Y qi=c0+h5*u1*u0[Us Xh]-Z 2.e-3,qa*8)T k=d9;k<=nd+z7;k++I(k>=a&&k<=b)||(k<a?k:k-z7)<d9||(k<a?k:k-z7)>nd Y1 i=Xn(k-1),j=Xn(k)L z=qu(i,x)+qu(y,j)-qu(i,j)-kk*Yf[k]+co*Yn[k]L nx=u0[(zv+k)Xh]*h5;if(z+nx>qi)qi=z+nx,qy=k,ss=nx C qy<0)G D=Z a,qy);Xu=F b,qy)-1;Uf=qy<a?a:b;xh(Xy;ja=F 0.,ss);Ya}Xl gp,yl K[12],nr K;Y3 z3(){Xp V n=Wn jv[12]T Zz{if(q0[X3<-1e6 Vx x=q0[X3-kk*v8[u]R t=Z 11,n)X n==12&&x<=jv[11])H Yu t&&x>jv Ky)jv[t]=jv Ky,yl[v][t]=yl[v]Ky,t--;jv[t]=x;yl[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xl ym;Xv vo,xf,p9;Xv tb,f7,f8,xs;Ze array<ll,3>ml[24];Xl zg;Xl gq,ua;Xv td;Xl nk Qb;Xl cp,f9;Y4 Zx vp(Vr,Yt,S za I w.zu){xe(Xy;Q V6*p=V1+D,x=Jk<y){Ue t,p,Yx*x);Ur,Jh;Ue p+y,Kq+y,p,Yx*x);Ue p,t,Yx*y)V6 go=w.q8;w.q8+=za;S zb=go?w.qt[D]:0;ll o=Yf[D],r=Yn[D]T k=D;k<=Xu;k++Wk=Y6;J&z=fe[v];Xz=k;Yf[Ud=o+=z.o;Yn[Ud=r+=z.p;S l=w.rb[k]=z.e-k,h=w.rc[k]=k-z.l,b=w.q0[k]=w.zk[v];w.hj[k]=b*Jq,F l,h));w.qt[Ud=zb+=w.hj[k]C w.q8 I!go)fill(w.qt+1,w.qt+D+1,0)X!go)fill(w.qt+Xu+2,w.qt+N+1,zb);Xk za)Yq=Xu+2;k<=N Kv w.qt[k]+=za;}s.Vg;Vp}Zs u2{S z4 K[16],jj=0;W jy=Zl Zx xm(){Ws Vt(z4[u],16,-1)T Zz Kj<Xx;t++Wk=Vc[t]X v>=0)z4[v][t]=u;}}Zs gr{S i,j,k;}R rp(Yb,S g,gr*v6,S ne I!jy||Xx<4)Q 0;Vq u=Wg m=0,l=0,r=0,js[4],un[4],t=jj;J gs=V2,W9 I i<j?(k<i||k>j):(k>j&&k<i))v6[m++]={i,j,k};}X++jj>=Xx)jj=0;J k2=V2,S t V a=W7,b=U[j]R h=i-1,k=j+1;h=Jq,i-zt[a]),k=Z N,j+zp[b]);gs(i,j,k);gs(i,j,h);};Xj np=2;E z=0;z<Xx;z++){t=(t+1==Xx?0:t+1)R a=z4[v][t],b=Vc[t]X a==u||b==v Y1 i=a==-1?-1:Yh[a]+1,j=b==-1?-1:Yh[b]X i==-1&&j==-1)H W p=l<np&&a!=-1&&i!=g+1,q=r<np&&b!=-1&&j+1!=g;E x=0;x<l;x++U1 js[x]==a)p=Zl E x=0;x<r;x++U1 un[x]==b)q=Zl if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gs(g,j,i)X p){js[l++]=a;k2(i,g,t)C q){un[r++]=b;k2(g,j,t)C l>=np&&r>=np)Yw}Q m;}}xg;Zs Tide{S at=2048,gt[32768]R xm(ll c,ll g,ll e)P{Zp t=c*Jy+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Q t>>49;}W wp(Vy,Y jm Ub at-gt[xm(Vn+Uv,s.Gi+Wx,s.Ei+Wy)]<=32 W5 jo(Yb){gt[xm(Vn,s.Gi,s.Ei)]=++at;}}kh;Xl u3[24][3],u4[24][3];Zs Relief{Y zl=0,bc=0,z8,j3,vy,kt=0;float z5 Qb;Zx ji(){zl=0 W5 jl(Yb,Y qz){z8=Wu;j3=Vf L jg K;J bd=Yg u,S v){M e=Je;Q v8[u]+vm[v]-(e&Ys*z8+(e V8*Va;};Yd<Wm Kv jg[k]=bd(Y6,U[Ud)R x=Wm-F 1,N/32);Uh(jg,jg+x,jg+Wm)L h=jg[x]+.035*j3 X!kt)kt=h;Yk kt+=.22*(h-kt);bc=F.03*j3,kt);zl=.855;zl*=Xm.958-qz,0.,.16)*6.25;vy=.70*j3;Ws Xp)z5[X3=float(zl*Xm bd(Wb-bc,0.,vy));}Z5 Y te(S x,S y,S z,S A,S B,S hk Ub z5[x][B]+z5[y][hk]+z5[z][A]-z5[x][A]-z5[y][B]-z5[z][hk];}Z5 Y k2(Vy)P{if(!zl||V7)Q 0.;Yi=Xu;Q te(a?U[a-Ki,U[b-1],Kc],U[a],U[b],c+1<N?Kc+Ki);}}xn;Zs cq{Zs Way{X0 a,b;S nq;Js Ring{Way t1[2];};Ring mem Qb;Zs tf{X0 i,j,x,y;};tf jo(Vy,S g V l=D,c=Uf,h=Uk;S q6=g==l?h:g==c?l:c,u5=g==l?c:g==c?h:l;Yo=U[g-1],b=U[g],x=Xn(q6-1),y=Xn(u5)W8{(X0)a,(X0)b,(X0)x,(X0)y}W5 tg(tf u I x7)V5(u.i,u.j),V5(u.x,u.y)Q2&h=mem[u.i][u.j]R n=2;W9=0;Yu k<n-1&&(h.t1[k].a!=u.x||h.t1[k].b!=u.y))k++Zi;k;k--)h.t1[k]=h.t1[k-1];h.t1[0]={u.x,u.y,kh.at}V6 nt(Yb,S g,u2::gr*ne,S tc V a=U[g-1],b=U[g]Q2&h=x7?mem[b][a]:mem[a][b]R n=2;Wj=0;v<n;v++W6 q=h.t1[v]X!q.nq)Yw S x=q.a,y=q.b;if(x7)V5(x,y)R i=x<0?0:Yh[x]+1,j=y<0?N:Yh[y]X i==g||j==g)H J k2=Yg p,S q,W9 I p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Q;if(p<q?(p<k&&k<q):(k<=q||k>=p))Q;if(k==q||k==p)Q;ne[tc++]={p,q,k};}X j<N)k2(g,j,i);Xk i>0)k2(i,g,j)Ka tc;}}vz;Zs Memo{Zs Cell{M z2
;S nq;float jt;}rq[65536];M t6(Vy){M x=U[D]*509+U[Uf],y=U[Xu]*509+U[Uf-1];M z=(Xn(D-1)+1)*509+Xn(Uk)+1;Q x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}rr;Xl kx;Zs gu{Y uz=0;Zs be{Yo,A,b,B0,i,j,na,nb,x,y,gv;qw m;Y jq;S wq(S js)P{if(a<=js&&js<A)Q x+(js-a)X b<=js&&js<B0)Q y+(js-b)W8 js-na*(js>=A)-nb*(js>=B0)+na*(js>=i)+nb*(js>=j);}W rs(Yb,P qc&w,Y5,Y jt,Y qi,W gw){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*(i>=B0)+nb*(j<i);y=j-na*(j>=A)-nb*(j>=B0)+na*(i<=j)Q2&O0=Yf;J&hd=Yn;ll ox=O0[A]-O0[a],oy=O0[B0]-O0[b],px=hd[A]-hd[a],py=hd[B0]-hd[b]Q2 bf=Yg u,S v,ll o,ll p Q3(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*((v>=B0)-(u>=B0)))*p-(hd[v]-hd[u]-px*((v>=A)-(u>=A))-py*((v>=B0)-(u>=B0)))*o;};Uv=bf(a,i,ox,px)+bf(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=Wn jp=0.;J bg=Yg k,S l,S f I k<0||l>=N)Q;J6=Y6,v=U[l];M z=Je;dg+=f*S(z&Ys;de+=f*S(z V8 X xn.zl)jp+=f*xn.z5[X3;}Q2 v0=[&]Ye){bg(a,b,1);}Q2 vb=[&]Ye){bg(a,b,-1);}X A==b){vb(a-1,a);vb(A-1,b);vb(B0-1,B0);v0(a-1,B0)Uy{vb(a-1,a);vb(A-1,A);vb(b-1,b);vb(B0-1,B0);v0(a-1,A);v0(b-1,B0);}vb(i-1,i);v0(i-1,a);v0(B0-1,j)X i==j)v0(A-1,b);Yk vb(j-1,j),v0(j-1,b),v0(A-1,i);D=Z{a,b,i,j});Xu=F{A,B0,i,j})-1;Uf=A;Wx=dg;Wy=de;jq=jt+Uw+jp;S n=-Qz X!gw&&(jq<=qi+qa*n||kh.wp(X9,jq)))G J bh=Yg l,S r){Yq=l;k<r;k++Vl=Y6,p=wq(k)R d=w.qs(u,p)X d>8)G n+=d*w.zk[u]T v:zy[u]U1 wq(Xz)>=p)G E Ut U1 wq(Xz)<=p)G}Ya}X!bh(a,A)||!bh(b,B0))G if(!w.zu W6 kv=Jw}T k=D;k<=Xu;I k==a){k=A;H}if(k==b){k=B0;H}S r=Uk;if(k<a)r=Z r,a)X k<b)r=Z r,b)X k<i)r=Z r,i)X k<j)r=Z r,j)X!w.fb(k,r-1,wq(k)-k,n,kv))G k=r;}}gv=n;jq-=qa*n;Ya}Zx zs(Yb,S*p)P{Yq=D;k<=Xu Kv p[wq(k)]=Y6;}};W gx(Vr,S g,Y jt,Y5,S zd I uz>.71)Wt u=Wg xo=2;S qp=Z nr[v],xo),gy=Z Ju,xo);be j4{},z9{}L top Qx vp=0;vp<2;vp++){W wm=vp==Q4(vp&&top>0)Yw E ix=0;ix<qp;ix Wl h4=Yh[yl[v][ix]]+1;E jx=0;jx<gy;jx Wl hb=Yh[pw[u*24+jx]Xh]X h4==hb||h4==g||hb==g)H{S ka=1,kb=1;Yo=wm?hb:g-ka,b=wm?h4-kb:g,A=a+ka,hj=b+kb,i=wm?g:hb,j=wm?g:h4;if(a<0||b<0||A>N||hj>N U4 wm&&A>=b&&hj>=a)H J bj=Yg q Q3 a<=q&&q<=A||b<=q&&q<=hj;}X bj(i)||bj(j))H z9.a=a;z9.A=A;z9.b=b;z9.B0=hj;z9.i=i;z9.j=j;W ok=z9.rs(s,w,Vz,jt,top,false)X!ok||z9.jq<=top||kh.wp(s,z9.m,z9.jq))H J&m=z9.m;array<ll,3>z2{Vn+Uv,s.Gi+Wx,s.Ei+Wy}R h=zd;Yu h<=zg&&ml[h]!=z2)++h;if(h<=zg)H top=z9.jq;j4=z9;}}}Xa top<=0)G J&m=j4.m;S t2 K;j4.zs(s,t2)Jb(t2+D,t2+Uk,Qf+D)K3,j4.gv);Ya}}two;J7 pc;Ze Xj rt=5;J7 jb(Vr,Yt,Y jt,Y5,S zd I zd==zg)pc=false,kx=8;M xm=rr.t6(Xy;J&bk=rr.rq[xm Qc];float gz=jt;if(bk.nq&&bk.z2==xm&&kh.at-bk.nq<4800&&jt<=bk.jt+.024*xs)Wt js=Qz;ml[zd]={Vn,s.Gi,s.Ei}Q2 no=Jw}R v=w.zj(X9,js,no)X v==w.qx)G vp(s,w,m,v);jt-=v*qa;S g0[3]={D,D+Uk-Uf,Uk}R g=-1;Y u6=1e5;J ti=Yg k I k<=0||k>=N)Q;S x=U[k-1],y=Y6 Ji]L z=(e&Ys*Wu-.002*((e V8*Xt)-v8[x]-vm[y]X z<u6)g=k,u6=z;}T t=0;t<3;t Wl k=g0[t];ti(k);u3[zd][t]=Xn(k-1);u4[zd][t]=Xn(k);}Yq=zd+1;k<=zg Kv Yr<3;j Wl x=u3[k][j]X x>=0&&Xn(Yh[x]+1)==u4[k][j])ti(Yh[x]+1)C g>0 Vl=Wg vy=Z Ju,f9)R n=Z gp,nr[v])L qi=zd?-xf:0.,mo=Wn ub=zd?-xf-f7*xs:0.;Y tj=zd?f8*xs:0.;qw wr,uc;S ru=N,rw=N;P W yo=zd&&!pc;Y Xe=qi,jp=0.;S xo=vy+n;S g1=xo?cp:0;S z0=0,z7=1;S a0=U[g-1],b0=U[g];Zj js=qb[a0][b0];u2::gr xu[64]R tc=xg.rp(s,g,xu,rt);tc=vz.nt(s,g,xu,tc)T t=-tc;t<g1;t+=t<0?1:2 V z=vy==n?(z0>>1)+((z0&1)?vy:0):z0;S i=g,j=g;if(z<vy)j=Yh[pw[u*24+z]Xh];Yk i=Yh[yl[v][z-vy]]+1;S vi=z7 X++z0==xo)z0=0,++z7;if(t<0)i=xu[~t].i,j=xu[~t].j,z0=0,z7=Q4(i==j||i==
j+1)H Yo=Z i,j),b=F i,j)R xi=i==g?a0:W7,yi=i==g?b0:i==N?N:Kt,xj=j==g?a0:j?U[j-Ki,yj=j==g?b0:U[j];Zj one=qb[xi][yj],two=js+(i==g?qb[xj][yj]:qb[xi][yi]);ll po=Yf[i],pp=Yn[i],O2=Yf[j]-po,P2=Yn[j]-pp;S k0=i>j?F a+1,b-vi):Jq,a-vi),k1=i>j?Z b-1,a+vi):Z N,b+vi)T q5=0;q5<(t<0?1:2);q5 Wl k=t<0?xu[~t].k:q5?k1:k0;if(k==a||k==b)H qw h;S h7=h.a=Z a,k),hj=F b,k),hk=h.b=a+b+k-h7-hj;h.c=hj-Q4(h7==D&&hj-1==Xu&&hk==g0[1]U4!w.zu&&(w.rc[h7]+hj-hk>8||w.rb[hk]+hk-h7>8)Y1 xk=k?U[k-Ki,yk=k<N?Y6:N;Zj A=one+qb[xj][yk]+qb[xk][yi],h1=two+qb[xk][yk];h.uo=S(A&Ke(h1&Ys;h.up=S(A Kf(h1 V8;h.dC=(Yf[k]-po)*P2-(Yn[k]-pp)*O2;Y y4=jt+h.uo*Wu-Va*h.up-h.dC*Kg;S d=w.q6(h)L cr=Kb(xn.zl I y4+qa*d+.72*xs<=ub)H y4+=cr=xn.te(xi,xj,xk,yi,yj,yk)C y4+qa*d<=ub Y1 p=w.zj(s,h,d,Yg z Q3 y4<=qa*z+ub;}Qu p==w.qx||y4<=qa*p+ub Vx v1=jt+xz(s,h,1,qe)+cr;Y jm=v1-qa*p;if(jm<=ub)H array<ll,3>z2{Vn+h.dC,s.Gi+h.uo,s.Ei+h.up}R ix=zd;Yu ix<=zg&&ml[ix]!=z2)ix++X ix<=zg U4 jm>0 I kh.wp(s,h,jm)||!qn(s,h))H J z9=vz.jo(s,h,g)X zd&&kx){--kx;if(jb(s,w,h,p*qa,W2(z9);Ya}}vz.tg(z9);vp(s,w,h,p);Ya}{J g2=Yg x,S y I x==N||y==N)Q 0.;Y q=K1 Ji]W8 q-(e&Ys*Wu+.002*((e V8*Xt);}L ne=F{g2(xi,yj),g2(xj,yk),g2(xk,yi)});jm+=Z tj,tb*ne)X jm<=(yo?Xe:qi)Y1 x=U[h7],y=U[hj-1]X gq-nk[x][y]<ua)jm-=td*xs;if(jm<=(yo?Xe:qi)||!qn(s,h)U4 jm>qi I yo)uc=wr,Xe=qi,jp=mo;qi=jm;wr=h;mo=v1;ru=x;rw=y;}Xk h.a!=wr.a||h.b!=wr.b||h.c!=wr.c){uc=h;Xe=jm;jp=v1;}ub=F ub,(yo?Xe:qi)-tj);}}Xa wr.b){cq::tf t1=vz.jo(s,wr,g)X jb(s,w,wr,mo,W2(t1);Ya}nk[ru][rw]=gq;if(uc.b&&!pc){pc=Yv cq::tf t1=vz.jo(s,uc,g)X jb(s,w,uc,jp,W2(t1);Ya}}Xa zd&&two.gx(s,w,g,jt,Vz,zd))Ya}qw nu;nu.a=D;nu.c=Xu;nu.b=g0[1];nu.dC=-Uv;nu.uo=-Wx;nu.up=-Wy;vp(s,w,nu,-v);bk={xm,kh.at,gz};G}Zs bl{S ps=0,n K,zh K;Zx jl(Yb){++ps Uu Vl=Y6,v=Xn(k+1)X n[u]&&zh[u]==v)n[u]++;Yk n[u]=1,zh[u]=v;}}Y zl Ye Ub n[a]&&zh[a]==b?Jt Y(n[a])/F ps,1)):0.;}}xw;Zs tk{using fc=Zp;Ze Xj hl=3841,he=8192,h9=12288,hb=4096;Zs Arc{X0 v,kw;Js ct{S bm,qm;Y jq;Js Set{fc z2;S bn;ll x4;fc sig;Js Map{Set jr[hl+1]R qk=0;S kj[he]={};Xf Vk[4][hb],qm[4][hl+1];Zx ji(){qk=0;memset(kj,0,Jn(kj));memset(Vk,0,Jn Vk)V6 jj(fc x){M g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yu kj[g]&&jr[kj[g]].z2!=x)g=(g+1)&(he-1)W8 g V6 k2(fc x,fc sig=0 V&i=kj[jj(x)]X!i){i=++qk;jr[i]={x,-1,0,sig}T Qm<4;b++W6&w=Vk[b][(sig>>(b*12))&(hb-1)];qm[b][i]=w;w=i;}}Q i;}}bo[2];ct rx[2][h9];Arc bp K[h9];Xf p[hl]K;fc z2[512],kq[hl],tag K,v2[hl]R n=0;S J3=3840;Y zb=.283,qm=zb;tk(){RNG r(93979)T z=0;z<512;z++){z2[z]=(Us&~511ull)|z;if(z<505)tag[z]=Us&~(fc(hb-1)<<((z&3)*12));}}Zx gl(Yb,Y qz I qz<qm||n>=J3||n>=hl-1)Q;Vd(V1,N,p[n++]);qm+=(.985-zb)/J3 W5 tl(Zw,Y kv,S x5=0,Y qe=1.){Vd(V1,N,p[n])R r=n+1-x5;Vt(kq,r,0);Vt(v2,r,0);Map*x=bo,*y=bo+1;ct*u=rx[0],*v=rx[1];x->ji();x->jr[x->k2(0)].bn=0;u[0]={N,-1,0}L z8=Xo*Xt;Y qi=V9;S U7=-1,nw=-1;Y ja=0;J w=[&]Ye){Zj h=qb[a][b]W8(h&Ys*z8-(h V8*Va;}R by[hl]Uu I!(k&3)Ks>kv)Yw y->ji()T j=0;j<r;j++Wk=p[j+x5][k];kq[j]^=z2[v];v2[j]^=tag[v];by[j]=y->k2(kq[j],v2[j])V6 q=0;S cl=Y6,kl=k?U[k-Ki;ja+=w(kl,cl)Jz[k]*ju[cl]*q1*qe;E h=1;h<=x->qk;h++){Set&kg=x->jr[h]X kg.bn<0)H E Qm<4;b++)E t=y->Vk[b][(kg.sig>>(12*b))&(hb-1)];t;t=y->qm[b][t]){fc za=kg.z2^y->jr[t].z2;S z=za&511 X(z&3)!=b||z>=N||za!=z2[z]||lo[z]>k||hi[z]<k Vx v1=-1e30;S arg Qx i=kg.bn;i>=0;i=u[i].qm Ui f=u[i].jq+w(u[i].bm,z)X f>v1)v1=f,arg=i;}v1-=kg.x4*ju[z]*q1*qe;Set&to=y->jr[t];to.x4=kg.x4+hh[z]X q>=h9)H bp[k][q]={(X0)z,(X0)arg};v[q]
={z,to.bn,v1};to.bn=q;if(t==by[r-1]V zh=k+1<N?U[Ud:N;Y f=v1-ja+w(z,zh)-w(cl,zh)X f>qi)qi=f,U7=k,nw=q;}++q;}Xa!q)Yw V5(Wb;V5(x,y)C U7<0)Q;J yp=U;Yq=U7;k>=0;k--W6 a=bp[k][nw];nw=a.kw;yp[k]=a.v C q4(yp)&&w9(yp)>s.h8()+V9 I zz(yp)<=B)s.ji(yp),Vo Xk qe<2.5 Ks<kv)tl(s,kv,x5,qe==1.?1.5:2.5);}}};Ze tk wt;Zs Flow{Zp tn K[8]={};Xf kw K={},p6 K={}R tp=Wn vp=1.,nov=1.,wu=1.,wv=-1.;Zx yq(Yb,Y q3 V dif=0,k2=0,ry=0 Uu Vl=Y6,v=k==Wm?N:U[Ud;Zp&kj=tn[u][v/64],h=Up(v&63);dif+=v!=kw[u];k2+=!(kj&h);kj|=h;ry+=Z 12,abs(p6[u]-k));p6[u]=k;kw[u]=v C++tp==1)Q;Y z=dif+.03*N;vp+=.2*Q1(dif)/N-vp);nov+=.2*(k2/z-nov)L bq=Xm ry/(9.*z)-(1.23-.46*q3),-.55,.55);wu=exp(.5625*bq)L g3=nov;if(wv<0&&q3<vo&&q3>=.18&&g3<.07){wv=q3;vo=q3;}}}v4;Zs br{S mp=1,g4=12,rz=5;S r3=2048,wh=5;Y bt=.35,zb=.28;Zs bv{ll qr;Y z2;S cf,jm,bd,za;Js List{bv a[16]R n,bw;Zx put(bv q V j=n++;Yu j&&a[j-1].z2<q.z2)a[j]=a[j-1],--j;a[j]=q;}Js ny{qw m;S mid=0,za=Wn qu=0,z2=0;};Xv g5(Y amp,M wf,J6,Un amp*u0[((wf^M(u*509+v))*0x9e3779b9u)Qc];}W g6(Yb,P qc&w,S h,Y5,Y xa,Y nz,M wf,ny&yp){List zi[41],q2[41]R tq[2]={};Xw z8=Xo*Xt;P W cu=vj+s.hg>=1.;Vq f=U[h-1],t=U[h];M kt=qb[f][t]T q5=0;q5<2;q5 Wl n=q5?N-h:h;J g7=q5?q2:zi;E kn=0;kn<=Z n-1,g4);kn Wl i=q5?h+kn:h-kn;J6=q5?Kt:W7 X Ul(u,h-1+q5)>8||(!kn&&mp==2))H J&q=g7[tq[q5]];q.n=0;q.bw=u X!kn)q.put({0,0,h,0,0,0});Yk E z7=1;z7<=Z n-kn,rz);z7 Wl c=q5?i+z7:i-z7;qw m;D=q5?h:c;Uf=i;Xu=(q5?c:h)-1 X!qn(Xy)Yw S za=w.zj(X9,Qz,Jw}Qu za==w.qx Y1 p=c?Kc-Ki,d=c<N?Kc]:N;M js=qb[p][d]+qb[W7][Kt];M j2=q5?qb[p][t]+qb[W7][d]:qb[p][Kt]+qb[f][d]R g=S(j2&Ke(js&Ys,r=S(j2 Kf(js V8;ll cv=(Yf[Uk]Jz Qy*(Yn[i]J8[D])-(Yn[Uk]J8 Qy*(Yf[i]Jz[D]);q.put({cv,g*z8-r*Va-cv*Kg-za*qa,c,g,r,za})C q.n)++tq[q5];}}Yz<tq[0];a++)E Qm<tq[1];b++W6&x=zi[a]Q2&y=q2[b]R u=x.bw,v=y.bw X(u==f&&v==t)||(mp==3&&u!=f&&v!=t))H M e=Je R g=S(e&Ke(kt&Ys,r=S(e Kf(kt V8 L vq=g*z8-r*Va+xa;Y ww=g5(nz,wf,Wb L ud=Q0;We W6&l=x.a[i]X cu&&l.z2+y.a[0].z2<ud)Yw Yr<y.n;j++W6&z=y.a[j]X cu&&l.z2+z.z2<ud)Yw qw m;D=l.cf;Xu=z.cf-1;Uf=U3+1;m.j=Xz;Wx=g+l.jm+z.jm;Wy=r+l.bd+z.bd;Uv=l.qr+z.qr;S za=l.za+z.za;Y d=Uw-qa*za;if(d+xa<=0 Vx q8=d+xa+ww;if(q8>yp.z2)yp={m,h,za,d,q8},ud=Q0;}}}Q yp.mid!=0;}Y3 tr(Vr,P ny&yp W6&m=yp.m;S h=yp.mid;J b=Qf X Uf<h)rotate(b+D,b+Uf,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uk)K3,yp.za);}W r4(X4 V h=1+Y9(Wm)X xr&&Y9(8)<wh)h=Z Wm,Yh[U6]+1);ny a;M wf=Us X!g6(s,w,h,Vz,vx[wf&Jo]/zn,bt/zn,wf,a))G tr(s,w,a)Q5}};Y3 ko(Yb){Yz<N;++a){m8[a]=-1e9;E c:zf[a])m8[a]=F m8[a],sv(a,c)*Xo-X2(a,c)-pz*vm[c]);}}Y3 g8(Vr,M qg){x7=!x7;V5(hh,ju);V5(zy,xx);V5(pg,v7);Jp(y6.Z0,y6.Ux);Xr V l=lo[i];lo[i]=Wm-hi[i];hi[i]=Wm-l;fe[i]={S(hh Qy,Jf};V5(v8[i],vm Qy;xc[i]=0;Yr<i;j++){V5(SR[i*N+j],SR[j*N+i]);V5(km[Uo,km[j]Qy;V5(cj[Uo,cj[j]Qy;V5(q0[Uo,q0[j]Qy;V5(nk[Uo,nk[j]Qy;}}Kj<Xx;t Wl a K;Vt(a,N,-1)T Zz{S v=Vc[t]X v>=0)a[v]=u;}Ws Vc[t]=a[u];}qj.uy()Q2 r5=[&](qd&x){Jp(x.p.Z0,x.p.Ux);x.zs(0,Wm);};V5(zp,zt)X xw.ps){bl fn{};fn.ps=xw.ps;Vt(fn.zh,N,-1)Vj a Wl b=xw.zh[a]X b>=0)fn.zh[b]=a,fn.n[b]=xw.n[a];}xw=fn C v4.tp V js K;Vt(js,N,N)Vj a++){js[v4.kw[a]]=a;v4.p6[a]=Wm-v4.p6[a];}Vd(js,N,v4.kw)Vj a++){v4.tn[a][N/64]&=~(Up(N%64))T Qm<a;b++W6&x=v4.tn[a][b/64]Q2&y=v4.tn[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Up(b%64),y^=Up(a%64);}}}r5(s);r5(x0);w.ji(s)Uu)w.qt[Ud=w.qt[k]+w.hj[k];Yj<wt.n;i++)Jp(wt.p[i],wt.p[i]+N)R cw K,cx K;Ws{Yo=U9,b=Ug T v:zy[u])a=F a,Xz+1)T Ut)b=Z
b,Xz-1);cw[u]=a;cx[u]=b;}Xw te=.47,dis=.65,qr=.72;Ws Xp)if(q0[X3>-100. V i=U3,j=Xz;J ts=Yg a,W9,S d V qy=k-(d<k)L g9=Y((Yf[k]Jz[d])*ju[a]-(Yn[k]J8[d])*hh[a])*q1;S vi=Jq,F cw[a]-qy,qy-cx[a]))W8 qr*Xm g9,-.4*xs,2.*xs)+dis*xs*Jt.24*vi);}L rh=Z ts(u,j,i),ts(v,Jd,j));q0[X3=sv(Wb*Xo-X2(Wb-.075*cj[X3-te*(rh+xs*.55*abs(i-j)/N);}k9(s);xl();fv(qg);z3();ko(s);p3(s)Xq Xj u7=32,tt=5;Ze constexpr Y t7=.29,bx=1.3;J7 arch(X4 Vl=Y9(N)X xr&&Y9(3)Qw)u=U6 R v=p7[u][Y9(32)]Xh;if(Y9(3)Qw&&nr[u]){v=u;u=Wf,5))]V6 b=U3+1,c=Xz X b+2>c)Wt l=Z b,1+Y9(tt)),q=Z N-c,1+Y9(tt)Qu Y9(2))l=zt[u]X Y9(2))q=zp[v]R a=b-l,d=c+q;if(a<0||d>N)Wt d9=F{b+1,U9-4,Vh-5}),nd=Z{c-1,Ug+6,X7+5}Qu nd<d9)G ll h7=Vs,h0=Yf[d]Jz[c],hd=Vv,h2=Yn[d]J8[c]R Vi[d-1],i=a?U[a-Ki,j=d==N?N:U[d],f=U[b],t=Kc-1];M k2=qb[i][f]+qb[t][j]+Je;M sub=qb[i][x]+qb[u][f]+qb[t][v]+qb[y][j]L wj=bx/zn;Y qi=0;br::ny yp;E h=d9;h<=nd;h Wl k=U[h-1],z=U[h];M A=k2+qb[k][x]+qb[y][z],B0=sub+qb[k][z];qw m;Jv=b;m.j=c;Xu=d-1;Wx=S(A&Ke(B0&Ys;Wy=S(A Kf(B0 V8;Uv=(Yf[h]Jz[b])*hd-(Yn[h]J8[b])*h7+(Yn[c]J8[h])*h0-(Yf[c]Jz[h])*h2;Y jp=vx[Us&Jo]*wj;Y ea=Wx*Xo*Xt-Wy*2.e-6-Uv*Kg+jp;if(ea+qa*Qz<=qi)H qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;J no=Jw}R zi=w.zj(s,p,w.q6(p),no)X zi==w.qx Y1 q2=w.zj(s,p2,w.q6(p2),no)X q2==w.qx Vx za=Uw+jp-qa*(zi+q2)X za<=qi||!qn(s,p)||!qn(s,p2))H qi=za;yp={m,h,zi+q2,za,za}C!yp.mid)G br::tr(s,w,yp)Q5}Zs Drift{X0 lag[32]K;S at=Wn bz=-1;Y yq(Yb,S n,Y n5,S k3,Y ue,Y kk V u8=0,xm=at++%n;Xr Vl=Kt,v=Xn(Jd);u8+=lag[xm][u]!=v;lag[xm][u]=v C at<=n)Q 1.;Y u9=(u8+.05*N)/(k3+.05*N)L cl=(N*(1.-exp(-ue*8192*n*.46/N))+.05*N)/(n5+.05*N)L rel=Xm u9/cl,.35,2.5)X bz<0)bz=rel;bz+=.17*(rel-bz)W8 pow(bz,kk);}}b3;Zs Purse{Y c K,p K,r6 K,bb K;Zx j2(){Vd(v8,N,r6);Vd(vm,N,bb);Vd(v8,N,c);Vd(vm,N,p)W5 b4(){Vd(r6,N,v8);Vd(bb,N,vm)W5 eb(Yb Ui v5=.05;Y wl=.92;Y r7=.1;E i=1;i<N;i++Vl=W7,v=Kt;M q=Je L ec=(q&Ys*Wu-(q V8*Va;Y err=ec-c[u]-p[v]L d=v5*Xm err,-xs,xs)L r=.5;c[u]+=r*d+r7*v5*(r6[u]-c[u]);p[v]+=(1.-r)*d+r7*v5*(bb[v]-p[v]);}Y y=0;Xr){v8[i]=r6[i]+wl*(c[i]-r6 Qy+y*.5;vm[i]=bb[i]+wl*(p[i]-bb Qy+y*.5;}}}uf;Zs Filter{Y ug=-.9926;W mq(Vy,Y ea,Y xa,Y qz,Y zn,Y qe,Y mr,W paid,P qc&w,Y qa I ea+xa<mr-1.78*xs)G J jg=V2 I i<0||j==N)Q 0.;S x=Kt,y=U[j];M q=qb[x][y]W8(K1-(q&Ys*Wu+(q V8*Va)/xs;};Yi=Uk;Y d0=jg(a-1,b),d1=jg(b-1,c),d2=jg(c-1,a)L h=F{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})L q=(ea+xa)/xs;Y z2=(.37025)*(1.)+(.1487)*(qz)+(1.2146)*(1./(zn*xs))+(.09235)*(Jt xa/xs))+(.4611)*(Z 2.,q))+(.2091)*(h)+(-.895)*(g)+(-.2493)*(Xm Uv*Kg/xs,-1.,1.))+(-.46725)*Q1(qz>=vo))L p0=jg(a-1,a),p1=jg(b-1,b),p2=jg(c-1,c);z2+=(1.4348)*(F{p0,p1,p2}));z2-=(.273175)+.9926;W b5=z2>=ug;ug=Xm ug+.0022*(b5-(.72*(.45+qz))*paid),-6.,2.)W8 b5;}}n6;Zs Shuttle{S p K,at K,m,b6 K={},b7=0;ll A K={},he K={Js j5{S v[9],n=0;ll o=0,h=0,c=0;Zx k2(J6){v[n++]=u;c+=o*Kh;o+=hh[u];h+=Kh;}}x;Zs e0{S g=0,e=0;ll ms=Wn n7=0;}t;S r8(Yo Ub a<0||a>=m?N:p[a]W5 xm(){Yj<m;i++Vl=p[i];at[u]=i;A[Jd]=A[i]+hh[u];he[Jd]=he[i]+Kh;}We)at[x.v[i]]=-1;}e0 xv Ye,P j5&y)P{J6=r8(a-1),v=r8(b)Q2 b8=[&](P j5&r Q3 r.n?qb[u][r.v[0]]+qb[r.v[r.n-1]][v]:Je;}Q2 z5=[&](P j5&r W6&z=xn.z5;Q r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[X3;};M l=b8(x),r=b8(y)W8{t.g+S(l&Ke(r&Ys,t.e+S(l Kf(r V8,t.ms+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(he[m]-he[b]),t.n7+(xn.zl?z5(x)-z5(y):0.)}W5 yr Ye,P j5&y,P e0&v){Ur+a+x.n,p+b,(m-b)*Yx);We)b6[p[a+i]=x.v[i]]=b7;m+=x.n-y.n
;x=y;t=v;xm();}W fb(X4){++b7;S root=xr&&Y9(2)?Yh[U6]:Y9(N)R xo=4;m=N;x=j5{};t={0,0,Vn,0.};Vd(V1,N,p);Vd(Yf.data(),N+1,A);Vd(Yn.data(),N+1,he)R jj=0;e0 jq;j5 Vk;Y xt=-1e12;Yr<4;j Wl z7=1+Y9(xo),a=Xm root+1-z7+Y9(z7),0,N-z7);j5 y;Yj<z7;i++)y.k2(p[a+i]);e0 v=xv(a,a+z7,y)L qu=Wu*v.g-Kn+v8[p[a+z7-1]]+vm[p[a]]+.3*r.nf()/zn;if(qu>xt)xt=qu,Vk=y,jq=v,jj=a;}yr(jj,jj+Vk.n,Vk,jq)L xa=vx[Us&Jo]/zn;E zd=0;zd<16;zd Wl u6=0,xt=m,f=x.v[0],l=x.v[x.n-1];We Vl=x.v[i]T a:zy[u])u6=F u6,at[a]+1)T b:xx[u]U1 at[b]>=0)xt=Z xt,at[b])C u6>xt+xo)Wt qi=-1,ys=-1,gv=Wn qu=-1.e12,ne=0;e0 v5,U7;j5 un;S cy=5;J zx=Yg ed,S Ww){j5 y;E n=0;n<=xo;n Wl a=ed-Ww*n,b=a+n;if(a<0||b>m)Yw if(n Vl=p[Ww?a:b-1]X b6[u]==b7)Yw if(Ww){y=j5{}T q=a;q<b;q++)y.k2(p[q])Uy y.k2(u)C a>xt||b<u6||(!zd&&!n))H e0 v=xv(a,b,y)L bw=Wu*v.g-Kn+xa X!n Ui jm=uv(s.hg,Xo,Xt*v.g)-Kn+xa-(v.ms-Vn)*q1*qe;if(jm+w.q8*qa<=ne||kh.at-kh.gt[kh.xm(v.ms,s.Gi+v.g,s.Ei+v.e)]<=32 Y1 d=0 X!w.zu){Xr Vl=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.qs(u,i)X h>8){d=w.qx;Yw}d+=w.zk[u]*h;}}jm-=qa*(d-w.q8)X d!=w.qx&&jm>ne)ne=jm,ys=a,U7=v,gv=d;H}Y d=0 X!w.zu)We Vl=x.v[i],r9=a+i;d+=w.zk[u]*F{0,U9-r9-n,r9-Ug});}ll ms=t.ms+x.c+A[a]*x.h+(he[m]-he[b])*x.o+Z x.o*y.h,y.o*x.h)L z2=bw+v8[y.v[n-1]]+vm[y.v[0]]-Kg*(ms-Vn)-qa*d;if(z2<-.54*xs)H z2+=.26*r.nf()/zn;if(z2>qu)qi=a,un=y,qu=z2,v5=v;}};zx(jj,0)X u6<=xt)zx(u6,0),zx(xt,1);Yj<Z cy,x9[l]);i Wl a=at[pw[l*24+i]Xh]X a>=0)zx(a,1);}Yj<Z cy,nr[f]);i Wl b=at[yl[f][i]]X b>=0)zx(b+1,0)C ys>=0){yr(ys,ys,j5{},U7);Vd(p,N,V1);s.Gi+=U7.g;s.Ei+=U7.e;Vn=U7.ms;s.ks();s.zs(0,Wm);qw h;h.c=Wm;w.jl(s,h,gv-w.q8);Jg Q5}if(qi<0)G jj=qi+x.n;yr(qi,qi+un.n,un,v5);}G}S ha(Vr,RNG&r,Y qz,Y zn,Y5 I qz<.065||qz>.958)Q 0;Q fb(s,w,r,zn,Vz);}}n8;Zs Circuit{S at K,uh=0,n=0,u3 K;qd t5;qc e1;Zx vr(J6 I u>=0&&at[u]!=uh)at[u]=uh,u3[n++]=u W5 ee(Yb,RNG&r){++uh;n=0;vr(xr?U6:Y9(N))R xo=Z N,20)T t=0;n<xo&&t<n;t++Vl=u3[t],a=U3,v=Xn(a+1);{vr(v);vr(Xn(a-1));}Yr<3;j++I Ju V y=pw[24*u+Y9(Z 6,Ju))]Xh;vr(Xn(Yh[y]-1))C v>=0&&nr[v])vr(Wf,6))])C Xx V y=Vc[Y9(Xx)]X y>=0)vr(Xn(Yh[y]-1));}}}W xv(Uz Vl=u3[Y9(n)],i=U3+1,j;if(i<N&&nr[Kt]&&Y9(2)Wk=Kt;j=i;i=Yh[Wf,7))]]+1 Uy{S v=p7[u][Y9(32)]Xh;if(Xx&&Y9(6)Qw)v=Vc[Y9(Xx)Wd j=Xz C i==j||i==j+1)G W q5=Y9(2)R z7=Y9(2)?1:Y9(2)?1+Y9(5):q5?zp[U[j]]:zt[W7]X i<j){D=q5?i:Jq,i-z7);Uf=q5?j:i;Xu=(q5?Z j+z7,N):j)-1 Uy{D=j;Uf=q5?Z i-1,j+z7):F j+1,i-z7);Xu=i-1 C Uf==D||Uf>Xu)G xh(Xy;Ya}S fb(X4,Qa){ee(s,r)R b9=1024;S cz=0,j4=0;t5=s;e1=w;J km=[&](Q3 s.h8()-qa*w.q8-(qe-1.)*Vn*q1;}L top=km()L js=xf;Yd<b9;++k I!(k&255)Ks>qh)Yw Y t=1.78/zn;t*=F.12,1.-Y(k)/b9);qw m X!xv(s,r,m)Y1 q6=Qz L zj=Uw L jt=zj+vx[Us&Jo]*t;jt+=xn.k2(Xy X jt+q6*qa<=-.28*xs||!qn(Xy Y1 d=w.zj(X9,q6,Jw}Qu d==w.qx U4 jt>d*qa I kh.wp(X9,jt-qa*d))H vp(s,w,m,d)Uy{xf=t*p9;zg=ym X!jb(s,w,m,jt,Vz,zg))H}++cz;Jg X!w.q8)ql(s)L q=km(Qu q>top){t5=s;e1=w;j4=cz;top=q;}}s=t5;w=e1;xf=js;if(j4){Jg Ka!!j4;}}n9;Y3 ef(Zw,X8,Qa,Y bt=1.,Y mu0=.0 I bt>.5&&N>=50)ku(Wq);uf.j2();xn.ji()L ui=.12;Xw curve=.11,db=1,dd=.982,CH=.059,fade=.058;Vq mp=1,qp=4,wh=6;Xw eg=1.82,t8=.35,pEnd=.747;nj=2;rk=.6;Y qq=1./pr;kd=29000/(qq*100+.002);V3){xc[i]=0;Yr<N;++j)km[Uo=S(kd*(qq*sv(i,j)-X2(i,j)));}kd*=q1;Xw live=.874,f3=1.4,rho=.27,vl=.05;Y bz=-1;S eh K;Xr)eh[Kt]=Xn(Jd)R yt=8;Vq GRate=256;cm=1.18;u1=1;ro=7;cn=5;if(N>=50)for(Y&d:u0 Ui u=(Y7(1048576)+.5)/1048576.;d=-log(-log(u));}tb=.82;f7=.34;f8=.7;xs=Vf
;ym=12;p9=1.63;cp=30;f9=5;vo=.039;Xw ej=.76,gateW=1,ca=1.5;Vq fo=8;td=.30;ua=3;Xw lose=2.52;gp=f9;if(gp&&N>=50)z3()L q3=0;Xw ramp=lose*1.875,c2=.018;Vq liftR=7;wo=4;yh=6;fz=4;f2=GAP;Yj<4096;i++)vx[i]=-log((i+.5)/4096.);e8=13;yf=4;fx=2;GAP=6;fy=6;e9=1.5;kl=.06;rd=.05;P W df=N>=20,q9=bt>.5;if(q9){Xx=qj.jj=0;Vt(zp,N,1);Vt(zt,N,1);}Y zo=Xt+38.*Z.01,Xo)L T0=df?zo*(q9?.38:.135):bt*p4(s,qv,1)L Tend=df?zo*.055:T0*1e-4;Y zn=1./T0,adj=.0;long zh=Wn zb=Zq,ek=1./F 1e-9,qh-zb);Vo long zw=0,ze=0;qc jz;qd peak;Y xt=-Z9 R b8=0 Zi P J&kj:xx)b8+=S(kj Z4);P M qg=N<50?0u:(4*b8<N?6:13);Vq fq=15-mp;if(qg)fv(qg);W vs=Qg&&Vn<=B;if(vs){Vt(jz.zk,N,4);jz.ji(s);jz.zu=Yv Ws if(U9||Ug!=Wm)jz.zu=Zl}Y yu=1.;S z6=0;Xw m6=(Qg)?va(s):.0;Y qa=.0,qe=1.;J vc=[&](){vs=Zl if(!Qh)Q;J p=jf(U)X q4(p)&&zz(p)<=B)s.ji(p);Yk s=x0;Qh=0;Vo}R yv=0,mid0=0,late0=Wn ya=.625;Y tu=.385;constexpr Y sens=.92,dh=1.1,dj=.28;Xj tau=15;RNG mt(qv.s^0xd6b88aa9476ULL);Ze br cb;RNG dk(qv.s^0xabb195c18ULL);RNG grow(qv.s^0xc0371793ULL)Zi;;ze++I(ze&255)Qw Ui t=Zq;gq=1+ua+S(ze>>10)Jl*ek;q3=qz;two.uz=qz;ym=qz<.44?12:12;yt=qz<.42?10:11;fx=3+(qz<.45?-1:1)*Q4(vs&&qz>=tu&&qz<.956&&!Qn){tu+=.25;ui=qz;uf.b4();g8(s,jz,qg);xg.xm();uf.j2();xt=-1e20;J dl=[](J kj V kw K;Vt(kw,N,-1);Xr)if(kj[i]>=0)kw[kj[i]]=i;Vd(kw,N,kj);};dl(eh);Yd<Z tau,b3.at)Kv dl(b3.lag[k])C vs&&qz>=ui){ui=qz+.052;if(qz>=.12&&qz<.959)xn.jl(s,qz);Yk xn.zl=0. C vs&&!(ze&2047)){zw+=n8.ha(s,jz,grow,qz,zn,Vz)C vs&&qz>.12&&qz<.958&&!Qn){zw+=n9.fb(s,jz,mt,zn,Vz,qh)C vs&&qz>=t7&&!(ze&(u7-1)))Yr<F 1,256/u7);j++)zw+=arch(s,jz,qv,zn,Vz)X vs&&cb.mp&&qz>=cb.zb&&qz<.982&&!(ze&(cb.r3-1))&&cb.r4(s,jz,dk,zn,Vz))++zw;if(Qg&&qz>=.08+xw.ps*.15)xw.jl(s)X Qg&&!Qn)v4.yq(s,qz)X Qg I!wt.n&&qz>=wt.qm){uf.b4();ku(Xo);k9(s);xl();fv(qg);z3();uf.j2();}wt.gl(s,qz)C Qg&&qz>=ya&&qz<.975&&!Wc){ya+=.085;qd b=x0;Y f=x2;wt.tl(b,qh,Jq,wt.n-960)Qu x2>f+V9&&x2-s.h8()+qa*Qh>(qe-1)*(x0.qr-Vn)*q1){s=x0;if(vs){Qh=0;jz.ji(s);}}Xa N>=20&&Qn Qw I!ze||(ze&Xs==0)ko(s);p3(s)C qg I qz>=.03 I!(ze&Jo))uf.eb(s)C Kz)vn(s,qv)X q9&&(ze&Jo)Qw Ui f=s.h8(Qu f>xt){peak=s;xt=f C(ze&(xg.jy?32767:Xs)Qw I xg.jy&&Xx==16 I!(yv%8))qj.jj=12+late0++%4;Xk!(yv%2))qj.jj=6+mid0++%6;Yk qj.jj=yv/2%6;}yv++;qj.gl(peak);xg.xm();xt=-Z9;}Xa(ze&511)Qw Vl=U8 ze>>8)%N);fr(s,u);fr(s,(u+1)%N);wn(s,u);wn(s,(u+1)%N);fu(u,qg);fu((u+1)%N,qg)C q9)qe=1.+t8*m6*F.0,1.-qz/pEnd);Xk mu0>.0)qe=1.+mu0*F.0,1.-1.2*qz)C vs Ui u=qz/dd;if(u>=1.)vc();Yk{if(ze&&!Qh)++z6;if(ze&&Kz){yu=Xm yu*exp(.10*(CH*.18-z6/32.)),.04,4.);z6=0 X!jz.zu&&(ze Xh)Qw)jz.gm(s);}qa=zo*.075*.25*yu*pow(2./.075,u*u);}Xa df&&ze&&Kz Ui rate=(zw-zh)/8192.;Y decay=qg&&q9?fade:.01;Y ue=eg*(qg?1.2:1.)*(q9?.019:.003)*pow(decay,qz*(1+curve*(1-qz))*db)R yw=0;Xr V&h=eh[Kt],v=Xn(Jd);yw+=h!=v;h=v;}Y n5=N*(1-exp(-f3*ue*8192/N))L u9=yw/(n5+.02)X Qg){u9*=v4.wu;if(qz>=dj)u9*=dh*b3.yq(s,tau,n5,yw,ue,sens)C bz<0)bz=u9;bz+=(u9-bz)*rho;Y v5=Xm-vl*log(.025+live*bz+(1-live)*rate/(ue+1e-6)),-.06,.06);adj=Xm adj+v5,-1.8,1.);zh=zw;}zn=1./(T0*pow(Tend/T0,qz)*exp(adj));}xf=p9/zn;qw m;Y ja=-Q4(qg&&ze%GRate==0 I!f6(Wo,zn,qe,vs?qa:0,ja))H}Xk qg&&(qv.s>>60)<(M)mp I!((qv.s&7)?rm(Wo,qp,wh):four(Wo,qp,wh)))H}Xk qg&&U8 qv.s>>60))<mp+fq I Vw(qv.s>>48&15)<yt I!fan(Wo,zn,Vz*Z 10,Qh),ja))H}Xk!rj(Wo))H}Xk!xv(Wo,qg)Vx d=Uw X vs){d+=xn.k2(Xy R js=jz.q6(m)L xa=Jm;J dm=[&]Q1 mr I V7||q3<c2)Q;Y wx=xa*(lose+q3*q3*ramp)X q3>=vo+.01&&d+wx<=mr
&&U8 qv.s>>34)&15)<fo I d+wx+ca*xs<=mr&&d+xa+1.78*xs<=mr)Q;J jg=[&]Ye I a<0||b>=N)Q 0.;S Vi[b]Ji]W8 K1-(e&Ys*Wu+(e V8*Va;}L ne=F{jg(D-1,Uf),jg(Xu,D),jg(Uf-1,Uk)});wx=gateW*wx+ej*ne C n6.mq(X9,d,xa,q3,zn,qe,mr,d+wx>mr,jz,qa)&&qn(Xy){zg=q3>=vo?ym:Kb(jb(s,jz,m,d+xa,Vz,zg)){Jg;++zw X!Qh)Vo}}}X d+xa+qa*js<=0){dm(0);H}J x3=Yg x Q3 d+xa<=qa*x;}R za=jz.zj(X9,js,x3)X za==qc::qx||x3(za)I!V7&&q3>=c2 V z0=U[D],z1=U[Uf]R gv=jz.zu?0:jz.q0[D]*jz.qs(z0,D+Uk-Uf)+jz.q0[Uf]*jz.qs(z1,D);dm(qa*(gv-js));}H}if(kh.wp(X9,d+xa-qa*za)U4!(V7==2?wi(Xy:V7?jw(Xy:qn(Xy)I!V7&&S(qv.s>>50&15)<liftR&&lift(X9,jz,xa,Vz,qv)){zw++X!Qh)Vo}H Xa!V7){vp(s,jz,m,za)Uy{xe(Xy;jz.jl(X9,za);}Jg Uy{if(d<0&&d+(Jm)<=0 U4!jk(Xy)H xe(Xy;}zw++X!Qh&&(d>0||vs||qe!=1.)&&Vn<=B)Vo}uf.b4();vc();Vo xr=0 Xq uint16_t j6 Qb;Xl zm=0;Y3 us(I!wt.n){zm=0;Q;}V3)memset(j6[i],0,Jn(uint16_t)*N)T r=0;r<wt.n;++r){P Xf*kj=wt.p[r];Yd+1<Qk)j6[kj[k]][kj[Ud]++;}zm=wt.n;}Ja j7 Ye I a<0||b<0||a>=N||b>=N||!zm)Q.0;Q Jt Y(j6[a][b])/zm);}LX Zs Band{using fc=Zp;Zs vt{fc a,b;vt operator&(vt x Ub{a&x.a,b&x.b};}vt operator|(vt x Ub{a|x.a,b|x.b}W5 t6(W9){(k<64?a:b)|=Up(k&63)W5 del(W9){(k<64?a:b)&=~(Up(k&63))V6 Vk(Ub a?Xb(a):64+Xb(b)V6 pop(I a V i=Xb(a);a&=a-1;Q i V6 i=Xb(b)+64;b&=b-1;Q i;}W has(W9 Ub((k<64?a:b)>>(k&63))&1 V6 qk(Ub J4(a)+J4(b);}operator W(Ub a||b;}};Ze vt qt(S i Q3{i<64?(Up i)-1:Qd,i<=64?0ULL:(Up(i-64))-1}Xq Xj hl=128,he=1<<16,hf=1024,h9=24;Zs Job{S at,to,dn,t9,kg,zh,z7,qh;ll o,p;vt zy,el;Js Line{vt y4,ez;S tm,zh;M hash;Y qu;Js Ed{Y ea,f;M code;S src;X0 vu;Js Back{X0 em,vu;}R qp=244,mu=15,xo=112,fa=6;Y jc=1.;Y rh=.188,ww=.044,dq=.24,disp=.12;S mv[hf*(h9+8)]L en=.11,bins=126;Y ds[4096]L eo=.1,mix=1.37,yt=.81,grip=1;S brk K={}R tries=5,land=2;Y cc=1.04,dt=.6,wide=1.4;Ql>mq(Kd V n=Z{N,126,xo/2+Y7(xo)}Qu Wh>=yt V zb=Y7(N-n+1)X Y7(5)Qw)zb=Y7(2)?0:N-n;Vt(brk,N,1)W8{zb,zb+n}V6 qk=Z land,(n+10)/11)L j3=Vf,dw K,v1 K;S vd K,vq[2]R zi=N,q2 Qx i=1;i<N;i Wl a=W7,b=X5]L ev=Qq;dw[i]=(ev-grip*(v8[a]+vm[b]))/j3+mix*(zm?j7(U2:xw.zl(U2);vd[i-1]=i;}dw[0]=.5;Y g=1.e6;S Vk=Y7(N),Xe=Y7(N)T r=0;r<tries;r Wl i=1+Y7(Wm),a=W7 R e2=Z x9[a],14)X!e2 Y1 u=zf[a][Y7(e2)]R j=U3 X!j||abs(j-i)<n/6||abs(j-i)>dt*N Vx b=dw[i]+dw[j]+(v8[a]+vm[u]-sv(a,u)*Xo+X2(a,u))/j3;if(b<g)Vk=i,Xe=j,g=b;}vq[0]=Vk;vq[1]=Xe;Y fuzz=eo*(.5+Wh)L w=wide*Z N,F n,S(n*(1+Wh))))T i=1;i<N;++i V d=N;Yr<qk;j++)d=Z d,abs(i-vq[j]))L z=(d*qk-.42*n)/w;Y near=z;v1[i]=near+cc*dw[i]-fuzz*u0[Vb Xh];brk[i-1]=0;}Uh(vd,vd+n-1,vd+Wm,[&]Ye Q3 v1[a]<v1[b];});Yd<n-1;k Wl i=vd[k];zi=Z i,zi);q2=F i,q2);brk[i-1]=1;}zi=Jq,zi-1);q2=Z N,q2+1)X zi<n/6)zi=Kb(N-q2<n/6)q2=N;Q{zi,q2}V6 ky=0,e1[he]={},loc[he],own K,j8[hl],xp;M z2[hl]L qu[hl][hl],dx[hl],kl[hl],z8,j3;ll po[hl],pp[hl]R pi[hl];Job vu[hl];Ed wd[hf*(h9+8)];Line Xg[hf],u5[hf];Back c3[hl][hf];Band(){RNG gen(212733)Zi J&x:z2)x=gen.qm();}Y w Ye)P{Zj e=qb[a][b]W8(e&Ys*z8-(e V8*Va W5 cd(Kd,S l,S r,W ye){j3=Vf;z8=Xo*Xt;S m=0;Vt(own,N,-1)T i=l;i<r;V j=Jd;Yu j<r&&!brk[j-1])++j;Job&z=vu[m++];z.at=i;z.to=j;i=j;}xp=m;if(ye)Jp(vu,vu+m);po[0]=pp[0]=pi[0]=0;Yj<m;i++W6&z=vu[i]R a=z.at,b=z.to;S u6=0,xt=N;Uc Vl=Y6;own[u]=i;u6=F u6,U9-k+a);xt=Z xt,Ug-k+a);}z.z7=b-a;z.dn=ye?r-xt-z.z7:u6-l;z.t9=ye?r-u6-z.z7:xt-l;z.o=Vs;z.p=Vv X ye)V5(z.o,z.p);z.kg=U[ye?b-1:a];z.zh=U[ye?a:b-1];po[Jd]=po[i]+z.o;pp[Jd]=pp[i]+z.p;pi[Jd]=pi[i]+z.z7;j8[i]=i;}sort(j8,j8+m,V2 Q3 vu[i].t9<vu[j].t9
;});Yj<m;i++)vu[j8[i]].qh=i;S q6=l?U[l-Ki,qm=r<N?U[r]:N;vu[m].zh=ye?qm:q6;vu[m].kg=ye?q6:qm;J ep=[&]Ye Q3 ye?w(b,a):w(U2;}T a=0;a<=m;a++Vl=vu[a].zh,b=a==m?0:a+1,v=vu[b].kg;Y z=ep(Wb;kl[b]=z;dx[a]=(u==N||v==N)?z*.5:((1-dq)*.5*(z+(ye?vm[u]-v8[v]:v8[u]-vm[v]))+dq*(ye?vm[u]:v8[u]));}Yj<=m;i++){Job&d=vu[i];d.el={};d.zy={}X i<m)Yq=d.at;k<d.to;k++Wk=Y6 T a:(ye?xx[v]:zy[v])U1 own[a]>=0&&own[a]!=i)d.zy.t6(own[a]);}Y jv[h9]R nn=0,ind[h9]R k=i==m?0:Jd;Yr<=m;j++Ui zj=ep(d.zh,vu[j].kg)-kl[j]+dx[j?j-1:m]-dx[i];qu[Uo=zj/j3;if(zm&&j!=m&&j!=i&&j!=k Ui ns=ye?j7(vu[j].kg,d.zh):j7(d.zh,vu[j].kg)X ns>.01)zj+=.12*j3*ns C j==m||j==i||j==k Vx z=zj-disp*j3*(.014*abs(pi[k]-pi[j])+.2*Z 4,F{0,vu[j].dn-pi[k],pi[k]-vu[j].t9}))Qu nn==mu&&jv[nn-1]>=z Y1 t=Z nn,mu-1);Yu t&&jv Ky<z)jv[t]=jv Ky,ind[t]=ind Ky,--t;jv[t]=z;ind[t]=j;nn=Z nn+1,mu);}Yr<nn;j++)d.el.t6(ind[j]);}}Zx nj(Zw,X8,S l,S r,W ye,Y kv){cd(s,qv,l,r,ye)R m=xp;Line*x=Xg,*y=u5;x[0]={qt(m),qt(m),0,m,0,0}R n=1,qi=-1,ix=Wn xt=1.e-12,u6=-1.;S wy=0,id0=-1;Y ev=rh*j3*(.4+1.2*Wh),eta=ww*j3*1.7*Wh L nu=jc*q1/j3;ev/=j3;eta/=j3;Yj<4096;i++)ds[i]=eta*u0[Vb Xh];Yd<m&&n;k++I!(k&3)Ks>kv)Yw S e2=0;ky++R yx[256]={}L floor=u6-en;vt dy={~qt(k+1).a&qt(m).a,~qt(k+1).b&qt(m).b}T j=0;j<n;j++W6&t=x[j];vt a=t.y4;S w=j8[t.ez.Vk()],yy=vu[w].t9,at=t.tm;if(yy<at Y1 v=t.zh;vt u4={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u4.qk();vt ve=(u4|vu[v].el)&a;S kt=u4.Vk(Qu kt+1<m&&a.has(kt+1))ve.t6(kt+1)X yy==at)ve={},ve.t6(w);Yu ve V i=ve.pop()Q2&z=vu[i]X z.dn>at||z.t9<at||(i!=w&&yy<at+z.z7)||(z.zy&a)Y1 g=gaps+S(i&&a.has(i-1))+S(a.has(Jd))-Q4(g>fa)H ll hk=Kb(i!=kt){vt b=a&qt(i);Yu b Vl=b.Vk()R e;if(u<64){fc kq=(~b.a)&(Qd<<u)X kq){e=Xb(kq);b.a&=(Qd<<e)Uy{e=64;b.a=0;}}Yk{fc kq=(~b.b)&(Qd<<(u-64));e=64+Xb(kq);b.b&=(Qd<<(e-64));}hk+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qu+qu[v][i]-hk*nu;vt bm=a;bm.del(i)X bm.a==dy.a&&bm.b==dy.b Ui qr=d+qu[i][Ud X qr>xt)xt=qr,qi=k,wy=j,id0=i;}M h=t.hash^z2[i]R b=(h+z2[i]*13585u)Qc;Y fit=d-ev*g+ds[Vb&Jo]X fit<floor&&n>qp/2&&h!=0 Y1 e;if(e1[b]==ky&&wd[loc[b]].code==h&&wd[loc[b]].vu==i){e=loc[b]X d<=wd[e].ea)H yx[mv[e]]--Uy e1[b]=ky,loc[b]=e=e2++R bin=84+S(Xm(fit-u6)*bins,-84.,171.));yx[bin]++;mv[e]=bin;wd[e]={d,fit,h,j,(X0)i};}}S fa=qp,vv=255;Yu vv>0&&fa>yx[vv])fa-=yx[vv--]X e2>=qp)u6+=(vv-84)/bins;Yk u6=F-2.5,u6-.2);n=0;Yz<e2&&n<qp;a Wl b=mv[a]X b<vv||(b==vv&&--fa<0)Y1 j=n++Q2&c=wd[a]R i=c.vu;J&z=vu[i]Q2&t=y[j];t=x[c.src];c3[k][j]={(X0)c.src,(X0)i};t.qu=c.ea;t.y4.del(i);t.ez.del(z.qh);t.tm+=z.z7;t.zh=i;t.hash=c.code;}V5(x,y)C qi>=0 V ids[hl];ids[qi]=id0;ix=wy;Yq=qi-1;k>=0;k--W6 z=c3[k][ix];ids[k]=z.vu;ix=z.em;}J p=U;Yo=ye?r-pi[qi+1]:l;Yd<=qi;k++W6&z=vu[ids[ye?qi-k:k]]T j=z.at;j<z.to;j++)p[a++]=U[j]C!q4(p))Q;if(zz(p)>B)jc=Z 32.,jc*1.35);Yk{jc=F 1.,jc*.91)X w9(p)>s.h8()+1.e-12)s.ji(p),Vo}}}Zx tr(Zw,X8,Y kv){Yu Zq<kv W6[l,r]=mq(s,qv)R a=r-l;nj(s,qv,l,l+a,Y7(2),kv);}}};Y3 dz(Zw,Qa){O>yb(N),wz(N);W vf=Yv Yu vf Ks<qh){vf=Zl Yz<N Ks<qh;a++)E z7=1;z7<=4;z7++)E dir=0;dir<2;dir++)E d=1;d<N;d++){qw m;V7=Kb(dir==0){Jv=a+z7;Xu=Uf+d-1 Uy{Uf=a;Xu=a+z7-1;D=a-d C D<0||Xu>=N||Uf>Xu)Yw xh(Xy X xz(X9,1)>V9&&jk(Xy){xe(Xy;vf=Yv}Xa Zq>=qh)Yw V3 V fs=N,lp=-1;Wj:xx[Kt])fs=Z fs,Xz)T u:zy[Kt])lp=F lp,U3);yb[i]=fs;wz[i]=lp;}Yz+2<N Ks<qh;++a V x=U[a],cMax=Z{Wm,hi[x],yb[a]-1})T c=a+2;c<=cMax;++c V y=Kc]X lo[y]>a||wz[c]>=a)H qw m{};V7=1;Jv=-1;Xu=c;ux(Xy X
xz(X9,1)>V9&&k7(Xy){xe(Xy;vf=Yv Yw}}}}Vo}Y3 x6(qd&jd,U0&x8){qd je;je.ji(x8);W d3=jd.qr>B?je.qr<jd.qr:je.qr<=B&&je.h8()>jd.h8()+V9;if(d3&&q4(x8)){jd=Jc(je);ql(jd);}Jr w0(Zw,X8,S zi,S q2,Y kz){Zs c4{O>vg,w1;Zh<ll>x4{0};}xq[2];O>c5(N,-1),jv(N,0)R q5=0;Vq fb=1+Y7(6)T k=zi;k<q2;V kv=Z q2,k+1+Y7(fb))Zi;k<kv;++k Wk=Y6;c4&c=xq[q5];c5[v]=q5;c.vg.W4;jv[v]=S(c.vg Z4);c.x4.Zk c.x4.Ww()+Wa);}q5^=1 C Qo.Xc)Q;E d=0;d<2;++d)Wj:xq[d].vg V yz=0;U5 U1 c5[u]==1-d)yz=F yz,jv[u]);xq[d].w1.Zk yz);}Vq n0=Kk Z4,n1=Qo Z4,uj=2*(n1+1);Xw q7=-1e100;J9>dp((n0+1)*uj,q7);Zh<M char>z4(dp Z4,0);Vq q6=Xn(zi-1),u5=Xn(q2);Xw mw=Wq;J ep=Yg u,Un mw*sv(Wb-X2(Wb;};dp[0]=dp[1]=0;Yj<=n0;++i)Yr<=n1;++j V x5=i*uj+2*j,k=zi+i+j;if(dp[x5]==q7&&dp[x5+1]==q7 Y1 prev0=i?Kk[i-1]:q6,prev1=j?Qo[j-1]:q6;ll y5=L0+Yf[zi]+xq[0].x4[i]+xq[1].x4[j]T d=0;d<2;++d V h=d?j:i,other=d?i:j;P c4&c=xq[d]X h==S(c.vg Z4)||c.w1[h]>other Y1 v=c.vg[h]X k<Vh||k>X7 Vx f0=dp[x5]+ep(prev0,v),f1=dp[x5+1]+ep(prev1,v)R v6=d?x5+3:x5+uj;dp[v6]=F f0,f1)-kz*Y(y5*Um)/B;z4[v6]=f1>f0;}}S i=n0,j=n1,r9=i*uj+2*j;S d=dp[r9+1]+ep(Qo.Ww(),u5)>dp[r9]+ep(Kk.Ww(),u5);O>p=U;Yq=q2-1;k>=zi;--k V kw=z4[i*uj+2*j+d];Qi=d?Qo[--j]:Kk[--i];d=kw;}x6(s,p);Jr j9(Zw,X8,S qp,S er,Y kz,Qa){Zs es{S J5,U7,uk,my;ll x4,qe;};Zh<es>xp;O>wy(N)Vj V b=Z N,a+1+Y7(er));es u{a,b,0,N,Vs,Vv}T h=a;h<b;++h Wk=U[h];wy[v]=xp Z4;u.uk=F u.uk,Vh-(h-a));u.my=Z u.my,X7-(h-a));}xp.Zk u);a=b;}Vq n=xp Z4;qp=Z qp,n);Vq tv=1<<(qp-1),xo=2*qp,jr=tv*xo;Xw q7=-1e100;O>d4(n*qp,0)T Xg=0;Xg<n;++Xg)Kj<qp&&Xg+t<n;++t){P es&u=xp[Xg+t]T h=u.J5;h<u.U7;++h)E p:zy[U[h]]V nw=wy[p]X nw>=Xg&&nw!=Xg+t)d4[Xg*qp+t]|=1<<(nw-Xg);}}Xw z8=Wq;J9>bg(n*(4*qp+1))T a=0;a<n;++a)E b=Jq,a-2*qp);b<Z n,a+2*qp+1);++b V x=U[xp[a].U7-1],y=U[xp[b].J5];bg[a*(4*qp+1)+2*qp+b-a]=z8*sv(x,y)-X2(x,y);}J9>dp(jr,q7),qm(jr);Zh<M X0>Ww((n+1)*jr);O>qk(tv),y2(1<<qp)T m=1;m<tv;++m)qk[m]=qk[m>>1]+(m&1)T m=1;m<(1<<qp);++m)y2[m]=(m&1)?1+y2[m>>1]:0;dp[qp-1]Qx kp=0;kp<n;++kp I(kp&7)Qw Ks>=qh)Q;fill(qm.Z0,qm.Ux,q7)T m=0;m<tv;++m V Xg=kp-qk[m]X Xg<0||Xg>=n Y1 kc=m<<Q4(n-Xg<qp&&(kc>>(n-Xg))Y1 qy=xp[Xg].J5;ll y5=L0+Yf[qy]T kq=kc;kq;kq&=kq-1){P J&u=xp[Xg+Vu(kq)];qy+=u.U7-u.J5;y5+=u.x4 V6 ke=((1<<Z qp,n-Xg))-1)&~kc Zi;ke;ke&=ke-1 V t=Vu(ke),b=Xg+t X(d4[Xg*qp+t]&~kc)||qy<xp[b].uk||qy>xp[b].my Y1 w2=kc|(1<<t),kn=y2[w2],v6=(w2>>(kn+1))*xo+qp+t-kn;Y qi=q7;S kl Qx z=0;z<xo;++z Ui v1=dp[m*xo+z]X v1==q7)H Yo=Xg+z-qp;if(a>=0)v1+=bg[a*(4*qp+1)+2*qp+b-a]X v1>qi){qi=v1;kl=m*xo+z;}Xa qi==q7)H qi-=kz*Y(y5*xp[b].qe)/B;if(qi>qm[v6]){qm[v6]=qi;Ww[(kp+1)*jr+v6]=kl;}}}dp.V5(qm)V6 z=max_element(dp.Z0,dp.Z0+xo)-dp.Z0 X dp[z]==q7)Q;O>p(N)R U7=N;E kp=n;kp>0;--kp V Xg=kp-qk[z/xo],nw=Xg+z%xo-qp;P J&u=xp[nw];U7-=u.U7-u.J5 Jb(Qf+u.J5,Qf+u.U7,p.Z0+U7);z=Ww[kp*jr+z];}x6(s,p);Jr w3(Zw I N>18||Vn<=B)Q;Vq J3=1<<N;Zh<ll>y5(J3,L0),qi(J3,B+1);Zh<M char>z4(J3);O>yz(N,0)Qj)E p:zy[v])yz[v]|=1<<p;qi[0]Qx zv=0;zv<J3;++zv I zv)y5[zv]=y5[zv&(zv-1)]+hh[Vu(zv)]X qi[zv]>B Y1 qy=__builtin_popcount(zv)T zi=(J3-1)^zv;zi;zi&=zi-1 Wk=Vu(zi)X(yz[v]&~zv)||qy<Vh||qy>X7)H ll qr=qi[zv]+y5[zv]*Um+Wa*t0[v]R v6=zv|(1<<v)X qr<qi[v6]){qi[v6]=qr;z4[v6]=v;}}Xa qi.Ww()<=B){O>p(N)R zv=J3-1;Yq=Wm;k>=0;--k){Qi=z4[zv];zv^=1<<Qi;}s.ji(p);Vo}}CW J7 w4(Zw,Qa){O>x8(N),yz(N)Qj)U5)yz[v]|=1<<u;M uh=0;W y3=Zl J e4=[&](J&&self,W9,S zv,ll y5,ll qr,Y g,Y e)->Zx{if((++uh&Jo)Qw Ks>=qh)y3=Yv if(y3||qr>B)Q;if(k==
N Ui f=w7(g)-Y(qr)/B-.002*e;if(f>x2){s.ji(x8);Vo}Q;}V0 U1!(zv&(1<<v))&&X7<k)Q;V0 I(zv&(1<<v))||(yz[v]&~zv)||Vh>k Y1 zh=k?x8[k-1]:-1;x8[k]=v;self(self,k+1,zv|(1<<v),y5+Wa,qr+Um*y5+t0[v]*Wa,g+sv(Kw,e+rv(Kw);}};e4(e4,0,0,L0,0,0,0)W8!y3;Jr ut(Zw,Qa I N<=10||Zq>=qh)Q;Zh<O>>hk(N+1);Zh<ll>tw(N+1,L0)R et=0;Yd<=Qk){V0 I X7<k)tw[k]+=Wa;Xk Vh<k&&X7>=k)hk[k].W4;}et=F et,Vw hk[k]Z4)X et>20)Q;}Zh<O>>ul(N+1,O>(N,-1));Yd<=Qk)E Qm<Vw hk[k]Z4;++b)ul[k][hk[k][b]]=b;J w5=[&]Q1 z8,Y qe)->O>{Zs St{Zj zv;Xf zh;Y v1;S z4;};Zh<Zh<pair<Xf,Xf>>>v2(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,.0,-1});Xj d5=1<<20,mz=24000;Zh<Zp>d6(d5,Qd);O>eu(d5,-1),pd;pd.reserve(16384);Yd<Qk I(k&7)Qw Ks>=qh)Q{}R v3=0,kf=-1;O>elig;V0)if(Vh<=k&&X7>=k){elig.W4 X X7==k I ul[k][v]>=0)v3|=1<<ul[k][v];Yk kf=v;}}S szK=Vw hk[k]Z4,tx[22]T Qm<szK;++b)tx[b]=ul[Ud[hk[k][b]];Zs EI{S v,ob,nb;Zj ce;};Zh<EI>einf;Wj:elig){W blk=Zl Zj ce=0;U5 I Ug<k Y1 bu=ul[k][u]X bu>=0)ce|=1u<<bu;Yk{blk=Yv Yw}Xa!blk)einf.Zk{v,ul[k][v],ul[Ud[v],ce});}J&curL=lay[k&1]Q2&vh=lay[!(k&1)];vh.clear()T qy:pd){d6[qy]=Qd;eu[qy]=-1;}pd.clear()T si=0;si<Vw curL Z4;++si){P St&st=curL[si];Zj c6=W3 v3&~st.zv;S c7=__builtin_popcount(c6)+(kf>=0?1:0)X c7>1)H ll y5=tw[k];Zj mm=st.zv,proj=0;Yu mm V b=Vu(mm);mm&=mm-1;y5+=hh[hk[k][b]]R nb=tx[b]X nb>=0)proj|=1u<<nb;}for(P J&ei:einf Wk=ei.v;if(ei.ob>=0&&((st.zv>>ei.ob)&1u)U4 c7==1 I kf>=0 I v!=kf)H}Xk ei.ob<0||!((c6>>ei.ob)&1u))H Xa(ei.ce&~st.zv)!=0)H Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)L lk=st.zh>=0?(z8*sv(st.Kw-X2(st.Kw):.0;Y nv=st.v1+lk-qe*Y(y5*Um+Wa*t0[v])*q1;Zp z2=((Zp)nm<<10)|(Zp)(v+1)R h=U8 z2*Jy)>>(64-20));Yu d6[h]!=Qd&&d6[h]!=z2)h=(h+1)&(d5-1)X d6[h]==Qd){d6[h]=z2;eu[h]=Vw vh Z4;pd.Zk h);vh.Zk{nm,(Xf)v,nv,si})Uy{S ix=eu[h]X nv>vh[ix].v1){vh[ix].v1=nv;vh[ix].z4=si;}}}Xa vh.Xc)Q{}X vh Z4>mz){Uh(vh.Z0,vh.Z0+mz,vh.Ux,[](P St&a,P St&b Q3 a.v1>b.v1;});vh.V4(mz);}v2[Ud.reserve(vh Z4)Zi J&v:vh)v2[Ud.emplace_back(v.zh,v.z4);}J&fin=lay[N&1]X fin.Xc)Q{}R bi Qx i=1;i<Vw fin Z4;++i)if(fin[i].v1>fin[bi].v1)bi=i;O>ord(N)R ci=bi;Yq=N;k>=1;--k){ord[k-1]=v2[k][ci].Vk;ci=v2[k][ci].Xe Ka ord;}L qe=1.;E it=0;it<5 Ks<qh;++it Ui z8=1./F 1.,vj+(Wc?s.hg:x0.hg))Q2 p=w5(z8,qe)X p.Xc)Yw ll c=zz(p)L d7=x2;x6(s,p)X c>B)qe=Z 1e6,qe*2.5+.5);Xk qe>1.)qe=F 1.,.5*(1.+qe));Xk it>=1&&fabs(x2-d7)<V9)Yw}}S main(){T_START=CK::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xw TL=atof(envs("ROUTE_TL","4.75"));RNG qv(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);ng();N Wz;L0=zr();B=zr();Qv.V4(N);hh.V4(N);ju.V4(N);t0.V4(N);vj=0;Xr){Qv[i]=fd();hh[i]=zr();ju[i]=zr();t0[i]=zr();vj+=Qv[i];pe+=ju[i]*L0+hh[i]*t0[i];}SR.assign(Zt)N*N,0)Jx[i]=Z uu(),100000u)Jx[i]|=Z uu(),1000u)<<17;S hl Wz;xx.Uj,{});zy.Uj,{})T e=0;e<hl;e++Vl Wz-1,v Wz-1;xx[u].W4;zy[v].Zk u);}lo.V4(N);hi.V4(N);Xr){lo[i]Wz-1;hi[i]Wz-1;}h3=vj+100.*(Wm);q1=1./Q1)B;vk();Xr)fe[i]={S(hh Qy,Jf}L ty=0;Yz<N;a++Ui m Qx Qm<N;b++)m=F m,sv(U2);ty+=m;}pr=F 1.,vj+.7*ty);e7=.15;mh();ku(1./pr);xl();K0>ki;O>ew=kr([](S,Un zq(v);}Qu ew.Xc||!q4(ew)){Ve none(N,0);ew.clear();nh(none,0,&ew);}ki.Zk{"edf",ew}Qu N>1)ki.Zk{"sidney",jf(y8(Z Ku.14,Zq+.55)))}Qu N>1)ki.Zk{"nn",kr([](S zh,Un zh<0?1e-9*zq(v):fj(Kw;})})L jh=Kb(N>1&&N<=600)ki.Zk{"cc",jf(pt(jh))}Qu N>10)mc(ki,qv,Ku.13);qd k6;W ex=Zl Y yd=-Z9;ll xd=numeric_limits<ll>::F)Zi J&[name,p]:ki I!q4(p))H ll c=zz(p)L f=w9(p);W ey=!ex||(c<=B&&
(xd>B||f>yd))||(c>B&&xd>B&&c<xd)X ey){k6.ji(p);ex=Yv yd=f;xd=c;}Xa!ex I!q4(ew))Q 1;k6.ji(ew);}ql(k6);W exact=N<=10&&w4(k6,Ku.8)X N>=2&&!exact){w3(k6);ut(k6,Z Ku.25,Zq+.45)Qu k6.qr>B){j9(k6,qv,7,1,1e10,Ku.2)T k8=0;k8<8&&k6.qr>B Ks<Ku.18;++k8)w0(k6,qv,0,N,1e6)T tz=0;k6.qr>B Ks<Ku.96;++tz){qd zx=k6;if(tz%3==1){P J&p=ki[Y7(ki Z4)].Xe;if(q4(p))zx.ji(p);}wk(zx,qv,Z Ku.96,Zq+Ku.065)Qu zx.qr<k6.qr)k6=Jc(zx)X k6.qr>B)j9(k6,qv,7,1+Y7(5),1e10,Ku.96);}}ql(k6);{S um=0;V3)um+=hi[i]-lo[i];xg.jy=um>.26*N*N&&hl<2*N;Y ud=N>=150&&um>.22*N*N&&hl<3*N?.91:.82;ef(k6,qv,Ku(N<50?.962:ud),.7);k6=Wc?k6:x0;if(N>=50&&!Wc Ui tm=Zq X wt.n)wt.tl(k6,Z Ku.945,tm+Ku.05));us()L preBF=x2;Ze Band w;w.tr(k6,qv,Ku.98)X wt.n&&x2>preBF+V9 Ks<Ku.990){k6=x0;wt.tl(k6,Z Ku.992,Zq+Ku.015),Jq,wt.n-960));}}}qd s=Wc?k6:x0;dz(s,Ku.994)X!Wc Ks<TL){s=x0;dz(s,TL);}}U0&un=(!Wc&&q4(x0.p)&&zz(x0.p)<=B)?x0.p:k6.p;string buf Uu){buf+=to_string(un[x7?Wm-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)W8 0;}
