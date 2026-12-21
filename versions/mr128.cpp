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
#define F for(int
#define I int
#define Y return
#define Ze static
#define D continue;
#define E const
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define S ;if(
#define C unsigned
#define Zn false;
#define Zo uint64_t
#define Zp elapsed()
#define J s.p
#define Zr (size_t
#define V [505]
#define L auto
#define Zu struct
#define Zv size_t
#define Zw .size()
#define Zx qb&s
#define Zy u=0;u<N;u++)
#define Zz void
#define O bool
#define Z1 v=0;v<N;
#define Z min(
#define Z3 begin()
#define Z4 s.PO
#define Z5 inline
#define Z6 F i=0;i
#define K Zh<I
#define Z8 numeric_limits<X>::infinity()
#define P ){I
#define G Y Zn
#define Yb E Zx,E qz&m
#define Yc Zx,E qz&m
#define Yd E Zx
#define Ye F k=0;k
#define Yf F j=0;j
#define Yg I a=m.a,b=m.b,c
#define Yh s.PP
#define Yi s.qx
#define Yj Y true;
#define Yk while(
#define Q ){if(
#define R ;I
#define Yn else
#define Yo F k
#define Yp [&](I
#define H ;F
#define Yr (I a,I b)
#define Ys second
#define Yt constexpr I
#define Yu a=m.a,b=m.b,c
#define Yv I a
#define T max(
#define Yx clamp(
#define Yy sizeof(I)
#define Yz 524287)
#define Y0 Ze Zz
#define Y1 Ze Z5
#define Y2 Yk IN[IP]>='0'&&IN[IP]<='9'
#define Y3 break;
#define Y4 .001+38*Z.01,s.qm)
#define Y5 qu.qj
#define Y6 J[k]
#define Y7 __builtin_ctzll
#define Y8 empty()
#define Y9 )D I
#define Xa int16_t
#define Xb front
#define U ;X
#define Xd IN[IP]
#define Xe }if(
#define Xf Yn if(
#define Xg s.qm
#define Xh F Z1 v++
#define Xi Ze I
#define Xj J[i
#define Xk 131071)
#define Xl s.at
#define Xm first
#define Xn Ze X
#define Xo E X
#define Xp Z6<N;i++
#define Xq float
#define Xr short
#define Xs qh.qk
#define Xt s,m)
#define Xu &65535
#define Xv >>17)
#define Xw hi[v]
#define Xx RNG&qu
#define Xy Yp i,I j
#define Xz m.c
#define X0 size
#define X1 Yi[v]
#define X2 qu.ql()
#define A m.a
#define X4 Zh<char>
#define X5 u][v]
#define X6 lo[v]
#define X7 x=J[a],y=J
#define X8 >>19)*.000002
#define X9 i][j]
#define Va qh.ql[u]
#define Vb X xe,X qf,X
#define Vc (IN[IP++]-'0')
#define W 1.0
#define Ve E I
#define Vf a=0;a
#define Vg X qf,X qd
#define Vh Z4[b]-Z4[a]
#define Vi fill_n
#define Vj __builtin_ctz
#define Vk -0.002*rv
#define Vl Yh[b]-Yh[a]
#define Vm qo(s);
#define Vn )D X
#define Vo r.qj
#define Vp F Z1++v
#define Vq Z6<N;++i
#define Vr ;}I
#define Vs resize
#define Vt swap
#define Vu m.xq
#define Vv 1e-12
#define Vw Y1 O
#define Vx (I)
#define Vy Yo=a;k<b;k++
#define Vz m.dC
#define V0 k+1]
#define V1 memcpy(
#define V2 ){X
#define V3 )E{Y
#define V4 u,v)
#define V5 nth_element
#define V6 copy_n
#define V7 P u
#define V8 >>32)
#define V9 assign(N
#define Ua qc::qw
#define Ub j2[v]
#define Uc I v){Y
#define Ud .001*Xg
#define Ue ;Ye<N;k++
#define Uf s.qr
#define Ug hi[u]
#define Uh Gi+=m.uu;s.Ei+=m.uv
#define Ui )if(
#define Uj end()
#define Uk a,b)
#define Ul back
#define Um .001
#define Un ++P
#define Uo E K>
#define Up m.b
#define Uq sv(V4*Xg-.002*rv(V4
#define Ur Uf+=Vz;s.Uh;s.pe();
#define Us Xz+1
#define Ut ;memmove(p
#define Uu Yi[u]
#define Uv clear()
#define Uw I((
#define Ux =0;F
#define Uy h5[v]
#define Uz xr.p.Y8
#define U0 ){L
#define U1 qu.ch()
#define U2 I k
#define U3 )D if(
#define U4 J.data()
#define U5 s,qu,m
#define U6 W/T W,k8+s.h6)
#define U7 x=J[p1],y=J[p2
#define U8 Ze K
#define U9 Ze O
#define Wa F Zy
#define Wb V V
#define Wc ;}Yn
#define Wd lo[u]
#define We r.ql()
#define Wf v:xz[u]
#define Wg Zi Zv i=0;i
#define Wh true
#define Wi F v
#define Wj N-1
#define Wk i+1
#define Wl H Vf<N;
#define Wm E Zj M=0x1FFFFu;m.uu=Uw n1&M
#define Wn =Vx zo()
#define Wo Xh)if(yh[v]
#define Wp y==x||y==x+1)G
#define Wq Yr{Y(a<0||b<0)
#define Wr (Zj)
#define Ws Zk v)
#define Wt Xj-1]
#define Wu Zx,qc&w
#define Wv u:zs[v]
#define Ww >>16
#define Wx ~0ULL
#define Wy template<class
#define Wz 0;X
#define W0 q5&&qe
#define W1 j4.zi
#define W2 p[k]
#define W3 H Z1++v
#define W4 N;++k
#define W5 pair<I,I
#define W6 jm(s,m
#define W7 >>19)-I
#define W8 F t=0;t
#define W9 xn[1].k6
#define Qa P p1=A,p2=Xz
#define Qb P Yu=m.j,d=Us
#define Qc X)Gi*0.001;h3=(X)Ei*0.001
#define Qd Xv)-Uw o1 Xv+(o2 Xv+(o3 Xv
#define Qe uv+=Uw t Xv+(z Xv)-Uw l Xv
#define Qf [i])
#define Qg (ze&16383)
#define Qh T 0.,u4.xd-wf)-vk-1.e-12
#define Qi I(j2 Qf,Xa(lo Qf,Xa(hi Qf
#define Qj ]S v<0)G
#define Qk wa,wb,wc})
#define Ql Yd,RNG&r,qz&m
#define Qm v=0;Y2)v=v*10
#define Qn ;Zj e=qa[x][y]
#define Qo m.uv=Uw n1 Xv+(n2 Xv+(n3
#define Qp ;Y
#define Qq )S
#define Qr ==0
#define Qs Ze Yt
#define Qt Y1 X
#define Qu X qi
#define Qw ;Xe
#define Qx std::move
#define Qy ;}Zz
#define Qz J.Z3
#define Q0 qf*qy
#define Q1 qf,qd
#define Q2 b=0;b
#define Q3 Yp a,I b
#define Q4 Up-A,y=Us-Up,t V S x
#define Q5 S t>qi)Y3 X q4=(t-q8)
#define Q6 x3>=0?x3:ug[X2&4095]/xe
#define Q7 sizeof
#define Q8 reverse
#define Q9 -Z4
#define Ja }CW Y0
#define Jb 0;I
#define Jc 0;if
#define Jd J[a
#define Je J[c
#define Jf 1;if
#define Jg Z 1.,
#define Jh A=a;Up
#define Ji J[g-1]
#define Jj 0x9e3779b97f4a7c15ULL
#define Jk 1ULL<<
#define Jl -Yh
#define Jm p+x,Yy*y)
#define Jn s.jc(A,Xz);
#define Jo SR[Zr)a*N+b]
#define Jp qz m S!ux(U5)Vn d=W6
#define Jq Yb P Yu=Xz,cq=b-a,cr
#define Jr uu+=Uw t&Xk+(z&Xk)-Uw
#define Js 0.0
#define Jt copy
#define Ju __builtin_popcountll
#define Jv begin
#define Jw P v
#define Jx T 0
#define Jy G I
#define Jz Zh<X
#define J0 ;}Y
#define J1 };Zu
#define J2 Ys=qg
#define J3 Yd,Xx
#define J4 J[j
#define J5 k-1]
#define J6 xn[0].k6
#define J7 w[Zr)a*n
#define J8 y2+(b-a)
#define J9 w=0;w<h9;w++
#define Ka u=0;u<N;++u
#define Kb Wg<q Zw;i++)for(L&e
#define Kc t,Yy*x)Wc{V1 t,Jm Ut
#define Kd V1 t,p,Yy*x)Ut,Jm;V1
#define Ke 56&15)<uw&&na)u=xa[(
#define Kf (X
#define Kg Xj]
#define Kh ;}X
#define Ki ;k++)
#define Kj &&Xs>=4
#define Kk vw[u]
#define Kl [t-1]
#define Km (ze&8191)Qr
#define Kn Zh<pair<string,K>>
#define Ko vw[x]+vc[y]
#define Kp ++kt){Vq V2 qg=-1e6
#define Kq Uw o1&M)+(o2&M)+(o3
#define Kr G Vu=2;Jh=b;Xz=d-1
#define Ks Jr l&Xk+(h&Xk);m.Qe
#define Kt Q1,z4-1)){pr.fv(tk)
#define Ku __builtin_popcount
#define Kv ;L
#define Kw Z n
#define Kx e.to
#define Ky w.qt
#define Kz wd.n
#define K0 Zp>=qi
#define K1 q3,v)
#define K2 j5.Zk{
#define K3 =Xl(Wk)
#define K4 w.zn(s
#define K5 (k<64?a:b)
#define K6 *qy,-0.5*zj,2.0*zj
#define K7 i=Wj;i>=0;i--V7=ym
#define K8 U4+A,x=Q4<y){Kd p
#define K9 Q!(k&3)&&Zp>vf)Y3
#define Ha g[q[i]]Ui e.tu>Vv&&
#define Hb [i]-vw[j]:qv[X9-vc
#define Hc ;Zj l=sr(x,v),h=sr
#define Hd sr(y,v);m.Ks+(h Xv
#define He s);z9();fd(qe);zy(
#define Hf Wg<Zr)N*N;i++)SR[i
Zu RNG{Zo s;explicit RNG(Zo x):s(x?x:88172645463325252ULL){}Zo ql(){s^=s<<13;s^=s>>7;s^=s<<17;Y s Kh ch(){Y(ql()>>11)*(W/9007199254740992.0)Vr qj(I n){Y Vx(((ql()V8*(Zo)Wr n)V8;}};Ze E char*envs(E char*k,E char*d){E char*v=getenv(k)Qp v?v:d;}Ze X4 IN;Ze Zv IP=0;Y0 dd(){IN.Vs(1<<22);Zv jf=0 Zi;;Q jf==IN Zw)IN.Vs(IN Zw*2);Zv r=fread(IN.data()+jf,1,IN Zw-jf,stdin)S r==0)Y3 jf+=r;}IN.Vs(jf);IN.Zk 0);}Y0 wt(){Yk Xd&&(Xd==' '||Xd=='\n'||Xd=='\r'||Xd=='\t'||Xd=='\v'||Xd=='\f'))IP++;}Ze ll zo(){wt();ll Qm+Vc;Y v;}Ze Zj uc(){wt();Zj Qm+Wr Vc;v*=1000;if(Xd=='.'){IP++;Zj zj=100;Y2){v+=zj*Wr Vc;zj/=10;}}Y v;}Xn tw(){wt()U Qm+Vc S Xd=='.'){IP++U f=0.1;Y2){v+=Vc*f;f*=0.1;}}Y v;}Qs zp=4;Xi N;Ze ll L0,B;Ze Jz>Qv;Ze Zh<ll>h5,j2,ti;Ze Zh<Zj>SR;Ze Zh<K>>xz,zs;U8>lo,hi;Xn k8,r7;Y1 Zj sr Wq?0u:Jo;}Qt sv Wq?Js:Kf)(Jo&0x1FFFFu)*0.001;}Qt rv Wq?Js:Kf)(Jo Xv*0.001;}Qt wu(X h6){Y r7==0?Js:log(T k8+h6,Vv));}Xn qy=W;Qt tj(X h6,X qm,X dG Q r7==0)Y Js;if(qm>W||k8+h6+dG<W)Y wu(h6+dG)-wu(h6)U x=dG*qm;if(x>=0.05||x<=-0.05)Y wu(h6+dG)-wu(h6)Qp x*(W-x*(0.5-x*(W/3.0-x*0.25)));}Qt wv(X z V2 zc=z>-20.0?z:-20.0;zc=zc<Js?zc:Js;int32_t kb=(int32_t)(12102203.0f*(Xq)zc+1064986823.0f);Xq r;V1&r,&kb,Q7 r)U v=z>-20.0?Kf)r:Js;Y z>=Js?W:v;}U9 zk;Ze ll v2;Ze ll zx(Uo&p){ll yl=0,c=v2;F a:p){c+=j2[a]*yl;yl+=h5[a]J0 c;}Y0 mk(Uo&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N Ki{Zj v=SR[Zr)W2*N+p[V0];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y0 cj(Uo&p,X&h6,X&h3){ll Gi,Ei;mk(p,Gi,Ei);h6=(Qc;}Xn ww(Uo&p V2 h6,h3;cj(p,h6,h3)Qp wu(h6)-Kf)zx(p)/Kf)B-0.002*h3;}U9 q0(Uo&p Q(I)p Zw!=N)G K>qx(N,-1)Ue Q W2<0||W2>=N||qx[W2]!=-1)G qx[W2]=k;}Wa{if(qx[u]<Wd||qx[u]>Ug)G F Wf Ui qx[u]>=qx[v])G}Yj}Zu Data{I o,p;Xa e,l;};Ze Data tx V;U8>ym;Xi v3=0;Ze Zh<Zo>v4,vv;Vw ty Yr{Y(v4[Zr)a*v3+(b>>6)]>>(b&63))&1ULL;}Vw tz Yr{E Zo*da=&vv[Zr)a*v3],*ab=&v4[Zr)b*v3]H w=0;w<v3;++w)if(da[w]&ab[w])Yj G}Vw v5 Yr{Y a!=b&&!ty(Uk&&T lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!tz(Uk;Ja k9(){K>v6(N,0)H Zy F Wf)v6[v]++;ym.Uv;K>st;Wa if(!v6[u])st.Zk u);Yk!st.Y8 V7=st.Ul();st.pop_back();ym.Zk u)H Wf Ui--v6[v]Qr)st.Ws Vr h9=(N+63)/64;v3=h9;Zh<Zo>t0(Zr)N*h9,0),g5(Zr)N*h9,0)H K7[i]H Wf){t0[Zr)u*h9+v/64]|=Jk(v%64)H J9)t0[Zr)u*h9+w]|=t0[Zr)v*h9+w];}}Xp Jw=ym[i]H Wv){g5[Zr)v*h9+u/64]|=Jk(u%64)H J9)g5[Zr)v*h9+w]|=g5[Zr)u*h9+w];}}v4=g5;vv=t0;L ml=[&](E Zh<Zo>&bs,I u){K>v7;F J9){Zo x=bs[Zr)u*h9+w];Yk x P b=Y7(x);v7.Zk w*64+b);x&=x-1;}}Y v7;}H round=0;round<4;round++){O kl=Zn F K7[i];K>d=ml(t0,u)S d.Y8)D K>hs;Wi:d)hs.Zk Xw);sort(hs.Z3,hs.Uj)R qg=Ug Zi Zv k=0;k<hs Zw Ki qg=Z qg,hs[k]-Vx(k+1)Qq qg<Ug){Ug=qg;kl=Wh;}}Xp Jw=ym[i];K>a=ml(g5,v)S a.Y8)D K>ls;F u:a)ls.Zk Wd);sort(ls.rbegin(),ls.rend())R qg=X6 Zi Zv k=0;k<ls Zw Ki qg=T qg,ls[k]+Vx(k+1)Qq qg>X6){X6=qg;kl=Wh;}Xe!kl)Y3}}U9 df(E X4&v8,I q8,K>*v7=nullptr){K>v6(N,0)H Zy if(!v8[u])F Wf)v6[v]++;Zh<K>>wx(N+1);priority_queue<W5>,Zh<W5>>,greater<W5>>>km;L mo=Yp v,U2 Q X6<=k)km.push({Xw,v});Yn wx[X6].Ws;}H Zy if(!v8[u]&&v6[u]Qr)mo(u,q8);Yo=q8;k<N Ki{Wi:wx[k])km.push({Xw,v});wx[k].Uv S km.Y8)G L[h,v]=km.top();km.pop(Qq h<k)G if(v7)v7->Ws H w:xz[v]Ui--v6[w]Qr)mo(w,k+1);}Yj}Wy t1,class ck>U8>kn(t1 v9,ck cl){K>pb(N),dh(N),x0;X4 v8(N)W3){pb[v]=zs[v]Zw;++dh[Xw];}Ye<W4 P qk=0,ne=k Zi;ne<N;++ne){qk+=dh[ne]S qk>=ne-k+1)Y3}I qg=-1,q3=k?x0.Ul():-1;X q7=-Z8 W3 Q v8[v]||pb[v]||X6>k||Xw>ne||Xw<k Vn x=v9(K1 S x>q7){qg=v;q7=x;}Xe qg<0)Y{};x0.Zk qg);v8[qg]=1;--dh[hi[qg]]H v:
xz[qg])--pb[v];cl(qg)J0 x0;}U8>kc(E function<X(I,I)>&v9){Y kn(v9,[]Vx{});}U8>x8(Uo&dj){K>z8(N)Ue)z8[dj[k]]=k;Y kc(Yp,Uc-Kf)z8[v];});}Xn va=W;Qt t2 Yr{Y sv(Uk-0.002*va*rv(Uk;}Xn zm(Uc Uy==0?1e18:Kf)Ub/Kf)Uy;}Zu nf{Zu h3{I to;X tu;I us;};Zh<Zh<h3>>g;K>b7,it;explicit nf(I n):g(n),b7(n),it(n){}Zz ko(Yv,I b,X c){g[a].Zk{b,c,Vx g[b]Zw});g[b].Zk{a,0,Vx g[a]Zw-1});}O bfs(I s,I t){fill(b7.Z3,b7.Uj,-1);b7[s]=0;K>q{s}Kb:Ha b7[Kx]<0){b7[Kx]=b7[q[i]]+1;q.Zk Kx)J0 b7[t]>=0 Kh g6(I v,I t,X f Q v==t)Y f;F&i=it[v];i<Vx g[v]Zw;i++){h3&e=g[v][i]S e.tu>Vv&&b7[Kx]==b7[v]+1 V2 d=g6(Kx,t,Z f,e.tu)Qq d>Vv){e.tu-=d;g[Kx][e.us].tu+=d;Y d;}}}Y 0 Kh ut(I s,I t V2 f=0;Yk bfs(s,t)){fill(it.Z3,it.Uj,0);Yk X d=g6(s,t,1e300))f+=d J0 f;}X4 wy(I s){X4 pc(g Zw,0);K>q{s};pc[s]=1 Kb:Ha!pc[Kx]){pc[Kx]=1;q.Zk Kx)J0 pc;}};U8>vo(E X4&mp){K>q2(N,0)H Z1 v++Ui mp[v])F Wv Ui mp[u])q2[v]++;priority_queue<pair<X,I>>pq;Xh)if(mp[v]&&!q2[v])pq.push({zm(v),-v});K>v7;Yk!pq.Y8 Jw=-pq.top().Ys;pq.pop();v7.Ws H w:xz[v]Ui mp[w]&&--q2[w]Qr)pq.push({zm(w),-w})J0 v7;}CW U8>yo(Qu){X4 yh(N,1)R kp=N;K>v7;Yk kp>0&&Zp<qi){K>mq;Wo){O ok=Wh;F Wv Ui yh[u]){ok=Zn Y3 Xe ok)mq.Ws Vr yp=-1;Wi:mq)if(Uy==0){yp=v;Y3 Xe yp>=0){v7.Zk yp);yh[yp]=0;kp--;D}I mr=mq[0]H v:mq)if(zm(v)>zm(mr))mr=v;X4 h8(N,0);h8[mr]=1;X vb=zm(mr),zj=1;Wo)zj+=Ub+vb*Uy H g7=0;g7<40;g7 Un s=N,t=N+1;nf d(N+2)U qx=0;Wo V2 w=Ub-vb*Uy S w>0){d.ko(s,v,w);qx+=w;}Xf w<0)d.ko(v,t,-w)H Wv Ui yh[u])d.ko(v,u,1e300)Kh f=d.ut(s,t)S qx-f<=1e-9*zj)Y3 X4 zb=d.wy(s),ha(N,0)U sp=0,so=Jb b8=0;Wo&&zb[v]){ha[v]=1;sp+=Ub;so+=Uy;b8++Qw!b8||so<=0)Y3 X nl=sp/so;if(nl<=vb*(1+Vv))Y3 vb=nl;h8=ha;}K>part=vo(h8)H v:part){v7.Ws;yh[v]=0;kp--;}Xe kp>0)Wi:vo(yh))v7.Ws;Y v7;Ja wz(Kn>&j5,Xx,Qu){Zh<ll>ms(N*N),mt(N)H Ka)Vp){ll ud=T 0LL,Uy*j2[u]-h5[u]*Ub);ms[u*N+v]=ud;mt[v]+=ud;}Xo cm[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi X qf:cm Q Zp>qi)Y3 L x9=mt;L q7=Yp q3,Uc t2(K1/va-qf*X(x9[v])/B+0.04*U1/N;}Kv cn=Yp u){Vp)x9[v]-=ms[u*N+v];}Kv x0=kn(q7,cn)S q0(x0))K2"joint",Qx(x0)});}}U8>w0(E Jz>&w,I n,X sign){Xo INF=Z8;Jz>u(n+1,0),v(n+1,0),w1(n+1);K>p(n+1,0),tk(n+1,0);X4 t3(n+1)H i=1;i<=n;i++){p[0]=i;I j0=0;fill(w1.Z3,w1.Uj,INF);fill(t3.Z3,t3.Uj,0);do{t3[j0]=1;I i0=p[j0],j1=Wz zn=INF;Xo*jk=&w[Zr)(i0-1)*n]H j=1;j<=n;j++Ui!t3[j]V2 kq=sign*jk[j-1]-u[i0]-v[j]S kq<w1[j]){w1[j]=kq;tk[j]=j0;Xe w1[j]<zn){zn=w1[j];j1=j;}}Yf<=n;j++Ui t3[j]){u[p[j]]+=zn;v[j]-=zn Wc w1[j]-=zn;j0=j1;}Yk p[j0]!=0);do{I j1=tk[j0];p[j0]=p[j1];j0=j1;}Yk j0)J0 p;}CW U8>pd(X&ja P n=N+1;Xo co=-1e7;Jz>w(Zr)n*n,co)Wl a++)F Q2<N;b++Q!v5(Uk)D J7+b]=t2(Uk;}Xh Q X6==0)w[Zr)N*n+v]=Jc(Xw==Wj)w[Zr)v*n+N]=0;}L p=w0(w,n,-1);K>t4(n)H j=1;j<=n;j++)t4[p[j]-1]=j-1;ja Ux Vf<n;a++)ja+=J7+t4[a]];K>cp(n,-1)Kv ng=[&](){fill(cp.Z3,cp.Uj,-1)R c Ux s=0;s<n;s++Ui cp[s]<0 P x=s;Yk cp[x]<0){cp[x]=c;x=t4[x];}c++J0 c;}R g8=ng();Yk g8>1 V2 qg=-Z8 R ba=-1,bb=-1;F Vf<n;a++V2 wa=J7+t4[a]]H b=a+1;b<n;b++Ui cp[a]!=cp[b]V2 g=J7+t4[b]]+w[Zr)b*n+t4[a]]-wa-w[Zr)b*n+t4[b]]S g>qg){qg=g;ba=a;bb=b;}}}Vt(t4[ba],t4[bb]);g8=ng();}K>g9;F x=t4[N];x!=N;x=t4[x])g9.Zk x)Qp g9;}HX Zu qb{K>p,qx;Zh<ll>PO,PP;ll qr=0,Gi=0,Ei=Wz h6=0,h3=0,qm=W;Zz pe(){h6=(Qc;qm=(k8+h6>=W)?(W/(k8+h6)):2.0 Qy jb(Uo&perm){p=perm;qx.V9,0);PO.V9+1,0);PP.V9+1,0);jc(0,Wj);qr=zx(p);mk(p,Gi,Ei);pe()Qy jc(Yv,I c){Yo=a;k<=c Ki{qx[W2]=k;PO[V0=PO[k]+h5[W2];PP[V0=PP[k]+j2[W2];}}X h1(V3 wu(h6)-Kf)qr*qy-0.002*h3 Vr at(U2 V3(
k<0||k>=N)?-1:W2;}J1 qz{I xq=0,a=0,b=0,c=0,uu=0,uv=0,j=0;ll dC=0;};Y1 Zz jd(Yd,qz&m P Yu=Xz;I pa=Xl(a-1),x1=Jd],xb=J[b-1],y1=J[b],yc=Je],nc=Xl(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wm)+(n2&M)+(n3&M))-Kq&M));Qo Qd);ll OA=Vh,PA=Vl,OB=Z4[c+1]Q9[b],PB=Yh[c+1]Jl[b];Vz=OB*PA-OA*PB;}Vw qp(Jq=c-b+Jf(cq<=cr){Vy)F y:xz[Y6]P q=Yi[y]S q>=b&&q<=c)G}}Yn{Yo=b;k<=c Ki F x:zs[Y6]P q=Yi[x]S q>=a&&q<b)G}}Yj}Vw p9(Jq=c-b+1;Vy Ui k+cr>hi[Y6])G Yo=b;k<=c;k++Ui k-cq<lo[Y6])G Y qp(Xt;}Y1 Zz w2(Yc P*p=K8+y,Kc+y,p,Yy*x);V1 p,t,Yy*y);}Jn}Y1 Zz ue(Yd,qz&m Qa;I U7],a=Xl(p1-1),b=J[p1+1],c=J[p2-1],d=Xl(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wm)+(n2&M)+(n3&M)+(n4&M))-Kq&M)+(o4&M));Qo Xv+(n4 Qd+(o4 Xv);ll OM=Z4[p2]Q9[p1+1],PM=Yh[p2]Jl[p1+1];Vz=(h5[y]-h5[x])*PM+h5[y]*j2[x]+OM*j2[x]-h5[x]*j2[y]-OM*j2[y];}Vw jl(Yb Qa,U7]H z:xz[x]P q=Yi[z]S q>p1&&q<=p2)G}F z:zs[y]P q=Yi[z]S q>=p1&&q<p2)G}Yj}Vw kr(Yb Qa,U7]S hi[x]<p2||lo[y]>p1)G Y jl(Xt;}Y1 Zz tl(Yc){Vt(J[A],J[Xz]);Jn}Y1 I yq(Xx Q N<=1)Y 1;Zo r=X2;Zj hi32=Wr(r V8,lo32=Wr r;I lim=(lo32<3435973837u)?Z Wj,12):(Wj)Qp 1+Vx(((Zo)hi32*Wr lim)V8;}Ze Zh<K>>q9;U8>yr,ks;Xn vw V,vc V,qv Wb,j6,w3,pf;Xi z4;Xn nh Wb,ea;Ze ll ct Wb;Xi cu V,t5 V;Y0 w4(){Wa{I l=0,n=0;ll a V;Xh)if(u!=v Q ty(V4||Xw<=Wd)++l;Xf!ty(v,u)&&X6<Ug)a[n++]=Uy*j2[u]-h5[u]*Ub;}sort(a,a+n);ll*p=ct[u];p[l]=0;Ye<n;++k)p[l+V0=p[l+k]+a[k]R x=cu[u]=T l,Wd),y=t5[u]=Z l+n,Ug);ll kd=*min_element(p+x,p+y+1);Yo=x;k<=y Ki W2-=kd;}Wa Xh P l=T cu[u],cu[v]-1),r=Z t5[u],t5[v]-1)S l>r){nh[X5=1e5;D}L f=Yp k){Y ct[u][k]+ct[v][V0;};Yk l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yn r=m;}nh[X5=qy*f(l);}}Y0 ke(X t){j6=.72;w3=.55;pf=.48;z4=4;F Ka)Vp)qv[X5=v5(V4?sv(V4*t-.002*rv(V4-ea*nh[X5:-1e9;F kt=0;kt<z4;Kp,J2;Yf<N;++j V2 q=kt%2?qv[j]Hb[j]S q>qg)J2,qg=q;Xf q>Ys)Ys=q;Xe qg<-10)qg=Jc(Ys<-10)J2;X&x=kt%2?vc[i]:vw[i];x=.55*x+.45*(w3*Ys+(1-w3)*qg);}}}Y0 ku(Yd){F kt=0;kt<2;Kp;Yf<N;++j Q Yi[kt%2?i:j]==1+Yi[kt%2?j:i]Vn q=kt%2?qv[j]Hb[j];qg=T q,qg)Qw qg<-10 Vn&x=kt%2?vc[i]:vw[i];x=(x+qg)*.5;}}}Y0 z9(){q9.V9,{})Wl++a U0&jk=q9[a]H Q2<N;++b)if(v5(Uk)jk.Zk b)R qk=Z 24,I(jk Zw));partial_sort(jk.Z3,jk.Z3+qk,jk.Uj,Yp x,I y){Y qv[a][x]-j6*vc[x]>qv[a][y]-j6*vc[y];});jk.Vs(qk);}yr.assign(Zr)N*24,0);ks.V9,0)Wl++a){ks[a]=Vx q9[a]Zw;Jt(q9[a].Z3,q9[a].Uj,yr.Z3+Zr)a*24);}}Zu ys{I ql V[16];C char yt V[16][16],zv V[16];Zz uf(){Xp)Yf<qk;j Un n=0;Ye<qk;k++Ui ql[i][k]>=0&&ql[i][k]!=ql[X9)yt[X9[n++]=k;zv[X9=n;}}I yu(I i,I j,C yv P n=zv[X9;Y n?yt[X9[(yv*n)>>8]:j Vr qk=0,vd=0;Zz cv(Yd){Vq)ql[Kg][vd]K3;vd=(vd+1)&15;qk=Z qk+1,16);uf();}};Ze ys qh;Xi zq V,zw V;Xi yw V,xa V,na;Xi eb,uw;Xn ec,j7;Y0 ve(J3 Q N<4)Y;Xn ev V,t6 V;Z6+1<N;++i P a=Kg,b=Xj+1];ev[i]=sv(Uk*Xg Vk(Uk R t7=0;Yf<Xs;j++)t7+=qh.ql[a][j]==b;yw[a]=t7;ev[i]+=ec*(Um+40*Xg)*t7/16.;t6[i]=ev[i];}na=0;yw[J.Ul()]=0;Yf<N;j++Ui yw[j]<eb)xa[na++]=j;I ed=((Wj)*58)/100;V5(t6,t6+ed,t6+(Wj))U thr=t6[ed]R q8=0;Vq Q Wk==N||ev[i]<thr||i-q8+1>=16||!Y5(16)){Yo=q8;k<=i;++k){zq[Y6]=i-k+1;zw[Y6]=k-q8+1;}q8=Wk;}}}Xi yx V,ji=0;Xn mu V;Y0 pg(Yd){Ze pair<X,I>xd V;I n=0;Ye+1<W4 P a=Y6,b=J[V0 U v=sv(Uk*Xg Vk(Uk;xd[n++]={v-T v,mu[a])-pf*vc[b],a};}ji=T 1,Kw,N/10));V5(xd,xd+ji-1,xd+n);Z6<ji;++i)yx[i]=xd[i].Ys;}U9 ux(J3,qz&m,C qe=0){Zo r0=X2;Zj b0=Wr(r0 V8,b1=Wr r0;if(N>=5&&b0<(qe?3650722201u:2018634629u
)P x=Vx(((Zo)b1*Wr N)V8,y;{Ve xb=Yi[yx[((b1 Ww)*Wr ji)Ww]],msk=-Vx((ji!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Ve px=J[x];E Zj cs=Z qe?qe:24u,Wr ks[px]);Zo r1=X2 R uy=Jc(qe Kj&&(r1 V8<1073741824u Jw=qh.ql[px][Y5(Xs)Qj y=X1;}Xf!cs||Wr(r1 V8<687194767u)y=Vx(((Zo)Wr r1*Wr N)V8;Yn{Zj k1=1u+Wr(((Zo)Wr r1*cs)V8 R mv=yr[Zr)px*24+Y5(Vx k1)];y=Yi[mv&0xFFFF];uy=mv Ww;Xe Wp Zo r2=X2 R glim=(qe||Wr(r2 V8<2576980378u)?Z 6,N):N;I kk=1+Vx(((Zo)Wr r2*Wr glim)V8;E O lt=x<y;O sd=(r2&1ULL)!=Jc(uy&&((r2>>40)&3ULL))sd=(uy==2)S qe&&((r2>>42)&7ULL)<3ULL P clen=sd?zq[J[y]]:zw[px];kk=clen Vr a1=sd?x+1:Jx,x-kk+1),b1p=sd?y:x+1,c1=sd?Z Wj,y+kk-1):y-1;I b2=sd?Z x,y+kk):T y+1,x-kk+1);Vu=0;A=lt?a1:y;Up=lt?b1p:b2;Xz=lt?c1:x;jd(Xt;Yj}if(N>=3&&b1<1073741824u P p1=Y5(N),d=1+yq(qu),p2=p1+d;if(p2>=N)G Vu=1;A=p1;Xz=p2;Up=-1;ue(Xt;Yj}Zj rl=Wr(X2 V8 R jf=1+(rl>=2362232013u)+(rl>=3435973837u)S rl>=3951369912u)jf=4+Y5(5)R d=yq(qu),i=Y5(N);E O fw=(X2&1ULL)!=0;Vu=0;A=fw?i:i-d;Up=fw?i+jf:i;Xz=fw?i+jf+d-1:i+jf-Jf(A<0||Up<=A||Xz<Up||Xz>=N)G jd(Xt;Yj}Vw four(J3,qz&m,I qn,I yy){Zo r=X2 R x=Y5(N),y S(r&7)<2&&ji)x=Yi[yx[Y5(ji)]]R u=J[x]S(r&24)&&ks[u])y=Yi[yr[24*u+Y5(1+Y5(Z 12,ks[u])))]Xu];Xf(r&32)Kj Jw=Va[Y5(Xs)Qj y=X1 Wc y=Y5(N)S Wp Yv=Z x+1,y),c=T x+1,y)R p=1+Y5(qn),q=1+Y5(qn)S(r&192)Qr)p=zq[J[y]],q=zw[u]S((r>>12)&15)<(C)yy)q=p;I b,d;if(r&512){b=a;d=c;a-=p;c-=q Wc b=a+p,d=c+q;if(a<0||b>=c||d>N)Kr;m.j=c;L ni=Xy P x=Xl(i-1),y=Xl(j-1),v=Xl(i),w=Xl(j)Hc(y,w),t=sr(x,w),z=Hd);};ni(a,c);ni(b,d);Vz=(Z4[d]Q9[b])*(Yh[c]Jl[a])-(Yh[d]Jl[b])*(Z4[c]Q9[a]);Yj}Vw yz(Yb Qb;Vy)Wi:xz[Y6]Ui X1>=b&&X1<d)G Yo=c;k<d Ki Wi:zs[Y6]Ui X1>=b&&X1<c)G Yj}Vw t8(Yb Qb;Vy Ui k+d-b>hi[Y6])G Yo=c;k<d;k++Ui k+a-c<lo[Y6])Jy uz=d-c-(b-a)S uz)Yo=b;k<c;k++Ui k+uz<lo[Y6]||k+uz>hi[Y6])G Y yz(Xt;}Y0 tn(Yc Qb;I y2 V;L p=U4;Jt(p+a,p+b,y2);Jt(p+c,p+d,J8)Ut+a+(d-c),p+b,(c-b)*Yy);Jt(y2,J8,p+d-(b-a));Jt(J8,J8+(d-c),p+a);s.jc(a,d-1);}Vw je(Yb){Y Vu==2?t8(Xt:Vu==0?p9(Xt:kr(Xt;}Y1 Zz z7(Yc Q Vu==2)tn(Xt;Xf Vu==0)w2(Xt;Yn tl(Xt;Ur}Qt jm(Yb,I t9,X qf=W Q t9==0)Y-Kf)Vz*qy;Xo v=tj(s.h6,Xg,Kf)m.uu*0.001)-qf*Kf)Vz*qy-Kf)m.uv*2e-6;Y(Uf+Vz>B&&Vz>0)?-Z8:v;}Xn ph(J3,I t9 V2 w5=Jb b8 Ux it=0;it<4000&&b8<600;it++){Jp,t9)S d<0&&isfinite(d)){w5+=-d;b8++;}}Y b8?(w5/b8)/0.9:1e-6;}Ze qb xr;Xn xs=-Z8;Y0 qo(Yd Q Uf>B)Y;X f=s.h1(Qq f>xs){xs=f;xr=s;}}Y0 y3(Zx,Xx,Qu){qb pj=s;X T0=ph(s,qu,0),rz=T0,xe=W/rz,q8=Zp Zi long it=0;Uf>B;it++Q(it&255)Qr V2 t=Zp Q5/T 1e-9,qi-q8);rz=T0*pow(1e-4,q4);xe=W/rz;}Jp,0)S d<0&&U1>=wv(d*xe)U3!je(Xt)D z7(Xt S Uf<pj.qr)pj=s;}s=Qx(pj);}Zu qc{Qs za=1000000;O xo=Zn I zi=0,qt V={},h7 V,xf V;alignas(32)Xa ee[528]{},ef[528]{},qv[528]{};Zz cw(Yd){Ye<W4 P&w=xf[Y6];w=Yx w+(h7[k]?2:-1),4,20);}jb(s);Ye<W4)qt[V0=qt[k]+h7[k];zi=qt[N];}Xi qw(I v,U2){Y T{0,X6-k,k-Xw})Qy vx(Yd,U2 Jw=Y6;ee[k]=X6-k;ef[k]=k-Xw;qv[k]=xf[v];h7[k]=qv[k]*qw(v,k)Qy jb(Yd){Ye<W4)vx(s,k)Vr zd(E qz&m V3 zi?qt[Us]-qt[A]:0;}using h0=Xr __attribute__((__vector_size__(16)));Wy w6>O dk(I j3,I to,I sh,I&q6,w6&xt)E{if(j3>to)Yj I i=j3;Ze E h0 id={0,1,2,3,4,5,6,7};h0 w5{},yp{}Kv cx=[](E Xa*p){h0 v;V1&v,p,Q7 v)Qp v;}Zi;i<=to;i+=8){h0 x=cx(ee+i)-Xr(sh),y=cx(ef+i)+Xr(sh);h0 d=x>y?x:y;d=d>yp?d:yp;if(i+7>to)d&=id<=Xr(to-i);h0 vf=d>Xr(8)S __builtin_memcmp(&vf,&yp,Q7 vf))G w5+=d*cx(qv+i);}q6+=w5[0]+w5[1]+w5[2]+w5[3]+w5[4]+w5[5]+w5[6]+w5[7]Qp!xt(q6);}Wy w6>I zn(Yb,I pk,w6 xt)E{if(xo)Y 0;E Yg=Xz
;if(Vu==2 P j=m.j,d=c+1,z=-pk S!dk(a,b-1,d-b,z,xt)||!dk(j,c,a-j,z,xt)||!dk(b,j-1,d-j-b+a,z,xt))Y za;Y z;Xe Vu P X7[c],u=qw(x,c),v=qw(y,a)S T V4>8)Y za;Y qv[a]*u+qv[c]*v-h7[a]-h7[c]Vr q6=-pk;if(ef[a]+c-b+1>8||ee[b]+b-a>8)Y za S!dk(a,b-1,c-b+1,q6,xt)||!dk(b,c,a-b,q6,xt))Y za;Y q6 Qy kf(Yb,I q6 Q xo)Y;Ve cy=zi;zi+=q6;E Yv=A,c=Xz;if(Vu==1){vx(s,a);vx(s,c)Wc Yo=a;k<=c;++k)vx(s,k)S zi){Yo=cy?a:0;k<=(cy?c:Wj);++k)qt[V0=qt[k]+h7[k]S cy&&q6)Yo=c+2;k<=N Ki qt[k]+=q6;}}};Xn eg;Ze Xo y4=0.253,eh=1.29,w7=1.16;Ze Xo drop=2.4;Y0 fa(Yd,I u P i=Uu,qk=Wz r=1./(Y4)U xd[24],zj=0.002+100.0*Xg;I*jk=yr.data()+24*u;Wi:q9[u]P j=X1,p=Xl(j-1)U ej=sv(V4*Xg Vk(V4,lost=sv(p,v)*Xg Vk(p,v)R dv=Ua(v,i+(i<j)),du=Ua(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z4[j]Q9[Wk],pm=Yh[j]Jl[Wk];dCv=Uy*pm-Ub*om;dCu=om*j2[u]-pm*h5[u]Wc{ll om1=Z4[Wk]Q9[j+1],pm1=Yh[Wk]Jl[j+1],om2=Z4[i]Q9[j],pm2=Yh[i]Jl[j];dCv=om1*Ub-pm1*Uy;dCu=h5[u]*pm2-j2[u]*om2 Kh ek=zj*Z 0.5,0.06*dv)+Yx 0.65*X(dCv)K6)U el=zj*Z 0.5,0.06*du)+Yx 0.65*X(dCu)K6)R mv=((ek<=el?2:1)<<16)|v;X mw=p<0?0:lost-vw[p]U q7=ej-eg*nh[X5-pf*mw-(1-pf)*vc[v]*j6-Z ek,el)-zj*(0.25*abs(i-j)/N)S p>=0)q7-=j7*zj*(yw[p]/16.0)S v==q9[u].Xb())q7+=.35*zj;X z=ej*r,reg=z-(vc[v]+Kk)*r,di=abs(Wk-j),em=r*nh[X5 U pu=dCu*(r*qy),pv=dCv*(r*qy)U pl=Yx Z pu+.1*du,pv+.1*dv),-1.,3.)U j4=.29*Z 8.,.2*Z du,dv))-.74*Jg.2*du)-.54*Jg.2*dv)U jo=1.9*z+3.02*reg-1.16*T 0.,reg)-1.18*mw*r-1.37*Jg em);jo+=j4-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q9[u].Xb());jo-=eh*(p>=0?yw[p]/16.:0.);jo-=w7*(.39*Yx pu,-1.,3.)+.25*Yx pv,-1.,3.)-.24*Yx Z pu,pv),-1.,2.)+.71*pl+.51*Yx pl,0.,2.));q7=(1.-y4)*q7*(r*4.9)+y4*jo-drop*(Wk==j)R k=qk++;Yk k&&xd[J5<q7){xd[k]=xd[J5;jk[k]=jk[J5;--k;}xd[k]=q7;jk[k]=mv;}}Xn kv(Yd V2 w5=Js;Vp)w5+=abs(X(Uy)*Yh[N]-X(Ub)*Z4[N])*qy;Y Yx 0.003*N/(w5+0.1),0.45,4.0);}Xi u0 V[32],fb[25][32];Ze Zj qa Wb;Y0 fc(I u,C sh P cs=Z sh,(C)ks[u]);Z6<32;++i P h=fb[cs][i];u0[u][i]=cs?yr[u*24+h]:u;}}Y0 fd(C sh){Z6<=N;i++)qa[i][N]=qa[N][i]=0;Yo=1;k<=24;++k V2 en=0,g=Jb j Ux i=1;i<=k;++i)g+=W/i;Z6<k;++i){en+=g/k;g-=W/(Wk);Yk j<32&&(j+.5)<32*en)fb[k][j++]=i;}}F Ka){fc(u,sh)W3)qa[X5=(sr(V4&Xk+((sr(V4 Xv<<19);}}Xi fe=2,GAP=6,ff=3;Zu eo{Qs h4=4,h9=16;Zu Cell{I n=0,x[h4];Xq z[h4];Zz Uv{n=0 Qy ko(Xq v,I j Q n==h4&&v<=z[h4-1])Y;I p=Kw,h4-1);Yk p&&v>z[p-1])x[p]=x[p-1],z[p]=z[p-1],p--;x[p]=j;z[p]=v;n=Kw+1,h4);}}v7 V,in V;Zu Part{Yv,b,l,h,Xm,q3;Xq qr[h9]R X0(V3 b-a;}}jk V;Qs x2=Jb X0=0,Ul V,fwd V,ql V,jj V;O km=false,dl=Zn X dh=.19;alignas(32)Xq z8 Wb;Xq qs V,q2 V;Zz dk(Yd,X f Q Xs<6||f>=.972)Y;km=Wh;dh=f+((x2&1)?.024:.053);dl=zk;X0=Jb qn=(x2&2?8:x2&4?14:11)U r=1./(Y4)H i=0,a=0;i<N;i++V7=Kg,v K3;jj[u]=Xl(i-1);ql[u]=v;v7[u].Uv;in[u].Uv S v>=0&&i-a<8 P b8=0;Yf<Xs;j++)b8+=Va[j]==v;X q=r*(Uq-Kk-vc[v]Qq 16.*b8/Xs+Yx 5.*q,-4.,3.)>qn)D}L&p=jk[X0];p.a=a;p.b=Wk;p.Xm=Jd];p.q3=u;p.l=0;p.h=N-p Zw;Yo=a;k<=i;k Un y=Y6;Ul[y]=k-a+1;fwd[y]=Wk-k;p.l=T p.l,lo[y]-k+a);p.h=Z p.h,hi[y]-k+a)S!(x2&8)){F h:zs[y]Ui Yi[h]<a)p.l=T p.l,Yi[h]+1)H h:xz[y]Ui Yi[h]>i)p.h=Z p.h,Yi[h]-p Zw);}}X Xm=1e9;ll op=Z4[Wk]Q9[a],pin=Yh[Wk]Jl[a]U xx[h9]H h=0;h<h9;h Un k=(h*N+N/2)/h9;I d=T{0,p.l-(h+1)*N/h9,h*N/h9-p.h})U z=(Z4[k]*pin-Yh[k]*op)*qy*r;xx[h]=z+.103*Z d,12)+.002*d;Xm=Z Xm,xx[h]);}F h=0;h<h9;h++)p.qr[h]=xx[h]-Xm;q2[X0]=Xq(Kk*r);qs[X0]=Xq(vc[p.Xm]*r);++X0;a=Wk;}Z6<X0;i++U0&a=jk[i]R u=a.q3;Yf<X0;j++U0&b=jk[j]R v=b.Xm;Xq&z=z8[X9;z=-1e3f;if(i==
j||qv[X5<-10)D Xq qf=.95f;Ye<h9 Ki qf=Z qf,a.qr[k]+b.qr[k]);Xq kk=Z 12,T{0,a.l+a Zw-b.h,b.l-a.h-a Zw}));Xq y5=Jg X(abs(b.a-a.b))/N);z=r*(Uq)-(x2&16?.24f:.64f)*qf-.03f*kk-.19f*y5;}}W8<(x2&32?0:4);t++)Z6<X0;i++){Xq qg=-1.e3,J2;Yf<X0;j++){Xq x=t&1?z8[j][i]-q2[j]:z8[X9-qs[j]S x>Ys){Ys=Z qg,x);qg=T qg,x);}Xe qg<-20 U3 Ys<-20)J2;Xq&p=t&1?qs[i]:q2[i];p+=.67f*(.57f*qg+.43f*Ys-p);}Z6<X0;i++V7=jk[i].q3;Yf<X0;j++Q j==Wk||z8[X9<-20 Y9 v=jk[j].Xm;Xq jp=z8[X9-.84f*(q2[i]+qs[j]);v7[u].ko(jp,v);in[v].ko(jp,u);}}}I qk(Yd,I u,O zd)E{U2=Jf(zd P i=Uu;Yk k<Ul[u]&&k<=i&&jj[Xj+1-k]]==Xj-k])k++Wc{I i=Uu;Yk k<fwd[u]&&i+k<N&&ql[Xj+J5]==Xj+k])k++J0 k Vr nj(I u,I e,Zo x)E{if(!km||dl!=zk||x2&64||Uw x>>50)&7)>((x2&128)?5:2))Y e;L&q=v7[u]S!q.n)Y e;Y q.x[((x>>54&255)*q.n)>>8];}};Ze eo xg;Vw ep(J3,qz&m){Zo r=X2 R u=Uw Zo(Zj(r))*N)V8 S I(r>>Ke(r Ww Xu)*na)Ww];Xf(r&3)Qr&&ji)u=yx[((r Ww Xu)*ji)Ww]R id=0,x=Uu,e=u0[u][(r>>35)&31];e=xg.nj(u,e,r)R v=e Xu;if(Uw r>>47)&7)<fe Kj){id=((r>>56)*Xs)>>8;v=Va[id]S v<0||Xl(x+1)==v){id=qh.yu(u,id,(r>>4)&255);v=Va[id Qj}e=v Vr y=X1 S Wp O q2=x<y;O zb=((e Ww)&&((r>>40)&3))?O(e Xv:O(r>>42&1)R kk=1+Uw(r>>50 Xu)*GAP)>>14)S Uw r>>43)&7)<ff)kk=zb?zq[v]:zw[u];{if(zb?(x+I(q2)<X6-8||x+I(q2)>Xw+8):(y-I(q2)<Wd-8||y-I(q2)>Ug+8))G Xe!(e Ww)&&fe>I(r>>47&7)Kj P nk=id;kk=Jf(zb){Yk y+kk<N&&qh.ql[J[y+kk-1]][nk]==J[y+kk])++kk Wc{Yk x>=kk&&qh.ql[J[x-kk]][nk]==J[x+1-kk])++kk;}}I z=zb?y+kk:x+1-kk;Yv=A=q2?Z x+1,Jx,z)):y;I b=Up=q2?(zb?y:x+1):Z x,T y+1,z))R c=q2?T y,Z N,z)):x+1;Xz=c-1;I i=a?Jd-1]:N,j=J[b-1],k=Je-1],h8=Jd],h7=J[b],ha=c==N?N:Je];Zj g=qa[i][h7]+qa[j][ha]+qa[k][h8],h=qa[i][h8]+qa[j][h7]+qa[k][ha];m.uu=I(g&Yz-I(h&Yz;m.uv=I(g W7(h>>19);Vz=(Z4[c]Q9[b])*(Vl)-(Yh[c]Jl[b])*(Vh);Yj}Xi vy V[6],xc V,dm;Xn er,jx;Ze Xa kw Wb;Y1 I pn(Yd,Yv,I c V7=Jd-1],v=Je-1],X7[c]Qp kw[u][y]+kw[v][x]-kw[u][x]-kw[v][y];}Y0 y6(Yd,I u P a=Uu+1,n=0,k[6]S a<N)F z=0;z<ks[u];z Un b=Yi[yr[24*u+z]Xu]R d=abs(b-a)S!b||d<2 Y9 v=J[b-1],X7[b]R h8=Ua(x,b)+Ua(y,a)R B=Ua(u,b-1)+Ua(v,a-1)R g=pn(s,Uk-I(er*28000*Kf(d)/N+.16*Z 9,Z h8,B)))Qq n>=6&&g<=k[5]Y9 t=Kw,5);Yk t&&k Kl<g)k[t]=k Kl,vy[u][t]=vy[u]Kl,--t;k[t]=g;vy[u][t]=y;n=Z 6,n+1);}xc[u]=n;}Vw es(Ql,I qn,I yy V7=Vo(N),x=Uu+1 S!xc[u]||x>=N)Jy y=Yi[vy[u][Vo(1+Vo(xc[u]))]]S x>y)Vt(x,y)S!x||x+1>=y)G Yv=0,b=0,c=0,d=Wz qg=-1e99;Yf<dm;j++){Zo w=We R i=1+Uw(w V8*qn)V8 R k=(w&15)<(C)yy?i:1+Uw(w>>8 Xu)*qn)Ww)R h8=x-(w&16?i:0),ha=y-(w&16?k:0),B=h8+i,h7=ha+k S!h8||h8<0||B>=ha||h7>=N Y9 f=w&16?pn(s,h8,ha):pn(s,B,h7);ll qr=(Z4[h7]Q9[B])*(Yh[ha]Jl[h8])-(Yh[h7]Jl[B])*(Z4[ha]Q9[h8])U q=f-qr*jx;if(q>qg)qg=q,a=h8,b=B,c=ha,d=h7,Vz=qr;Xe!a)Kr;m.j=c;L ko=Xy P x=Wt,y=J4-1],v=Kg,w=J4]Hc(y,w),t=sr(x,w),z=Hd);};ko(a,c);ko(b,d);Yj}Xn ug[4096];Xi fg,fh;Vw fan(Ql,Vb et,X&x3){Zo a=We,b=We R u=Uw Zo(Zj(a))*N)V8 S I(a>>Ke(a Ww Xu)*na)Ww];Xf!(a&3)&&ji)u=yx[((a Ww Xu)*ji)Ww]R i=Uu+1,e=xg.nj(u,u0[u][a>>35&31],a),v=e Xu;if(I(a>>46&7)<fe Kj){v=Va[(a>>56)*Xs>>8 Qj e=v Vr j=X1 S i==j||i-1==j)G O zb=e Ww&&(a>>40&3)?O(e Xv:O(a>>42&1)S zb?Ua(v,i-(i>j))>8:Ua(u,j-(i<=j))>8)Jy x=i==N?N:Kg,y=!j?N:J4-1];ll q=Z4[j]Q9[i],p=Yh[j]Jl[i]U r5=qy*qf*p,r6=qy*qf*q;I kk=I(a>>43&7)<ff?(zb?zq[v]:zw[u]):1+Uw(a>>50)*fh)>>14)R mn=i<j?(zb?j+1:0):j+1,mx=i<j?(zb?N:i-1):i-Jf(mn>mx)G U2=zb?Z mx,j+kk):T mn,i-kk);Zj l=qa[X5,h=qa[u][x]+qa[y][v];Xo zj=Xg*Um;X th=1/xe,qg=Jb fi=-1;W8<fg;t Un w=k+(zb?t:-t)S w>mx||w<mn)w=zb?mn+t-1:mx-t+Jf(w
<mn||w>mx)Y3 I o=w?J[w-1]:N,d=w<N?J[w]:N;Zj ge=l+qa[y][d]+qa[o][x],pk=h+qa[o][d]R dg=I(ge&Yz-I(pk&Yz,dr=I(ge W7(pk>>19)U xu=ug[b&4095]*th;X z=et+dg*zj-dr*2e-6-(Z4[w]Q9 Qf*r5+(Yh[w]Jl Qf*r6+xu;if(z>qg){qg=z;x3=xu;fi=w;m.uu=dg;m.uv=dr;Y3}b>>=12;Xe fi<0)G k=fi;A=Z{i,j,k});Xz=T{i,j,k})-1;Up=i+j+k-A-Xz-1;Vz=(Z4[k]Q9 Qf*p-(Yh[k]Jl Qf*q;Yj}Xi y7,u1;U9 lift(Yc,qc&w,X xu,Vg,RNG&r P Yu=Us;O qs=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)G Zo eu[8]={}Kv&jk=qs?vv:v4;L ko=Yp v U0*p=&jk[v3*v]H z=0;z<v3;z++)eu[z]|=p[z];}R l=qs?b:a,h=qs?c:b;Yo=qs?a:b;k<(qs?b:c)Ki ko(Y6)R p V,t V,n=0,f=0;O fj=u1&&Vo(16)<u1;I jj=-1;F d=0;d<h-l;d Un k=qs?l+d:h-d-1,x=Y6;O fk=eu[x>>6]>>(x&63)&1 S!fk&&fj&&k==jj){fk=Wh;ko(x)Qw fk Q n>=y7)G t[n++]=x;if(fj&&((qs?zq[x]:zw[x])>1))jj=k+(qs?1:-1)Wc p[a+f++]=x;Xe!n||!f)G if(qs){Jt(Qz+a,Qz+b,p+a+f);Jt(t,t+n,p+c-n)Wc{Q8(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Jt(Qz+b,Qz+c,p+a+n)Vr dg=0,de=0,zn=-w.zd(m),u=Xl(a-1),v=u;ll po=Z4[a],dc Ux i=a;i<=c;i Un x=i==c?Xl(c):p[i],y=Xl(i);Zj j=sr(u,x),k=sr(v,y);dg+=I(j&Xk-I(k&Xk;de+=I(j Xv-I(k Xv;u=x;v=y;if(i==c)Y3 I d=Ua(x,i)S d>8)G zn+=d*w.xf[x];dc+=(po-Z4[Yi[x]])*j2[x];po+=h5[x]Qw Uf+dc>B||dg*Ud-de*2e-6-qf*dc*qy+xu<=qd*zn)G Jt(p+a,p+c,Qz+a);s.jc(a,c-1);Uf+=dc;s.Gi+=dg;s.Ei+=de;s.pe();w.kf(s,m,zn);Yj}Xn uh[65536],np,ui;Xi ew,nq;U9 fl(Ql,Vb qd,X&x3 P a=(ji&&Vo(4)Qr)?(Yi[yx[Vo(ji)]]+1)%N:Vo(N)R jf=Z N-a,Vo(16)<nq?zq[Jd]]:1+Vo(ew))R b=a+jf,X7[b-1],b9=0,db=N-jf;F i=a;i<b;i++V7=Kg;b9=T b9,Wd-i+a);db=Z db,Ug-i+a)H v:zs[u]Ui X1<a)b9=T b9,X1+1)H Wf Ui X1>=b)db=Z db,X1-jf)Qw b9>db)Jy l=Xl(a-1),h=Xl(b)Kv q7=Xy){Zj z=sr(i,j)Qp I(z&Xk*Xg*Um-I(z Xv*2.e-6;}U j6=Q0*(Vl),nt=Q0*(Vh)U c0=q7(l,x)+q7(y,h)-q7(l,h)-j6*Z4[a]+nt*Yh[a];C zr=We Xu;X rz=np/xe,ss=Jb qx=-1;X qg=c0+rz*ui*uh[We Xu]-Z 2.e-3,qd*8);Yo=b9;k<=db+jf;k++Q(k>=a&&k<=b)||(k<a?k:k-jf)<b9||(k<a?k:k-jf)>db Y9 i=Xl(k-1),j=Xl(k)U z=q7(i,x)+q7(y,j)-q7(i,j)-j6*Z4[k]+nt*Yh[k]U nx=uh[(zr+k)Xu]*rz;if(z+nx>qg)qg=z+nx,qx=k,ss=nx;Xe qx<0)G A=Z a,qx);Xz=T b,qx)-1;Up=qx<a?a:b;jd(Xt;x3=T 0.,ss);Yj}Xi cz,fm V[12],nr V;Y0 zy(){Xh P n=Wz z8[12]H Zy{if(qv[X5<-1e6 Vn x=qv[X5-j6*Kk R t=Z 11,n)S n==12&&x<=z8[11])D Yk t&&x>z8 Kl)z8[t]=z8 Kl,fm[v][t]=fm[v]Kl,t--;z8[t]=x;fm[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xi w8;Xn u2,vg,y8;Xn my,w9,fn,zz;Ze array<ll,3>fo[24];Xi zt;Xi dn,kx;Xn dq;Xi fp Wb;Xi nu,fr;Y1 Zz ds(Wu,E qz&m,I q6 Q w.xo){z7(Xt;Y Vr*p=K8+y,Kc+y,p,Yy*x);V1 p,t,Yy*y)Vr cy=w.zi;w.zi+=q6;I q8=cy?Ky[A]:0;ll o=Z4[A],r=Yh[A];Yo=A;k<=Xz;k Un v=Y6;L&z=tx[v];X1=k;Z4[V0=o+=z.o;Yh[V0=r+=z.p;I l=w.ee[k]=z.e-k,h=w.ef[k]=k-z.l,b=w.qv[k]=w.xf[v];w.h7[k]=b*Jx,T l,h));Ky[V0=q8+=w.h7[k]Qw w.zi Q!cy)fill(Ky+1,Ky+A+1,0)S!cy)fill(Ky+Xz+2,Ky+N+1,q8);Xf q6)Yo=Xz+2;k<=N Ki Ky[k]+=q6;}Ur}Zu uj{I z2 V[16],vd=0;O xa=Zn Zz jg(){Wa Vi(z2[u],16,-1)H Zy W8<Xs;t Un v=Va[t]S v>=0)z2[v][t]=u;}}Zu c2{I i,j,k;}R ex(Yd,I g,c2*vt,I nw Q!xa||Xs<4)Y 0;Ve u=Ji,v=J[g]R m=0,l=0,r=0,pk[4],v7[4],t=vd;L c3=Xy,U2 Q i<j?(k<i||k>j):(k>j&&k<i))vt[m++]={i,j,k};}S++vd>=Xs)vd=0;L ko=Xy,I t P a=Wt,b=J4]R h=i-1,k=j+1;h=Jx,i-zw[a]),k=Z N,j+zq[b]);c3(i,j,k);c3(i,j,h);};Yt dt=2;F z=0;z<Xs;z++){t=(t+1==Xs?0:t+1)R a=z2[v][t],b=Va[t]S a==u||b==v Y9 i=a==-1?-1:Yi[a]+1,j=b==-1?-1:Yi[b]S i==-1&&j==-1)D O p=l<dt&&a!=-1&&i!=g+1,q=r<dt&&b!=-1&&j+1!=g;F x=0;x<l;x++Ui pk[x]==a)p=Zn F x=0;x<r;x++Ui v7[x]==b)q=false S(p||q)&&
a!=-1&&b!=-1&&i!=g+1&&j+1!=g)c3(g,j,i)S p){pk[l++]=a;ko(i,g,t)Qw q){v7[r++]=b;ko(g,j,t)Qw l>=dt&&r>=dt)Y3}Y m;}}zg;Zu Tide{I at=2048,ey[32768]R jg(ll c,ll g,ll e)E{Zo t=c*Jj+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Y t>>49;}O ny(Yb,X jp V3 at-ey[jg(Uf+Vz,s.Gi+m.uu,s.Ei+m.uv)]<=32 Qy vh(Yd){ey[jg(Uf,s.Gi,s.Ei)]=++at;}}ma;Xi nz[24][3],uk[24][3];Zu Relief{X zf=0,ft=0,z5,jq,vp,kd=0;Xq xh Wb;Zz jb(){zf=0 Qy kf(Yd,X q4){z5=Ud;jq=Y4 U x9 V;L fu=Yp u,I v){C e=qa[X5;Y Kk+vc[v]-(e&Yz*z5+(e X8;};Ye<Wj Ki x9[k]=fu(Y6,J[V0)R x=Wj-T 1,N/(zp&256?19:32));V5(x9,x9+x,x9+Wj)U h=x9[x]+.035*jq S!kd)kd=h;Yn kd+=.22*(h-kd);ft=T.03*jq,kd);zf=.855;zf*=Yx.958-q4,0.,.16)*6.25;vp=.70*jq;Wa Xh)xh[X5=Xq(zf*Yx fu(V4-ft,0.,vp));}Z5 X mz(I x,I y,I z,I h8,I B,I ha V3 xh[x][B]+xh[y][ha]+xh[z][h8]-xh[x][h8]-xh[y][B]-xh[z][ha];}Z5 X ko(Yb)E{if(!zf||Vu)Y 0.;Yg=Xz;Y mz(a?Jd-1]:N,J[b-1],Je],Jd],J[b],c+1<N?Je+1]:N);}}zu;Zu n5{Zu Way{Xr a,b;I dw;J1 Ring{Way tk[2];};Ring mem Wb;Zu m0{Xr i,j,x,y;};m0 vh(Yb,I g P l=A,c=Up,h=Us;I zd=g==l?h:g==c?l:c,ul=g==l?c:g==c?h:l;Yv=Ji,b=J[g],x=Xl(zd-1),y=Xl(ul)Qp{(Xr)a,(Xr)b,(Xr)x,(Xr)y}Qy fv(m0 u Q zk)Vt(u.i,u.j),Vt(u.x,u.y)Kv&h=mem[u.i][u.j]R n=2;U2=0;Yk k<n-1&&(h.tk[k].a!=u.x||h.tk[k].b!=u.y))k++Zi;k;k--)h.tk[k]=h.tk[J5;h.tk[0]={u.x,u.y,ma.at}Vr dx(Yd,I g,uj::c2*nw,I tc P a=Ji,b=J[g]Kv&h=zk?mem[b][a]:mem[a][b]R n=2;Wi=0;v<n;v++U0 q=h.tk[v]S!q.dw)Y3 I x=q.a,y=q.b;if(zk)Vt(x,y)R i=x<0?0:Yi[x]+1,j=y<0?N:Yi[y]S i==g||j==g)D L ko=Yp p,I q,U2 Q p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Y;if(p<q?(p<k&&k<q):(k<=q||k>=p))Y;if(k==q||k==p)Y;nw[tc++]={p,q,k};}S j<N)ko(g,j,i);Xf i>0)ko(i,g,j)J0 tc;}}pr;Zu Memo{Zu Cell{C xd;I dw;Xq mb;}ez[65536];C tp(Yb){C x=J[A]*509+J[Up],y=J[Xz]*509+J[Up-1];C z=(Xl(A-1)+1)*509+Xl(Us)+1;Y x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}e0;U9 vz;Qs e1=5;U9 vi(Wu,E qz&m,X mb,Vg,I z4 Q z4==zt)vz=Zn C jg=e0.tp(Xt;L&fx=e0.ez[jg Ww];Xq c4=mb;if(fx.dw&&fx.xd==jg&&ma.at-fx.dw<4800&&mb<=fx.mb+.024*zz)Jy pk=w.zd(m);fo[z4]={Uf,s.Gi,s.Ei}Kv no=[]Vx{G}R v=K4,m,pk,no)S v==w.za)G ds(s,w,m,v);mb-=v*qd;I c5[3]={A,A+Us-Up,Us}R g=-1;X tq=1e5;L m1=Yp k Q k<=0||k>=N)Y;I x=J[J5,y=Y6 Qn U z=(e&Yz*Ud-.002*((e>>19)*Um)-vw[x]-vc[y]S z<tq)g=k,tq=z;}H t=0;t<3;t Un k=c5[t];m1(k);nz[z4][t]=Xl(k-1);uk[z4][t]=Xl(k);}Yo=z4+1;k<=zt Ki Yf<3;j Un x=nz[k][j]S x>=0&&Xl(Yi[x]+1)==uk[k][j])m1(Yi[x]+1)Qw g>0 V7=Ji,v=J[g]R vp=Z ks[u],fr)R n=Z cz,nr[v])U qg=z4?-vg:0.,mc=Wz ps=z4?-vg-w9*zz:0.;X m2=z4?fn*zz:0.;qz y9,pt;I e2=N,e3=N;E O u3=z4&&!vz;X J2,vj=0.;I ky=vp+n;I c6=ky?nu:Jb z0=0,jf=1;I a0=Ji,b0=J[g];Zj pk=qa[a0][b0];uj::c2 zv[64]R tc=zg.ex(s,g,zv,e1)S xg.km&&xg.dl==zk&&!(xg.x2&256)&&(!(xg.x2&512)||z4==zt)U0 ko=Xy Q i==j||i==j+1||tc>=55)Y;U2=xg.qk(s,Wt,Wh),l=xg.qk(s,J4],false)S(xg.x2&1024)&&k==1&&l==1)Y;if(i<j||k<i-j)zv[tc++]={i,j,i-k}S i<j||l<i-j)zv[tc++]={i,j,j+l};}Kv&a=xg.v7[u],&b=xg.in[v]R n=xg.x2&2048?4:2;Yf<Kw,a.n);j++)ko(g,Yi[a.x[j]]);Yf<Kw,b.n);j++)ko(Yi[b.x[j]]+1,g);}tc=pr.dx(s,g,zv,tc)H t=-tc;t<c6;t+=t<0?1:2 P z=vp==n?(z0>>1)+((z0&1)?vp:0):z0;I i=g,j=g;if(z<vp)j=Yi[yr[u*24+z]Xu];Yn i=Yi[fm[v][z-vp]]+1;I kk=jf S++z0==ky)z0=0,++jf;if(t<0)i=zv[~t].i,j=zv[~t].j,z0=0,jf=Jf(i==j||i==j+1)D Yv=Z i,j),b=T i,j)R xi=i==g?a0:Wt,yi=i==g?b0:i==N?N:Kg,xj=j==g?a0:j?J4-1]:N,yj=j==g?b0:J4];Zj one=qa[xi][yj],two=pk+(i==g?qa[xj][yj]:qa[xi][yi]);ll po
=Z4[i],pp=Yh[i],O2=Z4[j]-po,P2=Yh[j]-pp;I k0=i>j?T a+1,b-kk):Jx,a-kk),k1=i>j?Z b-1,a+kk):Z N,b+kk)H zb=0;zb<(t<0?1:2);zb Un k=t<0?zv[~t].k:zb?k1:k0;if(k==a||k==b)D qz h;I h2=h.a=Z a,k),h7=T b,k),ha=h.b=a+b+k-h2-h7;h.c=h7-Jf(h2==A&&h7-1==Xz&&ha==c5[1]U3!w.xo&&(w.ef[h2]+h7-ha>8||w.ee[ha]+ha-h2>8)Y9 xk=k?J[J5:N,yk=k<N?Y6:N;Zj h8=one+qa[xj][yk]+qa[xk][yi],r4=two+qa[xk][yk];h.uu=I(h8&Yz-I(r4&Yz;h.uv=I(h8 W7(r4>>19);h.dC=(Z4[k]-po)*P2-(Yh[k]-pp)*O2;X yh=mb+h.uu*Ud-.000002*h.uv-h.dC*Q0;I d=w.zd(h)U fy=Jc(zu.zf Q yh+qd*d+.72*zz<=ps)D yh+=fy=zu.mz(xi,xj,xk,yi,yj,yk)Qw yh+qd*d<=ps Y9 p=K4,h,d,Yp z){Y yh<=qd*z+ps;}Qq p==w.za||yh<=qd*p+ps Vn vq=mb+jm(s,h,1,qf)+fy;X jp=vq-qd*p;if(jp<=ps)D array<ll,3>xd{Uf+h.dC,s.Gi+h.uu,s.Ei+h.uv}R ix=z4;Yk ix<=zt&&fo[ix]!=xd)ix++S ix<=zt U3 jp>0 Q ma.ny(s,h,jp)||!qp(s,h))D pr.fv(pr.vh(s,h,g));ds(s,w,h,p);Yj}{L c7=Yp x,I y Q x==N||y==N)Y 0.;X q=Ko Qn Qp q-(e&Yz*Ud+.002*((e>>19)*Um);}U wa=c7(xi,yj),wb=c7(xj,yk),wc=c7(xk,yi)U nw=T{Qk U md=my*nw;{X med=wa+wb+wc-nw-Z{Qk U zs=0.;X c8=Q0*h.dC;{if(zu.zf){wa-=zu.xh[xi][yj];wb-=zu.xh[xj][yk];wc-=zu.xh[xk][yi]Kh kg=T{Qk;{X c9=wa+wb+wc-kg-Z{Qk;zs=.118*nw+.043*med+.344*kg-.175*c9-.009*c8+.019*fy;}}md+=1.*(zs+.078*zz-md);}jp+=Z m2,md)S jp<=(u3?Ys:qg)Y9 x=J[h2],y=J[h7-1]S dn-fp[x][y]<kx)jp-=.18*zz;if(jp<=(u3?Ys:qg)||!qp(s,h)U3 jp>qg Q u3)pt=y9,J2,vj=mc;qg=jp;y9=h;mc=vq;e2=x;e3=y;}Xf h.a!=y9.a||h.b!=y9.b||h.c!=y9.c){pt=h;Ys=jp;vj=vq;}ps=T ps,(u3?Ys:qg)-m2);}}Xe y9.b){n5::m0 tk=pr.vh(s,y9,g)S vi(s,w,y9,mc,Kt;Yj}fp[e2][e3]=dn;if(pt.b&&!vz){vz=Wh;n5::m0 tk=pr.vh(s,pt,g)S vi(s,w,pt,vj,Kt;Yj}}}}qz dy;dy.a=A;dy.c=Xz;dy.b=c5[1];dy.dC=-Vz;dy.uu=-m.uu;dy.uv=-m.uv;ds(s,w,dy,-v);fx={jg,ma.at,c4};G}Zu fz{I pc=0,n V,q3 V;Zz kf(Yd){++pc Ue V7=Y6,v=Xl(k+1)S n[u]&&q3[u]==v)n[u]++;Yn n[u]=1,q3[u]=v;}}X zf Yr E{Y n[a]&&q3[a]==b?Jg X(n[a])/T pc,1)):0.;}}xp;Zu m3{using tv=Zo;Qs M=3841,r9=8192,h4=12288,r8=4096;Zu Arc{Xr v,jj;J1 n6{I f2,ql;X e4;J1 Set{tv xd;I f3;ll xv;tv sig;J1 Map{Set jh[M+1]R qk=Jb jk[r9]={};Xa Xm[4][r8],ql[4][M+1];Zz jb(){qk=0;memset(jk,0,Q7(jk));memset(Xm,0,Q7 Xm)Vr vd(tv x){C g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yk jk[g]&&jh[jk[g]].xd!=x)g=(g+1)&(r9-1)Qp g Vr ko(tv x,tv sig=0 P&i=jk[vd(x)]S!i){i=++qk;jh[i]={x,-1,0,sig}H Q2<4;b++U0&w=Xm[b][(sig>>(b*12))&(r8-1)];ql[b][i]=w;w=i;}}Y i;}}f4[2];n6 e5[2][h4];Arc f5 V[h4];Xa p[M]V;tv xd[512],kb[M],tag V,vr[M]R n=Jb X0=3840;X q8=0.283,ql=q8;m3(){RNG r(93979)H z=0;z<512;z++){xd[z]=(We&~511ull)|z;if(z<505)tag[z]=We&~(tv(r8-1)<<((z&3)*12));}}Zz cv(Yd,X q4 Q q4<ql||n>=X0||n>=M-1)Y;V6(U4,N,p[n++]);ql+=(.985-q8)/X0 Qy m4(Zx,X vf,I xw=0,X qf=1.){V6(U4,N,p[n])R r=n+1-xw;Vi(kb,r,0);Vi(vr,r,0);Map*x=f4,*y=f4+1;n6*u=e5[0],*v=e5[1];x->jb();x->jh[x->ko(0)].f3=0;u[0]={N,-1,0}U z5=Xg*Um;X qg=Vv;I end=-1,dz=-1;X x3=0;L w=Q3){Zj h=qa[a][b]Qp(h&Yz*z5-(h X8;}R by[M]Ue K9 y->jb();Yf<r;j Un v=p[j+xw][k];kb[j]^=xd[v];vr[j]^=tag[v];by[j]=y->ko(kb[j],vr[j])Vr q=Jb nk=Y6,j7=k?J[J5:N;x3+=w(j7,nk)Q9[k]*j2[nk]*qy*qf;F h=1;h<=x->qk;h++){Set&j3=x->jh[h]S j3.f3<0)D F Q2<4;b++)F t=y->Xm[b][(j3.sig>>(12*b))&(r8-1)];t;t=y->ql[b][t]){tv q6=j3.xd^y->jh[t].xd;I z=q6&511 S(z&3)!=b||z>=N||q6!=xd[z]||lo[z]>k||hi[z]<k Vn vq=-1e30;I arg Ux i=j3.f3;i>=0;i=u[i].ql V2 f=u[i].e4+w(u[i].f2,z)S f>vq)vq=f,arg=i;}vq-=j3.xv*j2[z]*qy*qf;Set&to=y->jh[t];to.xv=j3.xv+h5[z]S q>=h4)D f5[k][q]={(Xr)z,(Xr)arg};v[q]={z,to.f3,vq};to.f3=q
;if(t==by[r-1]P q3=k+1<N?J[V0:N;X f=vq-x3+w(z,q3)-w(nk,q3)S f>qg)qg=f,end=k,dz=q;}++q;}Xe!q)Y3 Vt(V4;Vt(x,y)Qw end<0)Y;L u4=J;Yo=end;k>=0;k--U0 a=f5[k][dz];dz=a.jj;u4[k]=a.v;Xe q0(u4)&&ww(u4)>s.h1()+Vv Q zx(u4)<=B)s.jb(u4),Vm Xf qf<2.5&&Zp<vf)m4(s,vf,xw,qf==1.?1.5:2.5);}}};Ze m3 wd;Zu Flow{Xa jj V={},pl V={}R m5=Wz we=1.;Zz u5(Yd,X zl P dif=0,e6=0 Ue V7=Y6,v=k==Wj?N:J[V0;dif+=v!=jj[u];e6+=Z 12,abs(pl[u]-k));pl[u]=k;jj[u]=v;Xe++m5==1)Y;X z=dif+.03*N;X f6=Yx e6/(9.*z)-(1.23-.46*zl),-.55,.55);we=exp(0.5625*f6);}}ut;Zu f7{I x2=1,ga=12,e7=5;I e8=2048,yy=5;X f8=.35,q8=.28;Zu f9{ll qr;X xd;I ne,jp,fu,q6;J1 List{f9 a[16]R n,gb;Zz put(f9 q P j=n++;Yk j&&a[j-1].xd<q.xd)a[j]=a[j-1],--j;a[j]=q;}J1 d3{qz m;I mid=0,q6=Wz q7=0,xd=0;};Xn gc(X amp,C yv,I u,Uc amp*uh[((yv^C(u*509+v))*0x9e3779b9u)Ww];}O gd(Yd,E qc&w,I h,Vg,X xu,X d4,C yv,d3&u4){List q2[41],qs[41]R m6[2]={};Xo z5=Xg*Um;E O n7=k8+s.h6>=1.;Ve f=J[h-1],t=J[h];C kd=qa[f][t]H zb=0;zb<2;zb Un n=zb?N-h:h;L gf=zb?qs:q2;F j8=0;j8<=Kw-1,ga);j8 Un i=zb?h+j8:h-j8;I u=zb?Kg:Wt S Ua(u,h-1+zb)>8||(!j8&&x2==2))D L&q=gf[m6[zb]];q.n=0;q.gb=u S!j8)q.put({0,0,h,0,0,0});Yn F jf=1;jf<=Kw-j8,e7);jf Un c=zb?i+jf:i-jf;qz m;A=zb?h:c;Up=i;Xz=(zb?c:h)-1 S!qp(Xt)Y3 I q6=K4,m,w.zd(m),[]Vx{G}Qq q6==w.za Y9 p=c?Je-1]:N,d=c<N?Je]:N;C pk=qa[p][d]+qa[Wt][Kg];C jo=zb?qa[p][t]+qa[Wt][d]:qa[p][Kg]+qa[f][d]R g=I(jo&Yz-I(pk&Yz,r=I(jo W7(pk>>19);ll n8=(Z4[Us]Q9 Qf*(Yh[i]Jl[A])-(Yh[Us]Jl Qf*(Z4[i]Q9[A]);q.put({n8,g*z5-r*.000002-n8*Q0-q6*qd,c,g,r,q6})Qw q.n)++m6[zb];}}F Vf<m6[0];a++)F Q2<m6[1];b++U0&x=q2[a]Kv&y=qs[b]R u=x.gb,v=y.gb S(u==f&&v==t)||(x2==3&&u!=f&&v!=t))D C e=qa[X5 R g=I(e&Yz-I(kd&Yz,r=I(e W7(kd>>19)U vk=g*z5-r*.000002+xu;X wf=gc(d4,yv,V4 U pw=Qh;Z6<x.n;i++U0&l=x.a[i]S n7&&l.xd+y.a[0].xd<pw)Y3 Yf<y.n;j++U0&z=y.a[j]S n7&&l.xd+z.xd<pw)Y3 qz m;A=l.ne;Xz=z.ne-1;Up=Uu+1;m.j=X1;m.uu=g+l.jp+z.jp;m.uv=r+l.fu+z.fu;Vz=l.qr+z.qr;I q6=l.q6+z.q6;X d=W6,1,qf)-qd*q6;if(d+xu<=0 Vn zi=d+xu+wf;if(zi>u4.xd)u4={m,h,q6,d,zi},pw=Qh;}}}Y u4.mid!=0;}Y0 m7(Wu,E d3&u4 U0&m=u4.m;I h=u4.mid;L b=Qz S Up<h)rotate(b+A,b+Up,b+h)S m.j>h)rotate(b+h,b+m.j,b+Us);Jn Ur w.kf(s,m,u4.q6);}O e9(Wu,RNG&r,Vb qd P h=1+Vo(Wj)S ji&&Vo(8)<yy)h=Z Wj,Yi[yx[Vo(ji)]]+1);d3 a;C yv=We S!gd(s,w,h,Q1,ug[yv&4095]/xe,f8/xe,yv,a))G m7(s,w,a)S!w.zi)Vm Yj}};Y0 j9(Yd){F Vf<N;++a){mu[a]=-1e9;F c:q9[a])mu[a]=T mu[a],sv(a,c)*Xg Vk(a,c)-pf*vc[c]);}}Y0 gg(Wu,C qe){zk=!zk;Vt(h5,j2);Vt(zs,xz);Vt(v4,vv);Q8(ym.Z3,ym.Uj);Xp P l=lo[i];lo[i]=Wj-hi[i];hi[i]=Wj-l;tx[i]={I(h5 Qf,Qi};Vt(vw[i],vc Qf;xc[i]=0;Yf<i;j++){Vt(SR[i*N+j],SR[j*N+i]);Vt(kw[X9,kw[j]Qf;Vt(nh[X9,nh[j]Qf;Vt(qv[X9,qv[j]Qf;Vt(fp[X9,fp[j]Qf;}}W8<Xs;t Un a V;Vi(a,N,-1)H Zy{I v=Va[t]S v>=0)a[v]=u;}Wa Va[t]=a[u];}qh.uf()Kv ra=[&](qb&x){Q8(x.p.Z3,x.p.Uj);x.jc(0,Wj);};Vt(zq,zw)S xp.pc){fz t6{};t6.pc=xp.pc;Vi(t6.q3,N,-1)Wl a Un b=xp.q3[a]S b>=0)t6.q3[b]=a,t6.n[b]=xp.n[a];}xp=t6;Xe ut.m5 P pk V;Vi(pk,N,N)Wl a++){pk[ut.jj[a]]=a;ut.pl[a]=Wj-ut.pl[a];}V6(pk,N,ut.jj);}ra(s);ra(xr);w.jb(s)Ue)Ky[V0=Ky[k]+w.h7[k];Z6<Kz;i++)Q8(wd.p[i],wd.p[i]+N)R n9 V,ca V;Wa{Yv=Wd,b=Ug H v:zs[u])a=T a,X1+1)H Wf)b=Z b,X1-1);n9[u]=a;ca[u]=b;}Xo mz=.47,dis=.65,qr=.72;Wa Xh)if(qv[X5>-100. P i=Uu,j=X1;L m8=Yp a,U2,I d P qx=k-(d<k)U gh=X((Z4[k]Q9[d])*j2[a]-(Yh[k]Jl[d])*h5[a])*qy;I kk=Jx,T n9[a]-qx,qx-ca[a]))Qp qr*Yx gh,-.4*zz,2.*zz)+dis*zz*Jg.24*kk);}
U em=Z m8(u,j,i),m8(v,Wk,j));qv[X5=Uq-.075*nh[X5-mz*(em+zz*.55*abs(i-j)/N);}ku(He);j9(s);pg(s);}Qs um=32,m9=5;Ze constexpr X tr=.29,bc=1.3;U9 arch(Wu,RNG&r,Vb qd V7=Vo(N)S ji&&Vo(3)Qr)u=yx[Vo(ji)]R v=u0[u][Vo(32)]Xu;if(Vo(3)Qr&&nr[u]){v=u;u=fm[v][Vo(Z nr[v],5))]Vr b=Uu+1,c=X1 S b+2>c)Jy l=Z b,1+Vo(m9)),q=Z N-c,1+Vo(m9)Qq Vo(2))l=zw[u]S Vo(2))q=zq[v]R a=b-l,d=c+q;if(a<0||d>N)Jy b9=T{b+1,Wd-4,X6-5}),db=Z{c-1,Ug+6,Xw+5}Qq db<b9)G ll h2=Vh,r3=Z4[d]Q9[c],r5=Vl,r6=Yh[d]Jl[c]R X7[d-1],i=a?Jd-1]:N,j=d==N?N:J[d],f=J[b],t=Je-1];C ko=qa[i][f]+qa[t][j]+qa[X5;C sub=qa[i][x]+qa[u][f]+qa[t][v]+qa[y][j]U y2=bc/xe;X qg=0;f7::d3 u4;F h=b9;h<=db;h Un k=J[h-1],z=J[h];C h8=ko+qa[k][x]+qa[y][z],B0=sub+qa[k][z];qz m;Jh=b;m.j=c;Xz=d-1;m.uu=I(h8&Yz-I(B0&Yz;m.uv=I(h8 W7(B0>>19);Vz=(Z4[h]Q9[b])*r5-(Yh[h]Jl[b])*h2+(Yh[c]Jl[h])*r3-(Z4[c]Q9[h])*r6;X vj=ug[We&4095]*y2;X gi=m.uu*Xg*Um-m.uv*2.e-6-Vz*Q0+vj;if(gi+qd*w.zd(m)<=qg)D qz p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;L no=[]Vx{G}R q2=K4,p,w.zd(p),no)S q2==w.za Y9 qs=K4,p2,w.zd(p2),no)S qs==w.za Vn q6=W6,1,qf)+vj-qd*(q2+qs)S q6<=qg||!qp(s,p)||!qp(s,p2))D qg=q6;u4={m,h,q2+qs,q6,q6}Qw!u4.mid)G f7::m7(s,w,u4)S!w.zi)Vm Yj}Zu Drift{Xr lag[32]V;I at=Wz bd=-1;X u5(Yd,I n,X d5,I kl,X py,X j6 P un=0,jg=at++%n;Xp V7=Kg,v K3;un+=lag[jg][u]!=v;lag[jg][u]=v;Xe at<=n)Y 1.;X uo=(un+.05*N)/(kl+.05*N)U nk=(N*(1.-exp(-py*8192*n*.46/N))+.05*N)/(d5+.05*N)U rel=Yx uo/nk,.35,2.5)S bd<0)bd=rel;bd+=.17*(rel-bd)Qp pow(bd,j6);}}y5;Zu Purse{X c V,p V,rb V,bb V;Zz jo(){V6(vw,N,rb);V6(vc,N,bb);V6(vw,N,c);V6(vc,N,p)Qy be(){V6(rb,N,vw);V6(bb,N,vc)Qy gj(Yd V2 uz=.05;X y4=.92;X rc=.1;F i=1;i<N;i++V7=Wt,v=Kg;C q=qa[X5 U gk=(q&Yz*Ud-(q X8;X err=gk-c[u]-p[v]U d=uz*Yx err,-zz,zz)U r=.5;c[u]+=r*d+rc*uz*(rb[u]-c[u]);p[v]+=(1.-r)*d+rc*uz*(bb[v]-p[v])Kh y=0;Xp){vw[i]=rb[i]+y4*(c[i]-rb Qf+y*.5;vc[i]=bb[i]+y4*(p[i]-bb Qf+y*.5;}}}pz;Zu Filter{X p3=-0.9926;O me(Yb,X gi,X xu,X q4,Vb wg,O paid,E qc&w,X qd Q gi+xu<wg-1.78*zz)G L x9=Xy Q i<0||j==N)Y 0.;I x=Kg,y=J4];C q=qa[x][y]Qp(Ko-(q&Yz*Ud+(q X8)/zz;};Yg=Us;X d0=x9(a-1,b),d1=x9(b-1,c),d2=x9(c-1,a)U h=T{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})U q=(gi+xu)/zz;X xd=(0.37025)*(1.)+(0.1487)*(q4)+(1.2146)*(1./(xe*zz))+(0.09235)*(Jg xu/zz))+(0.4611)*(Z 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Yx Vz*Q0/zz,-1.,1.))+(-0.46725)*Kf(q4>=u2))U p0=x9(a-1,a),p1=x9(b-1,b),p2=x9(c-1,c);xd+=(1.4348)*(T{p0,p1,p2}));xd-=(0.273175)+.9926;{X wh=h;if(zu.zf U0 Ul=Xy){Y i<0||j>=N?0.:zu.xh[Kg][J4]]/zz;};wh=T{d0-Ul(a-1,b),d1-Ul(b-1,c),d2-Ul(c-1,a)})Kh tip=zu.ko(Xt/zz;X kw=q-.55*wg/zz-.41*h-.215*g+.295*T{p0,p1,p2})+1.255*wh+.14*Vz*Q0/zz+.28*tip+.131*(c-a<=4)+.071*(b-a==1||c-b==1)-.09*(dn-fp[Jd]][Je-1]]<kx);xd+=.33*(kw-.95-xd);}O bf=xd>=p3;p3=Yx p3+.0022*(bf-(.72*(.45+q4))*paid),-6.,2.)Qp bf;}}d6;Y0 gl(Zx,Xx,Qu,X f8=W,X mu0=Js Q f8>.5&&N>=50)ke(U6);pz.jo();zu.jb()U p4=.12;Xo rd=0.11,bg=1,bh=0.982,CH=0.059,fade=.058;Ve x2=1,qn=4,yy=6;Xo gm=1.82,ts=.35,pEnd=0.747;dm=2;er=.6;X qq=1./va;jx=29000/(qq*100+.002);Vq){xc[i]=0;Yf<N;++j)kw[X9=I(jx*(qq*sv(i,j)-.002*rv(i,j)));}jx*=qy;Xo re=0.874,fi=1.4,rho=.27,vb=.05;X bd=-1;I gn V;Xp)gn[Kg]K3 R u6=8;Ve rf=256;np=1.18;ui=1;ew=7;nq=5;if(N>=50)for(X&d:uh V2 u=(Y5(1048576)+.5)/1048576.;d=-log(-log(u));}my=.82;w9=.34;fn=.7;zz=Y4;w8=12;y8=1.63;nu=30;fr=5;u2=.039;Xo go=0.76,rg=1,d7=1.5;Ve t7=8;dq=.30;kx=3;Xo rh=2.52;cz=fr;if(cz&&
N>=50)zy()U zl=0;Xo ramp=rh*1.875,cb=.018;Ve ri=7;y7=4;u1=6;fg=4;fh=GAP;Z6<4096;i++)ug[i]=-log((i+.5)/4096.);eb=13;uw=4;fe=2;GAP=6;ff=6;ec=1.5;j7=.06;eg=.05;E O bj=N>=20,q5=f8>0.5;if(q5){Xs=qh.vd=0;Vi(zq,N,1);Vi(zw,N,1)Kh zj=0.001+38.0*Z 0.01,Xg)U T0=bj?zj*(q5?0.38:0.135):f8*ph(s,qu,1)U Tend=bj?zj*0.055:T0*1e-4;X xe=W/T0,adj=Js;long q3=Wz q8=Zp,gp=W/T 1e-9,qi-q8);Vm long xl=0,ze=0;qc j4;qb rj;X kg=-Z8 R gq=0 Zi E L&jk:xz)gq+=I(jk Zw);E C qe=N<50?0u:(4*gq<N?6:13);Ve fq=15-x2;if(qe)fd(qe);O vu=W0&&Uf<=B;if(vu){Vi(j4.xf,N,4);j4.jb(s);j4.xo=Wh;Wa if(Wd||Ug!=Wj)j4.xo=Zn}X u7=W;I z3=0;Xo ms=(W0)?kv(s):Js;X kh=fade,wi=ts;I kz=Wz x4=0.;X qd=Js,qf=W;L k2=[&](){vu=false S!W1)Y;L p=x8(J)S q0(p)&&zx(p)<=B)s.jb(p);Yn s=xr;W1=0;Vm}R u8=0,mid0=0,rk=Wz up=.625;X ta=.385;constexpr X sens=.92,bk=1.1,bl=.28;Yt tau=15;Ze f7 d8;RNG bm(qu.s^0xabb195c18ULL)Zi;;ze++Q(ze&255)Qr V2 t=Zp;dn=1+kx+I(ze>>10)Q5*gp;zl=q4;w8=q4<.44?12:12;u6=q4<.42?10:11 S!Qg V2 p5=Yx(.715-Uf*qy)*4.1,-.46,1.)U X0=Yx(1./Xg-44000.)/14500.,-1.,1.)U u9=Yx 1.-gq/(1.85*N),-.5,1.);x4=Yx.42*X0+.61*u9+.18*p5,-1.,1.)S zp&4)kh=Yx.077+.041*p5+.016*X0+.008*u9,.044,.144)S zp&8)kh=Yx.076+.025*p5+.014*X0+.005*u9,.052,.112)S zp&16)wi=Yx.36-.21*p5+.074*X0-.094*u9,.085,.72)S zp&32)w9=Yx.325+.0031*(s.h6/N-64.)+.014*p5,.239,.43)S zp&64)kz=x4>.23?1:x4<-.41?-1:Jc(zp&128)kz=x4>.38?2:x4>.02?1:0;}fe=(q4<.45?2:4)+kz;if(vu&&q4>=ta&&q4<.956&&!Qg){ta+=.25;p4=q4;pz.be();gg(s,j4,qe);zg.jg();pz.jo();kg=-1e20;L bn=[](L jk P jj V;Vi(jj,N,-1);Xp)if(jk[i]>=0)jj[jk[i]]=i;V6(jj,N,jk);};bn(gn);Ye<Z tau,y5.at)Ki bn(y5.lag[k])Qw vu&&q4>=p4){p4=q4+.052;if(q4>=.12&&q4<.959)zu.kf(s,q4);Yn zu.zf=0.;Xe vu&&(q4>=xg.dh||xg.dl!=zk))xg.dk(s,q4)S vu&&q4>=tr&&!(ze&(um-1)))Yf<T 1,256/um);j++)xl+=arch(s,j4,qu,xe,Q1)S vu&&d8.x2&&q4>=d8.q8&&q4<.982&&!(ze&(d8.e8-1))&&d8.e9(s,j4,bm,xe,Q1))++xl;if(W0&&q4>=.08+xp.pc*.15)xp.kf(s)S W0&&!Qg)ut.u5(s,q4)S W0 Q!Kz&&q4>=wd.ql){pz.be();ke(Xg);ku(He);pz.jo();}wd.cv(s,q4)Qw W0&&q4>=up&&q4<.975&&!Uz){up+=.085;qb b=xr;X f=xs;wd.m4(b,qi,Jx,Kz-960)Qq xs>f+Vv&&xs-s.h1()+qd*W1>(qf-1)*(xr.qr-Uf)*qy){s=xr;if(vu){W1=0;j4.jb(s);}}Xe N>=20&&Qg==0 Q!ze||(ze&Xk==0)j9(s);pg(s)Qw qe Q q4>=.03 Q!(ze&4095))pz.gj(s)Qw Km)ve(s,qu)S q5&&(ze&4095)Qr V2 f=s.h1(Qq f>kg){rj=s;kg=f;Xe(ze&(zg.xa?32767:Xk)Qr Q zg.xa&&Xs==16 Q!(u8%8))qh.vd=12+rk++%4;Xf!(u8%2))qh.vd=6+mid0++%6;Yn qh.vd=u8/2%6;}u8++;qh.cv(rj);zg.jg();kg=-Z8;}Xe(ze&511)Qr V7=Uw ze>>8)%N);fa(s,u);fa(s,(u+1)%N);y6(s,u);y6(s,(u+1)%N);fc(u,qe);fc((u+1)%N,qe)Qw q5)qf=W+wi*ms*T Js,W-q4/pEnd);Xf mu0>Js)qf=W+mu0*T Js,W-1.2*q4)Qw vu V2 u=q4/bh;if(u>=W)k2();Yn{if(ze&&!W1)++z3;if(ze&&Km){u7=Yx u7*exp(.10*(CH*.18-z3/32.0)),.04,4.0);z3=0 S!j4.xo&&(ze Xu)Qr)j4.cw(s);}qd=zj*.075*.25*u7*pow(2.0/.075,u*u);}Xe bj&&ze&&Km V2 rate=(xl-q3)/8192.0;X rm=qe&&q5?kh:0.01;X py=gm*(qe?1.2:W)*(q5?0.019:0.003)*pow(rm,q4*(1+rd*(1-q4))*bg)R ya=0;Xp P&h=gn[Kg],v K3;ya+=h!=v;h=v Kh d5=N*(1-exp(-fi*py*8192/N))U uo=ya/(d5+.02)S W0){uo*=ut.we;if(q4>=bl)uo*=bk*y5.u5(s,tau,d5,ya,py,sens)Qw bd<0)bd=uo;bd+=(uo-bd)*rho;X uz=Yx-vb*log(.025+re*bd+(1-re)*rate/(py+1e-6)),-.06,.06);adj=Yx adj+uz,-1.8,W);q3=xl;}xe=W/(T0*pow(Tend/T0,q4)*exp(adj));}vg=y8/xe;qz m;X x3=-Jf(qe&&ze%rf==0 Q!fl(U5,xe,qf,vu?qd:0,x3))D}Xf qe&&(qu.s>>60)<(C)x2 Q!((qu.s&7)?es(U5,qn,yy):four(U5,qn,yy)))D}Xf qe&&Uw qu.s>>60))<x2+fq Q Vx(qu.s>>48&15)<u6 Q!fan(U5,xe,Q1
*Z 10,W1),x3))D}Xf!ep(U5))D}Xf!ux(U5,qe)Vn d=W6,1,qf)S vu){d+=zu.ko(Xt R pk=j4.zd(m)U xu=Q6;L bo=[&]Kf wg Q Vu||zl<cb)Y;X wj=xu*(rh+zl*zl*ramp)S zl>=u2+.01&&d+wj<=wg&&Uw qu.s>>34)&15)<t7 Q d+wj+d7*zz<=wg&&d+xu+1.78*zz<=wg)Y;L x9=Q3 Q a<0||b>=N)Y 0.;I X7[b]Qn Qp Ko-(e&Yz*Ud+(e X8;}U nw=T{x9(A-1,Up),x9(Xz,A),x9(Up-1,Us)});wj=rg*wj+go*nw;Xe d6.me(s,m,d,xu,zl,xe,qf,wg,d+wj>wg,j4,qd)&&qp(Xt){zt=zl>=u2?w8:Jc(vi(s,j4,m,d+xu,Q1,zt)){ma.vh(s);++xl S!W1)Vm}}}S d+xu+qd*pk<=0){bo(0);D}L xt=Yp x){Y d+xu<=qd*x;}R q6=j4.zn(s,m,pk,xt)S q6==qc::za||xt(q6)Q!Vu&&zl>=cb P z0=J[A],z1=J[Up]R pay=j4.xo?0:j4.qv[A]*j4.qw(z0,A+Us-Up)+j4.qv[Up]*j4.qw(z1,A);bo(qd*(pay-pk));}D}if(ma.ny(s,m,d+xu-qd*q6)U3!(Vu==2?yz(Xt:Vu?jl(Xt:qp(Xt)Q!Vu&&I(qu.s>>50&15)<ri&&lift(s,m,j4,xu,Q1,qu)){xl++S!W1)Vm}D Xe!Vu){ds(s,j4,m,q6)Wc{z7(Xt;j4.kf(s,m,q6);}ma.vh(s)Wc{if(d<0&&d+(Q6)<=0 U3!je(Xt)D z7(Xt;}xl++S!W1&&(d>0||vu||qf!=W)&&Uf<=B)Vm}pz.be();k2();Vm ji=0;}Ze uint16_t jr Wb;Xi zh=0;Y0 ua(Q!Kz){zh=0;Y;}Vq)memset(jr[i],0,Q7(uint16_t)*N)H r=0;r<Kz;++r){E Xa*jk=wd.p[r];Ye+1<W4)jr[jk[k]][jk[V0]++;}zh=Kz;}Qt js(Yv,I b Q a<0||b<0||a>=N||b>=N||!zh)Y Js;Y Z W,X(jr[a][b])/zh);}LX Zu rn{using tv=Zo;Zu vl{tv a,b;vl operator&(vl x V3{a&x.a,b&x.b};}vl operator|(vl x V3{a|x.a,b|x.b}Qy tp(U2){K5|=Jk(k&63)Qy del(U2){K5&=~(Jk(k&63))Vr Xm(V3 a?Y7(a):64+Y7(b)Vr pop(Q a P i=Y7(a);a&=a-1;Y i Vr i=Y7(b)+64;b&=b-1;Y i;}O has(U2 V3(K5>>(k&63))&1 Vr qk(V3 Ju(a)+Ju(b);}operator O(V3 a||b;}};Ze vl qt(I i){Y{i<64?(Jk i)-1:Wx,i<=64?0ULL:(Jk(i-64))-1};}Qs M=128,r9=1<<16,h9=1024,h4=24;Zu Job{I at,to,bp,tt,j3,q3,jf,qi;ll o,p;vl zs,gr;J1 ro{vl yh,dh;I tm,q3;C rp;X q7;J1 Ed{X gi,f;C rq;I src;Xr vm;J1 Back{Xr gs,vm;}R qn=244,mf=15,ky=112,tu=6;X x5=1.;X em=0.188,wf=.044,bq=.24,disp=.12;I mg[h9*(h4+8)]U gt=.11,rr=126;X br[4096]U gu=.1,mix=1.37,u6=0.81,grip=1;I brk V={}R rs=5,land=2;X kz=1.04,bt=.6,wide=1.4;W5>me(J3 P n=Z{N,126,ky/2+Y5(ky)}Qq U1>=u6 P q8=Y5(N-n+1)S Y5(5)Qr)q8=Y5(2)?0:N-n;Vi(brk,N,1)Qp{q8,q8+n}Vr qk=Z land,(n+10)/11)U jq=Y4,p5 V,vq V;I k3 V,vk[2]R q2=N,qs Ux i=1;i<N;i Un a=Wt,b=Xj]U ev=sv(Uk*Xg-.002*rv(Uk;p5[i]=(ev-grip*(vw[a]+vc[b]))/jq+mix*(zh?js(Uk:xp.zf(Uk);k3[i-1]=i;}p5[0]=.5;X g=1.e6;I Xm=Y5(N),Ys=Y5(N)H r=0;r<rs;r Un i=1+Y5(Wj),a=Wt R g4=Z ks[a],14)S!g4 Y9 u=q9[a][Y5(g4)]R j=Uu S!j||abs(j-i)<n/6||abs(j-i)>bt*N Vn b=p5[i]+p5[j]+(vw[a]+vc[u]-sv(a,u)*Xg+.002*rv(a,u))/jq;if(b<g)Xm=i,Ys=j,g=b;}vk[0]=Xm;vk[1]=Ys;X fuzz=gu*(.5+U1)U w=wide*Z N,T n,I(n*(1+U1))))H i=1;i<N;++i P d=N;Yf<qk;j++)d=Z d,abs(i-vk[j]))U z=(d*qk-.42*n)/w;X near=z;vq[i]=near+kz*p5[i]-fuzz*uh[X2 Xu];brk[i-1]=0;}V5(k3,k3+n-1,k3+Wj,Q3){Y vq[a]<vq[b];});Ye<n-1;k Un i=k3[k];q2=Z i,q2);qs=T i,qs);brk[i-1]=1;}q2=Jx,q2-1);qs=Z N,qs+1)S q2<n/6)q2=Jc(N-qs<n/6)qs=N;Y{q2,qs}Vr ki=0,tab[r9]={},loc[r9],rt V,jt[M],xm;C xd[M]U q7[M][M],bv[M],j7[M],z5,jq;ll po[M],pp[M]R pi[M];Job vm[M];Ed yt[h9*(h4+8)];ro Xb[h9],ul[h9];Back cc[M][h9];rn(){RNG gen(212733)Zi L&x:xd)x=gen.ql()Kh w Yr E{Zj e=qa[a][b]Qp(e&Yz*z5-(e X8 Qy d9(J3,I l,I r,O us){jq=Y4;z5=Xg*Um;I m=0;Vi(rt,N,-1)H i=l;i<r;P j=Wk;Yk j<r&&!brk[j-1])++j;Job&z=vm[m++];z.at=i;z.to=j;i=j;}xm=m;if(us)Q8(vm,vm+m);po[0]=pp[0]=pi[0]=0;Z6<m;i++U0&z=vm[i]R a=z.at,b=z.to;I tq=0,kg=N;Vy V7=Y6;rt[u]=i;tq=T tq,Wd-k+a);kg=Z kg,Ug-k+a);}z.jf=b-a;z.bp=us?r-kg-z.jf:tq-l;z.tt=us?r-tq-z.jf:kg-l;z.o=Vh;
z.p=Vl S us)Vt(z.o,z.p);z.j3=J[us?b-1:a];z.q3=J[us?a:b-1];po[Wk]=po[i]+z.o;pp[Wk]=pp[i]+z.p;pi[Wk]=pi[i]+z.jf;jt[i]=i;}sort(jt,jt+m,Xy){Y vm[i].tt<vm[j].tt;});Z6<m;i++)vm[jt[i]].qi=i;I zd=l?J[l-1]:N,ql=r<N?J[r]:N;vm[m].q3=us?ql:zd;vm[m].j3=us?zd:ql;L gv=Q3){Y us?w(b,a):w(Uk;}H Vf<=m;a++V7=vm[a].q3,b=a==m?0:a+1,v=vm[b].j3;X z=gv(V4;j7[b]=z;bv[a]=(u==N||v==N)?z*.5:((1-bq)*.5*(z+(us?vc[u]-vw[v]:Kk-vc[v]))+bq*(us?vc[u]:Kk));}Z6<=m;i++){Job&d=vm[i];d.gr={};d.zs={}S i<m)Yo=d.at;k<d.to;k Un v=Y6 H a:(us?xz[v]:zs[v])Ui rt[a]>=0&&rt[a]!=i)d.zs.tp(rt[a])Kh z8[h4]R nn=0,ind[h4]R k=i==m?0:Wk;Yf<=m;j++V2 zn=gv(d.q3,vm[j].j3)-j7[j]+bv[j?j-1:m]-bv[i];q7[X9=zn/jq;if(zh&&j!=m&&j!=i&&j!=k V2 ns=us?js(vm[j].j3,d.q3):js(d.q3,vm[j].j3)S ns>0.01)zn+=0.12*jq*ns;Xe j==m||j==i||j==k Vn z=zn-disp*jq*(.014*abs(pi[k]-pi[j])+.2*Z 4,T{0,vm[j].bp-pi[k],pi[k]-vm[j].tt}))Qq nn==mf&&z8[nn-1]>=z Y9 t=Z nn,mf-1);Yk t&&z8 Kl<z)z8[t]=z8 Kl,ind[t]=ind Kl,--t;z8[t]=z;ind[t]=j;nn=Z nn+1,mf);}Yf<nn;j++)d.gr.tp(ind[j]);}}Zz dm(Zx,Xx,I l,I r,O us,X vf){d9(s,qu,l,r,us)R m=xm;ro*x=Xb,*y=ul;x[0]={qt(m),qt(m),0,m,0,0}R n=1,qg=-1,ix=Wz kg=1.e-12,tq=-1.;I wk=0,id0=-1;X ev=em*jq*(.4+1.2*U1),eta=wf*jq*1.7*U1 U dy=x5*qy/jq;ev/=jq;eta/=jq;Z6<4096;i++)br[i]=eta*uh[X2 Xu];Ye<m&&n;k++K9 I g4=0;ki++R yb[256]={}U floor=tq-gt;vl bw={~qt(k+1).a&qt(m).a,~qt(k+1).b&qt(m).b};Yf<n;j++U0&t=x[j];vl a=t.yh;I w=jt[t.dh.Xm()],yd=vm[w].tt,at=t.tm;if(yd<at Y9 v=t.q3;vl uk={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=uk.qk();vl k4=(uk|vm[v].gr)&a;I kd=uk.Xm(Qq kd+1<m&&a.has(kd+1))k4.tp(kd+1)S yd==at)k4={},k4.tp(w);Yk k4 P i=k4.pop()Kv&z=vm[i]S z.bp>at||z.tt<at||(i!=w&&yd<at+z.jf)||(z.zs&a)Y9 g=gaps+I(i&&a.has(i-1))+I(a.has(Wk))-Jf(g>tu)D ll ha=Jc(i!=kd){vl b=a&qt(i);Yk b V7=b.Xm()R e;if(u<64){tv kb=(~b.a)&(Wx<<u)S kb){e=Y7(kb);b.a&=(Wx<<e)Wc{e=64;b.a=0;}}Yn{tv kb=(~b.b)&(Wx<<(u-64));e=64+Y7(kb);b.b&=(Wx<<(e-64));}ha+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}X d=t.q7+q7[v][i]-ha*dy;vl f2=a;f2.del(i)S f2.a==bw.a&&f2.b==bw.b V2 qr=d+q7[i][V0 S qr>kg)kg=qr,qg=k,wk=j,id0=i;}C h=t.rp^xd[i]R b=(h+xd[i]*13585u)Ww;X fit=d-ev*g+br[X2&4095]S fit<floor&&n>qn/2&&h!=0 Y9 e;if(tab[b]==ki&&yt[loc[b]].rq==h&&yt[loc[b]].vm==i){e=loc[b]S d<=yt[e].gi)D yb[mg[e]]--Wc tab[b]=ki,loc[b]=e=g4++R bin=84+I(Yx(fit-tq)*rr,-84.,171.));yb[bin]++;mg[e]=bin;yt[e]={d,fit,h,j,(Xr)i};}}I tu=qn,vn=255;Yk vn>0&&tu>yb[vn])tu-=yb[vn--]S g4>=qn)tq+=(vn-84)/rr;Yn tq=T-2.5,tq-.2);n Ux Vf<g4&&n<qn;a Un b=mg[a]S b<vn||(b==vn&&--tu<0)Y9 j=n++Kv&c=yt[a]R i=c.vm;L&z=vm[i]Kv&t=y[j];t=x[c.src];cc[k][j]={(Xr)c.src,(Xr)i};t.q7=c.gi;t.yh.del(i);t.dh.del(z.qi);t.tm+=z.jf;t.q3=i;t.rp=c.rq;}Vt(x,y)Qw qg>=0 P ids[M];ids[qg]=id0;ix=wk;Yo=qg-1;k>=0;k--U0 z=cc[k][ix];ids[k]=z.vm;ix=z.gs;}L p=J;Yv=us?r-pi[qg+1]:l;Ye<=qg;k++U0&z=vm[ids[us?qg-k:k]]H j=z.at;j<z.to;j++)p[a++]=J4]Qw!q0(p))Y;if(zx(p)>B)x5=Z 32.,x5*1.35);Yn{x5=T 1.,x5*.91)S ww(p)>s.h1()+1.e-12)s.jb(p),Vm}}}Zz m7(Zx,Xx,X vf){Yk Zp<vf U0[l,r]=me(s,qu)R a=r-l;dm(s,qu,l,l+a,Y5(2),vf);}}};Y0 bx(Zx,Qu){K>uq(N),wl(N);O k5=Wh;Yk k5&&Zp<qi){k5=Zn F Vf<N&&Zp<qi;a++)F jf=1;jf<=4;jf++)F dir=0;dir<2;dir++)F d=1;d<N;d++){qz m;Vu=Jc(dir==0){Jh=a+jf;Xz=Up+d-1 Wc{Up=a;Xz=a+jf-1;A=a-d;Xe A<0||Xz>=N||Up>Xz)Y3 jd(Xt S W6,1)>Vv&&je(Xt){z7(Xt;k5=Wh;}Xe K0)Y3 Vq P fs=N,lp=-1;Wi:xz[Kg])fs=Z fs,X1)H u:zs[Kg])lp=T lp,Uu);uq[i]=fs;wl[i]=lp;}F Vf+2<N&&Zp<qi;++a P
x=Jd],cMax=Z{Wj,hi[x],uq[a]-1})H c=a+2;c<=cMax;++c P y=Je]S lo[y]>a||wl[c]>=a)D qz m{};Vu=1;Jh=-1;Xz=c;ue(Xt S W6,1)>Vv&&kr(Xt){z7(Xt;k5=Wh;Y3}}}}Vm}Y0 xy(qb&x6,Uo&x0){qb x7;x7.jb(x0);O bz=x6.qr>B?x7.qr<x6.qr:x7.qr<=B&&x7.h1()>x6.h1()+Vv;if(bz&&q0(x0)){x6=Qx(x7);qo(x6);}Ja wm(Zx,Xx,I q2,I qs,X kj){Zu cd{K>k6,wn;Zh<ll>xv{0};}xn[2];K>ce(N,-1),z8(N,0)R zb=0;Ve dk=1+Y5(6);Yo=q2;k<qs;P vf=Z qs,k+1+Y5(dk))Zi;k<vf;++k Jw=Y6;cd&c=xn[zb];ce[v]=zb;c.k6.Ws;z8[v]=I(c.k6 Zw);c.xv.Zk c.xv.Ul()+Uy);}zb^=1;Xe W9.Y8)Y;F d=0;d<2;++d)Wi:xn[d].k6 P ye Ux Wv Ui ce[u]==1-d)ye=T ye,z8[u]);xn[d].wn.Zk ye);}Ve n0=J6 Zw,n1=W9 Zw,p6=2*(n1+1);Xo q1=-1e100;Jz>dp((n0+1)*p6,q1);Zh<C char>z2(dp Zw,0);Ve zd=Xl(q2-1),ul=Xl(qs);Xo mh=U6;L gv=Yp u,Uc mh*sv(V4 Vk(V4;};dp[0]=dp[1]=0;Z6<=n0;++i)Yf<=n1;++j P xw=i*p6+2*j,k=q2+i+j;if(dp[xw]==q1&&dp[xw+1]==q1 Y9 ru=i?J6[i-1]:zd,rw=j?W9[j-1]:zd;ll yl=L0+Z4[q2]+xn[0].xv[i]+xn[1].xv[j]H d=0;d<2;++d P h=d?j:i,rx=d?i:j;E cd&c=xn[d]S h==I(c.k6 Zw)||c.wn[h]>rx Y9 v=c.k6[h]S k<X6||k>Xw Vn f0=dp[xw]+gv(ru,v),f1=dp[xw+1]+gv(rw,v)R vt=d?xw+3:xw+p6;dp[vt]=T f0,f1)-kj*X(yl*Ub)/B;z2[vt]=f1>f0;}}I i=n0,j=n1,off=i*p6+2*j;I d=dp[off+1]+gv(W9.Ul(),ul)>dp[off]+gv(J6.Ul(),ul);K>p=J;Yo=qs-1;k>=q2;--k P jj=z2[i*p6+2*j+d];W2=d?W9[--j]:J6[--i];d=jj;}xy(s,p);Ja ju(Zx,Xx,I qn,I gw,X kj,Qu){Zu gx{I Jv,end,p7,mi;ll xv,qf;};Zh<gx>xm;K>wk(N)Wl P b=Z N,a+1+Y5(gw));gx u{a,b,0,N,Vh,Vl}H h=a;h<b;++h Jw=J[h];wk[v]=xm Zw;u.p7=T u.p7,X6-(h-a));u.mi=Z u.mi,Xw-(h-a));}xm.Zk u);a=b;}Ve n=xm Zw;qn=Z qn,n);Ve tb=1<<(qn-1),ky=2*qn,jh=tb*ky;Xo q1=-1e100;K>b3(n*qn,0)H Xb=0;Xb<n;++Xb)W8<qn&&Xb+t<n;++t){E gx&u=xm[Xb+t]H h=u.Jv;h<u.end;++h)F p:zs[J[h]]P dz=wk[p]S dz>=Xb&&dz!=Xb+t)b3[Xb*qn+t]|=1<<(dz-Xb);}}Xo z5=U6;Jz>ry(n*(4*qn+1))H Vf<n;++a)F b=Jx,a-2*qn);b<Kw,a+2*qn+1);++b P x=J[xm[a].end-1],y=J[xm[b].Jv];ry[a*(4*qn+1)+2*qn+b-a]=z5*sv(x,y)Vk(x,y);}Jz>dp(jh,q1),ql(jh);Zh<C Xr>Ul((n+1)*jh);K>qk(tb),yf(1<<qn)H m=1;m<tb;++m)qk[m]=qk[m>>1]+(m&1)H m=1;m<(1<<qn);++m)yf[m]=(m&1)?1+yf[m>>1]:0;dp[qn-1]Ux ka=0;ka<n;++ka Q(ka&7)Qr&&K0)Y;fill(ql.Z3,ql.Uj,q1)H m=0;m<tb;++m P Xb=ka-qk[m]S Xb<0||Xb>=n Y9 jv=m<<Jf(n-Xb<qn&&(jv>>(n-Xb))Y9 qx=xm[Xb].Jv;ll yl=L0+Z4[qx]H kb=jv;kb;kb&=kb-1){E L&u=xm[Xb+Vj(kb)];qx+=u.end-u.Jv;yl+=u.xv Vr jy=((1<<Z qn,n-Xb))-1)&~jv Zi;jy;jy&=jy-1 P t=Vj(jy),b=Xb+t S(b3[Xb*qn+t]&~jv)||qx<xm[b].p7||qx>xm[b].mi Y9 wo=jv|(1<<t),j8=yf[wo],vt=(wo>>(j8+1))*ky+qn+t-j8;X qg=q1;I j7 Ux z=0;z<ky;++z V2 vq=dp[m*ky+z]S vq==q1)D Yv=Xb+z-qn;if(a>=0)vq+=ry[a*(4*qn+1)+2*qn+b-a]S vq>qg){qg=vq;j7=m*ky+z;}Xe qg==q1)D qg-=kj*X(yl*xm[b].qf)/B;if(qg>ql[vt]){ql[vt]=qg;Ul[(ka+1)*jh+vt]=j7;}}}dp.Vt(ql)Vr z=max_element(dp.Z3,dp.Z3+ky)-dp.Z3 S dp[z]==q1)Y;K>p(N)R end=N;F ka=n;ka>0;--ka P Xb=ka-qk[z/ky],dz=Xb+z%ky-qn;E L&u=xm[dz];end-=u.end-u.Jv;Jt(Qz+u.Jv,Qz+u.end,p.Z3+end);z=Ul[ka*jh+z];}xy(s,p);Ja wp(Zx Q N>18||Uf<=B)Y;Ve X0=1<<N;Zh<ll>yl(X0,L0),qg(X0,B+1);Zh<C char>z2(X0);K>ye(N,0)W3)F p:zs[v])ye[v]|=1<<p;qg[0]Ux zr=0;zr<X0;++zr Q zr)yl[zr]=yl[zr&(zr-1)]+h5[Vj(zr)]S qg[zr]>B Y9 qx=Ku(zr)H q2=(X0-1)^zr;q2;q2&=q2-1 Jw=Vj(q2)S(ye[v]&~zr)||qx<X6||qx>Xw)D ll qr=qg[zr]+yl[zr]*Ub+Uy*ti[v]R vt=zr|(1<<v)S qr<qg[vt]){qg[vt]=qr;z2[vt]=v;}}Xe qg.Ul()<=B){K>p(N)R zr=X0-1;Yo=Wj;k>=0;--k){W2=z2[zr];zr^=1<<W2;}s.jb(p);Vm}}CW U9 wq(Zx,Qu){K>x0(N),ye(N)W3)F Wv)ye[v]|=1<<u;C gy=0;O yg=Zn L g6=[&](L&&self
,U2,I zr,ll yl,ll qr,X g,X e)->Zz{if((++gy&4095)Qr&&K0)yg=Wh;if(yg||qr>B)Y;if(k==N V2 f=wu(g)-X(qr)/B-0.002*e;if(f>xs){s.jb(x0);Vm}Y;}Vp Ui!(zr&(1<<v))&&Xw<k)Y;Vp Q(zr&(1<<v))||(ye[v]&~zr)||X6>k Y9 q3=k?x0[J5:-1;x0[k]=v;self(self,k+1,zr|(1<<v),yl+Uy,qr+Ub*yl+ti[v]*Uy,g+sv(K1,e+rv(K1);}};g6(g6,0,0,L0,0,0,0)Qp!yg;Ja ub(Zx,Qu Q N<=10||K0)Y;Zh<K>>ha(N+1);Zh<ll>td(N+1,L0)R gz=0;Ye<=W4){Vp Q Xw<k)td[k]+=Uy;Xf X6<k&&Xw>=k)ha[k].Ws;}gz=T gz,Vx ha[k]Zw)S gz>20)Y;}Zh<K>>p8(N+1,K>(N,-1));Ye<=W4)F Q2<Vx ha[k]Zw;++b)p8[k][ha[k][b]]=b;L wr=[&]Kf z5,X qf)->K>{Zu St{Zj zr;Xa q3;X vq;I z2;};Zh<Zh<pair<Xa,Xa>>>vr(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,Js,-1});Yt b4=1<<20,mj=24000;Zh<Zo>b5(b4,Wx);K>g0(b4,-1),v0;v0.reserve(16384);Ye<W4 Q(k&7)Qr&&K0)Y{}R vs=0,jz=-1;K>elig;Vp)if(X6<=k&&Xw>=k){elig.Ws S Xw==k Q p8[k][v]>=0)vs|=1<<p8[k][v];Yn jz=v;}}I szK=Vx ha[k]Zw,te[22]H Q2<szK;++b)te[b]=p8[V0[ha[k][b]];Zu EI{I v,ob,nb;Zj nd;};Zh<EI>einf;Wi:elig){O blk=Zn Zj nd Ux Wv Q Ug<k Y9 bu=p8[k][u]S bu>=0)nd|=1u<<bu;Yn{blk=Wh;Y3}Xe!blk)einf.Zk{v,p8[k][v],p8[V0[v],nd});}L&curL=lay[k&1]Kv&k7=lay[!(k&1)];k7.Uv H qx:v0){b5[qx]=Wx;g0[qx]=-1;}v0.Uv H si=0;si<Vx curL Zw;++si){E St&st=curL[si];Zj cf=Wr vs&~st.zr;I cg=Ku(cf)+(jz>=0?1:0)S cg>1)D ll yl=td[k];Zj mm=st.zr,proj=0;Yk mm P b=Vj(mm);mm&=mm-1;yl+=h5[ha[k][b]]R nb=te[b]S nb>=0)proj|=1u<<nb;}for(E L&ei:einf Jw=ei.v;if(ei.ob>=0&&((st.zr>>ei.ob)&1u)U3 cg==1 Q jz>=0 Q v!=jz)D}Xf ei.ob<0||!((cf>>ei.ob)&1u))D Xe(ei.nd&~st.zr)!=0)D Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)U lk=st.q3>=0?(z5*sv(st.K1 Vk(st.K1):Js;X nv=st.vq+lk-qf*X(yl*Ub+Uy*ti[v])*qy;Zo xd=((Zo)nm<<10)|(Zo)(v+1)R h=Uw xd*Jj)>>(64-20));Yk b5[h]!=Wx&&b5[h]!=xd)h=(h+1)&(b4-1)S b5[h]==Wx){b5[h]=xd;g0[h]=Vx k7 Zw;v0.Zk h);k7.Zk{nm,(Xa)v,nv,si})Wc{I ix=g0[h]S nv>k7[ix].vq){k7[ix].vq=nv;k7[ix].z2=si;}}}Xe k7.Y8)Y{}S k7 Zw>mj){V5(k7.Z3,k7.Z3+mj,k7.Uj,[](E St&a,E St&b){Y a.vq>b.vq;});k7.Vs(mj);}vr[V0.reserve(k7 Zw)Zi L&v:k7)vr[V0.emplace_back(v.q3,v.z2);}L&fin=lay[N&1]S fin.Y8)Y{}R bi Ux i=1;i<Vx fin Zw;++i)if(fin[i].vq>fin[bi].vq)bi=i;K>ord(N)R ci=bi;Yo=N;k>=1;--k){ord[J5=vr[k][ci].Xm;ci=vr[k][ci].Ys J0 ord;}U qf=W;F it=0;it<5&&Zp<qi;++it V2 z5=W/T W,k8+(Uz?s.h6:xr.h6))Kv p=wr(z5,qf)S p.Y8)Y3 ll c=zx(p)U b6=xs;xy(s,p)S c>B)qf=Z 1e6,qf*2.5+0.5);Xf qf>W)qf=T W,0.5*(W+qf));Xf it>=1&&fabs(xs-b6)<Vv)Y3}}I main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xo TL=atof(envs("ROUTE_TL","4.75"));RNG qu(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);dd();N Wn;L0=zo();B=zo();Qv.Vs(N);h5.Vs(N);j2.Vs(N);ti.Vs(N);k8=0;Xp){Qv[i]=tw();h5[i]=zo();j2[i]=zo();ti[i]=zo();k8+=Qv[i];v2+=j2[i]*L0+h5[i]*ti[i];}SR.assign(Zr)N*N,0)Hf]=Z uc(),100000u)Hf]|=Z uc(),1000u)<<17;I M Wn;xz.V9,{});zs.V9,{})H e=0;e<M;e++V7 Wn-1,v Wn-1;xz[u].Ws;zs[v].Zk u);}lo.Vs(N);hi.Vs(N);Xp){lo[i]Wn-1;hi[i]Wn-1;}r7=k8+100.0*(Wj);qy=W/Kf)B;k9();Xp)tx[i]={I(h5 Qf,Qi}U tf Ux Vf<N;a++V2 m Ux Q2<N;b++)m=T m,sv(Uk);tf+=m;}va=T W,k8+0.7*tf);ea=.15;w4();ke(W/va);z9();Kn>j5;K>g1=kc([](I,Uc zm(v);}Qq g1.Y8||!q0(g1)){X4 none(N,0);g1.Uv;df(none,0,&g1);}K2"edf",g1}Qq N>1)K2"sidney",x8(yo(Z TL*0.14,Zp+0.55)))}Qq N>1)K2"nn",kc([](I q3,Uc q3<0?1e-9*zm(v):t2(K1;})})U ja=Jc(N>1&&N<=600)K2"cc",x8(pd(ja))}Qq N>10)wz(j5,qu,TL*0.13);qb kq;O g2=Zn X ur=-Z8;ll z6=numeric_limits<ll>::T)Zi L&[name,
p]:j5 Q!q0(p))D ll c=zx(p)U f=ww(p);O g3=!g2||(c<=B&&(z6>B||f>ur))||(c>B&&z6>B&&c<z6)S g3){kq.jb(p);g2=Wh;ur=f;z6=c;}Xe!g2 Q!q0(g1))Y 1;kq.jb(g1);}qo(kq);O exact=N<=10&&wq(kq,TL*0.8)S N>=2&&!exact){wp(kq);ub(kq,Z TL*0.25,Zp+0.45)Qq kq.qr>B){ju(kq,qu,7,1,1e10,TL*0.2)H kt=0;kt<8&&kq.qr>B&&Zp<TL*0.18;++kt)wm(kq,qu,0,N,1e6)H tg=0;kq.qr>B&&Zp<TL*0.96;++tg){qb v1=kq;if(tg%3==1){E L&p=j5[Y5(j5 Zw)].Ys;if(q0(p))v1.jb(p);}y3(v1,qu,Z TL*0.96,Zp+TL*0.065)Qq v1.qr<kq.qr)kq=Qx(v1)S kq.qr>B)ju(kq,qu,7,1+Y5(5),1e10,TL*0.96);}}qo(kq);{I jw=0;Vq)jw+=hi[i]-lo[i];zg.xa=jw>.26*N*N&&M<2*N;if(zp&1)zg.xa=zg.xa||(M<2*N&&jw>.125*N*N&&va>42000)S zp&2)zg.xa=M<3*N&&jw>.135*N*N;X pw=N>=150&&jw>.22*N*N&&M<3*N?.91:.82;gl(kq,qu,TL*(N<50?.962:pw),.7);kq=Uz?kq:xr;if(N>=50&&!Uz V2 tm=Zp S Kz)wd.m4(kq,Z TL*.945,tm+TL*0.05));ua()U preBF=xs;Ze rn w;w.m7(kq,qu,TL*.98)S Kz&&xs>preBF+Vv&&Zp<TL*.990){kq=xr;wd.m4(kq,Z TL*.992,Zp+TL*0.015),Jx,Kz-960));}}}qb s=Uz?kq:xr;bx(s,TL*0.994)S!Uz&&Zp<TL){s=xr;bx(s,TL);}}Uo&v7=(!Uz&&q0(xr.p)&&zx(xr.p)<=B)?xr.p:kq.p;string buf Ue){buf+=to_string(v7[zk?Wj-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)Qp 0;}
