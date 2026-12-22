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
#define R return
#define G static
#define K const
#define D continue;
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define S ;if(
#define Zm unsigned
#define Zn false;
#define Zo elapsed()
#define Zp uint64_t
#define J s.p
#define Zr (size_t
#define Zs struct
#define T auto
#define Zu size_t
#define L [505]
#define Zw qb&s
#define Zx u=0;u<N;u++)
#define Zy void
#define Zz v=0;v<N;
#define Z0 .size()
#define Z1 begin()
#define Z2 inline
#define E bool
#define Z min(
#define Z5 s.PO
#define W Zh<I
#define Z7 numeric_limits<X>::infinity()
#define Z8 F i=0;i
#define P ){I
#define O R Zn
#define Yb K Zw,K qw&m
#define Yc Zw,K qw&m
#define Yd K Zw
#define Ye F k=0;k
#define Yf I a=m.a,b=m.b,c
#define Yg R true;
#define Yh s.PP
#define Yi else if(
#define Yj else
#define U ){if(
#define Y ;I
#define Ym F j=0;j
#define Yn while(
#define Yo F k
#define Yp (I a,I b)
#define Yq s.q3
#define Yr [&](I
#define V ;F
#define Yt clamp(
#define Yu .001+38*Z.01,s.qm)
#define Yv constexpr I
#define Yw a=m.a,b=m.b,c
#define Yx I a
#define Yy sizeof(I)
#define Yz 524287)
#define H max(
#define Y1 G Zy
#define Y2 Yn IN[IP]>='0'&&IN[IP]<='9'
#define Y3 G Z2
#define Y4 break;
#define Y5 qu.qj
#define Y6 second
#define Y7 __builtin_ctzll
#define Y8 empty()
#define Y9 J[k]
#define Xa int16_t
#define Xb front
#define Q ;X
#define Xd )D I
#define Xe G X
#define Xf IN[IP]
#define Xg }if(
#define Xh F Zz v++
#define Xi G I
#define Xj 131071)
#define Xk u][v]
#define Xl K X
#define Xm qh.qk
#define Xn Z8<N;i++
#define Xo short
#define Xp s.at
#define Xq s,m)
#define Xr &65535
#define Xs >>17)
#define Xt hi[v]
#define Xu ;}G
#define Xv RNG&qu
#define Xw s.qm
#define Xx qu.ql()
#define Xy m.c
#define Xz J[i
#define X0 Yq[v]
#define A m.a
#define X2 Zh<char>
#define X3 lo[v]
#define X4 x=J[a],y=J
#define X5 Yr i,I j
#define X6 >>19)*.000002
#define X7 fill_n
#define X8 X z6,X qg,X
#define X9 (IN[IP++]-'0')
#define C 1.0
#define Vb K I
#define Vc a=0;a
#define Vd X qg,X qd
#define Ve Z5[b]-Z5[a]
#define Vf __builtin_ctz
#define Vg -0.002*rv
#define Vh Yh[b]-Yh[a]
#define Vi qn(s);
#define Vj )D X
#define Vk r.qj
#define Vl F Zz++v
#define Vm Z8<N;++i
#define Vn qh.ql[u]
#define Vo resize
#define Vp swap
#define Vq ;}I
#define Vr m.xq
#define Vs 1e-12
#define Vt Y3 E
#define Vu (I)
#define Vv ){X
#define Vw Yo=a;k<b;k++
#define Vx m.dC
#define Vy k+1]
#define Vz memcpy(
#define V0 nth_element
#define V1 first
#define V2 copy_n
#define V3 assign(N
#define V4 qc::qv
#define V5 j2[v]
#define V6 I v){R
#define V7 i][j]
#define V8 >>32)
#define V9 .001*Xw
#define Ua ;Ye<N;k++
#define Ub .001
#define Uc s.qs
#define Ud hi[u]
#define Ue Gi+=m.uw;s.Ei+=m.ux
#define Uf end()
#define Ug K{R
#define Uh P u
#define Ui K W>
#define Uj )if(
#define Uk m.b
#define Ul Xy+1
#define Um a,b)
#define Un ;memmove(p
#define Uo =0;F
#define Up F u:zv[v]
#define Uq Uc+=Vx;s.Ue;s.pe();
#define Ur I((
#define Us h5[v]
#define Ut xr.p.Y8
#define Uu Z 1.,
#define Uv u,v)
#define Uw qu.cm()
#define Ux size
#define Uy 0;X
#define Uz J.data()
#define U0 s,qu,m
#define U1 C/H C,vb+s.h6)
#define U2 x=J[p1],y=J[p2
#define U3 F Zx
#define U4 back(
#define U5 lo[u]
#define U6 &&Xm>=4
#define U7 r.ql()
#define U8 v:x6[u]
#define U9 Zi Zu i=0;i
#define Wa F v
#define Wb P v
#define Wc N-1
#define Wd Yq[u]
#define We V Vc<N;
#define Wf =Vu zr()
#define Wg Xh)if(yq[v]
#define Wh y==x||y==x+1)O
#define Wi Yp{R(a<0||b<0)
#define Wj (Zj)
#define Wk Zk v)
#define Wl ;}Yj
#define Wm K Zj M=0x1FFFFu;m.uw=Ur n1&M
#define Wn )D if(
#define Wo Zw,qc&w
#define Wp I k
#define Wq L L
#define Wr >>16
#define Ws ~0ULL
#define Wt template<class
#define Wu q6&&qe
#define Wv j4.zh
#define Ww p[k]
#define Wx V Zz++v
#define Wy N;++k
#define Wz pair<I,I
#define W0 jl(s,m
#define W1 >>19)-I
#define W2 xh[1].k8
#define W3 P p1=A,p2=Xy
#define W4 P Yw=m.j,d=Ul
#define W5 X)Gi*0.001;h3=(X)Ei*0.001
#define W6 Xs)-Ur o1 Xs+(o2 Xs+(o3 Xs
#define W7 ux+=Ur t Xs+(z Xs)-Ur l Xs
#define W8 ){T
#define W9 [i])
#define Qa (ze&16383)
#define Qb H 0.,u8.xd-wk)-vm-1.e-12
#define Qc )S
#define Qd ==0
#define Qe true;
#define Qf ;}Zy
#define Qg m.uw
#define Qh m.ux
#define Qi I(j2 W9,Xa(lo W9,Xa(hi W9
#define Qj Xz-1]
#define Qk ]S v<0)O
#define Ql wa,wb,wc})
#define Qm Yd,RNG&r,qw&m
#define Qn v=0;Y2)v=v*10
#define Qo ;Zj e=qa[x][y]
#define Qp );Qh=Ur n1 Xs+(n2 Xs+(n3
#define Qq ;R
#define Qr G W
#define Qs Y3 X
#define Qt X qi
#define Qu ;Xg
#define Qw std::move
#define Qx dh[Xk
#define Qy J.Z1
#define Qz qg*qy
#define Q0 qg,qd
#define Q1 b=0;b
#define Q2 Uk-A,y=Ul-Uk,t L S x
#define Q3 S t>qi)Y4 X q5=(t-q4)
#define Q4 x0>=0?x0:ui[Xx&4095]/z6
#define Q5 sizeof
#define Q6 reverse
#define Q7 }CW Y1
#define Q8 0;if
#define Q9 J[c
#define Ja .002*rv
#define Jb A=a;Uk
#define Jc J[g-1]
#define Jd 0x9e3779b97f4a7c15ULL
#define Je 1ULL<<
#define Jf -Z5
#define Jg i+1
#define Jh p+x,Yy*y)
#define Ji s.jb(A,Xy);
#define Jj SR[Zr)a*N+b]
#define Jk qw m S!u0(U0)Vj d=W0
#define Jl Yb P Yw=Xy,cw=b-a,cx
#define Jm Qg+=Ur t&Xj+(z&Xj)-Ur
#define Jn 0.0
#define Jo copy
#define Jp __builtin_popcountll
#define Jq begin
#define Jr -Yh
#define Js H 0
#define Jt O I
#define Ju Zh<X
#define Jv };Zs
#define Jw J[a
#define Jx 1;if
#define Jy qt[Xk
#define Jz Yd,Xv
#define J0 1]:N
#define J1 F t=0;t
#define J2 xh[0].k8
#define J3 w[Zr)a*n
#define J4 y9+(b-a)
#define J5 w=0;w<h4;w++
#define J6 u=0;u<N;++u
#define J7 U9<q Z0;i++)for(T&e
#define J8 56&15)<uy&&na)u=xa[(
#define J9 }R
#define Ka (X
#define Kb t,Yy*x)Wl{Vz t,Jh Un
#define Kc Vz t,p,Yy*x)Un,Jh;Vz
#define Kd ++P
#define Ke ;}X
#define Kf zv[v]
#define Kg [t-1]
#define Kh (ze&8191)Qd
#define Ki Zh<pair<string,W>>
#define Kj pf[x]+vr[y]
#define Kk ++ks){Vm Vv qf=-1e6
#define Kl Ur o1&M)+(o2&M)+(o3
#define Km qh.ql[a][j]==b;X q
#define Kn O Vr=2;Jb=b;Xy=d-1
#define Ko Jm l&Xj+(h&Xj);m.W7
#define Kp Q0,zp-1)){ps.f3(tt)
#define Kq __builtin_popcount
#define Kr Xz]
#define Ks -1.e50
#define Kt e.to
#define Ku 0;I
#define Kv J[j
#define Kw w.qr
#define Kx wi.n
#define Ky Zo>=qi
#define Kz ;k++)
#define K0 zb,v)
#define K1 j5.Zk{
#define K2 w.zo(s
#define K3 (k<64?a:b)
#define K4 *qy,-0.5*zj,2.0*zj
#define K5 i=Wc;i>=0;i--Uh=ys
#define K6 U!(k&3)&&Zo>vh)Y4
#define K7 Uz+A,x=Q2<y){Kc p
#define K8 g[q[i]]Uj e.t1>Vs&&
#define K9 [i]-pf[j]:qt[V7-vr
#define Ha ;Zj l=sr(x,v),h=sr
#define Hb z=sr(y,v);Ko+(h Xs
#define Hc s);z9();fi(qe);zz(
#define Hd U9<Zr)N*N;i++)SR[i
Zs RNG{Zp s;explicit RNG(Zp x):s(x?x:88172645463325252ULL){}Zp ql(){s^=s<<13;s^=s>>7;s^=s<<17;R s Ke cm(){R(ql()>>11)*(C/9007199254740992.0)Vq qj(I n){R Vu(((ql()V8*(Zp)Wj n)V8;}};G K char*envs(K char*k,K char*d){K char*v=getenv(k)Qq v?v:d Xu X2 IN;G Zu IP=0;Y1 dl(){IN.Vo(1<<22);Zu jf=0 Zi;;U jf==IN Z0)IN.Vo(IN Z0*2);Zu r=fread(IN.data()+jf,1,IN Z0-jf,stdin)S r==0)Y4 jf+=r;}IN.Vo(jf);IN.Zk 0);}Y1 wy(){Yn Xf&&(Xf==' '||Xf=='\n'||Xf=='\r'||Xf=='\t'||Xf=='\v'||Xf=='\f'))IP++Xu ll zr(){wy();ll Qn+X9;R v Xu Zj uc(){wy();Zj Qn+Wj X9;v*=1000;if(Xf=='.'){IP++;Zj zj=100;Y2){v+=zj*Wj X9;zj/=10;}J9 v;}Xe t3(){wy()Q Qn+X9 S Xf=='.'){IP++Q f=0.1;Y2){v+=X9*f;f*=0.1;}J9 v Xu Yv zs=121;Xi N;G ll L0,B;G Ju>Qv;G Zh<ll>h5,j2,tr;G Zh<Zj>SR;G Zh<W>>x6,zv;Qr>lo,hi;Xe vb,r7;Y3 Zj sr Wi?0u:Jj;}Qs sv Wi?Jn:Ka)(Jj&0x1FFFFu)*0.001;}Qs rv Wi?Jn:Ka)(Jj Xs*0.001;}Qs wz(X h6){R r7==0?Jn:log(H vb+h6,Vs));}Xe qy=C;Qs ts(X h6,X qm,X dG U r7==0)R Jn;if(qm>C||vb+h6+dG<C)R wz(h6+dG)-wz(h6)Q x=dG*qm;if(x>=0.05||x<=-0.05)R wz(h6+dG)-wz(h6)Qq x*(C-x*(0.5-x*(C/3.0-x*0.25)));}Qs w0(X z Vv zc=z>-20.0?z:-20.0;zc=zc<Jn?zc:Jn;int32_t kb=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Vz&r,&kb,Q5 r)Q v=z>-20.0?Ka)r:Jn;R z>=Jn?C:v Xu E xy;G ll v2;G ll zy(Ui&p){ll yr=0,c=v2;F a:p){c+=j2[a]*yr;yr+=h5[a];J9 c;}Y1 mt(Ui&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N Kz{Zj v=SR[Zr)Ww*N+p[Vy];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y1 cn(Ui&p,X&h6,X&h3){ll Gi,Ei;mt(p,Gi,Ei);h6=(W5;}Xe w1(Ui&p Vv h6,h3;cn(p,h6,h3)Qq wz(h6)-Ka)zy(p)/Ka)B-0.002*h3 Xu E q0(Ui&p U(I)p Z0!=N)O W>q3(N,-1)Ua U Ww<0||Ww>=N||q3[Ww]!=-1)O q3[Ww]=k;}U3{if(q3[u]<U5||q3[u]>Ud)O F U8 Uj q3[u]>=q3[v])O}Yg}Zs Data{I o,p;Xa e,l;};G Data t4 L;Qr>ys;Xi v3=0;G Zh<Zp>v4,vx;Vt yt Yp{R(v4[Zr)a*v3+(b>>6)]>>(b&63))&1ULL;}Vt t5 Yp{K Zp*da=&vx[Zr)a*v3],*ab=&v4[Zr)b*v3]V w=0;w<v3;++w)if(da[w]&ab[w])Yg O}Vt v5 Yp{R a!=b&&!yt(Um&&H lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!t5(Um;Q7 vc(){W>v6(N,0)V Zx F U8)v6[v]++;ys.clear();W>st;U3 if(!v6[u])st.Zk u);Yn!st.Y8 Uh=st.U4);st.pop_back();ys.Zk u)V U8 Uj--v6[v]Qd)st.Wk Vq h4=(N+63)/64;v3=h4;Zh<Zp>t6(Zr)N*h4,0),eb(Zr)N*h4,0)V K5[i]V U8){t6[Zr)u*h4+v/64]|=Je(v%64)V J5)t6[Zr)u*h4+w]|=t6[Zr)v*h4+w];}}Xn Wb=ys[i]V u:Kf){eb[Zr)v*h4+u/64]|=Je(u%64)V J5)eb[Zr)v*h4+w]|=eb[Zr)u*h4+w];}}v4=eb;vx=t6;T mu=[&](K Zh<Zp>&bs,I u){W>yp;F J5){Zp x=bs[Zr)u*h4+w];Yn x P b=Y7(x);yp.Zk w*64+b);x&=x-1;}J9 yp;}V round=0;round<4;round++){E kl=Zn F K5[i];W>d=mu(t6,u)S d.Y8)D W>hs;Wa:d)hs.Zk Xt);sort(hs.Z1,hs.Uf)Y qf=Ud Zi Zu k=0;k<hs Z0 Kz qf=Z qf,hs[k]-Vu(k+1)Qc qf<Ud){Ud=qf;kl=Qe}}Xn Wb=ys[i];W>a=mu(eb,v)S a.Y8)D W>ls;F u:a)ls.Zk U5);sort(ls.rbegin(),ls.rend())Y qf=X3 Zi Zu k=0;k<ls Z0 Kz qf=H qf,ls[k]+Vu(k+1)Qc qf>X3){X3=qf;kl=Qe}Xg!kl)Y4}}G E dm(K X2&v7,I q4,W>*yp=nullptr){W>v6(N,0)V Zx if(!v7[u])F U8)v6[v]++;Zh<W>>w2(N+1);priority_queue<Wz>,Zh<Wz>>,greater<Wz>>>yu;T mv=Yr v,Wp U X3<=k)yu.push({Xt,v});Yj w2[X3].Wk;}V Zx if(!v7[u]&&v6[u]Qd)mv(u,q4);Yo=q4;k<N Kz{Wa:w2[k])yu.push({Xt,v});w2[k].clear(Qc yu.Y8)O T[h,v]=yu.top();yu.pop(Qc h<k)O if(yp)yp->Wk V w:x6[v]Uj--v6[w]Qd)mv(w,k+1);}Yg}Wt t7,class co>Qr>km(t7 v8,co cp){W>v9(N),g8(N),xz;X2 v7(N)Wx){v9[v]=Kf Z0;++g8[Xt];}Ye<Wy P qk=0,nh=k Zi;nh<N;++nh){qk+=g8[nh]S qk>=nh-k+1)Y4}I qf=-1,zb=k?xz.U4):-1;X q2=-Z7 Wx U v7[v]||v9[v]||X3>k||Xt>nh||Xt<k Vj x=v8(K0 S x>q2){qf=v;q2=x;}Xg qf<0)R{};xz.Zk qf);v7[qf]=1;--
g8[hi[qf]]V v:x6[qf])--v9[v];cp(qf);J9 xz Xu W>kc(K function<X(I,I)>&v8){R km(v8,[]Vu{})Xu W>x7(Ui&dn){W>xp(N)Ua)xp[dn[k]]=k;R kc(Yr,V6-Ka)xp[v];});}Xe vd=C;Qs t8 Yp{R sv(Um-0.002*vd*rv(Um;}Xe zm(V6 Us==0?1e18:Ka)V5/Ka)Us;}Zs ni{Zs h3{I to;X t1;I uu;};Zh<Zh<h3>>g;W>df,it;explicit ni(I n):g(n),df(n),it(n){}Zy pb(Yx,I b,X c){g[a].Zk{b,c,Vu g[b]Z0});g[b].Zk{a,0,Vu g[a]Z0-1});}E bfs(I s,I t){fill(df.Z1,df.Uf,-1);df[s]=0;W>q{s}J7:K8 df[Kt]<0){df[Kt]=df[q[i]]+1;q.Zk Kt);J9 df[t]>=0 Ke ec(I v,I t,X f U v==t)R f;F&i=it[v];i<Vu g[v]Z0;i++){h3&e=g[v][i]S e.t1>Vs&&df[Kt]==df[v]+1 Vv d=ec(Kt,t,Z f,e.t1)Qc d>Vs){e.t1-=d;g[Kt][e.uu].t1+=d;R d;}}J9 0 Ke uv(I s,I t Vv f=0;Yn bfs(s,t)){fill(it.Z1,it.Uf,0);Yn X d=ec(s,t,1e300))f+=d;J9 f;}X2 w3(I s){X2 pc(g Z0,0);W>q{s};pc[s]=1 J7:K8!pc[Kt]){pc[Kt]=1;q.Zk Kt);J9 pc;}};Qr>vq(K X2&mw){W>qx(N,0)V Zz v++Uj mw[v])Up Uj mw[u])qx[v]++;priority_queue<pair<X,I>>pq;Xh)if(mw[v]&&!qx[v])pq.push({zm(v),-v});W>yp;Yn!pq.Y8 Wb=-pq.top().Y6;pq.pop();yp.Wk V w:x6[v]Uj mw[w]&&--qx[w]Qd)pq.push({zm(w),-w});J9 yp;}CW Qr>yv(Qt){X2 yq(N,1)Y kn=N;W>yp;Yn kn>0&&Zo<qi){W>my;Wg){E ok=Qe Up Uj yq[u]){ok=Zn Y4 Xg ok)my.Wk Vq yw=-1;Wa:my)if(Us==0){yw=v;Y4 Xg yw>=0){yp.Zk yw);yq[yw]=0;kn--;D}I mz=my[0]V v:my)if(zm(v)>zm(mz))mz=v;X2 h8(N,0);h8[mz]=1;X ve=zm(mz),zj=1;Wg)zj+=V5+ve*Us V ed=0;ed<40;ed Kd s=N,t=N+1;ni d(N+2)Q q3=0;Wg Vv w=V5-ve*Us S w>0){d.pb(s,v,w);q3+=w;}Yi w<0)d.pb(v,t,-w)V u:Kf Uj yq[u])d.pb(v,u,1e300)Ke f=d.uv(s,t)S q3-f<=1e-9*zj)Y4 X2 zd=d.w3(s),h9(N,0)Q sp=0,so=Ku cq=0;Wg&&zd[v]){h9[v]=1;sp+=V5;so+=Us;cq++Qu!cq||so<=0)Y4 X nl=sp/so;if(nl<=ve*(1+Vs))Y4 ve=nl;h8=h9;}W>part=vq(h8)V v:part){yp.Wk;yq[v]=0;kn--;}Xg kn>0)Wa:vq(yq))yp.Wk;R yp;Q7 w4(Ki>&j5,Xv,Qt){Zh<ll>m0(N*N),m1(N)V J6)Vl){ll ud=H 0LL,Us*j2[u]-h5[u]*V5);m0[u*N+v]=ud;m1[v]+=ud;}Xl cr[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi X qg:cr U Zo>qi)Y4 T x8=m1;T q2=Yr zb,V6 t8(K0/vd-qg*X(x8[v])/B+0.04*Uw/N;};T ct=Yr u){Vl)x8[v]-=m0[u*N+v];};T xz=km(q2,ct)S q0(xz))K1"joint",Qw(xz)});}}Qr>w5(K Ju>&w,I n,X sign){Xl INF=Z7;Ju>u(n+1,0),v(n+1,0),w6(n+1);W>p(n+1,0),tt(n+1,0);X2 t9(n+1)V i=1;i<=n;i++){p[0]=i;I j0=0;fill(w6.Z1,w6.Uf,INF);fill(t9.Z1,t9.Uf,0);do{t9[j0]=1;I i0=p[j0],j1=Uy zo=INF;Xl*ko=&w[Zr)(i0-1)*n]V j=1;j<=n;j++Uj!t9[j]Vv kp=sign*ko[j-1]-u[i0]-v[j]S kp<w6[j]){w6[j]=kp;tt[j]=j0;Xg w6[j]<zo){zo=w6[j];j1=j;}}Ym<=n;j++Uj t9[j]){u[p[j]]+=zo;v[j]-=zo Wl w6[j]-=zo;j0=j1;}Yn p[j0]!=0);do{I j1=tt[j0];p[j0]=p[j1];j0=j1;}Yn j0);J9 p;}CW Qr>pd(X&x9 P n=N+1;Xl cu=-1e7;Ju>w(Zr)n*n,cu)We a++)F Q1<N;b++U!v5(Um)D J3+b]=t8(Um;}Xh U X3==0)w[Zr)N*n+v]=Q8(Xt==Wc)w[Zr)v*n+N]=0;}T p=w5(w,n,-1);W>fa(n)V j=1;j<=n;j++)fa[p[j]-1]=j-1;x9 Uo Vc<n;a++)x9+=J3+fa[a]];W>cv(n,-1);T nj=[&](){fill(cv.Z1,cv.Uf,-1)Y c Uo s=0;s<n;s++Uj cv[s]<0 P x=s;Yn cv[x]<0){cv[x]=c;x=fa[x];}c++;J9 c;}Y ee=nj();Yn ee>1 Vv qf=-Z7 Y ba=-1,bb=-1;F Vc<n;a++Vv wa=J3+fa[a]]V b=a+1;b<n;b++Uj cv[a]!=cv[b]Vv g=J3+fa[b]]+w[Zr)b*n+fa[a]]-wa-w[Zr)b*n+fa[b]]S g>qf){qf=g;ba=a;bb=b;}}}Vp(fa[ba],fa[bb]);ee=nj();}W>ef;F x=fa[N];x!=N;x=fa[x])ef.Zk x)Qq ef;}HX Zs qb{W>p,q3;Zh<ll>PO,PP;ll qs=0,Gi=0,Ei=Uy h6=0,h3=0,qm=C;Zy pe(){h6=(W5;qm=(vb+h6>=C)?(C/(vb+h6)):2.0 Qf ja(Ui&perm){p=perm;q3.V3,0);PO.V3+1,0);PP.V3+1,0);jb(0,Wc);qs=zy(p);mt(p,Gi,Ei);pe()Qf jb(Yx,I c){Yo=a;k<=c Kz{q3[Ww]=k;PO[Vy=PO[k]+h5[Ww];PP[Vy=PP[k]+j2[Ww];}}X h0()Ug wz(h6)-Ka)qs*
qy-0.002*h3 Vq at(Wp)Ug(k<0||k>=N)?-1:Ww;}Jv qw{I xq=0,a=0,b=0,c=0,uw=0,ux=0,j=0;ll dC=0;};Y3 Zy jc(Yd,qw&m P Yw=Xy;I pa=Xp(a-1),x1=Jw],xb=J[b-1],y1=J[b],yc=Q9],nc=Xp(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wm)+(n2&M)+(n3&M))-Kl&M)Qp W6);ll OA=Ve,PA=Vh,OB=Z5[c+1]Jf[b],PB=Yh[c+1]Jr[b];Vx=OB*PA-OA*PB;}Vt qo(Jl=c-b+Jx(cw<=cx){Vw)F y:x6[Y9]P q=Yq[y]S q>=b&&q<=c)O}}Yj{Yo=b;k<=c Kz F x:zv[Y9]P q=Yq[x]S q>=a&&q<b)O}}Yg}Vt p9(Jl=c-b+1;Vw Uj k+cx>hi[Y9])O Yo=b;k<=c;k++Uj k-cw<lo[Y9])O R qo(Xq;}Y3 Zy w7(Yc P*p=K7+y,Kb+y,p,Yy*x);Vz p,t,Yy*y);}Ji}Y3 Zy ue(Yd,qw&m W3;I U2],a=Xp(p1-1),b=J[p1+1],c=J[p2-1],d=Xp(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wm)+(n2&M)+(n3&M)+(n4&M))-Kl&M)+(o4&M)Qp Xs+(n4 W6+(o4 Xs);ll OM=Z5[p2]Jf[p1+1],PM=Yh[p2]Jr[p1+1];Vx=(h5[y]-h5[x])*PM+h5[y]*j2[x]+OM*j2[x]-h5[x]*j2[y]-OM*j2[y];}Vt jk(Yb W3,U2]V z:x6[x]P q=Yq[z]S q>p1&&q<=p2)O}F z:zv[y]P q=Yq[z]S q>=p1&&q<p2)O}Yg}Vt kq(Yb W3,U2]S hi[x]<p2||lo[y]>p1)O R jk(Xq;}Y3 Zy tu(Yc){Vp(J[A],J[Xy]);Ji}Y3 I yx(Xv U N<=1)R 1;Zp r=Xx;Zj hi32=Wj(r V8,lo32=Wj r;I lim=(lo32<3435973837u)?Z Wc,12):(Wc)Qq 1+Vu(((Zp)hi32*Wj lim)V8 Xu Zh<W>>q9;Qr>yy,kr;Xe pf L,vr L,qt Wq,j6,w8,pg;Xi zp;Xe dh Wq,eg;G ll cy Wq;Xi cz L,fb L;Y1 w9(){U3{I l=0,n=0;ll a L;Xh)if(u!=v U yt(Uv||Xt<=U5)++l;Yi!yt(v,u)&&X3<Ud)a[n++]=Us*j2[u]-h5[u]*V5;}sort(a,a+n);ll*p=cy[u];p[l]=0;Ye<n;++k)p[l+Vy=p[l+k]+a[k]Y x=cz[u]=H l,U5),y=fb[u]=Z l+n,Ud);ll kd=*min_element(p+x,p+y+1);Yo=x;k<=y Kz Ww-=kd;}U3 Xh P l=H cz[u],cz[v]-1),r=Z fb[u],fb[v]-1)S l>r){Qx=1e5;D}T f=Yr k){R cy[u][k]+cy[v][Vy;};Yn l<r P m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yj r=m;}Qx=qy*f(l);}}Y1 ke(X t){j6=.72;w8=.55;pg=.48;zp=4;F J6)Vl)Jy=v5(Uv?sv(Uv*t-Ja(Uv-eg*Qx:-1e9;F ks=0;ks<zp;Kk,Y6=qf;Ym<N;++j Vv q=ks%2?qt[j]K9[j]S q>qf)Y6=qf,qf=q;Yi q>Y6)Y6=q;Xg qf<-10)qf=Q8(Y6<-10)Y6=qf;X&x=ks%2?vr[i]:pf[i];x=.55*x+.45*(w8*Y6+(1-w8)*qf);}}}Y1 kt(Yd){F ks=0;ks<2;Kk;Ym<N;++j U Yq[ks%2?i:j]==1+Yq[ks%2?j:i]Vj q=ks%2?qt[j]K9[j];qf=H q,qf)Qu qf<-10 Vj&x=ks%2?vr[i]:pf[i];x=(x+qf)*.5;}}}Y1 z9(){q9.V3,{})We++a W8&ko=q9[a]V Q1<N;++b)if(v5(Um)ko.Zk b)Y qk=Z 24,I(ko Z0));partial_sort(ko.Z1,ko.Z1+qk,ko.Uf,Yr x,I y){R qt[a][x]-j6*vr[x]>qt[a][y]-j6*vr[y];});ko.Vo(qk);}yy.assign(Zr)N*24,0);kr.V3,0)We++a){kr[a]=Vu q9[a]Z0;Jo(q9[a].Z1,q9[a].Uf,yy.Z1+Zr)a*24);}}G Yv zk=2;Xe uf,jd;Xe ma(K qb&,I,I,X,I);Zs yz{I ql L[16];Zm char y2 L[16][16],xm L[16];Zy ug(){Xn)Ym<qk;j Kd n=0;Ye<qk;k++Uj ql[i][k]>=0&&ql[i][k]!=ql[V7)y2[V7[n++]=k;xm[V7=n;}}I y3(I i,I j,Zm y4 P n=xm[V7;R n?y2[V7[(y4*n)>>8]:j Vq qk=0,vf=0;Zy fc(Yd){Vm)ql[Kr][vf]=Xp(Jg);vf=(vf+1)&15;qk=Z qk+1,16);ug();}};G yz qh;Xi zt L,zx L;Xi y5 L,xa L,na;Xi eh,uy;Xe ej,j7;Y1 vg(Jz U N<4)R;Xe ev L,fd L;Z8+1<N;++i P a=Kr,b=Xz+1];ev[i]=sv(Um*Xw Vg(Um Y uz=0;Ym<Xm;j++)uz+=Km=0 S(zk&14)U6){q=Yt ma(s,a,b,ev[i],uz),-4.,4.)S zk&2)ev[i]+=(Ub+38*Xw)*(.18*q)S zk&4)uz=Yt I(9.5+q*2.18),0,16);}y5[a]=uz;ev[i]+=ej*(Ub+40*Xw)*uz/16.;fd[i]=ev[i];}na=0;y5[J.U4)]=0;Ym<N;j++Uj y5[j]<eh)xa[na++]=j;I ek=((Wc)*58)/100;V0(fd,fd+ek,fd+(Wc))Q thr=fd[ek]Y q4=0;Vm U Jg==N||ev[i]<thr||i-q4+1>=16||!Y5(16)){Yo=q4;k<=i;++k){zt[Y9]=i-k+1;zx[Y9]=k-q4+1;}q4=Jg;}}}Xi y6 L,ji=0;Xe m2 L;Y1 ph(Yd){G pair<X,I>xd L;I n=0;Ye+1<Wy P a=Y9,b=J[Vy Q v=sv(Um*Xw Vg(Um Q qf=v-H v,m2[a])-pg*vr[
b]S!(zk&1)U6 P qk=0;Ym<Xm;j++)qk+=Km=ma(s,a,b,v,qk)S zk&32)q+=Z 2.,abs(q+.5));qf=(zk&64?.65:.14)*qf+.23*(Yu)*q;}xd[n++]={qf,a};}ji=H 1,Z n,N/(zk&128?5:10)));V0(xd,xd+ji-1,xd+n);Z8<ji;++i)y6[i]=xd[i].Y6 Xu E u0(Jz,qw&m,Zm qe=0){Zp r0=Xx;Zj b0=Wj(r0 V8,b1=Wj r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)P x=Vu(((Zp)b1*Wj N)V8,y;{Vb xb=Yq[y6[((b1 Wr)*Wj ji)Wr]],msk=-Vu((ji!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vb px=J[x];K Zj cs=Z qe?qe:24u,Wj kr[px]);Zp r1=Xx Y u1=Q8(qe U6&&(r1 V8<1073741824u Wb=qh.ql[px][Y5(Xm)Qk y=X0;}Yi!cs||Wj(r1 V8<687194767u)y=Vu(((Zp)Wj r1*Wj N)V8;Yj{Zj k1=1u+Wj(((Zp)Wj r1*cs)V8 Y m3=yy[Zr)px*24+Y5(Vu k1)];y=Yq[m3&0xFFFF];u1=m3 Wr;Xg Wh Zp r2=Xx Y glim=(qe||Wj(r2 V8<2576980378u)?Z 6,N):N;I va=1+Vu(((Zp)Wj r2*Wj glim)V8;K E lt=x<y;E sd=(r2&1ULL)!=Q8(u1&&((r2>>40)&3ULL))sd=(u1==2)S qe&&((r2>>42)&7ULL)<3ULL P clen=sd?zt[J[y]]:zx[px];va=clen Vq a1=sd?x+1:Js,x-va+1),b1p=sd?y:x+1,c1=sd?Z Wc,y+va-1):y-1;I b2=sd?Z x,y+va):H y+1,x-va+1);Vr=0;A=lt?a1:y;Uk=lt?b1p:b2;Xy=lt?c1:x;jc(Xq;Yg}if(N>=3&&b1<1073741824u P p1=Y5(N),d=1+yx(qu),p2=p1+d;if(p2>=N)O Vr=1;A=p1;Xy=p2;Uk=-1;ue(Xq;Yg}Zj rl=Wj(Xx V8 Y jf=1+(rl>=2362232013u)+(rl>=3435973837u)S rl>=3951369912u)jf=4+Y5(5)Y d=yx(qu),i=Y5(N);K E fw=(Xx&1ULL)!=0;Vr=0;A=fw?i:i-d;Uk=fw?i+jf:i;Xy=fw?i+jf+d-1:i+jf-Jx(A<0||Uk<=A||Xy<Uk||Xy>=N)O jc(Xq;Yg}Vt four(Jz,qw&m,I qp,I y7){Zp r=Xx Y x=Y5(N),y S(r&7)<2&&ji)x=Yq[y6[Y5(ji)]]Y u=J[x]S(r&24)&&kr[u])y=Yq[yy[24*u+Y5(1+Y5(Z 12,kr[u])))]Xr];Yi(r&32)U6 Wb=Vn[Y5(Xm)Qk y=X0 Wl y=Y5(N)S Wh Yx=Z x+1,y),c=H x+1,y)Y p=1+Y5(qp),q=1+Y5(qp)S(r&192)Qd)p=zt[J[y]],q=zx[u]S((r>>12)&15)<(Zm)y7)q=p;I b,d;if(r&512){b=a;d=c;a-=p;c-=q Wl b=a+p,d=c+q;if(a<0||b>=c||d>N)Kn;m.j=c;T nk=X5 P x=Xp(i-1),y=Xp(j-1),v=Xp(i),w=Xp(j)Ha(y,w),t=sr(x,w),Hb);};nk(a,c);nk(b,d);Vx=(Z5[d]Jf[b])*(Yh[c]Jr[a])-(Yh[d]Jr[b])*(Z5[c]Jf[a]);Yg}Vt y8(Yb W4;Vw)Wa:x6[Y9]Uj X0>=b&&X0<d)O Yo=c;k<d Kz Wa:zv[Y9]Uj X0>=b&&X0<c)O Yg}Vt fe(Yb W4;Vw Uj k+d-b>hi[Y9])O Yo=c;k<d;k++Uj k+a-c<lo[Y9])Jt u2=d-c-(b-a)S u2)Yo=b;k<c;k++Uj k+u2<lo[Y9]||k+u2>hi[Y9])O R y8(Xq;}Y1 tv(Yc W4;I y9 L;T p=Uz;Jo(p+a,p+b,y9);Jo(p+c,p+d,J4)Un+a+(d-c),p+b,(c-b)*Yy);Jo(y9,J4,p+d-(b-a));Jo(J4,J4+(d-c),p+a);s.jb(a,d-1);}Vt je(Yb){R Vr==2?fe(Xq:Vr==0?p9(Xq:kq(Xq;}Y3 Zy z8(Yc U Vr==2)tv(Xq;Yi Vr==0)w7(Xq;Yj tu(Xq;Uq}Qs jl(Yb,I uh,X qg=C U uh==0)R-Ka)Vx*qy;Xl v=ts(s.h6,Xw,Ka)Qg*0.001)-qg*Ka)Vx*qy-Ka)Qh*2e-6;R(Uc+Vx>B&&Vx>0)?-Z7:v;}Xe pj(Jz,I uh Vv mb=Ku cq Uo it=0;it<4000&&cq<600;it++){Jk,uh)S d<0&&isfinite(d)){mb+=-d;cq++;}J9 cq?(mb/cq)/0.9:1e-6 Xu qb xr;Xe xs=-Z7;Y1 qn(Yd U Uc>B)R;X f=s.h0(Qc f>xs){xs=f;xr=s;}}Y1 wd(Zw,Xv,Qt){qb pk=s;X T0=pj(s,qu,0),ry=T0,z6=C/ry,q4=Zo Zi long it=0;Uc>B;it++U(it&255)Qd Vv t=Zo Q3/H 1e-9,qi-q4);ry=T0*pow(1e-4,q5);z6=C/ry;}Jk,0)S d<0&&Uw>=w0(d*z6)Wn!je(Xq)D z8(Xq S Uc<pk.qs)pk=s;}s=Qw(pk);}Zs qc{G Yv za=1000000;E xn=Zn I zh=0,qr L={},h7 L,xe L;alignas(32)Xa el[528]{},em[528]{},qt[528]{};Zy c2(Yd){Ye<Wy P&w=xe[Y9];w=Yt w+(h7[k]?2:-1),4,20);}ja(s);Ye<Wy)qr[Vy=qr[k]+h7[k];zh=qr[N];}Xi qv(I v,Wp){R H{0,X3-k,k-Xt})Qf vy(Yd,Wp Wb=Y9;el[k]=X3-k;em[k]=k-Xt;qt[k]=xe[v];h7[k]=qt[k]*qv(v,k)Qf ja(Yd){Ye<Wy)vy(s,k)Vq zi(K qw&m)Ug zh?qr[Ul]-qr[A]:0;}using rz=Xo __attribute__((__vector_size__(16)));Wt mc>E c3(I j3,I to,I sh,I&q7,mc&xt)K{if(j3>to)Yg I i=j3;G K rz id={0,1,2,3,4,5,6,7};rz mb{},yw{};T c4=[](K Xa*p){
rz v;Vz&v,p,Q5 v)Qq v;}Zi;i<=to;i+=8){rz x=c4(el+i)-Xo(sh),y=c4(em+i)+Xo(sh);rz d=x>y?x:y;d=d>yw?d:yw;if(i+7>to)d&=id<=Xo(to-i);rz vh=d>Xo(8)S __builtin_memcmp(&vh,&yw,Q5 vh))O mb+=d*c4(qt+i);}q7+=mb[0]+mb[1]+mb[2]+mb[3]+mb[4]+mb[5]+mb[6]+mb[7]Qq!xt(q7);}Wt mc>I zo(Yb,I pl,mc xt)K{if(xn)R 0;K Yf=Xy;if(Vr==2 P j=m.j,d=c+1,z=-pl S!c3(a,b-1,d-b,z,xt)||!c3(j,c,a-j,z,xt)||!c3(b,j-1,d-j-b+a,z,xt))R za;R z;Xg Vr P X4[c],u=qv(x,c),v=qv(y,a)S H Uv>8)R za;R qt[a]*u+qt[c]*v-h7[a]-h7[c]Vq q7=-pl;if(em[a]+c-b+1>8||el[b]+b-a>8)R za S!c3(a,b-1,c-b+1,q7,xt)||!c3(b,c,a-b,q7,xt))R za;R q7 Qf kf(Yb,I q7 U xn)R;Vb c5=zh;zh+=q7;K Yx=A,c=Xy;if(Vr==1){vy(s,a);vy(s,c)Wl Yo=a;k<=c;++k)vy(s,k)S zh){Yo=c5?a:0;k<=(c5?c:Wc);++k)qr[Vy=qr[k]+h7[k]S c5&&q7)Yo=c+2;k<=N Kz qr[k]+=q7;}}};Xe en;G Xl we=0.253,eo=1.29,md=1.16;G Xl drop=2.4;Y1 ff(Yd,I u P i=Wd,qk=Uy r=1./(Yu)Q xd[24],zj=0.002+100.0*Xw;I*ko=yy.data()+24*u;Wa:q9[u]P j=X0,p=Xp(j-1)Q ep=sv(Uv*Xw Vg(Uv,lost=sv(p,v)*Xw Vg(p,v)Y dv=V4(v,i+(i<j)),du=V4(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z5[j]Jf[Jg],pm=Yh[j]Jr[Jg];dCv=Us*pm-V5*om;dCu=om*j2[u]-pm*h5[u]Wl{ll om1=Z5[Jg]Jf[j+1],pm1=Yh[Jg]Jr[j+1],om2=Z5[i]Jf[j],pm2=Yh[i]Jr[j];dCv=om1*V5-pm1*Us;dCu=h5[u]*pm2-j2[u]*om2 Ke er=zj*Z 0.5,0.06*dv)+Yt 0.65*X(dCv)K4)Q es=zj*Z 0.5,0.06*du)+Yt 0.65*X(dCu)K4)Y m3=((er<=es?2:1)<<16)|v;X m4=p<0?0:lost-pf[p]Q q2=ep-en*Qx-pg*m4-(1-pg)*vr[v]*j6-Z er,es)-zj*(0.25*abs(i-j)/N)S p>=0)q2-=j7*zj*(y5[p]/16.0)S v==q9[u].Xb())q2+=.35*zj;X z=ep*r,reg=z-(vr[v]+pf[u])*r,di=abs(Jg-j),et=r*Qx Q pu=dCu*(r*qy),pv=dCv*(r*qy)Q pn=Yt Z pu+.1*du,pv+.1*dv),-1.,3.)Q j4=.29*Z 8.,.2*Z du,dv))-.74*Uu.2*du)-.54*Uu.2*dv)Q jm=1.9*z+3.02*reg-1.16*H 0.,reg)-1.18*m4*r-1.37*Uu et);jm+=j4-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==q9[u].Xb());jm-=eo*(p>=0?y5[p]/16.:0.);jm-=md*(.39*Yt pu,-1.,3.)+.25*Yt pv,-1.,3.)-.24*Yt Z pu,pv),-1.,2.)+.71*pn+.51*Yt pn,0.,2.));q2=(1.-we)*q2*(r*4.9)+we*jm-drop*(Jg==j)Y k=qk++;Yn k&&xd[k-1]<q2){xd[k]=xd[k-1];ko[k]=ko[k-1];--k;}xd[k]=q2;ko[k]=m3;}}Xe ku(Yd Vv mb=Jn;Vl)mb+=abs(X(Us)*Yh[N]-X(V5)*Z5[N])*qy;R Yt 0.003*N/(mb+0.1),0.45,4.0);}Xi u3 L[32],fg[25][32];G Zj qa Wq;Y1 fh(I u,Zm sh P cs=Z sh,(Zm)kr[u]);Z8<32;++i P h=fg[cs][i];u3[u][i]=cs?yy[u*24+h]:u;}}Y1 fi(Zm sh){Z8<=N;i++)qa[i][N]=qa[N][i]=0;Yo=1;k<=24;++k Vv eu=0,g=Ku j Uo i=1;i<=k;++i)g+=C/i;Z8<k;++i){eu+=g/k;g-=C/(Jg);Yn j<32&&(j+.5)<32*eu)fg[k][j++]=i;}}F J6){fh(u,sh)Wx)qa[Xk=(sr(Uv&Xj+((sr(Uv Xs<<19);}}Xi fj=2,GAP=6,fk=3;Vt ew(Jz,qw&m){Zp r=Xx Y u=Ur Zp(Zj(r))*N)V8 S I(r>>J8(r Wr Xr)*na)Wr];Yi(r&3)Qd&&ji)u=y6[((r Wr Xr)*ji)Wr]Y id=0,x=Wd,e=u3[u][(r>>35)&31]Y v=e Xr;if(Ur r>>47)&7)<fj U6){id=((r>>56)*Xm)>>8;v=Vn[id]S v<0||Xp(x+1)==v){id=qh.y3(u,id,(r>>4)&255);v=Vn[id Qk}e=v Vq y=X0 S Wh E qx=x<y;E zd=((e Wr)&&((r>>40)&3))?E(e Xs:E(r>>42&1)Y va=1+Ur(r>>50 Xr)*GAP)>>14)S Ur r>>43)&7)<fk)va=zd?zt[v]:zx[u];{if(zd?(x+I(qx)<X3-8||x+I(qx)>Xt+8):(y-I(qx)<U5-8||y-I(qx)>Ud+8))O Xg!(e Wr)&&fj>I(r>>47&7)U6 P np=id;va=Jx(zd){Yn y+va<N&&qh.ql[J[y+va-1]][np]==J[y+va])++va Wl{Yn x>=va&&qh.ql[J[x-va]][np]==J[x+1-va])++va;}}I z=zd?y+va:x+1-va;Yx=A=qx?Z x+1,Js,z)):y;I b=Uk=qx?(zd?y:x+1):Z x,H y+1,z))Y c=qx?H y,Z N,z)):x+1;Xy=c-1;I i=a?Jw-J0,j=J[b-1],k=Q9-1],h8=Jw],h7=J[b],h9=c==N?N:Q9];Zj g=qa[i][h7]+qa[j][h9]+qa[k][h8],h=qa[i][h8]+qa[j][h7]+qa[k][h9];Qg=I(g&Yz-I(h&Yz;Qh=I(g W1(h>>19);Vx=(Z5[c]Jf[b])*(Vh)-(Yh
[c]Jr[b])*(Ve);Yg}Xi vz L[6],xc L,dq;Xe ex,jw;G Xa kv Wq;Y3 I pr(Yd,Yx,I c Uh=Jw-1],v=Q9-1],X4[c]Qq kv[u][y]+kv[v][x]-kv[u][x]-kv[v][y];}Y1 wf(Yd,I u P a=Wd+1,n=0,k[6]S a<N)F z=0;z<kr[u];z Kd b=Yq[yy[24*u+z]Xr]Y d=abs(b-a)S!b||d<2 Xd v=J[b-1],X4[b]Y h8=V4(x,b)+V4(y,a)Y B=V4(u,b-1)+V4(v,a-1)Y g=pr(s,Um-I(ex*28000*Ka(d)/N+.16*Z 9,Z h8,B)))Qc n>=6&&g<=k[5]Xd t=Z n,5);Yn t&&k Kg<g)k[t]=k Kg,vz[u][t]=vz[u]Kg,--t;k[t]=g;vz[u][t]=y;n=Z 6,n+1);}xc[u]=n;}Vt ey(Qm,I qp,I y7 Uh=Vk(N),x=Wd+1 S!xc[u]||x>=N)Jt y=Yq[vz[u][Vk(1+Vk(xc[u]))]]S x>y)Vp(x,y)S!x||x+1>=y)O Yx=0,b=0,c=0,d=Uy qf=-1e99;Ym<dq;j++){Zp w=U7 Y i=1+Ur(w V8*qp)V8 Y k=(w&15)<(Zm)y7?i:1+Ur(w>>8 Xr)*qp)Wr)Y h8=x-(w&16?i:0),h9=y-(w&16?k:0),B=h8+i,h7=h9+k S!h8||h8<0||B>=h9||h7>=N Xd f=w&16?pr(s,h8,h9):pr(s,B,h7);ll qs=(Z5[h7]Jf[B])*(Yh[h9]Jr[h8])-(Yh[h7]Jr[B])*(Z5[h9]Jf[h8])Q q=f-qs*jw;if(q>qf)qf=q,a=h8,b=B,c=h9,d=h7,Vx=qs;Xg!a)Kn;m.j=c;T pb=X5 P x=Qj,y=Kv-1],v=Kr,w=Kv]Ha(y,w),t=sr(x,w),Hb);};pb(a,c);pb(b,d);Yg}Xe ui[4096];Xi fl,fm;Vt fan(Qm,X8 ez,X&x0){Zp a=U7,b=U7 Y u=Ur Zp(Zj(a))*N)V8 S I(a>>J8(a Wr Xr)*na)Wr];Yi!(a&3)&&ji)u=y6[((a Wr Xr)*ji)Wr]Y i=Wd+1,e=u3[u][a>>35&31],v=e Xr;if(I(a>>46&7)<fj U6){v=Vn[(a>>56)*Xm>>8 Qk e=v Vq j=X0 S i==j||i-1==j)O E zd=e Wr&&(a>>40&3)?E(e Xs:E(a>>42&1)S zd?V4(v,i-(i>j))>8:V4(u,j-(i<=j))>8)Jt x=i==N?N:Kr,y=!j?N:Kv-1];ll q=Z5[j]Jf[i],p=Yh[j]Jr[i]Q r5=qy*qg*p,r6=qy*qg*q;I va=I(a>>43&7)<fk?(zd?zt[v]:zx[u]):1+Ur(a>>50)*fm)>>14)Y mn=i<j?(zd?j+1:0):j+1,mx=i<j?(zd?N:i-1):i-Jx(mn>mx)O Wp=zd?Z mx,j+va):H mn,i-va);Zj l=qa[Xk,h=qa[u][x]+qa[y][v];Xl zj=Xw*Ub;X th=1/z6,qf=Ku fn=-1;J1<fl;t Kd w=k+(zd?t:-t)S w>mx||w<mn)w=zd?mn+t-1:mx-t+Jx(w<mn||w>mx)Y4 I o=w?J[w-J0,d=w<N?J[w]:N;Zj ge=l+qa[y][d]+qa[o][x],pl=h+qa[o][d]Y dg=I(ge&Yz-I(pl&Yz,dr=I(ge W1(pl>>19)Q xu=ui[b&4095]*th;X z=ez+dg*zj-dr*2e-6-(Z5[w]Jf W9*r5+(Yh[w]Jr W9*r6+xu;if(z>qf){qf=z;x0=xu;fn=w;Qg=dg;Qh=dr;Y4}b>>=12;Xg fn<0)O k=fn;A=Z{i,j,k});Xy=H{i,j,k})-1;Uk=i+j+k-A-Xy-1;Vx=(Z5[k]Jf W9*p-(Yh[k]Jr W9*q;Yg}Xi wg,u4;G E lift(Yc,qc&w,X xu,Vd,RNG&r P Yw=Ul;E qz=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)O Zp e0[8]={};T&ko=qz?vx:v4;T pb=Yr v W8*p=&ko[v3*v]V z=0;z<v3;z++)e0[z]|=p[z];}Y l=qz?b:a,h=qz?c:b;Yo=qz?a:b;k<(qz?b:c)Kz pb(Y9)Y p L,t L,n=0,f=0;E fo=u4&&Vk(16)<u4;I kg=-1;F d=0;d<h-l;d Kd k=qz?l+d:h-d-1,x=Y9;E fp=e0[x>>6]>>(x&63)&1 S!fp&&fo&&k==kg){fp=Qe pb(x)Qu fp U n>=wg)O t[n++]=x;if(fo&&((qz?zt[x]:zx[x])>1))kg=k+(qz?1:-1)Wl p[a+f++]=x;Xg!n||!f)O if(qz){Jo(Qy+a,Qy+b,p+a+f);Jo(t,t+n,p+c-n)Wl{Q6(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a);Jo(Qy+b,Qy+c,p+a+n)Vq dg=0,de=0,zo=-w.zi(m),u=Xp(a-1),v=u;ll po=Z5[a],dc Uo i=a;i<=c;i Kd x=i==c?Xp(c):p[i],y=Xp(i);Zj j=sr(u,x),k=sr(v,y);dg+=I(j&Xj-I(k&Xj;de+=I(j Xs-I(k Xs;u=x;v=y;if(i==c)Y4 I d=V4(x,i)S d>8)O zo+=d*w.xe[x];dc+=(po-Z5[Yq[x]])*j2[x];po+=h5[x]Qu Uc+dc>B||dg*V9-de*2e-6-qg*dc*qy+xu<=qd*zo)O Jo(p+a,p+c,Qy+a);s.jb(a,c-1);Uc+=dc;s.Gi+=dg;s.Ei+=de;s.pe();w.kf(s,m,zo);Yg}Xe uj[65536],nq,uk;Xi e1,nt;G E fr(Qm,X8 qd,X&x0 P a=(ji&&Vk(4)Qd)?(Yq[y6[Vk(ji)]]+1)%N:Vk(N)Y jf=Z N-a,Vk(16)<nt?zt[Jw]]:1+Vk(e1))Y b=a+jf,X4[b-1],dj=0,dk=N-jf;F i=a;i<b;i++Uh=Kr;dj=H dj,U5-i+a);dk=Z dk,Ud-i+a)V v:zv[u]Uj X0<a)dj=H dj,X0+1)V U8 Uj X0>=b)dk=Z dk,X0-jf)Qu dj>dk)Jt l=Xp(a-1),h=Xp(b);T q2=X5){Zj z=sr(i,j)Qq I(z&Xj*Xw*Ub-I(z Xs*2.e-6;}Q j6=Qz*(Vh),nu=Qz*(Ve)Q c0=q2(l,x)+q2(y,h)-q2(l,h)-j6*Z5[a]+
nu*Yh[a];Zm zu=U7 Xr;X ry=nq/z6,ss=Ku q3=-1;X qf=c0+ry*uk*uj[U7 Xr]-Z 2.e-3,qd*8);Yo=dj;k<=dk+jf;k++U(k>=a&&k<=b)||(k<a?k:k-jf)<dj||(k<a?k:k-jf)>dk Xd i=Xp(k-1),j=Xp(k)Q z=q2(i,x)+q2(y,j)-q2(i,j)-j6*Z5[k]+nu*Yh[k]Q nx=uj[(zu+k)Xr]*ry;if(z+nx>qf)qf=z+nx,q3=k,ss=nx;Xg q3<0)O A=Z a,q3);Xy=H b,q3)-1;Uk=q3<a?a:b;jc(Xq;x0=H 0.,ss);Yg}Xi c6,ft L[12],nr L;Y1 zz(){Xh P n=Uy xp[12]V Zx{if(Jy<-1e6 Vj x=Jy-j6*pf[u]Y t=Z 11,n)S n==12&&x<=xp[11])D Yn t&&x>xp Kg)xp[t]=xp Kg,ft[v][t]=ft[v]Kg,t--;xp[t]=x;ft[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xi me;Xe u5,jx,wh;Xe m5,mf,fu,zq;G array<ll,3>fv[24];Xi zw;Xi ds,kw;Xe dt;Xi fx Wq;Xi nw,fy;Y3 Zy dw(Wo,K qw&m,I q7 U w.xn){z8(Xq;R Vq*p=K7+y,Kb+y,p,Yy*x);Vz p,t,Yy*y)Vq c5=w.zh;w.zh+=q7;I q4=c5?Kw[A]:0;ll o=Z5[A],r=Yh[A];Yo=A;k<=Xy;k++Wb=Y9;T&z=t4[v];X0=k;Z5[Vy=o+=z.o;Yh[Vy=r+=z.p;I l=w.el[k]=z.e-k,h=w.em[k]=k-z.l,b=w.qt[k]=w.xe[v];w.h7[k]=b*Js,H l,h));Kw[Vy=q4+=w.h7[k]Qu w.zh U!c5)fill(Kw+1,Kw+A+1,0)S!c5)fill(Kw+Xy+2,Kw+N+1,q4);Yi q7)Yo=Xy+2;k<=N Kz Kw[k]+=q7;}Uq}Zs ul{I z2 L[16],vf=0;E xa=Zn Zy jg(){U3 X7(z2[u],16,-1)V Zx J1<Xm;t++Wb=Vn[t]S v>=0)z2[v][t]=u;}}Zs c7{I i,j,k;}Y e2(Yd,I g,c7*vw,I ny U!xa||Xm<4)R 0;Vb u=Jc,v=J[g]Y m=0,l=0,r=0,pl[4],yp[4],t=vf;T c8=X5,Wp U i<j?(k<i||k>j):(k>j&&k<i))vw[m++]={i,j,k};}S++vf>=Xm)vf=0;T pb=X5,I t P a=Qj,b=Kv]Y h=i-1,k=j+1;h=Js,i-zx[a]),k=Z N,j+zt[b]);c8(i,j,k);c8(i,j,h);};Yv dx=2;F z=0;z<Xm;z++){t=(t+1==Xm?0:t+1)Y a=z2[v][t],b=Vn[t]S a==u||b==v Xd i=a==-1?-1:Yq[a]+1,j=b==-1?-1:Yq[b]S i==-1&&j==-1)D E p=l<dx&&a!=-1&&i!=g+1,q=r<dx&&b!=-1&&j+1!=g;F x=0;x<l;x++Uj pl[x]==a)p=Zn F x=0;x<r;x++Uj yp[x]==b)q=false S(p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)c8(g,j,i)S p){pl[l++]=a;pb(i,g,t)Qu q){yp[r++]=b;pb(g,j,t)Qu l>=dx&&r>=dx)Y4}R m;}}zf;Zs Tide{I at=2048,e3[32768]Y jg(ll c,ll g,ll e)K{Zp t=c*Jd+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;R t>>49;}E nz(Yb,X kx)Ug at-e3[jg(Uc+Vx,s.Gi+Qg,s.Ei+Qh)]<=32 Qf vi(Yd){e3[jg(Uc,s.Gi,s.Ei)]=++at;}}mg;Xi n5[24][3],um[24][3];Zs Relief{X q8=0,fz=0,z5,jo,vs,kd=0;float z3 Wq;Zy ja(){q8=0 Qf kf(Yd,X q5){z5=V9;jo=Yu;X x8 L;T f2=Yr u,I v){Zm e=qa[Xk;R pf[u]+vr[v]-(e&Yz*z5+(e X6;};Ye<Wc Kz x8[k]=f2(Y9,J[Vy)Y x=Wc-H 1,N/(zs&256?19:32));V0(x8,x8+x,x8+Wc)Q h=x8[x]+.035*jo S!kd)kd=h;Yj kd+=.22*(h-kd);fz=H.03*jo,kd);q8=.855;q8*=Yt.958-q5,0.,.16)*6.25;vs=.70*jo;U3 Xh)z3[Xk=float(q8*Yt f2(Uv-fz,0.,vs));}Z2 X m6(I x,I y,I z,I h8,I B,I h9)Ug z3[x][B]+z3[y][h9]+z3[z][h8]-z3[x][h8]-z3[y][B]-z3[z][h9];}Z2 X pb(Yb)K{if(!q8||Vr)R 0.;Yf=Xy;R m6(a?Jw-J0,J[b-1],Q9],Jw],J[b],c+1<N?Q9+J0);}}zn;Zs n6{Zs Way{Xo a,b;I dy;Jv Ring{Way tt[2];};Ring mem Wq;Zs m7{Xo i,j,x,y;};m7 vi(Yb,I g P l=A,c=Uk,h=Ul;I zi=g==l?h:g==c?l:c,un=g==l?c:g==c?h:l;Yx=Jc,b=J[g],x=Xp(zi-1),y=Xp(un)Qq{(Xo)a,(Xo)b,(Xo)x,(Xo)y}Qf f3(m7 u U xy)Vp(u.i,u.j),Vp(u.x,u.y);T&h=mem[u.i][u.j]Y n=2;Wp=0;Yn k<n-1&&(h.tt[k].a!=u.x||h.tt[k].b!=u.y))k++Zi;k;k--)h.tt[k]=h.tt[k-1];h.tt[0]={u.x,u.y,mg.at}Vq dz(Yd,I g,ul::c7*ny,I tc P a=Jc,b=J[g];T&h=xy?mem[b][a]:mem[a][b]Y n=2;Wa=0;v<n;v++W8 q=h.tt[v]S!q.dy)Y4 I x=q.a,y=q.b;if(xy)Vp(x,y)Y i=x<0?0:Yq[x]+1,j=y<0?N:Yq[y]S i==g||j==g)D T pb=Yr p,I q,Wp U p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)R;if(p<q?(p<k&&k<q):(k<=q||k>=p))R;if(k==q||k==p)R;ny[tc++]={p,q,k};}S j<N)pb(g,j,i);Yi i>0)pb(i,g,j);J9 tc;}}ps;Zs Memo{Zs Cell{Zm xd;I dy;float mh;}e4[65536];Zm tw(Yb){Zm
x=J[A]*509+J[Uk],y=J[Xy]*509+J[Uk-1];Zm z=(Xp(A-1)+1)*509+Xp(Ul)+1;R x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}e5;Zs n7{G Yv jj=64;I qx=0,jp=Uy vj[24],xl,uh=0;Zy q4(I zp){qx=jj&1?1:jj&2?4:2 S(jj&4)&&uh<.40)qx=1;jp=0;xl=Ks;X7(vj,zp+1,Ks)Qf fc(I d,X xp,X qf,X mi,K qw&b,K qw&a){vj[d]=Ks S!b.b||!qx)R;X x=xp;if(jj&8)x+=.48*(mi-xp)S jj&16)x+=.56*(xp-qf)S jj&32)x+=zq*.008*d;if(jj&64)x-=zq*.013*d;if(jj&128)x-=zq*.046*((a.a==b.a)+(a.b==b.b)+(a.c==b.c)Qc jj&256)x+=zq*.15*(a.a!=b.a&&a.c!=b.c)S(jj&512)&&x<-jx*.51-.058*zq)R;vj[d]=x;if(x>xl)jp=d,xl=x;}E take(I d U qx<=0||jp!=d)O--qx;xl=Ks;jp=0;vj[d]=Ks;if(qx>0){F i=zw;i>d;i--Uj vj[i]>xl)jp=i,xl=vj[i];}Yg}}ky;G Yv e6=5;G E vk(Wo,K qw&m,X mh,Vd,I zp U zp==zw)ky.q4(zp);Zm jg=e5.tw(Xq;T&f4=e5.e4[jg Wr];float c9=mh;if(f4.dy&&f4.xd==jg&&mg.at-f4.dy<4800&&mh<=f4.mh+.024*zq)Jt pl=w.zi(m);fv[zp]={Uc,s.Gi,s.Ei};T no=[]Vu{O}Y v=K2,m,pl,no)S v==w.za)O dw(s,w,m,v);mh-=v*qd;I ga[3]={A,A+Ul-Uk,Ul}Y g=-1;X tx=1e5;T m8=Yr k U k<=0||k>=N)R;I x=J[k-1],y=Y9 Qo Q z=(e&Yz*V9-.002*((e>>19)*Ub)-pf[x]-vr[y]S z<tx)g=k,tx=z;}V t=0;t<3;t Kd k=ga[t];m8(k);n5[zp][t]=Xp(k-1);um[zp][t]=Xp(k);}Yo=zp+1;k<=zw Kz Ym<3;j Kd x=n5[k][j]S x>=0&&Xp(Yq[x]+1)==um[k][j])m8(Yq[x]+1)Qu g>0 Uh=Jc,v=J[g]Y vs=Z kr[u],fy)Y n=Z c6,nr[v])Q qf=zp?-jx:0.,mj=Uy pt=zp?-jx-mf*zq:0.;X m9=zp?fu*zq:0.;qw u6,vl;I e7=N,e8=N;K E u7=zp&&ky.qx>Uy Y6=qf,kh=0.;I kz=vs+n;I gb=kz?nw:Ku z0=0,jf=1;I a0=Jc,b0=J[g];Zj pl=qa[a0][b0];ul::c7 xm[64]Y tc=zf.e2(s,g,xm,e6);tc=ps.dz(s,g,xm,tc)V t=-tc;t<gb;t+=t<0?1:2 P z=vs==n?(z0>>1)+((z0&1)?vs:0):z0;I i=g,j=g;if(z<vs)j=Yq[yy[u*24+z]Xr];Yj i=Yq[ft[v][z-vs]]+1;I va=jf S++z0==kz)z0=0,++jf;if(t<0)i=xm[~t].i,j=xm[~t].j,z0=0,jf=Jx(i==j||i==j+1)D Yx=Z i,j),b=H i,j)Y xi=i==g?a0:Qj,yi=i==g?b0:i==N?N:Kr,xj=j==g?a0:j?Kv-J0,yj=j==g?b0:Kv];Zj one=qa[xi][yj],two=pl+(i==g?qa[xj][yj]:qa[xi][yi]);ll po=Z5[i],pp=Yh[i],O2=Z5[j]-po,P2=Yh[j]-pp;I k0=i>j?H a+1,b-va):Js,a-va),k1=i>j?Z b-1,a+va):Z N,b+va)V zd=0;zd<(t<0?1:2);zd Kd k=t<0?xm[~t].k:zd?k1:k0;if(k==a||k==b)D qw h;I h1=h.a=Z a,k),h7=H b,k),h9=h.b=a+b+k-h1-h7;h.c=h7-Jx(h1==A&&h7-1==Xy&&h9==ga[1]Wn!w.xn&&(w.em[h1]+h7-h9>8||w.el[h9]+h9-h1>8)Xd xk=k?J[k-J0,yk=k<N?Y9:N;Zj h8=one+qa[xj][yk]+qa[xk][yi],r4=two+qa[xk][yk];h.uw=I(h8&Yz-I(r4&Yz;h.ux=I(h8 W1(r4>>19);h.dC=(Z5[k]-po)*P2-(Yh[k]-pp)*O2;X yq=mh+h.uw*V9-.000002*h.ux-h.dC*Qz;I d=w.zi(h)Q f5=Q8(zn.q8 U yq+qd*d+.72*zq<=pt)D yq+=f5=zn.m6(xi,xj,xk,yi,yj,yk)Qu yq+qd*d<=pt Xd p=K2,h,d,Yr z){R yq<=qd*z+pt;}Qc p==w.za||yq<=qd*p+pt Vj vt=mh+jl(s,h,1,qg)+f5;X kx=vt-qd*p;if(kx<=pt)D array<ll,3>xd{Uc+h.dC,s.Gi+h.uw,s.Ei+h.ux}Y ix=zp;Yn ix<=zw&&fv[ix]!=xd)ix++S ix<=zw Wn kx>0 U mg.nz(s,h,kx)||!qo(s,h))D ps.f3(ps.vi(s,h,g));dw(s,w,h,p);Yg}{T gc=Yr x,I y U x==N||y==N)R 0.;X q=Kj Qo Qq q-(e&Yz*V9+.002*((e>>19)*Ub);}Q wa=gc(xi,yj),wb=gc(xj,yk),wc=gc(xk,yi)Q ny=H{Ql Q mk=m5*ny;{X med=wa+wb+wc-ny-Z{Ql Q zv=0.;X gd=Qz*h.dC;{if(zn.q8){wa-=zn.z3[xi][yj];wb-=zn.z3[xj][yk];wc-=zn.z3[xk][yi]Ke xl=H{Ql;{X gf=wa+wb+wc-xl-Z{Ql;zv=.118*ny+.043*med+.344*xl-.175*gf-.009*gd+.019*f5;}}mk+=1.*(zv+.078*zq-mk);}kx+=Z m9,mk)S kx<=(u7?Y6:qf)Xd x=J[h1],y=J[h7-1]S ds-fx[x][y]<kw)kx-=.18*zq;if(kx<=(u7?Y6:qf)||!qo(s,h)Wn kx>qf U u7)vl=u6,Y6=qf,kh=mj;qf=kx;u6=h;mj=vt;e7=x;e8=y;}Yi h.a!=u6.a||h.b!=u6.b||h.c!=u6.c){vl=h;Y6=kx;kh=vt;}pt=H pt,(u7?Y6:qf)-m9);}}Xg u6.b){ky.fc(zp,Y6,qf,kh,vl
,u6);n6::m7 tt=ps.vi(s,u6,g)S vk(s,w,u6,mj,Kp;Yg}fx[e7][e8]=ds;if(vl.b&&ky.take(zp)){n6::m7 tt=ps.vi(s,vl,g)S vk(s,w,vl,kh,Kp;Yg}}}}qw d3;d3.a=A;d3.c=Xy;d3.b=ga[1];d3.dC=-Vx;d3.uw=-Qg;d3.ux=-Qh;dw(s,w,d3,-v);f4={jg,mg.at,c9};O}Zs f6{I pc=0,n L,zb L;Zy kf(Yd){++pc Ua Uh=Y9,v=Xp(k+1)S n[u]&&zb[u]==v)n[u]++;Yj n[u]=1,zb[u]=v;}}X q8 Yp Ug n[a]&&zb[a]==b?Uu X(n[a])/H pc,1)):0.;}}xo;Zs ta{using t2=Zp;G Yv M=3841,r9=8192,h2=12288,r8=4096;Zs Arc{Xo v,kg;Jv n8{I f7,ql;X e9;Jv Set{t2 xd;I f8;ll xv;t2 sig;Jv Map{Set jh[M+1]Y qk=Ku ko[r9]={};Xa V1[4][r8],ql[4][M+1];Zy ja(){qk=0;memset(ko,0,Q5(ko));memset(V1,0,Q5 V1)Vq vf(t2 x){Zm g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yn ko[g]&&jh[ko[g]].xd!=x)g=(g+1)&(r9-1)Qq g Vq pb(t2 x,t2 sig=0 P&i=ko[vf(x)]S!i){i=++qk;jh[i]={x,-1,0,sig}V Q1<4;b++W8&w=V1[b][(sig>>(b*12))&(r8-1)];ql[b][i]=w;w=i;}J9 i;}}f9[2];n8 ra[2][h2];Arc jp L[h2];Xa p[M]L;t2 xd[512],kb[M],tag L,vu[M]Y n=Ku Ux=3840;X q4=0.283,ql=q4;ta(){RNG r(93979)V z=0;z<512;z++){xd[z]=(U7&~511ull)|z;if(z<505)tag[z]=U7&~(t2(r8-1)<<((z&3)*12));}}Zy fc(Yd,X q5 U q5<ql||n>=Ux||n>=M-1)R;V2(Uz,N,p[n++]);ql+=(.985-q4)/Ux Qf tb(Zw,X vh,I xw=0,X qg=1.){V2(Uz,N,p[n])Y r=n+1-xw;X7(kb,r,0);X7(vu,r,0);Map*x=f9,*y=f9+1;n8*u=ra[0],*v=ra[1];x->ja();x->jh[x->pb(0)].f8=0;u[0]={N,-1,0}Q z5=Xw*Ub;X qf=Vs;I end=-1,d4=-1;X x0=0;T w=[&]Yp{Zj h=qa[a][b]Qq(h&Yz*z5-(h X6;}Y by[M]Ua K6 y->ja();Ym<r;j++Wb=p[j+xw][k];kb[j]^=xd[v];vu[j]^=tag[v];by[j]=y->pb(kb[j],vu[j])Vq q=Ku np=Y9,j7=k?J[k-J0;x0+=w(j7,np)Jf[k]*j2[np]*qy*qg;F h=1;h<=x->qk;h++){Set&j3=x->jh[h]S j3.f8<0)D F Q1<4;b++)F t=y->V1[b][(j3.sig>>(12*b))&(r8-1)];t;t=y->ql[b][t]){t2 q7=j3.xd^y->jh[t].xd;I z=q7&511 S(z&3)!=b||z>=N||q7!=xd[z]||lo[z]>k||hi[z]<k Vj vt=-1e30;I arg Uo i=j3.f8;i>=0;i=u[i].ql Vv f=u[i].e9+w(u[i].f7,z)S f>vt)vt=f,arg=i;}vt-=j3.xv*j2[z]*qy*qg;Set&to=y->jh[t];to.xv=j3.xv+h5[z]S q>=h2)D jp[k][q]={(Xo)z,(Xo)arg};v[q]={z,to.f8,vt};to.f8=q;if(t==by[r-1]P zb=k+1<N?J[Vy:N;X f=vt-x0+w(z,zb)-w(np,zb)S f>qf)qf=f,end=k,d4=q;}++q;}Xg!q)Y4 Vp(Uv;Vp(x,y)Qu end<0)R;T u8=J;Yo=end;k>=0;k--W8 a=jp[k][d4];d4=a.kg;u8[k]=a.v;Xg q0(u8)&&w1(u8)>s.h0()+Vs U zy(u8)<=B)s.ja(u8),Vi Yi qg<2.5&&Zo<vh)tb(s,vh,xw,qg==1.?1.5:2.5);}}};G ta wi;Zs Flow{Xa kg L={},pn L={}Y td=Uy wj=1.;Zy u9(Yd,X zl P dif=0,rb=0 Ua Uh=Y9,v=k==Wc?N:J[Vy;dif+=v!=kg[u];rb+=Z 12,abs(pn[u]-k));pn[u]=k;kg[u]=v;Xg++td==1)R;X z=dif+.03*N;X bc=Yt rb/(9.*z)-(1.23-.46*zl),-.55,.55);wj=exp(0.5625*bc);}}uv;Zs bd{I jj=1,gg=12,rc=5;I rd=2048,y7=5;X be=.35,q4=.28;Zs bf{ll qs;X xd;I nh,kx,f2,q7;Jv List{bf a[16]Y n,gh;Zy put(bf q P j=n++;Yn j&&a[j-1].xd<q.xd)a[j]=a[j-1],--j;a[j]=q;}Jv d5{qw m;I mid=0,q7=Uy q2=0,xd=0;};Xe gi(X amp,Zm y4,I u,V6 amp*uj[((y4^Zm(u*509+v))*0x9e3779b9u)Wr];}E gj(Yd,K qc&w,I h,Vd,X xu,X d6,Zm y4,d5&u8){List qx[41],qz[41]Y te[2]={};Xl z5=Xw*Ub;K E n9=vb+s.h6>=1.;Vb f=J[h-1],t=J[h];Zm kd=qa[f][t]V zd=0;zd<2;zd Kd n=zd?N-h:h;T gk=zd?qz:qx;F j8=0;j8<=Z n-1,gg);j8 Kd i=zd?h+j8:h-j8;I u=zd?Kr:Qj S V4(u,h-1+zd)>8||(!j8&&jj==2))D T&q=gk[te[zd]];q.n=0;q.gh=u S!j8)q.put({0,0,h,0,0,0});Yj F jf=1;jf<=Z n-j8,rc);jf Kd c=zd?i+jf:i-jf;qw m;A=zd?h:c;Uk=i;Xy=(zd?c:h)-1 S!qo(Xq)Y4 I q7=K2,m,w.zi(m),[]Vu{O}Qc q7==w.za Xd p=c?Q9-J0,d=c<N?Q9]:N;Zm pl=qa[p][d]+qa[Qj][Kr];Zm jm=zd?qa[p][t]+qa[Qj][d]:qa[p][Kr]+qa[f][d]Y g=I(jm&Yz-I(pl&Yz,r=I(jm W1(pl>>19);ll ca=(Z5[Ul]Jf W9*(Yh[i]Jr[A])-(
Yh[Ul]Jr W9*(Z5[i]Jf[A]);q.put({ca,g*z5-r*.000002-ca*Qz-q7*qd,c,g,r,q7})Qu q.n)++te[zd];}}F Vc<te[0];a++)F Q1<te[1];b++W8&x=qx[a];T&y=qz[b]Y u=x.gh,v=y.gh S(u==f&&v==t)||(jj==3&&u!=f&&v!=t))D Zm e=qa[Xk Y g=I(e&Yz-I(kd&Yz,r=I(e W1(kd>>19)Q vm=g*z5-r*.000002+xu;X wk=gi(d6,y4,Uv Q pw=Qb;Z8<x.n;i++W8&l=x.a[i]S n9&&l.xd+y.a[0].xd<pw)Y4 Ym<y.n;j++W8&z=y.a[j]S n9&&l.xd+z.xd<pw)Y4 qw m;A=l.nh;Xy=z.nh-1;Uk=Wd+1;m.j=X0;Qg=g+l.kx+z.kx;Qh=r+l.f2+z.f2;Vx=l.qs+z.qs;I q7=l.q7+z.q7;X d=W0,1,qg)-qd*q7;if(d+xu<=0 Vj zh=d+xu+wk;if(zh>u8.xd)u8={m,h,q7,d,zh},pw=Qb;}}J9 u8.mid!=0;}Y1 tf(Wo,K d5&u8 W8&m=u8.m;I h=u8.mid;T b=Qy S Uk<h)rotate(b+A,b+Uk,b+h)S m.j>h)rotate(b+h,b+m.j,b+Ul);Ji Uq w.kf(s,m,u8.q7);}E re(Wo,RNG&r,X8 qd P h=1+Vk(Wc)S ji&&Vk(8)<y7)h=Z Wc,Yq[y6[Vk(ji)]]+1);d5 a;Zm y4=U7 S!gj(s,w,h,Q0,ui[y4&4095]/z6,be/z6,y4,a))O tf(s,w,a)S!w.zh)Vi Yg}};Y1 j9(Yd){F Vc<N;++a){m2[a]=-1e9;F c:q9[a])m2[a]=H m2[a],sv(a,c)*Xw Vg(a,c)-pg*vr[c]);}}Y1 gl(Wo,Zm qe){xy=!xy;Vp(h5,j2);Vp(zv,x6);Vp(v4,vx);Q6(ys.Z1,ys.Uf);Xn P l=lo[i];lo[i]=Wc-hi[i];hi[i]=Wc-l;t4[i]={I(h5 W9,Qi};Vp(pf[i],vr W9;xc[i]=0;Ym<i;j++){Vp(SR[i*N+j],SR[j*N+i]);Vp(kv[V7,kv[j]W9;Vp(dh[V7,dh[j]W9;Vp(qt[V7,qt[j]W9;Vp(fx[V7,fx[j]W9;}}J1<Xm;t Kd a L;X7(a,N,-1)V Zx{I v=Vn[t]S v>=0)a[v]=u;}U3 Vn[t]=a[u];}qh.ug();T rf=[&](qb&x){Q6(x.p.Z1,x.p.Uf);x.jb(0,Wc);};Vp(zt,zx)S xo.pc){f6 fd{};fd.pc=xo.pc;X7(fd.zb,N,-1)We a Kd b=xo.zb[a]S b>=0)fd.zb[b]=a,fd.n[b]=xo.n[a];}xo=fd;Xg uv.td P pl L;X7(pl,N,N)We a++){pl[uv.kg[a]]=a;uv.pn[a]=Wc-uv.pn[a];}V2(pl,N,uv.kg);}rf(s);rf(xr);w.ja(s)Ua)Kw[Vy=Kw[k]+w.h7[k];Z8<Kx;i++)Q6(wi.p[i],wi.p[i]+N)Y cb L,cc L;U3{Yx=U5,b=Ud V v:zv[u])a=H a,X0+1)V U8)b=Z b,X0-1);cb[u]=a;cc[u]=b;}Xl m6=.47,dis=.65,qs=.72;U3 Xh)if(Jy>-100. P i=Wd,j=X0;T tg=Yr a,Wp,I d P q3=k-(d<k)Q gm=X((Z5[k]Jf[d])*j2[a]-(Yh[k]Jr[d])*h5[a])*qy;I va=Js,H cb[a]-q3,q3-cc[a]))Qq qs*Yt gm,-.4*zq,2.*zq)+dis*zq*Uu.24*va);}Q et=Z tg(u,j,i),tg(v,Jg,j));Jy=sv(Uv*Xw-Ja(Uv-.075*Qx-m6*(et+zq*.55*abs(i-j)/N);}kt(Hc);j9(s);ph(s)Xu Yv uo=32,ti=5;G constexpr X ty=.29,bg=1.3;G E arch(Wo,RNG&r,X8 qd Uh=Vk(N)S ji&&Vk(3)Qd)u=y6[Vk(ji)]Y v=u3[u][Vk(32)]Xr;if(Vk(3)Qd&&nr[u]){v=u;u=ft[v][Vk(Z nr[v],5))]Vq b=Wd+1,c=X0 S b+2>c)Jt l=Z b,1+Vk(ti)),q=Z N-c,1+Vk(ti)Qc Vk(2))l=zx[u]S Vk(2))q=zt[v]Y a=b-l,d=c+q;if(a<0||d>N)Jt dj=H{b+1,U5-4,X3-5}),dk=Z{c-1,Ud+6,Xt+5}Qc dk<dj)O ll h1=Ve,r3=Z5[d]Jf[c],r5=Vh,r6=Yh[d]Jr[c]Y X4[d-1],i=a?Jw-J0,j=d==N?N:J[d],f=J[b],t=Q9-1];Zm pb=qa[i][f]+qa[t][j]+qa[Xk;Zm sub=qa[i][x]+qa[u][f]+qa[t][v]+qa[y][j]Q y9=bg/z6;X qf=0;bd::d5 u8;F h=dj;h<=dk;h Kd k=J[h-1],z=J[h];Zm h8=pb+qa[k][x]+qa[y][z],B0=sub+qa[k][z];qw m;Jb=b;m.j=c;Xy=d-1;Qg=I(h8&Yz-I(B0&Yz;Qh=I(h8 W1(B0>>19);Vx=(Z5[h]Jf[b])*r5-(Yh[h]Jr[b])*h1+(Yh[c]Jr[h])*r3-(Z5[c]Jf[h])*r6;X kh=ui[U7&4095]*y9;X gn=Qg*Xw*Ub-Qh*2.e-6-Vx*Qz+kh;if(gn+qd*w.zi(m)<=qf)D qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;T no=[]Vu{O}Y qx=K2,p,w.zi(p),no)S qx==w.za Xd qz=K2,p2,w.zi(p2),no)S qz==w.za Vj q7=W0,1,qg)+kh-qd*(qx+qz)S q7<=qf||!qo(s,p)||!qo(s,p2))D qf=q7;u8={m,h,qx+qz,q7,q7}Qu!u8.mid)O bd::tf(s,w,u8)S!w.zh)Vi Yg}Zs Drift{Xo lag[32]L;I at=Uy bh=-1;X u9(Yd,I n,X d7,I kl,X py,X j6 P up=0,jg=at++%n;Xn Uh=Kr,v=Xp(Jg);up+=lag[jg][u]!=v;lag[jg][u]=v;Xg at<=n)R 1.;X uq=(up+.05*N)/(kl+.05*N)Q np=(N*(1.-exp(-py*8192*n*.46/N))+.05*N)/(d7+.05*N)Q rel=Yt uq/np,.35,2.5)S bh<0)bh=rel;bh+=.17*(rel-bh)Qq pow
(bh,j6);}}bj;Zs Purse{X c L,p L,g9 L,bb L;Zy jm(){V2(pf,N,g9);V2(vr,N,bb);V2(pf,N,c);V2(vr,N,p)Qf bk(){V2(g9,N,pf);V2(bb,N,vr)Qf go(Yd Vv u2=.05;X we=.92;X rg=.1;F i=1;i<N;i++Uh=Qj,v=Kr;Zm q=qa[Xk Q gp=(q&Yz*V9-(q X6;X err=gp-c[u]-p[v]Q d=u2*Yt err,-zq,zq)Q r=.5;c[u]+=r*d+rg*u2*(g9[u]-c[u]);p[v]+=(1.-r)*d+rg*u2*(bb[v]-p[v])Ke y=0;Xn){pf[i]=g9[i]+we*(c[i]-g9 W9+y*.5;vr[i]=bb[i]+we*(p[i]-bb W9+y*.5;}}}k2;Zs Filter{X pz=-0.9926;E ml(Yb,X gn,X xu,X q5,X8 wl,E paid,K qc&w,X qd U gn+xu<wl-1.78*zq)O T x8=X5 U i<0||j==N)R 0.;I x=Kr,y=Kv];Zm q=qa[x][y]Qq(Kj-(q&Yz*V9+(q X6)/zq;};Yf=Ul;X d0=x8(a-1,b),d1=x8(b-1,c),d2=x8(c-1,a)Q h=H{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})Q q=(gn+xu)/zq;X xd=(0.37025)*(1.)+(0.1487)*(q5)+(1.2146)*(1./(z6*zq))+(0.09235)*(Uu xu/zq))+(0.4611)*(Z 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Yt Vx*Qz/zq,-1.,1.))+(-0.46725)*Ka(q5>=u5))Q p0=x8(a-1,a),p1=x8(b-1,b),p2=x8(c-1,c);xd+=(1.4348)*(H{p0,p1,p2}));xd-=(0.273175)+.9926;{X wm=h;if(zn.q8 W8 back=X5){R i<0||j>=N?0.:zn.z3[Kr][Kv]]/zq;};wm=H{d0-U4 a-1,b),d1-U4 b-1,c),d2-U4 c-1,a)})Ke tip=zn.pb(Xq/zq;X kv=q-.55*wl/zq-.41*h-.215*g+.295*H{p0,p1,p2})+1.255*wm+.14*Vx*Qz/zq+.28*tip+.131*(c-a<=4)+.071*(b-a==1||c-b==1)-.09*(ds-fx[Jw]][Q9-1]]<kw);xd+=.33*(kv-.95-xd);}E bl=xd>=pz;pz=Yt pz+.0022*(bl-(.72*(.45+q5))*paid),-6.,2.)Qq bl;}}d8;Xe ma(Yd,I u,I v,X q2,I uz Vv cd=1./(Yu)Q y=q2*cd;X x=Yt y-cd*(pf[u]+vr[v]),-1.,1.)Q z=y-cd*(k2.g9[u]+k2.bb[v])Q rep=zn.q8?cd*zn.z3[Xk:0.;X ce=uz/X(H 1,Xm))Q f=uf;X q=(6.16-3.86*f)*x-.078*y-2.64*Uu Qx*cd)-3.62*H 0.,x)-.28*rep+(3.69-2.27*f)*ce+2.64*z-6.36*(Jy<-10.)+.69*yt(v,u)+5.13*H 0.,z)-.84-.45*f-.88*Uu jd*cd)S zk&16 Vv d9=(11.1-12.57*f)*x-.126*y-.602*Uu Qx*cd)-8.87*H 0.,x)-8.13*rep+(3.44+1.23*f)*ce+.78*z-7.5*(Jy<-10.)+.11*yt(v,u)+6.57*H 0.,z)-1.28+.97*f-.18*Uu jd*cd);q=.24*q+.76*d9;J9 q;}Y1 gq(Zw,Xv,Qt,X be=C,X mu0=Jn U be>.5&&N>=50)ke(U1);k2.jm();zn.ja()Q p3=.12;Xl rh=0.11,bm=1,bn=0.982,CH=0.059,fade=.058;Vb jj=1,qp=4,y7=6;Xl gr=1.82,tz=.35,pEnd=0.747;dq=2;ex=.6;X qq=1./vd;jw=29000/(qq*100+.002);Vm){xc[i]=0;Ym<N;++j)kv[V7=I(jw*(qq*sv(i,j)-Ja(i,j)));}jw*=qy;Xl ri=0.874,fn=1.4,rho=.27,ve=.05;X bh=-1;I gs L;Xn)gs[Kr]=Xp(Jg)Y ya=8;Vb rj=256;nq=1.18;uk=1;e1=7;nt=5;if(N>=50)for(X&d:uj Vv u=(Y5(1048576)+.5)/1048576.;d=-log(-log(u));}m5=.82;mf=.34;fu=.7;zq=Yu;me=12;wh=1.63;nw=30;fy=5;u5=.039;Xl gt=0.76,rk=1,nd=1.5;Vb uz=8;dt=.30;kw=3;Xl rm=2.52;c6=fy;if(c6&&N>=50)zz()Q zl=0;Xl ramp=rm*1.875,cf=.018;Vb rn=7;wg=4;u4=6;fl=4;fm=GAP;Z8<4096;i++)ui[i]=-log((i+.5)/4096.);eh=zk&8?10:13;uy=zk&8?7:4;fj=2;GAP=6;fk=6;ej=1.5;j7=.06;en=.05;K E bo=N>=20,q6=be>0.5;if(q6){Xm=qh.vf=0;X7(zt,N,1);X7(zx,N,1)Ke zj=0.001+38.0*Z 0.01,Xw)Q T0=bo?zj*(q6?0.38:0.135):be*pj(s,qu,1)Q Tend=bo?zj*0.055:T0*1e-4;X z6=C/T0,adj=Jn;long zb=Uy q4=Zo,gu=C/H 1e-9,qi-q4);Vi long xf=0,ze=0;qc j4;qb ro;X xl=-Z7 Y gv=0 Zi K T&ko:x6)gv+=I(ko Z0);K Zm qe=N<50?0u:(4*gv<N?6:13);Vb fq=15-jj;if(qe)fi(qe);E p4=Wu&&Uc<=B;if(p4){X7(j4.xe,N,4);j4.ja(s);j4.xn=Qe U3 if(U5||Ud!=Wc)j4.xn=Zn}X yb=C;I z4=0;Xl m0=(Wu)?ku(s):Jn;X ki=fade,wn=tz;I k3=Uy x2=0.;X qd=Jn,qg=C;T k4=[&](){p4=false S!Wv)R;T p=x7(J)S q0(p)&&zy(p)<=B)s.ja(p);Yj s=xr;Wv=0;Vi}Y yd=0,mid0=0,rp=Uy ur=.625;X tj=.385;constexpr X sens=.92,bp=1.1,bq=.28;Yv tau=15;G bd ne;RNG br(qu.s^0xabb195c18ULL)Zi;;ze++U(ze&255)Qd Vv t=Zo;ds=1+kw+I(ze>>10)Q3*gu;zl=q5;
ky.uh=q5;me=q5<.44?12:12;ya=q5<.42?10:11 S!Qa Vv p5=Yt(.715-Uc*qy)*4.1,-.46,1.)Q Ux=Yt(1./Xw-44000.)/14500.,-1.,1.)Q ye=Yt 1.-gv/(1.85*N),-.5,1.);x2=Yt.42*Ux+.61*ye+.18*p5,-1.,1.)S zs&4)ki=Yt.077+.041*p5+.016*Ux+.008*ye,.044,.144)S zs&8)ki=Yt.076+.025*p5+.014*Ux+.005*ye,.052,.112)S zs&16)wn=Yt.36-.21*p5+.074*Ux-.094*ye,.085,.72)S zs&32)mf=Yt.325+.0031*(s.h6/N-64.)+.014*p5,.239,.43)S zs&64)k3=x2>.23?1:x2<-.41?-1:Q8(zs&128)k3=x2>.38?2:x2>.02?1:0;}uf=q5;jd=1./z6;fj=(q5<.45?2:4)+k3;if(p4&&q5>=tj&&q5<.956&&!Qa){tj+=.25;p3=q5;k2.bk();gl(s,j4,qe);zf.jg();k2.jm();xl=-1e20;T bt=[](T ko P kg L;X7(kg,N,-1);Xn)if(ko[i]>=0)kg[ko[i]]=i;V2(kg,N,ko);};bt(gs);Ye<Z tau,bj.at)Kz bt(bj.lag[k])Qu p4&&q5>=p3){p3=q5+.052;if(q5>=.12&&q5<.959)zn.kf(s,q5);Yj zn.q8=0.;Xg p4&&q5>=ty&&!(ze&(uo-1)))Ym<H 1,256/uo);j++)xf+=arch(s,j4,qu,z6,Q0)S p4&&ne.jj&&q5>=ne.q4&&q5<.982&&!(ze&(ne.rd-1))&&ne.re(s,j4,br,z6,Q0))++xf;if(Wu&&q5>=.08+xo.pc*.15)xo.kf(s)S Wu&&!Qa)uv.u9(s,q5)S Wu U!Kx&&q5>=wi.ql){k2.bk();ke(Xw);kt(Hc);k2.jm();}wi.fc(s,q5)Qu Wu&&q5>=ur&&q5<.975&&!Ut){ur+=.085;qb b=xr;X f=xs;wi.tb(b,qi,Js,Kx-960)Qc xs>f+Vs&&xs-s.h0()+qd*Wv>(qg-1)*(xr.qs-Uc)*qy){s=xr;if(p4){Wv=0;j4.ja(s);}}Xg N>=20&&Qa Qd U!ze||(ze&Xj==0)j9(s);ph(s)Qu qe U q5>=.03 U!(ze&4095))k2.go(s)Qu Kh)vg(s,qu)S q6&&(ze&4095)Qd Vv f=s.h0(Qc f>xl){ro=s;xl=f;Xg(ze&(zf.xa?32767:Xj)Qd U zf.xa&&Xm==16 U!(yd%8))qh.vf=12+rp++%4;Yi!(yd%2))qh.vf=6+mid0++%6;Yj qh.vf=yd/2%6;}yd++;qh.fc(ro);zf.jg();xl=-Z7;}Xg(ze&511)Qd Uh=Ur ze>>8)%N);ff(s,u);ff(s,(u+1)%N);wf(s,u);wf(s,(u+1)%N);fh(u,qe);fh((u+1)%N,qe)Qu q6)qg=C+wn*m0*H Jn,C-q5/pEnd);Yi mu0>Jn)qg=C+mu0*H Jn,C-1.2*q5)Qu p4 Vv u=q5/bn;if(u>=C)k4();Yj{if(ze&&!Wv)++z4;if(ze&&Kh){yb=Yt yb*exp(.10*(CH*.18-z4/32.0)),.04,4.0);z4=0 S!j4.xn&&(ze Xr)Qd)j4.c2(s);}qd=zj*.075*.25*yb*pow(2.0/.075,u*u);}Xg bo&&ze&&Kh Vv rate=(xf-zb)/8192.0;X rq=qe&&q6?ki:0.01;X py=gr*(qe?1.2:C)*(q6?0.019:0.003)*pow(rq,q5*(1+rh*(1-q5))*bm)Y yf=0;Xn P&h=gs[Kr],v=Xp(Jg);yf+=h!=v;h=v Ke d7=N*(1-exp(-fn*py*8192/N))Q uq=yf/(d7+.02)S Wu){uq*=uv.wj;if(q5>=bq)uq*=bp*bj.u9(s,tau,d7,yf,py,sens)Qu bh<0)bh=uq;bh+=(uq-bh)*rho;X u2=Yt-ve*log(.025+ri*bh+(1-ri)*rate/(py+1e-6)),-.06,.06);adj=Yt adj+u2,-1.8,C);zb=xf;}z6=C/(T0*pow(Tend/T0,q5)*exp(adj));}jx=wh/z6;qw m;X x0=-Jx(qe&&ze%rj==0 U!fr(U0,z6,qg,p4?qd:0,x0))D}Yi qe&&(qu.s>>60)<(Zm)jj U!((qu.s&7)?ey(U0,qp,y7):four(U0,qp,y7)))D}Yi qe&&Ur qu.s>>60))<jj+fq U Vu(qu.s>>48&15)<ya U!fan(U0,z6,Q0*Z 10,Wv),x0))D}Yi!ew(U0))D}Yi!u0(U0,qe)Vj d=W0,1,qg)S p4){d+=zn.pb(Xq Y pl=j4.zi(m)Q xu=Q4;T bv=[&]Ka wl U Vr||zl<cf)R;X wo=xu*(rm+zl*zl*ramp)S zl>=u5+.01&&d+wo<=wl&&Ur qu.s>>34)&15)<uz U d+wo+nd*zq<=wl&&d+xu+1.78*zq<=wl)R;T x8=Yr a,I b U a<0||b>=N)R 0.;I X4[b]Qo Qq Kj-(e&Yz*V9+(e X6;}Q ny=H{x8(A-1,Uk),x8(Xy,A),x8(Uk-1,Ul)});wo=rk*wo+gt*ny;Xg d8.ml(s,m,d,xu,zl,z6,qg,wl,d+wo>wl,j4,qd)&&qo(Xq){zw=zl>=u5?me:Q8(vk(s,j4,m,d+xu,Q0,zw)){mg.vi(s);++xf S!Wv)Vi}}}S d+xu+qd*pl<=0){bv(0);D}T xt=Yr x){R d+xu<=qd*x;}Y q7=j4.zo(s,m,pl,xt)S q7==qc::za||xt(q7)U!Vr&&zl>=cf P z0=J[A],z1=J[Uk]Y pay=j4.xn?0:j4.qt[A]*j4.qv(z0,A+Ul-Uk)+j4.qt[Uk]*j4.qv(z1,A);bv(qd*(pay-pl));}D}if(mg.nz(s,m,d+xu-qd*q7)Wn!(Vr==2?y8(Xq:Vr?jk(Xq:qo(Xq)U!Vr&&I(qu.s>>50&15)<rn&&lift(s,m,j4,xu,Q0,qu)){xf++S!Wv)Vi}D Xg!Vr){dw(s,j4,m,q7)Wl{z8(Xq;j4.kf(s,m,q7);}mg.vi(s)Wl{if(d<0&&d+(Q4)<=0 Wn!je(Xq)D z8(Xq;}xf++S!Wv&&(d>0||p4||qg!=C)&&Uc<=B)Vi
}k2.bk();k4();Vi ji=0 Xu uint16_t jq Wq;Xi zg=0;Y1 ua(U!Kx){zg=0;R;}Vm)memset(jq[i],0,Q5(uint16_t)*N)V r=0;r<Kx;++r){K Xa*ko=wi.p[r];Ye+1<Wy)jq[ko[k]][ko[Vy]++;}zg=Kx;}Qs jr(Yx,I b U a<0||b<0||a>=N||b>=N||!zg)R Jn;R Z C,X(jq[a][b])/zg);}LX Zs rr{using t2=Zp;Zs vn{t2 a,b;vn operator&(vn x)Ug{a&x.a,b&x.b};}vn operator|(vn x)Ug{a|x.a,b|x.b}Qf tw(Wp){K3|=Je(k&63)Qf del(Wp){K3&=~(Je(k&63))Vq V1()Ug a?Y7(a):64+Y7(b)Vq pop(U a P i=Y7(a);a&=a-1;R i Vq i=Y7(b)+64;b&=b-1;R i;}E has(Wp)Ug(K3>>(k&63))&1 Vq qk()Ug Jp(a)+Jp(b);}operator E()Ug a||b;}};G vn qr(I i){R{i<64?(Je i)-1:Ws,i<=64?0ULL:(Je(i-64))-1}Xu Yv M=128,r9=1<<16,h4=1024,h2=24;Zs Job{I at,to,bw,t0,j3,zb,jf,qi;ll o,p;vn zv,gw;Jv rs{vn yq,g8;I tm,zb;Zm rt;X q2;Jv Ed{X gn,f;Zm ru;I src;Xo vo;Jv Back{Xo gx,vo;}Y qp=244,mo=15,kz=112,t1=6;X x3=1.;X et=0.188,wk=.044,bx=.24,disp=.12;I mp[h4*(h2+8)]Q mi=.11,rw=126;X bz[4096]Q gy=.1,mix=1.37,ya=0.81,grip=1;I brk L={}Y rx=5,land=2;X k3=1.04,b3=.6,wide=1.4;Wz>ml(Jz P n=Z{N,126,kz/2+Y5(kz)}Qc Uw>=ya P q4=Y5(N-n+1)S Y5(5)Qd)q4=Y5(2)?0:N-n;X7(brk,N,1)Qq{q4,q4+n}Vq qk=Z land,(n+10)/11)Q jo=Yu,p5 L,vt L;I k5 L,vm[2]Y qx=N,qz Uo i=1;i<N;i Kd a=Qj,b=Xz]Q ev=sv(Um*Xw-Ja(Um;p5[i]=(ev-grip*(pf[a]+vr[b]))/jo+mix*(zg?jr(Um:xo.q8(Um);k5[i-1]=i;}p5[0]=.5;X g=1.e6;I V1=Y5(N),Y6=Y5(N)V r=0;r<rx;r Kd i=1+Y5(Wc),a=Qj Y ea=Z kr[a],14)S!ea Xd u=q9[a][Y5(ea)]Y j=Wd S!j||abs(j-i)<n/6||abs(j-i)>b3*N Vj b=p5[i]+p5[j]+(pf[a]+vr[u]-sv(a,u)*Xw+Ja(a,u))/jo;if(b<g)V1=i,Y6=j,g=b;}vm[0]=V1;vm[1]=Y6;X fuzz=gy*(.5+Uw)Q w=wide*Z N,H n,I(n*(1+Uw))))V i=1;i<N;++i P d=N;Ym<qk;j++)d=Z d,abs(i-vm[j]))Q z=(d*qk-.42*n)/w;X near=z;vt[i]=near+k3*p5[i]-fuzz*uj[Xx Xr];brk[i-1]=0;}V0(k5,k5+n-1,k5+Wc,[&]Yp{R vt[a]<vt[b];});Ye<n-1;k Kd i=k5[k];qx=Z i,qx);qz=H i,qz);brk[i-1]=1;}qx=Js,qx-1);qz=Z N,qz+1)S qx<n/6)qx=Q8(N-qz<n/6)qz=N;R{qx,qz}Vq kj=0,tab[r9]={},loc[r9],own L,js[M],xg;Zm xd[M]Q q2[M][M],b4[M],j7[M],z5,jo;ll po[M],pp[M]Y pi[M];Job vo[M];Ed y2[h4*(h2+8)];rs Xb[h4],un[h4];Back cg[M][h4];rr(){RNG gen(212733)Zi T&x:xd)x=gen.ql()Ke w Yp K{Zj e=qa[a][b]Qq(e&Yz*z5-(e X6 Qf nf(Jz,I l,I r,E uu){jo=Yu;z5=Xw*Ub;I m=0;X7(own,N,-1)V i=l;i<r;P j=Jg;Yn j<r&&!brk[j-1])++j;Job&z=vo[m++];z.at=i;z.to=j;i=j;}xg=m;if(uu)Q6(vo,vo+m);po[0]=pp[0]=pi[0]=0;Z8<m;i++W8&z=vo[i]Y a=z.at,b=z.to;I tx=0,xl=N;Vw Uh=Y9;own[u]=i;tx=H tx,U5-k+a);xl=Z xl,Ud-k+a);}z.jf=b-a;z.bw=uu?r-xl-z.jf:tx-l;z.t0=uu?r-tx-z.jf:xl-l;z.o=Ve;z.p=Vh S uu)Vp(z.o,z.p);z.j3=J[uu?b-1:a];z.zb=J[uu?a:b-1];po[Jg]=po[i]+z.o;pp[Jg]=pp[i]+z.p;pi[Jg]=pi[i]+z.jf;js[i]=i;}sort(js,js+m,X5){R vo[i].t0<vo[j].t0;});Z8<m;i++)vo[js[i]].qi=i;I zi=l?J[l-J0,ql=r<N?J[r]:N;vo[m].zb=uu?ql:zi;vo[m].j3=uu?zi:ql;T gz=[&]Yp{R uu?w(b,a):w(Um;}V Vc<=m;a++Uh=vo[a].zb,b=a==m?0:a+1,v=vo[b].j3;X z=gz(Uv;j7[b]=z;b4[a]=(u==N||v==N)?z*.5:((1-bx)*.5*(z+(uu?vr[u]-pf[v]:pf[u]-vr[v]))+bx*(uu?vr[u]:pf[u]));}Z8<=m;i++){Job&d=vo[i];d.gw={};d.zv={}S i<m)Yo=d.at;k<d.to;k++Wb=Y9 V a:(uu?x6[v]:Kf)Uj own[a]>=0&&own[a]!=i)d.zv.tw(own[a])Ke xp[h2]Y nn=0,ind[h2]Y k=i==m?0:Jg;Ym<=m;j++Vv zo=gz(d.zb,vo[j].j3)-j7[j]+b4[j?j-1:m]-b4[i];q2[V7=zo/jo;if(zg&&j!=m&&j!=i&&j!=k Vv ns=uu?jr(vo[j].j3,d.zb):jr(d.zb,vo[j].j3)S ns>0.01)zo+=0.12*jo*ns;Xg j==m||j==i||j==k Vj z=zo-disp*jo*(.014*abs(pi[k]-pi[j])+.2*Z 4,H{0,vo[j].bw-pi[k],pi[k]-vo[j].t0}))Qc nn==mo&&xp[nn-1]>=z Xd t=Z nn,mo-1);Yn t&&xp Kg<z)xp[t]=xp Kg,ind[t]=ind
Kg,--t;xp[t]=z;ind[t]=j;nn=Z nn+1,mo);}Ym<nn;j++)d.gw.tw(ind[j]);}}Zy dq(Zw,Xv,I l,I r,E uu,X vh){nf(s,qu,l,r,uu)Y m=xg;rs*x=Xb,*y=un;x[0]={qr(m),qr(m),0,m,0,0}Y n=1,qf=-1,ix=Uy xl=1.e-12,tx=-1.;I wp=0,id0=-1;X ev=et*jo*(.4+1.2*Uw),eta=wk*jo*1.7*Uw Q d3=x3*qy/jo;ev/=jo;eta/=jo;Z8<4096;i++)bz[i]=eta*uj[Xx Xr];Ye<m&&n;k++K6 I ea=0;kj++Y yg[256]={}Q floor=tx-mi;vn b5={~qr(k+1).a&qr(m).a,~qr(k+1).b&qr(m).b};Ym<n;j++W8&t=x[j];vn a=t.yq;I w=js[t.g8.V1()],yh=vo[w].t0,at=t.tm;if(yh<at Xd v=t.zb;vn um={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}Y gaps=um.qk();vn k6=(um|vo[v].gw)&a;I kd=um.V1(Qc kd+1<m&&a.has(kd+1))k6.tw(kd+1)S yh==at)k6={},k6.tw(w);Yn k6 P i=k6.pop();T&z=vo[i]S z.bw>at||z.t0<at||(i!=w&&yh<at+z.jf)||(z.zv&a)Xd g=gaps+I(i&&a.has(i-1))+I(a.has(Jg))-Jx(g>t1)D ll h9=Q8(i!=kd){vn b=a&qr(i);Yn b Uh=b.V1()Y e;if(u<64){t2 kb=(~b.a)&(Ws<<u)S kb){e=Y7(kb);b.a&=(Ws<<e)Wl{e=64;b.a=0;}}Yj{t2 kb=(~b.b)&(Ws<<(u-64));e=64+Y7(kb);b.b&=(Ws<<(e-64));}h9+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}X d=t.q2+q2[v][i]-h9*d3;vn f7=a;f7.del(i)S f7.a==b5.a&&f7.b==b5.b Vv qs=d+q2[i][Vy S qs>xl)xl=qs,qf=k,wp=j,id0=i;}Zm h=t.rt^xd[i]Y b=(h+xd[i]*13585u)Wr;X fit=d-ev*g+bz[Xx&4095]S fit<floor&&n>qp/2&&h!=0 Xd e;if(tab[b]==kj&&y2[loc[b]].ru==h&&y2[loc[b]].vo==i){e=loc[b]S d<=y2[e].gn)D yg[mp[e]]--Wl tab[b]=kj,loc[b]=e=ea++Y bin=84+I(Yt(fit-tx)*rw,-84.,171.));yg[bin]++;mp[e]=bin;y2[e]={d,fit,h,j,(Xo)i};}}I t1=qp,vp=255;Yn vp>0&&t1>yg[vp])t1-=yg[vp--]S ea>=qp)tx+=(vp-84)/rw;Yj tx=H-2.5,tx-.2);n Uo Vc<ea&&n<qp;a Kd b=mp[a]S b<vp||(b==vp&&--t1<0)Xd j=n++;T&c=y2[a]Y i=c.vo;T&z=vo[i];T&t=y[j];t=x[c.src];cg[k][j]={(Xo)c.src,(Xo)i};t.q2=c.gn;t.yq.del(i);t.g8.del(z.qi);t.tm+=z.jf;t.zb=i;t.rt=c.ru;}Vp(x,y)Qu qf>=0 P ids[M];ids[qf]=id0;ix=wp;Yo=qf-1;k>=0;k--W8 z=cg[k][ix];ids[k]=z.vo;ix=z.gx;}T p=J;Yx=uu?r-pi[qf+1]:l;Ye<=qf;k++W8&z=vo[ids[uu?qf-k:k]]V j=z.at;j<z.to;j++)p[a++]=Kv]Qu!q0(p))R;if(zy(p)>B)x3=Z 32.,x3*1.35);Yj{x3=H 1.,x3*.91)S w1(p)>s.h0()+1.e-12)s.ja(p),Vi}}}Zy tf(Zw,Xv,X vh){Yn Zo<vh W8[l,r]=ml(s,qu)Y a=r-l;dq(s,qu,l,l+a,Y5(2),vh);}}};Y1 b6(Zw,Qt){W>us(N),wq(N);E k7=Qe Yn k7&&Zo<qi){k7=Zn F Vc<N&&Zo<qi;a++)F jf=1;jf<=4;jf++)F dir=0;dir<2;dir++)F d=1;d<N;d++){qw m;Vr=Q8(dir==0){Jb=a+jf;Xy=Uk+d-1 Wl{Uk=a;Xy=a+jf-1;A=a-d;Xg A<0||Xy>=N||Uk>Xy)Y4 jc(Xq S W0,1)>Vs&&je(Xq){z8(Xq;k7=Qe}Xg Ky)Y4 Vm P fs=N,lp=-1;Wa:x6[Kr])fs=Z fs,X0)V u:zv[Kr])lp=H lp,Wd);us[i]=fs;wq[i]=lp;}F Vc+2<N&&Zo<qi;++a P x=Jw],cMax=Z{Wc,hi[x],us[a]-1})V c=a+2;c<=cMax;++c P y=Q9]S lo[y]>a||wq[c]>=a)D qw m{};Vr=1;Jb=-1;Xy=c;ue(Xq S W0,1)>Vs&&kq(Xq){z8(Xq;k7=Qe Y4}}}}Vi}Y1 xx(qb&x4,Ui&xz){qb x5;x5.ja(xz);E b7=x4.qs>B?x5.qs<x4.qs:x5.qs<=B&&x5.h0()>x4.h0()+Vs;if(b7&&q0(xz)){x4=Qw(x5);qn(x4);}Q7 wr(Zw,Xv,I qx,I qz,X kk){Zs ch{W>k8,wt;Zh<ll>xv{0};}xh[2];W>cj(N,-1),xp(N,0)Y zd=0;Vb c3=1+Y5(6);Yo=qx;k<qz;P vh=Z qz,k+1+Y5(c3))Zi;k<vh;++k Wb=Y9;ch&c=xh[zd];cj[v]=zd;c.k8.Wk;xp[v]=I(c.k8 Z0);c.xv.Zk c.xv.U4)+Us);}zd^=1;Xg W2.Y8)R;F d=0;d<2;++d)Wa:xh[d].k8 P yl Uo u:Kf Uj cj[u]==1-d)yl=H yl,xp[u]);xh[d].wt.Zk yl);}Vb n0=J2 Z0,n1=W2 Z0,p6=2*(n1+1);Xl q1=-1e100;Ju>dp((n0+1)*p6,q1);Zh<Zm char>z2(dp Z0,0);Vb zi=Xp(qx-1),un=Xp(qz);Xl mq=U1;T gz=Yr u,V6 mq*sv(Uv Vg(Uv;};dp[0]=dp[1]=0;Z8<=n0;++i)Ym<=n1;++j P xw=i*p6+2*j,k=qx+i+j;if(dp[xw]==q1&&dp[xw+1]==q1 Xd prev0=i?J2[i-1]:zi,prev1=j?W2[j-1]:zi;ll yr=L0+Z5[qx]+xh[0].xv[i]+xh[1].xv[j]V d=0;d
<2;++d P h=d?j:i,other=d?i:j;K ch&c=xh[d]S h==I(c.k8 Z0)||c.wt[h]>other Xd v=c.k8[h]S k<X3||k>Xt Vj f0=dp[xw]+gz(prev0,v),f1=dp[xw+1]+gz(prev1,v)Y vw=d?xw+3:xw+p6;dp[vw]=H f0,f1)-kk*X(yr*V5)/B;z2[vw]=f1>f0;}}I i=n0,j=n1,off=i*p6+2*j;I d=dp[off+1]+gz(W2.U4),un)>dp[off]+gz(J2.U4),un);W>p=J;Yo=qz-1;k>=qx;--k P kg=z2[i*p6+2*j+d];Ww=d?W2[--j]:J2[--i];d=kg;}xx(s,p);Q7 jt(Zw,Xv,I qp,I g0,X kk,Qt){Zs g1{I Jq,end,p7,mr;ll xv,qg;};Zh<g1>xg;W>wp(N)We P b=Z N,a+1+Y5(g0));g1 u{a,b,0,N,Ve,Vh}V h=a;h<b;++h Wb=J[h];wp[v]=xg Z0;u.p7=H u.p7,X3-(h-a));u.mr=Z u.mr,Xt-(h-a));}xg.Zk u);a=b;}Vb n=xg Z0;qp=Z qp,n);Vb tk=1<<(qp-1),kz=2*qp,jh=tk*kz;Xl q1=-1e100;W>b8(n*qp,0)V Xb=0;Xb<n;++Xb)J1<qp&&Xb+t<n;++t){K g1&u=xg[Xb+t]V h=u.Jq;h<u.end;++h)F p:zv[J[h]]P d4=wp[p]S d4>=Xb&&d4!=Xb+t)b8[Xb*qp+t]|=1<<(d4-Xb);}}Xl z5=U1;Ju>link(n*(4*qp+1))V Vc<n;++a)F b=Js,a-2*qp);b<Z n,a+2*qp+1);++b P x=J[xg[a].end-1],y=J[xg[b].Jq];link[a*(4*qp+1)+2*qp+b-a]=z5*sv(x,y)Vg(x,y);}Ju>dp(jh,q1),ql(jh);Zh<Zm Xo>U4(n+1)*jh);W>qk(tk),ym(1<<qp)V m=1;m<tk;++m)qk[m]=qk[m>>1]+(m&1)V m=1;m<(1<<qp);++m)ym[m]=(m&1)?1+ym[m>>1]:0;dp[qp-1]Uo ka=0;ka<n;++ka U(ka&7)Qd&&Ky)R;fill(ql.Z1,ql.Uf,q1)V m=0;m<tk;++m P Xb=ka-qk[m]S Xb<0||Xb>=n Xd ju=m<<Jx(n-Xb<qp&&(ju>>(n-Xb))Xd q3=xg[Xb].Jq;ll yr=L0+Z5[q3]V kb=ju;kb;kb&=kb-1){K T&u=xg[Xb+Vf(kb)];q3+=u.end-u.Jq;yr+=u.xv Vq jy=((1<<Z qp,n-Xb))-1)&~ju Zi;jy;jy&=jy-1 P t=Vf(jy),b=Xb+t S(b8[Xb*qp+t]&~ju)||q3<xg[b].p7||q3>xg[b].mr Xd wu=ju|(1<<t),j8=ym[wu],vw=(wu>>(j8+1))*kz+qp+t-j8;X qf=q1;I j7 Uo z=0;z<kz;++z Vv vt=dp[m*kz+z]S vt==q1)D Yx=Xb+z-qp;if(a>=0)vt+=link[a*(4*qp+1)+2*qp+b-a]S vt>qf){qf=vt;j7=m*kz+z;}Xg qf==q1)D qf-=kk*X(yr*xg[b].qg)/B;if(qf>ql[vw]){ql[vw]=qf;back[(ka+1)*jh+vw]=j7;}}}dp.Vp(ql)Vq z=max_element(dp.Z1,dp.Z1+kz)-dp.Z1 S dp[z]==q1)R;W>p(N)Y end=N;F ka=n;ka>0;--ka P Xb=ka-qk[z/kz],d4=Xb+z%kz-qp;K T&u=xg[d4];end-=u.end-u.Jq;Jo(Qy+u.Jq,Qy+u.end,p.Z1+end);z=back[ka*jh+z];}xx(s,p);Q7 wv(Zw U N>18||Uc<=B)R;Vb Ux=1<<N;Zh<ll>yr(Ux,L0),qf(Ux,B+1);Zh<Zm char>z2(Ux);W>yl(N,0)Wx)F p:Kf)yl[v]|=1<<p;qf[0]Uo zu=0;zu<Ux;++zu U zu)yr[zu]=yr[zu&(zu-1)]+h5[Vf(zu)]S qf[zu]>B Xd q3=Kq(zu)V qx=(Ux-1)^zu;qx;qx&=qx-1 Wb=Vf(qx)S(yl[v]&~zu)||q3<X3||q3>Xt)D ll qs=qf[zu]+yr[zu]*V5+Us*tr[v]Y vw=zu|(1<<v)S qs<qf[vw]){qf[vw]=qs;z2[vw]=v;}}Xg qf.U4)<=B){W>p(N)Y zu=Ux-1;Yo=Wc;k>=0;--k){Ww=z2[zu];zu^=1<<Ww;}s.ja(p);Vi}}CW G E ww(Zw,Qt){W>xz(N),yl(N)Wx)Up)yl[v]|=1<<u;Zm g2=0;E yo=Zn T ec=[&](T&&d9,Wp,I zu,ll yr,ll qs,X g,X e)->Zy{if((++g2&4095)Qd&&Ky)yo=Qe if(yo||qs>B)R;if(k==N Vv f=wz(g)-X(qs)/B-0.002*e;if(f>xs){s.ja(xz);Vi}R;}Vl Uj!(zu&(1<<v))&&Xt<k)R;Vl U(zu&(1<<v))||(yl[v]&~zu)||X3>k Xd zb=k?xz[k-1]:-1;xz[k]=v;d9(d9,k+1,zu|(1<<v),yr+Us,qs+V5*yr+tr[v]*Us,g+sv(K0,e+rv(K0);}};ec(ec,0,0,L0,0,0,0)Qq!yo;Q7 ub(Zw,Qt U N<=10||Ky)R;Zh<W>>h9(N+1);Zh<ll>tl(N+1,L0)Y g3=0;Ye<=Wy){Vl U Xt<k)tl[k]+=Us;Yi X3<k&&Xt>=k)h9[k].Wk;}g3=H g3,Vu h9[k]Z0)S g3>20)R;}Zh<W>>p8(N+1,W>(N,-1));Ye<=Wy)F Q1<Vu h9[k]Z0;++b)p8[k][h9[k][b]]=b;T wx=[&]Ka z5,X qg)->W>{Zs St{Zj zu;Xa zb;X vt;I z2;};Zh<Zh<pair<Xa,Xa>>>vu(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,Jn,-1});Yv b9=1<<20,ms=24000;Zh<Zp>db(b9,Ws);W>g4(b9,-1),v0;v0.reserve(16384);Ye<Wy U(k&7)Qd&&Ky)R{}Y vv=0,jz=-1;W>elig;Vl)if(X3<=k&&Xt>=k){elig.Wk S Xt==k U p8[k][v]>=0)vv|=1<<p8[k][v];Yj jz=v;}}I szK=Vu h9[k]Z0,tn[22]V Q1<szK;++b)tn[b]=p8[Vy[h9[k][b
]];Zs EI{I v,ob,nb;Zj ng;};Zh<EI>einf;Wa:elig){E blk=Zn Zj ng Uo u:Kf U Ud<k Xd bu=p8[k][u]S bu>=0)ng|=1u<<bu;Yj{blk=Qe Y4}Xg!blk)einf.Zk{v,p8[k][v],p8[Vy[v],ng});}T&curL=lay[k&1];T&k9=lay[!(k&1)];k9.clear()V q3:v0){db[q3]=Ws;g4[q3]=-1;}v0.clear()V si=0;si<Vu curL Z0;++si){K St&st=curL[si];Zj ck=Wj vv&~st.zu;I cl=Kq(ck)+(jz>=0?1:0)S cl>1)D ll yr=tl[k];Zj mm=st.zu,proj=0;Yn mm P b=Vf(mm);mm&=mm-1;yr+=h5[h9[k][b]]Y nb=tn[b]S nb>=0)proj|=1u<<nb;}for(K T&ei:einf Wb=ei.v;if(ei.ob>=0&&((st.zu>>ei.ob)&1u)Wn cl==1 U jz>=0 U v!=jz)D}Yi ei.ob<0||!((ck>>ei.ob)&1u))D Xg(ei.ng&~st.zu)!=0)D Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)Q lk=st.zb>=0?(z5*sv(st.K0 Vg(st.K0):Jn;X nv=st.vt+lk-qg*X(yr*V5+Us*tr[v])*qy;Zp xd=((Zp)nm<<10)|(Zp)(v+1)Y h=Ur xd*Jd)>>(64-20));Yn db[h]!=Ws&&db[h]!=xd)h=(h+1)&(b9-1)S db[h]==Ws){db[h]=xd;g4[h]=Vu k9 Z0;v0.Zk h);k9.Zk{nm,(Xa)v,nv,si})Wl{I ix=g4[h]S nv>k9[ix].vt){k9[ix].vt=nv;k9[ix].z2=si;}}}Xg k9.Y8)R{}S k9 Z0>ms){V0(k9.Z1,k9.Z1+ms,k9.Uf,[](K St&a,K St&b){R a.vt>b.vt;});k9.Vo(ms);}vu[Vy.reserve(k9 Z0)Zi T&v:k9)vu[Vy.emplace_back(v.zb,v.z2);}T&fin=lay[N&1]S fin.Y8)R{}Y bi Uo i=1;i<Vu fin Z0;++i)if(fin[i].vt>fin[bi].vt)bi=i;W>ord(N)Y ci=bi;Yo=N;k>=1;--k){ord[k-1]=vu[k][ci].V1;ci=vu[k][ci].Y6;J9 ord;}Q qg=C;F it=0;it<5&&Zo<qi;++it Vv z5=C/H C,vb+(Ut?s.h6:xr.h6));T p=wx(z5,qg)S p.Y8)Y4 ll c=zy(p)Q dd=xs;xx(s,p)S c>B)qg=Z 1e6,qg*2.5+0.5);Yi qg>C)qg=H C,0.5*(C+qg));Yi it>=1&&fabs(xs-dd)<Vs)Y4}}I main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xl TL=atof(envs("ROUTE_TL","4.75"));RNG qu(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);dl();N Wf;L0=zr();B=zr();Qv.Vo(N);h5.Vo(N);j2.Vo(N);tr.Vo(N);vb=0;Xn){Qv[i]=t3();h5[i]=zr();j2[i]=zr();tr[i]=zr();vb+=Qv[i];v2+=j2[i]*L0+h5[i]*tr[i];}SR.assign(Zr)N*N,0)Hd]=Z uc(),100000u)Hd]|=Z uc(),1000u)<<17;I M Wf;x6.V3,{});zv.V3,{})V e=0;e<M;e++Uh Wf-1,v Wf-1;x6[u].Wk;Kf.Zk u);}lo.Vo(N);hi.Vo(N);Xn){lo[i]Wf-1;hi[i]Wf-1;}r7=vb+100.0*(Wc);qy=C/Ka)B;vc();Xn)t4[i]={I(h5 W9,Qi}Q tp Uo Vc<N;a++Vv m Uo Q1<N;b++)m=H m,sv(Um);tp+=m;}vd=H C,vb+0.7*tp);eg=.15;w9();ke(C/vd);z9();Ki>j5;W>g5=kc([](I,V6 zm(v);}Qc g5.Y8||!q0(g5)){X2 none(N,0);g5.clear();dm(none,0,&g5);}K1"edf",g5}Qc N>1)K1"sidney",x7(yv(Z TL*0.14,Zo+0.55)))}Qc N>1)K1"nn",kc([](I zb,V6 zb<0?1e-9*zm(v):t8(K0;})})Q x9=Q8(N>1&&N<=600)K1"cc",x7(pd(x9))}Qc N>10)w4(j5,qu,TL*0.13);qb kp;E g6=Zn X ut=-Z7;ll z7=numeric_limits<ll>::H)Zi T&[name,p]:j5 U!q0(p))D ll c=zy(p)Q f=w1(p);E g7=!g6||(c<=B&&(z7>B||f>ut))||(c>B&&z7>B&&c<z7)S g7){kp.ja(p);g6=Qe ut=f;z7=c;}Xg!g6 U!q0(g5))R 1;kp.ja(g5);}qn(kp);E exact=N<=10&&ww(kp,TL*0.8)S N>=2&&!exact){wv(kp);ub(kp,Z TL*0.25,Zo+0.45)Qc kp.qs>B){jt(kp,qu,7,1,1e10,TL*0.2)V ks=0;ks<8&&kp.qs>B&&Zo<TL*0.18;++ks)wr(kp,qu,0,N,1e6)V tq=0;kp.qs>B&&Zo<TL*0.96;++tq){qb v1=kp;if(tq%3==1){K T&p=j5[Y5(j5 Z0)].Y6;if(q0(p))v1.ja(p);}wd(v1,qu,Z TL*0.96,Zo+TL*0.065)Qc v1.qs<kp.qs)kp=Qw(v1)S kp.qs>B)jt(kp,qu,7,1+Y5(5),1e10,TL*0.96);}}qn(kp);{I jv=0;Vm)jv+=hi[i]-lo[i];zf.xa=jv>.26*N*N&&M<2*N;if(zs&1)zf.xa=zf.xa||(M<2*N&&jv>.125*N*N&&vd>42000)S zs&2)zf.xa=M<3*N&&jv>.135*N*N;X pw=N>=150&&jv>.22*N*N&&M<3*N?.91:.82;gq(kp,qu,TL*(N<50?.962:pw),.7);kp=Ut?kp:xr;if(N>=50&&!Ut Vv tm=Zo S Kx)wi.tb(kp,Z TL*.945,tm+TL*0.05));ua()Q preBF=xs;G rr w;w.tf(kp,qu,TL*.98)S Kx&&xs>preBF+Vs&&Zo<TL*.990){kp=xr;wi
.tb(kp,Z TL*.992,Zo+TL*0.015),Js,Kx-960));}}}qb s=Ut?kp:xr;b6(s,TL*0.994)S!Ut&&Zo<TL){s=xr;b6(s,TL);}}Ui&yp=(!Ut&&q0(xr.p)&&zy(xr.p)<=B)?xr.p:kp.p;string buf Ua){buf+=to_string(yp[xy?Wc-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)Qq 0;}
