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
#else
#define HX
#define LX
#define CW
#endif
using namespace std;using ll=long long;static chrono::steady_clock::time_point T_START;static clock_t CPU_START;static bool CPU_BUDGET=false;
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
#define X double
#define T for(int
#define I int
#define R return
#define A static
#define E const
#define D continue;
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define Zl unsigned
#define S ;if(
#define Zn false;
#define Zo uint64_t
#define L auto
#define Zq elapsed()
#define J s.p
#define Zs (size_t
#define Zt struct
#define F [505]
#define Zv size_t
#define Zw qc&s
#define Zx u=0;u<N;u++)
#define Zy void
#define O bool
#define Z0 v=0;v<N;
#define Z1 .size()
#define Z2 begin()
#define Z3 inline
#define Z4 s.PO
#define Z min(
#define Z6 T i=0;i
#define W Zh<I
#define Z8 numeric_limits<X>::infinity()
#define P ){I
#define G R Zn
#define Yb E Zw,E qx&m
#define Yc Zw,E qx&m
#define Yd E Zw
#define Ye T k=0;k
#define Yf I a=m.a,b=m.b,c
#define Yg R true;
#define Yh else if(
#define Yi else
#define U ){if(
#define Y ;I
#define Yl s.PP
#define Ym (I a,I b)
#define Yn __builtin_ctz
#define Q ;T
#define Yp T k
#define Yq T j=0;j
#define Yr while(
#define Ys s.q2
#define Yt [&](I
#define Yu I a
#define Yv a=m.a,b=m.b,c
#define Yw break;
#define Yx sizeof(I)
#define Yy T a=0;a
#define Yz 524287)
#define Y0 A Zy
#define Y1 A Z3
#define Y2 Yr IN[IP]>='0'&&IN[IP]<='9'
#define V max(
#define Y4 qu.qh
#define Y5 constexpr I
#define Y6 __builtin_ctzll
#define Y7 empty()
#define Y8 J[k]
#define Y9 second
#define C }if(
#define Xb int16_t
#define Xc front
#define Xd )D I
#define Xe IN[IP]
#define H ;X
#define Xg .001+38*Z.01,s.qp)
#define Xh T Z0 v++
#define Xi Z6<N;i++
#define Xj A I
#define Xk s.qp
#define Xl 131071)
#define Xm A X
#define Xn E X
#define Xo clamp(
#define Xp short
#define Xq s.at
#define Xr J[i
#define Xs X zt,X qf,X
#define Xt &65535
#define Xu s,m)
#define Xv >>17)
#define Xw hi[v]
#define Xx fill_n
#define Xy RNG&qu
#define Xz m.c
#define X0 Ys[v]
#define X1 qu.qm()
#define X2 m.a
#define X3 qk.qj
#define X4 Zh<char>
#define X5 lo[v]
#define X6 x=J[a],y=J
#define X7 >>19)*.000002
#define X8 Q a=0;a<N;
#define X9 r.qh
#define Va u][v]
#define Vb (IN[IP++]-'0')
#define Vc qn(s);
#define Vd 1.0
#define Ve E I
#define Vf Z4[b]-Z4[a]
#define Vg -0.002*rv
#define Vh Yl[b]-Yl[a]
#define Vi )D X
#define Vj T Z0++v
#define Vk Yt i,I j
#define Vl Z6<N;++i
#define Vm qk.qm[u]
#define Vn v:xm[u])
#define Vo ;}I
#define Vp resize
#define Vq swap
#define Vr copy_n
#define Vs m.xo
#define Vt 1e-12
#define Vu Y1 O
#define Vv (I)
#define Vw a,b)
#define Vx Yp=a;k<b;k++
#define Vy k+1]
#define Vz memcpy(
#define V0 hi[u]
#define V1 nth_element
#define V2 first
#define V3 P u
#define V4 >>32)
#define V5 assign(N
#define V6 E{R
#define V7 m.dC
#define V8 qb::qs
#define V9 js[v]
#define Ua I v){R
#define Ub i][j]
#define Uc 1ULL<<
#define Ud ){X
#define Ue .001*Xk
#define Uf J.data()
#define Ug ;Ye<N;k++
#define Uh Gi+=m.ux;s.Ei+=m.uy
#define Ui end()
#define Uj ){L
#define Uk u,v)
#define Ul .001
#define Um E W>
#define Un m.b
#define Uo Xz+1
#define Up s.qt
#define Uq Up+=V7;s.Uh;s.v9();
#define Ur ;memmove(p
#define Us T u:z2[v]
#define Ut I((
#define Uu .002*rv
#define Uv lo[u]
#define Uw hc[v]
#define Ux Zw,qb&w
#define Uy xp.p.Y7
#define Uz qu.d9()
#define U0 =0;T
#define U1 )D if(
#define U2 s,qu,m
#define U3 Vd/V Vd,kx+s.hb)
#define U4 x=J[p1],y=J[p2
#define U5 A W
#define U6 A O
#define U7 T Zx
#define U8 )if(
#define U9 r.qm()
#define Wa Zi Zv i=0;i
#define Wb P v
#define Wc N-1
#define Wd ;}Yi
#define We Ys[u]
#define Wf =Vv zo()
#define Wg Xh)if(ym[v]
#define Wh y==x||y==x+1)G
#define Wi Ym{R(a<0||b<0)
#define Wj (Zj)
#define Wk Zk v)
#define Wl ==0
#define Wm E Zj M=0x1FFFFu;m.ux=Ut n1&M
#define Wn true;
#define Wo I k
#define Wp F F
#define Wq >>16
#define Wr ~0ULL
#define Ws back()
#define Wt template<class
#define Wu w.qo
#define Wv qf,qd
#define Ww q5&&qe
#define Wx jt.ze
#define Wy p[k]
#define Wz Q Z0++v
#define W0 N;++k
#define W1 pair<I,I
#define W2 b=0;b
#define W3 jg(s,m
#define W4 >>19)-I
#define W5 xd[1].ku
#define W6 P p1=X2,p2=Xz
#define W7 P Yv=m.j,d=Uo
#define W8 X)Gi*0.001;h9=(X)Ei*0.001
#define W9 Xv)-Ut o1 Xv+(o2 Xv+(o3 Xv
#define Qa uy+=Ut t Xv+(z Xv)-Ut l Xv
#define Qb ;C
#define Qc [i])
#define Qd S!w.ze)Vc Yg}
#define Qe V 0.,u6.xf-wh)-va-1.e-12
#define Qf ;R
#define Qg )S
#define Qh (X
#define Qi I(js Qc,Xb(lo Qc,Xb(hi Qc
#define Qj 0;X
#define Qk ;}Zy
#define Ql 1;if
#define Qm Xr-1]
#define Qn ]S v<0)G
#define Qo Yd,RNG&r,qx&m
#define Qp v=0;Y2)v=v*10
#define Qq m.uy=Ut n1 Xv+(n2 Xv+(n3
#define Qr Y1 X
#define Qs X qi
#define Qt X qf
#define Qu std::move
#define Qw J.Z2
#define Qx ;Zj e=qa[x][y
#define Qy Un-X2,y=Uo-Un,t F S x
#define Qz S t>qi)Yw X q4=(t-q8)
#define Q0 xy>=0?xy:ui[X1&4095]/zt
#define Q1 sizeof
#define Q2 reverse
#define Q3 ;L
#define Q4 T v
#define Q5 constexpr X
#define Q6 }CW Y0
#define Q7 i+1
#define Q8 X2=a;Un
#define Q9 J[g-1]
#define Ja }T u:J)T Vn{L&f=z9
#define Jb 0x9e3779b97f4a7c15ULL
#define Jc -Z4
#define Jd =sv(Vw*Xk
#define Je p+x,Yx*y)
#define Jf s.x7(X2,Xz);
#define Jg SR[Zs)a*N+b]
#define Jh qx m S!u0(U2)Vi d=W3
#define Ji Yb P Yv=Xz,cr=b-a,ct
#define Jj ux+=Ut t&Xl+(z&Xl)-Ut
#define Jk 0.0
#define Jl copy
#define Jm size
#define Jn __builtin_popcountll
#define Jo begin
#define Jp P x
#define Jq -Yl
#define Jr V 0
#define Js G I
#define Jt ;}X
#define Ju Zh<X
#define Jv 0;I
#define Jw 0;if
#define Jx };Zt
#define Jy J[c
#define Jz Yd,Xy
#define J0 qf*q3
#define J1 zh[g
#define J2 -1;X
#define J3 I ql,I
#define J4 1]:N
#define J5 T t=0;t
#define J6 xd[0].ku
#define J7 w[Zs)a*n
#define J8 k4+(b-a)
#define J9 w=0;w<ha;w++
#define Ka u=0;u<N;++u
#define Kb Wa<q Z1;i++)for(L&e
#define Kc t,Yx*x)Wd{Vz t,Je Ur
#define Kd Vz t,p,Yx*x)Ur,Je;Vz
#define Ke 56&15)<uz&&na)u=jf[(
#define Kf U y>vs)vs=y,dz=j;R
#define Kg }R
#define Kh &&Zq
#define Ki Xr]
#define Kj Z 1.,
#define Kk &&X3>=4
#define Kl [t-1]
#define Km (zf&8191)Wl
#define Kn Zh<pair<string,W>>
#define Ko pb[x]+vg[y]
#define Kp ++km){Vl Ud qg=-1e6
#define Kq Ut o1&M)+(o2&M)+(o3
#define Kr G Vs=2;Q8=b;Xz=d-1
#define Ks Jj l&Xl+(h&Xl);m.Qa
#define Kt Wv,z7-1)){pr.fx(yt)
#define Ku Ja[id[u]]Q3&t=z9[id
#define Kv __builtin_popcount
#define Kw P a
#define Kx Z N
#define Ky e.to
#define Kz J[a
#define K0 J[b
#define K1 we.n
#define K2 ;k++)
#define K3 zp(p)
#define K4 qv,v)
#define K5 jy.Zk{
#define K6 w.zn(s
#define K7 (k<64?a:b)
#define K8 *q3,-0.5*zj,2.0*zj
#define K9 i=Wc;i>=0;i--V3=yp
#define Ha Uf+X2,x=Qy<y){Kd p
#define Hb g[q[i]]U8 e.tu>Vt&&
#define Hc [i]-pb[j]:qw[Ub-vg
#define Hd ;Zj l=sr(x,v),h=sr
#define He sr(y,v);m.Ks+(h Xv
#define Hf s);z8();fe(qe);zv(
#define Hg Wa<Zs)N*N;i++)SR[i
Zt RNG{Zo s;explicit RNG(Zo x):s(x?x:88172645463325252ULL){}Zo qm(){s^=s<<13;s^=s>>7;s^=s<<17;R s Jt d9(){R(qm()>>11)*(Vd/9007199254740992.0)Vo qh(I n){R Vv(((qm()V4*(Zo)Wj n)V4;}};A E char*envs(E char*k,E char*d){E char*v=getenv(k)Qf v?v:d;}A X4 IN;A Zv IP=0;Y0 dd(){IN.Vp(1<<22);Zv zz=0 Zi;;U zz==IN Z1)IN.Vp(IN Z1*2);Zv r=fread(IN.data()+zz,1,IN Z1-zz,stdin)S r==0)Yw zz+=r;}IN.Vp(zz);IN.Zk 0);}Y0 wt(){Yr Xe&&(Xe==' '||Xe=='\n'||Xe=='\r'||Xe=='\t'||Xe=='\v'||Xe=='\f'))IP++;}A ll zo(){wt();ll Qp+Vb;R v;}A Zj ud(){wt();Zj Qp+Wj Vb;v*=1000;if(Xe=='.'){IP++;Zj zj=100;Y2){v+=zj*Wj Vb;zj/=10;}Kg v;}Xm tx(){wt()H Qp+Vb S Xe=='.'){IP++H f=0.1;Y2){v+=Vb*f;f*=0.1;}Kg v;}Xj N;A ll L0,B;A Ju>Qv;A Zh<ll>hc,js,tj;A Zh<Zj>SR;A Zh<W>>xm,z2;U5>lo,hi;Xm kx,h2;Y1 Zj sr Wi?0u:Jg;}Qr sv Wi?Jk:Qh)(Jg&0x1FFFFu)*0.001;}Qr rv Wi?Jk:Qh)(Jg Xv*0.001;}Qr wu(X hb){R h2==0?Jk:log(V kx+hb,Vt));}Xm q3=Vd;Qr tk(X hb,X qp,X dG U h2==0)R Jk;if(qp>Vd||kx+hb+dG<Vd)R wu(hb+dG)-wu(hb)H x=dG*qp;if(x>=0.05||x<=-0.05)R wu(hb+dG)-wu(hb)Qf x*(Vd-x*(0.5-x*(Vd/3.0-x*0.25)));}Qr wv(X z Ud zc=z>-20.0?z:-20.0;zc=zc<Jk?zc:Jk;int32_t j6=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Vz&r,&j6,Q1 r)H v=z>-20.0?Qh)r:Jk;R z>=Jk?Vd:v;}U6 xw;A ll vy;A ll zp(Um&p){ll yo=0,c=vy;T a:p){c+=js[a]*yo;yo+=hc[a];Kg c;}Y0 ml(Um&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N K2{Zj v=SR[Zs)Wy*N+p[Vy];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y0 cj(Um&p,X&hb,X&h9){ll Gi,Ei;ml(p,Gi,Ei);hb=(W8;}Xm ww(Um&p Ud hb,h9;cj(p,hb,h9)Qf wu(hb)-Qh)K3/Qh)B-0.002*h9;}U6 q0(Um&p U(I)p Z1!=N)G W>q2(N,-1)Ug U Wy<0||Wy>=N||q2[Wy]!=-1)G q2[Wy]=k;}U7{if(q2[u]<Uv||q2[u]>V0)G T Vn if(q2[u]>=q2[v])G}Yg}Zt Data{I o,p;Xb e,l;};A Data ty F;U5>yp;Xj vz=0;A Zh<Zo>v0,vr;Vu tz Ym{R(v0[Zs)a*vz+(b>>6)]>>(b&63))&1ULL;}Vu t0 Ym{E Zo*da=&vr[Zs)a*vz],*ab=&v0[Zs)b*vz]Q w=0;w<vz;++w)if(da[w]&ab[w])Yg G}Vu v1 Ym{R a!=b&&!tz(Vw&&V lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!t0(Vw;Q6 ky(){W>v2(N,0)Q Zx T Vn v2[v]++;yp.clear();W>st;U7 if(!v2[u])st.Zk u);Yr!st.Y7 V3=st.Ws;st.pop_back();yp.Zk u)Q Vn if(--v2[v]Wl)st.Wk Vo ha=(N+63)/64;vz=ha;Zh<Zo>t1(Zs)N*ha,0),g7(Zs)N*ha,0)Q K9[i]Q Vn{t1[Zs)u*ha+v/64]|=Uc(v%64)Q J9)t1[Zs)u*ha+w]|=t1[Zs)v*ha+w];}}Xi Wb=yp[i]Q u:z2[v]){g7[Zs)v*ha+u/64]|=Uc(u%64)Q J9)g7[Zs)v*ha+w]|=g7[Zs)u*ha+w];}}v0=g7;vr=t1;L mo=[&](E Zh<Zo>&bs,I u){W>p9;T J9){Zo x=bs[Zs)u*ha+w];Yr x P b=Y6(x);p9.Zk w*64+b);x&=x-1;}Kg p9;}Q round=0;round<4;round++){O kg=Zn T K9[i];W>d=mo(t1,u)S d.Y7)D W>hs;Q4:d)hs.Zk Xw);sort(hs.Z2,hs.Ui)Y qg=V0 Zi Zv k=0;k<hs Z1 K2 qg=Z qg,hs[k]-Vv(k+1)Qg qg<V0){V0=qg;kg=Wn}}Xi Wb=yp[i];W>a=mo(g7,v)S a.Y7)D W>ls;T u:a)ls.Zk Uv);sort(ls.rbegin(),ls.rend())Y qg=X5 Zi Zv k=0;k<ls Z1 K2 qg=V qg,ls[k]+Vv(k+1)Qg qg>X5){X5=qg;kg=Wn}C!kg)Yw}}U6 df(E X4&v3,I q8,W>*p9=nullptr){W>v2(N,0)Q Zx if(!v3[u])T Vn v2[v]++;Zh<W>>wx(N+1);priority_queue<W1>,Zh<W1>>,greater<W1>>>yq;L mp=Yt v,Wo U X5<=k)yq.push({Xw,v});Yi wx[X5].Wk;}Q Zx if(!v3[u]&&v2[u]Wl)mp(u,q8)Q k=q8;k<N K2{Q4:wx[k])yq.push({Xw,v});wx[k].clear(Qg yq.Y7)G L[h,v]=yq.top();yq.pop(Qg h<k)G if(p9)p9->Wk Q w:xm[v]U8--v2[w]Wl)mp(w,k+1);}Yg}Wt t2,class ck>U5>kh(t2 v4,ck cl){W>v5(N),g5(N),xx;X4 v3(N)Wz){v5[v]=z2[v]Z1;++g5[Xw];}Ye<W0 P qj=0,nd=k Zi;nd<N;++nd){qj+=g5[nd]S qj>=nd-k+1)Yw}I qg=-1,qv=k?xx.Ws:J2 q7=-Z8 Wz U v3[v]||v5[v]||X5>k||Xw>nd||Xw<k Vi x=v4(K4 S x>q7){qg=v;q7=x;}C qg<0)R{};xx.Zk qg);v3[qg]=1;--g5[hi[qg]]Q v:xm
[qg])--v5[v];cl(qg);Kg xx;}U5>j7(E function<X(I,I)>&v4){R kh(v4,[]Vv{});}U5>x5(Um&dh){W>jd(N)Ug)jd[dh[k]]=k;R j7(Yt,Ua-Qh)jd[v];});}Xm v6=Vd;Qr t3 Ym{R sv(Vw-0.002*v6*rv(Vw;}Xm zm(Ua Uw Wl?1e18:Qh)V9/Qh)Uw;}Zt ne{Zt h9{I to;X tu;I uw;};Zh<Zh<h9>>g;W>b8,it;explicit ne(I n):g(n),b8(n),it(n){}Zy vl(Yu,I b,X c){g[a].Zk{b,c,Vv g[b]Z1});g[b].Zk{a,0,Vv g[a]Z1-1});}O bfs(I s,I t){fill(b8.Z2,b8.Ui,-1);b8[s]=0;W>q{s}Kb:Hb b8[Ky]<0){b8[Ky]=b8[q[i]]+1;q.Zk Ky);Kg b8[t]>=0 Jt g8(I v,I t,X f U v==t)R f;T&i=it[v];i<Vv g[v]Z1;i++){h9&e=g[v][i]S e.tu>Vt&&b8[Ky]==b8[v]+1 Ud d=g8(Ky,t,Z f,e.tu)Qg d>Vt){e.tu-=d;g[Ky][e.uw].tu+=d;R d;}}Kg 0 Jt vm(I s,I t Ud f=0;Yr bfs(s,t)){fill(it.Z2,it.Ui,0);Yr X d=g8(s,t,1e300))f+=d;Kg f;}X4 wy(I s){X4 v7(g Z1,0);W>q{s};v7[s]=1 Kb:Hb!v7[Ky]){v7[Ky]=1;q.Zk Ky);Kg v7;}};U5>vf(E X4&mq){W>zb(N,0)Q Z0 v++U8 mq[v])Us U8 mq[u])zb[v]++;priority_queue<pair<X,I>>pq;Xh)if(mq[v]&&!zb[v])pq.push({zm(v),-v});W>p9;Yr!pq.Y7 Wb=-pq.top().Y9;pq.pop();p9.Wk Q w:xm[v]U8 mq[w]&&--zb[w]Wl)pq.push({zm(w),-w});Kg p9;}CW U5>yr(Qs){X4 ym(N,1)Y ki=N;W>p9;Yr ki>0 Kh<qi){W>mr;Wg){O ok=Wn Us U8 ym[u]){ok=Zn Yw}if(ok)mr.Wk Vo ys=-1;Q4:mr)if(Uw Wl){ys=v;Yw}if(ys>=0){p9.Zk ys);ym[ys]=0;ki--;D}I ms=mr[0]Q v:mr)if(zm(v)>zm(ms))ms=v;X4 hd(N,0);hd[ms]=1;X kz=zm(ms),zj=1;Wg)zj+=V9+kz*Uw Q g9=0;g9<40;g9++P s=N,t=N+1;ne d(N+2)H q2=0;Wg Ud w=V9-kz*Uw S w>0){d.vl(s,v,w);q2+=w;}Yh w<0)d.vl(v,t,-w)Q u:z2[v]U8 ym[u])d.vl(v,u,1e300)Jt f=d.vm(s,t)S q2-f<=1e-9*zj)Yw X4 zd=d.wy(s),hf(N,0)H sp=0,so=Jv cm=0;Wg&&zd[v]){hf[v]=1;sp+=V9;so+=Uw;cm++Qb!cm||so<=0)Yw X nl=sp/so;if(nl<=kz*(1+Vt))Yw kz=nl;hd=hf;}W>part=vf(hd)Q v:part){p9.Wk;ym[v]=0;ki--;}C ki>0)Q4:vf(ym))p9.Wk;R p9;Q6 wz(Kn>&jy,Xy,Qs){Zh<ll>ue(N*N),mt(N)Q Ka)Vj){ll uf=V 0LL,Uw*js[u]-hc[u]*V9);ue[u*N+v]=uf;mt[v]+=uf;}Xn cn[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Qt:cn U Zq>qi)Yw L xe=mt;L q7=Yt qv,Ua t3(K4/v6-qf*X(xe[v])/B+0.04*Uz/N;}Q3 co=Yt u){Vj)xe[v]-=ue[u*N+v];}Q3 xx=kh(q7,co)S q0(xx))K5"joint",Qu(xx)});}}U5>w0(E Ju>&w,I n,X sign){Xn INF=Z8;Ju>u(n+1,0),v(n+1,0),w1(n+1);W>p(n+1,0),yt(n+1,0);X4 t4(n+1)Q i=1;i<=n;i++){p[0]=i;I j0=0;fill(w1.Z2,w1.Ui,INF);fill(t4.Z2,t4.Ui,0);do{t4[j0]=1;I i0=p[j0],j1=Qj zn=INF;Xn*jz=&w[Zs)(i0-1)*n]Q j=1;j<=n;j++U8!t4[j]Ud kj=sign*jz[j-1]-u[i0]-v[j]S kj<w1[j]){w1[j]=kj;yt[j]=j0;C w1[j]<zn){zn=w1[j];j1=j;}}Yq<=n;j++U8 t4[j]){u[p[j]]+=zn;v[j]-=zn Wd w1[j]-=zn;j0=j1;}Yr p[j0]!=0);do{I j1=yt[j0];p[j0]=p[j1];j0=j1;}Yr j0);Kg p;}CW U5>v8(X&x6 P n=N+1;Xn cp=-1e7;Ju>w(Zs)n*n,cp)X8 a++)T W2<N;b++U!v1(Vw)D J7+b]=t3(Vw;}Xh U X5==0)w[Zs)N*n+v]=Jw(Xw==Wc)w[Zs)v*n+N]=0;}L p=w0(w,n,-1);W>t5(n)Q j=1;j<=n;j++)t5[p[j]-1]=j-1;x6=0;Yy<n;a++)x6+=J7+t5[a]];W>cq(n,-1)Q3 nf=[&](){fill(cq.Z2,cq.Ui,-1)Y c U0 s=0;s<n;s++U8 cq[s]<0 Jp=s;Yr cq[x]<0){cq[x]=c;x=t5[x];}c++;Kg c;}Y ea=nf();Yr ea>1 Ud qg=-Z8 Y ba=-1,bb=-1;Yy<n;a++Ud wa=J7+t5[a]]Q b=a+1;b<n;b++U8 cq[a]!=cq[b]Ud g=J7+t5[b]]+w[Zs)b*n+t5[a]]-wa-w[Zs)b*n+t5[b]]S g>qg){qg=g;ba=a;bb=b;}}}Vq(t5[ba],t5[bb]);ea=nf();}W>w2;T x=t5[N];x!=N;x=t5[x])w2.Zk x)Qf w2;}HX Zt qc{W>p,q2;Zh<ll>PO,PP;ll qt=0,Gi=0,Ei=Qj hb=0,h9=0,qp=Vd;Zy v9(){hb=(W8;qp=(kx+hb>=Vd)?(Vd/(kx+hb)):2.0 Qk xn(Um&perm){p=perm;q2.V5,0);PO.V5+1,0);PP.V5+1,0);x7(0,Wc);qt=K3;ml(p,Gi,Ei);v9()Qk x7(Yu,I c){Yp=a;k<=c K2{q2[Wy]=k;PO[Vy=PO[k]+hc[Wy];PP[Vy=PP[k]+js[Wy];}}X h7()V6 wu(hb)-Qh)qt*q3-0.002*h9 Vo at(Wo)V6(k<0||k>=N)
?-1:Wy;}Jx qx{I xo=0,a=0,b=0,c=0,ux=0,uy=0,j=0;ll dC=0;};Y1 Zy x8(Yd,qx&m P Yv=Xz;I pa=Xq(a-1),x1=Kz],xb=K0-1],y1=K0],yc=Jy],nc=Xq(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wm)+(n2&M)+(n3&M))-Kq&M));Qq W9);ll OA=Vf,PA=Vh,OB=Z4[c+1]Jc[b],PB=Yl[c+1]Jq[b];V7=OB*PA-OA*PB;}Vu qr(Ji=c-b+Ql(cr<=ct){Vx)T y:xm[Y8]P q=Ys[y]S q>=b&&q<=c)G}}Yi{Yp=b;k<=c K2 T x:z2[Y8]P q=Ys[x]S q>=a&&q<b)G}}Yg}Vu ua(Ji=c-b+1;Vx)if(k+ct>hi[Y8])G Yp=b;k<=c;k++U8 k-cr<lo[Y8])G R qr(Xu;}Y1 Zy w3(Yc P*p=Ha+y,Kc+y,p,Yx*x);Vz p,t,Yx*y);}Jf}Y1 Zy ug(Yd,qx&m W6;I U4],a=Xq(p1-1),b=J[p1+1],c=J[p2-1],d=Xq(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wm)+(n2&M)+(n3&M)+(n4&M))-Kq&M)+(o4&M));Qq Xv+(n4 W9+(o4 Xv);ll OM=Z4[p2]Jc[p1+1],PM=Yl[p2]Jq[p1+1];V7=(hc[y]-hc[x])*PM+hc[y]*js[x]+OM*js[x]-hc[x]*js[y]-OM*js[y];}Vu je(Yb W6,U4]Q z:xm[x]P q=Ys[z]S q>p1&&q<=p2)G}T z:z2[y]P q=Ys[z]S q>=p1&&q<p2)G}Yg}Vu kk(Yb W6,U4]S hi[x]<p2||lo[y]>p1)G R je(Xu;}Y1 Zy tl(Yc){Vq(J[X2],J[Xz]);Jf}Y1 I yu(Xy U N<=1)R 1;Zo r=X1;Zj hi32=Wj(r V4,lo32=Wj r;I lim=(lo32<3435973837u)?Z Wc,12):(Wc)Qf 1+Vv(((Zo)hi32*Wj lim)V4;}A Zh<W>>q9;U5>yv,kl;Xm pb F,vg F,qw Wp,j2,w4,pc;Xj z7;Xm ng Wp,eb;A ll cu Wp;Xj cv F,t6 F;Y0 w5(){U7{I l=0,n=0;ll a F;Xh)if(u!=v U tz(Uk||Xw<=Uv)++l;Yh!tz(v,u)&&X5<V0)a[n++]=Uw*js[u]-hc[u]*V9;}sort(a,a+n);ll*p=cu[u];p[l]=0;Ye<n;++k)p[l+Vy=p[l+k]+a[k]Y x=cv[u]=V l,Uv),y=t6[u]=Z l+n,V0);ll j8=*min_element(p+x,p+y+1)Q k=x;k<=y K2 Wy-=j8;}U7 Xh P l=V cv[u],cv[v]-1),r=Z t6[u],t6[v]-1)S l>r){ng[Va=1e5;D}L f=Yt k){R cu[u][k]+cu[v][Vy;};Yr l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yi r=m;}ng[Va=q3*f(l);}}Y0 j9(X t){j2=.72;w4=.55;pc=.48;z7=4;T Ka)Vj)qw[Va=v1(Uk?sv(Uk*t-Uu(Uk-eb*ng[Va:-1e9;T km=0;km<z7;Kp,Y9=qg;Yq<N;++j Ud q=km%2?qw[j]Hc[j]S q>qg)Y9=qg,qg=q;Yh q>Y9)Y9=q;C qg<-10)qg=Jw(Y9<-10)Y9=qg;X&x=km%2?vg[i]:pb[i];x=.55*x+.45*(w4*Y9+(1-w4)*qg);}}}Y0 kn(Yd){T km=0;km<2;Kp;Yq<N;++j U Ys[km%2?i:j]==1+Ys[km%2?j:i]Vi q=km%2?qw[j]Hc[j];qg=V q,qg)Qb qg<-10 Vi&x=km%2?vg[i]:pb[i];x=(x+qg)*.5;}}}Y0 z8(){q9.V5,{})X8++a Uj&jz=q9[a]Q W2<N;++b)if(v1(Vw)jz.Zk b)Y qj=Z 24,I(jz Z1));partial_sort(jz.Z2,jz.Z2+qj,jz.Ui,Yt x,I y){R qw[a][x]-j2*vg[x]>qw[a][y]-j2*vg[y];});jz.Vp(qj);}yv.assign(Zs)N*24,0);kl.V5,0)X8++a){kl[a]=Vv q9[a]Z1;Jl(q9[a].Z2,q9[a].Ui,yv.Z2+Zs)a*24);}}Zt yw{I qm F[16];Zl char yx F[16][16],xg F[16];Zy uh(){Xi)Yq<qj;j++P n=0;Ye<qj;k++U8 qm[i][k]>=0&&qm[i][k]!=qm[Ub)yx[Ub[n++]=k;xg[Ub=n;}}I yy(I i,I j,Zl yz P n=xg[Ub;R n?yx[Ub[(yz*n)>>8]:j Vo qj=0,k2=0;Zy cw(Yd){Vl)qm[Ki][k2]=Xq(Q7);k2=(k2+1)&15;qj=Z qj+1,16);uh();}};A yw qk;Xj zl F,zs F;Xj y2 F,jf F,na;Xj ec,uz;Xm ed,j3;Y0 k3(Jz U N<4)R;Xm ev F,t7 F;Z6+1<N;++i Kw=Ki,b=Xr+1];ev[i]Jd Vg(Vw Y t8=0;Yq<X3;j++)t8+=qk.qm[a][j]==b;y2[a]=t8;ev[i]+=ed*(Ul+40*Xk)*t8/16.;t7[i]=ev[i];}na=0;y2[J.Ws]=0;Yq<N;j++U8 y2[j]<ec)jf[na++]=j;I ee=((Wc)*58)/100;V1(t7,t7+ee,t7+(Wc))H thr=t7[ee]Y q8=0;Vl U Q7==N||ev[i]<thr||i-q8+1>=16||!Y4(16)){Yp=q8;k<=i;++k){zl[Y8]=i-k+1;zs[Y8]=k-q8+1;}q8=Q7;}}}Xj y3 F,jc=0;Xm mu F;Y0 pd(Yd){A pair<X,I>xf F;I n=0;Ye+1<W0 Kw=Y8,b=J[Vy H v Jd Vg(Vw;xf[n++]={v-V v,mu[a])-pc*vg[b],a};}jc=V 1,Z n,N/10));V1(xf,xf+jc-1,xf+n);Z6<jc;++i)y3[i]=xf[i].Y9;}U6 u0(Jz,qx&m,Zl qe=0){Zo r0=X1;Zj b0=Wj(r0 V4,b1=Wj r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)Jp=Vv(((Zo)b1
*Wj N)V4,y;{Ve xb=Ys[y3[((b1 Wq)*Wj jc)Wq]],msk=-Vv((jc!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ve px=J[x];E Zj cs=Z qe?qe:24u,Wj kl[px]);Zo r1=X1 Y u1=Jw(qe Kk&&(r1 V4<1073741824u Wb=qk.qm[px][Y4(X3)Qn y=X0;}Yh!cs||Wj(r1 V4<687194767u)y=Vv(((Zo)Wj r1*Wj N)V4;Yi{Zj k1=1u+Wj(((Zo)Wj r1*cs)V4 Y mv=yv[Zs)px*24+Y4(Vv k1)];y=Ys[mv&0xFFFF];u1=mv Wq;C Wh Zo r2=X1 Y glim=(qe||Wj(r2 V4<2576980378u)?Z 6,N):N;I kw=1+Vv(((Zo)Wj r2*Wj glim)V4;E O lt=x<y;O sd=(r2&1ULL)!=Jw(u1&&((r2>>40)&3ULL))sd=(u1==2)S qe&&((r2>>42)&7ULL)<3ULL P clen=sd?zl[J[y]]:zs[px];kw=clen Vo a1=sd?x+1:Jr,x-kw+1),b1p=sd?y:x+1,c1=sd?Z Wc,y+kw-1):y-1;I b2=sd?Z x,y+kw):V y+1,x-kw+1);Vs=0;X2=lt?a1:y;Un=lt?b1p:b2;Xz=lt?c1:x;x8(Xu;Yg}if(N>=3&&b1<1073741824u P p1=Y4(N),d=1+yu(qu),p2=p1+d;if(p2>=N)G Vs=1;X2=p1;Xz=p2;Un=-1;ug(Xu;Yg}Zj rl=Wj(X1 V4 Y zz=1+(rl>=2362232013u)+(rl>=3435973837u)S rl>=3951369912u)zz=4+Y4(5)Y d=yu(qu),i=Y4(N);E O fw=(X1&1ULL)!=0;Vs=0;X2=fw?i:i-d;Un=fw?i+zz:i;Xz=fw?i+zz+d-1:i+zz-Ql(X2<0||Un<=X2||Xz<Un||Xz>=N)G x8(Xu;Yg}Vu four(Jz,qx&m,J3 y4){Zo r=X1 Y x=Y4(N),y S(r&7)<2&&jc)x=Ys[y3[Y4(jc)]]Y u=J[x]S(r&24)&&kl[u])y=Ys[yv[24*u+Y4(1+Y4(Z 12,kl[u])))]Xt];Yh(r&32)Kk Wb=Vm[Y4(X3)Qn y=X0 Wd y=Y4(N)S Wh Yu=Z x+1,y),c=V x+1,y)Y p=1+Y4(ql),q=1+Y4(ql)S(r&192)Wl)p=zl[J[y]],q=zs[u]S((r>>12)&15)<(Zl)y4)q=p;I b,d;if(r&512){b=a;d=c;a-=p;c-=q Wd b=a+p,d=c+q;if(a<0||b>=c||d>N)Kr;m.j=c;L nh=Vk Jp=Xq(i-1),y=Xq(j-1),v=Xq(i),w=Xq(j)Hd(y,w),t=sr(x,w),z=He);};nh(a,c);nh(b,d);V7=(Z4[d]Jc[b])*(Yl[c]Jq[a])-(Yl[d]Jq[b])*(Z4[c]Jc[a]);Yg}Vu y5(Yb W7;Vx)Q4:xm[Y8]U8 X0>=b&&X0<d)G Yp=c;k<d K2 Q4:z2[Y8]U8 X0>=b&&X0<c)G Yg}Vu t9(Yb W7;Vx)if(k+d-b>hi[Y8])G Yp=c;k<d;k++U8 k+a-c<lo[Y8])Js u2=d-c-(b-a)S u2)Yp=b;k<c;k++U8 k+u2<lo[Y8]||k+u2>hi[Y8])G R y5(Xu;}Y0 tn(Yc W7;I k4 F;L p=Uf;Jl(p+a,p+b,k4);Jl(p+c,p+d,J8)Ur+a+(d-c),p+b,(c-b)*Yx);Jl(k4,J8,p+d-(b-a));Jl(J8,J8+(d-c),p+a);s.x7(a,d-1);}Vu x9(Yb){R Vs==2?t9(Xu:Vs==0?ua(Xu:kk(Xu;}Y1 Zy z4(Yc U Vs==2)tn(Xu;Yh Vs==0)w3(Xu;Yi tl(Xu;Uq}Qr jg(Yb,I fa,Qt=Vd U fa==0)R-Qh)V7*q3;Xn v=tk(s.hb,Xk,Qh)m.ux*0.001)-qf*Qh)V7*q3-Qh)m.uy*2e-6;R(Up+V7>B&&V7>0)?-Z8:v;}Xm pe(Jz,I fa Ud vs=Jv cm U0 it=0;it<4000&&cm<600;it++){Jh,fa)S d<0&&isfinite(d)){vs+=-d;cm++;}Kg cm?(vs/cm)/0.9:1e-6;}A qc xp;Xm xq=-Z8;Y0 qn(Yd U Up>B)R;X f=s.h7(Qg f>xq){xq=f;xp=s;}}Y0 y6(Zw,Xy,Qs){qc pg=s;X T0=pe(s,qu,0),h5=T0,zt=Vd/h5,q8=Zq Zi long it=0;Up>B;it++U(it&255)Wl Ud t=Zq Qz/V 1e-9,qi-q8);h5=T0*pow(1e-4,q4);zt=Vd/h5;}Jh,0)S d<0&&Uz>=wv(d*zt)U1!x9(Xu)D z4(Xu S Up<pg.qt)pg=s;}s=Qu(pg);}Zt qb{A Y5 za=1000000;O xh=Zn I ze=0,qo F={},he F,zr F;alignas(32)Xb ef[528]{},eg[528]{},qw[528]{};Zy cx(Yd){Ye<W0 P&w=zr[Y8];w=Xo w+(he[k]?2:-1),4,20);}xn(s);Ye<W0)qo[Vy=qo[k]+he[k];ze=qo[N];}Xj qs(I v,Wo){R V{0,X5-k,k-Xw})Qk vt(Yd,Wo Wb=Y8;ef[k]=X5-k;eg[k]=k-Xw;qw[k]=zr[v];he[k]=qw[k]*qs(v,k)Qk xn(Yd){Ye<W0)vt(s,k)Vo zi(E qx&m)V6 ze?qo[Uo]-qo[X2]:0;}using h6=Xp __attribute__((__vector_size__(16)));Wt w6>O cy(I jx,I to,I sh,I&q6,w6&xr)E{if(jx>to)Yg I i=jx;A E h6 id={0,1,2,3,4,5,6,7};h6 vs{},ys{}Q3 cz=[](E Xb*p){h6 v;Vz&v,p,Q1 v)Qf v;}Zi;i<=to;i+=8){h6 x=cz(ef+i)-Xp(sh),y=cz(eg+i)+Xp(sh);h6 d=x>y?x:y;d=d>ys?d:ys;if(i+7>to)d&=id<=Xp(to-i);h6 ka=d>Xp(8)S __builtin_memcmp(&ka,&ys,Q1 ka))G vs+=d*cz(qw+i);}q6+=vs[0]+vs[1]+vs[2]+vs[3]+vs[4]+vs[5]+vs[6]+vs[7]Qf!xr(q6);}Wt w6>I zn(Yb,I ph,w6 xr)E{if(xh)R 0;E Yf=Xz;if(Vs==2 P j=m.j,d=c+1,
z=-ph S!cy(a,b-1,d-b,z,xr)||!cy(j,c,a-j,z,xr)||!cy(b,j-1,d-j-b+a,z,xr))R za;R z;C Vs P X6[c],u=qs(x,c),v=qs(y,a)S V Uk>8)R za;R qw[a]*u+qw[c]*v-he[a]-he[c]Vo q6=-ph;if(eg[a]+c-b+1>8||ef[b]+b-a>8)R za S!cy(a,b-1,c-b+1,q6,xr)||!cy(b,c,a-b,q6,xr))R za;R q6 Qk kb(Yb,I q6 U xh)R;Ve c2=ze;ze+=q6;E Yu=X2,c=Xz;if(Vs==1){vt(s,a);vt(s,c)Wd Yp=a;k<=c;++k)vt(s,k)S ze){Yp=c2?a:0;k<=(c2?c:Wc);++k)qo[Vy=qo[k]+he[k]S c2&&q6)Yp=c+2;k<=N K2 qo[k]+=q6;}}};Xm eh;A Xn y7=0.253,ej=1.29,w7=1.16;A Xn drop=2.4;Y0 fb(Yd,I u P i=We,qj=Qj r=1./(Xg)H xf[24],zj=0.002+100.0*Xk;I*jz=yv.data()+24*u;Q4:q9[u]P j=X0,p=Xq(j-1)H ek=sv(Uk*Xk Vg(Uk,lost=sv(p,v)*Xk Vg(p,v)Y dv=V8(v,i+(i<j)),du=V8(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z4[j]Jc[Q7],pm=Yl[j]Jq[Q7];dCv=Uw*pm-V9*om;dCu=om*js[u]-pm*hc[u]Wd{ll om1=Z4[Q7]Jc[j+1],pm1=Yl[Q7]Jq[j+1],om2=Z4[i]Jc[j],pm2=Yl[i]Jq[j];dCv=om1*V9-pm1*Uw;dCu=hc[u]*pm2-js[u]*om2 Jt el=zj*Z 0.5,0.06*dv)+Xo 0.65*X(dCv)K8)H em=zj*Z 0.5,0.06*du)+Xo 0.65*X(dCu)K8)Y mv=((el<=em?2:1)<<16)|v;X mw=p<0?0:lost-pb[p]H q7=ek-eh*ng[Va-pc*mw-(1-pc)*vg[v]*j2-Z el,em)-zj*(0.25*abs(i-j)/N)S p>=0)q7-=j3*zj*(y2[p]/16.0)S v==q9[u].Xc())q7+=.35*zj;X z=ek*r,reg=z-(vg[v]+pb[u])*r,di=abs(Q7-j),ni=r*ng[Va H pu=dCu*(r*q3),pv=dCv*(r*q3)H pj=Xo Z pu+.1*du,pv+.1*dv),-1.,3.)H jt=.29*Z 8.,.2*Z du,dv))-.74*Kj.2*du)-.54*Kj.2*dv)H jh=1.9*z+3.02*reg-1.16*V 0.,reg)-1.18*mw*r-1.37*Kj ni);jh+=jt-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q9[u].Xc());jh-=ej*(p>=0?y2[p]/16.:0.);jh-=w7*(.39*Xo pu,-1.,3.)+.25*Xo pv,-1.,3.)-.24*Xo Z pu,pv),-1.,2.)+.71*pj+.51*Xo pj,0.,2.));q7=(1.-y7)*q7*(r*4.9)+y7*jh-drop*(Q7==j)Y k=qj++;Yr k&&xf[k-1]<q7){xf[k]=xf[k-1];jz[k]=jz[k-1];--k;}xf[k]=q7;jz[k]=mv;}}Xm ko(Yd Ud vs=Jk;Vj)vs+=abs(X(Uw)*Yl[N]-X(V9)*Z4[N])*q3;R Xo 0.003*N/(vs+0.1),0.45,4.0);}Xj u3 F[32],fc[25][32];A Zj qa Wp;Y0 fd(I u,Zl sh P cs=Z sh,(Zl)kl[u]);Z6<32;++i P h=fc[cs][i];u3[u][i]=cs?yv[u*24+h]:u;}}Y0 fe(Zl sh){Z6<=N;i++)qa[i][N]=qa[N][i]=0;Yp=1;k<=24;++k Ud en=0,g=Jv j U0 i=1;i<=k;++i)g+=Vd/i;Z6<k;++i){en+=g/k;g-=Vd/(Q7);Yr j<32&&(j+.5)<32*en)fc[k][j++]=i;}}T Ka){fd(u,sh)Wz)qa[Va=(sr(Uk&Xl+((sr(Uk Xv<<19);}}Xj ff=2,GAP=6,fg=3;Vu eo(Jz,qx&m){Zo r=X1 Y u=Ut Zo(Zj(r))*N)V4 S I(r>>Ke(r Wq Xt)*na)Wq];Yh(r&3)Wl&&jc)u=y3[((r Wq Xt)*jc)Wq]Y id=0,x=We,e=u3[u][(r>>35)&31]Y v=e Xt;if(Ut r>>47)&7)<ff Kk){id=((r>>56)*X3)>>8;v=Vm[id]S v<0||Xq(x+1)==v){id=qk.yy(u,id,(r>>4)&255);v=Vm[id Qn}e=v Vo y=X0 S Wh O zb=x<y;O zd=((e Wq)&&((r>>40)&3))?O(e Xv:O(r>>42&1)Y kw=1+Ut(r>>50 Xt)*GAP)>>14)S Ut r>>43)&7)<fg)kw=zd?zl[v]:zs[u];{if(zd?(x+I(zb)<X5-8||x+I(zb)>Xw+8):(y-I(zb)<Uv-8||y-I(zb)>V0+8))G C!(e Wq)&&ff>I(r>>47&7)Kk P nj=id;kw=Ql(zd){Yr y+kw<N&&qk.qm[J[y+kw-1]][nj]==J[y+kw])++kw Wd{Yr x>=kw&&qk.qm[J[x-kw]][nj]==J[x+1-kw])++kw;}}I z=zd?y+kw:x+1-kw;Yu=X2=zb?Z x+1,Jr,z)):y;I b=Un=zb?(zd?y:x+1):Z x,V y+1,z))Y c=zb?V y,Kx,z)):x+1;Xz=c-1;I i=a?Kz-J4,j=K0-1],k=Jy-1],hd=Kz],he=K0],hf=c==N?N:Jy];Zj g=qa[i][he]+qa[j][hf]+qa[k][hd],h=qa[i][hd]+qa[j][he]+qa[k][hf];m.ux=I(g&Yz-I(h&Yz;m.uy=I(g W4(h>>19);V7=(Z4[c]Jc[b])*(Vh)-(Yl[c]Jq[b])*(Vf);Yg}Xj vu F[6],xc F,dj;Xm ep,ju;A Xb pk Wp;Y1 I pl(Yd,Yu,I c V3=Kz-1],v=Jy-1],X6[c]Qf pk[u][y]+pk[v][x]-pk[u][x]-pk[v][y];}Y0 y8(Yd,I u Kw=We+1,n=0,k[6]S a<N)T z=0;z<kl[u];z++P b=Ys[yv[24*u+z]Xt]Y d=abs(b-a)S!b||d<2 Xd v=K0-1],X6[b]Y hd=V8(x,b)+V8(y,a)Y B=V8(u,b-1)+V8(v,a-1)Y g=pl(s,Vw-I(ep*28000
*Qh(d)/N+.16*Z 9,Z hd,B)))Qg n>=6&&g<=k[5]Xd t=Z n,5);Yr t&&k Kl<g)k[t]=k Kl,vu[u][t]=vu[u]Kl,--t;k[t]=g;vu[u][t]=y;n=Z 6,n+1);}xc[u]=n;}Vu er(Qo,J3 y4 V3=X9(N),x=We+1 S!xc[u]||x>=N)Js y=Ys[vu[u][X9(1+X9(xc[u]))]]S x>y)Vq(x,y)S!x||x+1>=y)G Yu=0,b=0,c=0,d=Qj qg=-1e99;Yq<dj;j++){Zo w=U9 Y i=1+Ut(w V4*ql)V4 Y k=(w&15)<(Zl)y4?i:1+Ut(w>>8 Xt)*ql)Wq)Y hd=x-(w&16?i:0),hf=y-(w&16?k:0),B=hd+i,he=hf+k S!hd||hd<0||B>=hf||he>=N Xd f=w&16?pl(s,hd,hf):pl(s,B,he);ll qt=(Z4[he]Jc[B])*(Yl[hf]Jq[hd])-(Yl[he]Jq[B])*(Z4[hf]Jc[hd])H q=f-qt*ju;if(q>qg)qg=q,a=hd,b=B,c=hf,d=he,V7=qt;C!a)Kr;m.j=c;L vl=Vk Jp=Qm,y=J[j-1],v=Ki,w=J[j]Hd(y,w),t=sr(x,w),z=He);};vl(a,c);vl(b,d);Yg}Xm ui[4096];Xj fh,fi;Vu fan(Qo,Xs es,X&xy){Zo a=U9,b=U9 Y u=Ut Zo(Zj(a))*N)V4 S I(a>>Ke(a Wq Xt)*na)Wq];Yh!(a&3)&&jc)u=y3[((a Wq Xt)*jc)Wq]Y i=We+1,e=u3[u][a>>35&31],v=e Xt;if(I(a>>46&7)<ff Kk){v=Vm[(a>>56)*X3>>8 Qn e=v Vo j=X0 S i==j||i-1==j)G O zd=e Wq&&(a>>40&3)?O(e Xv:O(a>>42&1)S zd?V8(v,i-(i>j))>8:V8(u,j-(i<=j))>8)Js x=i==N?N:Ki,y=!j?N:J[j-1];ll q=Z4[j]Jc[i],p=Yl[j]Jq[i]H r9=q3*qf*p,h1=q3*qf*q;I kw=I(a>>43&7)<fg?(zd?zl[v]:zs[u]):1+Ut(a>>50)*fi)>>14)Y mn=i<j?(zd?j+1:0):j+1,mx=i<j?(zd?N:i-1):i-Ql(mn>mx)G Wo=zd?Z mx,j+kw):V mn,i-kw);Zj l=qa[Va,h=qa[u][x]+qa[y][v];Xn zj=Xk*Ul;X th=1/zt,qg=Jv fj=-1;J5<fh;t++P w=k+(zd?t:-t)S w>mx||w<mn)w=zd?mn+t-1:mx-t+Ql(w<mn||w>mx)Yw I o=w?J[w-J4,d=w<N?J[w]:N;Zj ge=l+qa[y][d]+qa[o][x],ph=h+qa[o][d]Y dg=I(ge&Yz-I(ph&Yz,dr=I(ge W4(ph>>19)H xs=ui[b&4095]*th;X z=es+dg*zj-dr*2e-6-(Z4[w]Jc Qc*r9+(Yl[w]Jq Qc*h1+xs;if(z>qg){qg=z;xy=xs;fj=w;m.ux=dg;m.uy=dr;Yw}b>>=12;C fj<0)G k=fj;X2=Z{i,j,k});Xz=V{i,j,k})-1;Un=i+j+k-X2-Xz-1;V7=(Z4[k]Jc Qc*p-(Yl[k]Jq Qc*q;Yg}Xj y9,u4;U6 lift(Yc,qb&w,X xs,Qt,X qd,RNG&r P Yv=Uo;O qy=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)G Zo et[8]={}Q3&jz=qy?vr:v0;L vl=Yt v Uj*p=&jz[vz*v]Q z=0;z<vz;z++)et[z]|=p[z];}Y l=qy?b:a,h=qy?c:b;Yp=qy?a:b;k<(qy?b:c)K2 vl(Y8)Y p F,t F,n=0,f=0;O fk=u4&&X9(16)<u4;I kc=-1;T d=0;d<h-l;d++P k=qy?l+d:h-d-1,x=Y8;O fl=et[x>>6]>>(x&63)&1 S!fl&&fk&&k==kc){fl=Wn vl(x)Qb fl U n>=y9)G t[n++]=x;if(fk&&((qy?zl[x]:zs[x])>1))kc=k+(qy?1:-1)Wd p[a+f++]=x;C!n||!f)G if(qy){Jl(Qw+a,Qw+b,p+a+f);Jl(t,t+n,p+c-n)Wd{Q2(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Jl(Qw+b,Qw+c,p+a+n)Vo dg=0,de=0,zn=-w.zi(m),u=Xq(a-1),v=u;ll po=Z4[a],dc U0 i=a;i<=c;i++Jp=i==c?Xq(c):p[i],y=Xq(i);Zj j=sr(u,x),k=sr(v,y);dg+=I(j&Xl-I(k&Xl;de+=I(j Xv-I(k Xv;u=x;v=y;if(i==c)Yw I d=V8(x,i)S d>8)G zn+=d*w.zr[x];dc+=(po-Z4[Ys[x]])*js[x];po+=hc[x]Qb Up+dc>B||dg*Ue-de*2e-6-qf*dc*q3+xs<=qd*zn)G Jl(p+a,p+c,Qw+a);s.x7(a,c-1);Up+=dc;s.Gi+=dg;s.Ei+=de;s.v9();w.kb(s,m,zn);Yg}Xm uj[65536],nk,uk;Xj eu,np;U6 fm(Qo,Xs qd,X&xy Kw=(jc&&X9(4)Wl)?(Ys[y3[X9(jc)]]+1)%N:X9(N)Y zz=Kx-a,X9(16)<np?zl[Kz]]:1+X9(eu))Y b=a+zz,X6[b-1],b9=0,db=N-zz;T i=a;i<b;i++V3=Ki;b9=V b9,Uv-i+a);db=Z db,V0-i+a)Q v:z2[u]U8 X0<a)b9=V b9,X0+1)Q Vn if(X0>=b)db=Z db,X0-zz)Qb b9>db)Js l=Xq(a-1),h=Xq(b)Q3 q7=Vk){Zj z=sr(i,j)Qf I(z&Xl*Xk*Ul-I(z Xv*2.e-6;}H j2=J0*(Vh),nq=J0*(Vf)H c0=q7(l,x)+q7(y,h)-q7(l,h)-j2*Z4[a]+nq*Yl[a];Zl zq=U9 Xt;X h5=nk/zt,ss=Jv q2=J2 qg=c0+h5*uk*uj[U9 Xt]-Z 2.e-3,qd*8)Q k=b9;k<=db+zz;k++U(k>=a&&k<=b)||(k<a?k:k-zz)<b9||(k<a?k:k-zz)>db Xd i=Xq(k-1),j=Xq(k)H z=q7(i,x)+q7(y,j)-q7(i,j)-j2*Z4[k]+nq*Yl[k]H nx=uj[(zq+k)Xt]*h5;if(z+nx>qg)qg=z+nx,q2=k,ss=nx;C q2<0)G X2=Z a,q2);Xz=V b,q2)-1;Un=q2<a?a:b;x8(Xu;xy=V 0.,
ss);Yg}Xj c3,fn F[12],nr F;Y0 zv(){Xh P n=Qj jd[12]Q Zx{if(qw[Va<-1e6 Vi x=qw[Va-j2*pb[u]Y t=Z 11,n)S n==12&&x<=jd[11])D Yr t&&x>jd Kl)jd[t]=jd Kl,fn[v][t]=fn[v]Kl,t--;jd[t]=x;fn[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xj w8;Xm k5,k6,wb;Xm my,fo,fp,xz;A array<ll,3>fr[24];Xj z5;Xj c4,pn;Xm mz;Xj dk Wp;Xj nt,ft;Y1 Zy w9(Ux,E qx&m,I q6 U w.xh){z4(Xu;R Vo*p=Ha+y,Kc+y,p,Yx*x);Vz p,t,Yx*y)Vo c2=w.ze;w.ze+=q6;I q8=c2?Wu[X2]:0;ll o=Z4[X2],r=Yl[X2]Q k=X2;k<=Xz;k++Wb=Y8;L&z=ty[v];X0=k;Z4[Vy=o+=z.o;Yl[Vy=r+=z.p;I l=w.ef[k]=z.e-k,h=w.eg[k]=k-z.l,b=w.qw[k]=w.zr[v];w.he[k]=b*Jr,V l,h));Wu[Vy=q8+=w.he[k]Qb w.ze U!c2)fill(Wu+1,Wu+X2+1,0)S!c2)fill(Wu+Xz+2,Wu+N+1,q8);Yh q6)Yp=Xz+2;k<=N K2 Wu[k]+=q6;}Uq}Zt ul{I zw F[16],k2=0;O jf=Zn Zy ja(){U7 Xx(zw[u],16,-1)Q Zx J5<X3;t++Wb=Vm[t]S v>=0)zw[v][t]=u;}}Zt c5{I i,j,k;}Y ew(Yd,I g,c5*vn,I tv U!jf||X3<4)R 0;Ve u=Q9,v=J[g]Y m=0,l=0,r=0,ph[4],p9[4],t=k2;L c6=Vk,Wo U i<j?(k<i||k>j):(k>j&&k<i))vn[m++]={i,j,k};}S++k2>=X3)k2=0;L vl=Vk,I t Kw=Qm,b=J[j]Y h=i-1,k=j+1;h=Jr,i-zs[a]),k=Kx,j+zl[b]);c6(i,j,k);c6(i,j,h);};Y5 dl=2;T z=0;z<X3;z++){t=(t+1==X3?0:t+1)Y a=zw[v][t],b=Vm[t]S a==u||b==v Xd i=a==-1?-1:Ys[a]+1,j=b==-1?-1:Ys[b]S i==-1&&j==-1)D O p=l<dl&&a!=-1&&i!=g+1,q=r<dl&&b!=-1&&j+1!=g;T x=0;x<l;x++U8 ph[x]==a)p=Zn T x=0;x<r;x++U8 p9[x]==b)q=false S(p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)c6(g,j,i)S p){ph[l++]=a;vl(i,g,t)Qb q){p9[r++]=b;vl(g,j,t)Qb l>=dl&&r>=dl)Yw}R m;}}z6;Zt Tide{I at=2048,ex[32768]Y ja(ll c,ll g,ll e)E{Zo t=c*Jb+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;R t>>49;}O nu(Yb,X kp)V6 at-ex[ja(Up+V7,s.Gi+m.ux,s.Ei+m.uy)]<=32 Qk kd(Yd){ex[ja(Up,s.Gi,s.Ei)]=++at;}}wc;Xj nw[24][3],um[24][3];Zt Relief{X zk=0,fu=0,zy,ji,vh,j8=0;float jj Wp;Zy xn(){zk=0 Qk kb(Yd,X q4){zy=Ue;ji=Xg H xe F;L fv=Yt u,I v){Zl e=qa[Va;R pb[u]+vg[v]-(e&Yz*zy+(e X7;};Ye<Wc K2 xe[k]=fv(Y8,J[Vy)Y x=Wc-V 1,N/32);V1(xe,xe+x,xe+Wc)H h=xe[x]+.035*ji S!j8)j8=h;Yi j8+=.22*(h-j8);fu=V.03*ji,j8);zk=.855;zk*=Xo.958-q4,0.,.16)*6.25;vh=.70*ji;U7 Xh)jj[Va=float(zk*Xo fv(Uk-fu,0.,vh));}Z3 X m0(I x,I y,I z,I hd,I B,I hf)V6 jj[x][B]+jj[y][hf]+jj[z][hd]-jj[x][hd]-jj[y][B]-jj[z][hf];}Z3 X vl(Yb)E{if(!zk||Vs)R 0.;Yf=Xz;R m0(a?Kz-J4,K0-1],Jy],Kz],K0],c+1<N?Jy+J4);}}jk;Zt ny{Zt Way{Xp a,b;I dm;Jx Ring{Way yt[2];};Ring mem Wp;Zt m1{Xp i,j,x,y;};m1 kd(Yb,I g P l=X2,c=Un,h=Uo;I zi=g==l?h:g==c?l:c,un=g==l?c:g==c?h:l;Yu=Q9,b=J[g],x=Xq(zi-1),y=Xq(un)Qf{(Xp)a,(Xp)b,(Xp)x,(Xp)y}Qk fx(m1 u U xw)Vq(u.i,u.j),Vq(u.x,u.y)Q3&h=mem[u.i][u.j]Y n=2;Wo=0;Yr k<n-1&&(h.yt[k].a!=u.x||h.yt[k].b!=u.y))k++Zi;k;k--)h.yt[k]=h.yt[k-1];h.yt[0]={u.x,u.y,wc.at}Vo dn(Yd,I g,ul::c5*tv,I tc Kw=Q9,b=J[g]Q3&h=xw?mem[b][a]:mem[a][b]Y n=2;Q4=0;v<n;v++Uj q=h.yt[v]S!q.dm)Yw I x=q.a,y=q.b;if(xw)Vq(x,y)Y i=x<0?0:Ys[x]+1,j=y<0?N:Ys[y]S i==g||j==g)D L vl=Yt p,I q,Wo U p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)R;if(p<q?(p<k&&k<q):(k<=q||k>=p))R;if(k==q||k==p)R;tv[tc++]={p,q,k};}S j<N)vl(g,j,i);Yh i>0)vl(i,g,j);Kg tc;}}pr;Zt Memo{Zt Cell{Zl xf;I dm;float ma;}ey[65536];Zl tp(Yb){Zl x=J[X2]*509+J[Un],y=J[Xz]*509+J[Un-1];Zl z=(Xq(X2-1)+1)*509+Xq(Uo)+1;R x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}ez;U6 vv;A Y5 e0=5;U6 k7(Ux,E qx&m,X ma,Qt,X qd,I z7 U z7==z5)vv=Zn Zl ja=ez.tp(Xu;L&fy=ez.ey[ja Wq];float c7=ma;if(fy.dm&&fy.xf==ja&&wc.at-fy.dm<4800&&ma<=fy.ma+.024*xz)Js ph=w.zi(m);fr[z7]={Up,s.Gi,s.Ei}Q3 no=[]Vv
{G}Y v=K6,m,ph,no)S v==w.za)G w9(s,w,m,v);ma-=v*qd;I c8[3]={X2,X2+Uo-Un,Uo}Y g=J2 tq=1e5;L m2=Yt k U k<=0||k>=N)R;I x=J[k-1],y=Y8 Qx]H z=(e&Yz*Ue-.002*((e>>19)*Ul)-pb[x]-vg[y]S z<tq)g=k,tq=z;}Q t=0;t<3;t++P k=c8[t];m2(k);nw[z7][t]=Xq(k-1);um[z7][t]=Xq(k);}Yp=z7+1;k<=z5 K2 Yq<3;j++Jp=nw[k][j]S x>=0&&Xq(Ys[x]+1)==um[k][j])m2(Ys[x]+1)Qb g>0 V3=Q9,v=J[g]Y vh=Z kl[u],ft)Y n=Z c3,nr[v])H qg=z7?-k6:0.,mb=Qj ps=z7?-k6-fo*xz:0.;X m3=z7?fp*xz:0.;qx wd,pt;I e1=N,e2=N;E O u5=z7&&!vv;X Y9=qg,k8=0.;I x0=vh+n;I c9=x0?nt:Jv z0=0,zz=1;I a0=Q9,b0=J[g];Zj ph=qa[a0][b0];ul::c5 xg[64]Y tc=z6.ew(s,g,xg,e0);tc=pr.dn(s,g,xg,tc)Q t=-tc;t<c9;t+=t<0?1:2 P z=vh==n?(z0>>1)+((z0&1)?vh:0):z0;I i=g,j=g;if(z<vh)j=Ys[yv[u*24+z]Xt];Yi i=Ys[fn[v][z-vh]]+1;I kw=zz S++z0==x0)z0=0,++zz;if(t<0)i=xg[~t].i,j=xg[~t].j,z0=0,zz=Ql(i==j||i==j+1)D Yu=Z i,j),b=V i,j)Y xi=i==g?a0:Qm,yi=i==g?b0:i==N?N:Ki,xj=j==g?a0:j?J[j-J4,yj=j==g?b0:J[j];Zj one=qa[xi][yj],two=ph+(i==g?qa[xj][yj]:qa[xi][yi]);ll po=Z4[i],pp=Yl[i],O2=Z4[j]-po,P2=Yl[j]-pp;I k0=i>j?V a+1,b-kw):Jr,a-kw),k1=i>j?Z b-1,a+kw):Kx,b+kw)Q zd=0;zd<(t<0?1:2);zd++P k=t<0?xg[~t].k:zd?k1:k0;if(k==a||k==b)D qx h;I h8=h.a=Z a,k),he=V b,k),hf=h.b=a+b+k-h8-he;h.c=he-Ql(h8==X2&&he-1==Xz&&hf==c8[1]U1!w.xh&&(w.eg[h8]+he-hf>8||w.ef[hf]+hf-h8>8)Xd xk=k?J[k-J4,yk=k<N?Y8:N;Zj hd=one+qa[xj][yk]+qa[xk][yi],r8=two+qa[xk][yk];h.ux=I(hd&Yz-I(r8&Yz;h.uy=I(hd W4(r8>>19);h.dC=(Z4[k]-po)*P2-(Yl[k]-pp)*O2;X ym=ma+h.ux*Ue-.000002*h.uy-h.dC*J0;I d=w.zi(h)H nz=Jw(jk.zk U ym+qd*d+.72*xz<=ps)D ym+=nz=jk.m0(xi,xj,xk,yi,yj,yk)Qb ym+qd*d<=ps Xd p=K6,h,d,Yt z){R ym<=qd*z+ps;}Qg p==w.za||ym<=qd*p+ps Vi vi=ma+jg(s,h,1,qf)+nz;X kp=vi-qd*p;if(kp<=ps)D array<ll,3>xf{Up+h.dC,s.Gi+h.ux,s.Ei+h.uy}Y ix=z7;Yr ix<=z5&&fr[ix]!=xf)ix++S ix<=z5 U1 kp>0 U wc.nu(s,h,kp)||!qr(s,h))D pr.fx(pr.kd(s,h,g));w9(s,w,h,p);Yg}{L ga=Yt x,I y U x==N||y==N)R 0.;X q=Ko Qx]Qf q-(e&Yz*Ue+.002*((e>>19)*Ul);}H tv=V{ga(xi,yj),ga(xj,yk),ga(xk,yi)});kp+=Z m3,my*tv)S kp<=(u5?Y9:qg)Xd x=J[h8],y=J[he-1]S c4-dk[x][y]<pn)kp-=mz*xz;if(kp<=(u5?Y9:qg)||!qr(s,h)U1 kp>qg U u5)pt=wd,Y9=qg,k8=mb;qg=kp;wd=h;mb=vi;e1=x;e2=y;}Yh h.a!=wd.a||h.b!=wd.b||h.c!=wd.c){pt=h;Y9=kp;k8=vi;}ps=V ps,(u5?Y9:qg)-m3);}}C wd.b){ny::m1 yt=pr.kd(s,wd,g)S k7(s,w,wd,mb,Kt;Yg}dk[e1][e2]=c4;if(pt.b&&!vv){vv=Wn ny::m1 yt=pr.kd(s,pt,g)S k7(s,w,pt,k8,Kt;Yg}}}}qx dq;dq.a=X2;dq.c=Xz;dq.b=c8[1];dq.dC=-V7;dq.ux=-m.ux;dq.uy=-m.uy;w9(s,w,dq,-v);fy={ja,wc.at,c7};G}Zt fz{I v7=0,n F,qv F;Zy kb(Yd){++v7 Ug V3=Y8,v=Xq(k+1)S n[u]&&qv[u]==v)n[u]++;Yi n[u]=1,qv[u]=v;}}X zk Ym V6 n[a]&&qv[a]==b?Kj X(n[a])/V v7,1)):0.;}}xl;Zt m4{using tw=Zo;A Y5 M=3841,h4=8192,K=12288,h3=4096;Zt Arc{Xp v,kc;Jx n5{I k9,qm;X e3;Jx Set{tw xf;I f2;ll xt;tw sig;Jx Map{Set jb[M+1]Y qj=Jv jz[h4]={};Xb V2[4][h3],qm[4][M+1];Zy xn(){qj=0;memset(jz,0,Q1(jz));memset(V2,0,Q1 V2)Vo k2(tw x){Zl g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yr jz[g]&&jb[jz[g]].xf!=x)g=(g+1)&(h4-1)Qf g Vo vl(tw x,tw sig=0 P&i=jz[k2(x)]S!i){i=++qj;jb[i]={x,-1,0,sig}Q W2<4;b++Uj&w=V2[b][(sig>>(b*12))&(h3-1)];qm[b][i]=w;w=i;}Kg i;}}f3[2];n5 e4[2][K];Arc f4 F[K];Xb p[M]F;tw xf[512],j6[M],tag F,vj[M]Y n=Jv Jm=3840;X q8=0.283,qm=q8;m4(){RNG r(93979)Q z=0;z<512;z++){xf[z]=(U9&~511ull)|z;if(z<505)tag[z]=U9&~(tw(h3-1)<<((z&3)*12));}}Zy cw(Yd,X q4 U q4<qm||n>=Jm||n>=M-1)R;Vr(Uf,N,p[n++]);qm+=(.985-q8)/Jm Qk uo(Zw,X ka,I xu=0,Qt=1.){Vr(Uf,N,p[n])Y
r=n+1-xu;Xx(j6,r,0);Xx(vj,r,0);Map*x=f3,*y=f3+1;n5*u=e4[0],*v=e4[1];x->xn();x->jb[x->vl(0)].f2=0;u[0]={N,-1,0}H zy=Xk*Ul;X qg=Vt;I end=-1,ds=J2 xy=0;L w=[&]Ym{Zj h=qa[a][b]Qf(h&Yz*zy-(h X7;}Y by[M]Ug U!(k&3)Kh>ka)Yw y->xn()Q j=0;j<r;j++Wb=p[j+xu][k];j6[j]^=xf[v];vj[j]^=tag[v];by[j]=y->vl(j6[j],vj[j])Vo q=Jv nj=Y8,j3=k?J[k-J4;xy+=w(j3,nj)Jc[k]*js[nj]*q3*qf;T h=1;h<=x->qj;h++){Set&jx=x->jb[h]S jx.f2<0)D T W2<4;b++)T t=y->V2[b][(jx.sig>>(12*b))&(h3-1)];t;t=y->qm[b][t]){tw q6=jx.xf^y->jb[t].xf;I z=q6&511 S(z&3)!=b||z>=N||q6!=xf[z]||lo[z]>k||hi[z]<k Vi vi=-1e30;I arg U0 i=jx.f2;i>=0;i=u[i].qm Ud f=u[i].e3+w(u[i].k9,z)S f>vi)vi=f,arg=i;}vi-=jx.xt*js[z]*q3*qf;Set&to=y->jb[t];to.xt=jx.xt+hc[z]S q>=K)D f4[k][q]={(Xp)z,(Xp)arg};v[q]={z,to.f2,vi};to.f2=q;if(t==by[r-1]P qv=k+1<N?J[Vy:N;X f=vi-xy+w(z,qv)-w(nj,qv)S f>qg)qg=f,end=k,ds=q;}++q;}C!q)Yw Vq(Uk;Vq(x,y)Qb end<0)R;L u6=J;Yp=end;k>=0;k--Uj a=f4[k][ds];ds=a.kc;u6[k]=a.v;C q0(u6)&&ww(u6)>s.h7()+Vt U zp(u6)<=B)s.xn(u6),Vc Yh qf<2.5 Kh<ka)uo(s,ka,xu,qf==1.?1.5:2.5);}}};A m4 we;Zt Flow{Zo m5 F[8]={};Xb kc F={},pj F={}Y m6=Qj w9=1.,nov=1.,wf=1.,wg=-1.;Zy u7(Yd,X qz P dif=0,vl=0,e5=0 Ug V3=Y8,v=k==Wc?N:J[Vy;Zo&jz=m5[u][v/64],h=Uc(v&63);dif+=v!=kc[u];vl+=!(jz&h);jz|=h;e5+=Z 12,abs(pj[u]-k));pj[u]=k;kc[u]=v;C++m6==1)R;X z=dif+.03*N;w9+=.2*Qh(dif)/N-w9);nov+=.2*(vl/z-nov)H f5=Xo e5/(9.*z)-(1.23-.46*qz),-.55,.55);wf=exp(0.5625*f5)H gb=nov;if(wg<0&&qz<k5&&qz>=.18&&gb<0.07){wg=qz;k5=qz;}}}vm;Zt f6{I mc=1,gc=12,e6=5;I e7=2048,y4=5;X f7=.35,q8=.28;Zt f8{ll qt;X xf;I nd,kp,fv,q6;Jx List{f8 a[16]Y n,gd;Zy put(f8 q P j=n++;Yr j&&a[j-1].xf<q.xf)a[j]=a[j-1],--j;a[j]=q;}Jx dt{qx m;I mid=0,q6=Qj q7=0,xf=0;};Xm gf(X amp,Zl yz,I u,Ua amp*uj[((yz^Zl(u*509+v))*0x9e3779b9u)Wq];}O gg(Yd,E qb&w,I h,Qt,X qd,X xs,X dw,Zl yz,dt&u6){List zb[41],qy[41]Y m7[2]={};Xn zy=Xk*Ul;E O n6=kx+s.hb>=1.;Ve f=J[h-1],t=J[h];Zl j8=qa[f][t]Q zd=0;zd<2;zd++P n=zd?N-h:h;L gh=zd?qy:zb;T j4=0;j4<=Z n-1,gc);j4++P i=zd?h+j4:h-j4;I u=zd?Ki:Qm S V8(u,h-1+zd)>8||(!j4&&mc==2))D L&q=gh[m7[zd]];q.n=0;q.gd=u S!j4)q.put({0,0,h,0,0,0});Yi T zz=1;zz<=Z n-j4,e6);zz++P c=zd?i+zz:i-zz;qx m;X2=zd?h:c;Un=i;Xz=(zd?c:h)-1 S!qr(Xu)Yw I q6=K6,m,w.zi(m),[]Vv{G}Qg q6==w.za Xd p=c?Jy-J4,d=c<N?Jy]:N;Zl ph=qa[p][d]+qa[Qm][Ki];Zl jh=zd?qa[p][t]+qa[Qm][d]:qa[p][Ki]+qa[f][d]Y g=I(jh&Yz-I(ph&Yz,r=I(jh W4(ph>>19);ll n7=(Z4[Uo]Jc Qc*(Yl[i]Jq[X2])-(Yl[Uo]Jq Qc*(Z4[i]Jc[X2]);q.put({n7,g*zy-r*.000002-n7*J0-q6*qd,c,g,r,q6})Qb q.n)++m7[zd];}}Yy<m7[0];a++)T W2<m7[1];b++Uj&x=zb[a]Q3&y=qy[b]Y u=x.gd,v=y.gd S(u==f&&v==t)||(mc==3&&u!=f&&v!=t))D Zl e=qa[Va Y g=I(e&Yz-I(j8&Yz,r=I(e W4(j8>>19)H va=g*zy-r*.000002+xs;X wh=gf(dw,yz,Uk H pw=Qe;Z6<x.n;i++Uj&l=x.a[i]S n6&&l.xf+y.a[0].xf<pw)Yw Yq<y.n;j++Uj&z=y.a[j]S n6&&l.xf+z.xf<pw)Yw qx m;X2=l.nd;Xz=z.nd-1;Un=We+1;m.j=X0;m.ux=g+l.kp+z.kp;m.uy=r+l.fv+z.fv;V7=l.qt+z.qt;I q6=l.q6+z.q6;X d=W3,1,qf)-qd*q6;if(d+xs<=0 Vi ze=d+xs+wh;if(ze>u6.xf)u6={m,h,q6,d,ze},pw=Qe;}}Kg u6.mid!=0;}Y0 m8(Ux,E dt&u6 Uj&m=u6.m;I h=u6.mid;L b=Qw S Un<h)rotate(b+X2,b+Un,b+h)S m.j>h)rotate(b+h,b+m.j,b+Uo);Jf Uq w.kb(s,m,u6.q6);}O e8(Ux,RNG&r,Xs qd P h=1+X9(Wc)S jc&&X9(8)<y4)h=Z Wc,Ys[y3[X9(jc)]]+1);dt a;Zl yz=U9 S!gg(s,w,h,Wv,ui[yz&4095]/zt,f7/zt,yz,a))G m8(s,w,a)Qd};Y0 j5(Yd){Yy<N;++a){mu[a]=-1e9;T c:q9[a])mu[a]=V mu[a],sv(a,c)*Xk Vg(a,c)-pc*vg[c]);}}Y0 gi(Ux,Zl qe){xw
=!xw;Vq(hc,js);Vq(z2,xm);Vq(v0,vr);Q2(yp.Z2,yp.Ui);Xi P l=lo[i];lo[i]=Wc-hi[i];hi[i]=Wc-l;ty[i]={I(hc Qc,Qi};Vq(pb[i],vg Qc;xc[i]=0;Yq<i;j++){Vq(SR[i*N+j],SR[j*N+i]);Vq(pk[Ub,pk[j]Qc;Vq(ng[Ub,ng[j]Qc;Vq(qw[Ub,qw[j]Qc;Vq(dk[Ub,dk[j]Qc;}}J5<X3;t++Kw F;Xx(a,N,-1)Q Zx{I v=Vm[t]S v>=0)a[v]=u;}U7 Vm[t]=a[u];}qk.uh()Q3 e9=[&](qc&x){Q2(x.p.Z2,x.p.Ui);x.x7(0,Wc);};Vq(zl,zs)S xl.v7){fz t7{};t7.v7=xl.v7;Xx(t7.qv,N,-1)X8 a++P b=xl.qv[a]S b>=0)t7.qv[b]=a,t7.n[b]=xl.n[a];}xl=t7;C vm.m6 P ph F;Xx(ph,N,N)X8 a++){ph[vm.kc[a]]=a;vm.pj[a]=Wc-vm.pj[a];}Vr(ph,N,vm.kc)X8 a++){vm.m5[a][N/64]&=~(Uc(N%64))Q W2<a;b++Uj&x=vm.m5[a][b/64]Q3&y=vm.m5[b][a/64]S((x>>(b%64))^(y>>(a%64)))&1)x^=Uc(b%64),y^=Uc(a%64);}}}e9(s);e9(xp);w.xn(s)Ug)Wu[Vy=Wu[k]+w.he[k];Z6<K1;i++)Q2(we.p[i],we.p[i]+N)Y n8 F,n9 F;U7{Yu=Uv,b=V0 Q v:z2[u])a=V a,X0+1)Q Vn b=Z b,X0-1);n8[u]=a;n9[u]=b;}Xn m0=.47,dis=.65,qt=.72;U7 Xh)if(qw[Va>-100. P i=We,j=X0;L m9=Yt a,Wo,I d P q2=k-(d<k)H gj=X((Z4[k]Jc[d])*js[a]-(Yl[k]Jq[d])*hc[a])*q3;I kw=Jr,V n8[a]-q2,q2-n9[a]))Qf qt*Xo gj,-.4*xz,2.*xz)+dis*xz*Kj.24*kw);}H ni=Z m9(u,j,i),m9(v,Q7,j));qw[Va=sv(Uk*Xk-Uu(Uk-.075*ng[Va-m0*(ni+xz*.55*abs(i-j)/N);}kn(Hf);j5(s);pd(s);}A Y5 up=32,ta=5;A Q5 tr=.29,f9=1.3;U6 arch(Ux,RNG&r,Xs qd V3=X9(N)S jc&&X9(3)Wl)u=y3[X9(jc)]Y v=u3[u][X9(32)]Xt;if(X9(3)Wl&&nr[u]){v=u;u=fn[v][X9(Z nr[v],5))]Vo b=We+1,c=X0 S b+2>c)Js l=Z b,1+X9(ta)),q=Kx-c,1+X9(ta)Qg X9(2))l=zs[u]S X9(2))q=zl[v]Y a=b-l,d=c+q;if(a<0||d>N)Js b9=V{b+1,Uv-4,X5-5}),db=Z{c-1,V0+6,Xw+5}Qg db<b9)G ll h8=Vf,r7=Z4[d]Jc[c],r9=Vh,h1=Yl[d]Jq[c]Y X6[d-1],i=a?Kz-J4,j=d==N?N:J[d],f=K0],t=Jy-1];Zl vl=qa[i][f]+qa[t][j]+qa[Va;Zl sub=qa[i][x]+qa[u][f]+qa[t][v]+qa[y][j]H k4=f9/zt;X qg=0;f6::dt u6;T h=b9;h<=db;h++P k=J[h-1],z=J[h];Zl hd=vl+qa[k][x]+qa[y][z],B0=sub+qa[k][z];qx m;Q8=b;m.j=c;Xz=d-1;m.ux=I(hd&Yz-I(B0&Yz;m.uy=I(hd W4(B0>>19);V7=(Z4[h]Jc[b])*r9-(Yl[h]Jq[b])*h8+(Yl[c]Jq[h])*r7-(Z4[c]Jc[h])*h1;X k8=ui[U9&4095]*k4;X gk=m.ux*Xk*Ul-m.uy*2.e-6-V7*J0+k8;if(gk+qd*w.zi(m)<=qg)D qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;L no=[]Vv{G}Y zb=K6,p,w.zi(p),no)S zb==w.za Xd qy=K6,p2,w.zi(p2),no)S qy==w.za Vi q6=W3,1,qf)+k8-qd*(zb+qy)S q6<=qg||!qr(s,p)||!qr(s,p2))D qg=q6;u6={m,h,zb+qy,q6,q6}Qb!u6.mid)G f6::m8(s,w,u6)Qd Zt Drift{Xp lag[32]F;I at=Qj bc=J2 u7(Yd,I n,X dx,I kg,X py,X j2 P uq=0,ja=at++%n;Xi V3=Ki,v=Xq(Q7);uq+=lag[ja][u]!=v;lag[ja][u]=v;C at<=n)R 1.;X ur=(uq+.05*N)/(kg+.05*N)H nj=(N*(1.-exp(-py*8192*n*.46/N))+.05*N)/(dx+.05*N)H rel=Xo ur/nj,.35,2.5)S bc<0)bc=rel;bc+=.17*(rel-bc)Qf pow(bc,j2);}}bd;Zt Purse{X c F,p F,ra F,bb F;Zy jh(){Vr(pb,N,ra);Vr(vg,N,bb);Vr(pb,N,c);Vr(vg,N,p)Qk be(){Vr(ra,N,pb);Vr(bb,N,vg)Qk gl(Yd Ud u2=.05;X y7=.92;X rb=.1;T i=1;i<N;i++V3=Qm,v=Ki;Zl q=qa[Va H gm=(q&Yz*Ue-(q X7;X err=gm-c[u]-p[v]H d=u2*Xo err,-xz,xz)H r=.5;c[u]+=r*d+rb*u2*(ra[u]-c[u]);p[v]+=(1.-r)*d+rb*u2*(bb[v]-p[v])Jt y=0;Xi){pb[i]=ra[i]+y7*(c[i]-ra Qc+y*.5;vg[i]=bb[i]+y7*(p[i]-bb Qc+y*.5;}}}pz;Zt Skylift{A Y5 K=5,M=1<<K;A Q5 ca=-1.e30;Zt Block{I at,n,u,v,l,h,ch,g,l0,h0;ll o,p;}z9 F;Zt Gap{Yu,jl,us,t[K],vb[K];}zh F;Zl char yt F[M][K+1]Y id F;X dp[M][K+1];Zy dy(Yd,RNG&r,J3 x0,I wi,I u8 P qv[K],g=0;Xx(qv,K,-1);Z6<N;P j=I(min_element(qv,qv+ql)-qv);O bf=qv[j]<g&&X9(x0+ql)<ql;I n=bf?Kx-i,1+X9(wi)):Ql(bf&&(u8&1))n=Z{N-i,wi,V 1,zl[Ki])}Qg bf&&(u8&2)){n=1;L xe=Yt h U h==N)R 10.;I u=J[h-1],v=J[h]Qf pb[u]+vg[v]-sv(
Uk*Xk+Uu(Uk;}Q k=2;k<=Z wi,N-i);k++U8 xe(i+k)>xe(i+n))n=k;}L&b=z9[i];b={i,n,Ki,Xr+n-1],0,N-n,bf?j:K,g,g,g,0,0};Ye<n;k++V3=Xr+k];id[u]=i;b.o+=hc[u];b.p+=js[u];b.l=V b.l,Uv-k);b.h=Z b.h,V0-k)Qb bf P p=X9(2*x0+1);b.l0=V qv[j]+1,g-p);b.h0=qv[j]=g+2*x0-p Wd J1++].a=i;i+=n;}J1].a=N;z9[N]={N,0,-1,-1,0,N,K,g,g,g,0,0};qj=g Vo qj;X uo(Yd,W>&p9,X end,Qt){T g=0;g<=qj;g++Uj&v=J1];v.jl=v.us=0;Xx(v.vb,K,0);Ku[v]]S&f==&t U1 t.ch<K)t.l0=V t.l0,f.l0+(f.ch==K));Yh f.ch<K)f.h0=Z f.h0,t.g);}Z6<N;Uj&b=z9[i]S b.ch<K){b.h0=Z b.h0,qj)Q g=b.l0;g<=b.h0;g++){J1].t[b.ch]=i;J1].jl|=1<<b.ch;}zh[b.h0].us|=1<<b.ch;}i+=b.n;Ku[v]]S&f!=&t&&f.ch<K&&t.ch<K)T g=t.l0;g<=Z f.h0,t.h0);g++)J1].vb[t.ch]|=1<<f.ch Jt k9[M];Xx(k9,M,ca);k9[0]=Jv zz[M];ll vo[M];zz[0]=0;vo[0]U0 g=0;g<=qj;g++U!(g&15)Kh>end)R ca;L&v=J1]Y jl=v.jl;X e[K+1][K+1]Y q[K+1]Q j=0;j<K;j++U8 jl>>j&1)q[j]=v.t[j];q[K]=v.a;T m=jl|(1<<K);m;m&=m-1 P y=Yn(m),b=z9[q[y]].u;T h=jl|(1<<K);h;h&=h-1 Jp=Yn(h),a=z9[x==K?(g?J1-1].a:N):q[x]].v;e[x][y]Jd-Uu(Vw+ue(Vw;}}T m=0;;m=(m-jl)&jl){dp[m][K]=k9[m];k9[m]=ca;if(m Jp=m&(m-1)Q3&b=z9[q[Yn(m)]];zz[m]=zz[x]+b.n;vo[m]=vo[x]+b.o;C m==jl)Yw}T m=0;;m=(m-jl)&jl P tv=jl^m S!(v.us&~m))tv|=1<<K Zi;tv;tv&=tv-1 P j=Yn(tv)Q3&b=z9[q[j]]Y pf=J2 qg=ca;if(b.l-8<=zz[m]&&zz[m]<=b.h+8&&(j==K||!(v.vb[j]&~m))){T x=m|(1<<K);x;x&=x-1 Kw=Yn(x)H y=dp[m][a]+e[a][j];mix(y,a,qg,pf)Qb pf>=0){qg-=vo[m]*b.p*(J0)S zz[m]<b.l||zz[m]>b.h){Z6<b.n;i++V3=K0.at+i];qg-=ni*md->zr[u]*md->qs(u,zz[m]+i);}}}C j==K)k9[m^v.us]=qg;Yi dp[m|(1<<j)][j]=qg;yt[g][j==K?m:m|(1<<j)][j]=pf;C m==jl)Yw}L&b=z9[v.a];zz[0]+=b.n;vo[0]+=b.o;T m=v.us;m;m&=m-1 Uj&u=z9[q[Yn(m)]];zz[0]+=u.n;vo[0]+=u.o;}C k9[0]<=ca/2)R ca;I m=0,p=N;T g=qj;g>=0;g--Uj&v=J1];m|=v.us;T j=yt[g][m][K];j!=K;Uj&b=z9[v.t[j]];p-=b.n;Vr(Uf+b.at,b.n,p9.data()+p)Y h=yt[g][m][j];m^=1<<j;j=h;C g)p9[--p]=z9[J1-1].a].u;Kg k9[0]Jt qm=.155,k4=0,ni=0;qb*md;RNG w2{536035717}H ue Ym V6 a<0||b<0||!jk.zk?0.:jk.jj[a][b]Qk mix(X y,I j,X&vs,I&dz U y<=ca/2)R S!k4||dz<0 Kf Jt d=fabs(y-vs)/k4;if(d>48 Kf Jt w=exp(-d)S(w2.d9()*(1+w)<w)!=(y>vs))dz=j;vs=V vs,y)+k4*log1p(w);}O rc(Ux,Xs qd,X ka P x0=3+w2.qh(24),ql=5;I wi=4;I u8=w2.qh(3);dy(s,w2,ql,x0,wi,u8);k4=1./zt;md=&w;ni=qd;W>p(N)H v=uo(s,p,ka,qf)S v<=ca/2||p==J||K3>B)G s.xn(p);w.xn(s);Wu[0]=0;Xi)Wu[Q7]=Wu[i]+w.he[i];w.ze=Wu[N]Qd}u9;Zt Filter{X p3=-0.9926;O me(Yb,X gk,X xs,X q4,Xs mf,O paid,E qb&w,X qd U gk+xs<mf-1.78*xz)G L xe=Vk U i<0||j==N)R 0.;I x=Ki,y=J[j];Zl q=qa[x][y]Qf(Ko-(q&Yz*Ue+(q X7)/xz;};Yf=Uo;X d0=xe(a-1,b),d1=xe(b-1,c),d2=xe(c-1,a)H h=V{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})H q=(gk+xs)/xz;X xf=(0.37025)*(1.)+(0.1487)*(q4)+(1.2146)*(1./(zt*xz))+(0.09235)*(Kj xs/xz))+(0.4611)*(Z 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xo V7*J0/xz,-1.,1.))+(-0.46725)*Qh(q4>=k5))H p0=xe(a-1,a),p1=xe(b-1,b),p2=xe(c-1,c);xf+=(1.4348)*(V{p0,p1,p2}));xf-=(0.273175)+.9926;O bg=xf>=p3;p3=Xo p3+.0022*(bg-(.72*(.45+q4))*paid),-6.,2.)Qf bg;}}d3;Y0 gn(Zw,Xy,Qs,X f7=Vd,X mu0=Jk U f7>.5&&N>=50)j9(U3);pz.jh();jk.xn()H p4=.12;Xn rd=0.11,bh=1,bj=0.982,CH=0.059,fade=.058;Ve mc=1,ql=4,y4=6;Xn go=1.82,ts=.35,pEnd=0.747;dj=2;ep=.6;X qq=1./v6;ju=29000/(qq*100+.002);Vl){xc[i]=0;Yq<N;++j)pk[Ub=I(ju*(qq*sv(i,j)-Uu(i,j)));}ju*=q3;Xn jl=0.874,fj=1.4,rho=.27,kz=.05;X bc=-1;I gp F;Xi)gp[Ki]=Xq(Q7)Y ya=8;Ve re=256;nk=1.18;uk=1;eu=7;np=5;if(N>=50)for(X&d:uj Ud u=(Y4(1048576)+.5)/
1048576.;d=-log(-log(u));}my=.82;fo=.50;fp=.7;xz=Xg;w8=12;wb=1.63;nt=30;ft=5;k5=.039;Xn gq=0.76,rf=1,d4=1.5;Ve t8=8;mz=.30;pn=3;Xn rg=2.52;c3=ft;if(c3&&N>=50)zv()H qz=0;Xn ramp=rg*1.875,cb=.018;Ve rh=7;y9=4;u4=6;fh=4;fi=GAP;Z6<4096;i++)ui[i]=-log((i+.5)/4096.);ec=13;uz=4;ff=2;GAP=6;fg=6;ed=1.5;j3=.06;eh=.05;E O bk=N>=20,q5=f7>0.5;if(q5){X3=qk.k2=0;Xx(zl,N,1);Xx(zs,N,1)Jt zj=0.001+38.0*Z 0.01,Xk)H T0=bk?zj*(q5?0.38:0.135):f7*pe(s,qu,1)H Tend=bk?zj*0.055:T0*1e-4;X zt=Vd/T0,adj=Jk;long qv=Qj q8=Zq,gr=Vd/V 1e-9,qi-q8);Vc long zu=0,zf=0;qb jt;qc ri;X vp=-Z8 Y rj=0 Zi E L&jz:xm)rj+=I(jz Z1);E Zl qe=N<50?0u:(4*rj<N?6:13);Ve fq=15-mc;if(qe)fe(qe);O vq=Ww&&Up<=B;if(vq){Xx(jt.zr,N,4);jt.xn(s);jt.xh=Wn U7 if(Uv||V0!=Wc)jt.xh=Zn}X yb=Vd;I zx=0;Xn ue=(Ww)?ko(s):Jk;X qd=Jk,qf=Vd;L kq=[&](){vq=false S!Wx)R;L p=x5(J)S q0(p)&&K3<=B)s.xn(p);Yi s=xp;Wx=0;Vc}Y yd=0,mid0=0,rk=Qj ut=.625;X tb=.385;Q5 sens=.92,bl=1.1,bm=.28;Y5 tau=15;A f6 d5;RNG bn(qu.s^0xabb195c18ULL)Zi;;zf++U(zf&255)Wl Ud t=Zq;c4=1+pn+I(zf>>10)Qz*gr;qz=q4;w8=q4<.44?12:12;ya=q4<.42?10:11;ff=3+(q4<.45?-1:1)*Ql(vq&&q4>=tb&&q4<.956&&!(zf&16383)){tb+=.25;p4=q4;pz.be();gi(s,jt,qe);z6.ja();pz.jh();vp=-1e20;L bo=[](L jz P kc F;Xx(kc,N,-1);Xi)if(jz[i]>=0)kc[jz[i]]=i;Vr(kc,N,jz);};bo(gp);Ye<Z tau,bd.at)K2 bo(bd.lag[k])Qb vq&&q4>=p4){p4=q4+.052;if(q4>=.12&&q4<.959)jk.kb(s,q4);Yi jk.zk=0.;C vq&&q4>=tr&&!(zf&(up-1)))Yq<V 1,256/up);j++)zu+=arch(s,jt,qu,zt,Wv)S vq&&d5.mc&&q4>=d5.q8&&q4<.982&&!(zf&(d5.e7-1))&&d5.e8(s,jt,bn,zt,Wv))++zu;if(vq&&q4>=u9.qm&&q4<.962){u9.qm+=.036;if(u9.rc(s,jt,zt,Wv,qi)){++zu;wc.kd(s);}C Ww&&q4>=.08+xl.v7*.15)xl.kb(s)S Ww&&!(zf&16383))vm.u7(s,q4)S Ww U!K1&&q4>=we.qm){pz.be();j9(Xk);kn(Hf);pz.jh();}we.cw(s,q4)Qb Ww&&q4>=ut&&q4<.975&&!Uy){ut+=.085;qc b=xp;X f=xq;we.uo(b,qi,Jr,K1-960)Qg xq>f+Vt&&xq-s.h7()+qd*Wx>(qf-1)*(xp.qt-Up)*q3){s=xp;if(vq){Wx=0;jt.xn(s);}}C N>=20&&(zf&16383)Wl U!zf||(zf&Xl==0)j5(s);pd(s)Qb qe U q4>=.03 U!(zf&4095))pz.gl(s)Qb Km)k3(s,qu)S q5&&(zf&4095)Wl Ud f=s.h7(Qg f>vp){ri=s;vp=f;C(zf&(z6.jf?32767:Xl)Wl U z6.jf&&X3==16 U!(yd%8))qk.k2=12+rk++%4;Yh!(yd%2))qk.k2=6+mid0++%6;Yi qk.k2=yd/2%6;}yd++;qk.cw(ri);z6.ja();vp=-Z8;}C(zf&511)Wl V3=Ut zf>>8)%N);fb(s,u);fb(s,(u+1)%N);y8(s,u);y8(s,(u+1)%N);fd(u,qe);fd((u+1)%N,qe)Qb q5)qf=Vd+ts*ue*V Jk,Vd-q4/pEnd);Yh mu0>Jk)qf=Vd+mu0*V Jk,Vd-1.2*q4)Qb vq Ud u=q4/bj;if(u>=Vd)kq();Yi{if(zf&&!Wx)++zx;if(zf&&Km){yb=Xo yb*exp(.10*(CH*.18-zx/32.0)),.04,4.0);zx=0 S!jt.xh&&(zf Xt)Wl)jt.cx(s);}qd=zj*.075*.25*yb*pow(2.0/.075,u*u);}C bk&&zf&&Km Ud rate=(zu-qv)/8192.0;X rm=qe&&q5?fade:0.01;X py=go*(qe?1.2:Vd)*(q5?0.019:0.003)*pow(rm,q4*(1+rd*(1-q4))*bh)Y ye=0;Xi P&h=gp[Ki],v=Xq(Q7);ye+=h!=v;h=v Jt dx=N*(1-exp(-fj*py*8192/N))H ur=ye/(dx+.02)S Ww){ur*=vm.wf;if(q4>=bm)ur*=bl*bd.u7(s,tau,dx,ye,py,sens)Qb bc<0)bc=ur;bc+=(ur-bc)*rho;X u2=Xo-kz*log(.025+jl*bc+(1-jl)*rate/(py+1e-6)),-.06,.06);adj=Xo adj+u2,-1.8,Vd);qv=zu;}zt=Vd/(T0*pow(Tend/T0,q4)*exp(adj));}k6=wb/zt;qx m;X xy=-Ql(qe&&zf%re==0 U!fm(U2,zt,qf,vq?qd:0,xy))D}Yh qe&&(qu.s>>60)<(Zl)mc U!((qu.s&7)?er(U2,ql,y4):four(U2,ql,y4)))D}Yh qe&&Ut qu.s>>60))<mc+fq U Vv(qu.s>>48&15)<ya U!fan(U2,zt,Wv*Z 10,Wx),xy))D}Yh!eo(U2))D}Yh!u0(U2,qe)Vi d=W3,1,qf)S vq){d+=jk.vl(Xu Y ph=jt.zi(m)H xs=Q0;L bp=[&]Qh mf U Vs||qz<cb)R;X wj=xs*(rg+qz*qz*ramp)S qz>=k5+.01&&d+wj<=mf&&Ut qu.s>>34)&15)<t8 U d+wj+d4*xz<=mf&&d+xs+1.78*xz<=mf)R;L xe
=Yt a,I b U a<0||b>=N)R 0.;I X6[b]Qx]Qf Ko-(e&Yz*Ue+(e X7;}H tv=V{xe(X2-1,Un),xe(Xz,X2),xe(Un-1,Uo)});wj=rf*wj+gq*tv;C d3.me(s,m,d,xs,qz,zt,qf,mf,d+wj>mf,jt,qd)&&qr(Xu){z5=qz>=k5?w8:Jw(k7(s,jt,m,d+xs,Wv,z5)){wc.kd(s);++zu S!Wx)Vc}}}S d+xs+qd*ph<=0){bp(0);D}L xr=Yt x){R d+xs<=qd*x;}Y q6=jt.zn(s,m,ph,xr)S q6==qb::za||xr(q6)U!Vs&&qz>=cb P z0=J[X2],z1=J[Un]Y pay=jt.xh?0:jt.qw[X2]*jt.qs(z0,X2+Uo-Un)+jt.qw[Un]*jt.qs(z1,X2);bp(qd*(pay-ph));}D}if(wc.nu(s,m,d+xs-qd*q6)U1!(Vs==2?y5(Xu:Vs?je(Xu:qr(Xu)U!Vs&&I(qu.s>>50&15)<rh&&lift(s,m,jt,xs,Wv,qu)){zu++S!Wx)Vc}D C!Vs){w9(s,jt,m,q6)Wd{z4(Xu;jt.kb(s,m,q6);}wc.kd(s)Wd{if(d<0&&d+(Q0)<=0 U1!x9(Xu)D z4(Xu;}zu++S!Wx&&(d>0||vq||qf!=Vd)&&Up<=B)Vc}pz.be();kq();Vc jc=0;}A uint16_t jm Wp;Xj zg=0;Y0 ub(U!K1){zg=0;R;}Vl)memset(jm[i],0,Q1(uint16_t)*N)Q r=0;r<K1;++r){E Xb*jz=we.p[r];Ye+1<W0)jm[jz[k]][jz[Vy]++;}zg=K1;}Qr jo(Yu,I b U a<0||b<0||a>=N||b>=N||!zg)R Jk;R Z Vd,X(jm[a][b])/zg);}LX Zt rn{using tw=Zo;Zt vc{tw a,b;vc operator&(vc x)V6{a&x.a,b&x.b};}vc operator|(vc x)V6{a|x.a,b|x.b}Qk tp(Wo){K7|=Uc(k&63)Qk del(Wo){K7&=~(Uc(k&63))Vo V2()V6 a?Y6(a):64+Y6(b)Vo pop(U a P i=Y6(a);a&=a-1;R i Vo i=Y6(b)+64;b&=b-1;R i;}O has(Wo)V6(K7>>(k&63))&1 Vo qj()V6 Jn(a)+Jn(b);}operator O()V6 a||b;}};A vc qo(I i){R{i<64?(Uc i)-1:Wr,i<=64?0ULL:(Uc(i-64))-1};}A Y5 M=128,h4=1<<16,ha=1024,K=24;Zt Job{I at,to,bq,tt,jx,qv,zz,qi;ll o,p;vc z2,gs;Jx ro{vc ym,g5;I tm,qv;Zl rp;X q7;Jx Ed{X gk,f;Zl rq;I src;Xp vd;Jx Back{Xp gt,vd;}Y ql=244,mg=15,x0=112,tu=6;X x2=1.;X ni=0.188,wh=.044,br=.24,disp=.12;I mh[ha*(K+8)]H gu=.11,rr=126;X bt[4096]H gv=.1,mix=1.37,ya=0.81,grip=1;I brk F={}Y rs=5,land=2;X d6=1.04,bv=.6,wide=1.4;W1>me(Jz P n=Z{N,126,x0/2+Y4(x0)}Qg Uz>=ya P q8=Y4(N-n+1)S Y4(5)Wl)q8=Y4(2)?0:N-n;Xx(brk,N,1)Qf{q8,q8+n}Vo qj=Z land,(n+10)/11)H ji=Xg,vo F,vi F;I kr F,va[2]Y zb=N,qy U0 i=1;i<N;i++Kw=Qm,b=Xr]H ev Jd-Uu(Vw;vo[i]=(ev-grip*(pb[a]+vg[b]))/ji+mix*(zg?jo(Vw:xl.zk(Vw);kr[i-1]=i;}vo[0]=.5;X g=1.e6;I V2=Y4(N),Y9=Y4(N)Q r=0;r<rs;r++P i=1+Y4(Wc),a=Qm Y g6=Z kl[a],14)S!g6 Xd u=q9[a][Y4(g6)]Y j=We S!j||abs(j-i)<n/6||abs(j-i)>bv*N Vi b=vo[i]+vo[j]+(pb[a]+vg[u]-sv(a,u)*Xk+Uu(a,u))/ji;if(b<g)V2=i,Y9=j,g=b;}va[0]=V2;va[1]=Y9;X fuzz=gv*(.5+Uz)H w=wide*Kx,V n,I(n*(1+Uz))))Q i=1;i<N;++i P d=N;Yq<qj;j++)d=Z d,abs(i-va[j]))H z=(d*qj-.42*n)/w;X near=z;vi[i]=near+d6*vo[i]-fuzz*uj[X1 Xt];brk[i-1]=0;}V1(kr,kr+n-1,kr+Wc,[&]Ym{R vi[a]<vi[b];});Ye<n-1;k++P i=kr[k];zb=Z i,zb);qy=V i,qy);brk[i-1]=1;}zb=Jr,zb-1);qy=Kx,qy+1)S zb<n/6)zb=Jw(N-qy<n/6)qy=N;R{zb,qy}Vo ke=0,tab[h4]={},loc[h4],rt F,jp[M],xa;Zl xf[M]H q7[M][M],bw[M],j3[M],zy,ji;ll po[M],pp[M]Y pi[M];Job vd[M];Ed yx[ha*(K+8)];ro Xc[ha],un[ha];Back cc[M][ha];rn(){RNG gen(212733)Zi L&x:xf)x=gen.qm()Jt w Ym E{Zj e=qa[a][b]Qf(e&Yz*zy-(e X7 Qk d7(Jz,I l,I r,O uw){ji=Xg;zy=Xk*Ul;I m=0;Xx(rt,N,-1)Q i=l;i<r;P j=Q7;Yr j<r&&!brk[j-1])++j;Job&z=vd[m++];z.at=i;z.to=j;i=j;}xa=m;if(uw)Q2(vd,vd+m);po[0]=pp[0]=pi[0]=0;Z6<m;i++Uj&z=vd[i]Y a=z.at,b=z.to;I tq=0,vp=N;Vx V3=Y8;rt[u]=i;tq=V tq,Uv-k+a);vp=Z vp,V0-k+a);}z.zz=b-a;z.bq=uw?r-vp-z.zz:tq-l;z.tt=uw?r-tq-z.zz:vp-l;z.o=Vf;z.p=Vh S uw)Vq(z.o,z.p);z.jx=J[uw?b-1:a];z.qv=J[uw?a:b-1];po[Q7]=po[i]+z.o;pp[Q7]=pp[i]+z.p;pi[Q7]=pi[i]+z.zz;jp[i]=i;}sort(jp,jp+m,Vk){R vd[i].tt<vd[j].tt;});Z6<m;i++)vd[jp[i]].qi=i;I zi=l?J[l-J4,qm=r<N?J[r]:N;vd[m].qv=uw?qm:zi;vd[m].jx=uw
?zi:qm;L gw=[&]Ym{R uw?w(b,a):w(Vw;}Q a=0;a<=m;a++V3=vd[a].qv,b=a==m?0:a+1,v=vd[b].jx;X z=gw(Uk;j3[b]=z;bw[a]=(u==N||v==N)?z*.5:((1-br)*.5*(z+(uw?vg[u]-pb[v]:pb[u]-vg[v]))+br*(uw?vg[u]:pb[u]));}Z6<=m;i++){Job&d=vd[i];d.gs={};d.z2={}S i<m)Yp=d.at;k<d.to;k++Wb=Y8 Q a:(uw?xm[v]:z2[v])U8 rt[a]>=0&&rt[a]!=i)d.z2.tp(rt[a])Jt jd[K]Y nn=0,ind[K]Y k=i==m?0:Q7;Yq<=m;j++Ud zn=gw(d.qv,vd[j].jx)-j3[j]+bw[j?j-1:m]-bw[i];q7[Ub=zn/ji;if(zg&&j!=m&&j!=i&&j!=k Ud ns=uw?jo(vd[j].jx,d.qv):jo(d.qv,vd[j].jx)S ns>0.01)zn+=0.12*ji*ns;C j==m||j==i||j==k Vi z=zn-disp*ji*(.014*abs(pi[k]-pi[j])+.2*Z 4,V{0,vd[j].bq-pi[k],pi[k]-vd[j].tt}))Qg nn==mg&&jd[nn-1]>=z Xd t=Z nn,mg-1);Yr t&&jd Kl<z)jd[t]=jd Kl,ind[t]=ind Kl,--t;jd[t]=z;ind[t]=j;nn=Z nn+1,mg);}Yq<nn;j++)d.gs.tp(ind[j]);}}Zy dj(Zw,Xy,I l,I r,O uw,X ka){d7(s,qu,l,r,uw)Y m=xa;ro*x=Xc,*y=un;x[0]={qo(m),qo(m),0,m,0,0}Y n=1,qg=-1,ix=Qj vp=1.e-12,tq=-1.;I wk=0,id0=J2 ev=ni*ji*(.4+1.2*Uz),eta=wh*ji*1.7*Uz H dq=x2*q3/ji;ev/=ji;eta/=ji;Z6<4096;i++)bt[i]=eta*uj[X1 Xt];Ye<m&&n;k++U!(k&3)Kh>ka)Yw I g6=0;ke++Y yf[256]={}H floor=tq-gu;vc bx={~qo(k+1).a&qo(m).a,~qo(k+1).b&qo(m).b}Q j=0;j<n;j++Uj&t=x[j];vc a=t.ym;I w=jp[t.g5.V2()],yg=vd[w].tt,at=t.tm;if(yg<at Xd v=t.qv;vc um={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y gaps=um.qj();vc ks=(um|vd[v].gs)&a;I j8=um.V2(Qg j8+1<m&&a.has(j8+1))ks.tp(j8+1)S yg==at)ks={},ks.tp(w);Yr ks P i=ks.pop()Q3&z=vd[i]S z.bq>at||z.tt<at||(i!=w&&yg<at+z.zz)||(z.z2&a)Xd g=gaps+I(i&&a.has(i-1))+I(a.has(Q7))-Ql(g>tu)D ll hf=Jw(i!=j8){vc b=a&qo(i);Yr b V3=b.V2()Y e;if(u<64){tw j6=(~b.a)&(Wr<<u)S j6){e=Y6(j6);b.a&=(Wr<<e)Wd{e=64;b.a=0;}}Yi{tw j6=(~b.b)&(Wr<<(u-64));e=64+Y6(j6);b.b&=(Wr<<(e-64));}hf+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}X d=t.q7+q7[v][i]-hf*dq;vc k9=a;k9.del(i)S k9.a==bx.a&&k9.b==bx.b Ud qt=d+q7[i][Vy S qt>vp)vp=qt,qg=k,wk=j,id0=i;}Zl h=t.rp^xf[i]Y b=(h+xf[i]*13585u)Wq;X fit=d-ev*g+bt[X1&4095]S fit<floor&&n>ql/2&&h!=0 Xd e;if(tab[b]==ke&&yx[loc[b]].rq==h&&yx[loc[b]].vd==i){e=loc[b]S d<=yx[e].gk)D yf[mh[e]]--Wd tab[b]=ke,loc[b]=e=g6++Y bin=84+I(Xo(fit-tq)*rr,-84.,171.));yf[bin]++;mh[e]=bin;yx[e]={d,fit,h,j,(Xp)i};}}I tu=ql,ve=255;Yr ve>0&&tu>yf[ve])tu-=yf[ve--]S g6>=ql)tq+=(ve-84)/rr;Yi tq=V-2.5,tq-.2);n=0;Yy<g6&&n<ql;a++P b=mh[a]S b<ve||(b==ve&&--tu<0)Xd j=n++Q3&c=yx[a]Y i=c.vd;L&z=vd[i]Q3&t=y[j];t=x[c.src];cc[k][j]={(Xp)c.src,(Xp)i};t.q7=c.gk;t.ym.del(i);t.g5.del(z.qi);t.tm+=z.zz;t.qv=i;t.rp=c.rq;}Vq(x,y)Qb qg>=0 P ids[M];ids[qg]=id0;ix=wk;Yp=qg-1;k>=0;k--Uj z=cc[k][ix];ids[k]=z.vd;ix=z.gt;}L p=J;Yu=uw?r-pi[qg+1]:l;Ye<=qg;k++Uj&z=vd[ids[uw?qg-k:k]]Q j=z.at;j<z.to;j++)p[a++]=J[j]Qb!q0(p))R;if(K3>B)x2=Z 32.,x2*1.35);Yi{x2=V 1.,x2*.91)S ww(p)>s.h7()+1.e-12)s.xn(p),Vc}}}Zy m8(Zw,Xy,X ka){Yr Zq<ka Uj[l,r]=me(s,qu)Y a=r-l;dj(s,qu,l,l+a,Y4(2),ka);}}};Y0 bz(Zw,Qs){W>uu(N),wl(N);O kt=Wn Yr kt Kh<qi){kt=Zn Yy<N Kh<qi;a++)T zz=1;zz<=4;zz++)T dir=0;dir<2;dir++)T d=1;d<N;d++){qx m;Vs=Jw(dir==0){Q8=a+zz;Xz=Un+d-1 Wd{Un=a;Xz=a+zz-1;X2=a-d;C X2<0||Xz>=N||Un>Xz)Yw x8(Xu S W3,1)>Vt&&x9(Xu){z4(Xu;kt=Wn}C Zq>=qi)Yw Vl P fs=N,lp=-1;Q4:xm[Ki])fs=Z fs,X0)Q u:z2[Ki])lp=V lp,We);uu[i]=fs;wl[i]=lp;}Yy+2<N Kh<qi;++a Jp=Kz],cMax=Z{Wc,hi[x],uu[a]-1})Q c=a+2;c<=cMax;++c P y=Jy]S lo[y]>a||wl[c]>=a)D qx m{};Vs=1;Q8=-1;Xz=c;ug(Xu S W3,1)>Vt&&kk(Xu){z4(Xu;kt=Wn Yw}}}}Vc}Y0 xv(qc&x3,Um&xx){qc x4;x4.xn(xx);O b3=x3.qt>B?x4.qt<x3.qt:x4.qt<=B&&x4.
h7()>x3.h7()+Vt;if(b3&&q0(xx)){x3=Qu(x4);qn(x3);}Q6 wm(Zw,Xy,I zb,I qy,X kf){Zt cd{W>ku,wn;Zh<ll>xt{0};}xd[2];W>ce(N,-1),jd(N,0)Y zd=0;Ve cy=1+Y4(6)Q k=zb;k<qy;P ka=Z qy,k+1+Y4(cy))Zi;k<ka;++k Wb=Y8;cd&c=xd[zd];ce[v]=zd;c.ku.Wk;jd[v]=I(c.ku Z1);c.xt.Zk c.xt.Ws+Uw);}zd^=1;C W5.Y7)R;T d=0;d<2;++d)Q4:xd[d].ku P vb=0;Us U8 ce[u]==1-d)vb=V vb,jd[u]);xd[d].wn.Zk vb);}Ve n0=J6 Z1,n1=W5 Z1,p5=2*(n1+1);Xn q1=-1e100;Ju>dp((n0+1)*p5,q1);Zh<Zl char>zw(dp Z1,0);Ve zi=Xq(zb-1),un=Xq(qy);Xn mi=U3;L gw=Yt u,Ua mi*sv(Uk Vg(Uk;};dp[0]=dp[1]=0;Z6<=n0;++i)Yq<=n1;++j P xu=i*p5+2*j,k=zb+i+j;if(dp[xu]==q1&&dp[xu+1]==q1 Xd ru=i?J6[i-1]:zi,rw=j?W5[j-1]:zi;ll yo=L0+Z4[zb]+xd[0].xt[i]+xd[1].xt[j]Q d=0;d<2;++d P h=d?j:i,rx=d?i:j;E cd&c=xd[d]S h==I(c.ku Z1)||c.wn[h]>rx Xd v=c.ku[h]S k<X5||k>Xw Vi f0=dp[xu]+gw(ru,v),f1=dp[xu+1]+gw(rw,v)Y vn=d?xu+3:xu+p5;dp[vn]=V f0,f1)-kf*X(yo*V9)/B;zw[vn]=f1>f0;}}I i=n0,j=n1,off=i*p5+2*j;I d=dp[off+1]+gw(W5.Ws,un)>dp[off]+gw(J6.Ws,un);W>p=J;Yp=qy-1;k>=zb;--k P kc=zw[i*p5+2*j+d];Wy=d?W5[--j]:J6[--i];d=kc;}xv(s,p);Q6 jq(Zw,Xy,J3 gx,X kf,Qs){Zt gy{I Jo,end,p6,mj;ll xt,qf;};Zh<gy>xa;W>wk(N)X8 P b=Kx,a+1+Y4(gx));gy u{a,b,0,N,Vf,Vh}Q h=a;h<b;++h Wb=J[h];wk[v]=xa Z1;u.p6=V u.p6,X5-(h-a));u.mj=Z u.mj,Xw-(h-a));}xa.Zk u);a=b;}Ve n=xa Z1;ql=Z ql,n);Ve td=1<<(ql-1),x0=2*ql,jb=td*x0;Xn q1=-1e100;W>b4(n*ql,0)Q Xc=0;Xc<n;++Xc)J5<ql&&Xc+t<n;++t){E gy&u=xa[Xc+t]Q h=u.Jo;h<u.end;++h)T p:z2[J[h]]P ds=wk[p]S ds>=Xc&&ds!=Xc+t)b4[Xc*ql+t]|=1<<(ds-Xc);}}Xn zy=U3;Ju>ry(n*(4*ql+1))Q a=0;a<n;++a)T b=Jr,a-2*ql);b<Z n,a+2*ql+1);++b Jp=J[xa[a].end-1],y=J[xa[b].Jo];ry[a*(4*ql+1)+2*ql+b-a]=zy*sv(x,y)Vg(x,y);}Ju>dp(jb,q1),qm(jb);Zh<Zl Xp>back((n+1)*jb);W>qj(td),yh(1<<ql)Q m=1;m<td;++m)qj[m]=qj[m>>1]+(m&1)Q m=1;m<(1<<ql);++m)yh[m]=(m&1)?1+yh[m>>1]:0;dp[ql-1]U0 zh=0;zh<n;++zh U(zh&7)Wl Kh>=qi)R;fill(qm.Z2,qm.Ui,q1)Q m=0;m<td;++m P Xc=zh-qj[m]S Xc<0||Xc>=n Xd jr=m<<Ql(n-Xc<ql&&(jr>>(n-Xc))Xd q2=xa[Xc].Jo;ll yo=L0+Z4[q2]Q j6=jr;j6;j6&=j6-1){E L&u=xa[Xc+Yn(j6)];q2+=u.end-u.Jo;yo+=u.xt Vo jv=((1<<Z ql,n-Xc))-1)&~jr Zi;jv;jv&=jv-1 P t=Yn(jv),b=Xc+t S(b4[Xc*ql+t]&~jr)||q2<xa[b].p6||q2>xa[b].mj Xd wo=jr|(1<<t),j4=yh[wo],vn=(wo>>(j4+1))*x0+ql+t-j4;X qg=q1;I j3 U0 z=0;z<x0;++z Ud vi=dp[m*x0+z]S vi==q1)D Yu=Xc+z-ql;if(a>=0)vi+=ry[a*(4*ql+1)+2*ql+b-a]S vi>qg){qg=vi;j3=m*x0+z;}C qg==q1)D qg-=kf*X(yo*xa[b].qf)/B;if(qg>qm[vn]){qm[vn]=qg;back[(zh+1)*jb+vn]=j3;}}}dp.Vq(qm)Vo z=max_element(dp.Z2,dp.Z2+x0)-dp.Z2 S dp[z]==q1)R;W>p(N)Y end=N;T zh=n;zh>0;--zh P Xc=zh-qj[z/x0],ds=Xc+z%x0-ql;E L&u=xa[ds];end-=u.end-u.Jo;Jl(Qw+u.Jo,Qw+u.end,p.Z2+end);z=back[zh*jb+z];}xv(s,p);Q6 wp(Zw U N>18||Up<=B)R;Ve Jm=1<<N;Zh<ll>yo(Jm,L0),qg(Jm,B+1);Zh<Zl char>zw(Jm);W>vb(N,0)Wz)T p:z2[v])vb[v]|=1<<p;qg[0]U0 zq=0;zq<Jm;++zq U zq)yo[zq]=yo[zq&(zq-1)]+hc[Yn(zq)]S qg[zq]>B Xd q2=Kv(zq)Q zb=(Jm-1)^zq;zb;zb&=zb-1 Wb=Yn(zb)S(vb[v]&~zq)||q2<X5||q2>Xw)D ll qt=qg[zq]+yo[zq]*V9+Uw*tj[v]Y vn=zq|(1<<v)S qt<qg[vn]){qg[vn]=qt;zw[vn]=v;}}C qg.Ws<=B){W>p(N)Y zq=Jm-1;Yp=Wc;k>=0;--k){Wy=zw[zq];zq^=1<<Wy;}s.xn(p);Vc}}CW U6 wq(Zw,Qs){W>xx(N),vb(N)Wz)Us)vb[v]|=1<<u;Zl gz=0;O yl=Zn L g8=[&](L&&rz,Wo,I zq,ll yo,ll qt,X g,X e)->Zy{if((++gz&4095)Wl Kh>=qi)yl=Wn if(yl||qt>B)R;if(k==N Ud f=wu(g)-X(qt)/B-0.002*e;if(f>xq){s.xn(xx);Vc}R;}Vj U8!(zq&(1<<v))&&Xw<k)R;Vj U(zq&(1<<v))||(vb[v]&~zq)||X5>k Xd qv=k?xx[k-1]:-1;xx[k]=v;rz(rz
,k+1,zq|(1<<v),yo+Uw,qt+V9*yo+tj[v]*Uw,g+sv(K4,e+rv(K4);}};g8(g8,0,0,L0,0,0,0)Qf!yl;Q6 uc(Zw,Qs U N<=10||Zq>=qi)R;Zh<W>>hf(N+1);Zh<ll>te(N+1,L0)Y g0=0;Ye<=W0){Vj U Xw<k)te[k]+=Uw;Yh X5<k&&Xw>=k)hf[k].Wk;}g0=V g0,Vv hf[k]Z1)S g0>20)R;}Zh<W>>p7(N+1,W>(N,-1));Ye<=W0)T W2<Vv hf[k]Z1;++b)p7[k][hf[k][b]]=b;L wr=[&]Qh zy,Qt)->W>{Zt St{Zj zq;Xb qv;X vi;I zw;};Zh<Zh<pair<Xb,Xb>>>vj(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,Jk,-1});Y5 b5=1<<20,mk=24000;Zh<Zo>b6(b5,Wr);W>g1(b5,-1),vw;vw.reserve(16384);Ye<W0 U(k&7)Wl Kh>=qi)R{}Y vk=0,jw=-1;W>r3;Vj)if(X5<=k&&Xw>=k){r3.Wk S Xw==k U p7[k][v]>=0)vk|=1<<p7[k][v];Yi jw=v;}}I szK=Vv hf[k]Z1,tf[22]Q W2<szK;++b)tf[b]=p7[Vy[hf[k][b]];Zt EI{I v,ob,nb;Zj d8;};Zh<EI>r4;Q4:r3){O blk=Zn Zj d8=0;Us U V0<k Xd bu=p7[k][u]S bu>=0)d8|=1u<<bu;Yi{blk=Wn Yw}C!blk)r4.Zk{v,p7[k][v],p7[Vy[v],d8});}L&r5=lay[k&1]Q3&kv=lay[!(k&1)];kv.clear()Q q2:vw){b6[q2]=Wr;g1[q2]=-1;}vw.clear()Q si=0;si<Vv r5 Z1;++si){E St&st=r5[si];Zj cf=Wj vk&~st.zq;I cg=Kv(cf)+(jw>=0?1:0)S cg>1)D ll yo=te[k];Zj mm=st.zq,r6=0;Yr mm P b=Yn(mm);mm&=mm-1;yo+=hc[hf[k][b]]Y nb=tf[b]S nb>=0)r6|=1u<<nb;}for(E L&ei:r4 Wb=ei.v;if(ei.ob>=0&&((st.zq>>ei.ob)&1u)U1 cg==1 U jw>=0 U v!=jw)D}Yh ei.ob<0||!((cf>>ei.ob)&1u))D C(ei.d8&~st.zq)!=0)D Zj nm=r6|(ei.nb>=0?(1u<<ei.nb):0u)H lk=st.qv>=0?(zy*sv(st.K4 Vg(st.K4):Jk;X nv=st.vi+lk-qf*X(yo*V9+Uw*tj[v])*q3;Zo xf=((Zo)nm<<10)|(Zo)(v+1)Y h=Ut xf*Jb)>>(64-20));Yr b6[h]!=Wr&&b6[h]!=xf)h=(h+1)&(b5-1)S b6[h]==Wr){b6[h]=xf;g1[h]=Vv kv Z1;vw.Zk h);kv.Zk{nm,(Xb)v,nv,si})Wd{I ix=g1[h]S nv>kv[ix].vi){kv[ix].vi=nv;kv[ix].zw=si;}}}C kv.Y7)R{}S kv Z1>mk){V1(kv.Z2,kv.Z2+mk,kv.Ui,[](E St&a,E St&b){R a.vi>b.vi;});kv.Vp(mk);}vj[Vy.reserve(kv Z1)Zi L&v:kv)vj[Vy.emplace_back(v.qv,v.zw);}L&fin=lay[N&1]S fin.Y7)R{}Y bi U0 i=1;i<Vv fin Z1;++i)if(fin[i].vi>fin[bi].vi)bi=i;W>ord(N)Y ci=bi;Yp=N;k>=1;--k){ord[k-1]=vj[k][ci].V2;ci=vj[k][ci].Y9;Kg ord;}H qf=Vd;T it=0;it<5 Kh<qi;++it Ud zy=Vd/V Vd,kx+(Uy?s.hb:xp.hb))Q3 p=wr(zy,qf)S p.Y7)Yw ll c=K3 H b7=xq;xv(s,p)S c>B)qf=Z 1e6,qf*2.5+0.5);Yh qf>Vd)qf=V Vd,0.5*(Vd+qf));Yh it>=1&&fabs(xq-b7)<Vt)Yw}}I main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xn TL=atof(envs("ROUTE_TL","4.75"));RNG qu(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);dd();N Wf;L0=zo();B=zo();Qv.Vp(N);hc.Vp(N);js.Vp(N);tj.Vp(N);kx=0;Xi){Qv[i]=tx();hc[i]=zo();js[i]=zo();tj[i]=zo();kx+=Qv[i];vy+=js[i]*L0+hc[i]*tj[i];}SR.assign(Zs)N*N,0)Hg]=Z ud(),100000u)Hg]|=Z ud(),1000u)<<17;I M Wf;xm.V5,{});z2.V5,{})Q e=0;e<M;e++V3 Wf-1,v Wf-1;xm[u].Wk;z2[v].Zk u);}lo.Vp(N);hi.Vp(N);Xi){lo[i]Wf-1;hi[i]Wf-1;}h2=kx+100.0*(Wc);q3=Vd/Qh)B;ky();Xi)ty[i]={I(hc Qc,Qi}H tg=0;Yy<N;a++Ud m U0 W2<N;b++)m=V m,sv(Vw);tg+=m;}v6=V Vd,kx+0.7*tg);eb=.15;w5();j9(Vd/v6);z8();Kn>jy;W>g2=j7([](I,Ua zm(v);}Qg g2.Y7||!q0(g2)){X4 none(N,0);g2.clear();df(none,0,&g2);}K5"edf",g2}Qg N>1)K5"sidney",x5(yr(Z TL*0.14,Zq+0.55)))}Qg N>1)K5"nn",j7([](I qv,Ua qv<0?1e-9*zm(v):t3(K4;})})H x6=Jw(N>1&&N<=600)K5"cc",x5(v8(x6))}Qg N>10)wz(jy,qu,TL*0.13);qc kj;O g3=Zn X uv=-Z8;ll z3=numeric_limits<ll>::V)Zi L&[name,p]:jy U!q0(p))D ll c=K3 H f=ww(p);O g4=!g3||(c<=B&&(z3>B||f>uv))||(c>B&&z3>B&&c<z3)S g4){kj.xn(p);g3=Wn uv=f;z3=c;}C!g3 U!q0(g2))R 1;kj.xn(g2);}qn(kj);O exact=N<=10&&wq(kj,TL*0.8)S N>=2&&!exact){wp(kj);uc(kj,Z TL*0.25,Zq+0.45)Qg kj.qt>B
){jq(kj,qu,7,1,1e10,TL*0.2)Q km=0;km<8&&kj.qt>B Kh<TL*0.18;++km)wm(kj,qu,0,N,1e6)Q ti=0;kj.qt>B Kh<TL*0.96;++ti){qc vx=kj;if(ti%3==1){E L&p=jy[Y4(jy Z1)].Y9;if(q0(p))vx.xn(p);}y6(vx,qu,Z TL*0.96,Zq+TL*0.065)Qg vx.qt<kj.qt)kj=Qu(vx)S kj.qt>B)jq(kj,qu,7,1+Y4(5),1e10,TL*0.96);}}qn(kj);{I p8=0;Vl)p8+=hi[i]-lo[i];z6.jf=p8>.26*N*N&&M<2*N;X pw=N>=150&&p8>.22*N*N&&M<3*N?.91:.82;gn(kj,qu,TL*(N<50?.962:pw),.7);kj=Uy?kj:xp;if(N>=50&&!Uy Ud tm=Zq S K1)we.uo(kj,Z TL*.945,tm+TL*0.05));ub()H preBF=xq;A rn w;w.m8(kj,qu,TL*.98)S K1&&xq>preBF+Vt Kh<TL*.990){kj=xp;we.uo(kj,Z TL*.992,Zq+TL*0.015),Jr,K1-960));}}}qc s=Uy?kj:xp;bz(s,TL*0.994)S!Uy Kh<TL){s=xp;bz(s,TL);}}Um&p9=(!Uy&&q0(xp.p)&&zp(xp.p)<=B)?xp.p:kj.p;string buf Ug){buf+=to_string(p9[xw?Wc-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)Qf 0;}
