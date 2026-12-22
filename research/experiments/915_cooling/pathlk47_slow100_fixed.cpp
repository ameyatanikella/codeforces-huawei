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
static double elapsed(){static unsigned sample=0;return ++sample*.0001;double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;static double lastWall=-1.0,lastCPU=0.0;if(wall-lastWall>0.005){double c=processCPU();lastCPU=c>=0.0?c:wall;lastWall=wall;}static double used=0.;used=max(used,lastCPU+(wall-lastWall));return max(used,.5*wall);}
#else
static double elapsed(){static unsigned sample=0;return ++sample*.0001;double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();if(!CPU_BUDGET)return wall;double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;return max(cpu,wall*(4.75/4.82));}
#endif
#define Y double
#define J for(int
#define S int
#define Q return
#define M static
#define W continue;
#define P const
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define Zl false;
#define X ;if(
#define Zn unsigned
#define E auto
#define Zp uint64_t
#define Zq elapsed()
#define U s.p
#define Zs struct
#define Zt (size_t
#define K [505]
#define Zv size_t
#define Zw qd&s
#define Zx void
#define O bool
#define Zz u=0;u<N;u++)
#define Z0 begin()
#define Z1 i=0;i
#define Z2 v=0;v<N;
#define Z3 .size()
#define Z4 inline
#define Z5 s.PO
#define I ){S
#define H Q Zl
#define G Zh<S
#define Z9 numeric_limits<Y>::infinity()
#define Ya Q true;
#define Yb P Zw,P qw&m
#define Yc Zw,P qw&m
#define Yd P Zw
#define Ye J k=0;k
#define Yf (S a,S b
#define Yg [&](S
#define Z min(
#define Yi S a=m.a,b=m.b,c
#define Yj J Z1
#define Yk s.PP
#define Yl else
#define R ;S
#define T ){if(
#define Yo S a
#define Yp s.qy
#define F ;J
#define Yr J k
#define Ys 524287)
#define Yt while(
#define Yu J j=0;j
#define Yv true;
#define Yw sizeof(S)
#define Yx break;
#define Yy a=m.a,b=m.b,c
#define Yz J a=0;a
#define Y0 M Zx
#define Y1 M Z4
#define Y2 Yt IN[IP]>='0'&&IN[IP]<='9'
#define L max(
#define Y4 U[k]
#define Y5 qv.qh
#define Y6 Y qf,Y qb
#define Y7 constexpr S
#define Y8 __builtin_ctzll
#define Y9 empty()
#define Xa )W S
#define Xb second
#define Xc int16_t
#define Xd front
#define C ;}if(
#define Xf }if(
#define V ;Y
#define Xh IN[IP]
#define Xi Yl if(
#define Xj M S
#define Xk s.qn
#define Xl &65535
#define Xm J Z2 v++
#define Xn Yj<N;i++
#define Xo 131071)
#define Xp clamp(
#define Xq M Y
#define Xr P Y
#define Xs u][v]
#define Xt m.c
#define Xu short
#define Xv s.at
#define Xw Yp[v]
#define Xx s,m)
#define Xy .001+38*Z.01,Xk)
#define Xz >>17)
#define D m.a
#define X1 hi[v]
#define X2 RNG&qv
#define X3 .000002
#define X4 qv.qm()
#define X5 copy_n
#define X6 U[i
#define X7 r.qh
#define X8 qj.qk
#define X9 Zh<char>
#define Va qr+=m.dC;s.Gi+=m.ul
#define Vb lo[v]
#define Vc x=U[a],y=U
#define Vd F a=0;a<N;
#define Ve .001
#define Vf first
#define Vg (IN[IP++]-'0')
#define Vh ql(s);
#define Vi s.Ei+=m.um;s.km();
#define Vj 1.0
#define Vk P S
#define Vl Z5[b]-Z5[a]
#define Vm fill_n
#define Vn __builtin_ctz
#define Vo I u
#define Vp s.qr
#define Vq -0.002*rv
#define Vr Yk[b]-Yk[a]
#define Vs )W Y
#define Vt m.dC
#define Vu J Z2++v
#define Vv U.data()
#define Vw Yg i,S j
#define Vx Yj<N;++i
#define Vy qj.qm[u]
#define Vz Zw,qc&w,RNG&r,Y
#define V0 (S)
#define V1 resize
#define V2 swap
#define V3 ;}S
#define V4 m.xr
#define V5 >>19)
#define V6 Zw,qc&w
#define V7 1e-12
#define V8 Y1 O
#define V9 )P{Q
#define Ua Yr=a;k<b;k++
#define Ub k+1]
#define Uc memcpy(
#define Ud hi[u]
#define Ue nth_element
#define Uf >>32)
#define Ug ){Y
#define Uh assign(N
#define Ui Xt+1
#define Uj qc::qs
#define Uk qf,qb
#define Ul jm[v]
#define Um )W if(
#define Un S v){Q
#define Uo i][j]
#define Up 1ULL<<
#define Uq memmove(p
#define Ur v:xq[u]
#define Us ;Ye<N;k++
#define Ut end()
#define Uu m.b
#define Uv a,b)
#define Uw P G>
#define Ux )if(
#define Uy r.qm()
#define Uz J u:zx[v]
#define U0 end
#define U1 S((
#define U2 lo[u]
#define U3 hh[v]
#define U4 xs.p.Y9
#define U5 jg(s,m,1
#define U6 Yj<x.n;i++
#define U7 U[g-1],v=U[g]R
#define U8 ++I
#define U9 ;}Yl
#define Wa u,v)
#define Wb qv.d8()
#define Wc J v
#define Wd N-1
#define We 0;Y
#define Wf )H S
#define Wg Yf){Q
#define Wh a<0||b
#define Wi s,qv,m
#define Wj s.zt(D,Xt);
#define Wk Vj/L Vj,vf+s.hg)
#define Wl x=U[p1],y=U[p2
#define Wm M G
#define Wn M O
#define Wo J Zz
#define Wp Ve*Xk
#define Wq P Zj hl=0x1FFFFu;m.ul=U1 n1&hl
#define Wr back
#define Ws m.ul
#define Wt m.um
#define Wu Yp[u]
#define Wv =V0 zs()
#define Ww Xm)if(yz[v]
#define Wx y==x||y==x+1)H
#define Wy Uk,q8-1)){vu.te
#define Wz (Zj)
#define W0 Zk v)
#define W1 ){E
#define W2 ;Q
#define W3 K K
#define W4 >>16
#define W5 ~0ULL
#define W6 template<class
#define W7 ;}Zx
#define W8 U.Z0
#define W9 q6&&qe
#define Qa j5.q9
#define Qb p[k]
#define Qc F Z2++v
#define Qd N;++k
#define Qe pair<S,S
#define Qf b=0;b
#define Qg xl[1].vc
#define Qh I p1=D,p2=Xt
#define Qi I Yy=m.j,d=Ui
#define Qj Yp[yb[X7(x4)]]
#define Qk Y)Gi*0.001;hb=(Y)Ei*0.001
#define Ql ;Wt=U1 n1 Xz+(n2 Xz+(n3 Xz
#define Qm Wt+=U1 t Xz+(z Xz)-U1 l Xz
#define Qn =0;J
#define Qo [i])
#define Qp L 0.,yl.z2-wr)-vo-1.e-12
#define Qq ==0
#define Qr (Y
#define Qs ;E
#define Qt S k
#define Qu 1;if
#define Qw X6-1]
#define Qx ]X v<0)H
#define Qy X!w.q9)Vh Ya
#define Qz Yd,RNG&r,qw&m
#define Q0 v=0;Y2)v=v*10
#define Q1 Zi Zv Z1<q Z3;i++)for(E
#define Q2 )X
#define Q3 Y1 Y
#define Q4 Y qi
#define Q5 ;copy
#define Q6 std::move
#define Q7 i+1
#define Q8 qa[Xs
#define Q9 p+x,Yw*y)
#define Ja ;Zj e=qa[x][y
#define Jb -U1 o1 Xz+(o2 Xz+(o3 Xz
#define Jc Uu-D,y=Ui-Uu,t K X x
#define Jd qw m X!j4(Wi)Vs d=jg(s
#define Je X t>qi)Yx Y q0=(t-za)
#define Jf S(jm Qo,Xc(lo Qo,Xc(hi Qo
#define Jg x5>=0?x5:p7[X4&4095]/zr
#define Jh sizeof
#define Ji reverse
#define Jj }CW Y0
#define Jk };Zs
#define Jl .002*rv
#define Jm D=a;Uu
#define Jn Zi Zv Z1<Zt)N*N;i++)SR
#define Jo 0x9e3779b97f4a7c15ULL
#define Jp -Z5
#define Jq w.zi(m)
#define Jr SR[Zt)a*N+b]
#define Js Yb I Yy=Xt,gb=b-a,gc
#define Jt Ws+=U1 t&Xo+(z&Xo)-U1
#define Ju 0.0
#define Jv size
#define Jw __builtin_popcountll
#define Jx begin
#define Jy I v
#define Jz -Yk
#define J0 L 0
#define J1 Zh<Y
#define J2 0;if
#define J3 U[c
#define J4 Yd,X2
#define J5 Ys-S
#define J6 V5-S
#define J7 qf*q5
#define J8 jm[u]
#define J9 1]:N
#define Ka J t=0;t
#define Kb xl[0].vc
#define Kc w[Zt)a*n
#define Kd wg+(b-a)
#define Ke X3*v.e+v.ny
#define Kf w=0;w<hf;w++
#define Kg u=0;u<N;++u
#define Kh t,Yw*x)U9{Uc t,Q9;Uq
#define Ki 56&15)<ya&&na)u=jr[(
#define Kj ;Wj s.Va;Vi w.jh(s,m
#define Kk ){Q
#define Kl Z 1.,
#define Km ;k++)
#define Kn &&X8>=4
#define Ko [t-1]
#define Kp (zg&8191)Qq
#define Kq Zh<pair<string,G>>
#define Kr v7[x]+vi[y]
#define Ks ++k4){Vx Ug qg=-1e6
#define Kt eu.kt&128)&&vx())Ya
#define Ku e?(kt&256?2:Z 6,v2
#define Kv U1 o1&hl)+(o2&hl)+(o3
#define Kw {Uc t,p,Yw*x);Uq,Q9
#define Kx H V4=2;Jm=b;Xt=d-1
#define Ky ;Jt l&Xo+(h&Xo);Qm+
#define Kz __builtin_popcount
#define K0 }Q
#define K1 S u
#define K2 e.to
#define K3 0;S
#define K4 1)F
#define K5 U[a
#define K6 b-1
#define K7 Vv+D,x=Jc<y)Kw;Uc p
#define K8 ]+qa
#define K9 i,j
#define Ha w.qt
#define Hb wo.n
#define Hc Zq>=qi
#define Hd zd,v)
#define He kd.Zk{
#define Hf array<ll,3
#define Hg w.zq(s
#define Hh (k<64?a:b)
#define Hi *q5,-0.5*zn,2.0*zn
#define Hj Wg(Wh<0)?Ju:Qr)(Jr
#define Hk i=Wd;i>=0;i--Vo=y3
#define Hl Vp+Vt,s.Gi+Ws,s.Ei
#define Hm T!(k&3)&&Zq>kp)Yx
#define Hn g[q[i]]Ux e.t7>V7&&
#define Ho [i]-v7[j]:qx[Uo-vi
#define Hp ;Zj l=sr(x,v),h=sr
#define Hq ,z=sr(y,v)Ky(h Xz)
#define Hr ((v>=B0)-(u>=B0)))
#define Hs k7(B0-1,B0);vv(a-1
#define Ht s);xf();fp(qe);z3(
Zs RNG{Zp s;explicit RNG(Zp x):s(x?x:88172645463325252ULL){}Zp qm(){s^=s<<13;s^=s>>7;s^=s<<17;Q s;}Y d8(Kk(qm()>>11)*(Vj/9007199254740992.0)V3 qh(S n Kk V0(((qm()Uf*(Zp)Wz n)Uf;}};M P char*envs(P char*k,P char*d){P char*v=getenv(k)W2 v?v:d;}M X9 IN;M Zv IP=0;Y0 d9(){IN.V1(1<<22);Zv xm=0 Zi;;T xm==IN Z3)IN.V1(IN Z3*2);Zv r=fread(IN.data()+xm,1,IN Z3-xm,stdin)X r==0)Yx xm+=r;}IN.V1(xm);IN.Zk 0);}Y0 w2(){Yt Xh&&(Xh==' '||Xh=='\n'||Xh=='\r'||Xh=='\t'||Xh=='\v'||Xh=='\f'))IP++;}M ll zs(){w2();ll Q0+Vg;Q v;}M Zj ur(){w2();Zj Q0+Wz Vg;v*=1000;if(Xh=='.'){IP++;Zj zn=100;Y2){v+=zn*Wz Vg;zn/=10;}K0 v;}Xq t9(){w2()V Q0+Vg X Xh=='.'){IP++V f=0.1;Y2){v+=Vg*f;f*=0.1;}K0 v;}Xj N;M ll L0,B;M J1>Qv;M Zh<ll>hh,jm,ty;M Zh<Zj>SR;M Zh<G>>xq,zx;Wm>lo,hi;Xq vf,h3;Y1 Zj sr Wg(Wh<0)?0u:Jr;}Q3 sv Hj&0x1FFFFu)*0.001;}Q3 rv Hj Xz*0.001;}Q3 w3(Y hg Kk h3==0?Ju:log(L vf+hg,V7));}Xq q5=Vj;Q3 us(Y hg,Y qn,Y dG T h3==0)Q Ju;if(qn>Vj||vf+hg+dG<Vj)Q w3(hg+dG)-w3(hg)V x=dG*qn;if(x>=0.05||x<=-0.05)Q w3(hg+dG)-w3(hg)W2 x*(Vj-x*(0.5-x*(Vj/3.0-x*0.25)));}Q3 w4(Y z Ug zc=z>-20.0?z:-20.0;zc=zc<Ju?zc:Ju;int32_t kk=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Uc&r,&kk,Jh r)V v=z>-20.0?Qr)r:Ju;Q z>=Ju?Vj:v;}Wn x2;M ll pd;M ll zy(Uw&p){ll y2=0,c=pd;J a:p){c+=jm[a]*y2;y2+=hh[a];K0 c;}Y0 mw(Uw&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N Km{Zj v=SR[Zt)Qb*N+p[Ub];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y0 c3(Uw&p,Y&hg,Y&hb){ll Gi,Ei;mw(p,Gi,Ei);hg=(Qk;}Xq w5(Uw&p Ug hg,hb;c3(p,hg,hb)W2 w3(hg)-Qr)zy(p)/Qr)B-0.002*hb;}Wn q3(Uw&p T(S)p Z3!=N)H G>qy(N,-1)Us T Qb<0||Qb>=N||qy[Qb]!=-1)H qy[Qb]=k;}Wo{if(qy[u]<U2||qy[u]>Ud)H J Ur Ux qy[u]>=qy[v])H}Ya}Zs Data{S o,p;Xc e,l;};M Data fa K;Wm>y3;Xj pe=0;M Zh<Zp>pf,v6;V8 fb Wg(pf[Zt)a*pe+(b>>6)]>>(b&63))&1ULL;}V8 fc Yf){P Zp*da=&v6[Zt)a*pe],*ab=&pf[Zt)b*pe]F w=0;w<pe;++w)if(da[w]&ab[w])Ya H}V8 pg Wg a!=b&&!fb(Uv&&L lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!fc(Uv;Jj vg(){G>ph(N,0)F Zz J Ur)ph[v]++;y3.clear();G>st;Wo if(!ph[u])st.Zk u);Yt!st.Y9 Vo=st.Wr();st.pop_back();y3.Zk u)F Ur Ux--ph[v]Qq)st.W0 V3 hf=(N+63)/64;pe=hf;Zh<Zp>fd(Zt)N*hf,0),ey(Zt)N*hf,0)F Hk[i]F Ur){fd[Zt)u*hf+v/64]|=Up(v%64)F Kf)fd[Zt)u*hf+w]|=fd[Zt)v*hf+w];}}Xn Jy=y3[i]F u:zx[v]){ey[Zt)v*hf+u/64]|=Up(u%64)F Kf)ey[Zt)v*hf+w]|=ey[Zt)u*hf+w];}}pf=ey;v6=fd;E my=[&](P Zh<Zp>&bs,K1){G>uk;J Kf){Zp x=bs[Zt)u*hf+w];Yt x I b=Y8(x);uk.Zk w*64+b);x&=x-1;}K0 uk;}F round=0;round<4;round++){O kw=Zl J Hk[i];G>d=my(fd,u)X d.Y9)W G>hs;Wc:d)hs.Zk X1);sort(hs.Z0,hs.Ut)R qg=Ud Zi Zv k=0;k<hs Z3 Km qg=Z qg,hs[k]-V0(k+1)Q2 qg<Ud){Ud=qg;kw=Yv}}Xn Jy=y3[i];G>a=my(ey,v)X a.Y9)W G>ls;J u:a)ls.Zk U2);sort(ls.rbegin(),ls.rend())R qg=Vb Zi Zv k=0;k<ls Z3 Km qg=L qg,ls[k]+V0(k+1)Q2 qg>Vb){Vb=qg;kw=Yv}Xf!kw)Yx}}Wn nd(P X9&pj,S za,G>*uk=nullptr){G>ph(N,0)F Zz if(!pj[u])J Ur)ph[v]++;Zh<G>>w6(N+1);priority_queue<Qe>,Zh<Qe>>,greater<Qe>>>y4;E mz=Yg v,Qt T Vb<=k)y4.push({X1,v});Yl w6[Vb].W0;}F Zz if(!pj[u]&&ph[u]Qq)mz(u,za)F k=za;k<N Km{Wc:w6[k])y4.push({X1,v});w6[k].clear(Q2 y4.Y9)H E[h,v]=y4.top();y4.pop(Q2 h<k)H if(uk)uk->W0 F w:xq[v]Ux--ph[w]Qq)mz(w,k+1);}Ya}W6 fe,class c4>Wm>kx(fe pk,c4 c5){G>pl(N),et(N),x3;X9 pj(N)Qc){pl[v]=zx[v]Z3;++et[X1];}Ye<Qd I qk=0,ca=k Zi;ca<N;++ca){qk+=et[ca]X qk>=ca-k+1)Yx}S qg=-1,zd=k?x3.Wr():-1;Y qu=-Z9 Qc T pj[v]||pl[v]||Vb>k||X1>ca||X1<k Vs x=pk(Hd X x>qu){qg=v;qu=x;}Xf qg<0)Q{};x3.Zk qg);pj[qg]=1;--et[hi[qg]]F v:xq[qg])--pl[v];c5
(qg);K0 x3;}Wm>kl(P function<Y(S,S)>&pk Kk kx(pk,[]V0{});}Wm>x9(Uw&ne){G>jo(N)Us)jo[ne[k]]=k;Q kl(Yg,Un-Qr)jo[v];});}Xq pn=Vj;Q3 ff Wg sv(Uv-0.002*pn*rv(Uv;}Xq zp(Un U3==0?1e18:Qr)Ul/Qr)U3;}Zs cb{Zs hb{S to;Y t7;S u9;};Zh<Zh<hb>>g;G>d3,it;explicit cb(S n):g(n),d3(n),it(n){}Zx ky Yf,Y c){g[a].Zk{b,c,V0 g[b]Z3});g[b].Zk{a,0,V0 g[a]Z3-1});}O bfs(S s,S t){fill(d3.Z0,d3.Ut,-1);d3[s]=0;G>q{s}Q1&e:Hn d3[K2]<0){d3[K2]=d3[q[i]]+1;q.Zk K2);K0 d3[t]>=0;}Y ez(S v,S t,Y f T v==t)Q f;J&i=it[v];i<V0 g[v]Z3;i++){hb&e=g[v][i]X e.t7>V7&&d3[K2]==d3[v]+1 Ug d=ez(K2,t,Z f,e.t7)Q2 d>V7){e.t7-=d;g[K2][e.u9].t7+=d;Q d;}}K0 0;}Y v0(S s,S t Ug f=0;Yt bfs(s,t)){fill(it.Z0,it.Ut,0);Yt Y d=ez(s,t,1e300))f+=d;K0 f;}X9 w7(S s){X9 pr(g Z3,0);G>q{s};pr[s]=1 Q1&e:Hn!pr[K2]){pr[K2]=1;q.Zk K2);K0 pr;}};Wm>vs(P X9&m0){G>ze(N,0)F Z2 v++Ux m0[v])Uz Ux m0[u])ze[v]++;priority_queue<pair<Y,S>>pq;Xm)if(m0[v]&&!ze[v])pq.push({zp(v),-v});G>uk;Yt!pq.Y9 Jy=-pq.top().Xb;pq.pop();uk.W0 F w:xq[v]Ux m0[w]&&--ze[w]Qq)pq.push({zp(w),-w});K0 uk;}CW Wm>y5(Q4){X9 yz(N,1)R kz=N;G>uk;Yt kz>0&&Zq<qi){G>m1;Ww){O ok=Yv Uz Ux yz[u]){ok=Zl Yx}if(ok)m1.W0 V3 y6=-1;Wc:m1)if(U3==0){y6=v;Yx}if(y6>=0){uk.Zk y6);yz[y6]=0;kz--;W}S m2=m1[0]F v:m1)if(zp(v)>zp(m2))m2=v;X9 A(N,0);A[m2]=1;Y vh=zp(m2),zn=1;Ww)zn+=Ul+vh*U3 F e0=0;e0<40;e0 U8 s=N,t=N+1;cb d(N+2)V qy=0;Ww Ug w=Ul-vh*U3 X w>0){d.ky(s,v,w);qy+=w;}Xi w<0)d.ky(v,t,-w)F u:zx[v]Ux yz[u])d.ky(v,u,1e300);}Y f=d.v0(s,t)X qy-f<=1e-9*zn)Yx X9 zf=d.w7(s),hk(N,0)V sp=0,so=K3 c6=0;Ww&&zf[v]){hk[v]=1;sp+=Ul;so+=U3;c6++C!c6||so<=0)Yx Y nl=sp/so;if(nl<=vh*(1+V7))Yx vh=nl;A=hk;}G>part=vs(A)F v:part){uk.W0;yz[v]=0;kz--;}Xf kz>0)Wc:vs(yz))uk.W0 W2 uk;Jj w8(Kq>&kd,X2,Q4){Zh<ll>m3(N*N),m4(N)F Kg)Vu){ll ut=L 0LL,U3*J8-hh[u]*Ul);m3[u*N+v]=ut;m4[v]+=ut;}Xr c7[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Y qf:c7 T Zq>qi)Yx E ja=m4;E qu=Yg zd,Un ff(Hd/pn-qf*Y(ja[v])/B+0.04*Wb/N;}Qs c8=Yg u){Vu)ja[v]-=m3[u*N+v];}Qs x3=kx(qu,c8)X q3(x3))He"joint",Q6(x3)});}}Wm>w9(P J1>&w,S n,Y sign){Xr INF=Z9;J1>u(n+1,0),v(n+1,0),ma(n+1);G>p(n+1,0),tz(n+1,0);X9 fg(n+K4 i=1;i<=n;i++){p[0]=i;S j0=0;fill(ma.Z0,ma.Ut,INF);fill(fg.Z0,fg.Ut,0);do{fg[j0]=1;S i0=p[j0],j1=We zq=INF;Xr*ke=&w[Zt)(i0-1)*n]F j=1;j<=n;j++Ux!fg[j]Ug k2=sign*ke[j-1]-u[i0]-v[j]X k2<ma[j]){ma[j]=k2;tz[j]=j0 C ma[j]<zq){zq=ma[j];j1=j;}}Yu<=n;j++Ux fg[j]){u[p[j]]+=zq;v[j]-=zq U9 ma[j]-=zq;j0=j1;}Yt p[j0]!=0);do{S j1=tz[j0];p[j0]=p[j1];j0=j1;}Yt j0);K0 p;}CW Wm>ps(Y&jb I n=N+1;Xr c9=-1e7;J1>w(Zt)n*n,c9)Vd a++)J Qf<N;b++T!pg(Uv)W Kc+b]=ff(Uv;}Xm T Vb==0)w[Zt)N*n+v]=J2(X1==Wd)w[Zt)v*n+N]=0;}E p=w9(w,n,-1);G>fh(n)F j=1;j<=n;j++)fh[p[j]-1]=j-1;jb=0;Yz<n;a++)jb+=Kc+fh[a]];G>ga(n,-1)Qs cc=[&](){fill(ga.Z0,ga.Ut,-1)R c Qn s=0;s<n;s++Ux ga[s]<0 I x=s;Yt ga[x]<0){ga[x]=c;x=fh[x];}c++;K0 c;}R e1=cc();Yt e1>1 Ug qg=-Z9 R ba=-1,bb=-1;Yz<n;a++Ug wa=Kc+fh[a]]F b=a+1;b<n;b++Ux ga[a]!=ga[b]Ug g=Kc+fh[b]]+w[Zt)b*n+fh[a]]-wa-w[Zt)b*n+fh[b]]X g>qg){qg=g;ba=a;bb=b;}}}V2(fh[ba],fh[bb]);e1=cc();}G>t0;J x=fh[N];x!=N;x=fh[x])t0.Zk x)W2 t0;}HX Zs qd{G>p,qy;Zh<ll>PO,PP;ll qr=0,Gi=0,Ei=We hg=0,hb=0,qn=Vj;Zx km(){hg=(Qk;qn=(vf+hg>=Vj)?(Vj/(vf+hg)):2.0 W7 jc(Uw&perm){p=perm;qy.Uh,0);PO.Uh+1,0);PP.Uh+1,0);zt(0,Wd);qr=zy(p);mw(p,Gi,Ei);km()W7 zt(Yo,S c){Yr=a;k<=c Km{qy[Qb]=k;PO[Ub=PO[k]+hh[Qb];PP[Ub=PP[k]+jm[Qb];}}Y h7(V9 w3(hg)-Qr)qr*q5-0.002*hb V3 at(Qt V9(k<0||k>=N)?-1:Qb;}Jk qw{
S xr=0,a=0,b=0,c=0,ul=0,um=0,j=0;ll dC=0;};Y1 Zx jd(Yd,qw&m I Yy=Xt;S pa=Xv(a-1),x1=K5],xb=U[K6],y1=U[b],yc=J3],nc=Xv(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wq)+(n2&hl)+(n3&hl))-Kv&hl))Ql)Jb);ll OA=Vl,PA=Vr,OB=Z5[c+1]Jp[b],PB=Yk[c+1]Jz[b];Vt=OB*PA-OA*PB;}V8 qp(Js=c-b+Qu(gb<=gc){Ua)J y:xq[Y4]I q=Yp[y]X q>=b&&q<=c)H}}Yl{Yr=b;k<=c Km J x:zx[Y4]I q=Yp[x]X q>=a&&q<b)H}}Ya}V8 un(Js=c-b+1;Ua)if(k+gc>hi[Y4])H Yr=b;k<=c;k++Ux k-gb<lo[Y4])H Q qp(Xx;}Y1 Zx mb(Yc I*p=K7+y,Kh+y,p,Yw*x);Uc p,t,Yw*y);}Wj}Y1 Zx uu(Yd,qw&m Qh;S Wl],a=Xv(p1-1),b=U[p1+1],c=U[p2-1],d=Xv(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wq)+(n2&hl)+(n3&hl)+(n4&hl))-Kv&hl)+(o4&hl))Ql+(n4 Xz)Jb+(o4 Xz);ll OM=Z5[p2]Jp[p1+1],PM=Yk[p2]Jz[p1+1];Vt=(hh[y]-hh[x])*PM+hh[y]*jm[x]+OM*jm[x]-hh[x]*jm[y]-OM*jm[y];}V8 jp(Yb Qh,Wl]F z:xq[x]I q=Yp[z]X q>p1&&q<=p2)H}J z:zx[y]I q=Yp[z]X q>=p1&&q<p2)H}Ya}V8 k3(Yb Qh,Wl]X hi[x]<p2||lo[y]>p1)H Q jp(Xx;}Y1 Zx t1(Yc){V2(U[D],U[Xt]);Wj}Y1 S y7(X2 T N<=1)Q 1;Zp r=X4;Zj hi32=Wz(r Uf,lo32=Wz r;S lim=(lo32<3435973837u)?Z Wd,12):(Wd)W2 1+V0(((Zp)hi32*Wz lim)Uf;}M Zh<G>>zb;Wm>uo,jq;Xq v7 K,vi K,qx W3,kf,mc,pt;Xj q8;Xq cd W3,e2;M ll gd W3;Xj gf K,fi K;Y0 md(){Wo{S l=0,n=0;ll a K;Xm)if(u!=v T fb(Wa||X1<=U2)++l;Xi!fb(v,u)&&Vb<Ud)a[n++]=U3*J8-hh[u]*Ul;}sort(a,a+n);ll*p=gd[u];p[l]=0;Ye<n;++k)p[l+Ub=p[l+k]+a[k]R x=gf[u]=L l,U2),y=fi[u]=Z l+n,Ud);ll kn=*min_element(p+x,p+y+K4 k=x;k<=y Km Qb-=kn;}Wo Xm I l=L gf[u],gf[v]-1),r=Z fi[u],fi[v]-1)X l>r){cd[Xs=1e5;W}E f=Yg k Kk gd[u][k]+gd[v][Ub;};Yt l<r I m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yl r=m;}cd[Xs=q5*f(l);}}Y0 ko(Y t){kf=.72;mc=.55;pt=.48;q8=4;J Kg)Vu)qx[Xs=pg(Wa?sv(Wa*t-Jl(Wa-e2*cd[Xs:-1e9;J k4=0;k4<q8;Ks,Xb=qg;Yu<N;++j Ug q=k4%2?qx[j]Ho[j]X q>qg)Xb=qg,qg=q;Xi q>Xb)Xb=q C qg<-10)qg=J2(Xb<-10)Xb=qg;Y&x=k4%2?vi[i]:v7[i];x=.55*x+.45*(mc*Xb+(1-mc)*qg);}}}Y0 k5(Yd){J k4=0;k4<2;Ks;Yu<N;++j T Yp[k4%2?i:j]==1+Yp[k4%2?j:i]Vs q=k4%2?qx[j]Ho[j];qg=L q,qg)C qg<-10 Vs&x=k4%2?vi[i]:v7[i];x=(x+qg)*.5;}}}Y0 xf(){zb.Uh,{})Vd++a W1&ke=zb[a]F Qf<N;++b)if(pg(Uv)ke.Zk b)R qk=Z 24,S(ke Z3));partial_sort(ke.Z0,ke.Z0+qk,ke.Ut,Yg x,S y Kk qx[a][x]-kf*vi[x]>qx[a][y]-kf*vi[y];});ke.V1(qk);}uo.assign(Zt)N*24,0);jq.Uh,0)Vd++a){jq[a]=V0 zb[a]Z3 Q5(zb[a].Z0,zb[a].Ut,uo.Z0+Zt)a*24);}}Zs y8{S qm K[16];Zn char y9 K[16][16],xo K[16];Zx uv(){Xn)Yu<qk;j U8 n=0;Ye<qk;k++Ux qm[i][k]>=0&&qm[i][k]!=qm[Uo)y9[Uo[n++]=k;xo[Uo=n;}}S wb(S i,S j,Zn wc I n=xo[Uo;Q n?y9[Uo[(wc*n)>>8]:j V3 qk=0,je=0;Zx gg(Yd){Vx)qm[X6]][je]=Xv(Q7);je=(je+1)&15;qk=Z qk+1,16);uv();}};M y8 qj;Xj zk K,zo K;Xj wd K,jr K,na;Xj e3,ya;Xq e4,kg;Y0 vj(J4 T N<4)Q;Xq ev K,fj K;Yj+1<N;++i I a=X6],b=X6+1];ev[i]=sv(Uv*Xk Vq(Uv R fk=0;Yu<X8;j++)fk+=qj.qm[a][j]==b;wd[a]=fk;ev[i]+=e4*(Ve+40*Xk)*fk/16.;fj[i]=ev[i];}na=0;wd[U.Wr()]=0;Yu<N;j++Ux wd[j]<e3)jr[na++]=j;S e5=((Wd)*58)/100;Ue(fj,fj+e5,fj+(Wd))V thr=fj[e5]R za=0;Vx T Q7==N||ev[i]<thr||i-za+1>=16||!Y5(16)){Yr=za;k<=i;++k){zk[Y4]=i-k+1;zo[Y4]=k-za+1;}za=Q7;}}}Xj yb K,x4=0;Xq m5 K;Y0 pw(Yd){M pair<Y,S>z2 K;S n=0;Ye+1<Qd I a=Y4,b=U[Ub V v=sv(Uv*Xk Vq(Uv;z2[n++]={v-L v,m5[a])-pt*vi[b],a};}x4=L 1,Z n,N/10));Ue(z2,z2+x4-1,z2+n);Yj<x4;++i)yb[i]=z2[i].Xb;}Wn j4(J4,qw&m,Zn qe=0){Zp r0=X4;Zj b0=Wz(r0 Uf,b1=Wz r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)I x=V0(((Zp)
b1*Wz N)Uf,y;{Vk xb=Yp[yb[((b1 W4)*Wz x4)W4]],msk=-V0((x4!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vk px=U[x];P Zj cs=Z qe?qe:24u,Wz jq[px]);Zp r1=X4 R yd=J2(qe Kn&&(r1 Uf<1073741824u Jy=qj.qm[px][Y5(X8)Qx y=Xw;}Xi!cs||Wz(r1 Uf<687194767u)y=V0(((Zp)Wz r1*Wz N)Uf;Yl{Zj k1=1u+Wz(((Zp)Wz r1*cs)Uf R m6=uo[Zt)px*24+Y5(V0 k1)];y=Yp[m6&0xFFFF];yd=m6 W4 C Wx Zp r2=X4 R glim=(qe||Wz(r2 Uf<2576980378u)?Z 6,N):N;S ve=1+V0(((Zp)Wz r2*Wz glim)Uf;P O lt=x<y;O sd=(r2&1ULL)!=J2(yd&&((r2>>40)&3ULL))sd=(yd==2)X qe&&((r2>>42)&7ULL)<3ULL I clen=sd?zk[U[y]]:zo[px];ve=clen V3 a1=sd?x+1:J0,x-ve+1),b1p=sd?y:x+1,c1=sd?Z Wd,y+ve-1):y-1;S b2=sd?Z x,y+ve):L y+1,x-ve+1);V4=0;D=lt?a1:y;Uu=lt?b1p:b2;Xt=lt?c1:x;jd(Xx;Ya}if(N>=3&&b1<1073741824u I p1=Y5(N),d=1+y7(qv),p2=p1+d;if(p2>=N)H V4=1;D=p1;Xt=p2;Uu=-1;uu(Xx;Ya}Zj rl=Wz(X4 Uf R xm=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)xm=4+Y5(5)R d=y7(qv),i=Y5(N);P O fw=(X4&1ULL)!=0;V4=0;D=fw?i:i-d;Uu=fw?i+xm:i;Xt=fw?i+xm+d-1:i+xm-Qu(D<0||Uu<=D||Xt<Uu||Xt>=N)H jd(Xx;Ya}V8 four(J4,qw&m,S qo,S we){Zp r=X4 R x=Y5(N),y X(r&7)<2&&x4)x=Yp[yb[Y5(x4)]]R u=U[x]X(r&24)&&jq[u])y=Yp[uo[24*u+Y5(1+Y5(Z 12,jq[u])))]Xl];Xi(r&32)Kn Jy=Vy[Y5(X8)Qx y=Xw U9 y=Y5(N)X Wx Yo=Z x+1,y),c=L x+1,y)R p=1+Y5(qo),q=1+Y5(qo)X(r&192)Qq)p=zk[U[y]],q=zo[u]X((r>>12)&15)<(Zn)we)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U9 b=a+p,d=c+q;if(Wh>=c||d>N)Kx;m.j=c;E ce=Vw I x=Xv(i-1),y=Xv(j-1),v=Xv(i),w=Xv(j)Hp(y,w),t=sr(x,w)Hq;};ce(a,c);ce(b,d);Vt=(Z5[d]Jp[b])*(Yk[c]Jz[a])-(Yk[d]Jz[b])*(Z5[c]Jp[a]);Ya}V8 wf(Yb Qi;Ua)Wc:xq[Y4]Ux Xw>=b&&Xw<d)H Yr=c;k<d Km Wc:zx[Y4]Ux Xw>=b&&Xw<c)H Ya}V8 fl(Yb Qi;Ua)if(k+d-b>hi[Y4])H Yr=c;k<d;k++Ux k+a-c<lo[Y4]Wf v1=d-c-(b-a)X v1)Yr=b;k<c;k++Ux k+v1<lo[Y4]||k+v1>hi[Y4])H Q wf(Xx;}Y0 t2(Yc Qi;S wg K;E p=Vv Q5(p+a,p+b,wg)Q5(p+c,p+d,Kd);Uq+a+(d-c),p+b,(c-b)*Yw)Q5(wg,Kd,p+d-(b-a))Q5(Kd,Kd+(d-c),p+a);s.zt(a,d-1);}V8 jf(Yb Kk V4==2?fl(Xx:V4==0?un(Xx:k3(Xx;}Y1 Zx xd(Yc T V4==2)t2(Xx;Xi V4==0)mb(Xx;Yl t1(Xx;s.Va;Vi}Q3 jg(Yb,S uw,Y qf=Vj T uw==0)Q-Qr)Vt*q5;Xr v=us(s.hg,Xk,Qr)Ws*0.001)-qf*Qr)Vt*q5-Qr)Wt*2e-6;Q(Vp+Vt>B&&Vt>0)?-Z9:v;}Xq pz(J4,S uw Ug me=K3 c6 Qn it=0;it<4000&&c6<600;it++){Jd,m,uw)X d<0&&isfinite(d)){me+=-d;c6++;}K0 c6?(me/c6)/0.9:1e-6;}M qd xs;Xq xt=-Z9;Y0 ql(Yd T Vp>B)Q;Y f=s.h7(Q2 f>xt){xt=f;xs=s;}}Y0 wh(Zw,X2,Q4){qd p3=s;Y T0=pz(s,qv,0),h5=T0,zr=Vj/h5,za=Zq Zi long it=0;Vp>B;it++T(it&255)Qq Ug t=Zq Je/L 1e-9,qi-za);h5=T0*pow(1e-4,q0);zr=Vj/h5;}Jd,m,0)X d<0&&Wb>=w4(d*zr)Um!jf(Xx)W xd(Xx X Vp<p3.qr)p3=s;}s=Q6(p3);}Zs qc{M Y7 qz=1000000;O zu=Zl S q9=0,qt K={},hj K,zh K;alignas(32)Xc e6[528]{},e7[528]{},qx[528]{};Zx gh(Yd){Ye<Qd I&w=zh[Y4];w=Xp w+(hj[k]?2:-1),4,20);}jc(s);Ye<Qd)qt[Ub=qt[k]+hj[k];q9=qt[N];}Xj qs(S v,Qt Kk L{0,Vb-k,k-X1})W7 v8(Yd,Qt Jy=Y4;e6[k]=Vb-k;e7[k]=k-X1;qx[k]=zh[v];hj[k]=qx[k]*qs(v,k)W7 jc(Yd){Ye<Qd)v8(s,k)V3 zi(P qw&m V9 q9?qt[Ui]-qt[D]:0;}using h6=Xu __attribute__((__vector_size__(16)));W6 mf>O d4(S kc,S to,S sh,S&q7,mf&xu)P{if(kc>to)Ya S i=kc;M P h6 id={0,1,2,3,4,5,6,7};h6 me{},y6{}Qs gi=[](P Xc*p){h6 v;Uc&v,p,Jh v)W2 v;}Zi;i<=to;i+=8){h6 x=gi(e6+i)-Xu(sh),y=gi(e7+i)+Xu(sh);h6 d=x>y?x:y;d=d>y6?d:y6;if(i+7>to)d&=id<=Xu(to-i);h6 kp=d>Xu(8)X __builtin_memcmp(&kp,&y6,Jh kp))H me+=d*gi(qx+i);}q7+=me[0]+me[1]+me[2]+me[3]+me[4]+me[5]+me[6]+me[7]W2!xu(q7);}W6 mf>S zq(Yb,S js,mf xu)P{if(zu)Q 0;P Yi=Xt;if(V4==2 I j=m.j,d
=c+1,z=-js X!d4(a,K6,d-b,z,xu)||!d4(j,c,a-j,z,xu)||!d4(b,j-1,d-j-b+a,z,xu))Q qz;Q z C V4 I Vc[c],u=qs(x,c),v=qs(y,a)X L Wa>8)Q qz;Q qx[a]*u+qx[c]*v-hj[a]-hj[c]V3 q7=-js;if(e7[a]+c-b+1>8||e6[b]+b-a>8)Q qz X!d4(a,K6,c-b+1,q7,xu)||!d4(b,c,a-b,q7,xu))Q qz;Q q7 W7 jh(Yb,S q7 T zu)Q;Vk gj=q9;q9+=q7;P Yo=D,c=Xt;if(V4==1){v8(s,a);v8(s,c)U9 Yr=a;k<=c;++k)v8(s,k)X q9){Yr=gj?a:0;k<=(gj?c:Wd);++k)qt[Ub=qt[k]+hj[k]X gj&&q7)Yr=c+2;k<=N Km qt[k]+=q7;}}};Xq e8;M Xr wi=0.253,e9=1.29,mg=1.16;M Xr drop=2.4;Y0 fm(Yd,K1 I i=Wu,qk=We r=1./(Xy)V z2[24],zn=0.002+100.0*Xk;S*ke=uo.data()+24*u;Wc:zb[u]I j=Xw,p=Xv(j-1)V v2=sv(Wa*Xk Vq(Wa,lost=sv(p,v)*Xk Vq(p,v)R dv=Uj(v,i+(i<j)),du=Uj(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z5[j]Jp[Q7],pm=Yk[j]Jz[Q7];dCv=U3*pm-Ul*om;dCu=om*J8-pm*hh[u]U9{ll om1=Z5[Q7]Jp[j+1],pm1=Yk[Q7]Jz[j+1],om2=Z5[i]Jp[j],pm2=Yk[i]Jz[j];dCv=om1*Ul-pm1*U3;dCu=hh[u]*pm2-J8*om2;}Y ra=zn*Z 0.5,0.06*dv)+Xp 0.65*Y(dCv)Hi)V rb=zn*Z 0.5,0.06*du)+Xp 0.65*Y(dCu)Hi)R m6=((ra<=rb?2:1)<<16)|v;Y m7=p<0?0:lost-v7[p]V qu=v2-e8*cd[Xs-pt*m7-(1-pt)*vi[v]*kf-Z ra,rb)-zn*(0.25*abs(i-j)/N)X p>=0)qu-=kg*zn*(wd[p]/16.0)X v==zb[u].Xd())qu+=.35*zn;Y z=v2*r,reg=z-(vi[v]+v7[u])*r,di=abs(Q7-j),rc=r*cd[Xs V pu=dCu*(r*q5),pv=dCv*(r*q5)V p4=Xp Z pu+.1*du,pv+.1*dv),-1.,3.)V j5=.29*Z 8.,.2*Z du,dv))-.74*Kl.2*du)-.54*Kl.2*dv)V jt=1.9*z+3.02*reg-1.16*L 0.,reg)-1.18*m7*r-1.37*Kl rc);jt+=j5-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zb[u].Xd());jt-=e9*(p>=0?wd[p]/16.:0.);jt-=mg*(.39*Xp pu,-1.,3.)+.25*Xp pv,-1.,3.)-.24*Xp Z pu,pv),-1.,2.)+.71*p4+.51*Xp p4,0.,2.));qu=(1.-wi)*qu*(r*4.9)+wi*jt-drop*(Q7==j)R k=qk++;Yt k&&z2[k-1]<qu){z2[k]=z2[k-1];ke[k]=ke[k-1];--k;}z2[k]=qu;ke[k]=m6;}}Xq k6(Yd Ug me=Ju;Vu)me+=abs(Y(U3)*Yk[N]-Y(Ul)*Z5[N])*q5;Q Xp 0.003*N/(me+0.1),0.45,4.0);}Xj ye K[32],fn[25][32];M Zj qa W3;Y0 fo(K1,Zn sh I cs=Z sh,(Zn)jq[u]);Yj<32;++i I h=fn[cs][i];ye[u][i]=cs?uo[u*24+h]:u;}}Y0 fp(Zn sh){Yj<=N;i++)qa[i][N]=qa[N][i]=0;Yr=1;k<=24;++k Ug rd=0,g=K3 j Qn i=1;i<=k;++i)g+=Vj/i;Yj<k;++i){rd+=g/k;g-=Vj/(Q7);Yt j<32&&(j+.5)<32*rd)fn[k][j++]=i;}}J Kg){fo(u,sh)Qc)Q8=(sr(Wa&Xo+((sr(Wa Xz<<19);}}Xj fr=2,GAP=6,ft=3;V8 re(J4,qw&m){Zp r=X4 R u=U1 Zp(Zj(r))*N)Uf X S(r>>Ki(r W4 Xl)*na)W4];Xi(r&3)Qq&&x4)u=yb[((r W4 Xl)*x4)W4]R id=0,x=Wu,e=ye[u][(r>>35)&31]R v=e Xl;if(U1 r>>47)&7)<fr Kn){id=((r>>56)*X8)>>8;v=Vy[id]X v<0||Xv(x+1)==v){id=qj.wb(u,id,(r>>4)&255);v=Vy[id Qx}e=v V3 y=Xw X Wx O ze=x<y;O zf=((e W4)&&((r>>40)&3))?O(e Xz:O(r>>42&1)R ve=1+U1(r>>50 Xl)*GAP)>>14)X U1 r>>43)&7)<ft)ve=zf?zk[v]:zo[u];{if(zf?(x+S(ze)<Vb-8||x+S(ze)>X1+8):(y-S(ze)<U2-8||y-S(ze)>Ud+8))H Xf!(e W4)&&fr>S(r>>47&7)Kn I cf=id;ve=Qu(zf){Yt y+ve<N&&qj.qm[U[y+ve-1]][cf]==U[y+ve])++ve U9{Yt x>=ve&&qj.qm[U[x-ve]][cf]==U[x+1-ve])++ve;}}S z=zf?y+ve:x+1-ve;Yo=D=ze?Z x+1,J0,z)):y;S b=Uu=ze?(zf?y:x+1):Z x,L y+1,z))R c=ze?L y,Z N,z)):x+1;Xt=c-1;S i=a?K5-J9,j=U[K6],k=J3-1],A=K5],hj=U[b],hk=c==N?N:J3];Zj g=qa[i][hj K8[j][hk K8[k][A],h=qa[i][A K8[j][hj K8[k][hk];Ws=S(g&J5(h&Ys;Wt=S(g J6(h V5;Vt=(Z5[c]Jp[b])*(Vr)-(Yk[c]Jz[b])*(Vl);Ya}Xj v9 K[6],xc K,nf;Xq rf,j6;M Xc p5 W3;Y1 S p6(Yd,Yo,S c Vo=K5-1],v=J3-1],Vc[c]W2 p5[u][y]+p5[v][x]-p5[u][x]-p5[v][y];}Y0 wj(Yd,K1 I a=Wu+1,n=0,k[6]X a<N)J z=0;z<jq[u];z U8 b=Yp[uo[24*u+z]Xl]R d=abs(b-a)X!b||d<2 Xa v=U[K6],Vc[b]R A=Uj(x,b)+Uj(y,a)R B=Uj(u,K6)+Uj(v,a-1)R g=p6(s,Uv-S(rf*28000*Qr(d)/N+.16*Z 9
,Z A,B)))Q2 n>=6&&g<=k[5]Xa t=Z n,5);Yt t&&k Ko<g)k[t]=k Ko,v9[u][t]=v9[u]Ko,--t;k[t]=g;v9[u][t]=y;n=Z 6,n+1);}xc[u]=n;}V8 rg(Qz,S qo,S we Vo=X7(N),x=Wu+1 X!xc[u]||x>=N Wf y=Yp[v9[u][X7(1+X7(xc[u]))]]X x>y)V2(x,y)X!x||x+1>=y)H Yo=0,b=0,c=0,d=We qg=-1e99;Yu<nf;j++){Zp w=Uy R i=1+U1(w Uf*qo)Uf R k=(w&15)<(Zn)we?i:1+U1(w>>8 Xl)*qo)W4)R A=x-(w&16?i:0),hk=y-(w&16?k:0),B=A+i,hj=hk+k X!A||A<0||B>=hk||hj>=N Xa f=w&16?p6(s,A,hk):p6(s,B,hj);ll qr=(Z5[hj]Jp[B])*(Yk[hk]Jz[A])-(Yk[hj]Jz[B])*(Z5[hk]Jp[A])V q=f-qr*j6;if(q>qg)qg=q,a=A,b=B,c=hk,d=hj,Vt=qr C!a)Kx;m.j=c;E ky=Vw I x=Qw,y=U[j-1],v=X6],w=U[j]Hp(y,w),t=sr(x,w)Hq;};ky(a,c);ky(b,d);Ya}Xq p7[4096];Xj fu,fv;V8 fan(Qz,Y zr,Y qf,Y rh,Y&x5){Zp a=Uy,b=Uy R u=U1 Zp(Zj(a))*N)Uf X S(a>>Ki(a W4 Xl)*na)W4];Xi!(a&3)&&x4)u=yb[((a W4 Xl)*x4)W4]R i=Wu+1,e=ye[u][a>>35&31],v=e Xl;if(S(a>>46&7)<fr Kn){v=Vy[(a>>56)*X8>>8 Qx e=v V3 j=Xw X i==j||i-1==j)H O zf=e W4&&(a>>40&3)?O(e Xz:O(a>>42&1)X zf?Uj(v,i-(i>j))>8:Uj(u,j-(i<=j))>8 Wf x=i==N?N:X6],y=!j?N:U[j-1];ll q=Z5[j]Jp[i],p=Yk[j]Jz[i]V hd=q5*qf*p,h2=q5*qf*q;S ve=S(a>>43&7)<ft?(zf?zk[v]:zo[u]):1+U1(a>>50)*fv)>>14)R mn=i<j?(zf?j+1:0):j+1,mx=i<j?(zf?N:i-1):i-Qu(mn>mx Wf k=zf?Z mx,j+ve):L mn,i-ve);Zj l=Q8,h=qa[u][x K8[y][v];Xr zn=Xk*Ve;Y th=1/zr,qg=K3 fx=-1;Ka<fu;t U8 w=k+(zf?t:-t)X w>mx||w<mn)w=zf?mn+t-1:mx-t+Qu(w<mn||w>mx)Yx S o=w?U[w-J9,d=w<N?U[w]:N;Zj ge=l+qa[y][d K8[o][x],js=h+qa[o][d]R dg=S(ge&J5(js&Ys,dr=S(ge J6(js V5 V z9=p7[b&4095]*th;Y z=rh+dg*zn-dr*2e-6-(Z5[w]Jp Qo*hd+(Yk[w]Jz Qo*h2+z9;if(z>qg){qg=z;x5=z9;fx=w;Ws=dg;Wt=dr;Yx}b>>=12 C fx<0)H k=fx;D=Z{K9,k});Xt=L{K9,k})-1;Uu=i+j+k-D-Xt-1;Vt=(Z5[k]Jp Qo*p-(Yk[k]Jz Qo*q;Ya}Xj wk,yf;Wn lift(Yc,qc&w,Y z9,Y6,RNG&r I Yy=Ui;O q1=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)H Zp ri[8]={}Qs&ke=q1?v6:pf;E ky=Yg v W1*p=&ke[pe*v]F z=0;z<pe;z++)ri[z]|=p[z];}R l=q1?b:a,h=q1?c:b;Yr=q1?a:b;k<(q1?b:c)Km ky(Y4)R p K,t K,n=0,f=0;O fy=yf&&X7(16)<yf;S kq=-1;J d=0;d<h-l;d U8 k=q1?l+d:h-d-1,x=Y4;O fz=ri[x>>6]>>(x&63)&1 X!fz&&fy&&k==kq){fz=Yv ky(x)C fz T n>=wk)H t[n++]=x;if(fy&&((q1?zk[x]:zo[x])>1))kq=k+(q1?1:-1)U9 p[a+f++]=x C!n||!f)H if(q1){copy(W8+a,W8+b,p+a+f)Q5(t,t+n,p+c-n)U9{Ji(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Q5(W8+b,W8+c,p+a+n)V3 dg=0,de=0,zq=-Jq,u=Xv(a-1),v=u;ll po=Z5[a],dc Qn i=a;i<=c;i U8 x=i==c?Xv(c):p[i],y=Xv(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xo-S(k&Xo;de+=S(j Xz-S(k Xz;u=x;v=y;if(i==c)Yx S d=Uj(x,i)X d>8)H zq+=d*w.zh[x];dc+=(po-Z5[Yp[x]])*jm[x];po+=hh[x]C Vp+dc>B||dg*Wp-de*2e-6-qf*dc*q5+z9<=qb*zq)H copy(p+a,p+c,W8+a);s.zt(a,c-1);Vp+=dc;s.Gi+=dg;s.Ei+=de;s.km();w.jh(s,m,zq);Ya}Xq ux[65536],cg,uy;Xj rj,ch;Wn f2(Qz,Y zr,Y6,Y&x5 I a=(x4&&X7(4)Qq)?(Qj+1)%N:X7(N)R xm=Z N-a,X7(16)<ch?zk[K5]]:1+X7(rj))R b=a+xm,Vc[K6],d5=0,d6=N-xm;J i=a;i<b;i++Vo=X6];d5=L d5,U2-i+a);d6=Z d6,Ud-i+a)F v:zx[u]Ux Xw<a)d5=L d5,Xw+K4 Ur Ux Xw>=b)d6=Z d6,Xw-xm)C d5>d6 Wf l=Xv(a-1),h=Xv(b)Qs qu=Vw){Zj z=sr(K9)W2 S(z&Xo*Xk*Ve-S(z Xz*2.e-6;}V kf=J7*(Vr),cj=J7*(Vl)V c0=qu(l,x)+qu(y,h)-qu(l,h)-kf*Z5[a]+cj*Yk[a];Zn zv=Uy Xl;Y h5=cg/zr,ss=K3 qy=-1;Y qg=c0+h5*uy*ux[Uy Xl]-Z 2.e-3,qb*8)F k=d5;k<=d6+xm;k++T(k>=a&&k<=b)||(k<a?k:k-xm)<d5||(k<a?k:k-xm)>d6 Xa i=Xv(k-1),j=Xv(k)V z=qu(i,x)+qu(y,j)-qu(K9)-kf*Z5[k]+cj*Yk[k]V nx=ux[(zv+k)Xl]*h5;if(z+nx>qg)qg=z+nx,qy=k,ss=nx C qy<0)H D=Z a,qy);Xt=L b,qy)-1;Uu=qy<a?a:b;jd(Xx;x5=L 0.,ss);Ya}Xj gk,mh K[12],nr K;Y0
z3(){Xm I n=We jo[12]F Zz{if(qx[Xs<-1e6 Vs x=qx[Xs-kf*v7[u]R t=Z 11,n)X n==12&&x<=jo[11])W Yt t&&x>jo Ko)jo[t]=jo Ko,mh[v][t]=mh[v]Ko,t--;jo[t]=x;mh[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xj mi;Xq vk,vl,wl;Xq m8,f3,f4,xv;M Hf>mj[24];Xj zl;Xj gl,p8;Xq m9;Xj ng W3;Xj ck,f5;Y1 Zx vm(V6,P qw&m,S q7 T w.zu){xd(Xx;Q V3*p=K7+y,Kh+y,p,Yw*x);Uc p,t,Yw*y)V3 gj=w.q9;w.q9+=q7;S za=gj?Ha[D]:0;ll o=Z5[D],r=Yk[D]F k=D;k<=Xt;k U8 v=Y4;E&z=fa[v];Xw=k;Z5[Ub=o+=z.o;Yk[Ub=r+=z.p;S l=w.e6[k]=z.e-k,h=w.e7[k]=k-z.l,b=w.qx[k]=w.zh[v];w.hj[k]=b*J0,L l,h));Ha[Ub=za+=w.hj[k]C w.q9 T!gj)fill(Ha+1,Ha+D+1,0)X!gj)fill(Ha+Xt+2,Ha+N+1,za);Xi q7)Yr=Xt+2;k<=N Km Ha[k]+=q7;}s.Va;Vi}Zs uz{S z4 K[16],je=0;O jr=Zl Zx xg(){Wo Vm(z4[u],16,-K4 Zz Ka<X8;t U8 v=Vy[t]X v>=0)z4[v][t]=u;}}Zs gm{S K9,k;}R rk(Yd,S g,gm*v3,S d7 T!jr||X8<4)Q 0;Vk u=U7 m=0,l=0,r=0,js[4],uk[4],t=je;E gn=Vw,Qt T i<j?(k<i||k>j):(k>j&&k<i))v3[m++]={K9,k};}X++je>=X8)je=0;E ky=Vw,S t I a=Qw,b=U[j]R h=i-1,k=j+1;h=J0,i-zo[a]),k=Z N,j+zk[b]);gn(K9,k);gn(K9,h);};Y7 nh=2;J z=0;z<X8;z++){t=(t+1==X8?0:t+1)R a=z4[v][t],b=Vy[t]X a==u||b==v Xa i=a==-1?-1:Yp[a]+1,j=b==-1?-1:Yp[b]X i==-1&&j==-1)W O p=l<nh&&a!=-1&&i!=g+1,q=r<nh&&b!=-1&&j+1!=g;J x=0;x<l;x++Ux js[x]==a)p=Zl J x=0;x<r;x++Ux uk[x]==b)q=Zl if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gn(g,j,i)X p){js[l++]=a;ky(i,g,t)C q){uk[r++]=b;ky(g,j,t)C l>=nh&&r>=nh)Yx}Q m;}}xe;Zs Tide{S at=2048,go[32768]R xg(ll c,ll g,ll e)P{Zp t=c*Jo+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Q t>>49;}O ta(Yb,Y ji V9 at-go[xg(Hl+Wt)]<=32 W7 kr(Yd){go[xg(Vp,s.Gi,s.Ei)]=++at;}}vn;Xj cl[24][3],u0[24][3];Zs Relief{Y zj=0,f6=0,z7,ju,vt,kn=0;float z5 W3;Zx jc(){zj=0 W7 jh(Yd,Y q0){z7=Wp;ju=Xy V ja K;E f7=Yg u,S v){Zn e=Q8;Q v7[u]+vi[v]-(e&Ys*z7+(e V5*X3;};Ye<Wd Km ja[k]=f7(Y4,U[Ub)R x=Wd-L 1,N/32);Ue(ja,ja+x,ja+Wd)V h=ja[x]+.035*ju X!kn)kn=h;Yl kn+=.22*(h-kn);f6=L.03*ju,kn);zj=.855;zj*=Xp.958-q0,0.,.16)*6.25;vt=.70*ju;Wo Xm)z5[Xs=float(zj*Xp f7(Wa-f6,0.,vt));}Z4 Y tb(S x,S y,S z,S A,S B,S hk V9 z5[x][B]+z5[y][hk]+z5[z][A]-z5[x][A]-z5[y][B]-z5[z][hk];}Z4 Y ky(Yb)P{if(!zj||V4)Q 0.;Yi=Xt;Q tb(a?K5-J9,U[K6],J3],K5],U[b],c+1<N?J3+J9);}}xw;Zs cm{Zs Way{Xu a,b;S ni;Jk Ring{Way tz[2];};Ring mem W3;Zs td{Xu K9,x,y;};td kr(Yb,S g I l=D,c=Uu,h=Ui;S zi=g==l?h:g==c?l:c,u1=g==l?c:g==c?h:l;Yo=U[g-1],b=U[g],x=Xv(zi-1),y=Xv(u1)W2{(Xu)a,(Xu)b,(Xu)x,(Xu)y}W7 te(td u T x2)V2(u.i,u.j),V2(u.x,u.y)Qs&h=mem[u.i][u.j]R n=2;Qt=0;Yt k<n-1&&(h.tz[k].a!=u.x||h.tz[k].b!=u.y))k++Zi;k;k--)h.tz[k]=h.tz[k-1];h.tz[0]={u.x,u.y,vn.at}V3 nj(Yd,S g,uz::gm*d7,S tc I a=U[g-1],b=U[g]Qs&h=x2?mem[b][a]:mem[a][b]R n=2;Wc=0;v<n;v++W1 q=h.tz[v]X!q.ni)Yx S x=q.a,y=q.b;if(x2)V2(x,y)R i=x<0?0:Yp[x]+1,j=y<0?N:Yp[y]X i==g||j==g)W E ky=Yg p,S q,Qt T p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Q;if(p<q?(p<k&&k<q):(k<=q||k>=p))Q;if(k==q||k==p)Q;d7[tc++]={p,q,k};}X j<N)ky(g,j,i);Xi i>0)ky(i,g,j);K0 tc;}}vu;Zs Memo{Zs Cell{Zn z2;S ni;float v4;}rm[65536];Zn t3(Yb){Zn x=U[D]*509+U[Uu],y=U[Xt]*509+U[Uu-1];Zn z=(Xv(D-1)+1)*509+Xv(Ui)+1;Q x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}rn;Xj ks;Zs gp{M Y7 kt=2;Y uw=0;Zs f8{Yo,A,b,B0,K9,na,nb,x,y,gq;qw m;Y jk;S wm(S js)P{if(a<=js&&js<A)Q x+(js-a)X b<=js&&js<B0)Q y+(js-b)W2 js-na*(js>=A)-nb*(js>=B0)+na*(js>=i)+nb*(js>=j);}O ro(Yd,P qc&w,Y6,Y v4,Y qg,O gr){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*(i>=B0
)+nb*(j<i);y=j-na*(j>=A)-nb*(j>=B0)+na*(i<=j)Qs&O0=Z5;E&hd=Yk;ll ox=O0[A]-O0[a],oy=O0[B0]-O0[b],px=hd[A]-hd[a],py=hd[B0]-hd[b]Qs f9=Yg u,S v,ll o,ll p Kk(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*Hr*p-(hd[v]-hd[u]-px*((v>=A)-(u>=A))-py*Hr*o;};Vt=f9(a,i,ox,px)+f9(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=We jj=0.;E bc=Yg k,S l,S f T k<0||l>=N)Q;K1=Y4,v=U[l];Zn z=Q8;dg+=f*S(z&Ys;de+=f*S(z V5 X xw.zj)jj+=f*xw.z5[Xs;}Qs vv=[&]Yf){bc(a,b,1);}Qs k7=[&]Yf){bc(a,b,-1);}X A==b){k7(a-1,a);k7(A-1,b);Hs,B0)U9{k7(a-1,a);k7(A-1,A);k7(K6,b);Hs,A);vv(K6,B0);}k7(i-1,i);vv(i-1,a);vv(B0-1,j)X i==j)vv(A-1,b);Yl k7(j-1,j),vv(j-1,b),vv(A-1,i);D=Z{a,b,K9});Xt=L{A,B0,K9})-1;Uu=A;Ws=dg;Wt=de;jk=v4+U5,qf)+jj;S n=-Jq X!gr&&(jk<=qg+qb*n||vn.ta(s,m,jk)))H E bd=Yg l,S r){Yr=l;k<r;k++Vo=Y4,p=wm(k)R d=w.qs(u,p)X d>8)H n+=d*w.zh[u]F v:zx[u]Ux wm(Xw)>=p)H J Ur Ux wm(Xw)<=p)H}Ya}X!bd(a,A)||!bd(b,B0))H if(!w.zu W1 kp=[]V0{H}F k=D;k<=Xt;T k==a){k=A;W}if(k==b){k=B0;W}S r=Ui;if(k<a)r=Z r,a)X k<b)r=Z r,b)X k<i)r=Z r,i)X k<j)r=Z r,j)X!w.d4(k,r-1,wm(k)-k,n,kp))H k=r;}}gq=n;jk-=qb*n;Ya}Zx zt(Yd,S*p)P{Yr=D;k<=Xt Km p[wm(k)]=Y4;}};O gs(V6,S g,Y v4,Y6,S q8 T!kt||(!(kt&64)&&uw>.71)||((kt&32)&&q8!=zl)Wf u=U7 xx=kt&16?4:kt&512?1:2;S qo=Z nr[v],xx),gt=Z jq[u],xx);f8 yg{},z8{}V top Qn vm=0;vm<2;vm++){O v2=(kt&4)?vm==0:vm==1 X!v2&&!(kt&2)Um v2&&(kt&1024)Um vm&&top>0&&!(kt&2048))Yx J ix=0;ix<qo;ix U8 h4=Yp[mh[v][ix]]+1;J jx=0;jx<gt;jx U8 hc=Yp[uo[u*24+jx]Xl]X h4==hc||h4==g||hc==g)W J e=0;e<((kt&8||kt&256)?2:1);e U8 ka=Ku?zk[U[hc]]:zo[u])):1;S kb=Ku?zo[U[h4-1]]:zk[v])):Qu(e&&ka+kb<=2)W Yo=v2?hc:g-ka,b=v2?h4-kb:g,A=a+ka,hj=b+kb,i=v2?g:hc,j=v2?g:h4;if(Wh<0||A>N||hj>N Um v2&&A>=b&&hj>=a)W E be=Yg q Kk a<=q&&q<=A||b<=q&&q<=hj;}X be(i)||be(j))W z8.a=a;z8.A=A;z8.b=b;z8.B0=hj;z8.i=i;z8.j=j;O ok=z8.ro(s,w,Uk,v4,top,false)X!ok||z8.jk<=top||vn.ta(s,z8.m,z8.jk))W E&m=z8.m;Hf>z2{Hl+Wt}R h=q8;Yt h<=zl&&mj[h]!=z2)++h;if(h<=zl)W top=z8.jk;yg=z8;}}}Xf top<=0)H E&m=yg.m;S t0 K;yg.zt(s,t0)Q5(t0+D,t0+Ui,W8+D)Kj,yg.gq);Ya}}eu;Wn pb;M Y7 rp=5;Wn j7(V6,P qw&m,Y v4,Y6,S q8 T q8==zl)pb=false,ks=8;Zn xg=rn.t3(Xx;E&bf=rn.rm[xg W4];float gu=v4;if(bf.ni&&bf.z2==xg&&vn.at-bf.ni<4800&&v4<=bf.v4+.024*xv Wf js=Jq;mj[q8]={Vp,s.Gi,s.Ei}Qs no=[]V0{H}R v=Hg,m,js,no)X v==w.qz)H vm(s,w,m,v);v4-=v*qb;S gv[3]={D,D+Ui-Uu,Ui}R g=-1;Y u2=1e5;E tf=Yg k T k<=0||k>=N)Q;S x=U[k-1],y=Y4 Ja]V z=(e&Ys*Wp-.002*((e V5*Ve)-v7[x]-vi[y]X z<u2)g=k,u2=z;}F t=0;t<3;t U8 k=gv[t];tf(k);cl[q8][t]=Xv(k-1);u0[q8][t]=Xv(k);}Yr=q8+1;k<=zl Km Yu<3;j U8 x=cl[k][j]X x>=0&&Xv(Yp[x]+1)==u0[k][j])tf(Yp[x]+1)C g>0 Vo=U7 vt=Z jq[u],f5)R n=Z gk,nr[v])V qg=q8?-vl:0.,mk=We p9=q8?-vl-f3*xv:0.;Y tg=q8?f4*xv:0.;qw wn,ua;S rq=N,rr=N;P O yh=q8&&!pb;Y Xb=qg,jj=0.;S xx=vt+n;S gw=xx?ck:K3 z0=0,xm=1;S a0=U[g-1],b0=U[g];Zj js=qa[a0][b0];uz::gm xo[64]R tc=xe.rk(s,g,xo,rp);tc=vu.nj(s,g,xo,tc)F t=-tc;t<gw;t+=t<0?1:2 I z=vt==n?(z0>>1)+((z0&1)?vt:0):z0;S i=g,j=g;if(z<vt)j=Yp[uo[u*24+z]Xl];Yl i=Yp[mh[v][z-vt]]+1;S ve=xm X++z0==xx)z0=0,++xm;if(t<0)i=xo[~t].K9=xo[~t].j,z0=0,xm=Qu(i==j||i==j+1)W Yo=Z K9),b=L K9)R xi=i==g?a0:Qw,yi=i==g?b0:i==N?N:X6],xj=j==g?a0:j?U[j-J9,yj=j==g?b0:U[j];Zj one=qa[xi][yj],eu=js+(i==g?qa[xj][yj]:qa[xi][yi]);ll po=Z5[i],pp=Yk[i],O2=Z5[j]-po,P2=Yk[j]-pp;S k0=i>j?L a+1,b-ve):J0,a-ve),k1=i>j?Z K6,a+ve):Z N,b+ve)F zf=0;zf<(t<0?1:2);zf U8 k=t<0?xo[
~t].k:zf?k1:k0;if(k==a||k==b)W qw h;S h8=h.a=Z a,k),hj=L b,k),hk=h.b=a+b+k-h8-hj;h.c=hj-Qu(h8==D&&hj-1==Xt&&hk==gv[1]Um!w.zu&&(w.e7[h8]+hj-hk>8||w.e6[hk]+hk-h8>8)Xa xk=k?U[k-J9,yk=k<N?Y4:N;Zj A=one+qa[xj][yk K8[xk][yi],h1=eu+qa[xk][yk];h.ul=S(A&J5(h1&Ys;h.um=S(A J6(h1 V5;h.dC=(Z5[k]-po)*P2-(Yk[k]-pp)*O2;Y yz=v4+h.ul*Wp-X3*h.um-h.dC*J7;S d=w.zi(h)V cn=J2(xw.zj T yz+qb*d+.72*xv<=p9)W yz+=cn=xw.tb(xi,xj,xk,yi,yj,yk)C yz+qb*d<=p9 Xa p=Hg,h,d,Yg z Kk yz<=qb*z+p9;}Q2 p==w.qz||yz<=qb*p+p9 Vs vw=v4+jg(s,h,1,qf)+cn;Y ji=vw-qb*p;if(ji<=p9)W Hf>z2{Vp+h.dC,s.Gi+h.ul,s.Ei+h.um}R ix=q8;Yt ix<=zl&&mj[ix]!=z2)ix++X ix<=zl Um ji>0 T vn.ta(s,h,ji)||!qp(s,h))W E z8=vu.kr(s,h,g)X q8&&ks){--ks;if(j7(s,w,h,p*qb,Wy(z8);Ya}}vu.te(z8);vm(s,w,h,p);Ya}{E gx=Yg x,S y T x==N||y==N)Q 0.;Y q=Kr Ja]W2 q-(e&Ys*Wp+.002*((e V5*Ve);}V d7=L{gx(xi,yj),gx(xj,yk),gx(xk,yi)});ji+=Z tg,m8*d7)X ji<=(yh?Xb:qg)Xa x=U[h8],y=U[hj-1]X gl-ng[x][y]<p8)ji-=m9*xv;if(ji<=(yh?Xb:qg)||!qp(s,h)Um ji>qg T yh)ua=wn,Xb=qg,jj=mk;qg=ji;wn=h;mk=vw;rq=x;rr=y;}Xi h.a!=wn.a||h.b!=wn.b||h.c!=wn.c){ua=h;Xb=ji;jj=vw;}p9=L p9,(yh?Xb:qg)-tg);}}}E vx=[&](Kk q8&&eu.gs(s,w,g,v4,Uk,q8);}X(Kt if(wn.b){cm::td tz=vu.kr(s,wn,g)X j7(s,w,wn,mk,Wy(tz);Ya}ng[rq][rr]=gl;if(ua.b&&!pb){pb=Yv cm::td tz=vu.kr(s,ua,g)X j7(s,w,ua,jj,Wy(tz);Ya}}Xf!(Kt}qw nk;nk.a=D;nk.c=Xt;nk.b=gv[1];nk.dC=-Vt;nk.ul=-Ws;nk.um=-Wt;vm(s,w,nk,-v);bf={xg,vn.at,gu};H}Zs bg{S pr=0,n K,zd K;Zx jh(Yd){++pr Us Vo=Y4,v=Xv(k+1)X n[u]&&zd[u]==v)n[u]++;Yl n[u]=1,zd[u]=v;}}Y zj Yf V9 n[a]&&zd[a]==b?Kl Y(n[a])/L pr,1)):0.;}}xp;Zs ti{using t8=Zp;M Y7 hl=3841,he=8192,h9=12288,hc=4096;Zs Arc{Xu v,kq;Jk co{S bh,qm;Y jk;Jk Set{t8 z2;S bj;ll xy;t8 sig;Jk Map{Set jl[hl+1]R qk=K3 ke[he]={};Xc Vf[4][hc],qm[4][hl+1];Zx jc(){qk=0;memset(ke,0,Jh(ke));memset(Vf,0,Jh Vf)V3 je(t8 x){Zn g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yt ke[g]&&jl[ke[g]].z2!=x)g=(g+1)&(he-1)W2 g V3 ky(t8 x,t8 sig=0 I&i=ke[je(x)]X!i){i=++qk;jl[i]={x,-1,0,sig}F Qf<4;b++W1&w=Vf[b][(sig>>(b*12))&(hc-1)];qm[b][i]=w;w=i;}K0 i;}}bk[2];co rs[2][h9];Arc bl K[h9];Xc p[hl]K;t8 z2[512],kk[hl],tag K,vy[hl]R n=K3 Jv=3840;Y za=0.283,qm=za;ti(){RNG r(93979)F z=0;z<512;z++){z2[z]=(Uy&~511ull)|z;if(z<505)tag[z]=Uy&~(t8(hc-1)<<((z&3)*12));}}Zx gg(Yd,Y q0 T q0<qm||n>=Jv||n>=hl-1)Q;X5(Vv,N,p[n++]);qm+=(.985-za)/Jv W7 tj(Zw,Y kp,S xz=0,Y qf=1.){X5(Vv,N,p[n])R r=n+1-xz;Vm(kk,r,0);Vm(vy,r,0);Map*x=bk,*y=bk+1;co*u=rs[0],*v=rs[1];x->jc();x->jl[x->ky(0)].bj=0;u[0]={N,-1,0}V z7=Xk*Ve;Y qg=V7;S U0=-1,np=-1;Y x5=0;E w=[&]Yf){Zj h=qa[a][b]W2(h&Ys*z7-(h V5*X3;}R by[hl]Us Hm y->jc()F j=0;j<r;j U8 v=p[j+xz][k];kk[j]^=z2[v];vy[j]^=tag[v];by[j]=y->ky(kk[j],vy[j])V3 q=K3 cf=Y4,kg=k?U[k-J9;x5+=w(kg,cf)Jp[k]*jm[cf]*q5*qf;J h=1;h<=x->qk;h++){Set&kc=x->jl[h]X kc.bj<0)W J Qf<4;b++)J t=y->Vf[b][(kc.sig>>(12*b))&(hc-1)];t;t=y->qm[b][t]){t8 q7=kc.z2^y->jl[t].z2;S z=q7&511 X(z&3)!=b||z>=N||q7!=z2[z]||lo[z]>k||hi[z]<k Vs vw=-1e30;S arg Qn i=kc.bj;i>=0;i=u[i].qm Ug f=u[i].jk+w(u[i].bh,z)X f>vw)vw=f,arg=i;}vw-=kc.xy*jm[z]*q5*qf;Set&to=y->jl[t];to.xy=kc.xy+hh[z]X q>=h9)W bl[k][q]={(Xu)z,(Xu)arg};v[q]={z,to.bj,vw};to.bj=q;if(t==by[r-1]I zd=k+1<N?U[Ub:N;Y f=vw-x5+w(z,zd)-w(cf,zd)X f>qg)qg=f,U0=k,np=q;}++q;}Xf!q)Yx V2(Wa;V2(x,y)C U0<0)Q;E yl=U;Yr=U0;k>=0;k--W1 a=bl[k][np];np=a.kq;yl[k]=a.v C q3(yl)&&w5(yl)>s.h7()+V7 T zy(yl)<=B)s.jc(yl),Vh Xi qf<2.5&&Zq<kp)tj(s,kp,xz,qf==1.?1.5:2.5);}}};M ti wo;Zs Flow
{Zp tk K[8]={};Xc kq K={},p4 K={}R tl=We vm=1.,nov=1.,wp=1.,wq=-1.;Zx ym(Yd,Y q2 I dif=0,ky=0,rt=0 Us Vo=Y4,v=k==Wd?N:U[Ub;Zp&ke=tk[u][v/64],h=Up(v&63);dif+=v!=kq[u];ky+=!(ke&h);ke|=h;rt+=Z 12,abs(p4[u]-k));p4[u]=k;kq[u]=v C++tl==1)Q;Y z=dif+.03*N;vm+=.2*Qr(dif)/N-vm);nov+=.2*(ky/z-nov)V bm=Xp rt/(9.*z)-(1.23-.46*q2),-.55,.55);wp=exp(0.5625*bm)V gy=nov;if(wq<0&&q2<vk&&q2>=.18&&gy<0.07){wq=q2;vk=q2;}}}v0;Zs bn{S ml=1,gz=12,ru=5;S rw=2048,we=5;Y bo=.35,za=.28;Zs bp{ll qr;Y z2;S ca,ji,f7,q7;Jk List{bp a[16]R n,bq;Zx put(bp q I j=n++;Yt j&&a[j-1].z2<q.z2)a[j]=a[j-1],--j;a[j]=q;}Jk nq{qw m;S mid=0,q7=We qu=0,z2=0;};Xq g0(Y amp,Zn wc,K1,Un amp*ux[((wc^Zn(u*509+v))*0x9e3779b9u)W4];}O g1(Yd,P qc&w,S h,Y6,Y z9,Y nt,Zn wc,nq&yl){List ze[41],q1[41]R tn[2]={};Xr z7=Xk*Ve;P O cp=vf+s.hg>=1.;Vk f=U[h-1],t=U[h];Zn kn=qa[f][t]F zf=0;zf<2;zf U8 n=zf?N-h:h;E g2=zf?q1:ze;J kh=0;kh<=Z n-1,gz);kh U8 i=zf?h+kh:h-kh;K1=zf?X6]:Qw X Uj(u,h-1+zf)>8||(!kh&&ml==2))W E&q=g2[tn[zf]];q.n=0;q.bq=u X!kh)q.put({0,0,h,0,0,0});Yl J xm=1;xm<=Z n-kh,ru);xm U8 c=zf?i+xm:i-xm;qw m;D=zf?h:c;Uu=i;Xt=(zf?c:h)-1 X!qp(Xx)Yx S q7=Hg,m,Jq,[]V0{H}Q2 q7==w.qz Xa p=c?J3-J9,d=c<N?J3]:N;Zn js=qa[p][d K8[Qw][X6]];Zn jt=zf?qa[p][t K8[Qw][d]:qa[p][X6]K8[f][d]R g=S(jt&J5(js&Ys,r=S(jt J6(js V5;ll cq=(Z5[Ui]Jp Qo*(Yk[i]Jz[D])-(Yk[Ui]Jz Qo*(Z5[i]Jp[D]);q.put({cq,g*z7-r*X3-cq*J7-q7*qb,c,g,r,q7})C q.n)++tn[zf];}}Yz<tn[0];a++)J Qf<tn[1];b++W1&x=ze[a]Qs&y=q1[b]R u=x.bq,v=y.bq X(u==f&&v==t)||(ml==3&&u!=f&&v!=t))W Zn e=Q8 R g=S(e&J5(kn&Ys,r=S(e J6(kn V5 V vo=g*z7-r*X3+z9;Y wr=g0(nt,wc,Wa V ub=Qp;U6 W1&l=x.a[i]X cp&&l.z2+y.a[0].z2<ub)Yx Yu<y.n;j++W1&z=y.a[j]X cp&&l.z2+z.z2<ub)Yx qw m;D=l.ca;Xt=z.ca-1;Uu=Wu+1;m.j=Xw;Ws=g+l.ji+z.ji;Wt=r+l.f7+z.f7;Vt=l.qr+z.qr;S q7=l.q7+z.q7;Y d=U5,qf)-qb*q7;if(d+z9<=0 Vs q9=d+z9+wr;if(q9>yl.z2)yl={m,h,q7,d,q9},ub=Qp;}}K0 yl.mid!=0;}Y0 tp(V6,P nq&yl W1&m=yl.m;S h=yl.mid;E b=W8 X Uu<h)rotate(b+D,b+Uu,b+h)X m.j>h)rotate(b+h,b+m.j,b+Ui)Kj,yl.q7);}O rx(Vz zr,Y6 I h=1+X7(Wd)X x4&&X7(8)<we)h=Z Wd,Qj+1);nq a;Zn wc=Uy X!g1(s,w,h,Uk,p7[wc&4095]/zr,bo/zr,wc,a))H tp(s,w,a)Qy}};Y0 ki(Yd){Yz<N;++a){m5[a]=-1e9;J c:zb[a])m5[a]=L m5[a],sv(a,c)*Xk Vq(a,c)-pt*vi[c]);}}Y0 g3(V6,Zn qe){x2=!x2;V2(hh,jm);V2(zx,xq);V2(pf,v6);Ji(y3.Z0,y3.Ut);Xn I l=lo[i];lo[i]=Wd-hi[i];hi[i]=Wd-l;fa[i]={S(hh Qo,Jf};V2(v7[i],vi Qo;xc[i]=0;Yu<i;j++){V2(SR[i*N+j],SR[j*N+i]);V2(p5[Uo,p5[j]Qo;V2(cd[Uo,cd[j]Qo;V2(qx[Uo,qx[j]Qo;V2(ng[Uo,ng[j]Qo;}}Ka<X8;t U8 a K;Vm(a,N,-K4 Zz{S v=Vy[t]X v>=0)a[v]=u;}Wo Vy[t]=a[u];}qj.uv()Qs ry=[&](qd&x){Ji(x.p.Z0,x.p.Ut);x.zt(0,Wd);};V2(zk,zo)X xp.pr){bg fj{};fj.pr=xp.pr;Vm(fj.zd,N,-1)Vd a U8 b=xp.zd[a]X b>=0)fj.zd[b]=a,fj.n[b]=xp.n[a];}xp=fj C v0.tl I js K;Vm(js,N,N)Vd a++){js[v0.kq[a]]=a;v0.p4[a]=Wd-v0.p4[a];}X5(js,N,v0.kq)Vd a++){v0.tk[a][N/64]&=~(Up(N%64))F Qf<a;b++W1&x=v0.tk[a][b/64]Qs&y=v0.tk[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Up(b%64),y^=Up(a%64);}}}ry(s);ry(xs);w.jc(s)Us)Ha[Ub=Ha[k]+w.hj[k];Yj<Hb;i++)Ji(wo.p[i],wo.p[i]+N)R cr K,ct K;Wo{Yo=U2,b=Ud F v:zx[u])a=L a,Xw+K4 Ur)b=Z b,Xw-1);cr[u]=a;ct[u]=b;}Xr tb=.47,dis=.65,qr=.72;Wo Xm)if(qx[Xs>-100. I i=Wu,j=Xw;E tq=Yg a,Qt,S d I qy=k-(d<k)V g4=Y((Z5[k]Jp[d])*jm[a]-(Yk[k]Jz[d])*hh[a])*q5;S ve=J0,L cr[a]-qy,qy-ct[a]))W2 qr*Xp g4,-.4*xv,2.*xv)+dis*xv*Kl.24*ve);}V rc=Z tq(u,j,i),tq(v,Q7,j));qx[Xs=sv(Wa*Xk-Jl(Wa-.075*cd[Xs-tb*(rc+xv
*.55*abs(i-j)/N);}k5(Ht);ki(s);pw(s);}M Y7 u3=32,tr=5;M constexpr Y t4=.29,br=1.3;Wn arch(Vz zr,Y6 Vo=X7(N)X x4&&X7(3)Qq)u=yb[X7(x4)]R v=ye[u][X7(32)]Xl;if(X7(3)Qq&&nr[u]){v=u;u=mh[v][X7(Z nr[v],5))]V3 b=Wu+1,c=Xw X b+2>c Wf l=Z b,1+X7(tr)),q=Z N-c,1+X7(tr)Q2 X7(2))l=zo[u]X X7(2))q=zk[v]R a=b-l,d=c+q;if(a<0||d>N Wf d5=L{b+1,U2-4,Vb-5}),d6=Z{c-1,Ud+6,X1+5}Q2 d6<d5)H ll h8=Vl,h0=Z5[d]Jp[c],hd=Vr,h2=Yk[d]Jz[c]R Vc[d-1],i=a?K5-J9,j=d==N?N:U[d],f=U[b],t=J3-1];Zn ky=qa[i][f K8[t][j]+Q8;Zn sub=qa[i][x K8[u][f K8[t][v K8[y][j]V wg=br/zr;Y qg=0;bn::nq yl;J h=d5;h<=d6;h U8 k=U[h-1],z=U[h];Zn A=ky+qa[k][x K8[y][z],B0=sub+qa[k][z];qw m;Jm=b;m.j=c;Xt=d-1;Ws=S(A&J5(B0&Ys;Wt=S(A J6(B0 V5;Vt=(Z5[h]Jp[b])*hd-(Yk[h]Jz[b])*h8+(Yk[c]Jz[h])*h0-(Z5[c]Jp[h])*h2;Y jj=p7[Uy&4095]*wg;Y g5=Ws*Xk*Ve-Wt*2.e-6-Vt*J7+jj;if(g5+qb*Jq<=qg)W qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;E no=[]V0{H}R ze=Hg,p,w.zi(p),no)X ze==w.qz Xa q1=Hg,p2,w.zi(p2),no)X q1==w.qz Vs q7=U5,qf)+jj-qb*(ze+q1)X q7<=qg||!qp(s,p)||!qp(s,p2))W qg=q7;yl={m,h,ze+q1,q7,q7}C!yl.mid)H bn::tp(s,w,yl)Qy}Zs Drift{Xu lag[32]K;S at=We bt=-1;Y ym(Yd,S n,Y nu,S kw,Y uc,Y kf I u4=0,xg=at++%n;Xn Vo=X6],v=Xv(Q7);u4+=lag[xg][u]!=v;lag[xg][u]=v C at<=n)Q 1.;Y u5=(u4+.05*N)/(kw+.05*N)V cf=(N*(1.-exp(-uc*8192*n*.46/N))+.05*N)/(nu+.05*N)V rel=Xp u5/cf,.35,2.5)X bt<0)bt=rel;bt+=.17*(rel-bt)W2 pow(bt,kf);}}bv;Zs Purse{Y c K,p K,rz K,bb K;Zx jt(){X5(v7,N,rz);X5(vi,N,bb);X5(v7,N,c);X5(vi,N,p)W7 bw(){X5(rz,N,v7);X5(bb,N,vi)W7 g6(Yd Ug v1=.05;Y wi=.92;Y r3=.1;J i=1;i<N;i++Vo=Qw,v=X6];Zn q=Q8 V g7=(q&Ys*Wp-(q V5*X3;Y err=g7-c[u]-p[v]V d=v1*Xp err,-xv,xv)V r=.5;c[u]+=r*d+r3*v1*(rz[u]-c[u]);p[v]+=(1.-r)*d+r3*v1*(bb[v]-p[v]);}Y y=0;Xn){v7[i]=rz[i]+wi*(c[i]-rz Qo+y*.5;vi[i]=bb[i]+wi*(p[i]-bb Qo+y*.5;}}}ud;Zs Filter{Y ue=-0.9926;O mo(Yb,Y g5,Y z9,Y q0,Y zr,Y qf,Y mp,O paid,P qc&w,Y qb T g5+z9<mp-1.78*xv)H E ja=Vw T i<0||j==N)Q 0.;S x=X6],y=U[j];Zn q=qa[x][y]W2(Kr-(q&Ys*Wp+(q V5*X3)/xv;};Yi=Ui;Y d0=ja(a-1,b),d1=ja(K6,c),d2=ja(c-1,a)V h=L{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})V q=(g5+z9)/xv;Y z2=(0.37025)*(1.)+(0.1487)*(q0)+(1.2146)*(1./(zr*xv))+(0.09235)*(Kl z9/xv))+(0.4611)*(Z 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xp Vt*J7/xv,-1.,1.))+(-0.46725)*Qr(q0>=vk))V p0=ja(a-1,a),p1=ja(K6,b),p2=ja(c-1,c);z2+=(1.4348)*(L{p0,p1,p2}));z2-=(0.273175)+.9926;O bx=z2>=ue;ue=Xp ue+.0022*(bx-(.72*(.45+q0))*paid),-6.,2.)W2 bx;}}nw;Zs Shuttle{S p K,at K,m,bz K={},b3=0;ll A K={},he K={Jk jv{S v[9],n=0;ll o=0,h=0,c=0;Zx ky(K1){v[n++]=u;c+=o*J8;o+=hh[u];h+=J8;}}x;Zs ew{S g=0,e=0;ll mq=We ny=0;}t;S r4(Yo V9 a<0||a>=m?N:p[a]W7 xg(){Yj<m;i++Vo=p[i];at[u]=i;A[Q7]=A[i]+hh[u];he[Q7]=he[i]+J8;}U6)at[x.v[i]]=-1;}ew j4 Yf,P jv&y)P{K1=r4(a-1),v=r4(b)Qs b4=[&](P jv&r Kk r.n?qa[u][r.v[0]K8[r.v[r.n-1]][v]:Q8;}Qs z5=[&](P jv&r W1&z=xw.z5;Q r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[Xs;};Zn l=b4(x),r=b4(y)W2{t.g+S(l&J5(r&Ys,t.e+S(l J6(r V5,t.mq+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(he[m]-he[b]),t.ny+(xw.zj?z5(x)-z5(y):0.)}W7 yo Yf,P jv&y,P ew&v){Uq+a+x.n,p+b,(m-b)*Yw);U6)bz[p[a+i]=x.v[i]]=b3;m+=x.n-y.n;x=y;t=v;xg();}O d4(Vz zr,Y6){++b3;S root=x4&&X7(2)?Qj:X7(N)R xx=4;m=N;x=jv{};t={0,0,Vp,0.};X5(Vv,N,p);X5(Z5.data(),N+1,A);X5(Yk.data(),N+1,he)R je=0;ew jk;jv Vf;Y xn=-1e12;Yu<4;j U8 xm=1+X7(xx),a=Xp root+1-xm+X7(xm),0,N-xm);jv y;Yj<xm;i++)y.ky(p[a+i]);ew v=j4(a,a+xm,y)V qu=Wp*v.g-Ke+v7[p
[a+xm-1]]+vi[p[a]]+.3*r.d8()/zr;if(qu>xn)xn=qu,Vf=y,jk=v,je=a;}yo(je,je+Vf.n,Vf,jk)V z9=p7[Uy&4095]/zr;J q8=0;q8<16;q8 U8 u2=0,xn=m,f=x.v[0],l=x.v[x.n-1];U6 Vo=x.v[i]F a:zx[u])u2=L u2,at[a]+K4 b:xq[u]Ux at[b]>=0)xn=Z xn,at[b])C u2>xn+xx Wf qg=-1,yp=-1,gq=We qu=-1.e12,d7=0;ew v1,U0;jv uk;S cu=5;E zw=Yg g8,S Wr){jv y;J n=0;n<=xx;n U8 a=g8-Wr*n,b=a+n;if(Wh>m)Yx if(n Vo=p[Wr?a:K6]X bz[u]==b3)Yx if(Wr){y=jv{}F q=a;q<b;q++)y.ky(p[q])U9 y.ky(u)C a>xn||b<u2||(!q8&&!n))W ew v=j4(a,b,y)V bq=Wp*v.g-Ke+z9 X!n Ug ji=us(s.hg,Xk,Ve*v.g)-Ke+z9-(v.mq-Vp)*q5*qf;if(ji+w.q9*qb<=d7||vn.at-vn.go[vn.xg(v.mq,s.Gi+v.g,s.Ei+v.e)]<=32 Xa d=0 X!w.zu){Xn Vo=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.qs(u,i)X h>8){d=w.qz;Yx}d+=w.zh[u]*h;}}ji-=qb*(d-w.q9)X d!=w.qz&&ji>d7)d7=ji,yp=a,U0=v,gq=d;W}Y d=0 X!w.zu)U6 Vo=x.v[i],r5=a+i;d+=w.zh[u]*L{0,U2-r5-n,r5-Ud});}ll mq=t.mq+x.c+A[a]*x.h+(he[m]-he[b])*x.o+Z x.o*y.h,y.o*x.h)V z2=bq+v7[y.v[n-1]]+vi[y.v[0]]-J7*(mq-Vp)-qb*d;if(z2<-.54*xv)W z2+=.26*r.d8()/zr;if(z2>qu)qg=a,uk=y,qu=z2,v1=v;}};zw(je,0)X u2<=xn)zw(u2,0),zw(xn,1);Yj<Z cu,jq[l]);i U8 a=at[uo[l*24+i]Xl]X a>=0)zw(a,1);}Yj<Z cu,nr[f]);i U8 b=at[mh[f][i]]X b>=0)zw(b+1,0)C yp>=0){yo(yp,yp,jv{},U0);X5(p,N,Vv);s.Gi+=U0.g;s.Ei+=U0.e;Vp=U0.mq;s.km();s.zt(0,Wd);qw h;h.c=Wd;w.jh(s,h,gq-w.q9);vn.kr(s)Qy}if(qg<0)H je=qg+x.n;yo(qg,qg+uk.n,uk,v1);}H}S r6(Vz q0,Y zr,Y6 T q0<.065||q0>.958)Q 0;Q d4(s,w,r,zr,Uk);}}nz;Y0 g9(Zw,X2,Q4,Y bo=Vj,Y mu0=Ju T bo>.5&&N>=50)ko(Wk);ud.jt();xw.jc()V uf=.12;Xr r7=0.11,b5=1,b6=0.982,CH=0.059,fade=.100;Vk ml=1,qo=4,we=6;Xr ea=1.82,t5=.35,pEnd=0.747;nf=2;rf=.6;Y qq=1./pn;j6=29000/(qq*100+.002);Vx){xc[i]=0;Yu<N;++j)p5[Uo=S(j6*(qq*sv(K9)-Jl(K9)));}j6*=q5;Xr r8=0.874,fx=1.4,rho=.27,vh=.05;Y bt=-1;S eb K;Xn)eb[X6]]=Xv(Q7)R yq=8;Vk r9=256;cg=1.18;uy=1;rj=7;ch=5;if(N>=50)for(Y&d:ux Ug u=(Y5(1048576)+.5)/1048576.;d=-log(-log(u));}m8=.82;f3=.34;f4=.7;xv=Xy;mi=12;wl=1.63;ck=30;f5=5;vk=.039;Xr ec=0.76,ha=1,n5=1.5;Vk fk=8;m9=.30;p8=3;Xr lose=2.52;gk=f5;if(gk&&N>=50)z3()V q2=0;Xr ramp=lose*1.875,cv=.018;Vk liftR=7;wk=4;yf=6;fu=4;fv=GAP;Yj<4096;i++)p7[i]=-log((i+.5)/4096.);e3=13;ya=4;fr=2;GAP=6;ft=6;e4=1.5;kg=.06;e8=.05;P O b7=N>=20,q6=bo>0.5;if(q6){X8=qj.je=0;Vm(zk,N,1);Vm(zo,N,1);}Y zn=0.001+38.0*Z 0.01,Xk)V T0=b7?zn*(q6?0.38:0.135):bo*pz(s,qv,1)V Tend=b7?zn*0.055:T0*1e-4;Y zr=Vj/T0,adj=Ju;long zd=We za=Zq,ed=Vj/L 1e-9,qi-za);Vh long zz=0,zg=0;qc j5;qd peak;Y xn=-Z9 R b4=0 Zi P E&ke:xq)b4+=S(ke Z3);P Zn qe=N<50?0u:(4*b4<N?6:13);Vk fq=15-ml;if(qe)fp(qe);O v5=W9&&Vp<=B;if(v5){Vm(j5.zh,N,4);j5.jc(s);j5.zu=Yv Wo if(U2||Ud!=Wd)j5.zu=Zl}Y yr=Vj;S z6=0;Xr m3=(W9)?k6(s):Ju;Y qb=Ju,qf=Vj;E k8=[&](){v5=Zl if(!Qa)Q;E p=x9(U)X q3(p)&&zy(p)<=B)s.jc(p);Yl s=xs;Qa=0;Vh}R ys=0,mid0=0,late0=We u6=.625;Y ts=.385;constexpr Y sens=.92,b8=1.1,b9=.28;Y7 tau=15;M bn n6;RNG db(qv.s^0xabb195c18ULL);RNG grow(qv.s^0xc0371793ULL)Zi;;zg++T(zg&255)Qq Ug t=Zq;gl=1+p8+S(zg>>10)Je*ed;q2=q0;eu.uw=q0;mi=q0<.44?12:12;yq=q0<.42?10:11;fr=3+(q0<.45?-1:1)*Qu(v5&&q0>=ts&&q0<.956&&!(zg&16383)){ts+=.25;uf=q0;ud.bw();g3(s,j5,qe);xe.xg();ud.jt();xn=-1e20;E dd=[](E ke I kq K;Vm(kq,N,-1);Xn)if(ke[i]>=0)kq[ke[i]]=i;X5(kq,N,ke);};dd(eb);Ye<Z tau,bv.at)Km dd(bv.lag[k])C v5&&q0>=uf){uf=q0+.052;if(q0>=.12&&q0<.959)xw.jh(s,q0);Yl xw.zj=0. C v5&&!(zg&2047)){zz+=nz.r6(s,j5,grow,q0,zr,Uk)C v5&&q0>=t4&&!(zg&(u3-1)))Yu<L 1,256/u3);j++)zz+=arch
(s,j5,qv,zr,Uk)X v5&&n6.ml&&q0>=n6.za&&q0<.982&&!(zg&(n6.rw-1))&&n6.rx(s,j5,db,zr,Uk))++zz;if(W9&&q0>=.08+xp.pr*.15)xp.jh(s)X W9&&!(zg&16383))v0.ym(s,q0)X W9 T!Hb&&q0>=wo.qm){ud.bw();ko(Xk);k5(Ht);ud.jt();}wo.gg(s,q0)C W9&&q0>=u6&&q0<.975&&!U4){u6+=.085;qd b=xs;Y f=xt;wo.tj(b,qi,J0,Hb-960)Q2 xt>f+V7&&xt-s.h7()+qb*Qa>(qf-1)*(xs.qr-Vp)*q5){s=xs;if(v5){Qa=0;j5.jc(s);}}Xf N>=20&&(zg&16383)Qq T!zg||(zg&Xo==0)ki(s);pw(s)C qe T q0>=.03 T!(zg&4095))ud.g6(s)C Kp)vj(s,qv)X q6&&(zg&4095)Qq Ug f=s.h7(Q2 f>xn){peak=s;xn=f C(zg&(xe.jr?32767:Xo)Qq T xe.jr&&X8==16 T!(ys%8))qj.je=12+late0++%4;Xi!(ys%2))qj.je=6+mid0++%6;Yl qj.je=ys/2%6;}ys++;qj.gg(peak);xe.xg();xn=-Z9;}Xf(zg&511)Qq Vo=U1 zg>>8)%N);fm(s,u);fm(s,(u+1)%N);wj(s,u);wj(s,(u+1)%N);fo(u,qe);fo((u+1)%N,qe)C q6)qf=Vj+t5*m3*L Ju,Vj-q0/pEnd);Xi mu0>Ju)qf=Vj+mu0*L Ju,Vj-1.2*q0)C v5 Ug u=q0/b6;if(u>=Vj)k8();Yl{if(zg&&!Qa)++z6;if(zg&&Kp){yr=Xp yr*exp(.10*(CH*.18-z6/32.0)),.04,4.0);z6=0 X!j5.zu&&(zg Xl)Qq)j5.gh(s);}qb=zn*.075*.25*yr*pow(2.0/.075,u*u);}Xf b7&&zg&&Kp Ug rate=(zz-zd)/8192.0;Y decay=qe&&q6?fade:0.01;Y uc=ea*(qe?1.2:Vj)*(q6?0.019:0.003)*pow(decay,q0*(1+r7*(1-q0))*b5)R yt=0;Xn I&h=eb[X6]],v=Xv(Q7);yt+=h!=v;h=v;}Y nu=N*(1-exp(-fx*uc*8192/N))V u5=yt/(nu+.02)X W9){u5*=v0.wp;if(q0>=b9)u5*=b8*bv.ym(s,tau,nu,yt,uc,sens)C bt<0)bt=u5;bt+=(u5-bt)*rho;Y v1=Xp-vh*log(.025+r8*bt+(1-r8)*rate/(uc+1e-6)),-.06,.06);adj=Xp adj+v1,-1.8,Vj);zd=zz;}zr=Vj/(T0*pow(Tend/T0,q0)*exp(adj));}vl=wl/zr;qw m;Y x5=-Qu(qe&&zg%r9==0 T!f2(Wi,zr,qf,v5?qb:0,x5))W}Xi qe&&(qv.s>>60)<(Zn)ml T!((qv.s&7)?rg(Wi,qo,we):four(Wi,qo,we)))W}Xi qe&&U1 qv.s>>60))<ml+fq T V0(qv.s>>48&15)<yq T!fan(Wi,zr,Uk*Z 10,Qa),x5))W}Xi!re(Wi))W}Xi!j4(Wi,qe)Vs d=U5,qf)X v5){d+=xw.ky(Xx R js=j5.zi(m)V z9=Jg;E df=[&]Qr mp T V4||q2<cv)Q;Y wt=z9*(lose+q2*q2*ramp)X q2>=vk+.01&&d+wt<=mp&&U1 qv.s>>34)&15)<fk T d+wt+n5*xv<=mp&&d+z9+1.78*xv<=mp)Q;E ja=[&]Yf T Wh>=N)Q 0.;S Vc[b]Ja]W2 Kr-(e&Ys*Wp+(e V5*X3;}V d7=L{ja(D-1,Uu),ja(Xt,D),ja(Uu-1,Ui)});wt=ha*wt+ec*d7 C nw.mo(s,m,d,z9,q2,zr,qf,mp,d+wt>mp,j5,qb)&&qp(Xx){zl=q2>=vk?mi:J2(j7(s,j5,m,d+z9,Uk,zl)){vn.kr(s);++zz X!Qa)Vh}}}X d+z9+qb*js<=0){df(0);W}E xu=Yg x Kk d+z9<=qb*x;}R q7=j5.zq(s,m,js,xu)X q7==qc::qz||xu(q7)T!V4&&q2>=cv I z0=U[D],z1=U[Uu]R gq=j5.zu?0:j5.qx[D]*j5.qs(z0,D+Ui-Uu)+j5.qx[Uu]*j5.qs(z1,D);df(qb*(gq-js));}W}if(vn.ta(s,m,d+z9-qb*q7)Um!(V4==2?wf(Xx:V4?jp(Xx:qp(Xx)T!V4&&S(qv.s>>50&15)<liftR&&lift(s,m,j5,z9,Uk,qv)){zz++X!Qa)Vh}W Xf!V4){vm(s,j5,m,q7)U9{xd(Xx;j5.jh(s,m,q7);}vn.kr(s)U9{if(d<0&&d+(Jg)<=0 Um!jf(Xx)W xd(Xx;}zz++X!Qa&&(d>0||v5||qf!=Vj)&&Vp<=B)Vh}ud.bw();k8();Vh x4=0;}M uint16_t jw W3;Xj zm=0;Y0 up(T!Hb){zm=0;Q;}Vx)memset(jw[i],0,Jh(uint16_t)*N)F r=0;r<Hb;++r){P Xc*ke=wo.p[r];Ye+1<Qd)jw[ke[k]][ke[Ub]++;}zm=Hb;}Q3 jy Yf T Wh<0||a>=N||b>=N||!zm)Q Ju;Q Z Vj,Y(jw[a][b])/zm);}LX Zs Band{using t8=Zp;Zs vp{t8 a,b;vp operator&(vp x V9{a&x.a,b&x.b};}vp operator|(vp x V9{a|x.a,b|x.b}W7 t3(Qt){Hh|=Up(k&63)W7 del(Qt){Hh&=~(Up(k&63))V3 Vf(V9 a?Y8(a):64+Y8(b)V3 pop(T a I i=Y8(a);a&=a-1;Q i V3 i=Y8(b)+64;b&=K6;Q i;}O has(Qt V9(Hh>>(k&63))&1 V3 qk(V9 Jw(a)+Jw(b);}operator O(V9 a||b;}};M vp qt(S i Kk{i<64?(Up i)-1:W5,i<=64?0ULL:(Up(i-64))-1};}M Y7 hl=128,he=1<<16,hf=1024,h9=24;Zs Job{S at,to,dh,t6,kc,zd,xm,qi;ll o,p;vp zx,ee;Jk Line{vp yz,et;S tm,zd;Zn hash;Y qu;Jk Ed{Y g5,f;Zn code;S src;Xu vq;Jk Back{Xu ef,vq;}R qo=244
,mr=15,xx=112,t7=6;Y x6=1.;Y rc=0.188,wr=.044,dj=.24,disp=.12;S ms[hf*(h9+8)]V eg=.11,bins=126;Y dk[4096]V eh=.1,mix=1.37,yq=0.81,grip=1;S brk K={}R tries=5,land=2;Y n7=1.04,dl=.6,wide=1.4;Qe>mo(J4 I n=Z{N,126,xx/2+Y5(xx)}Q2 Wb>=yq I za=Y5(N-n+1)X Y5(5)Qq)za=Y5(2)?0:N-n;Vm(brk,N,1)W2{za,za+n}V3 qk=Z land,(n+10)/11)V ju=Xy,dm K,vw K;S k9 K,vo[2]R ze=N,q1 Qn i=1;i<N;i U8 a=Qw,b=X6]V ev=sv(Uv*Xk-Jl(Uv;dm[i]=(ev-grip*(v7[a]+vi[b]))/ju+mix*(zm?jy(Uv:xp.zj(Uv);k9[i-1]=i;}dm[0]=.5;Y g=1.e6;S Vf=Y5(N),Xb=Y5(N)F r=0;r<tries;r U8 i=1+Y5(Wd),a=Qw R ex=Z jq[a],14)X!ex Xa u=zb[a][Y5(ex)]R j=Wu X!j||abs(j-i)<n/6||abs(j-i)>dl*N Vs b=dm[i]+dm[j]+(v7[a]+vi[u]-sv(a,u)*Xk+Jl(a,u))/ju;if(b<g)Vf=i,Xb=j,g=b;}vo[0]=Vf;vo[1]=Xb;Y fuzz=eh*(.5+Wb)V w=wide*Z N,L n,S(n*(1+Wb))))F i=1;i<N;++i I d=N;Yu<qk;j++)d=Z d,abs(i-vo[j]))V z=(d*qk-.42*n)/w;Y near=z;vw[i]=near+n7*dm[i]-fuzz*ux[X4 Xl];brk[i-1]=0;}Ue(k9,k9+n-1,k9+Wd,[&]Wg vw[a]<vw[b];});Ye<n-1;k U8 i=k9[k];ze=Z i,ze);q1=L i,q1);brk[i-1]=1;}ze=J0,ze-1);q1=Z N,q1+1)X ze<n/6)ze=J2(N-q1<n/6)q1=N;Q{ze,q1}V3 ku=0,tab[he]={},loc[he],own K,jz[hl],xh;Zn z2[hl]V qu[hl][hl],dn[hl],kg[hl],z7,ju;ll po[hl],pp[hl]R pi[hl];Job vq[hl];Ed y9[hf*(h9+8)];Line Xd[hf],u1[hf];Back cw[hl][hf];Band(){RNG gen(212733)Zi E&x:z2)x=gen.qm();}Y w Yf)P{Zj e=qa[a][b]W2(e&Ys*z7-(e V5*X3 W7 n8(J4,S l,S r,O u9){ju=Xy;z7=Xk*Ve;S m=0;Vm(own,N,-K4 i=l;i<r;I j=Q7;Yt j<r&&!brk[j-1])++j;Job&z=vq[m++];z.at=i;z.to=j;i=j;}xh=m;if(u9)Ji(vq,vq+m);po[0]=pp[0]=pi[0]=0;Yj<m;i++W1&z=vq[i]R a=z.at,b=z.to;S u2=0,xn=N;Ua Vo=Y4;own[u]=i;u2=L u2,U2-k+a);xn=Z xn,Ud-k+a);}z.xm=b-a;z.dh=u9?r-xn-z.xm:u2-l;z.t6=u9?r-u2-z.xm:xn-l;z.o=Vl;z.p=Vr X u9)V2(z.o,z.p);z.kc=U[u9?K6:a];z.zd=U[u9?a:K6];po[Q7]=po[i]+z.o;pp[Q7]=pp[i]+z.p;pi[Q7]=pi[i]+z.xm;jz[i]=i;}sort(jz,jz+m,Vw Kk vq[i].t6<vq[j].t6;});Yj<m;i++)vq[jz[i]].qi=i;S zi=l?U[l-J9,qm=r<N?U[r]:N;vq[m].zd=u9?qm:zi;vq[m].kc=u9?zi:qm;E ej=[&]Wg u9?w(b,a):w(Uv;}F a=0;a<=m;a++Vo=vq[a].zd,b=a==m?0:a+1,v=vq[b].kc;Y z=ej(Wa;kg[b]=z;dn[a]=(u==N||v==N)?z*.5:((1-dj)*.5*(z+(u9?vi[u]-v7[v]:v7[u]-vi[v]))+dj*(u9?vi[u]:v7[u]));}Yj<=m;i++){Job&d=vq[i];d.ee={};d.zx={}X i<m)Yr=d.at;k<d.to;k U8 v=Y4 F a:(u9?xq[v]:zx[v])Ux own[a]>=0&&own[a]!=i)d.zx.t3(own[a]);}Y jo[h9]R nn=0,ind[h9]R k=i==m?0:Q7;Yu<=m;j++Ug zq=ej(d.zd,vq[j].kc)-kg[j]+dn[j?j-1:m]-dn[i];qu[Uo=zq/ju;if(zm&&j!=m&&j!=i&&j!=k Ug ns=u9?jy(vq[j].kc,d.zd):jy(d.zd,vq[j].kc)X ns>0.01)zq+=0.12*ju*ns C j==m||j==i||j==k Vs z=zq-disp*ju*(.014*abs(pi[k]-pi[j])+.2*Z 4,L{0,vq[j].dh-pi[k],pi[k]-vq[j].t6}))Q2 nn==mr&&jo[nn-1]>=z Xa t=Z nn,mr-1);Yt t&&jo Ko<z)jo[t]=jo Ko,ind[t]=ind Ko,--t;jo[t]=z;ind[t]=j;nn=Z nn+1,mr);}Yu<nn;j++)d.ee.t3(ind[j]);}}Zx nf(Zw,X2,S l,S r,O u9,Y kp){n8(s,qv,l,r,u9)R m=xh;Line*x=Xd,*y=u1;x[0]={qt(m),qt(m),0,m,0,0}R n=1,qg=-1,ix=We xn=1.e-12,u2=-1.;S wu=0,id0=-1;Y ev=rc*ju*(.4+1.2*Wb),eta=wr*ju*1.7*Wb V nk=x6*q5/ju;ev/=ju;eta/=ju;Yj<4096;i++)dk[i]=eta*ux[X4 Xl];Ye<m&&n;k++Hm S ex=0;ku++R yu[256]={}V floor=u2-eg;vp dq={~qt(k+1).a&qt(m).a,~qt(k+1).b&qt(m).b}F j=0;j<n;j++W1&t=x[j];vp a=t.yz;S w=jz[t.et.Vf()],yv=vq[w].t6,at=t.tm;if(yv<at Xa v=t.zd;vp u0={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u0.qk();vp va=(u0|vq[v].ee)&a;S kn=u0.Vf(Q2 kn+1<m&&a.has(kn+1))va.t3(kn+1)X yv==at)va={},va.t3(w);Yt va I i=va.pop()Qs&z=vq[i]X z.dh>at||z.t6<at||(i!=w&&yv<at+z.xm)||(z.zx&a)Xa g=gaps+S(i&&a.has(i-1))+S(a.has
(Q7))-Qu(g>t7)W ll hk=J2(i!=kn){vp b=a&qt(i);Yt b Vo=b.Vf()R e;if(u<64){t8 kk=(~b.a)&(W5<<u)X kk){e=Y8(kk);b.a&=(W5<<e)U9{e=64;b.a=0;}}Yl{t8 kk=(~b.b)&(W5<<(u-64));e=64+Y8(kk);b.b&=(W5<<(e-64));}hk+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qu+qu[v][i]-hk*nk;vp bh=a;bh.del(i)X bh.a==dq.a&&bh.b==dq.b Ug qr=d+qu[i][Ub X qr>xn)xn=qr,qg=k,wu=j,id0=i;}Zn h=t.hash^z2[i]R b=(h+z2[i]*13585u)W4;Y fit=d-ev*g+dk[X4&4095]X fit<floor&&n>qo/2&&h!=0 Xa e;if(tab[b]==ku&&y9[loc[b]].code==h&&y9[loc[b]].vq==i){e=loc[b]X d<=y9[e].g5)W yu[ms[e]]--U9 tab[b]=ku,loc[b]=e=ex++R bin=84+S(Xp(fit-u2)*bins,-84.,171.));yu[bin]++;ms[e]=bin;y9[e]={d,fit,h,j,(Xu)i};}}S t7=qo,vr=255;Yt vr>0&&t7>yu[vr])t7-=yu[vr--]X ex>=qo)u2+=(vr-84)/bins;Yl u2=L-2.5,u2-.2);n=0;Yz<ex&&n<qo;a U8 b=ms[a]X b<vr||(b==vr&&--t7<0)Xa j=n++Qs&c=y9[a]R i=c.vq;E&z=vq[i]Qs&t=y[j];t=x[c.src];cw[k][j]={(Xu)c.src,(Xu)i};t.qu=c.g5;t.yz.del(i);t.et.del(z.qi);t.tm+=z.xm;t.zd=i;t.hash=c.code;}V2(x,y)C qg>=0 I ids[hl];ids[qg]=id0;ix=wu;Yr=qg-1;k>=0;k--W1 z=cw[k][ix];ids[k]=z.vq;ix=z.ef;}E p=U;Yo=u9?r-pi[qg+1]:l;Ye<=qg;k++W1&z=vq[ids[u9?qg-k:k]]F j=z.at;j<z.to;j++)p[a++]=U[j]C!q3(p))Q;if(zy(p)>B)x6=Z 32.,x6*1.35);Yl{x6=L 1.,x6*.91)X w5(p)>s.h7()+1.e-12)s.jc(p),Vh}}}Zx tp(Zw,X2,Y kp){Yt Zq<kp W1[l,r]=mo(s,qv)R a=r-l;nf(s,qv,l,l+a,Y5(2),kp);}}};Y0 ds(Zw,Q4){G>u7(N),wv(N);O vb=Yv Yt vb&&Zq<qi){vb=Zl Yz<N&&Zq<qi;a++)J xm=1;xm<=4;xm++)J dir=0;dir<2;dir++)J d=1;d<N;d++){qw m;V4=J2(dir==0){Jm=a+xm;Xt=Uu+d-1 U9{Uu=a;Xt=a+xm-1;D=a-d C D<0||Xt>=N||Uu>Xt)Yx jd(Xx X U5)>V7&&jf(Xx){xd(Xx;vb=Yv}Xf Hc)Yx Vx I fs=N,lp=-1;Wc:xq[X6]])fs=Z fs,Xw)F u:zx[X6]])lp=L lp,Wu);u7[i]=fs;wv[i]=lp;}Yz+2<N&&Zq<qi;++a I x=K5],cMax=Z{Wd,hi[x],u7[a]-1})F c=a+2;c<=cMax;++c I y=J3]X lo[y]>a||wv[c]>=a)W qw m{};V4=1;Jm=-1;Xt=c;uu(Xx X U5)>V7&&k3(Xx){xd(Xx;vb=Yv Yx}}}}Vh}Y0 x0(qd&x7,Uw&x3){qd x8;x8.jc(x3);O dt=x7.qr>B?x8.qr<x7.qr:x8.qr<=B&&x8.h7()>x7.h7()+V7;if(dt&&q3(x3)){x7=Q6(x8);ql(x7);}Jj ww(Zw,X2,S ze,S q1,Y kv){Zs cx{G>vc,wx;Zh<ll>xy{0};}xl[2];G>cy(N,-1),jo(N,0)R zf=0;Vk d4=1+Y5(6)F k=ze;k<q1;I kp=Z q1,k+1+Y5(d4))Zi;k<kp;++k Jy=Y4;cx&c=xl[zf];cy[v]=zf;c.vc.W0;jo[v]=S(c.vc Z3);c.xy.Zk c.xy.Wr()+U3);}zf^=1 C Qg.Y9)Q;J d=0;d<2;++d)Wc:xl[d].vc I yw=0;Uz Ux cy[u]==1-d)yw=L yw,jo[u]);xl[d].wx.Zk yw);}Vk n0=Kb Z3,n1=Qg Z3,ug=2*(n1+1);Xr q4=-1e100;J1>dp((n0+1)*ug,q4);Zh<Zn char>z4(dp Z3,0);Vk zi=Xv(ze-1),u1=Xv(q1);Xr mt=Wk;E ej=Yg u,Un mt*sv(Wa Vq(Wa;};dp[0]=dp[1]=0;Yj<=n0;++i)Yu<=n1;++j I xz=i*ug+2*j,k=ze+i+j;if(dp[xz]==q4&&dp[xz+1]==q4 Xa prev0=i?Kb[i-1]:zi,prev1=j?Qg[j-1]:zi;ll y2=L0+Z5[ze]+xl[0].xy[i]+xl[1].xy[j]F d=0;d<2;++d I h=d?j:i,other=d?i:j;P cx&c=xl[d]X h==S(c.vc Z3)||c.wx[h]>other Xa v=c.vc[h]X k<Vb||k>X1 Vs f0=dp[xz]+ej(prev0,v),f1=dp[xz+1]+ej(prev1,v)R v3=d?xz+3:xz+ug;dp[v3]=L f0,f1)-kv*Y(y2*Ul)/B;z4[v3]=f1>f0;}}S i=n0,j=n1,r5=i*ug+2*j;S d=dp[r5+1]+ej(Qg.Wr(),u1)>dp[r5]+ej(Kb.Wr(),u1);G>p=U;Yr=q1-1;k>=ze;--k I kq=z4[i*ug+2*j+d];Qb=d?Qg[--j]:Kb[--i];d=kq;}x0(s,p);Jj j2(Zw,X2,S qo,S ek,Y kv,Q4){Zs el{S Jx,U0,uh,mu;ll xy,qf;};Zh<el>xh;G>wu(N)Vd I b=Z N,a+1+Y5(ek));el u{a,b,0,N,Vl,Vr}F h=a;h<b;++h Jy=U[h];wu[v]=xh Z3;u.uh=L u.uh,Vb-(h-a));u.mu=Z u.mu,X1-(h-a));}xh.Zk u);a=b;}Vk n=xh Z3;qo=Z qo,n);Vk tt=1<<(qo-1),xx=2*qo,jl=tt*xx;Xr q4=-1e100;G>dw(n*qo,0)F Xd=0;Xd<n;++Xd)Ka<qo&&Xd+t<n;++t){P el&u=xh[Xd+t]F h=u.Jx;h<u.U0;++h)J p:zx[U[h]]I np=wu
[p]X np>=Xd&&np!=Xd+t)dw[Xd*qo+t]|=1<<(np-Xd);}}Xr z7=Wk;J1>bc(n*(4*qo+1))F a=0;a<n;++a)J b=J0,a-2*qo);b<Z n,a+2*qo+1);++b I x=U[xh[a].U0-1],y=U[xh[b].Jx];bc[a*(4*qo+1)+2*qo+b-a]=z7*sv(x,y)Vq(x,y);}J1>dp(jl,q4),qm(jl);Zh<Zn Xu>Wr((n+1)*jl);G>qk(tt),yx(1<<qo)F m=1;m<tt;++m)qk[m]=qk[m>>1]+(m&K4 m=1;m<(1<<qo);++m)yx[m]=(m&1)?1+yx[m>>1]:0;dp[qo-1]Qn kj=0;kj<n;++kj T(kj&7)Qq&&Hc)Q;fill(qm.Z0,qm.Ut,q4)F m=0;m<tt;++m I Xd=kj-qk[m]X Xd<0||Xd>=n Xa j3=m<<Qu(n-Xd<qo&&(j3>>(n-Xd))Xa qy=xh[Xd].Jx;ll y2=L0+Z5[qy]F kk=j3;kk;kk&=kk-1){P E&u=xh[Xd+Vn(kk)];qy+=u.U0-u.Jx;y2+=u.xy V3 j8=((1<<Z qo,n-Xd))-1)&~j3 Zi;j8;j8&=j8-1 I t=Vn(j8),b=Xd+t X(dw[Xd*qo+t]&~j3)||qy<xh[b].uh||qy>xh[b].mu Xa wy=j3|(1<<t),kh=yx[wy],v3=(wy>>(kh+1))*xx+qo+t-kh;Y qg=q4;S kg Qn z=0;z<xx;++z Ug vw=dp[m*xx+z]X vw==q4)W Yo=Xd+z-qo;if(a>=0)vw+=bc[a*(4*qo+1)+2*qo+b-a]X vw>qg){qg=vw;kg=m*xx+z;}Xf qg==q4)W qg-=kv*Y(y2*xh[b].qf)/B;if(qg>qm[v3]){qm[v3]=qg;Wr[(kj+1)*jl+v3]=kg;}}}dp.V2(qm)V3 z=max_element(dp.Z0,dp.Z0+xx)-dp.Z0 X dp[z]==q4)Q;G>p(N)R U0=N;J kj=n;kj>0;--kj I Xd=kj-qk[z/xx],np=Xd+z%xx-qo;P E&u=xh[np];U0-=u.U0-u.Jx Q5(W8+u.Jx,W8+u.U0,p.Z0+U0);z=Wr[kj*jl+z];}x0(s,p);Jj wz(Zw T N>18||Vp<=B)Q;Vk Jv=1<<N;Zh<ll>y2(Jv,L0),qg(Jv,B+1);Zh<Zn char>z4(Jv);G>yw(N,0)Qc)J p:zx[v])yw[v]|=1<<p;qg[0]Qn zv=0;zv<Jv;++zv T zv)y2[zv]=y2[zv&(zv-1)]+hh[Vn(zv)]X qg[zv]>B Xa qy=Kz(zv)F ze=(Jv-1)^zv;ze;ze&=ze-1 Jy=Vn(ze)X(yw[v]&~zv)||qy<Vb||qy>X1)W ll qr=qg[zv]+y2[zv]*Ul+U3*ty[v]R v3=zv|(1<<v)X qr<qg[v3]){qg[v3]=qr;z4[v3]=v;}}Xf qg.Wr()<=B){G>p(N)R zv=Jv-1;Yr=Wd;k>=0;--k){Qb=z4[zv];zv^=1<<Qb;}s.jc(p);Vh}}CW Wn w0(Zw,Q4){G>x3(N),yw(N)Qc)Uz)yw[v]|=1<<u;Zn em=0;O yy=Zl E ez=[&](E&&self,Qt,S zv,ll y2,ll qr,Y g,Y e)->Zx{if((++em&4095)Qq&&Hc)yy=Yv if(yy||qr>B)Q;if(k==N Ug f=w3(g)-Y(qr)/B-0.002*e;if(f>xt){s.jc(x3);Vh}Q;}Vu Ux!(zv&(1<<v))&&X1<k)Q;Vu T(zv&(1<<v))||(yw[v]&~zv)||Vb>k Xa zd=k?x3[k-1]:-1;x3[k]=v;self(self,k+1,zv|(1<<v),y2+U3,qr+Ul*y2+ty[v]*U3,g+sv(Hd,e+rv(Hd);}};ez(ez,0,0,L0,0,0,0)W2!yy;Jj uq(Zw,Q4 T N<=10||Hc)Q;Zh<G>>hk(N+1);Zh<ll>tu(N+1,L0)R en=0;Ye<=Qd){Vu T X1<k)tu[k]+=U3;Xi Vb<k&&X1>=k)hk[k].W0;}en=L en,V0 hk[k]Z3)X en>20)Q;}Zh<G>>ui(N+1,G>(N,-1));Ye<=Qd)J Qf<V0 hk[k]Z3;++b)ui[k][hk[k][b]]=b;E w1=[&]Qr z7,Y qf)->G>{Zs St{Zj zv;Xc zd;Y vw;S z4;};Zh<Zh<pair<Xc,Xc>>>vy(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,Ju,-1});Y7 dx=1<<20,mv=24000;Zh<Zp>dy(dx,W5);G>eo(dx,-1),pc;pc.reserve(16384);Ye<Qd T(k&7)Qq&&Hc)Q{}R vz=0,j9=-1;G>elig;Vu)if(Vb<=k&&X1>=k){elig.W0 X X1==k T ui[k][v]>=0)vz|=1<<ui[k][v];Yl j9=v;}}S szK=V0 hk[k]Z3,tv[22]F Qf<szK;++b)tv[b]=ui[Ub[hk[k][b]];Zs EI{S v,ob,nb;Zj n9;};Zh<EI>einf;Wc:elig){O blk=Zl Zj n9=0;Uz T Ud<k Xa bu=ui[k][u]X bu>=0)n9|=1u<<bu;Yl{blk=Yv Yx}Xf!blk)einf.Zk{v,ui[k][v],ui[Ub[v],n9});}E&curL=lay[k&1]Qs&vd=lay[!(k&1)];vd.clear()F qy:pc){dy[qy]=W5;eo[qy]=-1;}pc.clear()F si=0;si<V0 curL Z3;++si){P St&st=curL[si];Zj cz=Wz vz&~st.zv;S c2=Kz(cz)+(j9>=0?1:0)X c2>1)W ll y2=tu[k];Zj mm=st.zv,proj=0;Yt mm I b=Vn(mm);mm&=mm-1;y2+=hh[hk[k][b]]R nb=tv[b]X nb>=0)proj|=1u<<nb;}for(P E&ei:einf Jy=ei.v;if(ei.ob>=0&&((st.zv>>ei.ob)&1u)Um c2==1 T j9>=0 T v!=j9)W}Xi ei.ob<0||!((cz>>ei.ob)&1u))W Xf(ei.n9&~st.zv)!=0)W Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)V lk=st.zd>=0?(z7*sv(st.Hd Vq(st.Hd):Ju;Y nv=st.vw+lk-qf*Y(y2*Ul+U3*ty[v])*q5;Zp z2=((Zp)nm<<10)|(Zp)(v+1)R h=U1 z2*Jo)>>(64-20));Yt dy[h]!=W5&&dy[
h]!=z2)h=(h+1)&(dx-1)X dy[h]==W5){dy[h]=z2;eo[h]=V0 vd Z3;pc.Zk h);vd.Zk{nm,(Xc)v,nv,si})U9{S ix=eo[h]X nv>vd[ix].vw){vd[ix].vw=nv;vd[ix].z4=si;}}}Xf vd.Y9)Q{}X vd Z3>mv){Ue(vd.Z0,vd.Z0+mv,vd.Ut,[](P St&a,P St&b Kk a.vw>b.vw;});vd.V1(mv);}vy[Ub.reserve(vd Z3)Zi E&v:vd)vy[Ub.emplace_back(v.zd,v.z4);}E&fin=lay[N&1]X fin.Y9)Q{}R bi Qn i=1;i<V0 fin Z3;++i)if(fin[i].vw>fin[bi].vw)bi=i;G>ord(N)R ci=bi;Yr=N;k>=1;--k){ord[k-1]=vy[k][ci].Vf;ci=vy[k][ci].Xb;K0 ord;}V qf=Vj;J it=0;it<5&&Zq<qi;++it Ug z7=Vj/L Vj,vf+(U4?s.hg:xs.hg))Qs p=w1(z7,qf)X p.Y9)Yx ll c=zy(p)V dz=xt;x0(s,p)X c>B)qf=Z 1e6,qf*2.5+0.5);Xi qf>Vj)qf=L Vj,0.5*(Vj+qf));Xi it>=1&&fabs(xt-dz)<V7)Yx}}S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xr TL=atof(envs("ROUTE_TL","4.75"));RNG qv(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);d9();N Wv;L0=zs();B=zs();Qv.V1(N);hh.V1(N);jm.V1(N);ty.V1(N);vf=0;Xn){Qv[i]=t9();hh[i]=zs();jm[i]=zs();ty[i]=zs();vf+=Qv[i];pd+=jm[i]*L0+hh[i]*ty[i];}SR.assign(Zt)N*N,0)Jn[i]=Z ur(),100000u)Jn[i]|=Z ur(),1000u)<<17;S hl Wv;xq.Uh,{});zx.Uh,{})F e=0;e<hl;e++Vo Wv-1,v Wv-1;xq[u].W0;zx[v].Zk u);}lo.V1(N);hi.V1(N);Xn){lo[i]Wv-1;hi[i]Wv-1;}h3=vf+100.0*(Wd);q5=Vj/Qr)B;vg();Xn)fa[i]={S(hh Qo,Jf}V tw=0;Yz<N;a++Ug m Qn Qf<N;b++)m=L m,sv(Uv);tw+=m;}pn=L Vj,vf+0.7*tw);e2=.15;md();ko(Vj/pn);xf();Kq>kd;G>ep=kl([](S,Un zp(v);}Q2 ep.Y9||!q3(ep)){X9 none(N,0);ep.clear();nd(none,0,&ep);}He"edf",ep}Q2 N>1)He"sidney",x9(y5(Z TL*0.14,Zq+0.55)))}Q2 N>1)He"nn",kl([](S zd,Un zd<0?1e-9*zp(v):ff(Hd;})})V jb=J2(N>1&&N<=600)He"cc",x9(ps(jb))}Q2 N>10)w8(kd,qv,TL*0.13);qd k2;O er=Zl Y u8=-Z9;ll xa=numeric_limits<ll>::L)Zi E&[name,p]:kd T!q3(p))W ll c=zy(p)V f=w5(p);O es=!er||(c<=B&&(xa>B||f>u8))||(c>B&&xa>B&&c<xa)X es){k2.jc(p);er=Yv u8=f;xa=c;}Xf!er T!q3(ep))Q 1;k2.jc(ep);}ql(k2);O exact=N<=10&&w0(k2,TL*0.8)X N>=2&&!exact){wz(k2);uq(k2,Z TL*0.25,Zq+0.45)Q2 k2.qr>B){j2(k2,qv,7,1,1e10,TL*0.2)F k4=0;k4<8&&k2.qr>B&&Zq<TL*0.18;++k4)ww(k2,qv,0,N,1e6)F tx=0;k2.qr>B&&Zq<TL*0.96;++tx){qd zw=k2;if(tx%3==1){P E&p=kd[Y5(kd Z3)].Xb;if(q3(p))zw.jc(p);}wh(zw,qv,Z TL*0.96,Zq+TL*0.065)Q2 zw.qr<k2.qr)k2=Q6(zw)X k2.qr>B)j2(k2,qv,7,1+Y5(5),1e10,TL*0.96);}}ql(k2);{S uj=0;Vx)uj+=hi[i]-lo[i];xe.jr=uj>.26*N*N&&hl<2*N;Y ub=N>=150&&uj>.22*N*N&&hl<3*N?.91:.82;g9(k2,qv,TL*(N<50?.962:ub),.7);k2=U4?k2:xs;if(N>=50&&!U4 Ug tm=Zq X Hb)wo.tj(k2,Z TL*.945,tm+TL*0.05));up()V preBF=xt;M Band w;w.tp(k2,qv,TL*.98)X Hb&&xt>preBF+V7&&Zq<TL*.990){k2=xs;wo.tj(k2,Z TL*.992,Zq+TL*0.015),J0,Hb-960));}}}qd s=U4?k2:xs;ds(s,TL*0.994)X!U4&&Zq<TL){s=xs;ds(s,TL);}}Uw&uk=(!U4&&q3(xs.p)&&zy(xs.p)<=B)?xs.p:k2.p;string buf Us){buf+=to_string(uk[x2?Wd-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)W2 0;}
