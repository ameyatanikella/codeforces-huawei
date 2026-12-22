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
#define S double
#define F for(int
#define I int
#define Z return
#define Ze static
#define L const
#define D continue;
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define X ;if(
#define V [505]
#define Zn unsigned
#define Zo false;
#define Zp u=0;u<N;u++)
#define Zq uint64_t
#define Zr elapsed()
#define Zs struct
#define E auto
#define Zu (size_t
#define Q s.p
#define Zw v=0;v<N;
#define Zx size_t
#define Zy void
#define K bool
#define Z0 qb&s
#define R min(
#define Z2 .size()
#define Z3 begin()
#define Z4 inline
#define Z5 i=0;i<N;i++)
#define W Zh<I
#define Z7 numeric_limits<S>::infinity()
#define P ){I
#define G Z Zo
#define Ya F k=0;k
#define Yb L Z0,L q2&m
#define Yc Z0,L q2&m
#define Yd L Z0
#define Ye F j=0;j
#define Yf F i=0;i
#define Yg F Zw v++)
#define Yh I a=m.a,b=m.b,c
#define Yi Z true;
#define Yj s.PO
#define Yk else if(
#define J ;F
#define Ym else
#define Yn F k
#define T ){if(
#define Yp I a,I b)
#define Yq s.PP
#define Yr F a=0;a
#define Y ;I
#define Yt Ze constexpr
#define Yu constexpr I
#define Yv while(
#define Yw s.q5
#define Yx I a
#define Yy [&](I
#define Yz a=m.a,b=m.b,c
#define H max(
#define Y1 sizeof(I)
#define Y2 Yv IN[IP]>='0'&&IN[IP]<='9'
#define Y3 524287)
#define Y4 Ze Zy
#define Y5 Ze Z4
#define Y6 break;
#define Y7 u][v]
#define Y8 clamp(
#define Y9 second
#define Xa qx.qi
#define Xb )D I
#define Xc __builtin_ctzll
#define U ;S
#define Xe empty()
#define Xf Q[k]
#define Xg int16_t
#define Xh front
#define A ;}if(
#define Xj }if(
#define Xk IN[IP]
#define Xl Ze I
#define Xm .001+38*R.01,s.qp)
#define Xn 131071)
#define Xo Ze S
#define Xp L S
#define Xq s.qp
#define Xr short
#define Xs s.at
#define Xt hi[v]
#define Xu &65535
#define Xv s,m)
#define Xw >>17)
#define Xx RNG&qx
#define Xy m.c
#define Xz Yw[v]
#define X0 qx.ql()
#define X1 lo[v]
#define X2 fill_n
#define X3 Q[i
#define X4 V V
#define X5 )D S
#define O m.a
#define X7 qj.qk
#define X8 Zh<char>
#define X9 x=Q[a],y=Q
#define Va i][j]
#define Vb >>19)*.000002
#define Vc J a=0;a<N;
#define Vd u,v)
#define Ve S xa,S qg,S
#define Vf (IN[IP++]-'0')
#define C 1.0
#define Vh nth_element
#define Vi L I
#define Vj S qg,S qc
#define Vk Yj[b]-Yj[a]
#define Vl __builtin_ctz
#define Vm -0.002*rv
#define Vn Ya<N;k++
#define Vo Yq[b]-Yq[a]
#define Vp ){S
#define Vq a,b)
#define Vr qm(s);
#define Vs L{Z
#define Vt r.qi
#define Vu F Zw++v
#define Vv Yy i,I j
#define Vw Yf<N;++i
#define Vx qj.ql[u]
#define Vy ;}I
#define Vz resize
#define V0 swap
#define V1 .002*rv
#define V2 m.xr
#define V3 k+1]
#define V4 1e-12
#define V5 Y5 K
#define V6 (I)
#define V7 Yn=a;k<b;k++
#define V8 memcpy(
#define V9 hi[u]
#define Ua =0;F
#define Ub float
#define Uc sizeof
#define Ud first
#define Ue copy_n
#define Uf F Zp
#define Ug >>32)
#define Uh assign(N
#define Ui m.dC
#define Uj qd::qy
#define Uk jm[v]
#define Ul I v){Z
#define Um 1ULL<<
#define Un .001*Xq
#define Uo .001
#define Up Gi+=m.u0;s.Ei+=m.u1
#define Uq s.qv+=Ui;s.Up;s.pg(
#define Ur end()
#define Us P u
#define Ut L W>
#define Uu m.b
#define Uv Xy+1
#define Uw s.qv
#define Ux ;memmove(p
#define Uy qg,qc,zw-1)){vn.m9
#define Uz ++P
#define U0 J Zp
#define U1 I((
#define U2 R 1.,
#define U3 lo[u]
#define U4 hd[v]
#define U5 xt.p.Xe
#define U6 v:x0[u]
#define U7 Yg if(qs[Y7>-100.
#define U8 qx.cw()
#define U9 u:zx[v]
#define Wa )if(
#define Wb ){E
#define Wc Q.data()
#define Wd s,qx,m
#define We C/H C,kp+s.ha)
#define Wf x=Q[p1],y=Q[p2
#define Wg Ze W
#define Wh Ze K
#define Wi Yg if
#define Wj ;}Ym
#define Wk qg,qc
#define Wl b=0;b
#define Wm r.ql()
#define Wn Zi Zx i=0;i
#define Wo 1./(1.+exp(
#define Wp L Zj M=0x1FFFFu;m.u0=U1 n1&M
#define Wq ;Z
#define Wr N-1
#define Ws 0;if
#define Wt Yw[u]
#define Wu =V6 zp()
#define Wv y==x||y==x+1)G
#define Ww Yp{Z(a<0||b<0)
#define Wx )X
#define Wy (Zj)
#define Wz Zk v)
#define W0 ;}Zy
#define W1 Zh<S>
#define W2 )D if(
#define W3 Z0,qd&w
#define W4 true;
#define W5 I k
#define W6 Yt I
#define W7 >>16
#define W8 ~0ULL
#define W9 back()
#define Qa template<class
#define Qb q8&&qe
#define Qc j5.q7
#define Qd p[k]
#define Qe J Zw++v
#define Qf N;++k
#define Qg [i])
#define Qh pair<I,I
#define Qi jv(s,m
#define Qj >>19)-I
#define Qk F t=0;t
#define Ql xh[1].k7
#define Qm P p1=O,p2=Xy
#define Qn P Yz=m.j,d=Uv
#define Qo S)Gi*0.001;h7=(S)Ei*0.001
#define Qp Xw)-U1 o1 Xw+(o2 Xw+(o3 Xw
#define Qq u1+=U1 t Xw+(z Xw)-U1 l Xw
#define Qr I(jm Qg,Xg(lo Qg,Xg(hi Qg
#define Qs ==0
#define Qt H 0.,yb.xl-wp)-zq-1.e-12
#define Qu (S
#define Qw 0;S
#define Qx m.u1
#define Qy ;}Y5 S
#define Qz X3-1]
#define Q0 ]X v<0)G
#define Q1 Yd,RNG&r,q2&m
#define Q2 v=0;Y2)v=v*10
#define Q3 S qh
#define Q4 std::move
#define Q5 t9[Y7
#define Q6 Q.Z3
#define Q7 a][b]
#define Q8 Ye<N;j++
#define Q9 I(jj[a*n
#define Ja ;Zj e=qa[x][y
#define Jb Uu-O,y=Uv-Uu,t V X x
#define Jc X t>qh)Y6 S q9=(t-zb)
#define Jd x6>=0?x6:un[X0&4095]/xa
#define Je reverse
#define Jf );Qx=U1 n1 Xw+(n2 Xw+(n3
#define Jg F v
#define Jh }CW Y4
#define Ji 1;if
#define Jj O=a;Uu
#define Jk Q[g-1]
#define Jl 0x9e3779b97f4a7c15ULL
#define Jm -Yj
#define Jn i+1
#define Jo ;k++)
#define Jp p+x,Y1*y)
#define Jq s.je(O,Xy);
#define Jr j=l;j<=h;j++
#define Js q2 m X!u4(Wd)X5 d=Qi
#define Jt Yb P Yz=Xy,c7=b-a,c8
#define Ju u0+=U1 t&Xn+(z&Xn)-U1
#define Jv (xm.z4&4?.19*xe*xm.qw
#define Jw 0.0
#define Jx operator
#define Jy copy
#define Jz size
#define J0 __builtin_popcountll
#define J1 begin
#define J2 I v
#define J3 I u
#define J4 -Yq
#define J5 H 0
#define J6 G I
#define J7 Zu)a
#define J8 };Zs
#define J9 Q[c
#define Ka sv(Vd
#define Kb i,j
#define Kc qg*q0
#define Kd Yd,Xx
#define Ke 1]:N
#define Kf a][k]
#define Kg xh[0].k7
#define Kh ;static_assert(Uc(t)
#define Ki wf+(b-a)
#define Kj w=0;w<h8;w++
#define Kk u=0;u<N;++u
#define Kl Wn<q Z2;i++)for(E&e
#define Km t,Y1*x)Wj{V8 t,Jp Ux
#define Kn V8 t,p,Y1*x)Ux,Jp;V8
#define Ko 56&15)<u3&&na)u=ju[(
#define Kp ;}S
#define Kq vt[u]
#define Kr &&X7>=4
#define Ks [t-1]
#define Kt Wi(yr[v]
#define Ku (zj&8191)Qs
#define Kv Zh<pair<string,W>>
#define Kw vt[x]+k9[y]
#define Kx ++kw){Vw Vp qf=-1e6
#define Ky Ww?Jw:Qu)(SR[J7*N+b
#define Kz U1 o1&M)+(o2&M)+(o3
#define K0 G V2=2;Jj=b;Xy=d-1
#define K1 Ju l&Xn+(h&Xn);m.Qq
#define K2 __builtin_popcount
#define K3 }Z
#define K4 ;E
#define K5 e.to
#define K6 0;I
#define K7 Q[a
#define K8 w.qt
#define K9 wm.n
#define Ha Zr>=qh
#define Hb zg,v)
#define Hc ka.Zk{
#define Hd w.zi(s
#define He (k<64?a:b)
#define Hf *q0,-0.5*za,2.0*za
#define Hg i=Wr;i>=0;i--Us=yt
#define Hh Wc+O,x=Jb<y){Kn p
#define Hi T!(k&3)&&Zr>ve)Y6
#define Hj g[q[i]]Wa e.t8>V4&&
#define Hk [i]-vt[j]:qs[Va-k9
#define Hl ;Zj l=sr(x,v),h=sr
#define Hm sr(y,v);m.K1+(h Xw
#define Hn s);z9();fx(qe);zy(
#define Ho Wn<Zu)N*N;i++)SR[i
Zs RNG{Zq s;explicit RNG(Zq x):s(x?x:88172645463325252ULL){}Zq ql(){s^=s<<13;s^=s>>7;s^=s<<17;Z s Kp cw(){Z(ql()>>11)*(C/9007199254740992.0)Vy qi(I n){Z V6(((ql()Ug*(Zq)Wy n)Ug;}};Ze L char*envs(L char*k,L char*d){L char*v=getenv(k)Wq v?v:d;}Ze X8 IN;Ze Zx IP=0;Y4 d3(){IN.Vz(1<<22);Zx ji=0 Zi;;T ji==IN Z2)IN.Vz(IN Z2*2);Zx r=fread(IN.data()+ji,1,IN Z2-ji,stdin)X r==0)Y6 ji+=r;}IN.Vz(ji);IN.Zk 0);}Y4 wz(){Yv Xk&&(Xk==' '||Xk=='\n'||Xk=='\r'||Xk=='\t'||Xk=='\v'||Xk=='\f'))IP++;}Ze ll zp(){wz();ll Q2+Vf;Z v;}Ze Zj ui(){wz();Zj Q2+Wy Vf;v*=1000;if(Xk=='.'){IP++;Zj za=100;Y2){v+=za*Wy Vf;za/=10;}K3 v;}Xo fb(){wz()U Q2+Vf X Xk=='.'){IP++U f=0.1;Y2){v+=Vf*f;f*=0.1;}K3 v;}Xl N;Ze ll L0,B;Ze W1 Qv;Ze Zh<ll>hd,jm,tu;Ze Zh<Zj>SR;Ze Zh<W>>x0,zx;Wg>lo,hi;Xo kp,h0;Y5 Zj sr(Ww?0u:SR[J7*N+b]Qy sv(Ky]&0x1FFFFu)*0.001 Qy rv(Ky]Xw*0.001 Qy w0(S ha){Z h0==0?Jw:log(H kp+ha,V4));}Xo q0=C;Y5 S tv(S ha,S qp,S dG T h0==0)Z Jw;if(qp>C||kp+ha+dG<C)Z w0(ha+dG)-w0(ha)U x=dG*qp;if(x>=0.05||x<=-0.05)Z w0(ha+dG)-w0(ha)Wq x*(C-x*(0.5-x*(C/3.0-x*0.25)))Qy w1(S z Vp zc=z>-20.0?z:-20.0;zc=zc<Jw?zc:Jw;int32_t kf=(int32_t)(12102203.0f*(Ub)zc+1064986823.0f);Ub r;V8&r,&kf,Uc r)U v=z>-20.0?Qu)r:Jw;Z z>=Jw?C:v;}Wh z8;Ze ll v2;Ze ll zv(Ut&p){ll ys=0,c=v2;F a:p){c+=jm[a]*ys;ys+=hd[a];K3 c;}Y4 ms(Ut&p,ll&Gi,ll&Ei){Gi=Ei=0;Ya+1<N Jo{Zj v=SR[Zu)Qd*N+p[V3];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y4 cx(Ut&p,S&ha,S&h7){ll Gi,Ei;ms(p,Gi,Ei);ha=(Qo;}Xo w2(Ut&p Vp ha,h7;cx(p,ha,h7)Wq w0(ha)-Qu)zv(p)/Qu)B-0.002*h7;}Wh q3(Ut&p T(I)p Z2!=N)G W>q5(N,-1);Vn T Qd<0||Qd>=N||q5[Qd]!=-1)G q5[Qd]=k;}Uf{if(q5[u]<U3||q5[u]>V9)G F U6 Wa q5[u]>=q5[v])G}Yi}Zs Data{I o,p;Xg e,l;};Ze Data fc V;Wg>yt;Xl v3=0;Ze Zh<Zq>v4,vw;V5 uj(Yp{Z(v4[J7*v3+(b>>6)]>>(b&63))&1ULL;}V5 fd(Yp{L Zq*da=&vw[J7*v3],*ab=&v4[Zu)b*v3]J w=0;w<v3;++w)if(da[w]&ab[w])Yi G}V5 v5(Yp{Z a!=b&&!uj(Vq&&H lo[a]+1,lo[b])<=R hi[a]+1,hi[b])&&!fd(Vq;Jh va(){W>v6(N,0)U0 F U6)v6[v]++;yt.clear();W>st;Uf if(!v6[u])st.Zk u);Yv!st.Xe Us=st.W9;st.pop_back();yt.Zk u)J U6 Wa--v6[v]Qs)st.Wz Vy h8=(N+63)/64;v3=h8;Zh<Zq>fe(Zu)N*h8,0),el(Zu)N*h8,0)J Hg[i]J U6){fe[Zu)u*h8+v/64]|=Um(v%64)J Kj)fe[Zu)u*h8+w]|=fe[Zu)v*h8+w];}}F Z5{J2=yt[i]J U9){el[Zu)v*h8+u/64]|=Um(u%64)J Kj)el[Zu)v*h8+w]|=el[Zu)u*h8+w];}}v4=el;vw=fe;E mt=[&](L Zh<Zq>&bs,J3){W>yq;F Kj){Zq x=bs[Zu)u*h8+w];Yv x P b=Xc(x);yq.Zk w*64+b);x&=x-1;}K3 yq;}J round=0;round<4;round++){K kq=Zo F Hg[i];W>d=mt(fe,u)X d.Xe)D W>hs;Jg:d)hs.Zk Xt);sort(hs.Z3,hs.Ur)Y qf=V9 Zi Zx k=0;k<hs Z2 Jo qf=R qf,hs[k]-V6(k+1)Wx qf<V9){V9=qf;kq=W4}}F Z5{J2=yt[i];W>a=mt(el,v)X a.Xe)D W>ls;F u:a)ls.Zk U3);sort(ls.rbegin(),ls.rend())Y qf=X1 Zi Zx k=0;k<ls Z2 Jo qf=H qf,ls[k]+V6(k+1)Wx qf>X1){X1=qf;kq=W4}Xj!kq)Y6}}Wh d4(L X8&v7,I zb,W>*yq=nullptr){W>v6(N,0)U0 if(!v7[u])F U6)v6[v]++;Zh<W>>w3(N+1);priority_queue<Qh>,Zh<Qh>>,greater<Qh>>>yu;E mu=Yy v,W5 T X1<=k)yu.push({Xt,v});Ym w3[X1].Wz;}U0 if(!v7[u]&&v6[u]Qs)mu(u,zb)J k=zb;k<N Jo{Jg:w3[k])yu.push({Xt,v});w3[k].clear(Wx yu.Xe)G E[h,v]=yu.top();yu.pop(Wx h<k)G if(yq)yq->Wz J w:x0[v]Wa--v6[w]Qs)mu(w,k+1);}Yi}Qa ff,class cy>Wg>kr(ff v8,cy cz){W>v9(N),ef(N),x2;X8 v7(N)Qe){v9[v]=zx[v]Z2;++ef[Xt];}Ya<Qf P qk=0,tw=k Zi;tw<N;++tw){qk+=ef[tw]X qk>=tw-k+1)Y6}I qf=-1,zg=k?x2.W9:-1;S qw=-Z7 Qe T v7[v]||v9[v]||X1>k||Xt>tw||Xt<k X5 x=v8(Hb X x>qw){qf=v;qw=x;}Xj qf<0)Z{};x2.Zk qf);v7[qf]=1;--ef[hi[qf]]J v:x0[qf])--v9[v];cz(qf);K3 x2;}
Wg>kg(L function<S(I,I)>&v8){Z kr(v8,[]V6{});}Wg>jb(Ut&d5){W>jp(N);Vn)jp[d5[k]]=k;Z kg(Yy,Ul-Qu)jp[v];});}Xo pb=C;Y5 S fg(Yp{Z sv(Vq-0.002*pb*rv(Vq;}Xo zm(Ul U4==0?1e18:Qu)Uk/Qu)U4;}Zs n6{Zs h7{I to;S t8;I uz;};Zh<Zh<h7>>g;W>dx,it;explicit n6(I n):g(n),dx(n),it(n){}Zy vr(Yx,I b,S c){g[a].Zk{b,c,V6 g[b]Z2});g[b].Zk{a,0,V6 g[a]Z2-1});}K bfs(I s,I t){fill(dx.Z3,dx.Ur,-1);dx[s]=0;W>q{s}Kl:Hj dx[K5]<0){dx[K5]=dx[q[i]]+1;q.Zk K5);K3 dx[t]>=0 Kp em(J2,I t,S f T v==t)Z f;F&i=it[v];i<V6 g[v]Z2;i++){h7&e=g[v][i]X e.t8>V4&&dx[K5]==dx[v]+1 Vp d=em(K5,t,R f,e.t8)Wx d>V4){e.t8-=d;g[K5][e.uz].t8+=d;Z d;}}K3 0 Kp vs(I s,I t Vp f=0;Yv bfs(s,t)){fill(it.Z3,it.Ur,0);Yv S d=em(s,t,1e300))f+=d;K3 f;}X8 w4(I s){X8 pc(g Z2,0);W>q{s};pc[s]=1 Kl:Hj!pc[K5]){pc[K5]=1;q.Zk K5);K3 pc;}};Wg>vl(L X8&mv){W>q6(N,0);Wi(mv[v])F U9 Wa mv[u])q6[v]++;priority_queue<pair<S,I>>pq;Wi(mv[v]&&!q6[v])pq.push({zm(v),-v});W>yq;Yv!pq.Xe P v=-pq.top().Y9;pq.pop();yq.Wz J w:x0[v]Wa mv[w]&&--q6[w]Qs)pq.push({zm(w),-w});K3 yq;}CW Wg>yv(Q3){X8 yr(N,1)Y ks=N;W>yq;Yv ks>0&&Zr<qh){W>mw;Kt){K ok=W4 F U9 Wa yr[u]){ok=Zo Y6 Xj ok)mw.Wz Vy yw=-1;Jg:mw)if(U4==0){yw=v;Y6 Xj yw>=0){yq.Zk yw);yr[yw]=0;ks--;D}I my=mw[0]J v:mw)if(zm(v)>zm(my))my=v;X8 hc(N,0);hc[my]=1;S vb=zm(my),za=1;Kt)za+=Uk+vb*U4 J en=0;en<40;en Uz s=N,t=N+1;n6 d(N+2)U q5=0;Kt Vp w=Uk-vb*U4 X w>0){d.vr(s,v,w);q5+=w;}Yk w<0)d.vr(v,t,-w)J U9 Wa yr[u])d.vr(v,u,1e300)Kp f=d.vs(s,t)X q5-f<=1e-9*za)Y6 X8 q1=d.w4(s),he(N,0)U sp=0,so=K6 c2=0;Kt&&q1[v]){he[v]=1;sp+=Uk;so+=U4;c2++A!c2||so<=0)Y6 S nl=sp/so;if(nl<=vb*(1+V4))Y6 vb=nl;hc=he;}W>part=vl(hc)J v:part){yq.Wz;yr[v]=0;ks--;}Xj ks>0)Jg:vl(yr))yq.Wz Wq yq;Jh w5(Kv>&ka,Xx,Q3){Zh<ll>pd(N*N),mz(N)J Kk)Vu){ll uk=H 0LL,U4*jm[u]-hd[u]*Uk);pd[u*N+v]=uk;mz[v]+=uk;}Xp c3[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi S qg:c3 T Zr>qh)Y6 E jc=mz;E qw=Yy zg,Ul fg(Hb/pb-qg*S(jc[v])/B+0.04*U8/N;}K4 c4=Yy u){Vu)jc[v]-=pd[u*N+v];}K4 x2=kr(qw,c4)X q3(x2))Hc"joint",Q4(x2)});}}Wg>pe(L W1&w,I n,S sign){Xp INF=Z7;W1 u(n+1,0),v(n+1,0),w6(n+1);W>p(n+1,0),tx(n+1,0);X8 yx(n+1)J i=1;i<=n;i++){p[0]=i;I j0=0;fill(w6.Z3,w6.Ur,INF);fill(yx.Z3,yx.Ur,0);do{yx[j0]=1;I i0=p[j0],j1=Qw zi=INF;Xp*x3=&w[Zu)(i0-1)*n]J j=1;j<=n;j++Wa!yx[j]Vp kt=sign*x3[j-1]-u[i0]-v[j]X kt<w6[j]){w6[j]=kt;tx[j]=j0 A w6[j]<zi){zi=w6[j];j1=j;}}Ye<=n;j++Wa yx[j]){u[p[j]]+=zi;v[j]-=zi Wj w6[j]-=zi;j0=j1;}Yv p[j0]!=0);do{I j1=tx[j0];p[j0]=p[j1];j0=j1;}Yv j0);K3 p;}CW Wg>pf(S&jd P n=N+1;Xp c5=-1e7;W1 w(Zu)n*n,c5)Vc a++)F Wl<N;b++T!v5(Vq)D w[J7*n+b]=fg(Vq;}Yg{if(X1==0)w[Zu)N*n+v]=Ws(Xt==Wr)w[Zu)v*n+N]=0;}E p=pe(w,n,-1);W>fh(n)J j=1;j<=n;j++)fh[p[j]-1]=j-1;jd=0;Yr<n;a++)jd+=w[J7*n+fh[a]];W>c6(n,-1)K4 n7=[&](){fill(c6.Z3,c6.Ur,-1)Y c Ua s=0;s<n;s++Wa c6[s]<0 P x=s;Yv c6[x]<0){c6[x]=c;x=fh[x];}c++;K3 c;}Y eo=n7();Yv eo>1 Vp qf=-Z7 Y ba=-1,bb=-1;Yr<n;a++Vp wa=w[J7*n+fh[a]]J b=a+1;b<n;b++Wa c6[a]!=c6[b]Vp g=w[J7*n+fh[b]]+w[Zu)b*n+fh[a]]-wa-w[Zu)b*n+fh[b]]X g>qf){qf=g;ba=a;bb=b;}}}V0(fh[ba],fh[bb]);eo=n7();}W>ep;F x=fh[N];x!=N;x=fh[x])ep.Zk x)Wq ep;}HX Zs qb{W>p,q5;Zh<ll>PO,PP;ll qv=0,Gi=0,Ei=Qw ha=0,h7=0,qp=C;Zy pg(){ha=(Qo;qp=(kp+ha>=C)?(C/(kp+ha)):2.0 W0 xq(Ut&perm){p=perm;q5.Uh,0);PO.Uh+1,0);PP.Uh+1,0);je(0,Wr);qv=zv(p);ms(p,Gi,Ei);pg()W0 je(Yx,I c){Yn=a;k<=c Jo{q5[Qd]=k;PO[V3=PO[k]+hd[Qd];PP[V3=PP[k]+jm[Qd];}}S h5()Vs w0(ha)-Qu)qv*q0-0.002*h7 Vy at(W5)Vs(k<0||k>=N)?-1:Qd;}J8
q2{I xr=0,a=0,b=0,c=0,u0=0,u1=0,j=0;ll dC=0;};Y5 Zy jf(Yd,q2&m P Yz=Xy;I pa=Xs(a-1),x1=K7],xb=Q[b-1],y1=Q[b],yc=J9],nc=Xs(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wp)+(n2&M)+(n3&M))-Kz&M)Jf Qp);ll OA=Vk,PA=Vo,OB=Yj[c+1]Jm[b],PB=Yq[c+1]J4[b];Ui=OB*PA-OA*PB;}V5 qn(Jt=c-b+Ji(c7<=c8){V7)F y:x0[Xf]P q=Yw[y]X q>=b&&q<=c)G}}Ym{Yn=b;k<=c Jo F x:zx[Xf]P q=Yw[x]X q>=a&&q<b)G}}Yi}V5 ue(Jt=c-b+1;V7)if(k+c8>hi[Xf])G Yn=b;k<=c;k++Wa k-c7<lo[Xf])G Z qn(Xv;}Y5 Zy w7(Yc P*p=Hh+y,Km+y,p,Y1*x);V8 p,t,Y1*y);}Jq}Y5 Zy ul(Yd,q2&m Qm;I Wf],a=Xs(p1-1),b=Q[p1+1],c=Q[p2-1],d=Xs(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wp)+(n2&M)+(n3&M)+(n4&M))-Kz&M)+(o4&M)Jf Xw+(n4 Qp+(o4 Xw);ll OM=Yj[p2]Jm[p1+1],PM=Yq[p2]J4[p1+1];Ui=(hd[y]-hd[x])*PM+hd[y]*jm[x]+OM*jm[x]-hd[x]*jm[y]-OM*jm[y];}V5 jq(Yb Qm,Wf]J z:x0[x]P q=Yw[z]X q>p1&&q<=p2)G}F z:zx[y]P q=Yw[z]X q>=p1&&q<p2)G}Yi}V5 ku(Yb Qm,Wf]X hi[x]<p2||lo[y]>p1)G Z jq(Xv;}Y5 Zy ty(Yc){V0(Q[O],Q[Xy]);Jq}Y5 I yy(Xx T N<=1)Z 1;Zq r=X0;Zj hi32=Wy(r Ug,lo32=Wy r;I lim=(lo32<3435973837u)?R Wr,12):(Wr)Wq 1+V6(((Zq)hi32*Wy lim)Ug;}Ze Zh<W>>ze;Wg>yz,kv;Xo vt V,k9 V,qs X4,kb,w8,ph;Xl zw;Xo t9 X4,er;Ze ll d6 X4;Xl d7 V,m0 V;Y4 w9(){Uf{I l=0,n=0;ll a V;Wi(u!=v T uj(Vd||Xt<=U3)++l;Yk!uj(v,u)&&X1<V9)a[n++]=U4*jm[u]-hd[u]*Uk;}sort(a,a+n);ll*p=d6[u];p[l]=0;Ya<n;++k)p[l+V3=p[l+k]+a[k]Y x=d7[u]=H l,U3),y=m0[u]=R l+n,V9);ll x4=*min_element(p+x,p+y+1)J k=x;k<=y Jo Qd-=x4;}Uf F Zw v Uz l=H d7[u],d7[v]-1),r=R m0[u],m0[v]-1)X l>r){Q5=1e5;D}E f=Yy k){Z d6[u][k]+d6[v][V3;};Yv l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Ym r=m;}Q5=q0*f(l);}}Y4 kh(S t){kb=.72;w8=.55;ph=.48;zw=4;F Kk)Vu)qs[Y7=v5(Vd?Ka*t-V1(Vd-er*Q5:-1e9;F kw=0;kw<zw;Kx,Y9=qf;Ye<N;++j Vp q=kw%2?qs[j]Hk[j]X q>qf)Y9=qf,qf=q;Yk q>Y9)Y9=q A qf<-10)qf=Ws(Y9<-10)Y9=qf;S&x=kw%2?k9[i]:vt[i];x=.55*x+.45*(w8*Y9+(1-w8)*qf);}}}Y4 kx(Yd){F kw=0;kw<2;Kx;Ye<N;++j T Yw[kw%2?i:j]==1+Yw[kw%2?j:i]X5 q=kw%2?qs[j]Hk[j];qf=H q,qf)A qf<-10 X5&x=kw%2?k9[i]:vt[i];x=(x+qf)*.5;}}}Zs zd{W6 h9=24;using Row=array<Ub,h9>U zn,r,zq V,jr V,m1 X4,tz X4;S u2 X4,d V,a V;S js(J3,J2)Vs abs(zq[u]+1.-zq[v])/sqrt(1.+jr[u]+jr[v])W0 jg(Vp es Ua Zp{S qf=0;U7)qf=H qf,Ka);es+=qf;}r=1./H 1.,kp+.917*es);zn=Uo+38.*R.01,r)U fi V={},use V;Qk<6;t++){X2(use,N,0.)U0{E*b=tz[u]Y l=d7[u],h=m0[u]U qf=-1.e100;F Jr Vp c9=0.;if(t){F x:zx[u])c9+=1.-m1[x][j]J x:x0[u])c9+=m1[x][j+1];}b[j]=-2.65*d6[u][j]*q0/zn-2.0*c9-fi[j];qf=H qf,b[j])Kp z Ua Jr)z+=b[j]=exp(H-28.,b[j]-qf))J Jr)use[j]+=b[j]/=z;}Q8)fi[j]+=.66*log(.005+use[j])U0{S avg=0,et=0;Q8){m1[u][j+1]=m1[u][j]+tz[u][j];avg+=j*tz[u][j];et+=j*j*tz[u][j];}zq[u]=avg;jr[u]=H 0.,et-avg*avg);}}Uf{d[u]=a[u]=1;Yg{u2[Y7=Ws(qs[Y7<-100. X5 x=(Ka*r-V1(Vd-Kq-k9[v]-.19*Q5)/zn;u2[Y7=exp(Y8 x*14.-.47*js(Vd,-24.,14.));}}Yf<6;i++){Uf{S z=.0005;Yg z+=u2[Y7*a[v];d[u]=1./z Kp z V;X2(z,N,.0005)U0 Yg z[v]+=u2[Y7*d[u];Yg a[v]=1./z[v];}}Row fj(J3,J2)L{S g=Ka*r/zn,e=-V1(Vd/zn;S x=g+e-(Kq+k9[v])/zn,y=R 1.5,Q5/zn)U z=R 6.,js(Vd),zi=(zq[v]-1-zq[u])/N;S w=V9-U3+1,h=Xt-X1+1;S p=Y8 u2[Y7*d[u]*a[v],1e-11,.999999)U s=sqrt(jr[u]+jr[v]+1.)/N;S b=U2 abs(zi))U t[]={1.,g,e,x,R.0,x),H 0.,x-.12),y,sqrt(y),z,z*z*.1,zi,b,R w,h)/N,H w,h)/N,sqrt(R w,h)/N),s,(h-w)/N,log(p),p,sqrt(p),-log(1.-p),S(uj(v,u)),x*z,x*s}Kh==h9*Uc(S));Row q;Yf<h9;i++)q[i]=Ub(t Qg Wq q;}};HX
Zs t0{W6 big=268435456;W6 za=8192;I y3 V[512],x3 V,col V,Y9 V;I ma X4;Zy d8(L W1&jj,I n Wb pj=pe(jj,n,-1);Ya<n;k++Us=pj[V3-1;x3[u]=k;col[k]=u;}Yr<n;a Uz d9=Q9+x3[a]])J Wl<n;b++)y3[Q7=d9-Q9+x3[b]]);}Ya<n Jo{Yf<n;i Uz a=y3[i][k]X i==k||a>=big/2 Xb*d=y3[i];Ye<n;j++)d[j]=R d[j],a+y3[k][j]);}}Yr<n;a Uz qf=big,x4=Q9+x3[a]]);Ye<n;j++T j==x3[a]Xb v=x4-Q9+j])+y3[col[j]][a];ma[a][j]=v;qf=R qf,v);}Y9[a]=qf;ma[a][x3[a]]=-qf;}}Zy nd(L zd&eg,L Ub tz[]V,K mb P n=N+1;W1 jj(n*n,-big)J Z5{if(lo[i]Qs)jj[N*n+i]=Ws(hi[i]+1==N)jj[i*n+N]=0;Q8 Vp p=tz[Va X!p X5 x=(sv(Kb)*eg.r-V1(Kb)-.21*t9[Va)/eg.zn;S z=mb?.075*log(H 1.e-12,p)):x-.026*R 6.,eg.js(Kb));jj[i*n+j]=round(Y8 z,-9.,9.)*za);}}d8(jj,n);}}x5;LX Zs eu{ll qr X4,q6 X4;I q1 X4;Zy jg(){Yr<N;a++)Vn){ll qz=hd[a]*jm[k]-hd[k]*jm[a]Y s=(uj(a,k)||hi[k]<=lo[a])?-1:(uj(k,a)||hi[a]<=lo[k])?1:0;ll x4=s<0?0:s>0?qz:R 0LL,qz);qr[Kf=qz-x4;q6[Kf=-x4;q1[Kf=s;}}Zs ew{ll qg,card;I t1;};ew Jx()(Yp L{I l=H lo[a],lo[b]-1),h=R hi[a],hi[b]-1)Y yx=0,nl=0,nr=0;ll ga=qr[Q7,q V,z V X l>h||q1[Q7<0)Z{B,0,l};Vn)if(k!=a&&k!=b){ll v=q6[Kf+q6[b][k];ll w=qr[Kf+qr[b][k];K pre=q1[Kf<0||q1[b][k]<0||hi[k]<=l+1;K ex=q1[Kf>0||q1[b][k]>0||lo[k]>=h;if(pre&&ex)Z{B,0,l}X pre)ga+=v,yx++;Yk ex)ga+=w;Yk v<w)ga+=v,q[nl++]=w-v;Ym ga+=w,z[nr++]=v-w Vy q7=yx+nl;E pd=[&](ll*p,I n,I m)->ll{if(m<=0)Z Ws(m>n)Z B;if(m<n)Vh(p,p+m,p+n)Wq accumulate(p,p+m,0LL);};ll y4=q7>h?pd(q,nl,q7-h):pd(z,nr,l-q7)Wq{ga+y4,y4,Y8 q7,l,h)};}}y5;Zs eh{Ub p X4;S tw(I i,I j)Vs Y8 S(x5.ma[Va)/t0::za,-.46,.9)W0 jg(zd&c,K mb){c.jg();Yt S w[zd::h9]={-1.8319432,0.17749898,-0.21911044,-0.416854,-2.5525501,0.41011205,-1.7329466,-1.6434024,0.78913289,-6.1085592,0.0082294123,-2.682303,-0.67413209,0.2479025,1.0860938,3.4955096,0.0043030831,0.87597756,-2.92076,4.0758953,0.73000931,0.92285502,-1.0013323,24.156985}U0 U7 Wb r=c.fj(Vd U a=0.;Ya<zd::h9 Jo a+=w[k]*r[k];p[Y7=H 1.e-12,Wo-a)));}x5.nd(c,p,mb);y5.jg();}zd::Row fk(L zd&c,Yp L{S zh=p[Q7,l=log((zh+1e-9)/(1.000000001-zh))U d=tw(Vq,r0=tw(a,x5.x3[a]),r1=tw(x5.col[b],b)U x=(sv(Vq*c.r-V1(Vq-vt[a]-k9[b])/c.zn;S fl=0,fm=0,uf=0,ey=Ws(zh>.00015||d<.25 Wb w=y5(Vq;fl=U2 w.Kc/c.zn);fm=R.5,w.card*q0/c.zn);uf=U2(abs(c.zq[a]-w.t1)+abs(c.zq[b]-1-w.t1))/N);ey=1. Kp js=R 5.,c.js(Vq),v=U2 t9[Q7/c.zn)U t[]={1.,l,zh,sqrt(zh),d,R d,0.),H 0.,d-.086),S(x5.x3[a]==b),r0+r1,H r0,r1),R.12,d)*l,x,js,v,sqrt(v),ey,fl,fm,sqrt(fl),fl*x,uf,(hd[a]*jm[b]-hd[b]*jm[a])*q0/c.zn,log1p(100.*H 0.,d)),zh*fl}Kh==zd::h9*Uc(S));zd::Row y;Ye<zd::h9;j++)y[j]=t[j]Wq y;}}j4;Zs Pivotal{W6 z4=529;Ub jt X4;Zy xq(T!z4||N<50)Z;Ze zd eg;K alt=z4&16;j4.jg(eg,alt);Yt S coef[2][zd::h9]={{2.4572796,1.196304,0.10070751,-2.0729427,4.5232906,-3.080065,-2.3556483,-0.30988019,-1.5483145,0.94377489,-0.11571438,-0.0097086045,-0.047466726,1.042344,-0.40214253,-0.67021879,-0.94273622,0.84621128,0.19906967,-3.2604062,0.077666605,-1.4155578,-0.54191491,-0.80295963},{1.5341386,0.80143334,1.484511,-2.3419881,2.0328579,2.3302409,-4.623012,-0.28092811,-4.3238915,1.5938832,0.12569823,-0.24641236,-0.014719006,0.69116431,-0.23464324,-0.42383129,-0.64409251,0.79847967,-0.10251753,-3.0090597,-0.12490919,-1.5031146,-0.59070889,-0.99279029}}J Z5 Q8 Vp zh=j4.p[Va X!zh X5 p=zh;if(zh>.00003||j4.tw(Kb)<.16 Wb r=j4.fk(eg,Kb)U t Ua c=0;c<zd::h9;c++)t+=coef[alt][c]*r[c];p=Wo-t)Wx z4&512)p=Wo-r[1]+4*r[4])Wx z4&1024)p=Wo-r[1]+3*r[16])Wx z4&2048)p=zh;if(z4&4096)p=Y8 2.*p-zh,0.,1.)X z4
&8192)p=Y8.5-2.*r[4],0.,1.)A z4&8)p=sqrt(p)X z4&128)p=R.46,p)X z4&256)p-=zh;jt[Va=p;}}S qw(J3,J2)Vs z8?jt[v][u]:jt[Y7 W0 mc(S f,S za,Ub xs[]V T!(z4&1))Z;S a=(z4&32?.037:z4&64?.15:.086)*za*Y8(.945-f)*5.4,0.,1.)U0 Yg xs[Y7+=Ub(a*qw(Vd);}}xm;Y4 z9(){ze.Uh,{})Vc++a Wb&x3=ze[a]J Wl<N;++b)if(v5(Vq)x3.Zk b)Y qk=R 24,I(x3 Z2));partial_sort(x3.Z3,x3.Z3+qk,x3.Ur,Yy x,I y){Z qs[a][x]-kb*k9[x]>qs[a][y]-kb*k9[y];});x3.Vz(qk);}yz.assign(Zu)N*24,0);kv.Uh,0)Vc++a){kv[a]=V6 ze[a]Z2;Jy(ze[a].Z3,ze[a].Ur,yz.Z3+J7*24);}}Zs y6{I ql V[16];Zn char y7 V[16][16],xn V[16];Zy um(){F Z5 Ye<qk;j Uz n=0;Ya<qk;k++Wa ql[i][k]>=0&&ql[i][k]!=ql[Va)y7[Va[n++]=k;xn[Va=n;}}I y8(I i,I j,Zn y9 P n=xn[Va;Z n?y7[Va[(y9*n)>>8]:j Vy qk=0,vc=0;Zy gc(Yd){Vw)ql[X3]][vc]=Xs(Jn);vc=(vc+1)&15;qk=R qk+1,16);um();}};Ze y6 qj;Xl zr V,zu V;Xl wb V,ju V,na;Xl ez,u3;Xo e0,zh;Y4 vd(Kd T N<4)Z;Xo ev V,fn V;Yf+1<N;++i P a=X3],b=X3+1];ev[i]=sv(Vq*Xq Vm(Vq Y fo=0;Ye<X7;j++)fo+=qj.ql[a][j]==b;wb[a]=fo;ev[i]+=e0*(Uo+40*Xq)*fo/16.;fn[i]=ev[i];}na=0;wb[Q.W9]=0;Q8 Wa wb[j]<ez)ju[na++]=j;I e1=((Wr)*58)/100;Vh(fn,fn+e1,fn+(Wr))U thr=fn[e1]Y zb=0;Vw T Jn==N||ev[i]<thr||i-zb+1>=16||!Xa(16)){Yn=zb;k<=i;++k){zr[Xf]=i-k+1;zu[Xf]=k-zb+1;}zb=Jn;}}}Xl wc V,jo=0;Xo m2 V;Y4 pk(Yd){Ze pair<S,I>xl V;I n=0;Ya+1<Qf P a=Xf,b=Q[V3 U v=sv(Vq*Xq Vm(Vq;xl[n++]={v-H v,m2[a])-ph*k9[b],a};}jo=H 1,R n,N/10));Vh(xl,xl+jo-1,xl+n);Yf<jo;++i)wc[i]=xl[i].Y9;}Wh u4(Kd,q2&m,Zn qe=0){Zq r0=X0;Zj b0=Wy(r0 Ug,b1=Wy r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)P x=V6(((Zq)b1*Wy N)Ug,y;{Vi xb=Yw[wc[((b1 W7)*Wy jo)W7]],msk=-V6((jo!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vi px=Q[x];L Zj cs=R qe?qe:24u,Wy kv[px]);Zq r1=X0 Y u5=Ws(qe Kr&&(r1 Ug<1073741824u P v=qj.ql[px][Xa(X7)Q0 y=Xz;}Yk!cs||Wy(r1 Ug<687194767u)y=V6(((Zq)Wy r1*Wy N)Ug;Ym{Zj k1=1u+Wy(((Zq)Wy r1*cs)Ug Y m3=yz[Zu)px*24+Xa(V6 k1)];y=Yw[m3&0xFFFF];u5=m3 W7 A Wv Zq r2=X0 Y glim=(qe||Wy(r2 Ug<2576980378u)?R 6,N):N;I js=1+V6(((Zq)Wy r2*Wy glim)Ug;L K lt=x<y;K sd=(r2&1ULL)!=Ws(u5&&((r2>>40)&3ULL))sd=(u5==2)X qe&&((r2>>42)&7ULL)<3ULL P clen=sd?zr[Q[y]]:zu[px];js=clen Vy a1=sd?x+1:J5,x-js+1),b1p=sd?y:x+1,c1=sd?R Wr,y+js-1):y-1;I b2=sd?R x,y+js):H y+1,x-js+1);V2=0;O=lt?a1:y;Uu=lt?b1p:b2;Xy=lt?c1:x;jf(Xv;Yi}if(N>=3&&b1<1073741824u P p1=Xa(N),d=1+yy(qx),p2=p1+d;if(p2>=N)G V2=1;O=p1;Xy=p2;Uu=-1;ul(Xv;Yi}Zj rl=Wy(X0 Ug Y ji=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)ji=4+Xa(5)Y d=yy(qx),i=Xa(N);L K fw=(X0&1ULL)!=0;V2=0;O=fw?i:i-d;Uu=fw?i+ji:i;Xy=fw?i+ji+d-1:i+ji-Ji(O<0||Uu<=O||Xy<Uu||Xy>=N)G jf(Xv;Yi}V5 four(Kd,q2&m,I qo,I wd){Zq r=X0 Y x=Xa(N),y X(r&7)<2&&jo)x=Yw[wc[Xa(jo)]]Y u=Q[x]X(r&24)&&kv[u])y=Yw[yz[24*u+Xa(1+Xa(R 12,kv[u])))]Xu];Yk(r&32)Kr P v=Vx[Xa(X7)Q0 y=Xz Wj y=Xa(N)X Wv Yx=R x+1,y),c=H x+1,y)Y p=1+Xa(qo),q=1+Xa(qo)X(r&192)Qs)p=zr[Q[y]],q=zu[u]X((r>>12)&15)<(Zn)wd)q=p;I b,d;if(r&512){b=a;d=c;a-=p;c-=q Wj b=a+p,d=c+q;if(a<0||b>=c||d>N)K0;m.j=c;E n8=Vv P x=Xs(i-1),y=Xs(j-1),v=Xs(i),w=Xs(j)Hl(y,w),t=sr(x,w),z=Hm);};n8(a,c);n8(b,d);Ui=(Yj[d]Jm[b])*(Yq[c]J4[a])-(Yq[d]J4[b])*(Yj[c]Jm[a]);Yi}V5 we(Yb Qn;V7)Jg:x0[Xf]Wa Xz>=b&&Xz<d)G Yn=c;k<d Jo Jg:zx[Xf]Wa Xz>=b&&Xz<c)G Yi}V5 fp(Yb Qn;V7)if(k+d-b>hi[Xf])G Yn=c;k<d;k++Wa k+a-c<lo[Xf])J6 u6=d-c-(b-a)X u6)Yn=b;k<c;k++Wa k+u6<lo[Xf]||k+u6>hi[Xf])G Z we(Xv;}Y4 t2(Yc Qn;I wf V;E p=Wc;Jy(p+a,p+b,wf);Jy(p+c,p+d,Ki)Ux
+a+(d-c),p+b,(c-b)*Y1);Jy(wf,Ki,p+d-(b-a));Jy(Ki,Ki+(d-c),p+a);s.je(a,d-1);}V5 jh(Yb){Z V2==2?fp(Xv:V2==0?ue(Xv:ku(Xv;}Y5 Zy z6(Yc T V2==2)t2(Xv;Yk V2==0)w7(Xv;Ym ty(Xv;Uq)Qy jv(Yb,I fr,S qg=C T fr==0)Z-Qu)Ui*q0;Xp v=tv(s.ha,Xq,Qu)m.u0*0.001)-qg*Qu)Ui*q0-Qu)Qx*2e-6;Z(Uw+Ui>B&&Ui>0)?-Z7:v;}Xo pl(Kd,I fr Vp md=K6 c2 Ua it=0;it<4000&&c2<600;it++){Js,fr)X d<0&&isfinite(d)){md+=-d;c2++;}K3 c2?(md/c2)/0.9:1e-6;}Ze qb xt;Xo xu=-Z7;Y4 qm(Yd T Uw>B)Z;S f=s.h5(Wx f>xu){xu=f;xt=s;}}Y4 wg(Z0,Xx,Q3){qb pn=s;S T0=pl(s,qx,0),h3=T0,xa=C/h3,zb=Zr Zi long it=0;Uw>B;it++T(it&255)Qs Vp t=Zr Jc/H 1e-9,qh-zb);h3=T0*pow(1e-4,q9);xa=C/h3;}Js,0)X d<0&&U8>=w1(d*xa)W2!jh(Xv)D z6(Xv X Uw<pn.qv)pn=s;}s=Q4(pn);}Zs qd{W6 zf=1000000;K xo=Zo I q7=0,qt V={},hb V,xd V;alignas(32)Xg e2[528]{},e3[528]{},qs[528]{};Zy mc(Yd){Ya<Qf P&w=xd[Xf];w=Y8 w+(hb[k]?2:-1),4,20);}xq(s);Ya<Qf)qt[V3=qt[k]+hb[k];q7=qt[N];}Xl qy(J2,W5){Z H{0,X1-k,k-Xt})W0 vx(Yd,W5 P v=Xf;e2[k]=X1-k;e3[k]=k-Xt;qs[k]=xd[v];hb[k]=qs[k]*qy(v,k)W0 xq(Yd){Ya<Qf)vx(s,k)Vy zl(L q2&m)Vs q7?qt[Uv]-qt[O]:0;}using h4=Xr __attribute__((__vector_size__(16)));Qa me>K nd(I j9,I to,I sh,I&qz,me&xv)L{if(j9>to)Yi I i=j9;Ze L h4 id={0,1,2,3,4,5,6,7};h4 md{},yw{}K4 gd=[](L Xg*p){h4 v;V8&v,p,Uc v)Wq v;}Zi;i<=to;i+=8){h4 x=gd(e2+i)-Xr(sh),y=gd(e3+i)+Xr(sh);h4 d=x>y?x:y;d=d>yw?d:yw;if(i+7>to)d&=id<=Xr(to-i);h4 ve=d>Xr(8)X __builtin_memcmp(&ve,&yw,Uc ve))G md+=d*gd(qs+i);}qz+=md[0]+md[1]+md[2]+md[3]+md[4]+md[5]+md[6]+md[7]Wq!xv(qz);}Qa me>I zi(Yb,I pr,me xv)L{if(xo)Z 0;L Yh=Xy;if(V2==2 P j=m.j,d=c+1,z=-pr X!nd(a,b-1,d-b,z,xv)||!nd(j,c,a-j,z,xv)||!nd(b,j-1,d-j-b+a,z,xv))Z zf;Z z A V2 P X9[c],u=qy(x,c),v=qy(y,a)X H Vd>8)Z zf;Z qs[a]*u+qs[c]*v-hb[a]-hb[c]Vy qz=-pr;if(e3[a]+c-b+1>8||e2[b]+b-a>8)Z zf X!nd(a,b-1,c-b+1,qz,xv)||!nd(b,c,a-b,qz,xv))Z zf;Z qz W0 ki(Yb,I qz T xo)Z;Vi gf=q7;q7+=qz;L Yx=O,c=Xy;if(V2==1){vx(s,a);vx(s,c)Wj Yn=a;k<=c;++k)vx(s,k)X q7){Yn=gf?a:0;k<=(gf?c:Wr);++k)qt[V3=qt[k]+hb[k]X gf&&qz)Yn=c+2;k<=N Jo qt[k]+=qz;}}};Xo fi;Ze Xp wh=0.253,e4=1.29,mf=1.16;Ze Xp drop=2.4;Y4 ft(Yd,J3 P i=Wt,qk=Qw r=1./(Xm)U xl[24],za=0.002+100.0*Xq;I*x3=yz.data()+24*u;Jg:ze[u]P j=Xz,p=Xs(j-1)U e5=Ka*Xq Vm(Vd,lost=sv(p,v)*Xq Vm(p,v)Y dv=Uj(v,i+(i<j)),du=Uj(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Yj[j]Jm[Jn],pm=Yq[j]J4[Jn];dCv=U4*pm-Uk*om;dCu=om*jm[u]-pm*hd[u]Wj{ll om1=Yj[Jn]Jm[j+1],pm1=Yq[Jn]J4[j+1],om2=Yj[i]Jm[j],pm2=Yq[i]J4[j];dCv=om1*Uk-pm1*U4;dCu=hd[u]*pm2-jm[u]*om2 Kp e6=za*R 0.5,0.06*dv)+Y8 0.65*S(dCv)Hf)U e7=za*R 0.5,0.06*du)+Y8 0.65*S(dCu)Hf)Y m3=((e6<=e7?2:1)<<16)|v;S m4=p<0?0:lost-vt[p]U qw=e5-fi*Q5-ph*m4-(1-ph)*k9[v]*kb-R e6,e7)-za*(0.25*abs(i-j)/N)X p>=0)qw-=zh*za*(wb[p]/16.0)X v==ze[u].Xh())qw+=.35*za;S z=e5*r,reg=z-(k9[v]+Kq)*r,di=abs(Jn-j),fl=r*Q5 U pu=dCu*(r*q0),pv=dCv*(r*q0)U ps=Y8 R pu+.1*du,pv+.1*dv),-1.,3.)U j5=.29*R 8.,.2*R du,dv))-.74*U2.2*du)-.54*U2.2*dv)U jw=1.9*z+3.02*reg-1.16*H 0.,reg)-1.18*m4*r-1.37*U2 fl);jw+=j5-.4*R 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==ze[u].Xh());jw-=e4*(p>=0?wb[p]/16.:0.);jw-=mf*(.39*Y8 pu,-1.,3.)+.25*Y8 pv,-1.,3.)-.24*Y8 R pu,pv),-1.,2.)+.71*ps+.51*Y8 ps,0.,2.));qw=(1.-wh)*qw*(r*4.9)+wh*jw-drop*(Jn==j)X xm.z4&2)qw+=1.8*xm.qw(Vd Y k=qk++;Yv k&&xl[k-1]<qw){xl[k]=xl[k-1];x3[k]=x3[k-1];--k;}xl[k]=qw;x3[k]=m3;}}Xo ky(Yd Vp md=Jw;Vu)md+=abs(S(U4)*Yq[N]-S(Uk)*Yj[N])*q0;Z Y8 0.003*N/(md+0.1),0.45,4.0);}Xl u7 V[32],fu[25][32
];Ze Zj qa X4;Y4 fv(J3,Zn sh P cs=R sh,(Zn)kv[u]);Yf<32;++i P h=fu[cs][i];u7[u][i]=cs?yz[u*24+h]:u;}}Y4 fx(Zn sh){Yf<=N;i++)qa[i][N]=qa[N][i]=0;Yn=1;k<=24;++k Vp e8=0,g=K6 j Ua i=1;i<=k;++i)g+=C/i;Yf<k;++i){e8+=g/k;g-=C/(Jn);Yv j<32&&(j+.5)<32*e8)fu[k][j++]=i;}}F Kk){fv(u,sh)Qe)qa[Y7=(sr(Vd&Xn+((sr(Vd Xw<<19);}}Xl fy=2,GAP=6,fz=3;V5 e9(Kd,q2&m){Zq r=X0 Y u=U1 Zq(Zj(r))*N)Ug X I(r>>Ko(r W7 Xu)*na)W7];Yk(r&3)Qs&&jo)u=wc[((r W7 Xu)*jo)W7]Y id=0,x=Wt,e=u7[u][(r>>35)&31]Y v=e Xu;if(U1 r>>47)&7)<fy Kr){id=((r>>56)*X7)>>8;v=Vx[id]X v<0||Xs(x+1)==v){id=qj.y8(u,id,(r>>4)&255);v=Vx[id Q0}e=v Vy y=Xz X Wv K q6=x<y;K q1=((e W7)&&((r>>40)&3))?K(e Xw:K(r>>42&1)Y js=1+U1(r>>50 Xu)*GAP)>>14)X U1 r>>43)&7)<fz)js=q1?zr[v]:zu[u];{if(q1?(x+I(q6)<X1-8||x+I(q6)>Xt+8):(y-I(q6)<U3-8||y-I(q6)>V9+8))G Xj!(e W7)&&fy>I(r>>47&7)Kr P n9=id;js=Ji(q1){Yv y+js<N&&qj.ql[Q[y+js-1]][n9]==Q[y+js])++js Wj{Yv x>=js&&qj.ql[Q[x-js]][n9]==Q[x+1-js])++js;}}I z=q1?y+js:x+1-js;Yx=O=q6?R x+1,J5,z)):y;I b=Uu=q6?(q1?y:x+1):R x,H y+1,z))Y c=q6?H y,R N,z)):x+1;Xy=c-1;I i=a?K7-Ke,j=Q[b-1],k=J9-1],hc=K7],hb=Q[b],he=c==N?N:J9];Zj g=qa[i][hb]+qa[j][he]+qa[k][hc],h=qa[i][hc]+qa[j][hb]+qa[k][he];m.u0=I(g&Y3-I(h&Y3;Qx=I(g Qj(h>>19);Ui=(Yj[c]Jm[b])*(Vo)-(Yq[c]J4[b])*(Vk);Yi}Xl vy V[6],xc V,ne;Xo ra,j6;Ze Xg pt X4;Y5 I pw(Yd,Yx,I c Us=K7-1],v=J9-1],X9[c]Wq pt[u][y]+pt[v][x]-pt[u][x]-pt[v][y];}Y4 wi(Yd,J3 P a=Wt+1,n=0,k[6]X a<N)F z=0;z<kv[u];z Uz b=Yw[yz[24*u+z]Xu]Y d=abs(b-a)X!b||d<2 Xb v=Q[b-1],X9[b]Y hc=Uj(x,b)+Uj(y,a)Y B=Uj(u,b-1)+Uj(v,a-1)Y g=pw(s,Vq-I(ra*28000*Qu(d)/N+.16*R 9,R hc,B)))Wx n>=6&&g<=k[5]Xb t=R n,5);Yv t&&k Ks<g)k[t]=k Ks,vy[u][t]=vy[u]Ks,--t;k[t]=g;vy[u][t]=y;n=R 6,n+1);}xc[u]=n;}V5 rb(Q1,I qo,I wd Us=Vt(N),x=Wt+1 X!xc[u]||x>=N)J6 y=Yw[vy[u][Vt(1+Vt(xc[u]))]]X x>y)V0(x,y)X!x||x+1>=y)G Yx=0,b=0,c=0,d=Qw qf=-1e99;Ye<ne;j++){Zq w=Wm Y i=1+U1(w Ug*qo)Ug Y k=(w&15)<(Zn)wd?i:1+U1(w>>8 Xu)*qo)W7)Y hc=x-(w&16?i:0),he=y-(w&16?k:0),B=hc+i,hb=he+k X!hc||hc<0||B>=he||hb>=N Xb f=w&16?pw(s,hc,he):pw(s,B,hb);ll qv=(Yj[hb]Jm[B])*(Yq[he]J4[hc])-(Yq[hb]J4[B])*(Yj[he]Jm[hc])U q=f-qv*j6;if(q>qf)qf=q,a=hc,b=B,c=he,d=hb,Ui=qv A!a)K0;m.j=c;E vr=Vv P x=Qz,y=Q[j-1],v=X3],w=Q[j]Hl(y,w),t=sr(x,w),z=Hm);};vr(a,c);vr(b,d);Yi}Xo un[4096];Xl f2,f3;V5 fan(Q1,Ve rc,S&x6){Zq a=Wm,b=Wm Y u=U1 Zq(Zj(a))*N)Ug X I(a>>Ko(a W7 Xu)*na)W7];Yk!(a&3)&&jo)u=wc[((a W7 Xu)*jo)W7]Y i=Wt+1,e=u7[u][a>>35&31],v=e Xu;if(I(a>>46&7)<fy Kr){v=Vx[(a>>56)*X7>>8 Q0 e=v Vy j=Xz X i==j||i-1==j)G K q1=e W7&&(a>>40&3)?K(e Xw:K(a>>42&1)X q1?Uj(v,i-(i>j))>8:Uj(u,j-(i<=j))>8)J6 x=i==N?N:X3],y=!j?N:Q[j-1];ll q=Yj[j]Jm[i],p=Yq[j]J4[i]U r8=q0*qg*p,r9=q0*qg*q;I js=I(a>>43&7)<fz?(q1?zr[v]:zu[u]):1+U1(a>>50)*f3)>>14)Y mn=i<j?(q1?j+1:0):j+1,mx=i<j?(q1?N:i-1):i-Ji(mn>mx)G W5=q1?R mx,j+js):H mn,i-js);Zj l=qa[Y7,h=qa[u][x]+qa[y][v];Xp za=Xq*Uo;S th=1/xa,qf=K6 f4=-1;Qk<f2;t Uz w=k+(q1?t:-t)X w>mx||w<mn)w=q1?mn+t-1:mx-t+Ji(w<mn||w>mx)Y6 I o=w?Q[w-Ke,d=w<N?Q[w]:N;Zj ge=l+qa[y][d]+qa[o][x],pr=h+qa[o][d]Y dg=I(ge&Y3-I(pr&Y3,dr=I(ge Qj(pr>>19)U xw=un[b&4095]*th;S z=rc+dg*za-dr*2e-6-(Yj[w]Jm Qg*r8+(Yq[w]J4 Qg*r9+xw;if(z>qf){qf=z;x6=xw;f4=w;m.u0=dg;Qx=dr;Y6}b>>=12 A f4<0)G k=f4;O=R{Kb,k});Xy=H{Kb,k})-1;Uu=i+j+k-O-Xy-1;Ui=(Yj[k]Jm Qg*p-(Yq[k]J4 Qg*q;Yi}Xl wj,u8;Wh lift(Yc,qd&w,S xw,Vj,RNG&r P Yz=Uv;K qr=b-a<c-b;if(R b-a,c-b)>4||c-a<3)G Zq rd[8]={}K4&x3=qr?vw:v4;E vr=Yy v Wb*p=
&x3[v3*v]J z=0;z<v3;z++)rd[z]|=p[z];}Y l=qr?b:a,h=qr?c:b;Yn=qr?a:b;k<(qr?b:c)Jo vr(Xf)Y p V,t V,n=0,f=0;K jr=u8&&Vt(16)<u8;I kj=-1;F d=0;d<h-l;d Uz k=qr?l+d:h-d-1,x=Xf;K f5=rd[x>>6]>>(x&63)&1 X!f5&&jr&&k==kj){f5=W4 vr(x)A f5 T n>=wj)G t[n++]=x;if(jr&&((qr?zr[x]:zu[x])>1))kj=k+(qr?1:-1)Wj p[a+f++]=x A!n||!f)G if(qr){Jy(Q6+a,Q6+b,p+a+f);Jy(t,t+n,p+c-n)Wj{Je(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Jy(Q6+b,Q6+c,p+a+n)Vy dg=0,de=0,zi=-w.zl(m),u=Xs(a-1),v=u;ll po=Yj[a],dc Ua i=a;i<=c;i Uz x=i==c?Xs(c):p[i],y=Xs(i);Zj j=sr(u,x),k=sr(v,y);dg+=I(j&Xn-I(k&Xn;de+=I(j Xw-I(k Xw;u=x;v=y;if(i==c)Y6 I d=Uj(x,i)X d>8)G zi+=d*w.xd[x];dc+=(po-Yj[Yw[x]])*jm[x];po+=hd[x]A Uw+dc>B||dg*Un-de*2e-6-qg*dc*q0+xw<=qc*zi)G Jy(p+a,p+c,Q6+a);s.je(a,c-1);Uw+=dc;s.Gi+=dg;s.Ei+=de;s.pg();w.ki(s,m,zi);Yi}Xo uo[65536],ca,up;Xl re,cb;Wh f6(Q1,Ve qc,S&x6 P a=(jo&&Vt(4)Qs)?(Yw[wc[Vt(jo)]]+1)%N:Vt(N)Y ji=R N-a,Vt(16)<cb?zr[K7]]:1+Vt(re))Y b=a+ji,X9[b-1],dy=0,dz=N-ji;F i=a;i<b;i++Us=X3];dy=H dy,U3-i+a);dz=R dz,V9-i+a)J v:zx[u]Wa Xz<a)dy=H dy,Xz+1)J U6 Wa Xz>=b)dz=R dz,Xz-ji)A dy>dz)J6 l=Xs(a-1),h=Xs(b)K4 qw=Vv){Zj z=sr(Kb)Wq I(z&Xn*Xq*Uo-I(z Xw*2.e-6;}U kb=Kc*(Vo),cc=Kc*(Vk)U c0=qw(l,x)+qw(y,h)-qw(l,h)-kb*Yj[a]+cc*Yq[a];Zn zs=Wm Xu;S h3=ca/xa,ss=K6 q5=-1;S qf=c0+h3*up*uo[Wm Xu]-R 2.e-3,qc*8)J k=dy;k<=dz+ji;k++T(k>=a&&k<=b)||(k<a?k:k-ji)<dy||(k<a?k:k-ji)>dz Xb i=Xs(k-1),j=Xs(k)U z=qw(i,x)+qw(y,j)-qw(Kb)-kb*Yj[k]+cc*Yq[k]U nx=uo[(zs+k)Xu]*h3;if(z+nx>qf)qf=z+nx,q5=k,ss=nx A q5<0)G O=R a,q5);Xy=H b,q5)-1;Uu=q5<a?a:b;jf(Xv;x6=H 0.,ss);Yi}Xl gg,f7 V[12],nr V;Y4 zy(){F Zw v Uz n=Qw jp[12]U0{if(qs[Y7<-1e6 X5 x=qs[Y7-kb*Kq Y t=R 11,n)X n==12&&x<=jp[11])D Yv t&&x>jp Ks)jp[t]=jp Ks,f7[v][t]=f7[v]Ks,t--;jp[t]=x;f7[v][t]=u;n=R 12,n+1);}nr[v]=n;}}Xl u9;Xo kk,vf,wk;Xo m5,f8,f9,xe;Ze array<ll,3>bc[24];Xl zo;Xl gh,py;Xo m6;Xl nf X4;Xl cd,bd;Y5 Zy mg(W3,L q2&m,I qz T w.xo){z6(Xv;Z Vy*p=Hh+y,Km+y,p,Y1*x);V8 p,t,Y1*y)Vy gf=w.q7;w.q7+=qz;I zb=gf?K8[O]:0;ll o=Yj[O],r=Yq[O]J k=O;k<=Xy;k Uz v=Xf;E&z=fc[v];Xz=k;Yj[V3=o+=z.o;Yq[V3=r+=z.p;I l=w.e2[k]=z.e-k,h=w.e3[k]=k-z.l,b=w.qs[k]=w.xd[v];w.hb[k]=b*J5,H l,h));K8[V3=zb+=w.hb[k]A w.q7 T!gf)fill(K8+1,K8+O+1,0)X!gf)fill(K8+Xy+2,K8+N+1,zb);Yk qz)Yn=Xy+2;k<=N Jo K8[k]+=qz;}Uq);}Zs uq{I zz V[16],vc=0;K ju=Zo Zy jk(){Uf X2(zz[u],16,-1)U0 Qk<X7;t Uz v=Vx[t]X v>=0)zz[v][t]=u;}}Zs gi{I Kb,k;}Y rf(Yd,I g,gi*vu,I ej T!ju||X7<4)Z 0;Vi u=Jk,v=Q[g]Y m=0,l=0,r=0,pr[4],yq[4],t=vc;E gj=Vv,W5 T i<j?(k<i||k>j):(k>j&&k<i))vu[m++]={Kb,k};}X++vc>=X7)vc=0;E vr=Vv,I t P a=Qz,b=Q[j]Y h=i-1,k=j+1;h=J5,i-zu[a]),k=R N,j+zr[b]);gj(Kb,k);gj(Kb,h);};Yu ng=2;F z=0;z<X7;z++){t=(t+1==X7?0:t+1)Y a=zz[v][t],b=Vx[t]X a==u||b==v Xb i=a==-1?-1:Yw[a]+1,j=b==-1?-1:Yw[b]X i==-1&&j==-1)D K p=l<ng&&a!=-1&&i!=g+1,q=r<ng&&b!=-1&&j+1!=g;F x=0;x<l;x++Wa pr[x]==a)p=Zo F x=0;x<r;x++Wa yq[x]==b)q=false X(p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gj(g,j,i)X p){pr[l++]=a;vr(i,g,t)A q){yq[r++]=b;vr(g,j,t)A l>=ng&&r>=ng)Y6}Z m;}}z7;Zs Tide{I at=2048,rg[32768]Y jk(ll c,ll g,ll e)L{Zq t=c*Jl+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Z t>>49;}K ce(Yb,S kz)Vs at-rg[jk(Uw+Ui,s.Gi+m.u0,s.Ei+Qx)]<=32 W0 vg(Yd){rg[jk(Uw,s.Gi,s.Ei)]=++at;}}mh;Xl cf[24][3],ur[24][3];Zs Relief{S zt=0,be=0,z3,zn,vm,x4=0;Ub xs X4;Zy xq(){zt=0 W0 ki(Yd,S q9){z3=Un;zn=Xm U jc V;E bf=Yy u,J2){Zn e=qa[Y7
;Z Kq+k9[v]-(e&Y3*z3+(e Vb;};Ya<Wr Jo jc[k]=bf(Xf,Q[V3)Y x=Wr-H 1,N/32);Vh(jc,jc+x,jc+Wr)U h=jc[x]+.035*zn X!x4)x4=h;Ym x4+=.22*(h-x4);be=H.03*zn,x4);zt=.855;zt*=Y8.958-q9,0.,.16)*6.25;vm=.70*zn;Uf Yg xs[Y7=Ub(zt*Y8 bf(Vd-be,0.,vm));}Z4 S m7(I x,I y,I z,I hc,I B,I he)Vs xs[x][B]+xs[y][he]+xs[z][hc]-xs[x][hc]-xs[y][B]-xs[z][he];}Z4 S vr(Yb)L{if(!zt||V2)Z 0.;Yh=Xy;Z m7(a?K7-Ke,Q[b-1],J9],K7],Q[b],c+1<N?J9+Ke);}}kl;Zs cg{Zs Way{Xr a,b;I nh;J8 Ring{Way tx[2];};Ring mem X4;Zs m8{Xr Kb,x,y;};m8 vg(Yb,I g P l=O,c=Uu,h=Uv;I zl=g==l?h:g==c?l:c,us=g==l?c:g==c?h:l;Yx=Jk,b=Q[g],x=Xs(zl-1),y=Xs(us)Wq{(Xr)a,(Xr)b,(Xr)x,(Xr)y}W0 m9(m8 u T z8)V0(u.i,u.j),V0(u.x,u.y)K4&h=mem[u.i][u.j]Y n=2;W5=0;Yv k<n-1&&(h.tx[k].a!=u.x||h.tx[k].b!=u.y))k++Zi;k;k--)h.tx[k]=h.tx[k-1];h.tx[0]={u.x,u.y,mh.at}Vy ni(Yd,I g,uq::gi*ej,I tc P a=Jk,b=Q[g]K4&h=z8?mem[b][a]:mem[Q7 Y n=2;Jg=0;v<n;v++Wb q=h.tx[v]X!q.nh)Y6 I x=q.a,y=q.b;if(z8)V0(x,y)Y i=x<0?0:Yw[x]+1,j=y<0?N:Yw[y]X i==g||j==g)D E vr=Yy p,I q,W5 T p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Z;if(p<q?(p<k&&k<q):(k<=q||k>=p))Z;if(k==q||k==p)Z;ej[tc++]={p,q,k};}X j<N)vr(g,j,i);Yk i>0)vr(i,g,j);K3 tc;}}vn;Zs Memo{Zs Cell{Zn xl;I nh;Ub uf;}rh[65536];Zn t3(Yb){Zn x=Q[O]*509+Q[Uu],y=Q[Xy]*509+Q[Uu-1];Zn z=(Xs(O-1)+1)*509+Xs(Uv)+1;Z x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}ri;Xl km;Wh vz;W6 rj=5;Wh x7(W3,L q2&m,S uf,Vj,I zw T zw==zo)vz=false,km=8;Zn jk=ri.t3(Xv;E&bg=ri.rh[jk W7];Ub gk=uf;if(bg.nh&&bg.xl==jk&&mh.at-bg.nh<4800&&uf<=bg.uf+.024*xe)J6 pr=w.zl(m);bc[zw]={Uw,s.Gi,s.Ei}K4 no=[]V6{G}Y v=Hd,m,pr,no)X v==w.zf)G mg(s,w,m,v);uf-=v*qc;I gl[3]={O,O+Uv-Uu,Uv}Y g=-1;S t4=1e5;E ta=Yy k T k<=0||k>=N)Z;I x=Q[k-1],y=Xf Ja]U z=(e&Y3*Un-.002*((e>>19)*Uo)-vt[x]-k9[y]+Jv(x,y):0.)X z<t4)g=k,t4=z;}J t=0;t<3;t Uz k=gl[t];ta(k);cf[zw][t]=Xs(k-1);ur[zw][t]=Xs(k);}Yn=zw+1;k<=zo Jo Ye<3;j Uz x=cf[k][j]X x>=0&&Xs(Yw[x]+1)==ur[k][j])ta(Yw[x]+1)A g>0 Us=Jk,v=Q[g]Y vm=R kv[u],bd)Y n=R gg,nr[v])U qf=zw?-vf:0.,mi=Qw pz=zw?-vf-f8*xe:0.;S tb=zw?f9*xe:0.;q2 wl,p3;I rk=N,rm=N;L K ya=zw&&!vz;S Y9=qf,vh=0.;I k2=vm+n;I gm=k2?cd:K6 z0=0,ji=1;I a0=Jk,b0=Q[g];Zj pr=qa[a0][b0];uq::gi xn[64]Y tc=z7.rf(s,g,xn,rj);tc=vn.ni(s,g,xn,tc)J t=-tc;t<gm;t+=t<0?1:2 P z=vm==n?(z0>>1)+((z0&1)?vm:0):z0;I i=g,j=g;if(z<vm)j=Yw[yz[u*24+z]Xu];Ym i=Yw[f7[v][z-vm]]+1;I js=ji X++z0==k2)z0=0,++ji;if(t<0)i=xn[~t].Kb=xn[~t].j,z0=0,ji=Ji(i==j||i==j+1)D Yx=R Kb),b=H Kb)Y xi=i==g?a0:Qz,yi=i==g?b0:i==N?N:X3],xj=j==g?a0:j?Q[j-Ke,yj=j==g?b0:Q[j];Zj one=qa[xi][yj],two=pr+(i==g?qa[xj][yj]:qa[xi][yi]);ll po=Yj[i],pp=Yq[i],O2=Yj[j]-po,P2=Yq[j]-pp;I k0=i>j?H a+1,b-js):J5,a-js),k1=i>j?R b-1,a+js):R N,b+js)J q1=0;q1<(t<0?1:2);q1 Uz k=t<0?xn[~t].k:q1?k1:k0;if(k==a||k==b)D q2 h;I h6=h.a=R a,k),hb=H b,k),he=h.b=a+b+k-h6-hb;h.c=hb-Ji(h6==O&&hb-1==Xy&&he==gl[1]W2!w.xo&&(w.e3[h6]+hb-he>8||w.e2[he]+he-h6>8)Xb xk=k?Q[k-Ke,yk=k<N?Xf:N;Zj hc=one+qa[xj][yk]+qa[xk][yi],r7=two+qa[xk][yk];h.u0=I(hc&Y3-I(r7&Y3;h.u1=I(hc Qj(r7>>19);h.dC=(Yj[k]-po)*P2-(Yq[k]-pp)*O2;S yr=uf+h.u0*Un-.000002*h.u1-h.dC*Kc;I d=w.zl(h)U ch=Ws(kl.zt T yr+qc*d+.72*xe<=pz)D yr+=ch=kl.m7(xi,xj,xk,yi,yj,yk)A yr+qc*d<=pz Xb p=Hd,h,d,Yy z){Z yr<=qc*z+pz;}Wx p==w.zf||yr<=qc*p+pz X5 vo=uf+jv(s,h,1,qg)+ch;S kz=vo-qc*p;if(kz<=pz)D array<ll,3>xl{Uw+h.dC,s.Gi+h.u0,s.Ei+h.u1}Y ix=zw;Yv ix<=zo&&bc[ix]!=xl)ix++X ix<=zo W2 kz>0 T mh.ce(s,h,kz)||!qn(s,
h))D E cj=vn.vg(s,h,g)X zw&&km){--km;if(x7(s,w,h,p*qc,Uy(cj);Yi}}vn.m9(cj);mg(s,w,h,p);Yi}{E gn=Yy x,I y T x==N||y==N)Z 0.;S q=Kw Ja]Wq q-(e&Y3*Un+.002*((e>>19)*Uo)-Jv(x,y):0.);}U ej=H{gn(xi,yj),gn(xj,yk),gn(xk,yi)});kz+=R tb,m5*ej)X kz<=(ya?Y9:qf)Xb x=Q[h6],y=Q[hb-1]X gh-nf[x][y]<py)kz-=m6*xe;if(kz<=(ya?Y9:qf)||!qn(s,h)W2 kz>qf T ya)p3=wl,Y9=qf,vh=mi;qf=kz;wl=h;mi=vo;rk=x;rm=y;}Yk h.a!=wl.a||h.b!=wl.b||h.c!=wl.c){p3=h;Y9=kz;vh=vo;}pz=H pz,(ya?Y9:qf)-tb);}}Xj wl.b){cg::m8 tx=vn.vg(s,wl,g)X x7(s,w,wl,mi,Uy(tx);Yi}nf[rk][rm]=gh;if(p3.b&&!vz){vz=W4 cg::m8 tx=vn.vg(s,p3,g)X x7(s,w,p3,vh,Uy(tx);Yi}}}}q2 nj;nj.a=O;nj.c=Xy;nj.b=gl[1];nj.dC=-Ui;nj.u0=-m.u0;nj.u1=-Qx;mg(s,w,nj,-v);bg={jk,mh.at,gk};G}Zs bh{I pc=0,n V,zg V;Zy ki(Yd){++pc;Vn Us=Xf,v=Xs(k+1)X n[u]&&zg[u]==v)n[u]++;Ym n[u]=1,zg[u]=v;}}S zt(Yp Vs n[a]&&zg[a]==b?U2 S(n[a])/H pc,1)):0.;}}xp;Zs td{using fa=Zq;W6 M=3841,h2=8192,h9=12288,h1=4096;Zs Arc{Xr v,kj;J8 ck{I bj,ql;S jj;J8 Set{fa xl;I bk;ll xx;fa sig;J8 Map{Set jl[M+1]Y qk=K6 x3[h2]={};Xg Ud[4][h1],ql[4][M+1];Zy xq(){qk=0;memset(x3,0,Uc(x3));memset(Ud,0,Uc Ud)Vy vc(fa x){Zn g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yv x3[g]&&jl[x3[g]].xl!=x)g=(g+1)&(h2-1)Wq g Vy vr(fa x,fa sig=0 P&i=x3[vc(x)]X!i){i=++qk;jl[i]={x,-1,0,sig}J Wl<4;b++Wb&w=Ud[b][(sig>>(b*12))&(h1-1)];ql[b][i]=w;w=i;}K3 i;}}bl[2];ck rn[2][h9];Arc bm V[h9];Xg p[M]V;fa xl[512],kf[M],tag V,vp[M]Y n=K6 Jz=3840;S zb=0.283,ql=zb;td(){RNG r(93979)J z=0;z<512;z++){xl[z]=(Wm&~511ull)|z;if(z<505)tag[z]=Wm&~(fa(h1-1)<<((z&3)*12));}}Zy gc(Yd,S q9 T q9<ql||n>=Jz||n>=M-1)Z;Ue(Wc,N,p[n++]);ql+=(.985-zb)/Jz W0 te(Z0,S ve,I xy=0,S qg=1.){Ue(Wc,N,p[n])Y r=n+1-xy;X2(kf,r,0);X2(vp,r,0);Map*x=bl,*y=bl+1;ck*u=rn[0],*v=rn[1];x->xq();x->jl[x->vr(0)].bk=0;u[0]={N,-1,0}U z3=Xq*Uo;S qf=V4;I end=-1,nk=-1;S x6=0;E w=[&](Yp{Zj h=qa[Q7 Wq(h&Y3*z3-(h Vb;}Y by[M];Vn Hi y->xq();Ye<r;j Uz v=p[j+xy][k];kf[j]^=xl[v];vp[j]^=tag[v];by[j]=y->vr(kf[j],vp[j])Vy q=K6 n9=Xf,zh=k?Q[k-Ke;x6+=w(zh,n9)Jm[k]*jm[n9]*q0*qg;F h=1;h<=x->qk;h++){Set&j9=x->jl[h]X j9.bk<0)D F Wl<4;b++)F t=y->Ud[b][(j9.sig>>(12*b))&(h1-1)];t;t=y->ql[b][t]){fa qz=j9.xl^y->jl[t].xl;I z=qz&511 X(z&3)!=b||z>=N||qz!=xl[z]||lo[z]>k||hi[z]<k X5 vo=-1e30;I arg Ua i=j9.bk;i>=0;i=u[i].ql Vp f=u[i].jj+w(u[i].bj,z)X f>vo)vo=f,arg=i;}vo-=j9.xx*jm[z]*q0*qg;Set&to=y->jl[t];to.xx=j9.xx+hd[z]X q>=h9)D bm[k][q]={(Xr)z,(Xr)arg};v[q]={z,to.bk,vo};to.bk=q;if(t==by[r-1]P zg=k+1<N?Q[V3:N;S f=vo-x6+w(z,zg)-w(n9,zg)X f>qf)qf=f,end=k,nk=q;}++q;}Xj!q)Y6 V0(Vd;V0(x,y)A end<0)Z;E yb=Q;Yn=end;k>=0;k--Wb a=bm[k][nk];nk=a.kj;yb[k]=a.v A q3(yb)&&w2(yb)>s.h5()+V4 T zv(yb)<=B)s.xq(yb),Vr Yk qg<2.5&&Zr<ve)te(s,ve,xy,qg==1.?1.5:2.5);}}};Ze td wm;Zs Flow{Zq tf V[8]={};Xg kj V={},ps V={}Y tg=Qw mg=1.,nov=1.,wn=1.,wo=-1.;Zy yd(Yd,S qu P dif=0,vr=0,y3=0;Vn Us=Xf,v=k==Wr?N:Q[V3;Zq&x3=tf[u][v/64],h=Um(v&63);dif+=v!=kj[u];vr+=!(x3&h);x3|=h;y3+=R 12,abs(ps[u]-k));ps[u]=k;kj[u]=v A++tg==1)Z;S z=dif+.03*N;mg+=.2*Qu(dif)/N-mg);nov+=.2*(vr/z-nov)U bn=Y8 y3/(9.*z)-(1.23-.46*qu),-.55,.55);wn=exp(0.5625*bn)U go=nov;if(wo<0&&qu<kk&&qu>=.18&&go<0.07){wo=qu;kk=qu;}}}vs;Zs bo{I z4=1,gp=12,ro=5;I rp=2048,wd=5;S bp=.35,zb=.28;Zs bq{ll qv;S xl;I tw,kz,bf,qz;J8 List{bq a[16]Y n,u2;Zy put(bq q P j=n++;Yv j&&a[j-1].xl<q.xl)a[j]=a[j-1],--j;a[j]=q;}J8 np{q2 m;I mid=0,qz=Qw qw=0,xl=0;};Xo gq(S amp,Zn y9,J3,Ul amp*uo[((y9^Zn(u*509+v)
)*0x9e3779b9u)W7];}K gr(Yd,L qd&w,I h,Vj,S xw,S nq,Zn y9,np&yb){List q6[41],qr[41]Y ti[2]={};Xp z3=Xq*Uo;L K cl=kp+s.ha>=1.;Vi f=Q[h-1],t=Q[h];Zn x4=qa[f][t]J q1=0;q1<2;q1 Uz n=q1?N-h:h;E gs=q1?qr:q6;F kc=0;kc<=R n-1,gp);kc Uz i=q1?h+kc:h-kc;J3=q1?X3]:Qz X Uj(u,h-1+q1)>8||(!kc&&z4==2))D E&q=gs[ti[q1]];q.n=0;q.u2=u X!kc)q.put({0,0,h,0,0,0});Ym F ji=1;ji<=R n-kc,ro);ji Uz c=q1?i+ji:i-ji;q2 m;O=q1?h:c;Uu=i;Xy=(q1?c:h)-1 X!qn(Xv)Y6 I qz=Hd,m,w.zl(m),[]V6{G}Wx qz==w.zf Xb p=c?J9-Ke,d=c<N?J9]:N;Zn pr=qa[p][d]+qa[Qz][X3]];Zn jw=q1?qa[p][t]+qa[Qz][d]:qa[p][X3]]+qa[f][d]Y g=I(jw&Y3-I(pr&Y3,r=I(jw Qj(pr>>19);ll cm=(Yj[Uv]Jm Qg*(Yq[i]J4[O])-(Yq[Uv]J4 Qg*(Yj[i]Jm[O]);q.put({cm,g*z3-r*.000002-cm*Kc-qz*qc,c,g,r,qz})A q.n)++ti[q1];}}Yr<ti[0];a++)F Wl<ti[1];b++Wb&x=q6[a]K4&y=qr[b]Y u=x.u2,v=y.u2 X(u==f&&v==t)||(z4==3&&u!=f&&v!=t))D Zn e=qa[Y7 Y g=I(e&Y3-I(x4&Y3,r=I(e Qj(x4>>19)U zq=g*z3-r*.000002+xw;S wp=gq(nq,y9,Vd U p4=Qt;Yf<x.n;i++Wb&l=x.a[i]X cl&&l.xl+y.a[0].xl<p4)Y6 Ye<y.n;j++Wb&z=y.a[j]X cl&&l.xl+z.xl<p4)Y6 q2 m;O=l.tw;Xy=z.tw-1;Uu=Wt+1;m.j=Xz;m.u0=g+l.kz+z.kz;Qx=r+l.bf+z.bf;Ui=l.qv+z.qv;I qz=l.qz+z.qz;S d=Qi,1,qg)-qc*qz;if(d+xw<=0 X5 q7=d+xw+wp;if(q7>yb.xl)yb={m,h,qz,d,q7},p4=Qt;}}K3 yb.mid!=0;}Y4 tj(W3,L np&yb Wb&m=yb.m;I h=yb.mid;E b=Q6 X Uu<h)rotate(b+O,b+Uu,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uv);Jq Uq);w.ki(s,m,yb.qz);}K rq(W3,RNG&r,Ve qc P h=1+Vt(Wr)X jo&&Vt(8)<wd)h=R Wr,Yw[wc[Vt(jo)]]+1);np a;Zn y9=Wm X!gr(s,w,h,Wk,un[y9&4095]/xa,bp/xa,y9,a))G tj(s,w,a)X!w.q7)Vr Yi}};Y4 kd(Yd){Yr<N;++a){m2[a]=-1e9;F c:ze[a])m2[a]=H m2[a],sv(a,c)*Xq Vm(a,c)-ph*k9[c]);}}Y4 gt(W3,Zn qe){z8=!z8;V0(hd,jm);V0(zx,x0);V0(v4,vw);Je(yt.Z3,yt.Ur)J Z5{I l=lo[i];lo[i]=Wr-hi[i];hi[i]=Wr-l;fc[i]={I(hd Qg,Qr};V0(vt[i],k9 Qg;xc[i]=0;Ye<i;j++){V0(SR[i*N+j],SR[j*N+i]);V0(pt[Va,pt[j]Qg;V0(t9[Va,t9[j]Qg;V0(qs[Va,qs[j]Qg;V0(nf[Va,nf[j]Qg;}}Qk<X7;t Uz a V;X2(a,N,-1)U0{J2=Vx[t]X v>=0)a[v]=u;}Uf Vx[t]=a[u];}qj.um()K4 rr=[&](qb&x){Je(x.p.Z3,x.p.Ur);x.je(0,Wr);};V0(zr,zu)X xp.pc){bh fn{};fn.pc=xp.pc;X2(fn.zg,N,-1)Vc a Uz b=xp.zg[a]X b>=0)fn.zg[b]=a,fn.n[b]=xp.n[a];}xp=fn A vs.tg P pr V;X2(pr,N,N)Vc a++){pr[vs.kj[a]]=a;vs.ps[a]=Wr-vs.ps[a];}Ue(pr,N,vs.kj)Vc a++){vs.tf[a][N/64]&=~(Um(N%64))J Wl<a;b++Wb&x=vs.tf[a][b/64]K4&y=vs.tf[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Um(b%64),y^=Um(a%64);}}}rr(s);rr(xt);w.xq(s);Vn)K8[V3=K8[k]+w.hb[k];Yf<K9;i++)Je(wm.p[i],wm.p[i]+N)Y cn V,co V;Uf{Yx=U3,b=V9 J v:zx[u])a=H a,Xz+1)J U6)b=R b,Xz-1);cn[u]=a;co[u]=b;}Xp m7=.47,dis=.65,qv=.72;Uf U7 P i=Wt,j=Xz;E tk=[&](Yx,W5,I d P q5=k-(d<k)U gu=S((Yj[k]Jm[d])*jm[a]-(Yq[k]J4[d])*hd[a])*q0;I js=J5,H cn[a]-q5,q5-co[a]))Wq qv*Y8 gu,-.4*xe,2.*xe)+dis*xe*U2.24*js);}U fl=R tk(u,j,i),tk(v,Jn,j));qs[Y7=Ka*Xq-V1(Vd-.075*Q5-m7*(fl+xe*.55*abs(i-j)/N);}kx(Hn);kd(s);pk(s);}W6 ut=32,tl=5;Yt S t5=.29,br=1.3;Wh arch(W3,RNG&r,Ve qc Us=Vt(N)X jo&&Vt(3)Qs)u=wc[Vt(jo)]Y v=u7[u][Vt(32)]Xu;if(Vt(3)Qs&&nr[u]){v=u;u=f7[v][Vt(R nr[v],5))]Vy b=Wt+1,c=Xz X b+2>c)J6 l=R b,1+Vt(tl)),q=R N-c,1+Vt(tl)Wx Vt(2))l=zu[u]X Vt(2))q=zr[v]Y a=b-l,d=c+q;if(a<0||d>N)J6 dy=H{b+1,U3-4,X1-5}),dz=R{c-1,V9+6,Xt+5}Wx dz<dy)G ll h6=Vk,y2=Yj[d]Jm[c],r8=Vo,r9=Yq[d]J4[c]Y X9[d-1],i=a?K7-Ke,j=d==N?N:Q[d],f=Q[b],t=J9-1];Zn vr=qa[i][f]+qa[t][j]+qa[Y7;Zn sub=qa[i][x]+qa[u][f]+qa[t][v]+qa[y][j]U wf=br/xa;S qf=0;bo::np yb;F h=dy;h<=dz;h Uz k=Q[h-1],z=Q[h];Zn hc=vr+qa[k][x
]+qa[y][z],B0=sub+qa[k][z];q2 m;Jj=b;m.j=c;Xy=d-1;m.u0=I(hc&Y3-I(B0&Y3;Qx=I(hc Qj(B0>>19);Ui=(Yj[h]Jm[b])*r8-(Yq[h]J4[b])*h6+(Yq[c]J4[h])*y2-(Yj[c]Jm[h])*r9;S vh=un[Wm&4095]*wf;S gv=m.u0*Xq*Uo-Qx*2.e-6-Ui*Kc+vh;if(gv+qc*w.zl(m)<=qf)D q2 p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;E no=[]V6{G}Y q6=Hd,p,w.zl(p),no)X q6==w.zf Xb qr=Hd,p2,w.zl(p2),no)X qr==w.zf X5 qz=Qi,1,qg)+vh-qc*(q6+qr)X qz<=qf||!qn(s,p)||!qn(s,p2))D qf=qz;yb={m,h,q6+qr,qz,qz}A!yb.mid)G bo::tj(s,w,yb)X!w.q7)Vr Yi}Zs Drift{Xr lag[32]V;I at=Qw bt=-1;S yd(Yd,I n,S nt,I kq,S p5,S kb P uu=0,jk=at++%n;F Z5{J3=X3],v=Xs(Jn);uu+=lag[jk][u]!=v;lag[jk][u]=v A at<=n)Z 1.;S uv=(uu+.05*N)/(kq+.05*N)U n9=(N*(1.-exp(-p5*8192*n*.46/N))+.05*N)/(nt+.05*N)U ey=Y8 uv/n9,.35,2.5)X bt<0)bt=ey;bt+=.17*(ey-bt)Wq pow(bt,kb);}}bv;Zs Purse{S c V,p V,rs V,bb V;Zy jw(){Ue(vt,N,rs);Ue(k9,N,bb);Ue(vt,N,c);Ue(k9,N,p)W0 bw(){Ue(rs,N,vt);Ue(bb,N,k9)W0 gw(Yd Vp u6=.05;S wh=.92;S rt=.1;F i=1;i<N;i++Us=Qz,v=X3];Zn q=qa[Y7 U gx=(q&Y3*Un-(q Vb;S err=gx-c[u]-p[v]U d=u6*Y8 err,-xe,xe)U r=.5;c[u]+=r*d+rt*u6*(rs[u]-c[u]);p[v]+=(1.-r)*d+rt*u6*(bb[v]-p[v])Kp y Ua Z5{vt[i]=rs[i]+wh*(c[i]-rs Qg+y*.5;k9[i]=bb[i]+wh*(p[i]-bb Qg+y*.5;}}}p6;Zs Filter{S p7=-0.9926;K mj(Yb,S gv,S xw,S q9,Ve mk,K paid,L qd&w,S qc T gv+xw<mk-1.78*xe)G E jc=Vv T i<0||j==N)Z 0.;I x=X3],y=Q[j];Zn q=qa[x][y]Wq(Kw-(q&Y3*Un+(q Vb)/xe;};Yh=Uv;S d0=jc(a-1,b),d1=jc(b-1,c),d2=jc(c-1,a)U h=H{d0,d1,d2}),g=d0+d1+d2-h-R{d0,d1,d2})U q=(gv+xw)/xe;S xl=(0.37025)*(1.)+(0.1487)*(q9)+(1.2146)*(1./(xa*xe))+(0.09235)*(U2 xw/xe))+(0.4611)*(R 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Y8 Ui*Kc/xe,-1.,1.))+(-0.46725)*Qu(q9>=kk))U p0=jc(a-1,a),p1=jc(b-1,b),p2=jc(c-1,c);xl+=(1.4348)*(H{p0,p1,p2}));xl-=(0.273175)+.9926;K bx=xl>=p7;p7=Y8 p7+.0022*(bx-(.72*(.45+q9))*paid),-6.,2.)Wq bx;}}nu;Y4 gy(Z0,Xx,Q3,S bp=C,S mu0=Jw T bp>.5&&N>=50)kh(We);p6.jw();kl.xq()U p8=.12;Xp ru=0.11,bz=1,b3=0.982,CH=0.059,fade=.058;Vi z4=1,qo=4,wd=6;Xp gz=1.82,t6=.35,pEnd=0.747;ne=2;ra=.6;S qq=1./pb;j6=29000/(qq*100+.002);Vw){xc[i]=0;Ye<N;++j)pt[Va=I(j6*(qq*sv(Kb)-V1(Kb)));}j6*=q0;Xp rw=0.874,f4=1.4,rho=.27,vb=.05;S bt=-1;I g0 V;F Z5 g0[X3]]=Xs(Jn)Y jt=8;Vi rx=256;ca=1.18;up=1;re=7;cb=5;if(N>=50)for(S&d:uo Vp u=(Xa(1048576)+.5)/1048576.;d=-log(-log(u));}m5=.82;f8=.34;f9=.7;xe=Xm;u9=12;wk=1.63;cd=30;bd=5;kk=.039;Xp g1=0.76,ry=1,nw=1.5;Vi fo=8;m6=.30;py=3;Xp rz=2.52;gg=bd;if(gg&&N>=50)zy()U qu=0;Xp ramp=rz*1.875,cp=.018;Vi r3=7;wj=4;u8=6;f2=4;f3=GAP;Yf<4096;i++)un[i]=-log((i+.5)/4096.);ez=13;u3=4;fy=2;GAP=6;fz=6;e0=1.5;zh=.06;fi=.05;L K b4=N>=20,q8=bp>0.5;if(q8){X7=qj.vc=0;X2(zr,N,1);X2(zu,N,1)Kp za=0.001+38.0*R 0.01,Xq)U T0=b4?za*(q8?0.38:0.135):bp*pl(s,qx,1)U Tend=b4?za*0.055:T0*1e-4;S xa=C/T0,adj=Jw;long zg=Qw zb=Zr,g2=C/H 1e-9,qh-zb);Vr long xf=0,zj=0;qd j5;qb r4;S vv=-Z7 Y r5=0 Zi L E&x3:x0)r5+=I(x3 Z2);L Zn qe=N<50?0u:(4*r5<N?6:13);Vi fq=15-z4;if(qe)fx(qe);K p9=Qb&&Uw<=B;if(p9){X2(j5.xd,N,4);j5.xq(s);j5.xo=W4 Uf if(U3||V9!=Wr)j5.xo=Zo}S ye=C;I z2=0;Xp pd=(Qb)?ky(s):Jw;S qc=Jw,qg=C;E k3=[&](){p9=false X!Qc)Z;E p=jb(Q)X q3(p)&&zv(p)<=B)s.xq(p);Ym s=xt;Qc=0;Vr}Y yf=0,mid0=0,r6=Qw uw=.625;S tn=.385;constexpr S sens=.92,b5=1.1,b6=.28;Yu tau=15;Ze bo ny;RNG b7(qx.s^0xabb195c18ULL)Zi;;zj++T(zj&255)Qs Vp t=Zr;gh=1+py+I(zj>>10)Jc*g2;qu=q9;u9=q9<.44?12:12;jt=q9<.42?10:11;fy=3+(q9<.45?-1:1)*Ji(p9&&q9>=tn&&q9<.956
&&!(zj&16383)){tn+=.25;p8=q9;p6.bw();gt(s,j5,qe);z7.jk();p6.jw();vv=-1e20;E b8=[](E x3 P kj V;X2(kj,N,-1)J Z5 if(x3[i]>=0)kj[x3[i]]=i;Ue(kj,N,x3);};b8(g0);Ya<R tau,bv.at)Jo b8(bv.lag[k])A p9&&q9>=p8){p8=q9+.052;if(q9>=.12&&q9<.959){kl.ki(s,q9);xm.mc(q9,xe,kl.xs)Wj kl.zt=0. A p9&&q9>=t5&&!(zj&(ut-1)))Ye<H 1,256/ut);j++)xf+=arch(s,j5,qx,xa,Wk)X p9&&ny.z4&&q9>=ny.zb&&q9<.982&&!(zj&(ny.rp-1))&&ny.rq(s,j5,b7,xa,Wk))++xf;if(Qb&&q9>=.08+xp.pc*.15)xp.ki(s)X Qb&&!(zj&16383))vs.yd(s,q9)X Qb T!K9&&q9>=wm.ql){p6.bw();kh(Xq);kx(Hn);p6.jw();}wm.gc(s,q9)A Qb&&q9>=uw&&q9<.975&&!U5){uw+=.085;qb b=xt;S f=xu;wm.te(b,qh,J5,K9-960)Wx xu>f+V4&&xu-s.h5()+qc*Qc>(qg-1)*(xt.qv-Uw)*q0){s=xt;if(p9){Qc=0;j5.xq(s);}}Xj N>=20&&(zj&16383)Qs T!zj||(zj&Xn==0)kd(s);pk(s)A qe T q9>=.03 T!(zj&4095))p6.gw(s)A Ku)vd(s,qx)X q8&&(zj&4095)Qs Vp f=s.h5(Wx f>vv){r4=s;vv=f A(zj&(z7.ju?32767:Xn)Qs T z7.ju&&X7==16 T!(yf%8))qj.vc=12+r6++%4;Yk!(yf%2))qj.vc=6+mid0++%6;Ym qj.vc=yf/2%6;}yf++;qj.gc(r4);z7.jk();vv=-Z7;}Xj(zj&511)Qs Us=U1 zj>>8)%N);ft(s,u);ft(s,(u+1)%N);wi(s,u);wi(s,(u+1)%N);fv(u,qe);fv((u+1)%N,qe)A q8)qg=C+t6*pd*H Jw,C-q9/pEnd);Yk mu0>Jw)qg=C+mu0*H Jw,C-1.2*q9)A p9 Vp u=q9/b3;if(u>=C)k3();Ym{if(zj&&!Qc)++z2;if(zj&&Ku){ye=Y8 ye*exp(.10*(CH*.18-z2/32.0)),.04,4.0);z2=0 X!j5.xo&&(zj Xu)Qs)j5.mc(s);}qc=za*.075*.25*ye*pow(2.0/.075,u*u);}Xj b4&&zj&&Ku Vp rate=(xf-zg)/8192.0;S decay=qe&&q8?fade:0.01;S p5=gz*(qe?1.2:C)*(q8?0.019:0.003)*pow(decay,q9*(1+ru*(1-q9))*bz)Y yg Ua Z5{I&h=g0[X3]],v=Xs(Jn);yg+=h!=v;h=v Kp nt=N*(1-exp(-f4*p5*8192/N))U uv=yg/(nt+.02)X Qb){uv*=vs.wn;if(q9>=b6)uv*=b5*bv.yd(s,tau,nt,yg,p5,sens)A bt<0)bt=uv;bt+=(uv-bt)*rho;S u6=Y8-vb*log(.025+rw*bt+(1-rw)*rate/(p5+1e-6)),-.06,.06);adj=Y8 adj+u6,-1.8,C);zg=xf;}xa=C/(T0*pow(Tend/T0,q9)*exp(adj));}vf=wk/xa;q2 m;S x6=-Ji(qe&&zj%rx==0 T!f6(Wd,xa,qg,p9?qc:0,x6))D}Yk qe&&(qx.s>>60)<(Zn)z4 T!((qx.s&7)?rb(Wd,qo,wd):four(Wd,qo,wd)))D}Yk qe&&U1 qx.s>>60))<z4+fq T V6(qx.s>>48&15)<jt T!fan(Wd,xa,Wk*R 10,Qc),x6))D}Yk!e9(Wd))D}Yk!u4(Wd,qe)X5 d=Qi,1,qg)X p9){d+=kl.vr(Xv Y pr=j5.zl(m)U xw=Jd;E b9=[&]Qu mk T V2||qu<cp)Z;S wq=xw*(rz+qu*qu*ramp)X qu>=kk+.01&&d+wq<=mk&&U1 qx.s>>34)&15)<fo T d+wq+nw*xe<=mk&&d+xw+1.78*xe<=mk)Z;E jc=[&](Yx,I b T a<0||b>=N)Z 0.;I X9[b]Ja]Wq Kw-(e&Y3*Un+(e Vb;}U ej=H{jc(O-1,Uu),jc(Xy,O),jc(Uu-1,Uv)});wq=ry*wq+g1*ej A nu.mj(s,m,d,xw,qu,xa,qg,mk,d+wq>mk,j5,qc)&&qn(Xv){zo=qu>=kk?u9:Ws(x7(s,j5,m,d+xw,Wk,zo)){mh.vg(s);++xf X!Qc)Vr}}}X d+xw+qc*pr<=0){b9(0);D}E xv=Yy x){Z d+xw<=qc*x;}Y qz=j5.zi(s,m,pr,xv)X qz==qd::zf||xv(qz)T!V2&&qu>=cp P z0=Q[O],z1=Q[Uu]Y ga=j5.xo?0:j5.qs[O]*j5.qy(z0,O+Uv-Uu)+j5.qs[Uu]*j5.qy(z1,O);b9(qc*(ga-pr));}D}if(mh.ce(s,m,d+xw-qc*qz)W2!(V2==2?we(Xv:V2?jq(Xv:qn(Xv)T!V2&&I(qx.s>>50&15)<r3&&lift(s,m,j5,xw,Wk,qx)){xf++X!Qc)Vr}D Xj!V2){K done=Zo if(qu>=kk&&qu<=.953&&d<qc*qz){zo=u9;done=x7(s,j5,m,qc*qz,Wk,zo)A!done)mg(s,j5,m,qz)Wj{z6(Xv;j5.ki(s,m,qz);}mh.vg(s)Wj{if(d<0&&d+(Jd)<=0 W2!jh(Xv)D z6(Xv;}xf++X!Qc&&(d>0||p9||qg!=C)&&Uw<=B)Vr}p6.bw();k3();Vr jo=0;}Ze uint16_t jx X4;Xl zk=0;Y4 ug(T!K9){zk=0;Z;}Vw)memset(jx[i],0,Uc(uint16_t)*N)J r=0;r<K9;++r){L Xg*x3=wm.p[r];Ya+1<Qf)jx[x3[k]][x3[V3]++;}zk=K9 Qy jy(Yx,I b T a<0||b<0||a>=N||b>=N||!zk)Z Jw;Z R C,S(jx[Q7)/zk);}LX Zs Band{using fa=Zq;Zs vi{fa a,b;vi Jx&(vi x)Vs{a&x.a,b&x.b};}vi Jx|(vi x)Vs{a|x.a,b|x.b}W0 t3(W5){He|=Um(k&63)W0 del(W5){He&=~
(Um(k&63))Vy Ud()Vs a?Xc(a):64+Xc(b)Vy pop(T a P i=Xc(a);a&=a-1;Z i Vy i=Xc(b)+64;b&=b-1;Z i;}K has(W5)Vs(He>>(k&63))&1 Vy qk()Vs J0(a)+J0(b);}Jx K()Vs a||b;}};Ze vi qt(I i){Z{i<64?(Um i)-1:W8,i<=64?0ULL:(Um(i-64))-1};}W6 M=128,h2=1<<16,h8=1024,h9=24;Zs Job{I at,to,db,t7,j9,zg,ji,qh;ll o,p;vi zx,t1;J8 Line{vi yr,ef;I tm,zg;Zn hash;S qw;J8 Ed{S gv,f;Zn code;I src;Xr vj;J8 Back{Xr g3,vj;}Y qo=244,ml=15,k2=112,t8=6;S x8=1.;S fl=0.188,wp=.044,dd=.24,disp=.12;I mo[h8*(h9+8)]U g4=.11,bins=126;S df[4096]U g5=.1,mix=1.37,jt=0.81,grip=1;I brk V={}Y tries=5,land=2;S nz=1.04,dh=.6,wide=1.4;Qh>mj(Kd P n=R{N,126,k2/2+Xa(k2)}Wx U8>=jt P zb=Xa(N-n+1)X Xa(5)Qs)zb=Xa(2)?0:N-n;X2(brk,N,1)Wq{zb,zb+n}Vy qk=R land,(n+10)/11)U zn=Xm,dj V,vo V;I k4 V,zq[2]Y q6=N,qr Ua i=1;i<N;i Uz a=Qz,b=X3]U ev=sv(Vq*Xq-V1(Vq;dj[i]=(ev-grip*(vt[a]+k9[b]))/zn+mix*(zk?jy(Vq:xp.zt(Vq);k4[i-1]=i;}dj[0]=.5;S g=1.e6;I Ud=Xa(N),Y9=Xa(N)J r=0;r<tries;r Uz i=1+Xa(Wr),a=Qz Y ek=R kv[a],14)X!ek Xb u=ze[a][Xa(ek)]Y j=Wt X!j||abs(j-i)<n/6||abs(j-i)>dh*N X5 b=dj[i]+dj[j]+(vt[a]+k9[u]-sv(a,u)*Xq+V1(a,u))/zn;if(b<g)Ud=i,Y9=j,g=b;}zq[0]=Ud;zq[1]=Y9;S fuzz=g5*(.5+U8)U w=wide*R N,H n,I(n*(1+U8))))J i=1;i<N;++i P d=N;Ye<qk;j++)d=R d,abs(i-zq[j]))U z=(d*qk-.42*n)/w;S near=z;vo[i]=near+nz*dj[i]-fuzz*uo[X0 Xu];brk[i-1]=0;}Vh(k4,k4+n-1,k4+Wr,[&](Yp{Z vo[a]<vo[b];});Ya<n-1;k Uz i=k4[k];q6=R i,q6);qr=H i,qr);brk[i-1]=1;}q6=J5,q6-1);qr=R N,qr+1)X q6<n/6)q6=Ws(N-qr<n/6)qr=N;Z{q6,qr}Vy kn=0,tab[h2]={},loc[h2],own V,jz[M],xg;Zn xl[M]U qw[M][M],dk[M],zh[M],z3,zn;ll po[M],pp[M]Y pi[M];Job vj[M];Ed y7[h8*(h9+8)];Line Xh[h8],us[h8];Back cq[M][h8];Band(){RNG gen(212733)Zi E&x:xl)x=gen.ql()Kp w(Yp L{Zj e=qa[Q7 Wq(e&Y3*z3-(e Vb W0 jg(Kd,I l,I r,K uz){zn=Xm;z3=Xq*Uo;I m=0;X2(own,N,-1)J i=l;i<r;P j=Jn;Yv j<r&&!brk[j-1])++j;Job&z=vj[m++];z.at=i;z.to=j;i=j;}xg=m;if(uz)Je(vj,vj+m);po[0]=pp[0]=pi[0]=0;Yf<m;i++Wb&z=vj[i]Y a=z.at,b=z.to;I t4=0,vv=N;V7 Us=Xf;own[u]=i;t4=H t4,U3-k+a);vv=R vv,V9-k+a);}z.ji=b-a;z.db=uz?r-vv-z.ji:t4-l;z.t7=uz?r-t4-z.ji:vv-l;z.o=Vk;z.p=Vo X uz)V0(z.o,z.p);z.j9=Q[uz?b-1:a];z.zg=Q[uz?a:b-1];po[Jn]=po[i]+z.o;pp[Jn]=pp[i]+z.p;pi[Jn]=pi[i]+z.ji;jz[i]=i;}sort(jz,jz+m,Vv){Z vj[i].t7<vj[j].t7;});Yf<m;i++)vj[jz[i]].qh=i;I zl=l?Q[l-Ke,ql=r<N?Q[r]:N;vj[m].zg=uz?ql:zl;vj[m].j9=uz?zl:ql;E g6=[&](Yp{Z uz?w(b,a):w(Vq;}J a=0;a<=m;a++Us=vj[a].zg,b=a==m?0:a+1,v=vj[b].j9;S z=g6(Vd;zh[b]=z;dk[a]=(u==N||v==N)?z*.5:((1-dd)*.5*(z+(uz?k9[u]-vt[v]:Kq-k9[v]))+dd*(uz?k9[u]:Kq));}Yf<=m;i++){Job&d=vj[i];d.t1={};d.zx={}X i<m)Yn=d.at;k<d.to;k Uz v=Xf J a:(uz?x0[v]:zx[v])Wa own[a]>=0&&own[a]!=i)d.zx.t3(own[a])Kp jp[h9]Y nn=0,ind[h9]Y k=i==m?0:Jn;Ye<=m;j++Vp zi=g6(d.zg,vj[j].j9)-zh[j]+dk[j?j-1:m]-dk[i];qw[Va=zi/zn;if(zk&&j!=m&&j!=i&&j!=k Vp ns=uz?jy(vj[j].j9,d.zg):jy(d.zg,vj[j].j9)X ns>0.01)zi+=0.12*zn*ns A j==m||j==i||j==k X5 z=zi-disp*zn*(.014*abs(pi[k]-pi[j])+.2*R 4,H{0,vj[j].db-pi[k],pi[k]-vj[j].t7}))Wx nn==ml&&jp[nn-1]>=z Xb t=R nn,ml-1);Yv t&&jp Ks<z)jp[t]=jp Ks,ind[t]=ind Ks,--t;jp[t]=z;ind[t]=j;nn=R nn+1,ml);}Ye<nn;j++)d.t1.t3(ind[j]);}}Zy ne(Z0,Xx,I l,I r,K uz,S ve){jg(s,qx,l,r,uz)Y m=xg;Line*x=Xh,*y=us;x[0]={qt(m),qt(m),0,m,0,0}Y n=1,qf=-1,ix=Qw vv=1.e-12,t4=-1.;I pj=0,id0=-1;S ev=fl*zn*(.4+1.2*U8),eta=wp*zn*1.7*U8 U nj=x8*q0/zn;ev/=zn;eta/=zn;Yf<4096;i++)df[i]=eta*uo[X0 Xu];Ya<m&&n;k++Hi I ek=0;kn++Y yh[256]={}U floor=t4-g4
;vi dl={~qt(k+1).a&qt(m).a,~qt(k+1).b&qt(m).b};Ye<n;j++Wb&t=x[j];vi a=t.yr;I w=jz[t.ef.Ud()],yl=vj[w].t7,at=t.tm;if(yl<at Xb v=t.zg;vi ur={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y gaps=ur.qk();vi k5=(ur|vj[v].t1)&a;I x4=ur.Ud(Wx x4+1<m&&a.has(x4+1))k5.t3(x4+1)X yl==at)k5={},k5.t3(w);Yv k5 P i=k5.pop()K4&z=vj[i]X z.db>at||z.t7<at||(i!=w&&yl<at+z.ji)||(z.zx&a)Xb g=gaps+I(i&&a.has(i-1))+I(a.has(Jn))-Ji(g>t8)D ll he=Ws(i!=x4){vi b=a&qt(i);Yv b Us=b.Ud()Y e;if(u<64){fa kf=(~b.a)&(W8<<u)X kf){e=Xc(kf);b.a&=(W8<<e)Wj{e=64;b.a=0;}}Ym{fa kf=(~b.b)&(W8<<(u-64));e=64+Xc(kf);b.b&=(W8<<(e-64));}he+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}S d=t.qw+qw[v][i]-he*nj;vi bj=a;bj.del(i)X bj.a==dl.a&&bj.b==dl.b Vp qv=d+qw[i][V3 X qv>vv)vv=qv,qf=k,pj=j,id0=i;}Zn h=t.hash^xl[i]Y b=(h+xl[i]*13585u)W7;S fit=d-ev*g+df[X0&4095]X fit<floor&&n>qo/2&&h!=0 Xb e;if(tab[b]==kn&&y7[loc[b]].code==h&&y7[loc[b]].vj==i){e=loc[b]X d<=y7[e].gv)D yh[mo[e]]--Wj tab[b]=kn,loc[b]=e=ek++Y bin=84+I(Y8(fit-t4)*bins,-84.,171.));yh[bin]++;mo[e]=bin;y7[e]={d,fit,h,j,(Xr)i};}}I t8=qo,vk=255;Yv vk>0&&t8>yh[vk])t8-=yh[vk--]X ek>=qo)t4+=(vk-84)/bins;Ym t4=H-2.5,t4-.2);n=0;Yr<ek&&n<qo;a Uz b=mo[a]X b<vk||(b==vk&&--t8<0)Xb j=n++K4&c=y7[a]Y i=c.vj;E&z=vj[i]K4&t=y[j];t=x[c.src];cq[k][j]={(Xr)c.src,(Xr)i};t.qw=c.gv;t.yr.del(i);t.ef.del(z.qh);t.tm+=z.ji;t.zg=i;t.hash=c.code;}V0(x,y)A qf>=0 P ids[M];ids[qf]=id0;ix=pj;Yn=qf-1;k>=0;k--Wb z=cq[k][ix];ids[k]=z.vj;ix=z.g3;}E p=Q;Yx=uz?r-pi[qf+1]:l;Ya<=qf;k++Wb&z=vj[ids[uz?qf-k:k]]J j=z.at;j<z.to;j++)p[a++]=Q[j]A!q3(p))Z;if(zv(p)>B)x8=R 32.,x8*1.35);Ym{x8=H 1.,x8*.91)X w2(p)>s.h5()+1.e-12)s.xq(p),Vr}}}Zy tj(Z0,Xx,S ve){Yv Zr<ve Wb[l,r]=mj(s,qx)Y a=r-l;ne(s,qx,l,l+a,Xa(2),ve);}}};Y4 dm(Z0,Q3){W>ux(N),wr(N);K k6=W4 Yv k6&&Zr<qh){k6=Zo Yr<N&&Zr<qh;a++)F ji=1;ji<=4;ji++)F dir=0;dir<2;dir++)F d=1;d<N;d++){q2 m;V2=Ws(dir==0){Jj=a+ji;Xy=Uu+d-1 Wj{Uu=a;Xy=a+ji-1;O=a-d A O<0||Xy>=N||Uu>Xy)Y6 jf(Xv X Qi,1)>V4&&jh(Xv){z6(Xv;k6=W4}Xj Ha)Y6 Vw P fs=N,lp=-1;Jg:x0[X3]])fs=R fs,Xz)J u:zx[X3]])lp=H lp,Wt);ux[i]=fs;wr[i]=lp;}Yr+2<N&&Zr<qh;++a P x=K7],cMax=R{Wr,hi[x],ux[a]-1})J c=a+2;c<=cMax;++c P y=J9]X lo[y]>a||wr[c]>=a)D q2 m{};V2=1;Jj=-1;Xy=c;ul(Xv X Qi,1)>V4&&ku(Xv){z6(Xv;k6=W4 Y6}}}}Vr}Y4 xz(qb&x9,Ut&x2){qb ja;ja.xq(x2);K dn=x9.qv>B?ja.qv<x9.qv:ja.qv<=B&&ja.h5()>x9.h5()+V4;if(dn&&q3(x2)){x9=Q4(ja);qm(x9);}Jh wt(Z0,Xx,I q6,I qr,S ko){Zs cr{W>k7,wu;Zh<ll>xx{0};}xh[2];W>ct(N,-1),jp(N,0)Y q1=0;Vi nd=1+Xa(6)J k=q6;k<qr;P ve=R qr,k+1+Xa(nd))Zi;k<ve;++k P v=Xf;cr&c=xh[q1];ct[v]=q1;c.k7.Wz;jp[v]=I(c.k7 Z2);c.xx.Zk c.xx.W9+U4);}q1^=1 A Ql.Xe)Z;F d=0;d<2;++d)Jg:xh[d].k7 P ym Ua U9 Wa ct[u]==1-d)ym=H ym,jp[u]);xh[d].wu.Zk ym);}Vi n0=Kg Z2,n1=Ql Z2,ua=2*(n1+1);Xp q4=-1e100;W1 dp((n0+1)*ua,q4);Zh<Zn char>zz(dp Z2,0);Vi zl=Xs(q6-1),us=Xs(qr);Xp mp=We;E g6=Yy u,Ul mp*Ka Vm(Vd;};dp[0]=dp[1]=0;Yf<=n0;++i)Ye<=n1;++j P xy=i*ua+2*j,k=q6+i+j;if(dp[xy]==q4&&dp[xy+1]==q4 Xb prev0=i?Kg[i-1]:zl,prev1=j?Ql[j-1]:zl;ll ys=L0+Yj[q6]+xh[0].xx[i]+xh[1].xx[j]J d=0;d<2;++d P h=d?j:i,other=d?i:j;L cr&c=xh[d]X h==I(c.k7 Z2)||c.wu[h]>other Xb v=c.k7[h]X k<X1||k>Xt X5 f0=dp[xy]+g6(prev0,v),f1=dp[xy+1]+g6(prev1,v)Y vu=d?xy+3:xy+ua;dp[vu]=H f0,f1)-ko*S(ys*Uk)/B;zz[vu]=f1>f0;}}I i=n0,j=n1,off=i*ua+2*j;I d=dp[off+1]+g6(Ql.W9,us)>dp[off]+g6(Kg.W9,us);W>p=Q;Yn=qr-1;k>=q6;--k P kj=zz[i*ua+2*j+d];Qd=d?Ql[--j]:Kg[--i];d=kj;}xz(s,
p);Jh j2(Z0,Xx,I qo,I g7,S ko,Q3){Zs g8{I J1,end,ub,mq;ll xx,qg;};Zh<g8>xg;W>pj(N)Vc P b=R N,a+1+Xa(g7));g8 u{a,b,0,N,Vk,Vo}J h=a;h<b;++h P v=Q[h];pj[v]=xg Z2;u.ub=H u.ub,X1-(h-a));u.mq=R u.mq,Xt-(h-a));}xg.Zk u);a=b;}Vi n=xg Z2;qo=R qo,n);Vi tp=1<<(qo-1),k2=2*qo,jl=tp*k2;Xp q4=-1e100;W>dq(n*qo,0)J Xh=0;Xh<n;++Xh)Qk<qo&&Xh+t<n;++t){L g8&u=xg[Xh+t]J h=u.J1;h<u.end;++h)F p:zx[Q[h]]P nk=pj[p]X nk>=Xh&&nk!=Xh+t)dq[Xh*qo+t]|=1<<(nk-Xh);}}Xp z3=We;W1 link(n*(4*qo+1))J a=0;a<n;++a)F b=J5,a-2*qo);b<R n,a+2*qo+1);++b P x=Q[xg[a].end-1],y=Q[xg[b].J1];link[a*(4*qo+1)+2*qo+b-a]=z3*sv(x,y)Vm(x,y);}W1 dp(jl,q4),ql(jl);Zh<Zn Xr>back((n+1)*jl);W>qk(tp),yo(1<<qo)J m=1;m<tp;++m)qk[m]=qk[m>>1]+(m&1)J m=1;m<(1<<qo);++m)yo[m]=(m&1)?1+yo[m>>1]:0;dp[qo-1]Ua ke=0;ke<n;++ke T(ke&7)Qs&&Ha)Z;fill(ql.Z3,ql.Ur,q4)J m=0;m<tp;++m P Xh=ke-qk[m]X Xh<0||Xh>=n Xb j3=m<<Ji(n-Xh<qo&&(j3>>(n-Xh))Xb q5=xg[Xh].J1;ll ys=L0+Yj[q5]J kf=j3;kf;kf&=kf-1){L E&u=xg[Xh+Vl(kf)];q5+=u.end-u.J1;ys+=u.xx Vy j7=((1<<R qo,n-Xh))-1)&~j3 Zi;j7;j7&=j7-1 P t=Vl(j7),b=Xh+t X(dq[Xh*qo+t]&~j3)||q5<xg[b].ub||q5>xg[b].mq Xb wv=j3|(1<<t),kc=yo[wv],vu=(wv>>(kc+1))*k2+qo+t-kc;S qf=q4;I zh Ua z=0;z<k2;++z Vp vo=dp[m*k2+z]X vo==q4)D Yx=Xh+z-qo;if(a>=0)vo+=link[a*(4*qo+1)+2*qo+b-a]X vo>qf){qf=vo;zh=m*k2+z;}Xj qf==q4)D qf-=ko*S(ys*xg[b].qg)/B;if(qf>ql[vu]){ql[vu]=qf;back[(ke+1)*jl+vu]=zh;}}}dp.V0(ql)Vy z=max_element(dp.Z3,dp.Z3+k2)-dp.Z3 X dp[z]==q4)Z;W>p(N)Y end=N;F ke=n;ke>0;--ke P Xh=ke-qk[z/k2],nk=Xh+z%k2-qo;L E&u=xg[nk];end-=u.end-u.J1;Jy(Q6+u.J1,Q6+u.end,p.Z3+end);z=back[ke*jl+z];}xz(s,p);Jh ww(Z0 T N>18||Uw<=B)Z;Vi Jz=1<<N;Zh<ll>ys(Jz,L0),qf(Jz,B+1);Zh<Zn char>zz(Jz);W>ym(N,0)Qe)F p:zx[v])ym[v]|=1<<p;qf[0]Ua zs=0;zs<Jz;++zs T zs)ys[zs]=ys[zs&(zs-1)]+hd[Vl(zs)]X qf[zs]>B Xb q5=K2(zs)J q6=(Jz-1)^zs;q6;q6&=q6-1 P v=Vl(q6)X(ym[v]&~zs)||q5<X1||q5>Xt)D ll qv=qf[zs]+ys[zs]*Uk+U4*tu[v]Y vu=zs|(1<<v)X qv<qf[vu]){qf[vu]=qv;zz[vu]=v;}}Xj qf.W9<=B){W>p(N)Y zs=Jz-1;Yn=Wr;k>=0;--k){Qd=zz[zs];zs^=1<<Qd;}s.xq(p);Vr}}CW Wh wx(Z0,Q3){W>x2(N),ym(N)Qe)F U9)ym[v]|=1<<u;Zn g9=0;K yp=Zo E em=[&](E&&d9,W5,I zs,ll ys,ll qv,S g,S e)->Zy{if((++g9&4095)Qs&&Ha)yp=W4 if(yp||qv>B)Z;if(k==N Vp f=w0(g)-S(qv)/B-0.002*e;if(f>xu){s.xq(x2);Vr}Z;}Vu Wa!(zs&(1<<v))&&Xt<k)Z;Vu T(zs&(1<<v))||(ym[v]&~zs)||X1>k Xb zg=k?x2[k-1]:-1;x2[k]=v;d9(d9,k+1,zs|(1<<v),ys+U4,qv+Uk*ys+tu[v]*U4,g+sv(Hb,e+rv(Hb);}};em(em,0,0,L0,0,0,0)Wq!yp;Jh uh(Z0,Q3 T N<=10||Ha)Z;Zh<W>>he(N+1);Zh<ll>tq(N+1,L0)Y ea=0;Ya<=Qf){Vu T Xt<k)tq[k]+=U4;Yk X1<k&&Xt>=k)he[k].Wz;}ea=H ea,V6 he[k]Z2)X ea>20)Z;}Zh<W>>uc(N+1,W>(N,-1));Ya<=Qf)F Wl<V6 he[k]Z2;++b)uc[k][he[k][b]]=b;E wy=[&]Qu z3,S qg)->W>{Zs St{Zj zs;Xg zg;S vo;I zz;};Zh<Zh<pair<Xg,Xg>>>vp(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,Jw,-1});Yu ds=1<<20,mr=24000;Zh<Zq>dt(ds,W8);W>eb(ds,-1),v0;v0.reserve(16384);Ya<Qf T(k&7)Qs&&Ha)Z{}Y vq=0,j8=-1;W>elig;Vu)if(X1<=k&&Xt>=k){elig.Wz X Xt==k T uc[k][v]>=0)vq|=1<<uc[k][v];Ym j8=v;}}I szK=V6 he[k]Z2,tr[22]J Wl<szK;++b)tr[b]=uc[V3[he[k][b]];Zs EI{J2,ob,nb;Zj n5;};Zh<EI>einf;Jg:elig){K blk=Zo Zj n5 Ua U9 T V9<k Xb bu=uc[k][u]X bu>=0)n5|=1u<<bu;Ym{blk=W4 Y6}Xj!blk)einf.Zk{v,uc[k][v],uc[V3[v],n5});}E&curL=lay[k&1]K4&k8=lay[!(k&1)];k8.clear()J q5:v0){dt[q5]=W8;eb[q5]=-1;}v0.clear()J si=0;si<V6 curL Z2;++si){L St&st=curL[si];Zj cu=Wy vq&~st.zs;I cv=K2(cu)+(j8>=0?1:0)X cv>1)D ll ys=tq[k]
;Zj mm=st.zs,proj=0;Yv mm P b=Vl(mm);mm&=mm-1;ys+=hd[he[k][b]]Y nb=tr[b]X nb>=0)proj|=1u<<nb;}for(L E&ei:einf P v=ei.v;if(ei.ob>=0&&((st.zs>>ei.ob)&1u)W2 cv==1 T j8>=0 T v!=j8)D}Yk ei.ob<0||!((cu>>ei.ob)&1u))D Xj(ei.n5&~st.zs)!=0)D Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)U lk=st.zg>=0?(z3*sv(st.Hb Vm(st.Hb):Jw;S nv=st.vo+lk-qg*S(ys*Uk+U4*tu[v])*q0;Zq xl=((Zq)nm<<10)|(Zq)(v+1)Y h=U1 xl*Jl)>>(64-20));Yv dt[h]!=W8&&dt[h]!=xl)h=(h+1)&(ds-1)X dt[h]==W8){dt[h]=xl;eb[h]=V6 k8 Z2;v0.Zk h);k8.Zk{nm,(Xg)v,nv,si})Wj{I ix=eb[h]X nv>k8[ix].vo){k8[ix].vo=nv;k8[ix].zz=si;}}}Xj k8.Xe)Z{}X k8 Z2>mr){Vh(k8.Z3,k8.Z3+mr,k8.Ur,[](L St&a,L St&b){Z a.vo>b.vo;});k8.Vz(mr);}vp[V3.reserve(k8 Z2)Zi E&v:k8)vp[V3.emplace_back(v.zg,v.zz);}E&fin=lay[N&1]X fin.Xe)Z{}Y bi Ua i=1;i<V6 fin Z2;++i)if(fin[i].vo>fin[bi].vo)bi=i;W>ord(N)Y ci=bi;Yn=N;k>=1;--k){ord[k-1]=vp[k][ci].Ud;ci=vp[k][ci].Y9;K3 ord;}U qg=C;F it=0;it<5&&Zr<qh;++it Vp z3=C/H C,kp+(U5?s.ha:xt.ha))K4 p=wy(z3,qg)X p.Xe)Y6 ll c=zv(p)U dw=xu;xz(s,p)X c>B)qg=R 1e6,qg*2.5+0.5);Yk qg>C)qg=H C,0.5*(C+qg));Yk it>=1&&fabs(xu-dw)<V4)Y6}}I main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xp TL=atof(envs("ROUTE_TL","4.75"));RNG qx(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);d3();N Wu;L0=zp();B=zp();Qv.Vz(N);hd.Vz(N);jm.Vz(N);tu.Vz(N);kp Ua Z5{Qv[i]=fb();hd[i]=zp();jm[i]=zp();tu[i]=zp();kp+=Qv[i];v2+=jm[i]*L0+hd[i]*tu[i];}SR.assign(Zu)N*N,0)Ho]=R ui(),100000u)Ho]|=R ui(),1000u)<<17;I M Wu;x0.Uh,{});zx.Uh,{})J e=0;e<M;e++Us Wu-1,v Wu-1;x0[u].Wz;zx[v].Zk u);}lo.Vz(N);hi.Vz(N)J Z5{lo[i]Wu-1;hi[i]Wu-1;}h0=kp+100.0*(Wr);q0=C/Qu)B;va()J Z5 fc[i]={I(hd Qg,Qr}U ts=0;Yr<N;a++Vp m Ua Wl<N;b++)m=H m,sv(Vq);ts+=m;}pb=H C,kp+0.7*ts);er=.15;w9();kh(C/pb);xm.xq();z9();Kv>ka;W>ec=kg([](I,Ul zm(v);}Wx ec.Xe||!q3(ec)){X8 none(N,0);ec.clear();d4(none,0,&ec);}Hc"edf",ec}Wx N>1)Hc"sidney",jb(yv(R TL*0.14,Zr+0.55)))}Wx N>1)Hc"nn",kg([](I zg,Ul zg<0?1e-9*zm(v):fg(Hb;})})U jd=Ws(N>1&&N<=600)Hc"cc",jb(pf(jd))}Wx N>10)w5(ka,qx,TL*0.13);qb kt;K ed=Zo S uy=-Z7;ll z5=numeric_limits<ll>::H)Zi E&[name,p]:ka T!q3(p))D ll c=zv(p)U f=w2(p);K ee=!ed||(c<=B&&(z5>B||f>uy))||(c>B&&z5>B&&c<z5)X ee){kt.xq(p);ed=W4 uy=f;z5=c;}Xj!ed T!q3(ec))Z 1;kt.xq(ec);}qm(kt);K exact=N<=10&&wx(kt,TL*0.8)X N>=2&&!exact){ww(kt);uh(kt,R TL*0.25,Zr+0.45)Wx kt.qv>B){j2(kt,qx,7,1,1e10,TL*0.2)J kw=0;kw<8&&kt.qv>B&&Zr<TL*0.18;++kw)wt(kt,qx,0,N,1e6)J tt=0;kt.qv>B&&Zr<TL*0.96;++tt){qb v1=kt;if(tt%3==1){L E&p=ka[Xa(ka Z2)].Y9;if(q3(p))v1.xq(p);}wg(v1,qx,R TL*0.96,Zr+TL*0.065)Wx v1.qv<kt.qv)kt=Q4(v1)X kt.qv>B)j2(kt,qx,7,1+Xa(5),1e10,TL*0.96);}}qm(kt);{I ud=0;Vw)ud+=hi[i]-lo[i];z7.ju=ud>.26*N*N&&M<2*N;S p4=N>=150&&ud>.22*N*N&&M<3*N?.91:.82;gy(kt,qx,TL*(N<50?.962:p4),.7);kt=U5?kt:xt;if(N>=50&&!U5 Vp tm=Zr X K9)wm.te(kt,R TL*.945,tm+TL*0.05));ug()U preBF=xu;Ze Band w;w.tj(kt,qx,TL*.98)X K9&&xu>preBF+V4&&Zr<TL*.990){kt=xt;wm.te(kt,R TL*.992,Zr+TL*0.015),J5,K9-960));}}}qb s=U5?kt:xt;dm(s,TL*0.994)X!U5&&Zr<TL){s=xt;dm(s,TL);}}Ut&yq=(!U5&&q3(xt.p)&&zv(xt.p)<=B)?xt.p:kt.p;string buf;Vn){buf+=to_string(yq[z8?Wr-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)Wq 0;}
