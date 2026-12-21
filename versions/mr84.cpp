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
#define K for(int
#define I int
#define Z return
#define A static
#define G continue;
#define L const
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define C unsigned
#define Zm false;
#define S ;if(
#define Zo elapsed()
#define Zp uint64_t
#define U s.p
#define V auto
#define Zs (size_t
#define Zt struct
#define Zu size_t
#define F [505]
#define Zw qc&s
#define Zx u=0;u<N;u++)
#define Zy void
#define D bool
#define Z0 v=0;v<N;
#define Z1 .size()
#define Z2 begin()
#define Z3 inline
#define Z4 s.PO
#define Q ){if(
#define E Zh<I
#define Z7 numeric_limits<X>::infinity()
#define P ){I
#define Z9 K i=0;i
#define W Z Zm
#define Yb L Zw,L qw&m
#define Yc Zw,L qw&m
#define Yd L Zw
#define Ye K k=0;k
#define Yf I a=m.a,b=m.b,c
#define Yg Z true;
#define Yh [&](I
#define R min(
#define Yj s.PP
#define Yk else if(
#define Yl else
#define Y ;I
#define Yn K k
#define Yo s.qx
#define Yp while(
#define H ;K
#define Yr 524287)
#define Ys K j=0;j
#define Yt (I a,I b
#define Yu a=m.a,b=m.b,c
#define Yv I a
#define Yw K i
#define Yx sizeof(I)
#define Yy break;
#define T max(
#define Y0 A Zy
#define Y1 A Z3
#define Y2 Yp IN[IP]>='0'&&IN[IP]<='9'
#define Y3 qu.qi
#define Y4 constexpr I
#define Y5 U[k]
#define Y6 __builtin_ctzll
#define Y7 empty()
#define Y8 second
#define Y9 int16_t
#define Xa front
#define Xb }if(
#define Xc )G I
#define Xd IN[IP]
#define J ;X
#define Xf .001+38*R.01,s.qo)
#define Xg K Z0 v++
#define Xh A I
#define Xi 131071)
#define Xj s.qo
#define Xk A X
#define Xl L X
#define Xm clamp(
#define Xn Z9<N;i++
#define Xo short
#define Xp s.at
#define Xq &65535
#define Xr s,m)
#define Xs >>19)*.000002
#define Xt m.c
#define Xu >>17)
#define Xv hi[v]
#define Xw RNG&qu
#define Xx qu.ql()
#define Xy Yh i,I j
#define O m.a
#define X0 U[i
#define X1 Yo[v]
#define X2 m.zt
#define X3 qj.qk
#define X4 Zh<char>
#define X5 lo[v]
#define X6 x=U[a],y=U
#define X7 X qf,X
#define X8 u][v]
#define X9 (IN[IP++]-'0')
#define Va qm(s);
#define Vb 1.0
#define Vc L I
#define Vd )G X
#define Ve a=0;a
#define Vf Z4[b]-Z4[a]
#define Vg fill_n
#define Vh __builtin_ctz
#define Vi -0.002*rv
#define Vj Yj[b]-Yj[a]
#define Vk ;}I
#define Vl swap
#define Vm r.qi
#define Vn K Z0++v
#define Vo Z9<N;++i
#define Vp qj.ql[u]
#define Vq resize
#define Vr .001*Xj
#define Vs 1e-12
#define Vt Y1 D
#define Vu (I)
#define Vv Yn=a;k<b;k++
#define Vw m.dC
#define Vx k+1]
#define Vy memcpy(
#define Vz nth_element
#define V0 first
#define V1 copy_n
#define V2 >>32)
#define V3 assign(N
#define V4 m.b
#define V5 Xt+1
#define V6 s.qr
#define V7 qb::qt
#define V8 jg[v]
#define V9 )L{Z
#define Ua I v){Z
#define Ub i][j]
#define Uc ){X
#define Ud a,b)
#define Ue ;Ye<N;k++
#define Uf hi[u]
#define Ug Gi+=m.p9;s.Ei+=m.ua
#define Uh N-1
#define Ui end()
#define Uj P u
#define Uk ++P
#define Ul L E>
#define Um ;memmove(p
#define Un Yo[u]
#define Uo )if(
#define Up K u:zs[v]
#define Uq V6+=Vw;s.Ug;s.k8();
#define Ur K v
#define Us I((
#define Ut h9[v]
#define Uu Zw,qb&w
#define Uv xq.p.Y7
#define Uw u,v)
#define Ux qu.cl()
#define Uy )W I
#define Uz U.data()
#define U0 s,qu,m
#define U1 qa[x][y]
#define U2 Vb/T Vb,k5+s.h7)
#define U3 x=U[p1],y=U[p2
#define U4 Yt){Z(a<0||b<0)
#define U5 A E
#define U6 A D
#define U7 K Zx
#define U8 back(
#define U9 qf,qd
#define Wa lo[u]
#define Wb r.ql()
#define Wc Zi Zu i=0;i
#define Wd pc[x]+vk[y]
#define We I k
#define Wf 0;X
#define Wg H Ve<N;
#define Wh =Vu zo()
#define Wi Xg)if(yp[v]
#define Wj y==x||y==x+1)W
#define Wk (Zj)
#define Wl Zk v)
#define Wm L Zj M=0x1FFFFu;m.p9=Us n1&M
#define Wn ;}Yl
#define Wo >>19)
#define Wp Xj*.001
#define Wq )G if(
#define Wr true;
#define Ws F F
#define Wt >>16
#define Wu ~0ULL
#define Wv template<class
#define Ww q3&&qe
#define Wx jk.ze
#define Wy p[k]
#define Wz H Z0++v
#define W0 N;++k
#define W1 X xh,X7
#define W2 pair<I,I
#define W3 ja(s,m
#define W4 K b=0;b
#define W5 xm[1].k2
#define W6 P p1=O,p2=Xt
#define W7 P Yu=m.j,d=V5
#define W8 X)Gi*0.001;h5=(X)Ei*0.001
#define W9 Xu)-Us o1 Xu+(o2 Xu+(o3 Xu
#define Qa ua+=Us t Xu+(z Xu)-Us l Xu
#define Qb ;Xb
#define Qc ){V
#define Qd [i])
#define Qe S!w.ze)Va Yg}
#define Qf T 0.,u8.xg-wi)-vf-1.e-12
#define Qg ==0
#define Qh qw&m
#define Qi I(jg Qd,Y9(lo Qd,Y9(hi Qd
#define Qj X0-1]
#define Qk H v:xw[u]
#define Ql ]S v<0)W
#define Qm wa,wb,wc})
#define Qn v=0;Y2)v=v*10
#define Qo m.ua=Us n1 Xu+(n2 Xu+(n3
#define Qp )S
#define Qq Y1 X
#define Qr X qh
#define Qs K Ve
#define Qt std::move
#define Qu U.Z2
#define Qw qf*q2
#define Qx Yh a,I b
#define Qy V4-O,y=V5-V4,t F S x
#define Qz S t>qh)Yy X q6=(t-q7)
#define Q0 xz>=0?xz:ui[Xx&4095]/xh
#define Q1 sizeof
#define Q2 reverse
#define Q3 {Z
#define Q4 }CW Y0
#define Q5 0;if
#define Q6 ;}Zy
#define Q7 U[c
#define Q8 1;if
#define Q9 .002*rv
#define Ja O=a;V4
#define Jb U[g-1]
#define Jc 0x9e3779b97f4a7c15ULL
#define Jd ;Z
#define Je 1ULL<<
#define Jf -Z4
#define Jg i+1
#define Jh p+x,Yx*y)
#define Ji s.xn(O,Xt);
#define Jj SR[Zs)a*N+b]
#define Jk qw m S!uz(U0)Vd d=W3
#define Jl Yb P Yu=Xt,cv=b-a,cw
#define Jm p9+=Us t&Xi+(z&Xi)-Us
#define Jn &&I(qu.s>>38&15)<(up
#define Jo 0.0
#define Jp copy
#define Jq size
#define Jr __builtin_popcountll
#define Js begin
#define Jt P v
#define Ju ;V
#define Jv -Yj
#define Jw T 0
#define Jx Zh<X
#define Jy 0;I
#define Jz };Zt
#define J0 U[a
#define J1 Yd,Xw
#define J2 k-1]
#define J3 1);vr
#define J4 K t=0;t
#define J5 xm[0].k2
#define J6 w[Zs)a*n
#define J7 vp+(b-a)
#define J8 Yd,RNG&r,Qh
#define J9 w=0;w<h6;w++
#define Ka u=0;u<N;++u
#define Kb Wc<q Z1;i++)for(V&e
#define Kc t,Yx*x)Wn{Vy t,Jh Um
#define Kd Vy t,p,Yx*x)Um,Jh;Vy
#define Ke 56&15)<uy&&na)u=jj[(
#define Kf i++)Ur:ql[at(i)]P j
#define Kg (X
#define Kh ;}X
#define Ki R 1.,
#define Kj &&X3>=4
#define Kk [t-1]
#define Kl (zf&8191)Qg
#define Km Zh<pair<string,E>>
#define Kn ++kp){Vo Uc qg=-1e6
#define Ko Us o1&M)+(o2&M)+(o3
#define Kp W X2=2;Ja=b;Xt=d-1
#define Kq Jm l&Xi+(h&Xi);m.Qa
#define Kr U9,xe-1)){pk.f3(tk)
#define Ks sign
#define Kt __builtin_popcount
#define Ku }Z
#define Kv X0]
#define Kw R N
#define Kx e.to
#define Ky U[j
#define Kz w.qs
#define K0 wg.n
#define K1 Zo>=qh
#define K2 ;k++)
#define K3 zb,v)
#define K4 jz.Zk{
#define K5 Vl(x,y
#define K6 w.zn(s
#define K7 (k<64?a:b)
#define K8 *q2,-0.5*zj,2.0*zj
#define K9 Uh;i>=0;i--Uj=yr[i
#define Ha Uz+O,x=Qy<y){Kd p
#define Hb Q!(k&3)&&Zo>vb)Yy
#define Hc up.j4(s,jk,m,zy,U9
#define Hd g[q[i]]Uo e.ty>Vs&&
#define He [i]-pc[j]:qz[Ub-vk
#define Hf ;Zj l=sr(x,v),h=sr
#define Hg sr(y,v);m.Kq+(h Xu
#define Hh s);xf();fh(qe);zz(
#define Hi Wc<Zs)N*N;i++)SR[i
Zt RNG{Zp s;explicit RNG(Zp x):s(x?x:88172645463325252ULL){}Zp ql(){s^=s<<13;s^=s>>7;s^=s<<17;Z s Kh cl()Q3(ql()>>11)*(Vb/9007199254740992.0)Vk qi(I n)Q3 Vu(((ql()V2*(Zp)Wk n)V2;}};A L char*envs(L char*k,L char*d){L char*v=getenv(k)Jd v?v:d;}A X4 IN;A Zu IP=0;Y0 dn(){IN.Vq(1<<22);Zu jc=0 Zi;;Q jc==IN Z1)IN.Vq(IN Z1*2);Zu r=fread(IN.data()+jc,1,IN Z1-jc,stdin)S r==0)Yy jc+=r;}IN.Vq(jc);IN.Zk 0);}Y0 wv(){Yp Xd&&(Xd==' '||Xd=='\n'||Xd=='\r'||Xd=='\t'||Xd=='\v'||Xd=='\f'))IP++;}A ll zo(){wv();ll Qn+X9;Z v;}A Zj ue(){wv();Zj Qn+Wk X9;v*=1000;if(Xd=='.'){IP++;Zj zj=100;Y2){v+=zj*Wk X9;zj/=10;}Ku v;}Xk t0(){wv()J Qn+X9 S Xd=='.'){IP++J f=0.1;Y2){v+=X9*f;f*=0.1;}Ku v;}Xh N;A ll L0,B;A Jx>Qv;A Zh<ll>h9,jg,ti;A Zh<Zj>SR;A Zh<E>>xw,zs;U5>lo,hi;Xk k5,r7;Y1 Zj sr U4?0u:Jj;}Qq sv U4?Jo:Kg)(Jj&0x1FFFFu)*0.001;}Qq rv U4?Jo:Kg)(Jj Xu*0.001;}Qq ww(X h7)Q3 r7==0?Jo:log(T k5+h7,Vs));}Xk q2=Vb;Qq tj(X h7,X qo,X dG Q r7==0)Z Jo;if(qo>Vb||k5+h7+dG<Vb)Z ww(h7+dG)-ww(h7)J x=dG*qo;if(x>=0.05||x<=-0.05)Z ww(h7+dG)-ww(h7)Jd x*(Vb-x*(0.5-x*(Vb/3.0-x*0.25)));}Qq wx(X z Uc zc=z>-20.0?z:-20.0;zc=zc<Jo?zc:Jo;int32_t j8=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Vy&r,&j8,Q1 r)J v=z>-20.0?Kg)r:Jo;Z z>=Jo?Vb:v;}U6 xx;A ll vy;A ll zw(Ul&p){ll yq=0,c=vy;K a:p){c+=jg[a]*yq;yq+=h9[a];Ku c;}Y0 ml(Ul&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N K2{Zj v=SR[Zs)Wy*N+p[Vx];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y0 cm(Ul&p,X&h7,X&h5){ll Gi,Ei;ml(p,Gi,Ei);h7=(W8;}Xk wy(Ul&p Uc h7,h5;cm(p,h7,h5)Jd ww(h7)-Kg)zw(p)/Kg)B-0.002*h5;}U6 q0(Ul&p Q(I)p Z1!=N)W E>qx(N,-1)Ue Q Wy<0||Wy>=N||qx[Wy]!=-1)W qx[Wy]=k;}U7{if(qx[u]<Wa||qx[u]>Uf)W Ur:xw[u]Uo qx[u]>=qx[v])W}Yg}Zt Data{I o,p;Y9 e,l;};A Data t1 F;U5>yr;Xh vz=0;A Zh<Zp>v0,vs;Vt t2 Yt)Q3(v0[Zs)a*vz+(b>>6)]>>(b&63))&1ULL;}Vt t3 Yt){L Zp*da=&vs[Zs)a*vz],*ab=&v0[Zs)b*vz]H w=0;w<vz;++w)if(da[w]&ab[w])Yg W}Vt v1 Yt)Q3 a!=b&&!t2(Ud&&T lo[a]+1,lo[b])<=R hi[a]+1,hi[b])&&!t3(Ud;Q4 k6(){E>v2(N,0)H Zx Ur:xw[u])v2[v]++;yr.clear();E>st;U7 if(!v2[u])st.Zk u);Yp!st.Y7 Uj=st.U8);st.pop_back();yr.Zk u)Qk Uo--v2[v]Qg)st.Wl Vk h6=(N+63)/64;vz=h6;Zh<Zp>t4(Zs)N*h6,0),g6(Zs)N*h6,0)H i=K9]Qk){t4[Zs)u*h6+v/64]|=Je(v%64)H J9)t4[Zs)u*h6+w]|=t4[Zs)v*h6+w];}}Xn Jt=yr[i]H u:zs[v]){g6[Zs)v*h6+u/64]|=Je(u%64)H J9)g6[Zs)v*h6+w]|=g6[Zs)u*h6+w];}}v0=g6;vs=t4;V mo=[&](L Zh<Zp>&bs,I u){E>yo;K J9){Zp x=bs[Zs)u*h6+w];Yp x P b=Y6(x);yo.Zk w*64+b);x&=x-1;}Ku yo;}H round=0;round<4;round++){D ki=Zm Yw=K9];E>d=mo(t4,u)S d.Y7)G E>hs;Ur:d)hs.Zk Xv);sort(hs.Z2,hs.Ui)Y qg=Uf Zi Zu k=0;k<hs Z1 K2 qg=R qg,hs[k]-Vu(k+1)Qp qg<Uf){Uf=qg;ki=Wr}}Xn Jt=yr[i];E>a=mo(g6,v)S a.Y7)G E>ls;K u:a)ls.Zk Wa);sort(ls.rbegin(),ls.rend())Y qg=X5 Zi Zu k=0;k<ls Z1 K2 qg=T qg,ls[k]+Vu(k+1)Qp qg>X5){X5=qg;ki=Wr}Xb!ki)Yy}}U6 dq(L X4&v3,I q7,E>*yo=nullptr){E>v2(N,0)H Zx if(!v3[u])Ur:xw[u])v2[v]++;Zh<E>>wz(N+1);priority_queue<W2>,Zh<W2>>,greater<W2>>>ys;V mp=Yh v,We Q X5<=k)ys.push({Xv,v});Yl wz[X5].Wl;}H Zx if(!v3[u]&&v2[u]Qg)mp(u,q7);Yn=q7;k<N K2{Ur:wz[k])ys.push({Xv,v});wz[k].clear(Qp ys.Y7)W V[h,v]=ys.top();ys.pop(Qp h<k)W if(yo)yo->Wl H w:xw[v]Uo--v2[w]Qg)mp(w,k+1);}Yg}Wv t5,class cn>U5>kj(t5 v4,cn co){E>v5(N),g4(N),xy;X4 v3(N)Wz){v5[v]=zs[v]Z1;++g4[Xv];}Ye<W0 P qk=0,tx=k Zi;tx<N;++tx){qk+=g4[tx]S qk>=tx-k+1)Yy}I qg=-1,zb=k?xy.U8):-1;X qy=-Z7 Wz Q v3[v]||v5[v]||X5>k||Xv>tx||Xv<k Vd x=v4(K3 S x>qy){qg=v;qy=x;}Xb qg<0)Z{};xy.Zk qg);v3[qg]=1;--g4[hi[qg]]H
v:xw[qg])--v5[v];co(qg);Ku xy;}U5>j9(L function<X(I,I)>&v4)Q3 kj(v4,[]Vu{});}U5>x4(Ul&ds){E>jh(N)Ue)jh[ds[k]]=k;Z j9(Yh,Ua-Kg)jh[v];});}Xk v6=Vb;Qq t6 Yt)Q3 sv(Ud-0.002*v6*rv(Ud;}Xk zl(Ua Ut==0?1e18:Kg)V8/Kg)Ut;}Zt nj{Zt h5{I to;X ty;I uw;};Zh<Zh<h5>>g;E>dk,it;explicit nj(I n):g(n),dk(n),it(n){}Zy v7 Yt,X c){g[a].Zk{b,c,Vu g[b]Z1});g[b].Zk{a,0,Vu g[a]Z1-1});}D bfs(I s,I t){fill(dk.Z2,dk.Ui,-1);dk[s]=0;E>q{s}Kb:Hd dk[Kx]<0){dk[Kx]=dk[q[i]]+1;q.Zk Kx);Ku dk[t]>=0 Kh g7(I v,I t,X f Q v==t)Z f;K&i=it[v];i<Vu g[v]Z1;i++){h5&e=g[v][i]S e.ty>Vs&&dk[Kx]==dk[v]+1 Uc d=g7(Kx,t,R f,e.ty)Qp d>Vs){e.ty-=d;g[Kx][e.uw].ty+=d;Z d;}}Ku 0 Kh ux(I s,I t Uc f=0;Yp bfs(s,t)){fill(it.Z2,it.Ui,0);Yp X d=g7(s,t,1e300))f+=d;Ku f;}X4 w0(I s){X4 v8(g Z1,0);E>q{s};v8[s]=1 Kb:Hd!v8[Kx]){v8[Kx]=1;q.Zk Kx);Ku v8;}};U5>vj(L X4&mq){E>q4(N,0)H Z0 v++Uo mq[v])Up Uo mq[u])q4[v]++;priority_queue<pair<X,I>>pq;Xg)if(mq[v]&&!q4[v])pq.push({zl(v),-v});E>yo;Yp!pq.Y7 Jt=-pq.top().Y8;pq.pop();yo.Wl H w:xw[v]Uo mq[w]&&--q4[w]Qg)pq.push({zl(w),-w});Ku yo;}CW U5>yt(Qr){X4 yp(N,1)Y kk=N;E>yo;Yp kk>0&&Zo<qh){E>mr;Wi){D ok=Wr Up Uo yp[u]){ok=Zm Yy}if(ok)mr.Wl Vk yu=-1;Ur:mr)if(Ut==0){yu=v;Yy}if(yu>=0){yo.Zk yu);yp[yu]=0;kk--;G}I ms=mr[0]H v:mr)if(zl(v)>zl(ms))ms=v;X4 ha(N,0);ha[ms]=1;X k7=zl(ms),zj=1;Wi)zj+=V8+k7*Ut H g8=0;g8<40;g8 Uk s=N,t=N+1;nj d(N+2)J qx=0;Wi Uc w=V8-k7*Ut S w>0){d.v7(s,v,w);qx+=w;}Yk w<0)d.v7(v,t,-w)H u:zs[v]Uo yp[u])d.v7(v,u,1e300)Kh f=d.ux(s,t)S qx-f<=1e-9*zj)Yy X4 zd=d.w0(s),hb(N,0)J sp=0,so=Jy cp=0;Wi&&zd[v]){hb[v]=1;sp+=V8;so+=Ut;cp++Qb!cp||so<=0)Yy X nl=sp/so;if(nl<=k7*(1+Vs))Yy k7=nl;ha=hb;}E>part=vj(ha)H v:part){yo.Wl;yp[v]=0;kk--;}Xb kk>0)Ur:vj(yp))yo.Wl;Z yo;Q4 w1(Km>&jz,Xw,Qr){Zh<ll>mt(N*N),mu(N)H Ka)Vn){ll uf=T 0LL,Ut*jg[u]-h9[u]*V8);mt[u*N+v]=uf;mu[v]+=uf;}Xl cq[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi X qf:cq Q Zo>qh)Yy V x5=mu;V qy=Yh zb,Ua t6(K3/v6-qf*X(x5[v])/B+0.04*Ux/N;}Ju cr=Yh u){Vn)x5[v]-=mt[u*N+v];}Ju xy=kj(qy,cr)S q0(xy))K4"joint",Qt(xy)});}}U5>w2(L Jx>&w,I n,X Ks){Xl INF=Z7;Jx>u(n+1,0),v(n+1,0),w3(n+1);E>p(n+1,0),tk(n+1,0);X4 t7(n+1)H i=1;i<=n;i++){p[0]=i;I j0=0;fill(w3.Z2,w3.Ui,INF);fill(t7.Z2,t7.Ui,0);do{t7[j0]=1;I i0=p[j0],j1=Wf zn=INF;Xl*kl=&w[Zs)(i0-1)*n]H j=1;j<=n;j++Uo!t7[j]Uc km=Ks*kl[j-1]-u[i0]-v[j]S km<w3[j]){w3[j]=km;tk[j]=j0;Xb w3[j]<zn){zn=w3[j];j1=j;}}Ys<=n;j++Uo t7[j]){u[p[j]]+=zn;v[j]-=zn Wn w3[j]-=zn;j0=j1;}Yp p[j0]!=0);do{I j1=tk[j0];p[j0]=p[j1];j0=j1;}Yp j0);Ku p;}CW U5>v9(X&x6 P n=N+1;Xl ct=-1e7;Jx>w(Zs)n*n,ct)Wg a++)W4<N;b++Q!v1(Ud)G J6+b]=t6(Ud;}Xg Q X5==0)w[Zs)N*n+v]=Q5(Xv==Uh)w[Zs)v*n+N]=0;}V p=w2(w,n,-1);E>t8(n)H j=1;j<=n;j++)t8[p[j]-1]=j-1;x6=0;Qs<n;a++)x6+=J6+t8[a]];E>cu(n,-1)Ju nk=[&](){fill(cu.Z2,cu.Ui,-1)Y c=0;K s=0;s<n;s++Uo cu[s]<0 P x=s;Yp cu[x]<0){cu[x]=c;x=t8[x];}c++;Ku c;}Y g9=nk();Yp g9>1 Uc qg=-Z7 Y ba=-1,bb=-1;Qs<n;a++Uc wa=J6+t8[a]]H b=a+1;b<n;b++Uo cu[a]!=cu[b]Uc g=J6+t8[b]]+w[Zs)b*n+t8[a]]-wa-w[Zs)b*n+t8[b]]S g>qg){qg=g;ba=a;bb=b;}}}Vl(t8[ba],t8[bb]);g9=nk();}E>ea;K x=t8[N];x!=N;x=t8[x])ea.Zk x)Jd ea;}HX Zt qc{E>p,qx;Zh<ll>PO,PP;ll qr=0,Gi=0,Ei=Wf h7=0,h5=0,qo=Vb;Zy k8(){h7=(W8;qo=(k5+h7>=Vb)?(Vb/(k5+h7)):2.0 Q6 x7(Ul&perm){p=perm;qx.V3,0);PO.V3+1,0);PP.V3+1,0);xn(0,Uh);qr=zw(p);ml(p,Gi,Ei);k8()Q6 xn(Yv,I c){Yn=a;k<=c K2{qx[Wy]=k;PO[Vx=PO[k]+h9[Wy];PP[Vx=PP[k]+jg[Wy];}}X h2(V9 ww(h7)-Kg)qr*q2-0.002*h5 Vk at(We V9(k<0||k>=N)
?-1:Wy;}Jz qw{I zt=0,a=0,b=0,c=0,p9=0,ua=0,j=0;ll dC=0;};Y1 Zy x8(Yd,Qh P Yu=Xt;I pa=Xp(a-1),x1=J0],xb=U[b-1],y1=U[b],yc=Q7],nc=Xp(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wm)+(n2&M)+(n3&M))-Ko&M));Qo W9);ll OA=Vf,PA=Vj,OB=Z4[c+1]Jf[b],PB=Yj[c+1]Jv[b];Vw=OB*PA-OA*PB;}Vt qn(Jl=c-b+Q8(cv<=cw){Vv)K y:xw[Y5]P q=Yo[y]S q>=b&&q<=c)W}}Yl{Yn=b;k<=c K2 K x:zs[Y5]P q=Yo[x]S q>=a&&q<b)W}}Yg}Vt ub(Jl=c-b+1;Vv Uo k+cw>hi[Y5])W Yn=b;k<=c;k++Uo k-cv<lo[Y5])W Z qn(Xr;}Y1 Zy w4(Yc P*p=Ha+y,Kc+y,p,Yx*x);Vy p,t,Yx*y);}Ji}Y1 Zy ug(Yd,Qh W6;I U3],a=Xp(p1-1),b=U[p1+1],c=U[p2-1],d=Xp(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wm)+(n2&M)+(n3&M)+(n4&M))-Ko&M)+(o4&M));Qo Xu+(n4 W9+(o4 Xu);ll OM=Z4[p2]Jf[p1+1],PM=Yj[p2]Jv[p1+1];Vw=(h9[y]-h9[x])*PM+h9[y]*jg[x]+OM*jg[x]-h9[x]*jg[y]-OM*jg[y];}Vt ji(Yb W6,U3]H z:xw[x]P q=Yo[z]S q>p1&&q<=p2)W}K z:zs[y]P q=Yo[z]S q>=p1&&q<p2)W}Yg}Vt kn(Yb W6,U3]S hi[x]<p2||lo[y]>p1)W Z ji(Xr;}Y1 Zy tl(Yc){Vl(U[O],U[Xt]);Ji}Y1 I yv(Xw Q N<=1)Z 1;Zp r=Xx;Zj hi32=Wk(r V2,lo32=Wk r;I lim=(lo32<3435973837u)?R Uh,12):(Uh)Jd 1+Vu(((Zp)hi32*Wk lim)V2;}A Zh<E>>q9;U5>yw,ko;Xk pc F,vk F,qz Ws,j2,w5,pd;Xh xe;Xk np Ws,eb;A ll cx Ws;Xh cy F,t9 F;Y0 w6(){U7{I l=0,n=0;ll a F;Xg)if(u!=v Q t2(Uw||Xv<=Wa)++l;Yk!t2(v,u)&&X5<Uf)a[n++]=Ut*jg[u]-h9[u]*V8;}sort(a,a+n);ll*p=cx[u];p[l]=0;Ye<n;++k)p[l+Vx=p[l+k]+a[k]Y x=cy[u]=T l,Wa),y=t9[u]=R l+n,Uf);ll ka=*min_element(p+x,p+y+1);Yn=x;k<=y K2 Wy-=ka;}U7 Xg P l=T cy[u],cy[v]-1),r=R t9[u],t9[v]-1)S l>r){np[X8=1e5;G}V f=Yh k)Q3 cx[u][k]+cx[v][Vx;};Yp l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yl r=m;}np[X8=q2*f(l);}}Y0 kb(X t){j2=.72;w5=.55;pd=.48;xe=4;K Ka)Vn)qz[X8=v1(Uw?sv(Uw*t-Q9(Uw-eb*np[X8:-1e9;K kp=0;kp<xe;Kn,Y8=qg;Ys<N;++j Uc q=kp%2?qz[j]He[j]S q>qg)Y8=qg,qg=q;Yk q>Y8)Y8=q;Xb qg<-10)qg=Q5(Y8<-10)Y8=qg;X&x=kp%2?vk[i]:pc[i];x=.55*x+.45*(w5*Y8+(1-w5)*qg);}}}Y0 kq(Yd){K kp=0;kp<2;Kn;Ys<N;++j Q Yo[kp%2?i:j]==1+Yo[kp%2?j:i]Vd q=kp%2?qz[j]He[j];qg=T q,qg)Qb qg<-10 Vd&x=kp%2?vk[i]:pc[i];x=(x+qg)*.5;}}}Y0 xf(){q9.V3,{})Wg++a Qc&kl=q9[a]H b=0;b<N;++b)if(v1(Ud)kl.Zk b)Y qk=R 24,I(kl Z1));partial_sort(kl.Z2,kl.Z2+qk,kl.Ui,Yh x,I y)Q3 qz[a][x]-j2*vk[x]>qz[a][y]-j2*vk[y];});kl.Vq(qk);}yw.assign(Zs)N*24,0);ko.V3,0)Wg++a){ko[a]=Vu q9[a]Z1;Jp(q9[a].Z2,q9[a].Ui,yw.Z2+Zs)a*24);}}Zt yx{I ql F[16];C char yy F[16][16],xo F[16];Zy uh(){Xn)Ys<qk;j Uk n=0;Ye<qk;k++Uo ql[i][k]>=0&&ql[i][k]!=ql[Ub)yy[Ub[n++]=k;xo[Ub=n;}}I yz(I i,I j,C y2 P n=xo[Ub;Z n?yy[Ub[(y2*n)>>8]:j Vk qk=0,k9=0;Zy cz(Yd){Vo)ql[Kv][k9]=Xp(Jg);k9=(k9+1)&15;qk=R qk+1,16);uh();}};A yx qj;Xh zp F,zv F;Xh y3 F,jj F,na;Xh ec,uy;Xk ed,j3;Y0 va(J1 Q N<4)Z;Xk ev F,fa F;Z9+1<N;++i P a=Kv,b=X0+1];ev[i]=sv(Ud*Xj Vi(Ud Y fb=0;Ys<X3;j++)fb+=qj.ql[a][j]==b;y3[a]=fb;ev[i]+=ed*(.001+40*Xj)*fb/16.;fa[i]=ev[i];}na=0;y3[U.U8)]=0;Ys<N;j++Uo y3[j]<ec)jj[na++]=j;I ee=((Uh)*58)/100;Vz(fa,fa+ee,fa+(Uh))J thr=fa[ee]Y q7=0;Vo Q Jg==N||ev[i]<thr||i-q7+1>=16||!Y3(16)){Yn=q7;k<=i;++k){zp[Y5]=i-k+1;zv[Y5]=k-q7+1;}q7=Jg;}}}Xh y4 F,jf=0;Xk mv F;Y0 pe(Yd){A pair<X,I>xg F;I n=0;Ye+1<W0 P a=Y5,b=U[Vx J v=sv(Ud*Xj Vi(Ud;xg[n++]={v-T v,mv[a])-pd*vk[b],a};}jf=T 1,R n,N/10));Vz(xg,xg+jf-1,xg+n);Z9<jf;++i)y4[i]=xg[i].Y8;}U6 uz(J1,Qh,C qe=0){Zp r0=Xx;Zj b0=Wk(r0 V2,b1=Wk r0;if(N>=5&&b0<(qe?3650722201u:2018634629u
)P x=Vu(((Zp)b1*Wk N)V2,y;{Vc xb=Yo[y4[((b1 Wt)*Wk jf)Wt]],msk=-Vu((jf!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vc px=U[x];L Zj cs=R qe?qe:24u,Wk ko[px]);Zp r1=Xx Y u0=Q5(qe Kj&&(r1 V2<1073741824u Jt=qj.ql[px][Y3(X3)Ql y=X1;}Yk!cs||Wk(r1 V2<687194767u)y=Vu(((Zp)Wk r1*Wk N)V2;Yl{Zj k1=1u+Wk(((Zp)Wk r1*cs)V2 Y mw=yw[Zs)px*24+Y3(Vu k1)];y=Yo[mw&0xFFFF];u0=mw Wt;Xb Wj Zp r2=Xx Y glim=(qe||Wk(r2 V2<2576980378u)?R 6,N):N;I k4=1+Vu(((Zp)Wk r2*Wk glim)V2;L D lt=x<y;D sd=(r2&1ULL)!=Q5(u0&&((r2>>40)&3ULL))sd=(u0==2)S qe&&((r2>>42)&7ULL)<3ULL P clen=sd?zp[U[y]]:zv[px];k4=clen Vk a1=sd?x+1:Jw,x-k4+1),b1p=sd?y:x+1,c1=sd?R Uh,y+k4-1):y-1;I b2=sd?R x,y+k4):T y+1,x-k4+1);X2=0;O=lt?a1:y;V4=lt?b1p:b2;Xt=lt?c1:x;x8(Xr;Yg}if(N>=3&&b1<1073741824u P p1=Y3(N),d=1+yv(qu),p2=p1+d;if(p2>=N)W X2=1;O=p1;Xt=p2;V4=-1;ug(Xr;Yg}Zj rl=Wk(Xx V2 Y jc=1+(rl>=2362232013u)+(rl>=3435973837u)S rl>=3951369912u)jc=4+Y3(5)Y d=yv(qu),i=Y3(N);L D fw=(Xx&1ULL)!=0;X2=0;O=fw?i:i-d;V4=fw?i+jc:i;Xt=fw?i+jc+d-1:i+jc-Q8(O<0||V4<=O||Xt<V4||Xt>=N)W x8(Xr;Yg}Vt four(J1,Qh,I qp,I y5){Zp r=Xx Y x=Y3(N),y S(r&7)<2&&jf)x=Yo[y4[Y3(jf)]]Y u=U[x]S(r&24)&&ko[u])y=Yo[yw[24*u+Y3(1+Y3(R 12,ko[u])))]Xq];Yk(r&32)Kj Jt=Vp[Y3(X3)Ql y=X1 Wn y=Y3(N)S Wj Yv=R x+1,y),c=T x+1,y)Y p=1+Y3(qp),q=1+Y3(qp)S(r&192)Qg)p=zp[U[y]],q=zv[u]S((r>>12)&15)<(C)y5)q=p;I b,d;if(r&512){b=a;d=c;a-=p;c-=q Wn b=a+p,d=c+q;if(a<0||b>=c||d>N)Kp;m.j=c;V nq=Xy P x=Xp(i-1),y=Xp(j-1),v=Xp(i),w=Xp(j)Hf(y,w),t=sr(x,w),z=Hg);};nq(a,c);nq(b,d);Vw=(Z4[d]Jf[b])*(Yj[c]Jv[a])-(Yj[d]Jv[b])*(Z4[c]Jf[a]);Yg}Vt y6(Yb W7;Vv)Ur:xw[Y5]Uo X1>=b&&X1<d)W Yn=c;k<d K2 Ur:zs[Y5]Uo X1>=b&&X1<c)W Yg}Vt fc(Yb W7;Vv Uo k+d-b>hi[Y5])W Yn=c;k<d;k++Uo k+a-c<lo[Y5]Uy u1=d-c-(b-a)S u1)Yn=b;k<c;k++Uo k+u1<lo[Y5]||k+u1>hi[Y5])W Z y6(Xr;}Y0 tn(Yc W7;I vp F;V p=Uz;Jp(p+a,p+b,vp);Jp(p+c,p+d,J7)Um+a+(d-c),p+b,(c-b)*Yx);Jp(vp,J7,p+d-(b-a));Jp(J7,J7+(d-c),p+a);s.xn(a,d-1);}Vt x9(Yb)Q3 X2==2?fc(Xr:X2==0?ub(Xr:kn(Xr;}Y1 Zy xa(Yc Q X2==2)tn(Xr;Yk X2==0)w4(Xr;Yl tl(Xr;Uq}Qq ja(Yb,I fd,X qf=Vb Q fd==0)Z-Kg)Vw*q2;Xl v=tj(s.h7,Xj,Kg)m.p9*0.001)-qf*Kg)Vw*q2-Kg)m.ua*2e-6;Z(V6+Vw>B&&Vw>0)?-Z7:v;}Xk pg(J1,I fd Uc w7=Jy cp=0;K it=0;it<4000&&cp<600;it++){Jk,fd)S d<0&&isfinite(d)){w7+=-d;cp++;}Ku cp?(w7/cp)/0.9:1e-6;}A qc xq;Xk xr=-Z7;Y0 qm(Yd Q V6>B)Z;X f=s.h2(Qp f>xr){xr=f;xq=s;}}Y0 y7(Zw,Xw,Qr){qc ph=s;X T0=pg(s,qu,0),h0=T0,xh=Vb/h0,q7=Zo Zi long it=0;V6>B;it++Q(it&255)Qg Uc t=Zo Qz/T 1e-9,qh-q7);h0=T0*pow(1e-4,q6);xh=Vb/h0;}Jk,0)S d<0&&Ux>=wx(d*xh)Wq!x9(Xr)G xa(Xr S V6<ph.qr)ph=s;}s=Qt(ph);}Zt qb{A Y4 za=1000000;D z7=Zm I ze=0,qs F={},h8 F,zu F;alignas(32)Y9 ef[528]{},eg[528]{},qz[528]{};Zy c2(Yd){Ye<W0 P&w=zu[Y5];w=Xm w+(h8[k]?2:-1),4,20);}x7(s);Ye<W0)qs[Vx=qs[k]+h8[k];ze=qs[N];}Xh qt(I v,We)Q3 T{0,X5-k,k-Xv})Q6 vt(Yd,We Jt=Y5;ef[k]=X5-k;eg[k]=k-Xv;qz[k]=zu[v];h8[k]=qz[k]*qt(v,k)Q6 x7(Yd){Ye<W0)vt(s,k)Vk zi(L Qh V9 ze?qs[V5]-qs[O]:0;}using h1=Xo __attribute__((__vector_size__(16)));Wv w8>D c3(I jx,I to,I sh,I&q5,w8&xs)L{if(jx>to)Yg I i=jx;A L h1 id={0,1,2,3,4,5,6,7};h1 w7{},yu{}Ju c4=[](L Y9*p){h1 v;Vy&v,p,Q1 v)Jd v;}Zi;i<=to;i+=8){h1 x=c4(ef+i)-Xo(sh),y=c4(eg+i)+Xo(sh);h1 d=x>y?x:y;d=d>yu?d:yu;if(i+7>to)d&=id<=Xo(to-i);h1 vb=d>Xo(8)S __builtin_memcmp(&vb,&yu,Q1 vb))W w7+=d*c4(qz+i);}q5+=w7[0]+w7[1]+w7[2]+w7[3]+w7[4]+w7[5]+w7[6]+w7[7]Jd!xs(q5);}Wv w8>I zn(Yb,I kh,w8 xs)L{if(z7)Z 0;L Yf=Xt;if
(X2==2 P j=m.j,d=c+1,z=-kh S!c3(a,b-1,d-b,z,xs)||!c3(j,c,a-j,z,xs)||!c3(b,j-1,d-j-b+a,z,xs))Z za;Z z;Xb X2 P X6[c],u=qt(x,c),v=qt(y,a)S T Uw>8)Z za;Z qz[a]*u+qz[c]*v-h8[a]-h8[c]Vk q5=-kh;if(eg[a]+c-b+1>8||ef[b]+b-a>8)Z za S!c3(a,b-1,c-b+1,q5,xs)||!c3(b,c,a-b,q5,xs))Z za;Z q5 Q6 jb(Yb,I q5 Q z7)Z;Vc c5=ze;ze+=q5;L Yv=O,c=Xt;if(X2==1){vt(s,a);vt(s,c)Wn Yn=a;k<=c;++k)vt(s,k)S ze){Yn=c5?a:0;k<=(c5?c:Uh);++k)qs[Vx=qs[k]+h8[k]S c5&&q5)Yn=c+2;k<=N K2 qs[k]+=q5;}}};Xk eh;A Xl y8=0.253,ej=1.29,w9=1.16;A Xl drop=2.4;Y0 fe(Yd,I u P i=Un,qk=Wf r=1./(Xf)J xg[24],zj=0.002+100.0*Xj;I*kl=yw.data()+24*u;Ur:q9[u]P j=X1,p=Xp(j-1)J ek=sv(Uw*Xj Vi(Uw,lost=sv(p,v)*Xj Vi(p,v)Y dv=V7(v,i+(i<j)),du=V7(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z4[j]Jf[Jg],pm=Yj[j]Jv[Jg];dCv=Ut*pm-V8*om;dCu=om*jg[u]-pm*h9[u]Wn{ll om1=Z4[Jg]Jf[j+1],pm1=Yj[Jg]Jv[j+1],om2=Z4[i]Jf[j],pm2=Yj[i]Jv[j];dCv=om1*V8-pm1*Ut;dCu=h9[u]*pm2-jg[u]*om2 Kh el=zj*R 0.5,0.06*dv)+Xm 0.65*X(dCv)K8)J em=zj*R 0.5,0.06*du)+Xm 0.65*X(dCu)K8)Y mw=((el<=em?2:1)<<16)|v;X my=p<0?0:lost-pc[p]J qy=ek-eh*np[X8-pd*my-(1-pd)*vk[v]*j2-R el,em)-zj*(0.25*abs(i-j)/N)S p>=0)qy-=j3*zj*(y3[p]/16.0)S v==q9[u].Xa())qy+=.35*zj;X z=ek*r,reg=z-(vk[v]+pc[u])*r,di=abs(Jg-j),nt=r*np[X8 J pu=dCu*(r*q2),pv=dCv*(r*q2)J j4=Xm R pu+.1*du,pv+.1*dv),-1.,3.)J jk=.29*R 8.,.2*R du,dv))-.74*Ki.2*du)-.54*Ki.2*dv)J jl=1.9*z+3.02*reg-1.16*T 0.,reg)-1.18*my*r-1.37*Ki nt);jl+=jk-.4*R 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q9[u].Xa());jl-=ej*(p>=0?y3[p]/16.:0.);jl-=w9*(.39*Xm pu,-1.,3.)+.25*Xm pv,-1.,3.)-.24*Xm R pu,pv),-1.,2.)+.71*j4+.51*Xm j4,0.,2.));qy=(1.-y8)*qy*(r*4.9)+y8*jl-drop*(Jg==j)Y k=qk++;Yp k&&xg[J2<qy){xg[k]=xg[J2;kl[k]=kl[J2;--k;}xg[k]=qy;kl[k]=mw;}}Xk kr(Yd Uc w7=Jo;Vn)w7+=abs(X(Ut)*Yj[N]-X(V8)*Z4[N])*q2;Z Xm 0.003*N/(w7+0.1),0.45,4.0);}Xh u2 F[32],ff[25][32];A Zj qa Ws;Y0 fg(I u,C sh P cs=R sh,(C)ko[u]);Z9<32;++i P h=ff[cs][i];u2[u][i]=cs?yw[u*24+h]:u;}}Y0 fh(C sh){Z9<=N;i++)qa[i][N]=qa[N][i]=0;Yn=1;k<=24;++k Uc en=0,g=Jy j=0;Yw=1;i<=k;++i)g+=Vb/i;Z9<k;++i){en+=g/k;g-=Vb/(Jg);Yp j<32&&(j+.5)<32*en)ff[k][j++]=i;}}K Ka){fg(u,sh)Wz)qa[X8=(sr(Uw&Xi+((sr(Uw Xu<<19);}}Xh fi=2,GAP=6,fj=3;Vt eo(J1,Qh){Zp r=Xx Y u=Us Zp(Zj(r))*N)V2 S I(r>>Ke(r Wt Xq)*na)Wt];Yk(r&3)Qg&&jf)u=y4[((r Wt Xq)*jf)Wt]Y id=0,x=Un,e=u2[u][(r>>35)&31]Y v=e Xq;if(Us r>>47)&7)<fi Kj){id=((r>>56)*X3)>>8;v=Vp[id]S v<0||Xp(x+1)==v){id=qj.yz(u,id,(r>>4)&255);v=Vp[id Ql}e=v Vk y=X1 S Wj D q4=x<y;D zd=((e Wt)&&((r>>40)&3))?D(e Xu:D(r>>42&1)Y k4=1+Us(r>>50 Xq)*GAP)>>14)S Us r>>43)&7)<fj)k4=zd?zp[v]:zv[u];{if(zd?(x+I(q4)<X5-8||x+I(q4)>Xv+8):(y-I(q4)<Wa-8||y-I(q4)>Uf+8))W Xb!(e Wt)&&fi>I(r>>47&7)Kj P nu=id;k4=Q8(zd){Yp y+k4<N&&qj.ql[U[y+k4-1]][nu]==U[y+k4])++k4 Wn{Yp x>=k4&&qj.ql[U[x-k4]][nu]==U[x+1-k4])++k4;}}I z=zd?y+k4:x+1-k4;Yv=O=q4?R x+1,Jw,z)):y;I b=V4=q4?(zd?y:x+1):R x,T y+1,z))Y c=q4?T y,Kw,z)):x+1;Xt=c-1;I i=a?J0-1]:N,j=U[b-1],k=Q7-1],ha=J0],h8=U[b],hb=c==N?N:Q7];Zj g=qa[i][h8]+qa[j][hb]+qa[k][ha],h=qa[i][ha]+qa[j][h8]+qa[k][hb];m.p9=I(g&Yr-I(h&Yr;m.ua=I(g Wo-I(h Wo;Vw=(Z4[c]Jf[b])*(Vj)-(Yj[c]Jv[b])*(Vf);Yg}Xh vu F[6],xc F,dt;Xk ep,jt;A Y9 ks Ws;Y1 I pj(Yd,Yv,I c Uj=J0-1],v=Q7-1],X6[c]Jd ks[u][y]+ks[v][x]-ks[u][x]-ks[v][y];}Y0 y9(Yd,I u P a=Un+1,n=0,k[6]S a<N)K z=0;z<ko[u];z Uk b=Yo[yw[24*u+z]Xq]Y d=abs(b-a)S!b||d<2 Xc v=U[b-1],X6[b]Y ha=V7(x,b)+V7(y,a)Y B=V7(u,b-1)+V7(v,a-
1)Y g=pj(s,Ud-I(ep*28000*Kg(d)/N+.16*R 9,R ha,B)))Qp n>=6&&g<=k[5]Xc t=R n,5);Yp t&&k Kk<g)k[t]=k Kk,vu[u][t]=vu[u]Kk,--t;k[t]=g;vu[u][t]=y;n=R 6,n+1);}xc[u]=n;}Vt er(J8,I qp,I y5 Uj=Vm(N),x=Un+1 S!xc[u]||x>=N Uy y=Yo[vu[u][Vm(1+Vm(xc[u]))]]S x>y)K5)S!x||x+1>=y)W Yv=0,b=0,c=0,d=Wf qg=-1e99;Ys<dt;j++){Zp w=Wb Y i=1+Us(w V2*qp)V2 Y k=(w&15)<(C)y5?i:1+Us(w>>8 Xq)*qp)Wt)Y ha=x-(w&16?i:0),hb=y-(w&16?k:0),B=ha+i,h8=hb+k S!ha||ha<0||B>=hb||h8>=N Xc f=w&16?pj(s,ha,hb):pj(s,B,h8);ll qr=(Z4[h8]Jf[B])*(Yj[hb]Jv[ha])-(Yj[h8]Jv[B])*(Z4[hb]Jf[ha])J q=f-qr*jt;if(q>qg)qg=q,a=ha,b=B,c=hb,d=h8,Vw=qr;Xb!a)Kp;m.j=c;V v7=Xy P x=Qj,y=Ky-1],v=Kv,w=Ky]Hf(y,w),t=sr(x,w),z=Hg);};v7(a,c);v7(b,d);Yg}Xk ui[4096];Xh fk,fl;Vt fan(J8,W1 es,X&xz){Zp a=Wb,b=Wb Y u=Us Zp(Zj(a))*N)V2 S I(a>>Ke(a Wt Xq)*na)Wt];Yk!(a&3)&&jf)u=y4[((a Wt Xq)*jf)Wt]Y i=Un+1,e=u2[u][a>>35&31],v=e Xq;if(I(a>>46&7)<fi Kj){v=Vp[(a>>56)*X3>>8 Ql e=v Vk j=X1 S i==j||i-1==j)W D zd=e Wt&&(a>>40&3)?D(e Xu:D(a>>42&1)S zd?V7(v,i-(i>j))>8:V7(u,j-(i<=j))>8 Uy x=i==N?N:Kv,y=!j?N:Ky-1];ll q=Z4[j]Jf[i],p=Yj[j]Jv[i]J r5=q2*qf*p,r6=q2*qf*q;I k4=I(a>>43&7)<fj?(zd?zp[v]:zv[u]):1+Us(a>>50)*fl)>>14)Y mn=i<j?(zd?j+1:0):j+1,mx=i<j?(zd?N:i-1):i-Q8(mn>mx Uy k=zd?R mx,j+k4):T mn,i-k4);Zj l=qa[X8,h=qa[u][x]+qa[y][v];Xl zj=Wp;X th=1/xh,qg=Jy fm=-1;J4<fk;t Uk w=k+(zd?t:-t)S w>mx||w<mn)w=zd?mn+t-1:mx-t+Q8(w<mn||w>mx)Yy I o=w?U[w-1]:N,d=w<N?U[w]:N;Zj ge=l+qa[y][d]+qa[o][x],kh=h+qa[o][d]Y dg=I(ge&Yr-I(kh&Yr,dr=I(ge Wo-I(kh Wo J zy=ui[b&4095]*th;X z=es+dg*zj-dr*2e-6-(Z4[w]Jf Qd*r5+(Yj[w]Jv Qd*r6+zy;if(z>qg){qg=z;xz=zy;fm=w;m.p9=dg;m.ua=dr;Yy}b>>=12;Xb fm<0)W k=fm;O=R{i,j,k});Xt=T{i,j,k})-1;V4=i+j+k-O-Xt-1;Vw=(Z4[k]Jf Qd*p-(Yj[k]Jv Qd*q;Yg}Xh wd,u3;U6 lift(Yc,qb&w,X zy,X7 qd,RNG&r P Yu=V5;D qv=b-a<c-b;if(R b-a,c-b)>4||c-a<3)W Zp et[8]={}Ju&kl=qv?vs:v0;V v7=Yh v Qc*p=&kl[vz*v]H z=0;z<vz;z++)et[z]|=p[z];}Y l=qv?b:a,h=qv?c:b;Yn=qv?a:b;k<(qv?b:c)K2 v7(Y5)Y p F,t F,n=0,f=0;D fn=u3&&Vm(16)<u3;I kc=-1;K d=0;d<h-l;d Uk k=qv?l+d:h-d-1,x=Y5;D fo=et[x>>6]>>(x&63)&1 S!fo&&fn&&k==kc){fo=Wr v7(x)Qb fo Q n>=wd)W t[n++]=x;if(fn&&((qv?zp[x]:zv[x])>1))kc=k+(qv?1:-1)Wn p[a+f++]=x;Xb!n||!f)W if(qv){Jp(Qu+a,Qu+b,p+a+f);Jp(t,t+n,p+c-n)Wn{Q2(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Jp(Qu+b,Qu+c,p+a+n)Vk dg=0,de=0,zn=-w.zi(m),u=Xp(a-1),v=u;ll po=Z4[a],dc=0;Yw=a;i<=c;i Uk x=i==c?Xp(c):p[i],y=Xp(i);Zj j=sr(u,x),k=sr(v,y);dg+=I(j&Xi-I(k&Xi;de+=I(j Xu-I(k Xu;u=x;v=y;if(i==c)Yy I d=V7(x,i)S d>8)W zn+=d*w.zu[x];dc+=(po-Z4[Yo[x]])*jg[x];po+=h9[x]Qb V6+dc>B||dg*Vr-de*2e-6-qf*dc*q2+zy<=qd*zn)W Jp(p+a,p+c,Qu+a);s.xn(a,c-1);V6+=dc;s.Gi+=dg;s.Ei+=de;s.k8();w.jb(s,m,zn);Yg}Xk uj[65536],nw,uk;Xh eu,ny;U6 fp(J8,W1 qd,X&xz P a=(jf&&Vm(4)Qg)?(Yo[y4[Vm(jf)]]+1)%N:Vm(N)Y jc=Kw-a,Vm(16)<ny?zp[J0]]:1+Vm(eu))Y b=a+jc,X6[b-1],dl=0,dm=N-jc;Yw=a;i<b;i++Uj=Kv;dl=T dl,Wa-i+a);dm=R dm,Uf-i+a)H v:zs[u]Uo X1<a)dl=T dl,X1+1)Qk Uo X1>=b)dm=R dm,X1-jc)Qb dl>dm Uy l=Xp(a-1),h=Xp(b)Ju qy=Xy){Zj z=sr(i,j)Jd I(z&Xi*Wp-I(z Xu*2.e-6;}J j2=Qw*(Vj),nz=Qw*(Vf)J c0=qy(l,x)+qy(y,h)-qy(l,h)-j2*Z4[a]+nz*Yj[a];C zq=Wb Xq;X h0=nw/xh,ss=Jy qx=-1;X qg=c0+h0*uk*uj[Wb Xq]-R 2.e-3,qd*8);Yn=dl;k<=dm+jc;k++Q(k>=a&&k<=b)||(k<a?k:k-jc)<dl||(k<a?k:k-jc)>dm Xc i=Xp(k-1),j=Xp(k)J z=qy(i,x)+qy(y,j)-qy(i,j)-j2*Z4[k]+nz*Yj[k]J nx=uj[(zq+k)Xq]*h0;if(z+nx>qg)qg=z+nx,qx=k,ss=nx;Xb qx<0)W O=R a,qx);Xt=T b,qx)-1;V4=qx<a?a:b
;x8(Xr;xz=T 0.,ss);Yg}Xh c6,fr F[12],nr F;Y0 zz(){Xg P n=Wf jh[12]H Zx{if(qz[X8<-1e6 Vd x=qz[X8-j2*pc[u]Y t=R 11,n)S n==12&&x<=jh[11])G Yp t&&x>jh Kk)jh[t]=jh Kk,fr[v][t]=fr[v]Kk,t--;jh[t]=x;fr[v][t]=u;n=R 12,n+1);}nr[v]=n;}}Xh u4;Xk u5,vc,we;Xk mz,ft,fu,zx;A array<ll,3>ma[24];Xh zg;Xh dw,kt;Xk dx;Xh fv Ws;Xh n5,fx;Y1 Zy dy(Uu,L Qh,I q5 Q w.z7){xa(Xr;Z Vk*p=Ha+y,Kc+y,p,Yx*x);Vy p,t,Yx*y)Vk c5=w.ze;w.ze+=q5;I q7=c5?Kz[O]:0;ll o=Z4[O],r=Yj[O];Yn=O;k<=Xt;k Uk v=Y5;V&z=t1[v];X1=k;Z4[Vx=o+=z.o;Yj[Vx=r+=z.p;I l=w.ef[k]=z.e-k,h=w.eg[k]=k-z.l,b=w.qz[k]=w.zu[v];w.h8[k]=b*Jw,T l,h));Kz[Vx=q7+=w.h8[k]Qb w.ze Q!c5)fill(Kz+1,Kz+O+1,0)S!c5)fill(Kz+Xt+2,Kz+N+1,q7);Yk q5)Yn=Xt+2;k<=N K2 Kz[k]+=q5;}Uq}Zt ul{I z2 F[16],k9=0;D jj=Zm Zy jd(){U7 Vg(z2[u],16,-1)H Zx J4<X3;t Uk v=Vp[t]S v>=0)z2[v][t]=u;}}Zt c7{I i,j,k;}Y ew(Yd,I g,c7*vq,I n6 Q!jj||X3<4)Z 0;Vc u=Jb,v=U[g]Y m=0,l=0,r=0,kh[4],yo[4],t=k9;V c8=Xy,We Q i<j?(k<i||k>j):(k>j&&k<i))vq[m++]={i,j,k};}S++k9>=X3)k9=0;V v7=Xy,I t P a=Qj,b=Ky]Y h=i-1,k=j+1;h=Jw,i-zv[a]),k=Kw,j+zp[b]);c8(i,j,k);c8(i,j,h);};Y4 dz=2;K z=0;z<X3;z++){t=(t+1==X3?0:t+1)Y a=z2[v][t],b=Vp[t]S a==u||b==v Xc i=a==-1?-1:Yo[a]+1,j=b==-1?-1:Yo[b]S i==-1&&j==-1)G D p=l<dz&&a!=-1&&i!=g+1,q=r<dz&&b!=-1&&j+1!=g;K x=0;x<l;x++Uo kh[x]==a)p=Zm K x=0;x<r;x++Uo yo[x]==b)q=Zm if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)c8(g,j,i)S p){kh[l++]=a;v7(i,g,t)Qb q){yo[r++]=b;v7(g,j,t)Qb l>=dz&&r>=dz)Yy}Z m;}}xd;Zt Tide{I at=2048,ex[32768]Y jd(ll c,ll g,ll e)L{Zp t=c*Jc+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}D fy(Yb,X ku V9 at-ex[jd(V6+Vw,s.Gi+m.p9,s.Ei+m.ua)]<=32 Q6 kd(Yd){ex[jd(V6,s.Gi,s.Ei)]=++at;}}u6;Xh n7[24][3],um[24][3];Zt Relief{X q8=0,fz=0,z6,jm,vl,ka=0;float z3 Ws;Zy x7(){q8=0 Q6 jb(Yd,X q6){z6=Vr;jm=Xf J x5 F;V f2=Yh u,I v){C e=qa[X8;Z pc[u]+vk[v]-(e&Yr*z6+(e Xs;};Ye<Uh K2 x5[k]=f2(Y5,U[Vx)Y x=Uh-T 1,N/32);Vz(x5,x5+x,x5+Uh)J h=x5[x]+.035*jm S!ka)ka=h;Yl ka+=.22*(h-ka);fz=T.03*jm,ka);q8=.855;q8*=Xm.958-q6,0.,.16)*6.25;vl=.70*jm;U7 Xg)z3[X8=float(q8*Xm f2(Uw-fz,0.,vl));}Z3 X m0(I x,I y,I z,I ha,I B,I hb V9 z3[x][B]+z3[y][hb]+z3[z][ha]-z3[x][ha]-z3[y][B]-z3[z][hb];}Z3 X v7(Yb)L{if(!q8||X2)Z 0.;Yf=Xt;Z m0(a?J0-1]:N,U[b-1],Q7],J0],U[b],c+1<N?Q7+1]:N);}}zm;Zt n8{Zt Way{Xo a,b;I d3;Jz Ring{Way tk[2];};Ring mem Ws;Zt m1{Xo i,j,x,y;};m1 kd(Yb,I g P l=O,c=V4,h=V5;I zi=g==l?h:g==c?l:c,un=g==l?c:g==c?h:l;Yv=Jb,b=U[g],x=Xp(zi-1),y=Xp(un)Jd{(Xo)a,(Xo)b,(Xo)x,(Xo)y}Q6 f3(m1 u Q xx)Vl(u.i,u.j),Vl(u.x,u.y)Ju&h=mem[u.i][u.j]Y n=2;We=0;Yp k<n-1&&(h.tk[k].a!=u.x||h.tk[k].b!=u.y))k++Zi;k;k--)h.tk[k]=h.tk[J2;h.tk[0]={u.x,u.y,u6.at}Vk d4(Yd,I g,ul::c7*n6,I tc P a=Jb,b=U[g]Ju&h=xx?mem[b][a]:mem[a][b]Y n=2;Ur=0;v<n;v++Qc q=h.tk[v]S!q.d3)Yy I x=q.a,y=q.b;if(xx)K5)Y i=x<0?0:Yo[x]+1,j=y<0?N:Yo[y]S i==g||j==g)G V v7=Yh p,I q,We Q p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;if(k==q||k==p)Z;n6[tc++]={p,q,k};}S j<N)v7(g,j,i);Yk i>0)v7(i,g,j);Ku tc;}}pk;Zt Memo{Zt Cell{C xg;I d3;float mb;}ey[65536];C tp(Yb){C x=U[O]*509+U[V4],y=U[Xt]*509+U[V4-1];C z=(Xp(O-1)+1)*509+Xp(V5)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}ez;U6 vv;A Y4 e0=5;U6 ju(Uu,L Qh,X mb,X7 qd,I xe Q xe==zg)vv=Zm C jd=ez.tp(Xr;V&f4=ez.ey[jd Wt];float c9=mb;if(X2!=3&&f4.d3&&f4.xg==jd&&u6.at-f4.d3<4800&&mb<=f4.mb+.024*zx Uy kh=w.zi(m)S X2!=3)ma[
xe]={V6,s.Gi,s.Ei}Ju no=[]Vu{W}Y v=Q5(X2!=3){v=K6,m,kh,no)S v==w.za)W dy(s,w,m,v);mb-=v*qd Vk tq[3]={O,O+V5-V4,V5}S X2==3)tq[0]=m.j,tq[1]=tq[2]=-1;I g=-1;X tr=1e5;V m2=Yh k Q k<=0||k>=N)Z;I x=U[J2,y=Y5;Zj e=U1 J z=(e&Yr*Vr-.002*((e Wo*.001)-pc[x]-vk[y]S z<tr)g=k,tr=z;}H t=0;t<3;t Uk k=tq[t];m2(k);n7[xe][t]=Xp(k-1);um[xe][t]=Xp(k);}Yn=xe+1;k<=zg K2 Ys<3;j Uk x=n7[k][j]S x>=0&&Xp(Yo[x]+1)==um[k][j])m2(Yo[x]+1)Qb g>0 Uj=Jb,v=U[g]Y vl=R ko[u],fx)Y n=R c6,nr[v])J qg=xe?-vc:0.,mc=Wf pl=xe?-vc-ft*zx:0.;X m3=xe?fu*zx:0.;qw wf,pn;I e1=N,e2=N;L D u7=xe&&!vv;X Y8=qg,vd=0.;I kv=vl+n;I ga=kv?n5:Jy z0=0,jc=1;I a0=Jb,b0=U[g];Zj kh=qa[a0][b0];ul::c7 xo[64]Y tc=xd.ew(s,g,xo,e0);tc=pk.d4(s,g,xo,tc)H t=-tc;t<ga;t+=t<0?1:2 P z=vl==n?(z0>>1)+((z0&1)?vl:0):z0;I i=g,j=g;if(z<vl)j=Yo[yw[u*24+z]Xq];Yl i=Yo[fr[v][z-vl]]+1;I k4=jc S++z0==kv)z0=0,++jc;if(t<0)i=xo[~t].i,j=xo[~t].j,z0=0,jc=Q8(i==j||i==j+1)G Yv=R i,j),b=T i,j)Y xi=i==g?a0:Qj,yi=i==g?b0:i==N?N:Kv,xj=j==g?a0:j?Ky-1]:N,yj=j==g?b0:Ky];Zj one=qa[xi][yj],two=kh+(i==g?qa[xj][yj]:qa[xi][yi]);ll po=Z4[i],pp=Yj[i],O2=Z4[j]-po,P2=Yj[j]-pp;I k0=i>j?T a+1,b-k4):Jw,a-k4),k1=i>j?R b-1,a+k4):Kw,b+k4)H zd=0;zd<(t<0?1:2);zd Uk k=t<0?xo[~t].k:zd?k1:k0;if(k==a||k==b)G qw h;I h3=h.a=R a,k),h8=T b,k),hb=h.b=a+b+k-h3-h8;h.c=h8-Q8(h3==O&&h8-1==Xt&&hb==tq[1]Wq!w.z7&&(w.eg[h3]+h8-hb>8||w.ef[hb]+hb-h3>8)Xc xk=k?U[J2:N,yk=k<N?Y5:N;Zj ha=one+qa[xj][yk]+qa[xk][yi],r4=two+qa[xk][yk];h.p9=I(ha&Yr-I(r4&Yr;h.ua=I(ha Wo-I(r4 Wo;h.dC=(Z4[k]-po)*P2-(Yj[k]-pp)*O2;X yp=mb+h.p9*Vr-.000002*h.ua-h.dC*Qw;I d=w.zi(h)J uo=Q5(zm.q8 Q yp+qd*d+.72*zx<=pl)G yp+=uo=zm.m0(xi,xj,xk,yi,yj,yk)Qb yp+qd*d<=pl Xc p=K6,h,d,Yh z)Q3 yp<=qd*z+pl;}Qp p==w.za||yp<=qd*p+pl Vd vm=mb+ja(s,h,1,qf)+uo;X ku=vm-qd*p;if(ku<=pl)G array<ll,3>xg{V6+h.dC,s.Gi+h.p9,s.Ei+h.ua}Y ix=xe;Yp ix<=zg&&ma[ix]!=xg)ix++S ix<=zg Wq ku>0 Q u6.fy(s,h,ku)||!qn(s,h))G pk.f3(pk.kd(s,h,g));dy(s,w,h,p);Yg}{V ts=Yh x,I y Q x==N||y==N)Z 0.;X q=Wd;Zj e=U1;Z q-(e&Yr*Vr+.002*((e Wo*.001);}J wa=ts(xi,yj),wb=ts(xj,yk),wc=ts(xk,yi)J n6=T{Qm J md=mz*n6;{X med=wa+wb+wc-n6-R{Qm J zs=0.;X gb=Qw*h.dC;{if(zm.q8){wa-=zm.z3[xi][yj];wb-=zm.z3[xj][yk];wc-=zm.z3[xk][yi]Kh ke=T{Qm;{X gc=wa+wb+wc-ke-R{Qm;zs=.118*n6+.043*med+.344*ke-.175*gc-.009*gb+.019*uo;}}md+=1.*(zs+.078*zx-md);}ku+=R m3,md)S ku<=(u7?Y8:qg)Xc x=U[h3],y=U[h8-1]S dw-fv[x][y]<kt)ku-=.18*zx;if(ku<=(u7?Y8:qg)||!qn(s,h)Wq ku>qg Q u7)pn=wf,Y8=qg,vd=mc;qg=ku;wf=h;mc=vm;e1=x;e2=y;}Yk h.a!=wf.a||h.b!=wf.b||h.c!=wf.c){pn=h;Y8=ku;vd=vm;}pl=T pl,(u7?Y8:qg)-m3);}}Xb wf.b){n8::m1 tk=pk.kd(s,wf,g)S ju(s,w,wf,mc,Kr;Yg}fv[e1][e2]=dw;if(pn.b&&!vv){vv=Wr n8::m1 tk=pk.kd(s,pn,g)S ju(s,w,pn,vd,Kr;Yg}}}Xb X2==3)W qw d5;d5.a=O;d5.c=Xt;d5.b=tq[1];d5.dC=-Vw;d5.p9=-m.p9;d5.ua=-m.ua;dy(s,w,d5,-v);f4={jd,u6.at,c9};W}Zt Ferry{A Y4 pr=16;D j4(Uu,L Qh,X zy,X7 nt){D jy=V4-O>V5-V4;Yv=jy?Uh-Xt:O,e=jy?N-O:V5,b=jy?N-V4:V4;if(b-a>5||e==N||b>=e)W V at=Yh i)Q3 i<0||i>=N?N:U[jy?Uh-i:i];}Ju qx=Yh u)Q3 jy?Uh-Un:Un;}Ju&ql=jy?zs:xw;V&o=jy?jg:h9;V&p=jy?h9:jg;I c=e,d=b;Yw=a;i<b;Kf=qx(v)S j>=b&&j<e)c=R c,j),d=T d,j+1)Qb c>=d||d-c>(pr&1?5:2)Uy top=Kw,e+(pr&2?70:24))H i=c;i<d;Kf=qx(v)S j>=d)top=R top,j)Qb top<=e Uy vp F,t=a,f=d-c;V ve=Xy){for(;i<j;i++)vp[t++]=at(i);};ve(b,c);ve(d,e);ve(Ud;ve(c,d);qw z,z4;I ps=0,f5=Wf uo=0;V vr=Yh x,I y,I Ks Q jy)K5);C g=U1;z.p9+=I(g&Yr*Ks;z.ua+=I(g Wo*Ks;if(zm.q8)
uo+=Ks*zm.z3[x][y];}Ju z8=Yh x,We,I Ks Q w.z7)Z;I v=w.qt(x,jy?Uh-k:k);ps+=Ks*w.zu[x]*v;f5+=Ks*(v>8);};ll pa=0,pb=0,of=0,pf=Jy u=at(a-1),v=u;Yw=a;i<=e;i Uk x=i==e?at(e):vp[i],y=at(i);vr(u,x,J3(v,y,-1);u=x;v=y;if(i==e)Yy z.dC+=pa*p[x]-pb*p[y];pa+=o[x];pb+=o[y];z8(x,i,1);z8(y,i,-1)S i>=e-f)of+=o[x],pf+=p[x]Vk q4=at(c),qv=at(d-1),tt=0,f6=0;u=at(b-1)J qg=pr&4?0.:-(pr&8?.55:.19)*zx;K j=e;j<top;j Uk x=at(j),h=at(j+J3(u,q4,-J3(qv,x,-J3(x,h,-J3(u,x,J3(x,q4,J3(qv,h,1);z.dC+=o[x]*pf-p[x]*of;z8(x,j,-1);z8(x,j-f,1)H i=c;i<d;i Uk q=at(i);z8(q,j-f+i-c,-1);z8(q,j-f+i-c+1,1);}u=x;if(f5||V6+z.dC>B Vd qy=ja(s,z,1,qf)+zy+uo-nt*ps;if(qy<=qg||u6.fy(s,z,qy))G qg=qy;tt=j+1;z4=z;f6=ps;Xb!tt)W qc kh=s;t=e-f;ve(e,tt);ve(c,d)H i=a;i<tt;i++)U[jy?Uh-i:i]=vp[i]Y l=jy?N-tt:a,r=jy?Uh-a:tt-1;z4.a=l;z4.b=l+1;z4.c=r;z4.zt=3;s.xn(l,r);V6+=z4.dC;s.Gi+=z4.p9;s.Ei+=z4.ua;s.k8();w.jb(s,z4,f6)S qg<=0 P tx=Wf ts=-1.e10;Yn=T 1,l);k<=R Uh,r+1);k Uk x=U[J2,y=Y5 S kh.qx[x]+1==kh.qx[y])G C q=U1 J z=Wd-(q&Yr*Vr+(q Xs;if(z>ts)ts=z,tx=k;}zg=u4;ma[zg]={kh.qr,kh.Gi,kh.Ei};z4.j=tx S!tx||!ju(s,w,z4,qg,qf,nt,zg)){s=move(kh);w.jb(s,z4,-f6);W}}u6.kd(s)Qe}up;Zt f7{I v8=0,n F,zb F;Zy jb(Yd){++v8 Ue Uj=Y5,v=Xp(k+1)S n[u]&&zb[u]==v)n[u]++;Yl n[u]=1,zb[u]=v;}}X q8 Yt V9 n[a]&&zb[a]==b?Ki X(n[a])/T v8,1)):0.;}}xp;Zt m4{using tz=Zp;A Y4 M=3841,r9=8192,h4=12288,r8=4096;Zt Arc{Xo v,kc;Jz n9{I f8,ql;X e3;Jz Set{tz xg;I f9;ll xt;tz sig;Jz Map{Set je[M+1]Y qk=Jy kl[r9]={};Y9 V0[4][r8],ql[4][M+1];Zy x7(){qk=0;memset(kl,0,Q1(kl));memset(V0,0,Q1 V0)Vk k9(tz x){C g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yp kl[g]&&je[kl[g]].xg!=x)g=(g+1)&(r9-1)Jd g Vk v7(tz x,tz sig=0 P&i=kl[k9(x)]S!i){i=++qk;je[i]={x,-1,0,sig}H b=0;b<4;b++Qc&w=V0[b][(sig>>(b*12))&(r8-1)];ql[b][i]=w;w=i;}Ku i;}}bc[2];n9 e4[2][h4];Arc bd F[h4];Y9 p[M]F;tz xg[512],j8[M],tag F,vn[M]Y n=Jy Jq=3840;X q7=0.283,ql=q7;m4(){RNG r(93979)H z=0;z<512;z++){xg[z]=(Wb&~511ull)|z;if(z<505)tag[z]=Wb&~(tz(r8-1)<<((z&3)*12));}}Zy cz(Yd,X q6 Q q6<ql||n>=Jq||n>=M-1)Z;V1(Uz,N,p[n++]);ql+=(.985-q7)/Jq Q6 m5(Zw,X vb,I xu=0,X qf=1.){V1(Uz,N,p[n])Y r=n+1-xu;Vg(j8,r,0);Vg(vn,r,0);Map*x=bc,*y=bc+1;n9*u=e4[0],*v=e4[1];x->x7();x->je[x->v7(0)].f9=0;u[0]={N,-1,0}J z6=Wp;X qg=Vs;I end=-1,d6=-1;X xz=0;V w=Qx){Zj h=qa[a][b]Jd(h&Yr*z6-(h Xs;}Y by[M]Ue Hb y->x7()H j=0;j<r;j Uk v=p[j+xu][k];j8[j]^=xg[v];vn[j]^=tag[v];by[j]=y->v7(j8[j],vn[j])Vk q=Jy nu=Y5,j3=k?U[J2:N;xz+=w(j3,nu)Jf[k]*jg[nu]*q2*qf;K h=1;h<=x->qk;h++){Set&jx=x->je[h]S jx.f9<0)G W4<4;b++)K t=y->V0[b][(jx.sig>>(12*b))&(r8-1)];t;t=y->ql[b][t]){tz q5=jx.xg^y->je[t].xg;I z=q5&511 S(z&3)!=b||z>=N||q5!=xg[z]||lo[z]>k||hi[z]<k Vd vm=-1e30;I arg=0;Yw=jx.f9;i>=0;i=u[i].ql Uc f=u[i].e3+w(u[i].f8,z)S f>vm)vm=f,arg=i;}vm-=jx.xt*jg[z]*q2*qf;Set&to=y->je[t];to.xt=jx.xt+h9[z]S q>=h4)G bd[k][q]={(Xo)z,(Xo)arg};v[q]={z,to.f9,vm};to.f9=q;if(t==by[r-1]P zb=k+1<N?U[Vx:N;X f=vm-xz+w(z,zb)-w(nu,zb)S f>qg)qg=f,end=k,d6=q;}++q;}Xb!q)Yy Vl(Uw;K5)Qb end<0)Z;V u8=U;Yn=end;k>=0;k--Qc a=bd[k][d6];d6=a.kc;u8[k]=a.v;Xb q0(u8)&&wy(u8)>s.h2()+Vs Q zw(u8)<=B)s.x7(u8),Va Yk qf<2.5&&Zo<vb)m5(s,vb,xu,qf==1.?1.5:2.5);}}};A m4 wg;Zt Flow{Y9 kc F={},j4 F={}Y m6=Wf wh=1.;Zy u9(Yd,X zk P dif=0,e5=0 Ue Uj=Y5,v=k==Uh?N:U[Vx;dif+=v!=kc[u];e5+=R 12,abs(j4[u]-k));j4[u]=k;kc[u]=v;Xb++m6==1)Z;X z=dif+.03*N;X be=Xm e5/(9.*z)-(1.23-.46*zk),-.55,.55);wh=exp(0.5625*be);}}ux;Zt bf{I me=1,gd=12,e6=5;I
e7=2048,y5=5;X bg=.35,q7=.28;Zt bh{ll qr;X xg;I tx,ku,f2,q5;Jz List{bh a[16]Y n,vr;Zy put(bh q P j=n++;Yp j&&a[j-1].xg<q.xg)a[j]=a[j-1],--j;a[j]=q;}Jz d7{qw m;I mid=0,q5=Wf qy=0,xg=0;};Xk gf(X amp,C y2,I u,Ua amp*uj[((y2^C(u*509+v))*0x9e3779b9u)Wt];}D gg(Yd,L qb&w,I h,X7 qd,X zy,X d8,C y2,d7&u8){List q4[41],qv[41]Y m7[2]={};Xl z6=Wp;L D ca=k5+s.h7>=1.;Vc f=U[h-1],t=U[h];C ka=qa[f][t]H zd=0;zd<2;zd Uk n=zd?N-h:h;V gh=zd?qv:q4;K j5=0;j5<=R n-1,gd);j5 Uk i=zd?h+j5:h-j5;I u=zd?Kv:Qj S V7(u,h-1+zd)>8||(!j5&&me==2))G V&q=gh[m7[zd]];q.n=0;q.vr=u S!j5)q.put({0,0,h,0,0,0});Yl K jc=1;jc<=R n-j5,e6);jc Uk c=zd?i+jc:i-jc;qw m;O=zd?h:c;V4=i;Xt=(zd?c:h)-1 S!qn(Xr)Yy I q5=K6,m,w.zi(m),[]Vu{W}Qp q5==w.za Xc p=c?Q7-1]:N,d=c<N?Q7]:N;C kh=qa[p][d]+qa[Qj][Kv];C jl=zd?qa[p][t]+qa[Qj][d]:qa[p][Kv]+qa[f][d]Y g=I(jl&Yr-I(kh&Yr,r=I(jl Wo-I(kh Wo;ll cb=(Z4[V5]Jf Qd*(Yj[i]Jv[O])-(Yj[V5]Jv Qd*(Z4[i]Jf[O]);q.put({cb,g*z6-r*.000002-cb*Qw-q5*qd,c,g,r,q5})Qb q.n)++m7[zd];}}Qs<m7[0];a++)W4<m7[1];b++Qc&x=q4[a]Ju&y=qv[b]Y u=x.vr,v=y.vr S(u==f&&v==t)||(me==3&&u!=f&&v!=t))G C e=qa[X8 Y g=I(e&Yr-I(ka&Yr,r=I(e Wo-I(ka Wo J vf=g*z6-r*.000002+zy;X wi=gf(d8,y2,Uw J pt=Qf;Z9<x.n;i++Qc&l=x.a[i]S ca&&l.xg+y.a[0].xg<pt)Yy Ys<y.n;j++Qc&z=y.a[j]S ca&&l.xg+z.xg<pt)Yy qw m;O=l.tx;Xt=z.tx-1;V4=Un+1;m.j=X1;m.p9=g+l.ku+z.ku;m.ua=r+l.f2+z.f2;Vw=l.qr+z.qr;I q5=l.q5+z.q5;X d=W3,1,qf)-qd*q5;if(d+zy<=0 Vd ze=d+zy+wi;if(ze>u8.xg)u8={m,h,q5,d,ze},pt=Qf;}}Ku u8.mid!=0;}Y0 m8(Uu,L d7&u8 Qc&m=u8.m;I h=u8.mid;V b=Qu S V4<h)rotate(b+O,b+V4,b+h)S m.j>h)rotate(b+h,b+m.j,b+V5);Ji Uq w.jb(s,m,u8.q5);}D e8(Uu,RNG&r,W1 qd P h=1+Vm(Uh)S jf&&Vm(8)<y5)h=R Uh,Yo[y4[Vm(jf)]]+1);d7 a;C y2=Wb S!gg(s,w,h,U9,ui[y2&4095]/xh,bg/xh,y2,a))W m8(s,w,a)Qe};Y0 j6(Yd){Qs<N;++a){mv[a]=-1e9;K c:q9[a])mv[a]=T mv[a],sv(a,c)*Xj Vi(a,c)-pd*vk[c]);}}Y0 gi(Uu,C qe){xx=!xx;Vl(h9,jg);Vl(zs,xw);Vl(v0,vs);Q2(yr.Z2,yr.Ui);Xn P l=lo[i];lo[i]=Uh-hi[i];hi[i]=Uh-l;t1[i]={I(h9 Qd,Qi};Vl(pc[i],vk Qd;xc[i]=0;Ys<i;j++){Vl(SR[i*N+j],SR[j*N+i]);Vl(ks[Ub,ks[j]Qd;Vl(np[Ub,np[j]Qd;Vl(qz[Ub,qz[j]Qd;Vl(fv[Ub,fv[j]Qd;}}J4<X3;t Uk a F;Vg(a,N,-1)H Zx{I v=Vp[t]S v>=0)a[v]=u;}U7 Vp[t]=a[u];}qj.uh()Ju jy=[&](qc&x){Q2(x.p.Z2,x.p.Ui);x.xn(0,Uh);};Vl(zp,zv)S xp.v8){f7 fa{};fa.v8=xp.v8;Vg(fa.zb,N,-1)Wg a Uk b=xp.zb[a]S b>=0)fa.zb[b]=a,fa.n[b]=xp.n[a];}xp=fa;Xb ux.m6 P kh F;Vg(kh,N,N)Wg a++){kh[ux.kc[a]]=a;ux.j4[a]=Uh-ux.j4[a];}V1(kh,N,ux.kc);}jy(s);jy(xq);w.x7(s)Ue)Kz[Vx=Kz[k]+w.h8[k];Z9<K0;i++)Q2(wg.p[i],wg.p[i]+N)Y cc F,cd F;U7{Yv=Wa,b=Uf H v:zs[u])a=T a,X1+1)Qk)b=R b,X1-1);cc[u]=a;cd[u]=b;}Xl m0=.47,dis=.65,qr=.72;U7 Xg)if(qz[X8>-100. P i=Un,j=X1;V z8=Yh a,We,I d P qx=k-(d<k)J ps=X((Z4[k]Jf[d])*jg[a]-(Yj[k]Jv[d])*h9[a])*q2;I k4=Jw,T cc[a]-qx,qx-cd[a]))Jd qr*Xm ps,-.4*zx,2.*zx)+dis*zx*Ki.24*k4);}J nt=R z8(u,j,i),z8(v,Jg,j));qz[X8=sv(Uw*Xj-Q9(Uw-.075*np[X8-m0*(nt+zx*.55*abs(i-j)/N);}kq(Hh);j6(s);pe(s);}A Y4 uq=32,m9=5;A constexpr X tu=.29,bj=1.3;U6 arch(Uu,RNG&r,W1 qd Uj=Vm(N)S jf&&Vm(3)Qg)u=y4[Vm(jf)]Y v=u2[u][Vm(32)]Xq;if(Vm(3)Qg&&nr[u]){v=u;u=fr[v][Vm(R nr[v],5))]Vk b=Un+1,c=X1 S b+2>c Uy l=R b,1+Vm(m9)),q=Kw-c,1+Vm(m9)Qp Vm(2))l=zv[u]S Vm(2))q=zp[v]Y a=b-l,d=c+q;if(a<0||d>N Uy dl=T{b+1,Wa-4,X5-5}),dm=R{c-1,Uf+6,Xv+5}Qp dm<dl)W ll h3=Vf,r3=Z4[d]Jf[c],r5=Vj,r6=Yj[d]Jv[c]Y X6[d-1],i=a?J0-1]:N,j=d==N?N:U[d],f=U[b],t=Q7-1];C v7=qa[i][f]+qa[t][j]+qa[X8;C
sub=qa[i][x]+qa[u][f]+qa[t][v]+qa[y][j]J vp=bj/xh;X qg=0;bf::d7 u8;K h=dl;h<=dm;h Uk k=U[h-1],z=U[h];C ha=v7+qa[k][x]+qa[y][z],B0=sub+qa[k][z];qw m;Ja=b;m.j=c;Xt=d-1;m.p9=I(ha&Yr-I(B0&Yr;m.ua=I(ha Wo-I(B0 Wo;Vw=(Z4[h]Jf[b])*r5-(Yj[h]Jv[b])*h3+(Yj[c]Jv[h])*r3-(Z4[c]Jf[h])*r6;X vd=ui[Wb&4095]*vp;X gj=m.p9*Wp-m.ua*2.e-6-Vw*Qw+vd;if(gj+qd*w.zi(m)<=qg)G qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;V no=[]Vu{W}Y q4=K6,p,w.zi(p),no)S q4==w.za Xc qv=K6,p2,w.zi(p2),no)S qv==w.za Vd q5=W3,1,qf)+vd-qd*(q4+qv)S q5<=qg||!qn(s,p)||!qn(s,p2))G qg=q5;u8={m,h,q4+qv,q5,q5}Qb!u8.mid)W bf::m8(s,w,u8)Qe Zt Drift{Xo lag[32]F;I at=Wf bk=-1;X u9(Yd,I n,X d9,I ki,X pw,X j2 P ur=0,jd=at++%n;Xn Uj=Kv,v=Xp(Jg);ur+=lag[jd][u]!=v;lag[jd][u]=v;Xb at<=n)Z 1.;X us=(ur+.05*N)/(ki+.05*N)J nu=(N*(1.-exp(-pw*8192*n*.46/N))+.05*N)/(d9+.05*N)J rel=Xm us/nu,.35,2.5)S bk<0)bk=rel;bk+=.17*(rel-bk)Jd pow(bk,j2);}}bl;Zt Purse{X c F,p F,e9 F,bb F;Zy jl(){V1(pc,N,e9);V1(vk,N,bb);V1(pc,N,c);V1(vk,N,p)Q6 bm(){V1(e9,N,pc);V1(bb,N,vk)Q6 gk(Yd Uc u1=.05;X y8=.92;X ra=.1;Yw=1;i<N;i++Uj=Qj,v=Kv;C q=qa[X8 J gl=(q&Yr*Vr-(q Xs;X err=gl-c[u]-p[v]J d=u1*Xm err,-zx,zx)J r=.5;c[u]+=r*d+ra*u1*(e9[u]-c[u]);p[v]+=(1.-r)*d+ra*u1*(bb[v]-p[v])Kh y=0;Xn){pc[i]=e9[i]+y8*(c[i]-e9 Qd+y*.5;vk[i]=bb[i]+y8*(p[i]-bb Qd+y*.5;}}}py;Zt Filter{X pz=-0.9926;D mf(Yb,X gj,X zy,X q6,W1 wj,D f6,L qb&w,X qd Q gj+zy<wj-1.78*zx)W V x5=Xy Q i<0||j==N)Z 0.;I x=Kv,y=Ky];C q=U1;Z(Wd-(q&Yr*Vr+(q Xs)/zx;};Yf=V5;X d0=x5(a-1,b),d1=x5(b-1,c),d2=x5(c-1,a)J h=T{d0,d1,d2}),g=d0+d1+d2-h-R{d0,d1,d2})J q=(gj+zy)/zx;X xg=(0.37025)*(1.)+(0.1487)*(q6)+(1.2146)*(1./(xh*zx))+(0.09235)*(Ki zy/zx))+(0.4611)*(R 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xm Vw*Qw/zx,-1.,1.))+(-0.46725)*Kg(q6>=u5))J p0=x5(a-1,a),p1=x5(b-1,b),p2=x5(c-1,c);xg+=(1.4348)*(T{p0,p1,p2}));xg-=(0.273175)+.9926;{X wk=h;if(zm.q8 Qc back=Xy)Q3 i<0||j>=N?0.:zm.z3[Kv][Ky]]/zx;};wk=T{d0-U8 a-1,b),d1-U8 b-1,c),d2-U8 c-1,a)})Kh tip=zm.v7(Xr/zx;X ks=q-.55*wj/zx-.41*h-.215*g+.295*T{p0,p1,p2})+1.255*wk+.14*Vw*Qw/zx+.28*tip+.131*(c-a<=4)+.071*(b-a==1||c-b==1)-.09*(dw-fv[J0]][Q7-1]]<kt);xg+=.33*(ks-.95-xg);}D bn=xg>=pz;pz=Xm pz+.0022*(bn-(.72*(.45+q6))*f6),-6.,2.)Jd bn;}}nd;Y0 gm(Zw,Xw,Qr,X bg=Vb,X mu0=Jo Q bg>.5&&N>=50)kb(U2);py.jl();zm.x7()J p3=.12;Xl rb=0.11,bo=1,bp=0.982,CH=0.059,fade=.058;Vc me=1,qp=4,y5=6;Xl gn=1.82,tv=.35,pEnd=0.747;dt=2;ep=.6;X qq=1./v6;jt=29000/(qq*100+.002);Vo){xc[i]=0;Ys<N;++j)ks[Ub=I(jt*(qq*sv(i,j)-Q9(i,j)));}jt*=q2;Xl rc=0.874,fm=1.4,rho=.27,k7=.05;X bk=-1;I go F;Xn)go[Kv]=Xp(Jg)Y ya=8;Vc rd=256;nw=1.18;uk=1;eu=7;ny=5;if(N>=50)for(X&d:uj Uc u=(Y3(1048576)+.5)/1048576.;d=-log(-log(u));}mz=.82;ft=.34;fu=.7;zx=Xf;u4=12;we=1.63;n5=30;fx=5;u5=.039;Xl gp=0.76,re=1,ne=1.5;Vc fb=8;dx=.30;kt=3;Xl rf=2.52;c6=fx;if(c6&&N>=50)zz()J zk=0;Xl ramp=rf*1.875,ce=.018;Vc rg=7;wd=4;u3=6;fk=4;fl=GAP;Z9<4096;i++)ui[i]=-log((i+.5)/4096.);ec=13;uy=4;fi=2;GAP=6;fj=6;ed=1.5;j3=.06;eh=.05;L D bq=N>=20,q3=bg>0.5;if(q3){X3=qj.k9=0;Vg(zp,N,1);Vg(zv,N,1)Kh zj=0.001+38.0*R 0.01,Xj)J T0=bq?zj*(q3?0.38:0.135):bg*pg(s,qu,1)J Tend=bq?zj*0.055:T0*1e-4;X xh=Vb/T0,adj=Jo;long zb=Wf q7=Zo,gq=Vb/T 1e-9,qh-q7);Va long zr=0,zf=0;qb jk;qc rh;X ke=-Z7 Y ri=0 Zi L V&kl:xw)ri+=I(kl Z1);L C qe=N<50?0u:(4*ri<N?6:13);Vc fq=15-me;if(qe)fh(qe);D p4=Ww&&V6<=B;if(p4){Vg(jk.zu,N,4);jk.x7(s);jk.z7=Wr U7 if(Wa||Uf!=Uh)jk.z7=Zm
}X yb=Vb;I z5=0;Xl mt=(Ww)?kr(s):Jo;X qd=Jo,qf=Vb;V kw=[&](){p4=Zm if(!Wx)Z;V p=x4(U)S q0(p)&&zw(p)<=B)s.x7(p);Yl s=xq;Wx=0;Va}Y yd=0,mid0=0,rj=Wf ut=.625;X ta=.385;constexpr X sens=.92,br=1.1,bt=.28;Y4 tau=15;A bf nf;RNG bv(qu.s^0xabb195c18ULL)Zi;;zf++Q(zf&255)Qg Uc t=Zo;dw=1+kt+I(zf>>10)Qz*gq;zk=q6;u4=q6<.44?12:12;ya=q6<.42?10:11;fi=3+(q6<.45?-1:1)*Q8(p4&&q6>=ta&&q6<.956&&!(zf&16383)){ta+=.25;p3=q6;py.bm();gi(s,jk,qe);xd.jd();py.jl();ke=-1e20;V bw=[](V kl P kc F;Vg(kc,N,-1);Xn)if(kl[i]>=0)kc[kl[i]]=i;V1(kc,N,kl);};bw(go);Ye<R tau,bl.at)K2 bw(bl.lag[k])Qb p4&&q6>=p3){p3=q6+.052;if(q6>=.12&&q6<.959)zm.jb(s,q6);Yl zm.q8=0.;Xb p4&&q6>=tu&&!(zf&(uq-1)))Ys<T 1,256/uq);j++)zr+=arch(s,jk,qu,xh,U9)S p4&&nf.me&&q6>=nf.q7&&q6<.982&&!(zf&(nf.e7-1))&&nf.e8(s,jk,bv,xh,U9))++zr;if(Ww&&q6>=.08+xp.v8*.15)xp.jb(s)S Ww&&!(zf&16383))ux.u9(s,q6)S Ww Q!K0&&q6>=wg.ql){py.bm();kb(Xj);kq(Hh);py.jl();}wg.cz(s,q6)Qb Ww&&q6>=ut&&q6<.975&&!Uv){ut+=.085;qc b=xq;X f=xr;wg.m5(b,qh,Jw,K0-960)Qp xr>f+Vs&&xr-s.h2()+qd*Wx>(qf-1)*(xq.qr-V6)*q2){s=xq;if(p4){Wx=0;jk.x7(s);}}Xb N>=20&&(zf&16383)Qg Q!zf||(zf&Xi==0)j6(s);pe(s)Qb qe Q q6>=.03 Q!(zf&4095))py.gk(s)Qb Kl)va(s,qu)S q3&&(zf&4095)Qg Uc f=s.h2(Qp f>ke){rh=s;ke=f;Xb(zf&(xd.jj?32767:Xi)Qg Q xd.jj&&X3==16 Q!(yd%8))qj.k9=12+rj++%4;Yk!(yd%2))qj.k9=6+mid0++%6;Yl qj.k9=yd/2%6;}yd++;qj.cz(rh);xd.jd();ke=-Z7;}Xb(zf&511)Qg Uj=Us zf>>8)%N);fe(s,u);fe(s,(u+1)%N);y9(s,u);y9(s,(u+1)%N);fg(u,qe);fg((u+1)%N,qe)Qb q3)qf=Vb+tv*mt*T Jo,Vb-q6/pEnd);Yk mu0>Jo)qf=Vb+mu0*T Jo,Vb-1.2*q6)Qb p4 Uc u=q6/bp;if(u>=Vb)kw();Yl{if(zf&&!Wx)++z5;if(zf&&Kl){yb=Xm yb*exp(.10*(CH*.18-z5/32.0)),.04,4.0);z5=0 S!jk.z7&&(zf Xq)Qg)jk.c2(s);}qd=zj*.075*.25*yb*pow(2.0/.075,u*u);}Xb bq&&zf&&Kl Uc rate=(zr-zb)/8192.0;X rk=qe&&q3?fade:0.01;X pw=gn*(qe?1.2:Vb)*(q3?0.019:0.003)*pow(rk,q6*(1+rb*(1-q6))*bo)Y ye=0;Xn P&h=go[Kv],v=Xp(Jg);ye+=h!=v;h=v Kh d9=N*(1-exp(-fm*pw*8192/N))J us=ye/(d9+.02)S Ww){us*=ux.wh;if(q6>=bt)us*=br*bl.u9(s,tau,d9,ye,pw,sens)Qb bk<0)bk=us;bk+=(us-bk)*rho;X u1=Xm-k7*log(.025+rc*bk+(1-rc)*rate/(pw+1e-6)),-.06,.06);adj=Xm adj+u1,-1.8,Vb);zb=zr;}xh=Vb/(T0*pow(Tend/T0,q6)*exp(adj));}vc=we/xh;qw m;X xz=-Q8(qe&&zf%rd==0 Q!fp(U0,xh,qf,p4?qd:0,xz))G}Yk qe&&(qu.s>>60)<(C)me Q!((qu.s&7)?er(U0,qp,y5):four(U0,qp,y5)))G}Yk qe&&Us qu.s>>60))<me+fq Q Vu(qu.s>>48&15)<ya Q!fan(U0,xh,U9*R 10,Wx),xz))G}Yk!eo(U0))G}Yk!uz(U0,qe)Vd d=W3,1,qf)S p4){d+=zm.v7(Xr Y kh=jk.zi(m)J zy=Q0;V bx=[&]Kg wj Q X2||zk<ce)Z;X wl=zy*(rf+zk*zk*ramp)S zk>=u5+.01&&d+wl<=wj&&Us qu.s>>34)&15)<fb Q d+wl+ne*zx<=wj&&d+zy+1.78*zx<=wj)Z;V x5=Qx Q a<0||b>=N)Z 0.;I X6[b];Zj e=U1;Z Wd-(e&Yr*Vr+(e Xs;}J n6=T{x5(O-1,V4),x5(Xt,O),x5(V4-1,V5)});wl=re*wl+gp*n6;Xb nd.mf(s,m,d,zy,zk,xh,qf,wj,d+wl>wj,jk,qd)Q!qn(Xr Q(up.pr&16)Jn.pr&64?16:3))zr+=Hc)Jd;}zg=zk>=u5?u4:Q5(ju(s,jk,m,d+zy,U9,zg)){u6.kd(s);++zr S!Wx)Va}}}S d+zy+qd*kh<=0){bx(0);G}V xs=Yh x)Q3 d+zy<=qd*x;}Y q5=jk.zn(s,m,kh,xs)S q5==qb::za||xs(q5)Q!X2&&zk>=ce P z0=U[O],z1=U[V4]Y pay=jk.z7?0:jk.qz[O]*jk.qt(z0,O+V5-V4)+jk.qz[V4]*jk.qt(z1,O);bx(qd*(pay-kh));}G}if(u6.fy(s,m,d+zy-qd*q5)Wq!(X2==2?y6(Xr:X2?ji(Xr:qn(Xr)Q!X2&&!(up.pr&32)Jn.pr&64?16:5)&&Hc)){++zr;G Xb!X2&&I(qu.s>>50&15)<rg&&lift(s,m,jk,zy,U9,qu)){zr++S!Wx)Va}G Xb!X2){dy(s,jk,m,q5)Wn{xa(Xr;jk.jb(s,m,q5);}u6.kd(s)Wn{if(d<0&&d+(Q0)<=0 Wq!x9(Xr)G xa(Xr;}zr++S!Wx&&(d>0||p4||qf!=Vb)&&V6<=B)Va}py.bm();kw();
Va jf=0;}A uint16_t jo Ws;Xh zh=0;Y0 uc(Q!K0){zh=0;Z;}Vo)memset(jo[i],0,Q1(uint16_t)*N)H r=0;r<K0;++r){L Y9*kl=wg.p[r];Ye+1<W0)jo[kl[k]][kl[Vx]++;}zh=K0;}Qq jp Yt Q a<0||b<0||a>=N||b>=N||!zh)Z Jo;Z R Vb,X(jo[a][b])/zh);}LX Zt rm{using tz=Zp;Zt vg{tz a,b;vg operator&(vg x V9{a&x.a,b&x.b};}vg operator|(vg x V9{a|x.a,b|x.b}Q6 tp(We){K7|=Je(k&63)Q6 del(We){K7&=~(Je(k&63))Vk V0(V9 a?Y6(a):64+Y6(b)Vk pop(Q a P i=Y6(a);a&=a-1;Z i Vk i=Y6(b)+64;b&=b-1;Z i;}D has(We V9(K7>>(k&63))&1 Vk qk(V9 Jr(a)+Jr(b);}operator D(V9 a||b;}};A vg qs(I i)Q3{i<64?(Je i)-1:Wu,i<=64?0ULL:(Je(i-64))-1};}A Y4 M=128,r9=1<<16,h6=1024,h4=24;Zt Job{I at,to,bz,tw,jx,zb,jc,qh;ll o,p;vg zs,gr;Jz rn{vg yp,g4;I tm,zb;C ro;X qy;Jz Ed{X gj,f;C pr;I src;Xo vh;Jz Back{Xo gs,vh;}Y qp=244,mg=15,kv=112,ty=6;X x0=1.;X nt=0.188,wi=.044,b3=.24,disp=.12;I mh[h6*(h4+8)]J gt=.11,rp=126;X b4[4096]J gu=.1,mix=1.37,ya=0.81,grip=1;I brk F={}Y rq=5,land=2;X ng=1.04,b5=.6,wide=1.4;W2>mf(J1 P n=R{N,126,kv/2+Y3(kv)}Qp Ux>=ya P q7=Y3(N-n+1)S Y3(5)Qg)q7=Y3(2)?0:N-n;Vg(brk,N,1)Jd{q7,q7+n}Vk qk=R land,(n+10)/11)J jm=Xf,b6 F,vm F;I kx F,vf[2]Y q4=N,qv=0;Yw=1;i<N;i Uk a=Qj,b=X0]J ev=sv(Ud*Xj-Q9(Ud;b6[i]=(ev-grip*(pc[a]+vk[b]))/jm+mix*(zh?jp(Ud:xp.q8(Ud);kx[i-1]=i;}b6[0]=.5;X g=1.e6;I V0=Y3(N),Y8=Y3(N)H r=0;r<rq;r Uk i=1+Y3(Uh),a=Qj Y g5=R ko[a],14)S!g5 Xc u=q9[a][Y3(g5)]Y j=Un S!j||abs(j-i)<n/6||abs(j-i)>b5*N Vd b=b6[i]+b6[j]+(pc[a]+vk[u]-sv(a,u)*Xj+Q9(a,u))/jm;if(b<g)V0=i,Y8=j,g=b;}vf[0]=V0;vf[1]=Y8;X fuzz=gu*(.5+Ux)J w=wide*Kw,T n,I(n*(1+Ux))))H i=1;i<N;++i P d=N;Ys<qk;j++)d=R d,abs(i-vf[j]))J z=(d*qk-.42*n)/w;X near=z;vm[i]=near+ng*b6[i]-fuzz*uj[Xx Xq];brk[i-1]=0;}Vz(kx,kx+n-1,kx+Uh,Qx)Q3 vm[a]<vm[b];});Ye<n-1;k Uk i=kx[k];q4=R i,q4);qv=T i,qv);brk[i-1]=1;}q4=Jw,q4-1);qv=Kw,qv+1)S q4<n/6)q4=Q5(N-qv<n/6)qv=N;Z{q4,qv}Vk kf=0,tab[r9]={},loc[r9],rr F,jq[M],xl;C xg[M]J qy[M][M],b7[M],j3[M],z6,jm;ll po[M],pp[M]Y pi[M];Job vh[M];Ed yy[h6*(h4+8)];rn Xa[h6],un[h6];Back cf[M][h6];rm(){RNG gen(212733)Zi V&x:xg)x=gen.ql()Kh w Yt)L{Zj e=qa[a][b]Jd(e&Yr*z6-(e Xs Q6 nh(J1,I l,I r,D uw){jm=Xf;z6=Wp;I m=0;Vg(rr,N,-1)H i=l;i<r;P j=Jg;Yp j<r&&!brk[j-1])++j;Job&z=vh[m++];z.at=i;z.to=j;i=j;}xl=m;if(uw)Q2(vh,vh+m);po[0]=pp[0]=pi[0]=0;Z9<m;i++Qc&z=vh[i]Y a=z.at,b=z.to;I tr=0,ke=N;Vv Uj=Y5;rr[u]=i;tr=T tr,Wa-k+a);ke=R ke,Uf-k+a);}z.jc=b-a;z.bz=uw?r-ke-z.jc:tr-l;z.tw=uw?r-tr-z.jc:ke-l;z.o=Vf;z.p=Vj S uw)Vl(z.o,z.p);z.jx=U[uw?b-1:a];z.zb=U[uw?a:b-1];po[Jg]=po[i]+z.o;pp[Jg]=pp[i]+z.p;pi[Jg]=pi[i]+z.jc;jq[i]=i;}sort(jq,jq+m,Xy)Q3 vh[i].tw<vh[j].tw;});Z9<m;i++)vh[jq[i]].qh=i;I zi=l?U[l-1]:N,ql=r<N?U[r]:N;vh[m].zb=uw?ql:zi;vh[m].jx=uw?zi:ql;V gv=Qx)Q3 uw?w(b,a):w(Ud;}H Ve<=m;a++Uj=vh[a].zb,b=a==m?0:a+1,v=vh[b].jx;X z=gv(Uw;j3[b]=z;b7[a]=(u==N||v==N)?z*.5:((1-b3)*.5*(z+(uw?vk[u]-pc[v]:pc[u]-vk[v]))+b3*(uw?vk[u]:pc[u]));}Z9<=m;i++){Job&d=vh[i];d.gr={};d.zs={}S i<m)Yn=d.at;k<d.to;k Uk v=Y5 H a:(uw?xw[v]:zs[v])Uo rr[a]>=0&&rr[a]!=i)d.zs.tp(rr[a])Kh jh[h4]Y nn=0,ind[h4]Y k=i==m?0:Jg;Ys<=m;j++Uc zn=gv(d.zb,vh[j].jx)-j3[j]+b7[j?j-1:m]-b7[i];qy[Ub=zn/jm;if(zh&&j!=m&&j!=i&&j!=k Uc ns=uw?jp(vh[j].jx,d.zb):jp(d.zb,vh[j].jx)S ns>0.01)zn+=0.12*jm*ns;Xb j==m||j==i||j==k Vd z=zn-disp*jm*(.014*abs(pi[k]-pi[j])+.2*R 4,T{0,vh[j].bz-pi[k],pi[k]-vh[j].tw}))Qp nn==mg&&jh[nn-1]>=z Xc t=R nn,mg-1);Yp t&&jh Kk<z)jh[t]=jh Kk,ind[t]=ind Kk,--t;jh[t]=z;ind[t]=j;nn=R nn+
1,mg);}Ys<nn;j++)d.gr.tp(ind[j]);}}Zy dt(Zw,Xw,I l,I r,D uw,X vb){nh(s,qu,l,r,uw)Y m=xl;rn*x=Xa,*y=un;x[0]={qs(m),qs(m),0,m,0,0}Y n=1,qg=-1,ix=Wf ke=1.e-12,tr=-1.;I wm=0,id0=-1;X ev=nt*jm*(.4+1.2*Ux),eta=wi*jm*1.7*Ux J d5=x0*q2/jm;ev/=jm;eta/=jm;Z9<4096;i++)b4[i]=eta*uj[Xx Xq];Ye<m&&n;k++Hb I g5=0;kf++Y yf[256]={}J floor=tr-gt;vg b8={~qs(k+1).a&qs(m).a,~qs(k+1).b&qs(m).b}H j=0;j<n;j++Qc&t=x[j];vg a=t.yp;I w=jq[t.g4.V0()],yg=vh[w].tw,at=t.tm;if(yg<at Xc v=t.zb;vg um={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y gaps=um.qk();vg ky=(um|vh[v].gr)&a;I ka=um.V0(Qp ka+1<m&&a.has(ka+1))ky.tp(ka+1)S yg==at)ky={},ky.tp(w);Yp ky P i=ky.pop()Ju&z=vh[i]S z.bz>at||z.tw<at||(i!=w&&yg<at+z.jc)||(z.zs&a)Xc g=gaps+I(i&&a.has(i-1))+I(a.has(Jg))-Q8(g>ty)G ll hb=Q5(i!=ka){vg b=a&qs(i);Yp b Uj=b.V0()Y e;if(u<64){tz j8=(~b.a)&(Wu<<u)S j8){e=Y6(j8);b.a&=(Wu<<e)Wn{e=64;b.a=0;}}Yl{tz j8=(~b.b)&(Wu<<(u-64));e=64+Y6(j8);b.b&=(Wu<<(e-64));}hb+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}X d=t.qy+qy[v][i]-hb*d5;vg f8=a;f8.del(i)S f8.a==b8.a&&f8.b==b8.b Uc qr=d+qy[i][Vx S qr>ke)ke=qr,qg=k,wm=j,id0=i;}C h=t.ro^xg[i]Y b=(h+xg[i]*13585u)Wt;X fit=d-ev*g+b4[Xx&4095]S fit<floor&&n>qp/2&&h!=0 Xc e;if(tab[b]==kf&&yy[loc[b]].pr==h&&yy[loc[b]].vh==i){e=loc[b]S d<=yy[e].gj)G yf[mh[e]]--Wn tab[b]=kf,loc[b]=e=g5++Y bin=84+I(Xm(fit-tr)*rp,-84.,171.));yf[bin]++;mh[e]=bin;yy[e]={d,fit,h,j,(Xo)i};}}I ty=qp,vi=255;Yp vi>0&&ty>yf[vi])ty-=yf[vi--]S g5>=qp)tr+=(vi-84)/rp;Yl tr=T-2.5,tr-.2);n=0;Qs<g5&&n<qp;a Uk b=mh[a]S b<vi||(b==vi&&--ty<0)Xc j=n++Ju&c=yy[a]Y i=c.vh;V&z=vh[i]Ju&t=y[j];t=x[c.src];cf[k][j]={(Xo)c.src,(Xo)i};t.qy=c.gj;t.yp.del(i);t.g4.del(z.qh);t.tm+=z.jc;t.zb=i;t.ro=c.pr;}K5)Qb qg>=0 P ids[M];ids[qg]=id0;ix=wm;Yn=qg-1;k>=0;k--Qc z=cf[k][ix];ids[k]=z.vh;ix=z.gs;}V p=U;Yv=uw?r-pi[qg+1]:l;Ye<=qg;k++Qc&z=vh[ids[uw?qg-k:k]]H j=z.at;j<z.to;j++)p[a++]=Ky]Qb!q0(p))Z;if(zw(p)>B)x0=R 32.,x0*1.35);Yl{x0=T 1.,x0*.91)S wy(p)>s.h2()+1.e-12)s.x7(p),Va}}}Zy m8(Zw,Xw,X vb){Yp Zo<vb Qc[l,r]=mf(s,qu)Y a=r-l;dt(s,qu,l,l+a,Y3(2),vb);}}};Y0 b9(Zw,Qr){E>uu(N),wn(N);D kz=Wr Yp kz&&Zo<qh){kz=Zm Qs<N&&Zo<qh;a++)K jc=1;jc<=4;jc++)K dir=0;dir<2;dir++)K d=1;d<N;d++){qw m;X2=Q5(dir==0){Ja=a+jc;Xt=V4+d-1 Wn{V4=a;Xt=a+jc-1;O=a-d;Xb O<0||Xt>=N||V4>Xt)Yy x8(Xr S W3,1)>Vs&&x9(Xr){xa(Xr;kz=Wr}Xb K1)Yy Vo P fs=N,lp=-1;Ur:xw[Kv])fs=R fs,X1)H u:zs[Kv])lp=T lp,Un);uu[i]=fs;wn[i]=lp;}Qs+2<N&&Zo<qh;++a P x=J0],cMax=R{Uh,hi[x],uu[a]-1})H c=a+2;c<=cMax;++c P y=Q7]S lo[y]>a||wn[c]>=a)G qw m{};X2=1;Ja=-1;Xt=c;ug(Xr S W3,1)>Vs&&kn(Xr){xa(Xr;kz=Wr Yy}}}}Va}Y0 xv(qc&x2,Ul&xy){qc x3;x3.x7(xy);D db=x2.qr>B?x3.qr<x2.qr:x3.qr<=B&&x3.h2()>x2.h2()+Vs;if(db&&q0(xy)){x2=Qt(x3);qm(x2);}Q4 wo(Zw,Xw,I q4,I qv,X kg){Zt cg{E>k2,wp;Zh<ll>xt{0};}xm[2];E>ch(N,-1),jh(N,0)Y zd=0;Vc c3=1+Y3(6);Yn=q4;k<qv;P vb=R qv,k+1+Y3(c3))Zi;k<vb;++k Jt=Y5;cg&c=xm[zd];ch[v]=zd;c.k2.Wl;jh[v]=I(c.k2 Z1);c.xt.Zk c.xt.U8)+Ut);}zd^=1;Xb W5.Y7)Z;K d=0;d<2;++d)Ur:xm[d].k2 P yh=0;Up Uo ch[u]==1-d)yh=T yh,jh[u]);xm[d].wp.Zk yh);}Vc n0=J5 Z1,n1=W5 Z1,p5=2*(n1+1);Xl q1=-1e100;Jx>dp((n0+1)*p5,q1);Zh<C char>z2(dp Z1,0);Vc zi=Xp(q4-1),un=Xp(qv);Xl mi=U2;V gv=Yh u,Ua mi*sv(Uw Vi(Uw;};dp[0]=dp[1]=0;Z9<=n0;++i)Ys<=n1;++j P xu=i*p5+2*j,k=q4+i+j;if(dp[xu]==q1&&dp[xu+1]==q1 Xc rs=i?J5[i-1]:zi,rt=j?W5[j-1]:zi;ll yq=L0+Z4[q4]+xm[0].xt[i]+xm[1].xt[j]H d=0;d<2;++d P h=d?j:i,ru=d?i:j;L cg&c=xm[d]S h==I(c.
k2 Z1)||c.wp[h]>ru Xc v=c.k2[h]S k<X5||k>Xv Vd f0=dp[xu]+gv(rs,v),f1=dp[xu+1]+gv(rt,v)Y vq=d?xu+3:xu+p5;dp[vq]=T f0,f1)-kg*X(yq*V8)/B;z2[vq]=f1>f0;}}I i=n0,j=n1,off=i*p5+2*j;I d=dp[off+1]+gv(W5.U8),un)>dp[off]+gv(J5.U8),un);E>p=U;Yn=qv-1;k>=q4;--k P kc=z2[i*p5+2*j+d];Wy=d?W5[--j]:J5[--i];d=kc;}xv(s,p);Q4 jr(Zw,Xw,I qp,I gw,X kg,Qr){Zt gx{I Js,end,p6,mj;ll xt,qf;};Zh<gx>xl;E>wm(N)Wg P b=Kw,a+1+Y3(gw));gx u{a,b,0,N,Vf,Vj}H h=a;h<b;++h Jt=U[h];wm[v]=xl Z1;u.p6=T u.p6,X5-(h-a));u.mj=R u.mj,Xv-(h-a));}xl.Zk u);a=b;}Vc n=xl Z1;qp=R qp,n);Vc tb=1<<(qp-1),kv=2*qp,je=tb*kv;Xl q1=-1e100;E>dd(n*qp,0)H Xa=0;Xa<n;++Xa)J4<qp&&Xa+t<n;++t){L gx&u=xl[Xa+t]H h=u.Js;h<u.end;++h)K p:zs[U[h]]P d6=wm[p]S d6>=Xa&&d6!=Xa+t)dd[Xa*qp+t]|=1<<(d6-Xa);}}Xl z6=U2;Jx>rw(n*(4*qp+1))H Ve<n;++a)K b=Jw,a-2*qp);b<R n,a+2*qp+1);++b P x=U[xl[a].end-1],y=U[xl[b].Js];rw[a*(4*qp+1)+2*qp+b-a]=z6*sv(x,y)Vi(x,y);}Jx>dp(je,q1),ql(je);Zh<C Xo>U8(n+1)*je);E>qk(tb),yl(1<<qp)H m=1;m<tb;++m)qk[m]=qk[m>>1]+(m&1)H m=1;m<(1<<qp);++m)yl[m]=(m&1)?1+yl[m>>1]:0;dp[qp-1]=0;K j7=0;j7<n;++j7 Q(j7&7)Qg&&K1)Z;fill(ql.Z2,ql.Ui,q1)H m=0;m<tb;++m P Xa=j7-qk[m]S Xa<0||Xa>=n Xc js=m<<Q8(n-Xa<qp&&(js>>(n-Xa))Xc qx=xl[Xa].Js;ll yq=L0+Z4[qx]H j8=js;j8;j8&=j8-1){L V&u=xl[Xa+Vh(j8)];qx+=u.end-u.Js;yq+=u.xt Vk jv=((1<<R qp,n-Xa))-1)&~js Zi;jv;jv&=jv-1 P t=Vh(jv),b=Xa+t S(dd[Xa*qp+t]&~js)||qx<xl[b].p6||qx>xl[b].mj Xc wq=js|(1<<t),j5=yl[wq],vq=(wq>>(j5+1))*kv+qp+t-j5;X qg=q1;I j3=0;K z=0;z<kv;++z Uc vm=dp[m*kv+z]S vm==q1)G Yv=Xa+z-qp;if(a>=0)vm+=rw[a*(4*qp+1)+2*qp+b-a]S vm>qg){qg=vm;j3=m*kv+z;}Xb qg==q1)G qg-=kg*X(yq*xl[b].qf)/B;if(qg>ql[vq]){ql[vq]=qg;back[(j7+1)*je+vq]=j3;}}}dp.Vl(ql)Vk z=max_element(dp.Z2,dp.Z2+kv)-dp.Z2 S dp[z]==q1)Z;E>p(N)Y end=N;K j7=n;j7>0;--j7 P Xa=j7-qk[z/kv],d6=Xa+z%kv-qp;L V&u=xl[d6];end-=u.end-u.Js;Jp(Qu+u.Js,Qu+u.end,p.Z2+end);z=back[j7*je+z];}xv(s,p);Q4 wr(Zw Q N>18||V6<=B)Z;Vc Jq=1<<N;Zh<ll>yq(Jq,L0),qg(Jq,B+1);Zh<C char>z2(Jq);E>yh(N,0)Wz)K p:zs[v])yh[v]|=1<<p;qg[0]=0;K zq=0;zq<Jq;++zq Q zq)yq[zq]=yq[zq&(zq-1)]+h9[Vh(zq)]S qg[zq]>B Xc qx=Kt(zq)H q4=(Jq-1)^zq;q4;q4&=q4-1 Jt=Vh(q4)S(yh[v]&~zq)||qx<X5||qx>Xv)G ll qr=qg[zq]+yq[zq]*V8+Ut*ti[v]Y vq=zq|(1<<v)S qr<qg[vq]){qg[vq]=qr;z2[vq]=v;}}Xb qg.U8)<=B){E>p(N)Y zq=Jq-1;Yn=Uh;k>=0;--k){Wy=z2[zq];zq^=1<<Wy;}s.x7(p);Va}}CW U6 wt(Zw,Qr){E>xy(N),yh(N)Wz)Up)yh[v]|=1<<u;C gy=0;D ym=Zm V g7=[&](V&&rx,We,I zq,ll yq,ll qr,X g,X e)->Zy{if((++gy&4095)Qg&&K1)ym=Wr if(ym||qr>B)Z;if(k==N Uc f=ww(g)-X(qr)/B-0.002*e;if(f>xr){s.x7(xy);Va}Z;}Vn Uo!(zq&(1<<v))&&Xv<k)Z;Vn Q(zq&(1<<v))||(yh[v]&~zq)||X5>k Xc zb=k?xy[J2:-1;xy[k]=v;rx(rx,k+1,zq|(1<<v),yq+Ut,qr+V8*yq+ti[v]*Ut,g+sv(K3,e+rv(K3);}};g7(g7,0,0,L0,0,0,0)Jd!ym;Q4 ud(Zw,Qr Q N<=10||K1)Z;Zh<E>>hb(N+1);Zh<ll>td(N+1,L0)Y gz=0;Ye<=W0){Vn Q Xv<k)td[k]+=Ut;Yk X5<k&&Xv>=k)hb[k].Wl;}gz=T gz,Vu hb[k]Z1)S gz>20)Z;}Zh<E>>p7(N+1,E>(N,-1));Ye<=W0)W4<Vu hb[k]Z1;++b)p7[k][hb[k][b]]=b;V wu=[&]Kg z6,X qf)->E>{Zt St{Zj zq;Y9 zb;X vm;I z2;};Zh<Zh<pair<Y9,Y9>>>vn(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,Jo,-1});Y4 df=1<<20,mk=24000;Zh<Zp>dh(df,Wu);E>g0(df,-1),vw;vw.reserve(16384);Ye<W0 Q(k&7)Qg&&K1)Z{}Y vo=0,jw=-1;E>ry;Vn)if(X5<=k&&Xv>=k){ry.Wl S Xv==k Q p7[k][v]>=0)vo|=1<<p7[k][v];Yl jw=v;}}I szK=Vu hb[k]Z1,te[22]H b=0;b<szK;++b)te[b]=p7[Vx[hb[k][b]];Zt EI{I v,ob,nb;Zj ni;};Zh<EI>rz;Ur:ry){D blk=Zm Zj ni=0;Up Q Uf
<k Xc bu=p7[k][u]S bu>=0)ni|=1u<<bu;Yl{blk=Wr Yy}Xb!blk)rz.Zk{v,p7[k][v],p7[Vx[v],ni});}V&curL=lay[k&1]Ju&k3=lay[!(k&1)];k3.clear()H qx:vw){dh[qx]=Wu;g0[qx]=-1;}vw.clear()H si=0;si<Vu curL Z1;++si){L St&st=curL[si];Zj cj=Wk vo&~st.zq;I ck=Kt(cj)+(jw>=0?1:0)S ck>1)G ll yq=td[k];Zj mm=st.zq,proj=0;Yp mm P b=Vh(mm);mm&=mm-1;yq+=h9[hb[k][b]]Y nb=te[b]S nb>=0)proj|=1u<<nb;}for(L V&ei:rz Jt=ei.v;if(ei.ob>=0&&((st.zq>>ei.ob)&1u)Wq ck==1 Q jw>=0 Q v!=jw)G}Yk ei.ob<0||!((cj>>ei.ob)&1u))G Xb(ei.ni&~st.zq)!=0)G Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)J lk=st.zb>=0?(z6*sv(st.K3 Vi(st.K3):Jo;X nv=st.vm+lk-qf*X(yq*V8+Ut*ti[v])*q2;Zp xg=((Zp)nm<<10)|(Zp)(v+1)Y h=Us xg*Jc)>>(64-20));Yp dh[h]!=Wu&&dh[h]!=xg)h=(h+1)&(df-1)S dh[h]==Wu){dh[h]=xg;g0[h]=Vu k3 Z1;vw.Zk h);k3.Zk{nm,(Y9)v,nv,si})Wn{I ix=g0[h]S nv>k3[ix].vm){k3[ix].vm=nv;k3[ix].z2=si;}}}Xb k3.Y7)Z{}S k3 Z1>mk){Vz(k3.Z2,k3.Z2+mk,k3.Ui,[](L St&a,L St&b)Q3 a.vm>b.vm;});k3.Vq(mk);}vn[Vx.reserve(k3 Z1)Zi V&v:k3)vn[Vx.emplace_back(v.zb,v.z2);}V&fin=lay[N&1]S fin.Y7)Z{}Y bi=0;Yw=1;i<Vu fin Z1;++i)if(fin[i].vm>fin[bi].vm)bi=i;E>ord(N)Y ci=bi;Yn=N;k>=1;--k){ord[J2=vn[k][ci].V0;ci=vn[k][ci].Y8;Ku ord;}J qf=Vb;K it=0;it<5&&Zo<qh;++it Uc z6=Vb/T Vb,k5+(Uv?s.h7:xq.h7))Ju p=wu(z6,qf)S p.Y7)Yy ll c=zw(p)J dj=xr;xv(s,p)S c>B)qf=R 1e6,qf*2.5+0.5);Yk qf>Vb)qf=T Vb,0.5*(Vb+qf));Yk it>=1&&fabs(xr-dj)<Vs)Yy}}I main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xl TL=atof(envs("ROUTE_TL","4.75"));RNG qu(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);dn();N Wh;L0=zo();B=zo();Qv.Vq(N);h9.Vq(N);jg.Vq(N);ti.Vq(N);k5=0;Xn){Qv[i]=t0();h9[i]=zo();jg[i]=zo();ti[i]=zo();k5+=Qv[i];vy+=jg[i]*L0+h9[i]*ti[i];}SR.assign(Zs)N*N,0)Hi]=R ue(),100000u)Hi]|=R ue(),1000u)<<17;I M Wh;xw.V3,{});zs.V3,{})H e=0;e<M;e++Uj Wh-1,v Wh-1;xw[u].Wl;zs[v].Zk u);}lo.Vq(N);hi.Vq(N);Xn){lo[i]Wh-1;hi[i]Wh-1;}r7=k5+100.0*(Uh);q2=Vb/Kg)B;k6();Xn)t1[i]={I(h9 Qd,Qi}J tf=0;Qs<N;a++Uc m=0;W4<N;b++)m=T m,sv(Ud);tf+=m;}v6=T Vb,k5+0.7*tf);eb=.15;w6();kb(Vb/v6);xf();Km>jz;E>g1=j9([](I,Ua zl(v);}Qp g1.Y7||!q0(g1)){X4 none(N,0);g1.clear();dq(none,0,&g1);}K4"edf",g1}Qp N>1)K4"sidney",x4(yt(R TL*0.14,Zo+0.55)))}Qp N>1)K4"nn",j9([](I zb,Ua zb<0?1e-9*zl(v):t6(K3;})})J x6=Q5(N>1&&N<=600)K4"cc",x4(v9(x6))}Qp N>10)w1(jz,qu,TL*0.13);qc km;D g2=Zm X uv=-Z7;ll z9=numeric_limits<ll>::T)Zi V&[name,p]:jz Q!q0(p))G ll c=zw(p)J f=wy(p);D g3=!g2||(c<=B&&(z9>B||f>uv))||(c>B&&z9>B&&c<z9)S g3){km.x7(p);g2=Wr uv=f;z9=c;}Xb!g2 Q!q0(g1))Z 1;km.x7(g1);}qm(km);D exact=N<=10&&wt(km,TL*0.8)S N>=2&&!exact){wr(km);ud(km,R TL*0.25,Zo+0.45)Qp km.qr>B){jr(km,qu,7,1,1e10,TL*0.2)H kp=0;kp<8&&km.qr>B&&Zo<TL*0.18;++kp)wo(km,qu,0,N,1e6)H tg=0;km.qr>B&&Zo<TL*0.96;++tg){qc vx=km;if(tg%3==1){L V&p=jz[Y3(jz Z1)].Y8;if(q0(p))vx.x7(p);}y7(vx,qu,R TL*0.96,Zo+TL*0.065)Qp vx.qr<km.qr)km=Qt(vx)S km.qr>B)jr(km,qu,7,1+Y3(5),1e10,TL*0.96);}}qm(km);{I p8=0;Vo)p8+=hi[i]-lo[i];xd.jj=p8>.26*N*N&&M<2*N;X pt=N>=150&&p8>.22*N*N&&M<3*N?.91:.82;gm(km,qu,TL*(N<50?.962:pt),.7);km=Uv?km:xq;if(N>=50&&!Uv Uc tm=Zo S K0)wg.m5(km,R TL*.945,tm+TL*0.05));uc()J preBF=xr;A rm w;w.m8(km,qu,TL*.98)S K0&&xr>preBF+Vs&&Zo<TL*.990){km=xq;wg.m5(km,R TL*.992,Zo+TL*0.015),Jw,K0-960));}}}qc s=Uv?km:xq;b9(s,TL*0.994)S!Uv&&Zo<TL){s=xq;b9(s,TL);}}Ul&yo=(!Uv&&q0(xq.p)&&zw(xq.p)<=B)?xq.p:km.p;string buf Ue){buf+=
to_string(yo[xx?Uh-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)Jd 0;}
