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
#define G bool
#define Zy void
#define Zz u=0;u<N;u++)
#define Z0 begin()
#define Z1 i=0;i
#define Z2 v=0;v<N;
#define Z3 .size()
#define Z4 inline
#define Z5 s.PO
#define I ){S
#define H Q Zl
#define O Zh<S
#define Z9 numeric_limits<Y>::infinity()
#define Ya Q true;
#define Yb P Zw,P qx&m
#define Yc Zw,P qx&m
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
#define Yp s.qz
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
#define Y0 M Zy
#define Y1 M Z4
#define Y2 Yt IN[IP]>='0'&&IN[IP]<='9'
#define L max(
#define Y4 U[k]
#define Y5 qw.qh
#define Y6 Y qf,Y qa
#define Y7 constexpr S
#define Y8 __builtin_ctzll
#define Y9 empty()
#define C ;}if(
#define Xb )W S
#define Xc second
#define Xd }if(
#define Xe int16_t
#define Xf front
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
#define X2 RNG&qw
#define X3 .000002
#define X4 qw.qm()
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
#define V8 Y1 G
#define V9 qf,qa
#define Ua )P{Q
#define Ub Yr=a;k<b;k++
#define Uc k+1]
#define Ud memcpy(
#define Ue hi[u]
#define Uf nth_element
#define Ug >>32)
#define Uh ){Y
#define Ui assign(N
#define Uj Xt+1
#define Uk qc::qs
#define Ul jo[v]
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
#define Uw P O>
#define Ux )if(
#define Uy r.qm()
#define Uz J u:zx[v]
#define U0 end
#define U1 S((
#define U2 lo[u]
#define U3 hh[v]
#define U4 xs.p.Y9
#define U5 jh(s,m,1
#define U6 Yj<x.n;i++
#define U7 U[g-1],v=U[g]R
#define U8 ++I
#define U9 ;}Yl
#define Wa u,v)
#define Wb qw.d8()
#define Wc J v
#define Wd N-1
#define We 0;Y
#define Wf )H S
#define Wg Yf){Q
#define Wh a<0||b
#define Wi s,qw,m
#define Wj s.zt(D,Xt);
#define Wk Vj/L Vj,vg+s.hg)
#define Wl x=U[p1],y=U[p2
#define Wm M O
#define Wn M G
#define Wo J Zz
#define Wp Ve*Xk
#define Wq P Zj hl=0x1FFFFu;m.ul=U1 n1&hl
#define Wr back
#define Ws m.ul
#define Wt m.um
#define Wu Yp[u]
#define Wv =V0 zs()
#define Ww Xm)if(y2[v]
#define Wx y==x||y==x+1)H
#define Wy V9,q9-1)){vu.te
#define Wz (Zj)
#define W0 Zk v)
#define W1 ){E
#define W2 ;Q
#define W3 K K
#define W4 >>16
#define W5 ~0ULL
#define W6 template<class
#define W7 ;}Zy
#define W8 U.Z0
#define W9 q8&&qe
#define Qa ju.za
#define Qb p[k]
#define Qc F Z2++v
#define Qd N;++k
#define Qe pair<S,S
#define Qf b=0;b
#define Qg xl[1].vd
#define Qh I p1=D,p2=Xt
#define Qi I Yy=m.j,d=Uj
#define Qj Yp[yb[X7(x4)]]
#define Qk Y)Gi*0.001;hb=(Y)Ei*0.001
#define Ql ;Wt=U1 n1 Xz+(n2 Xz+(n3 Xz
#define Qm Wt+=U1 t Xz+(z Xz)-U1 l Xz
#define Qn =0;J
#define Qo [i])
#define Qp L 0.,ym.z2-wt)-vo-1.e-12
#define Qq ==0
#define Qr (Y
#define Qs ;E
#define Qt S k
#define Qu 1;if
#define Qw X6-1]
#define Qx ]X v<0)H
#define Qy X!w.za)Vh Ya
#define Qz Yd,RNG&r,qx&m
#define Q0 v=0;Y2)v=v*10
#define Q1 Zi Zv Z1<q Z3;i++)for(E
#define Q2 )X
#define Q3 Y1 Y
#define Q4 Y qi
#define Q5 ;copy
#define Q6 std::move
#define Q7 i+1
#define Q8 qb[Xs
#define Q9 p+x,Yw*y)
#define Ja ;Zj e=qb[x][y
#define Jb -U1 o1 Xz+(o2 Xz+(o3 Xz
#define Jc Uu-D,y=Uj-Uu,t K X x
#define Jd qx m X!j6(Wi)Vs d=jh(s
#define Je X t>qi)Yx Y q1=(t-zb)
#define Jf S(jo Qo,Xe(lo Qo,Xe(hi Qo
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
#define Jq w.zj(m)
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
#define J8 jo[u]
#define J9 1]:N
#define Ka J t=0;t
#define Kb xl[0].vd
#define Kc w[Zt)a*n
#define Kd wh+(b-a)
#define Ke X3*v.e+v.ny
#define Kf w=0;w<hf;w++
#define Kg u=0;u<N;++u
#define Kh t,Yw*x)U9{Ud t,Q9;Uq
#define Ki 56&15)<ya&&na)u=js[(
#define Kj ;Wj s.Va;Vi w.ji(s,m
#define Kk ){Q
#define Kl Z 1.,
#define Km ;k++)
#define Kn &&X8>=4
#define Ko [t-1]
#define Kp (zh&8191)Qq
#define Kq Zh<pair<string,O>>
#define Kr v7[x]+vj[y]
#define Ks ++k5){Vx Uh qg=-1e6
#define Kt eu.ku&128)&&vx())Ya
#define Ku e?(ku&256?2:Z 6,v2
#define Kv U1 o1&hl)+(o2&hl)+(o3
#define Kw {Ud t,p,Yw*x);Uq,Q9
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
#define K7 Vv+D,x=Jc<y)Kw;Ud p
#define K8 ]+qb
#define K9 i,j
#define Ha w.qt
#define Hb wp.n
#define Hc Zq>=qi
#define Hd ze,v)
#define He kd.Zk{
#define Hf array<ll,3
#define Hg w.zq(s
#define Hh (k<64?a:b)
#define Hi *q5,-0.5*zn,2.0*zn
#define Hj Wg(Wh<0)?Ju:Qr)(Jr
#define Hk i=Wd;i>=0;i--Vo=y4
#define Hl Vp+Vt,s.Gi+Ws,s.Ei
#define Hm T!(k&3)&&Zq>kp)Yx
#define Hn g[q[i]]Ux e.t7>V7&&
#define Ho [i]-v7[j]:qy[Uo-vj
#define Hp ;Zj l=sr(x,v),h=sr
#define Hq ,z=sr(y,v)Ky(h Xz)
#define Hr ((v>=B0)-(u>=B0)))
#define Hs k8(B0-1,B0);vv(a-1
#define Ht s);xf();fp(qe);z3(
Zs RNG{Zp s;explicit RNG(Zp x):s(x?x:88172645463325252ULL){}Zp qm(){s^=s<<13;s^=s>>7;s^=s<<17;Q s;}Y d8(Kk(qm()>>11)*(Vj/9007199254740992.0)V3 qh(S n Kk V0(((qm()Ug*(Zp)Wz n)Ug;}};M P char*envs(P char*k,P char*d){P char*v=getenv(k)W2 v?v:d;}M X9 IN;M Zv IP=0;Y0 d9(){IN.V1(1<<22);Zv xm=0 Zi;;T xm==IN Z3)IN.V1(IN Z3*2);Zv r=fread(IN.data()+xm,1,IN Z3-xm,stdin)X r==0)Yx xm+=r;}IN.V1(xm);IN.Zk 0);}Y0 w3(){Yt Xh&&(Xh==' '||Xh=='\n'||Xh=='\r'||Xh=='\t'||Xh=='\v'||Xh=='\f'))IP++;}M ll zs(){w3();ll Q0+Vg;Q v;}M Zj ur(){w3();Zj Q0+Wz Vg;v*=1000;if(Xh=='.'){IP++;Zj zn=100;Y2){v+=zn*Wz Vg;zn/=10;}K0 v;}Xq t9(){w3()V Q0+Vg X Xh=='.'){IP++V f=0.1;Y2){v+=Vg*f;f*=0.1;}K0 v;}Xj N;M ll L0,B;M J1>Qv;M Zh<ll>hh,jo,ty;M Zh<Zj>SR;M Zh<O>>xq,zx;Wm>lo,hi;Xq vg,h3;Y1 Zj sr Wg(Wh<0)?0u:Jr;}Q3 sv Hj&0x1FFFFu)*0.001;}Q3 rv Hj Xz*0.001;}Q3 w4(Y hg Kk h3==0?Ju:log(L vg+hg,V7));}Xq q5=Vj;Q3 us(Y hg,Y qn,Y dG T h3==0)Q Ju;if(qn>Vj||vg+hg+dG<Vj)Q w4(hg+dG)-w4(hg)V x=dG*qn;if(x>=0.05||x<=-0.05)Q w4(hg+dG)-w4(hg)W2 x*(Vj-x*(0.5-x*(Vj/3.0-x*0.25)));}Q3 w5(Y z Uh zc=z>-20.0?z:-20.0;zc=zc<Ju?zc:Ju;int32_t kk=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Ud&r,&kk,Jh r)V v=z>-20.0?Qr)r:Ju;Q z>=Ju?Vj:v;}Wn x2;M ll pd;M ll zy(Uw&p){ll y3=0,c=pd;J a:p){c+=jo[a]*y3;y3+=hh[a];K0 c;}Y0 mw(Uw&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N Km{Zj v=SR[Zt)Qb*N+p[Uc];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y0 c3(Uw&p,Y&hg,Y&hb){ll Gi,Ei;mw(p,Gi,Ei);hg=(Qk;}Xq w6(Uw&p Uh hg,hb;c3(p,hg,hb)W2 w4(hg)-Qr)zy(p)/Qr)B-0.002*hb;}Wn q3(Uw&p T(S)p Z3!=N)H O>qz(N,-1)Us T Qb<0||Qb>=N||qz[Qb]!=-1)H qz[Qb]=k;}Wo{if(qz[u]<U2||qz[u]>Ue)H J Ur Ux qz[u]>=qz[v])H}Ya}Zs Data{S o,p;Xe e,l;};M Data fa K;Wm>y4;Xj pe=0;M Zh<Zp>pf,v6;V8 fb Wg(pf[Zt)a*pe+(b>>6)]>>(b&63))&1ULL;}V8 fc Yf){P Zp*da=&v6[Zt)a*pe],*ab=&pf[Zt)b*pe]F w=0;w<pe;++w)if(da[w]&ab[w])Ya H}V8 pg Wg a!=b&&!fb(Uv&&L lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!fc(Uv;Jj vh(){O>ph(N,0)F Zz J Ur)ph[v]++;y4.clear();O>st;Wo if(!ph[u])st.Zk u);Yt!st.Y9 Vo=st.Wr();st.pop_back();y4.Zk u)F Ur Ux--ph[v]Qq)st.W0 V3 hf=(N+63)/64;pe=hf;Zh<Zp>fd(Zt)N*hf,0),ey(Zt)N*hf,0)F Hk[i]F Ur){fd[Zt)u*hf+v/64]|=Up(v%64)F Kf)fd[Zt)u*hf+w]|=fd[Zt)v*hf+w];}}Xn Jy=y4[i]F u:zx[v]){ey[Zt)v*hf+u/64]|=Up(u%64)F Kf)ey[Zt)v*hf+w]|=ey[Zt)u*hf+w];}}pf=ey;v6=fd;E my=[&](P Zh<Zp>&bs,K1){O>uk;J Kf){Zp x=bs[Zt)u*hf+w];Yt x I b=Y8(x);uk.Zk w*64+b);x&=x-1;}K0 uk;}F round=0;round<4;round++){G kx=Zl J Hk[i];O>d=my(fd,u)X d.Y9)W O>hs;Wc:d)hs.Zk X1);sort(hs.Z0,hs.Ut)R qg=Ue Zi Zv k=0;k<hs Z3 Km qg=Z qg,hs[k]-V0(k+1)Q2 qg<Ue){Ue=qg;kx=Yv}}Xn Jy=y4[i];O>a=my(ey,v)X a.Y9)W O>ls;J u:a)ls.Zk U2);sort(ls.rbegin(),ls.rend())R qg=Vb Zi Zv k=0;k<ls Z3 Km qg=L qg,ls[k]+V0(k+1)Q2 qg>Vb){Vb=qg;kx=Yv}Xd!kx)Yx}}Wn nd(P X9&pj,S zb,O>*uk=nullptr){O>ph(N,0)F Zz if(!pj[u])J Ur)ph[v]++;Zh<O>>w7(N+1);priority_queue<Qe>,Zh<Qe>>,greater<Qe>>>y5;E mz=Yg v,Qt T Vb<=k)y5.push({X1,v});Yl w7[Vb].W0;}F Zz if(!pj[u]&&ph[u]Qq)mz(u,zb)F k=zb;k<N Km{Wc:w7[k])y5.push({X1,v});w7[k].clear(Q2 y5.Y9)H E[h,v]=y5.top();y5.pop(Q2 h<k)H if(uk)uk->W0 F w:xq[v]Ux--ph[w]Qq)mz(w,k+1);}Ya}W6 fe,class c4>Wm>ky(fe pk,c4 c5){O>pl(N),et(N),x3;X9 pj(N)Qc){pl[v]=zx[v]Z3;++et[X1];}Ye<Qd I qk=0,ca=k Zi;ca<N;++ca){qk+=et[ca]X qk>=ca-k+1)Yx}S qg=-1,ze=k?x3.Wr():-1;Y qv=-Z9 Qc T pj[v]||pl[v]||Vb>k||X1>ca||X1<k Vs x=pk(Hd X x>qv){qg=v;qv=x;}Xd qg<0)Q{};x3.Zk qg);pj[qg]=1;--et[hi[qg]]F v:xq[qg])--pl[v];c5
(qg);K0 x3;}Wm>kl(P function<Y(S,S)>&pk Kk ky(pk,[]V0{});}Wm>ja(Uw&ne){O>jp(N)Us)jp[ne[k]]=k;Q kl(Yg,Un-Qr)jp[v];});}Xq pn=Vj;Q3 ff Wg sv(Uv-0.002*pn*rv(Uv;}Xq zp(Un U3==0?1e18:Qr)Ul/Qr)U3;}Zs cb{Zs hb{S to;Y t7;S u9;};Zh<Zh<hb>>g;O>d3,it;explicit cb(S n):g(n),d3(n),it(n){}Zy kz Yf,Y c){g[a].Zk{b,c,V0 g[b]Z3});g[b].Zk{a,0,V0 g[a]Z3-1});}G bfs(S s,S t){fill(d3.Z0,d3.Ut,-1);d3[s]=0;O>q{s}Q1&e:Hn d3[K2]<0){d3[K2]=d3[q[i]]+1;q.Zk K2);K0 d3[t]>=0;}Y ez(S v,S t,Y f T v==t)Q f;J&i=it[v];i<V0 g[v]Z3;i++){hb&e=g[v][i]X e.t7>V7&&d3[K2]==d3[v]+1 Uh d=ez(K2,t,Z f,e.t7)Q2 d>V7){e.t7-=d;g[K2][e.u9].t7+=d;Q d;}}K0 0;}Y v0(S s,S t Uh f=0;Yt bfs(s,t)){fill(it.Z0,it.Ut,0);Yt Y d=ez(s,t,1e300))f+=d;K0 f;}X9 w8(S s){X9 pr(g Z3,0);O>q{s};pr[s]=1 Q1&e:Hn!pr[K2]){pr[K2]=1;q.Zk K2);K0 pr;}};Wm>vs(P X9&m0){O>zf(N,0)F Z2 v++Ux m0[v])Uz Ux m0[u])zf[v]++;priority_queue<pair<Y,S>>pq;Xm)if(m0[v]&&!zf[v])pq.push({zp(v),-v});O>uk;Yt!pq.Y9 Jy=-pq.top().Xc;pq.pop();uk.W0 F w:xq[v]Ux m0[w]&&--zf[w]Qq)pq.push({zp(w),-w});K0 uk;}CW Wm>y6(Q4){X9 y2(N,1)R k2=N;O>uk;Yt k2>0&&Zq<qi){O>m1;Ww){G ok=Yv Uz Ux y2[u]){ok=Zl Yx}if(ok)m1.W0 V3 y7=-1;Wc:m1)if(U3==0){y7=v;Yx}if(y7>=0){uk.Zk y7);y2[y7]=0;k2--;W}S m2=m1[0]F v:m1)if(zp(v)>zp(m2))m2=v;X9 A(N,0);A[m2]=1;Y vi=zp(m2),zn=1;Ww)zn+=Ul+vi*U3 F e0=0;e0<40;e0 U8 s=N,t=N+1;cb d(N+2)V qz=0;Ww Uh w=Ul-vi*U3 X w>0){d.kz(s,v,w);qz+=w;}Xi w<0)d.kz(v,t,-w)F u:zx[v]Ux y2[u])d.kz(v,u,1e300);}Y f=d.v0(s,t)X qz-f<=1e-9*zn)Yx X9 zg=d.w8(s),hk(N,0)V sp=0,so=K3 c6=0;Ww&&zg[v]){hk[v]=1;sp+=Ul;so+=U3;c6++C!c6||so<=0)Yx Y nl=sp/so;if(nl<=vi*(1+V7))Yx vi=nl;A=hk;}O>part=vs(A)F v:part){uk.W0;y2[v]=0;k2--;}Xd k2>0)Wc:vs(y2))uk.W0 W2 uk;Jj w9(Kq>&kd,X2,Q4){Zh<ll>m3(N*N),m4(N)F Kg)Vu){ll ut=L 0LL,U3*J8-hh[u]*Ul);m3[u*N+v]=ut;m4[v]+=ut;}Xr c7[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Y qf:c7 T Zq>qi)Yx E jb=m4;E qv=Yg ze,Un ff(Hd/pn-qf*Y(jb[v])/B+0.04*Wb/N;}Qs c8=Yg u){Vu)jb[v]-=m3[u*N+v];}Qs x3=ky(qv,c8)X q3(x3))He"joint",Q6(x3)});}}Wm>ma(P J1>&w,S n,Y sign){Xr INF=Z9;J1>u(n+1,0),v(n+1,0),mb(n+1);O>p(n+1,0),tz(n+1,0);X9 fg(n+K4 i=1;i<=n;i++){p[0]=i;S j0=0;fill(mb.Z0,mb.Ut,INF);fill(fg.Z0,fg.Ut,0);do{fg[j0]=1;S i0=p[j0],j1=We zq=INF;Xr*ke=&w[Zt)(i0-1)*n]F j=1;j<=n;j++Ux!fg[j]Uh k3=sign*ke[j-1]-u[i0]-v[j]X k3<mb[j]){mb[j]=k3;tz[j]=j0 C mb[j]<zq){zq=mb[j];j1=j;}}Yu<=n;j++Ux fg[j]){u[p[j]]+=zq;v[j]-=zq U9 mb[j]-=zq;j0=j1;}Yt p[j0]!=0);do{S j1=tz[j0];p[j0]=p[j1];j0=j1;}Yt j0);K0 p;}CW Wm>ps(Y&jc I n=N+1;Xr c9=-1e7;J1>w(Zt)n*n,c9)Vd a++)J Qf<N;b++T!pg(Uv)W Kc+b]=ff(Uv;}Xm T Vb==0)w[Zt)N*n+v]=J2(X1==Wd)w[Zt)v*n+N]=0;}E p=ma(w,n,-1);O>fh(n)F j=1;j<=n;j++)fh[p[j]-1]=j-1;jc=0;Yz<n;a++)jc+=Kc+fh[a]];O>ga(n,-1)Qs cc=[&](){fill(ga.Z0,ga.Ut,-1)R c Qn s=0;s<n;s++Ux ga[s]<0 I x=s;Yt ga[x]<0){ga[x]=c;x=fh[x];}c++;K0 c;}R e1=cc();Yt e1>1 Uh qg=-Z9 R ba=-1,bb=-1;Yz<n;a++Uh wa=Kc+fh[a]]F b=a+1;b<n;b++Ux ga[a]!=ga[b]Uh g=Kc+fh[b]]+w[Zt)b*n+fh[a]]-wa-w[Zt)b*n+fh[b]]X g>qg){qg=g;ba=a;bb=b;}}}V2(fh[ba],fh[bb]);e1=cc();}O>t0;J x=fh[N];x!=N;x=fh[x])t0.Zk x)W2 t0;}HX Zs qd{O>p,qz;Zh<ll>PO,PP;ll qr=0,Gi=0,Ei=We hg=0,hb=0,qn=Vj;Zy km(){hg=(Qk;qn=(vg+hg>=Vj)?(Vj/(vg+hg)):2.0 W7 jd(Uw&perm){p=perm;qz.Ui,0);PO.Ui+1,0);PP.Ui+1,0);zt(0,Wd);qr=zy(p);mw(p,Gi,Ei);km()W7 zt(Yo,S c){Yr=a;k<=c Km{qz[Qb]=k;PO[Uc=PO[k]+hh[Qb];PP[Uc=PP[k]+jo[Qb];}}Y h7(Ua w4(hg)-Qr)qr*q5-0.002*hb V3 at(Qt Ua(k<0||k>=N)?-1:Qb;}Jk qx{
S xr=0,a=0,b=0,c=0,ul=0,um=0,j=0;ll dC=0;};Y1 Zy je(Yd,qx&m I Yy=Xt;S pa=Xv(a-1),x1=K5],xb=U[K6],y1=U[b],yc=J3],nc=Xv(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wq)+(n2&hl)+(n3&hl))-Kv&hl))Ql)Jb);ll OA=Vl,PA=Vr,OB=Z5[c+1]Jp[b],PB=Yk[c+1]Jz[b];Vt=OB*PA-OA*PB;}V8 qp(Js=c-b+Qu(gb<=gc){Ub)J y:xq[Y4]I q=Yp[y]X q>=b&&q<=c)H}}Yl{Yr=b;k<=c Km J x:zx[Y4]I q=Yp[x]X q>=a&&q<b)H}}Ya}V8 un(Js=c-b+1;Ub)if(k+gc>hi[Y4])H Yr=b;k<=c;k++Ux k-gb<lo[Y4])H Q qp(Xx;}Y1 Zy mc(Yc I*p=K7+y,Kh+y,p,Yw*x);Ud p,t,Yw*y);}Wj}Y1 Zy uu(Yd,qx&m Qh;S Wl],a=Xv(p1-1),b=U[p1+1],c=U[p2-1],d=Xv(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wq)+(n2&hl)+(n3&hl)+(n4&hl))-Kv&hl)+(o4&hl))Ql+(n4 Xz)Jb+(o4 Xz);ll OM=Z5[p2]Jp[p1+1],PM=Yk[p2]Jz[p1+1];Vt=(hh[y]-hh[x])*PM+hh[y]*jo[x]+OM*jo[x]-hh[x]*jo[y]-OM*jo[y];}V8 jq(Yb Qh,Wl]F z:xq[x]I q=Yp[z]X q>p1&&q<=p2)H}J z:zx[y]I q=Yp[z]X q>=p1&&q<p2)H}Ya}V8 k4(Yb Qh,Wl]X hi[x]<p2||lo[y]>p1)H Q jq(Xx;}Y1 Zy t1(Yc){V2(U[D],U[Xt]);Wj}Y1 S y8(X2 T N<=1)Q 1;Zp r=X4;Zj hi32=Wz(r Ug,lo32=Wz r;S lim=(lo32<3435973837u)?Z Wd,12):(Wd)W2 1+V0(((Zp)hi32*Wz lim)Ug;}M Zh<O>>zd;Wm>uo,jr;Xq v7 K,vj K,qy W3,kf,md,pt;Xj q9;Xq cd W3,e2;M ll gd W3;Xj gf K,fi K;Y0 me(){Wo{S l=0,n=0;ll a K;Xm)if(u!=v T fb(Wa||X1<=U2)++l;Xi!fb(v,u)&&Vb<Ue)a[n++]=U3*J8-hh[u]*Ul;}sort(a,a+n);ll*p=gd[u];p[l]=0;Ye<n;++k)p[l+Uc=p[l+k]+a[k]R x=gf[u]=L l,U2),y=fi[u]=Z l+n,Ue);ll kn=*min_element(p+x,p+y+K4 k=x;k<=y Km Qb-=kn;}Wo Xm I l=L gf[u],gf[v]-1),r=Z fi[u],fi[v]-1)X l>r){cd[Xs=1e5;W}E f=Yg k Kk gd[u][k]+gd[v][Uc;};Yt l<r I m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yl r=m;}cd[Xs=q5*f(l);}}Y0 ko(Y t){kf=.72;md=.55;pt=.48;q9=4;J Kg)Vu)qy[Xs=pg(Wa?sv(Wa*t-Jl(Wa-e2*cd[Xs:-1e9;J k5=0;k5<q9;Ks,Xc=qg;Yu<N;++j Uh q=k5%2?qy[j]Ho[j]X q>qg)Xc=qg,qg=q;Xi q>Xc)Xc=q C qg<-10)qg=J2(Xc<-10)Xc=qg;Y&x=k5%2?vj[i]:v7[i];x=.55*x+.45*(md*Xc+(1-md)*qg);}}}Y0 k6(Yd){J k5=0;k5<2;Ks;Yu<N;++j T Yp[k5%2?i:j]==1+Yp[k5%2?j:i]Vs q=k5%2?qy[j]Ho[j];qg=L q,qg)C qg<-10 Vs&x=k5%2?vj[i]:v7[i];x=(x+qg)*.5;}}}Y0 xf(){zd.Ui,{})Vd++a W1&ke=zd[a]F Qf<N;++b)if(pg(Uv)ke.Zk b)R qk=Z 24,S(ke Z3));partial_sort(ke.Z0,ke.Z0+qk,ke.Ut,Yg x,S y Kk qy[a][x]-kf*vj[x]>qy[a][y]-kf*vj[y];});ke.V1(qk);}uo.assign(Zt)N*24,0);jr.Ui,0)Vd++a){jr[a]=V0 zd[a]Z3 Q5(zd[a].Z0,zd[a].Ut,uo.Z0+Zt)a*24);}}Zs y9{S qm K[16];Zn char wb K[16][16],xo K[16];Zy uv(){Xn)Yu<qk;j U8 n=0;Ye<qk;k++Ux qm[i][k]>=0&&qm[i][k]!=qm[Uo)wb[Uo[n++]=k;xo[Uo=n;}}S wc(S i,S j,Zn wd I n=xo[Uo;Q n?wb[Uo[(wd*n)>>8]:j V3 qk=0,jf=0;Zy gg(Yd){Vx)qm[X6]][jf]=Xv(Q7);jf=(jf+1)&15;qk=Z qk+1,16);uv();}};M y9 qj;Xj zl K,zo K;Xj we K,js K,na;Xj e3,ya;Xq e4,kg;Y0 vk(J4 T N<4)Q;Xq ev K,fj K;Yj+1<N;++i I a=X6],b=X6+1];ev[i]=sv(Uv*Xk Vq(Uv R fk=0;Yu<X8;j++)fk+=qj.qm[a][j]==b;we[a]=fk;ev[i]+=e4*(Ve+40*Xk)*fk/16.;fj[i]=ev[i];}na=0;we[U.Wr()]=0;Yu<N;j++Ux we[j]<e3)js[na++]=j;S e5=((Wd)*58)/100;Uf(fj,fj+e5,fj+(Wd))V thr=fj[e5]R zb=0;Vx T Q7==N||ev[i]<thr||i-zb+1>=16||!Y5(16)){Yr=zb;k<=i;++k){zl[Y4]=i-k+1;zo[Y4]=k-zb+1;}zb=Q7;}}}Xj yb K,x4=0;Xq m5 K;Y0 pw(Yd){M pair<Y,S>z2 K;S n=0;Ye+1<Qd I a=Y4,b=U[Uc V v=sv(Uv*Xk Vq(Uv;z2[n++]={v-L v,m5[a])-pt*vj[b],a};}x4=L 1,Z n,N/10));Uf(z2,z2+x4-1,z2+n);Yj<x4;++i)yb[i]=z2[i].Xc;}Wn j6(J4,qx&m,Zn qe=0){Zp r0=X4;Zj b0=Wz(r0 Ug,b1=Wz r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)I x=V0(((Zp)
b1*Wz N)Ug,y;{Vk xb=Yp[yb[((b1 W4)*Wz x4)W4]],msk=-V0((x4!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vk px=U[x];P Zj cs=Z qe?qe:24u,Wz jr[px]);Zp r1=X4 R yd=J2(qe Kn&&(r1 Ug<1073741824u Jy=qj.qm[px][Y5(X8)Qx y=Xw;}Xi!cs||Wz(r1 Ug<687194767u)y=V0(((Zp)Wz r1*Wz N)Ug;Yl{Zj k1=1u+Wz(((Zp)Wz r1*cs)Ug R m6=uo[Zt)px*24+Y5(V0 k1)];y=Yp[m6&0xFFFF];yd=m6 W4 C Wx Zp r2=X4 R glim=(qe||Wz(r2 Ug<2576980378u)?Z 6,N):N;S vf=1+V0(((Zp)Wz r2*Wz glim)Ug;P G lt=x<y;G sd=(r2&1ULL)!=J2(yd&&((r2>>40)&3ULL))sd=(yd==2)X qe&&((r2>>42)&7ULL)<3ULL I clen=sd?zl[U[y]]:zo[px];vf=clen V3 a1=sd?x+1:J0,x-vf+1),b1p=sd?y:x+1,c1=sd?Z Wd,y+vf-1):y-1;S b2=sd?Z x,y+vf):L y+1,x-vf+1);V4=0;D=lt?a1:y;Uu=lt?b1p:b2;Xt=lt?c1:x;je(Xx;Ya}if(N>=3&&b1<1073741824u I p1=Y5(N),d=1+y8(qw),p2=p1+d;if(p2>=N)H V4=1;D=p1;Xt=p2;Uu=-1;uu(Xx;Ya}Zj rl=Wz(X4 Ug R xm=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)xm=4+Y5(5)R d=y8(qw),i=Y5(N);P G fw=(X4&1ULL)!=0;V4=0;D=fw?i:i-d;Uu=fw?i+xm:i;Xt=fw?i+xm+d-1:i+xm-Qu(D<0||Uu<=D||Xt<Uu||Xt>=N)H je(Xx;Ya}V8 four(J4,qx&m,S qo,S wf){Zp r=X4 R x=Y5(N),y X(r&7)<2&&x4)x=Yp[yb[Y5(x4)]]R u=U[x]X(r&24)&&jr[u])y=Yp[uo[24*u+Y5(1+Y5(Z 12,jr[u])))]Xl];Xi(r&32)Kn Jy=Vy[Y5(X8)Qx y=Xw U9 y=Y5(N)X Wx Yo=Z x+1,y),c=L x+1,y)R p=1+Y5(qo),q=1+Y5(qo)X(r&192)Qq)p=zl[U[y]],q=zo[u]X((r>>12)&15)<(Zn)wf)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U9 b=a+p,d=c+q;if(Wh>=c||d>N)Kx;m.j=c;E ce=Vw I x=Xv(i-1),y=Xv(j-1),v=Xv(i),w=Xv(j)Hp(y,w),t=sr(x,w)Hq;};ce(a,c);ce(b,d);Vt=(Z5[d]Jp[b])*(Yk[c]Jz[a])-(Yk[d]Jz[b])*(Z5[c]Jp[a]);Ya}V8 wg(Yb Qi;Ub)Wc:xq[Y4]Ux Xw>=b&&Xw<d)H Yr=c;k<d Km Wc:zx[Y4]Ux Xw>=b&&Xw<c)H Ya}V8 fl(Yb Qi;Ub)if(k+d-b>hi[Y4])H Yr=c;k<d;k++Ux k+a-c<lo[Y4]Wf v1=d-c-(b-a)X v1)Yr=b;k<c;k++Ux k+v1<lo[Y4]||k+v1>hi[Y4])H Q wg(Xx;}Y0 t2(Yc Qi;S wh K;E p=Vv Q5(p+a,p+b,wh)Q5(p+c,p+d,Kd);Uq+a+(d-c),p+b,(c-b)*Yw)Q5(wh,Kd,p+d-(b-a))Q5(Kd,Kd+(d-c),p+a);s.zt(a,d-1);}V8 jg(Yb Kk V4==2?fl(Xx:V4==0?un(Xx:k4(Xx;}Y1 Zy xd(Yc T V4==2)t2(Xx;Xi V4==0)mc(Xx;Yl t1(Xx;s.Va;Vi}Q3 jh(Yb,S uw,Y qf=Vj T uw==0)Q-Qr)Vt*q5;Xr v=us(s.hg,Xk,Qr)Ws*0.001)-qf*Qr)Vt*q5-Qr)Wt*2e-6;Q(Vp+Vt>B&&Vt>0)?-Z9:v;}Xq pz(J4,S uw Uh mf=K3 c6 Qn it=0;it<4000&&c6<600;it++){Jd,m,uw)X d<0&&isfinite(d)){mf+=-d;c6++;}K0 c6?(mf/c6)/0.9:1e-6;}M qd xs;Xq xt=-Z9;Y0 ql(Yd T Vp>B)Q;Y f=s.h7(Q2 f>xt){xt=f;xs=s;}}Y0 wi(Zw,X2,Q4){qd p3=s;Y T0=pz(s,qw,0),h5=T0,zr=Vj/h5,zb=Zq Zi long it=0;Vp>B;it++T(it&255)Qq Uh t=Zq Je/L 1e-9,qi-zb);h5=T0*pow(1e-4,q1);zr=Vj/h5;}Jd,m,0)X d<0&&Wb>=w5(d*zr)Um!jg(Xx)W xd(Xx X Vp<p3.qr)p3=s;}s=Q6(p3);}Zs qc{M Y7 q0=1000000;G zu=Zl S za=0,qt K={},hj K,zi K;alignas(32)Xe e6[528]{},e7[528]{},qy[528]{};Zy gh(Yd){Ye<Qd I&w=zi[Y4];w=Xp w+(hj[k]?2:-1),4,20);}jd(s);Ye<Qd)qt[Uc=qt[k]+hj[k];za=qt[N];}Xj qs(S v,Qt Kk L{0,Vb-k,k-X1})W7 v8(Yd,Qt Jy=Y4;e6[k]=Vb-k;e7[k]=k-X1;qy[k]=zi[v];hj[k]=qy[k]*qs(v,k)W7 jd(Yd){Ye<Qd)v8(s,k)V3 zj(P qx&m Ua za?qt[Uj]-qt[D]:0;}using h6=Xu __attribute__((__vector_size__(16)));W6 mg>G d4(S kc,S to,S sh,S&q6,mg&xu)P{if(kc>to)Ya S i=kc;M P h6 id={0,1,2,3,4,5,6,7};h6 mf{},y7{}Qs gi=[](P Xe*p){h6 v;Ud&v,p,Jh v)W2 v;}Zi;i<=to;i+=8){h6 x=gi(e6+i)-Xu(sh),y=gi(e7+i)+Xu(sh);h6 d=x>y?x:y;d=d>y7?d:y7;if(i+7>to)d&=id<=Xu(to-i);h6 kp=d>Xu(8)X __builtin_memcmp(&kp,&y7,Jh kp))H mf+=d*gi(qy+i);}q6+=mf[0]+mf[1]+mf[2]+mf[3]+mf[4]+mf[5]+mf[6]+mf[7]W2!xu(q6);}W6 mg>S zq(Yb,S jt,mg xu)P{if(zu)Q 0;P Yi=Xt;if(V4==2 I j=m.j,d
=c+1,z=-jt X!d4(a,K6,d-b,z,xu)||!d4(j,c,a-j,z,xu)||!d4(b,j-1,d-j-b+a,z,xu))Q q0;Q z C V4 I Vc[c],u=qs(x,c),v=qs(y,a)X L Wa>8)Q q0;Q qy[a]*u+qy[c]*v-hj[a]-hj[c]V3 q6=-jt;if(e7[a]+c-b+1>8||e6[b]+b-a>8)Q q0 X!d4(a,K6,c-b+1,q6,xu)||!d4(b,c,a-b,q6,xu))Q q0;Q q6 W7 ji(Yb,S q6 T zu)Q;Vk gj=za;za+=q6;P Yo=D,c=Xt;if(V4==1){v8(s,a);v8(s,c)U9 Yr=a;k<=c;++k)v8(s,k)X za){Yr=gj?a:0;k<=(gj?c:Wd);++k)qt[Uc=qt[k]+hj[k]X gj&&q6)Yr=c+2;k<=N Km qt[k]+=q6;}}};Xq e8;M Xr wj=0.253,e9=1.29,mh=1.16;M Xr drop=2.4;Y0 fm(Yd,K1 I i=Wu,qk=We r=1./(Xy)V z2[24],zn=0.002+100.0*Xk;S*ke=uo.data()+24*u;Wc:zd[u]I j=Xw,p=Xv(j-1)V v2=sv(Wa*Xk Vq(Wa,lost=sv(p,v)*Xk Vq(p,v)R dv=Uk(v,i+(i<j)),du=Uk(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z5[j]Jp[Q7],pm=Yk[j]Jz[Q7];dCv=U3*pm-Ul*om;dCu=om*J8-pm*hh[u]U9{ll om1=Z5[Q7]Jp[j+1],pm1=Yk[Q7]Jz[j+1],om2=Z5[i]Jp[j],pm2=Yk[i]Jz[j];dCv=om1*Ul-pm1*U3;dCu=hh[u]*pm2-J8*om2;}Y ra=zn*Z 0.5,0.06*dv)+Xp 0.65*Y(dCv)Hi)V rb=zn*Z 0.5,0.06*du)+Xp 0.65*Y(dCu)Hi)R m6=((ra<=rb?2:1)<<16)|v;Y m7=p<0?0:lost-v7[p]V qv=v2-e8*cd[Xs-pt*m7-(1-pt)*vj[v]*kf-Z ra,rb)-zn*(0.25*abs(i-j)/N)X p>=0)qv-=kg*zn*(we[p]/16.0)X v==zd[u].Xf())qv+=.35*zn;Y z=v2*r,reg=z-(vj[v]+v7[u])*r,di=abs(Q7-j),rc=r*cd[Xs V pu=dCu*(r*q5),pv=dCv*(r*q5)V p4=Xp Z pu+.1*du,pv+.1*dv),-1.,3.)V ju=.29*Z 8.,.2*Z du,dv))-.74*Kl.2*du)-.54*Kl.2*dv)V jv=1.9*z+3.02*reg-1.16*L 0.,reg)-1.18*m7*r-1.37*Kl rc);jv+=ju-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zd[u].Xf());jv-=e9*(p>=0?we[p]/16.:0.);jv-=mh*(.39*Xp pu,-1.,3.)+.25*Xp pv,-1.,3.)-.24*Xp Z pu,pv),-1.,2.)+.71*p4+.51*Xp p4,0.,2.));qv=(1.-wj)*qv*(r*4.9)+wj*jv-drop*(Q7==j)R k=qk++;Yt k&&z2[k-1]<qv){z2[k]=z2[k-1];ke[k]=ke[k-1];--k;}z2[k]=qv;ke[k]=m6;}}Xq k7(Yd Uh mf=Ju;Vu)mf+=abs(Y(U3)*Yk[N]-Y(Ul)*Z5[N])*q5;Q Xp 0.003*N/(mf+0.1),0.45,4.0);}Xj ye K[32],fn[25][32];M Zj qb W3;Y0 fo(K1,Zn sh I cs=Z sh,(Zn)jr[u]);Yj<32;++i I h=fn[cs][i];ye[u][i]=cs?uo[u*24+h]:u;}}Y0 fp(Zn sh){Yj<=N;i++)qb[i][N]=qb[N][i]=0;Yr=1;k<=24;++k Uh rd=0,g=K3 j Qn i=1;i<=k;++i)g+=Vj/i;Yj<k;++i){rd+=g/k;g-=Vj/(Q7);Yt j<32&&(j+.5)<32*rd)fn[k][j++]=i;}}J Kg){fo(u,sh)Qc)Q8=(sr(Wa&Xo+((sr(Wa Xz<<19);}}Xj fr=2,GAP=6,ft=3;V8 re(J4,qx&m){Zp r=X4 R u=U1 Zp(Zj(r))*N)Ug X S(r>>Ki(r W4 Xl)*na)W4];Xi(r&3)Qq&&x4)u=yb[((r W4 Xl)*x4)W4]R id=0,x=Wu,e=ye[u][(r>>35)&31]R v=e Xl;if(U1 r>>47)&7)<fr Kn){id=((r>>56)*X8)>>8;v=Vy[id]X v<0||Xv(x+1)==v){id=qj.wc(u,id,(r>>4)&255);v=Vy[id Qx}e=v V3 y=Xw X Wx G zf=x<y;G zg=((e W4)&&((r>>40)&3))?G(e Xz:G(r>>42&1)R vf=1+U1(r>>50 Xl)*GAP)>>14)X U1 r>>43)&7)<ft)vf=zg?zl[v]:zo[u];{if(zg?(x+S(zf)<Vb-8||x+S(zf)>X1+8):(y-S(zf)<U2-8||y-S(zf)>Ue+8))H Xd!(e W4)&&fr>S(r>>47&7)Kn I cf=id;vf=Qu(zg){Yt y+vf<N&&qj.qm[U[y+vf-1]][cf]==U[y+vf])++vf U9{Yt x>=vf&&qj.qm[U[x-vf]][cf]==U[x+1-vf])++vf;}}S z=zg?y+vf:x+1-vf;Yo=D=zf?Z x+1,J0,z)):y;S b=Uu=zf?(zg?y:x+1):Z x,L y+1,z))R c=zf?L y,Z N,z)):x+1;Xt=c-1;S i=a?K5-J9,j=U[K6],k=J3-1],A=K5],hj=U[b],hk=c==N?N:J3];Zj g=qb[i][hj K8[j][hk K8[k][A],h=qb[i][A K8[j][hj K8[k][hk];Ws=S(g&J5(h&Ys;Wt=S(g J6(h V5;Vt=(Z5[c]Jp[b])*(Vr)-(Yk[c]Jz[b])*(Vl);Ya}Xj v9 K[6],xc K,nf;Xq rf,j7;M Xe p5 W3;Y1 S p6(Yd,Yo,S c Vo=K5-1],v=J3-1],Vc[c]W2 p5[u][y]+p5[v][x]-p5[u][x]-p5[v][y];}Y0 wk(Yd,K1 I a=Wu+1,n=0,k[6]X a<N)J z=0;z<jr[u];z U8 b=Yp[uo[24*u+z]Xl]R d=abs(b-a)X!b||d<2 Xb v=U[K6],Vc[b]R A=Uk(x,b)+Uk(y,a)R B=Uk(u,K6)+Uk(v,a-1)R g=p6(s,Uv-S(rf*28000*Qr(d)/N+.16*Z 9
,Z A,B)))Q2 n>=6&&g<=k[5]Xb t=Z n,5);Yt t&&k Ko<g)k[t]=k Ko,v9[u][t]=v9[u]Ko,--t;k[t]=g;v9[u][t]=y;n=Z 6,n+1);}xc[u]=n;}V8 rg(Qz,S qo,S wf Vo=X7(N),x=Wu+1 X!xc[u]||x>=N Wf y=Yp[v9[u][X7(1+X7(xc[u]))]]X x>y)V2(x,y)X!x||x+1>=y)H Yo=0,b=0,c=0,d=We qg=-1e99;Yu<nf;j++){Zp w=Uy R i=1+U1(w Ug*qo)Ug R k=(w&15)<(Zn)wf?i:1+U1(w>>8 Xl)*qo)W4)R A=x-(w&16?i:0),hk=y-(w&16?k:0),B=A+i,hj=hk+k X!A||A<0||B>=hk||hj>=N Xb f=w&16?p6(s,A,hk):p6(s,B,hj);ll qr=(Z5[hj]Jp[B])*(Yk[hk]Jz[A])-(Yk[hj]Jz[B])*(Z5[hk]Jp[A])V q=f-qr*j7;if(q>qg)qg=q,a=A,b=B,c=hk,d=hj,Vt=qr C!a)Kx;m.j=c;E kz=Vw I x=Qw,y=U[j-1],v=X6],w=U[j]Hp(y,w),t=sr(x,w)Hq;};kz(a,c);kz(b,d);Ya}Xq p7[4096];Xj fu,fv;V8 fan(Qz,Y zr,Y qf,Y rh,Y&x5){Zp a=Uy,b=Uy R u=U1 Zp(Zj(a))*N)Ug X S(a>>Ki(a W4 Xl)*na)W4];Xi!(a&3)&&x4)u=yb[((a W4 Xl)*x4)W4]R i=Wu+1,e=ye[u][a>>35&31],v=e Xl;if(S(a>>46&7)<fr Kn){v=Vy[(a>>56)*X8>>8 Qx e=v V3 j=Xw X i==j||i-1==j)H G zg=e W4&&(a>>40&3)?G(e Xz:G(a>>42&1)X zg?Uk(v,i-(i>j))>8:Uk(u,j-(i<=j))>8 Wf x=i==N?N:X6],y=!j?N:U[j-1];ll q=Z5[j]Jp[i],p=Yk[j]Jz[i]V hd=q5*qf*p,h2=q5*qf*q;S vf=S(a>>43&7)<ft?(zg?zl[v]:zo[u]):1+U1(a>>50)*fv)>>14)R mn=i<j?(zg?j+1:0):j+1,mx=i<j?(zg?N:i-1):i-Qu(mn>mx Wf k=zg?Z mx,j+vf):L mn,i-vf);Zj l=Q8,h=qb[u][x K8[y][v];Xr zn=Xk*Ve;Y th=1/zr,qg=K3 fx=-1;Ka<fu;t U8 w=k+(zg?t:-t)X w>mx||w<mn)w=zg?mn+t-1:mx-t+Qu(w<mn||w>mx)Yx S o=w?U[w-J9,d=w<N?U[w]:N;Zj ge=l+qb[y][d K8[o][x],jt=h+qb[o][d]R dg=S(ge&J5(jt&Ys,dr=S(ge J6(jt V5 V z9=p7[b&4095]*th;Y z=rh+dg*zn-dr*2e-6-(Z5[w]Jp Qo*hd+(Yk[w]Jz Qo*h2+z9;if(z>qg){qg=z;x5=z9;fx=w;Ws=dg;Wt=dr;Yx}b>>=12 C fx<0)H k=fx;D=Z{K9,k});Xt=L{K9,k})-1;Uu=i+j+k-D-Xt-1;Vt=(Z5[k]Jp Qo*p-(Yk[k]Jz Qo*q;Ya}Xj wl,yf;Wn lift(Yc,qc&w,Y z9,Y6,RNG&r I Yy=Uj;G q2=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)H Zp ri[8]={}Qs&ke=q2?v6:pf;E kz=Yg v W1*p=&ke[pe*v]F z=0;z<pe;z++)ri[z]|=p[z];}R l=q2?b:a,h=q2?c:b;Yr=q2?a:b;k<(q2?b:c)Km kz(Y4)R p K,t K,n=0,f=0;G fy=yf&&X7(16)<yf;S kq=-1;J d=0;d<h-l;d U8 k=q2?l+d:h-d-1,x=Y4;G fz=ri[x>>6]>>(x&63)&1 X!fz&&fy&&k==kq){fz=Yv kz(x)C fz T n>=wl)H t[n++]=x;if(fy&&((q2?zl[x]:zo[x])>1))kq=k+(q2?1:-1)U9 p[a+f++]=x C!n||!f)H if(q2){copy(W8+a,W8+b,p+a+f)Q5(t,t+n,p+c-n)U9{Ji(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Q5(W8+b,W8+c,p+a+n)V3 dg=0,de=0,zq=-Jq,u=Xv(a-1),v=u;ll po=Z5[a],dc Qn i=a;i<=c;i U8 x=i==c?Xv(c):p[i],y=Xv(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xo-S(k&Xo;de+=S(j Xz-S(k Xz;u=x;v=y;if(i==c)Yx S d=Uk(x,i)X d>8)H zq+=d*w.zi[x];dc+=(po-Z5[Yp[x]])*jo[x];po+=hh[x]C Vp+dc>B||dg*Wp-de*2e-6-qf*dc*q5+z9<=qa*zq)H copy(p+a,p+c,W8+a);s.zt(a,c-1);Vp+=dc;s.Gi+=dg;s.Ei+=de;s.km();w.ji(s,m,zq);Ya}Xq ux[65536],cg,uy;Xj rj,ch;Wn f2(Qz,Y zr,Y6,Y&x5 I a=(x4&&X7(4)Qq)?(Qj+1)%N:X7(N)R xm=Z N-a,X7(16)<ch?zl[K5]]:1+X7(rj))R b=a+xm,Vc[K6],d5=0,d6=N-xm;J i=a;i<b;i++Vo=X6];d5=L d5,U2-i+a);d6=Z d6,Ue-i+a)F v:zx[u]Ux Xw<a)d5=L d5,Xw+K4 Ur Ux Xw>=b)d6=Z d6,Xw-xm)C d5>d6 Wf l=Xv(a-1),h=Xv(b)Qs qv=Vw){Zj z=sr(K9)W2 S(z&Xo*Xk*Ve-S(z Xz*2.e-6;}V kf=J7*(Vr),cj=J7*(Vl)V c0=qv(l,x)+qv(y,h)-qv(l,h)-kf*Z5[a]+cj*Yk[a];Zn zv=Uy Xl;Y h5=cg/zr,ss=K3 qz=-1;Y qg=c0+h5*uy*ux[Uy Xl]-Z 2.e-3,qa*8)F k=d5;k<=d6+xm;k++T(k>=a&&k<=b)||(k<a?k:k-xm)<d5||(k<a?k:k-xm)>d6 Xb i=Xv(k-1),j=Xv(k)V z=qv(i,x)+qv(y,j)-qv(K9)-kf*Z5[k]+cj*Yk[k]V nx=ux[(zv+k)Xl]*h5;if(z+nx>qg)qg=z+nx,qz=k,ss=nx C qz<0)H D=Z a,qz);Xt=L b,qz)-1;Uu=qz<a?a:b;je(Xx;x5=L 0.,ss);Ya}Xj gk,mi K[12],nr K;Y0
z3(){Xm I n=We jp[12]F Zz{if(qy[Xs<-1e6 Vs x=qy[Xs-kf*v7[u]R t=Z 11,n)X n==12&&x<=jp[11])W Yt t&&x>jp Ko)jp[t]=jp Ko,mi[v][t]=mi[v]Ko,t--;jp[t]=x;mi[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xj yg;Xq kr,vl,wm;Xq m8,f3,f4,xv;M Hf>mj[24];Xj q7;Xj gl,p8;Xq m9;Xj ng W3;Xj ck,f5;Y1 Zy vm(V6,P qx&m,S q6 T w.zu){xd(Xx;Q V3*p=K7+y,Kh+y,p,Yw*x);Ud p,t,Yw*y)V3 gj=w.za;w.za+=q6;S zb=gj?Ha[D]:0;ll o=Z5[D],r=Yk[D]F k=D;k<=Xt;k U8 v=Y4;E&z=fa[v];Xw=k;Z5[Uc=o+=z.o;Yk[Uc=r+=z.p;S l=w.e6[k]=z.e-k,h=w.e7[k]=k-z.l,b=w.qy[k]=w.zi[v];w.hj[k]=b*J0,L l,h));Ha[Uc=zb+=w.hj[k]C w.za T!gj)fill(Ha+1,Ha+D+1,0)X!gj)fill(Ha+Xt+2,Ha+N+1,zb);Xi q6)Yr=Xt+2;k<=N Km Ha[k]+=q6;}s.Va;Vi}Zs uz{S z4 K[16],jf=0;G js=Zl Zy xg(){Wo Vm(z4[u],16,-K4 Zz Ka<X8;t U8 v=Vy[t]X v>=0)z4[v][t]=u;}}Zs gm{S K9,k;}R rk(Yd,S g,gm*v3,S d7 T!js||X8<4)Q 0;Vk u=U7 m=0,l=0,r=0,jt[4],uk[4],t=jf;E gn=Vw,Qt T i<j?(k<i||k>j):(k>j&&k<i))v3[m++]={K9,k};}X++jf>=X8)jf=0;E kz=Vw,S t I a=Qw,b=U[j]R h=i-1,k=j+1;h=J0,i-zo[a]),k=Z N,j+zl[b]);gn(K9,k);gn(K9,h);};Y7 nh=2;J z=0;z<X8;z++){t=(t+1==X8?0:t+1)R a=z4[v][t],b=Vy[t]X a==u||b==v Xb i=a==-1?-1:Yp[a]+1,j=b==-1?-1:Yp[b]X i==-1&&j==-1)W G p=l<nh&&a!=-1&&i!=g+1,q=r<nh&&b!=-1&&j+1!=g;J x=0;x<l;x++Ux jt[x]==a)p=Zl J x=0;x<r;x++Ux uk[x]==b)q=Zl if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gn(g,j,i)X p){jt[l++]=a;kz(i,g,t)C q){uk[r++]=b;kz(g,j,t)C l>=nh&&r>=nh)Yx}Q m;}}xe;Zs Tide{S at=2048,go[32768]R xg(ll c,ll g,ll e)P{Zp t=c*Jo+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Q t>>49;}G ta(Yb,Y jj Ua at-go[xg(Hl+Wt)]<=32 W7 ks(Yd){go[xg(Vp,s.Gi,s.Ei)]=++at;}}vn;Xj cl[24][3],u0[24][3];Zs Relief{Y zk=0,f6=0,z7,jw,vt,kn=0;float z5 W3;Zy jd(){zk=0 W7 ji(Yd,Y q1){z7=Wp;jw=Xy V jb K;E f7=Yg u,S v){Zn e=Q8;Q v7[u]+vj[v]-(e&Ys*z7+(e V5*X3;};Ye<Wd Km jb[k]=f7(Y4,U[Uc)R x=Wd-L 1,N/32);Uf(jb,jb+x,jb+Wd)V h=jb[x]+.035*jw X!kn)kn=h;Yl kn+=.22*(h-kn);f6=L.03*jw,kn);zk=.855;zk*=Xp.958-q1,0.,.16)*6.25;vt=.70*jw;Wo Xm)z5[Xs=float(zk*Xp f7(Wa-f6,0.,vt));}Z4 Y tb(S x,S y,S z,S A,S B,S hk Ua z5[x][B]+z5[y][hk]+z5[z][A]-z5[x][A]-z5[y][B]-z5[z][hk];}Z4 Y kz(Yb)P{if(!zk||V4)Q 0.;Yi=Xt;Q tb(a?K5-J9,U[K6],J3],K5],U[b],c+1<N?J3+J9);}}xw;Zs cm{Zs Way{Xu a,b;S ni;Jk Ring{Way tz[2];};Ring mem W3;Zs td{Xu K9,x,y;};td ks(Yb,S g I l=D,c=Uu,h=Uj;S zj=g==l?h:g==c?l:c,u1=g==l?c:g==c?h:l;Yo=U[g-1],b=U[g],x=Xv(zj-1),y=Xv(u1)W2{(Xu)a,(Xu)b,(Xu)x,(Xu)y}W7 te(td u T x2)V2(u.i,u.j),V2(u.x,u.y)Qs&h=mem[u.i][u.j]R n=2;Qt=0;Yt k<n-1&&(h.tz[k].a!=u.x||h.tz[k].b!=u.y))k++Zi;k;k--)h.tz[k]=h.tz[k-1];h.tz[0]={u.x,u.y,vn.at}V3 nj(Yd,S g,uz::gm*d7,S tc I a=U[g-1],b=U[g]Qs&h=x2?mem[b][a]:mem[a][b]R n=2;Wc=0;v<n;v++W1 q=h.tz[v]X!q.ni)Yx S x=q.a,y=q.b;if(x2)V2(x,y)R i=x<0?0:Yp[x]+1,j=y<0?N:Yp[y]X i==g||j==g)W E kz=Yg p,S q,Qt T p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Q;if(p<q?(p<k&&k<q):(k<=q||k>=p))Q;if(k==q||k==p)Q;d7[tc++]={p,q,k};}X j<N)kz(g,j,i);Xi i>0)kz(i,g,j);K0 tc;}}vu;Zs Memo{Zs Cell{Zn z2;S ni;float v4;}rm[65536];Zn t3(Yb){Zn x=U[D]*509+U[Uu],y=U[Xt]*509+U[Uu-1];Zn z=(Xv(D-1)+1)*509+Xv(Uj)+1;Q x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}rn;Xj kt;Zs gp{M Y7 ku=2;Y uw=0;Zs f8{Yo,A,b,B0,K9,na,nb,x,y,gq;qx m;Y jl;S wn(S jt)P{if(a<=jt&&jt<A)Q x+(jt-a)X b<=jt&&jt<B0)Q y+(jt-b)W2 jt-na*(jt>=A)-nb*(jt>=B0)+na*(jt>=i)+nb*(jt>=j);}G ro(Yd,P qc&w,Y6,Y v4,Y qg,G gr){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*(i>=B0
)+nb*(j<i);y=j-na*(j>=A)-nb*(j>=B0)+na*(i<=j)Qs&O0=Z5;E&hd=Yk;ll ox=O0[A]-O0[a],oy=O0[B0]-O0[b],px=hd[A]-hd[a],py=hd[B0]-hd[b]Qs f9=Yg u,S v,ll o,ll p Kk(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*Hr*p-(hd[v]-hd[u]-px*((v>=A)-(u>=A))-py*Hr*o;};Vt=f9(a,i,ox,px)+f9(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=We jk=0.;E bc=Yg k,S l,S f T k<0||l>=N)Q;K1=Y4,v=U[l];Zn z=Q8;dg+=f*S(z&Ys;de+=f*S(z V5 X xw.zk)jk+=f*xw.z5[Xs;}Qs vv=[&]Yf){bc(a,b,1);}Qs k8=[&]Yf){bc(a,b,-1);}X A==b){k8(a-1,a);k8(A-1,b);Hs,B0)U9{k8(a-1,a);k8(A-1,A);k8(K6,b);Hs,A);vv(K6,B0);}k8(i-1,i);vv(i-1,a);vv(B0-1,j)X i==j)vv(A-1,b);Yl k8(j-1,j),vv(j-1,b),vv(A-1,i);D=Z{a,b,K9});Xt=L{A,B0,K9})-1;Uu=A;Ws=dg;Wt=de;jl=v4+U5,qf)+jk;S n=-Jq X!gr&&(jl<=qg+qa*n||vn.ta(s,m,jl)))H E bd=Yg l,S r){Yr=l;k<r;k++Vo=Y4,p=wn(k)R d=w.qs(u,p)X d>8)H n+=d*w.zi[u]F v:zx[u]Ux wn(Xw)>=p)H J Ur Ux wn(Xw)<=p)H}Ya}X!bd(a,A)||!bd(b,B0))H if(!w.zu W1 kp=[]V0{H}F k=D;k<=Xt;T k==a){k=A;W}if(k==b){k=B0;W}S r=Uj;if(k<a)r=Z r,a)X k<b)r=Z r,b)X k<i)r=Z r,i)X k<j)r=Z r,j)X!w.d4(k,r-1,wn(k)-k,n,kp))H k=r;}}gq=n;jl-=qa*n;Ya}Zy zt(Yd,S*p)P{Yr=D;k<=Xt Km p[wn(k)]=Y4;}};G gs(V6,S g,Y v4,Y6,S q9 T!ku||(!(ku&64)&&uw>.71)||((ku&32)&&q9!=q7)Wf u=U7 xx=ku&16?4:ku&512?1:2;S qo=Z nr[v],xx),gt=Z jr[u],xx);f8 yh{},z8{}V top Qn vm=0;vm<2;vm++){G v2=(ku&4)?vm==0:vm==1 X!v2&&!(ku&2)Um v2&&(ku&1024)Um vm&&top>0&&!(ku&2048))Yx J ix=0;ix<qo;ix U8 h4=Yp[mi[v][ix]]+1;J jx=0;jx<gt;jx U8 hc=Yp[uo[u*24+jx]Xl]X h4==hc||h4==g||hc==g)W J e=0;e<((ku&8||ku&256)?2:1);e U8 ka=Ku?zl[U[hc]]:zo[u])):1;S kb=Ku?zo[U[h4-1]]:zl[v])):Qu(e&&ka+kb<=2)W Yo=v2?hc:g-ka,b=v2?h4-kb:g,A=a+ka,hj=b+kb,i=v2?g:hc,j=v2?g:h4;if(Wh<0||A>N||hj>N Um v2&&A>=b&&hj>=a)W E be=Yg q Kk a<=q&&q<=A||b<=q&&q<=hj;}X be(i)||be(j))W z8.a=a;z8.A=A;z8.b=b;z8.B0=hj;z8.i=i;z8.j=j;G ok=z8.ro(s,w,V9,v4,top,false)X!ok||z8.jl<=top||vn.ta(s,z8.m,z8.jl))W E&m=z8.m;Hf>z2{Hl+Wt}R h=q9;Yt h<=q7&&mj[h]!=z2)++h;if(h<=q7)W top=z8.jl;yh=z8;}}}Xd top<=0)H E&m=yh.m;S t0 K;yh.zt(s,t0)Q5(t0+D,t0+Uj,W8+D)Kj,yh.gq);Ya}}eu;Wn pb;M Y7 rp=5;Wn x6(V6,P qx&m,Y v4,Y6,S q9 T q9==q7)pb=false,kt=8;Zn xg=rn.t3(Xx;E&bf=rn.rm[xg W4];float gu=v4;if(bf.ni&&bf.z2==xg&&vn.at-bf.ni<4800&&v4<=bf.v4+.024*xv Wf jt=Jq;mj[q9]={Vp,s.Gi,s.Ei}Qs no=[]V0{H}R v=Hg,m,jt,no)X v==w.q0)H vm(s,w,m,v);v4-=v*qa;S gv[3]={D,D+Uj-Uu,Uj}R g=-1;Y u2=1e5;E tf=Yg k T k<=0||k>=N)Q;S x=U[k-1],y=Y4 Ja]V z=(e&Ys*Wp-.002*((e V5*Ve)-v7[x]-vj[y]X z<u2)g=k,u2=z;}F t=0;t<3;t U8 k=gv[t];tf(k);cl[q9][t]=Xv(k-1);u0[q9][t]=Xv(k);}Yr=q9+1;k<=q7 Km Yu<3;j U8 x=cl[k][j]X x>=0&&Xv(Yp[x]+1)==u0[k][j])tf(Yp[x]+1)C g>0 Vo=U7 vt=Z jr[u],f5)R n=Z gk,nr[v])V qg=q9?-vl:0.,mk=We p9=q9?-vl-f3*xv:0.;Y tg=q9?f4*xv:0.;qx wo,ua;S rq=N,rr=N;P G yl=q9&&!pb;Y Xc=qg,jk=0.;S xx=vt+n;S gw=xx?ck:K3 z0=0,xm=1;S a0=U[g-1],b0=U[g];Zj jt=qb[a0][b0];uz::gm xo[64]R tc=xe.rk(s,g,xo,rp);tc=vu.nj(s,g,xo,tc)F t=-tc;t<gw;t+=t<0?1:2 I z=vt==n?(z0>>1)+((z0&1)?vt:0):z0;S i=g,j=g;if(z<vt)j=Yp[uo[u*24+z]Xl];Yl i=Yp[mi[v][z-vt]]+1;S vf=xm X++z0==xx)z0=0,++xm;if(t<0)i=xo[~t].K9=xo[~t].j,z0=0,xm=Qu(i==j||i==j+1)W Yo=Z K9),b=L K9)R xi=i==g?a0:Qw,yi=i==g?b0:i==N?N:X6],xj=j==g?a0:j?U[j-J9,yj=j==g?b0:U[j];Zj one=qb[xi][yj],eu=jt+(i==g?qb[xj][yj]:qb[xi][yi]);ll po=Z5[i],pp=Yk[i],O2=Z5[j]-po,P2=Yk[j]-pp;S k0=i>j?L a+1,b-vf):J0,a-vf),k1=i>j?Z K6,a+vf):Z N,b+vf)F zg=0;zg<(t<0?1:2);zg U8 k=t<0?xo[
~t].k:zg?k1:k0;if(k==a||k==b)W qx h;S h8=h.a=Z a,k),hj=L b,k),hk=h.b=a+b+k-h8-hj;h.c=hj-Qu(h8==D&&hj-1==Xt&&hk==gv[1]Um!w.zu&&(w.e7[h8]+hj-hk>8||w.e6[hk]+hk-h8>8)Xb xk=k?U[k-J9,yk=k<N?Y4:N;Zj A=one+qb[xj][yk K8[xk][yi],h1=eu+qb[xk][yk];h.ul=S(A&J5(h1&Ys;h.um=S(A J6(h1 V5;h.dC=(Z5[k]-po)*P2-(Yk[k]-pp)*O2;Y y2=v4+h.ul*Wp-X3*h.um-h.dC*J7;S d=w.zj(h)V cn=J2(xw.zk T y2+qa*d+.72*xv<=p9)W y2+=cn=xw.tb(xi,xj,xk,yi,yj,yk)C y2+qa*d<=p9 Xb p=Hg,h,d,Yg z Kk y2<=qa*z+p9;}Q2 p==w.q0||y2<=qa*p+p9 Vs vw=v4+jh(s,h,1,qf)+cn;Y jj=vw-qa*p;if(jj<=p9)W Hf>z2{Vp+h.dC,s.Gi+h.ul,s.Ei+h.um}R ix=q9;Yt ix<=q7&&mj[ix]!=z2)ix++X ix<=q7 Um jj>0 T vn.ta(s,h,jj)||!qp(s,h))W E z8=vu.ks(s,h,g)X q9&&kt){--kt;if(x6(s,w,h,p*qa,Wy(z8);Ya}}vu.te(z8);vm(s,w,h,p);Ya}{E gx=Yg x,S y T x==N||y==N)Q 0.;Y q=Kr Ja]W2 q-(e&Ys*Wp+.002*((e V5*Ve);}V d7=L{gx(xi,yj),gx(xj,yk),gx(xk,yi)});jj+=Z tg,m8*d7)X jj<=(yl?Xc:qg)Xb x=U[h8],y=U[hj-1]X gl-ng[x][y]<p8)jj-=m9*xv;if(jj<=(yl?Xc:qg)||!qp(s,h)Um jj>qg T yl)ua=wo,Xc=qg,jk=mk;qg=jj;wo=h;mk=vw;rq=x;rr=y;}Xi h.a!=wo.a||h.b!=wo.b||h.c!=wo.c){ua=h;Xc=jj;jk=vw;}p9=L p9,(yl?Xc:qg)-tg);}}}E vx=[&](Kk q9&&eu.gs(s,w,g,v4,V9,q9);}X(Kt if(wo.b){cm::td tz=vu.ks(s,wo,g)X x6(s,w,wo,mk,Wy(tz);Ya}ng[rq][rr]=gl;if(ua.b&&!pb){pb=Yv cm::td tz=vu.ks(s,ua,g)X x6(s,w,ua,jk,Wy(tz);Ya}}Xd!(Kt}qx nk;nk.a=D;nk.c=Xt;nk.b=gv[1];nk.dC=-Vt;nk.ul=-Ws;nk.um=-Wt;vm(s,w,nk,-v);bf={xg,vn.at,gu};H}Zs bg{S pr=0,n K,ze K;Zy ji(Yd){++pr Us Vo=Y4,v=Xv(k+1)X n[u]&&ze[u]==v)n[u]++;Yl n[u]=1,ze[u]=v;}}Y zk Yf Ua n[a]&&ze[a]==b?Kl Y(n[a])/L pr,1)):0.;}}xp;Zs ti{using t8=Zp;M Y7 hl=3841,he=8192,h9=12288,hc=4096;Zs Arc{Xu v,kq;Jk co{S bh,qm;Y jl;Jk Set{t8 z2;S bj;ll xy;t8 sig;Jk Map{Set jm[hl+1]R qk=K3 ke[he]={};Xe Vf[4][hc],qm[4][hl+1];Zy jd(){qk=0;memset(ke,0,Jh(ke));memset(Vf,0,Jh Vf)V3 jf(t8 x){Zn g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yt ke[g]&&jm[ke[g]].z2!=x)g=(g+1)&(he-1)W2 g V3 kz(t8 x,t8 sig=0 I&i=ke[jf(x)]X!i){i=++qk;jm[i]={x,-1,0,sig}F Qf<4;b++W1&w=Vf[b][(sig>>(b*12))&(hc-1)];qm[b][i]=w;w=i;}K0 i;}}bk[2];co rs[2][h9];Arc bl K[h9];Xe p[hl]K;t8 z2[512],kk[hl],tag K,vy[hl]R n=K3 Jv=3840;Y zb=0.283,qm=zb;ti(){RNG r(93979)F z=0;z<512;z++){z2[z]=(Uy&~511ull)|z;if(z<505)tag[z]=Uy&~(t8(hc-1)<<((z&3)*12));}}Zy gg(Yd,Y q1 T q1<qm||n>=Jv||n>=hl-1)Q;X5(Vv,N,p[n++]);qm+=(.985-zb)/Jv W7 tj(Zw,Y kp,S xz=0,Y qf=1.){X5(Vv,N,p[n])R r=n+1-xz;Vm(kk,r,0);Vm(vy,r,0);Map*x=bk,*y=bk+1;co*u=rs[0],*v=rs[1];x->jd();x->jm[x->kz(0)].bj=0;u[0]={N,-1,0}V z7=Xk*Ve;Y qg=V7;S U0=-1,np=-1;Y x5=0;E w=[&]Yf){Zj h=qb[a][b]W2(h&Ys*z7-(h V5*X3;}R by[hl]Us Hm y->jd()F j=0;j<r;j U8 v=p[j+xz][k];kk[j]^=z2[v];vy[j]^=tag[v];by[j]=y->kz(kk[j],vy[j])V3 q=K3 cf=Y4,kg=k?U[k-J9;x5+=w(kg,cf)Jp[k]*jo[cf]*q5*qf;J h=1;h<=x->qk;h++){Set&kc=x->jm[h]X kc.bj<0)W J Qf<4;b++)J t=y->Vf[b][(kc.sig>>(12*b))&(hc-1)];t;t=y->qm[b][t]){t8 q6=kc.z2^y->jm[t].z2;S z=q6&511 X(z&3)!=b||z>=N||q6!=z2[z]||lo[z]>k||hi[z]<k Vs vw=-1e30;S arg Qn i=kc.bj;i>=0;i=u[i].qm Uh f=u[i].jl+w(u[i].bh,z)X f>vw)vw=f,arg=i;}vw-=kc.xy*jo[z]*q5*qf;Set&to=y->jm[t];to.xy=kc.xy+hh[z]X q>=h9)W bl[k][q]={(Xu)z,(Xu)arg};v[q]={z,to.bj,vw};to.bj=q;if(t==by[r-1]I ze=k+1<N?U[Uc:N;Y f=vw-x5+w(z,ze)-w(cf,ze)X f>qg)qg=f,U0=k,np=q;}++q;}Xd!q)Yx V2(Wa;V2(x,y)C U0<0)Q;E ym=U;Yr=U0;k>=0;k--W1 a=bl[k][np];np=a.kq;ym[k]=a.v C q3(ym)&&w6(ym)>s.h7()+V7 T zy(ym)<=B)s.jd(ym),Vh Xi qf<2.5&&Zq<kp)tj(s,kp,xz,qf==1.?1.5:2.5);}}};M ti wp;Zs Flow
{Zp tk K[8]={};Xe kq K={},p4 K={}R tl=We vm=1.,nov=1.,wq=1.,wr=-1.;Zy yo(Yd,Y qu I dif=0,kz=0,rt=0 Us Vo=Y4,v=k==Wd?N:U[Uc;Zp&ke=tk[u][v/64],h=Up(v&63);dif+=v!=kq[u];kz+=!(ke&h);ke|=h;rt+=Z 12,abs(p4[u]-k));p4[u]=k;kq[u]=v C++tl==1)Q;Y z=dif+.03*N;vm+=.2*Qr(dif)/N-vm);nov+=.2*(kz/z-nov)V bm=Xp rt/(9.*z)-(1.23-.46*qu),-.55,.55);wq=exp(0.5625*bm)V gy=nov;if(wr<0&&qu<kr&&qu>=.18&&gy<0.07){wr=qu;kr=qu;}}}v0;Zs bn{S ml=1,gz=12,ru=5;S rw=2048,wf=5;Y bo=.35,zb=.28;Zs bp{ll qr;Y z2;S ca,jj,f7,q6;Jk List{bp a[16]R n,bq;Zy put(bp q I j=n++;Yt j&&a[j-1].z2<q.z2)a[j]=a[j-1],--j;a[j]=q;}Jk nq{qx m;S mid=0,q6=We qv=0,z2=0;};Xq g0(Y amp,Zn wd,K1,Un amp*ux[((wd^Zn(u*509+v))*0x9e3779b9u)W4];}G g1(Yd,P qc&w,S h,Y6,Y z9,Y nt,Zn wd,nq&ym){List zf[41],q2[41]R tn[2]={};Xr z7=Xk*Ve;P G cp=vg+s.hg>=1.;Vk f=U[h-1],t=U[h];Zn kn=qb[f][t]F zg=0;zg<2;zg U8 n=zg?N-h:h;E g2=zg?q2:zf;J kh=0;kh<=Z n-1,gz);kh U8 i=zg?h+kh:h-kh;K1=zg?X6]:Qw X Uk(u,h-1+zg)>8||(!kh&&ml==2))W E&q=g2[tn[zg]];q.n=0;q.bq=u X!kh)q.put({0,0,h,0,0,0});Yl J xm=1;xm<=Z n-kh,ru);xm U8 c=zg?i+xm:i-xm;qx m;D=zg?h:c;Uu=i;Xt=(zg?c:h)-1 X!qp(Xx)Yx S q6=Hg,m,Jq,[]V0{H}Q2 q6==w.q0 Xb p=c?J3-J9,d=c<N?J3]:N;Zn jt=qb[p][d K8[Qw][X6]];Zn jv=zg?qb[p][t K8[Qw][d]:qb[p][X6]K8[f][d]R g=S(jv&J5(jt&Ys,r=S(jv J6(jt V5;ll cq=(Z5[Uj]Jp Qo*(Yk[i]Jz[D])-(Yk[Uj]Jz Qo*(Z5[i]Jp[D]);q.put({cq,g*z7-r*X3-cq*J7-q6*qa,c,g,r,q6})C q.n)++tn[zg];}}Yz<tn[0];a++)J Qf<tn[1];b++W1&x=zf[a]Qs&y=q2[b]R u=x.bq,v=y.bq X(u==f&&v==t)||(ml==3&&u!=f&&v!=t))W Zn e=Q8 R g=S(e&J5(kn&Ys,r=S(e J6(kn V5 V vo=g*z7-r*X3+z9;Y wt=g0(nt,wd,Wa V ub=Qp;U6 W1&l=x.a[i]X cp&&l.z2+y.a[0].z2<ub)Yx Yu<y.n;j++W1&z=y.a[j]X cp&&l.z2+z.z2<ub)Yx qx m;D=l.ca;Xt=z.ca-1;Uu=Wu+1;m.j=Xw;Ws=g+l.jj+z.jj;Wt=r+l.f7+z.f7;Vt=l.qr+z.qr;S q6=l.q6+z.q6;Y d=U5,qf)-qa*q6;if(d+z9<=0 Vs za=d+z9+wt;if(za>ym.z2)ym={m,h,q6,d,za},ub=Qp;}}K0 ym.mid!=0;}Y0 tp(V6,P nq&ym W1&m=ym.m;S h=ym.mid;E b=W8 X Uu<h)rotate(b+D,b+Uu,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uj)Kj,ym.q6);}G rx(Vz zr,Y6 I h=1+X7(Wd)X x4&&X7(8)<wf)h=Z Wd,Qj+1);nq a;Zn wd=Uy X!g1(s,w,h,V9,p7[wd&4095]/zr,bo/zr,wd,a))H tp(s,w,a)Qy}};Y0 ki(Yd){Yz<N;++a){m5[a]=-1e9;J c:zd[a])m5[a]=L m5[a],sv(a,c)*Xk Vq(a,c)-pt*vj[c]);}}Y0 g3(V6,Zn qe){x2=!x2;V2(hh,jo);V2(zx,xq);V2(pf,v6);Ji(y4.Z0,y4.Ut);Xn I l=lo[i];lo[i]=Wd-hi[i];hi[i]=Wd-l;fa[i]={S(hh Qo,Jf};V2(v7[i],vj Qo;xc[i]=0;Yu<i;j++){V2(SR[i*N+j],SR[j*N+i]);V2(p5[Uo,p5[j]Qo;V2(cd[Uo,cd[j]Qo;V2(qy[Uo,qy[j]Qo;V2(ng[Uo,ng[j]Qo;}}Ka<X8;t U8 a K;Vm(a,N,-K4 Zz{S v=Vy[t]X v>=0)a[v]=u;}Wo Vy[t]=a[u];}qj.uv()Qs ry=[&](qd&x){Ji(x.p.Z0,x.p.Ut);x.zt(0,Wd);};V2(zl,zo)X xp.pr){bg fj{};fj.pr=xp.pr;Vm(fj.ze,N,-1)Vd a U8 b=xp.ze[a]X b>=0)fj.ze[b]=a,fj.n[b]=xp.n[a];}xp=fj C v0.tl I jt K;Vm(jt,N,N)Vd a++){jt[v0.kq[a]]=a;v0.p4[a]=Wd-v0.p4[a];}X5(jt,N,v0.kq)Vd a++){v0.tk[a][N/64]&=~(Up(N%64))F Qf<a;b++W1&x=v0.tk[a][b/64]Qs&y=v0.tk[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Up(b%64),y^=Up(a%64);}}}ry(s);ry(xs);w.jd(s)Us)Ha[Uc=Ha[k]+w.hj[k];Yj<Hb;i++)Ji(wp.p[i],wp.p[i]+N)R cr K,ct K;Wo{Yo=U2,b=Ue F v:zx[u])a=L a,Xw+K4 Ur)b=Z b,Xw-1);cr[u]=a;ct[u]=b;}Xr tb=.47,dis=.65,qr=.72;Wo Xm)if(qy[Xs>-100. I i=Wu,j=Xw;E tq=Yg a,Qt,S d I qz=k-(d<k)V g4=Y((Z5[k]Jp[d])*jo[a]-(Yk[k]Jz[d])*hh[a])*q5;S vf=J0,L cr[a]-qz,qz-ct[a]))W2 qr*Xp g4,-.4*xv,2.*xv)+dis*xv*Kl.24*vf);}V rc=Z tq(u,j,i),tq(v,Q7,j));qy[Xs=sv(Wa*Xk-Jl(Wa-.075*cd[Xs-tb*(rc+xv
*.55*abs(i-j)/N);}k6(Ht);ki(s);pw(s);}M Y7 u3=32,tr=5;M constexpr Y t4=.29,br=1.3;Wn arch(Vz zr,Y6 Vo=X7(N)X x4&&X7(3)Qq)u=yb[X7(x4)]R v=ye[u][X7(32)]Xl;if(X7(3)Qq&&nr[u]){v=u;u=mi[v][X7(Z nr[v],5))]V3 b=Wu+1,c=Xw X b+2>c Wf l=Z b,1+X7(tr)),q=Z N-c,1+X7(tr)Q2 X7(2))l=zo[u]X X7(2))q=zl[v]R a=b-l,d=c+q;if(a<0||d>N Wf d5=L{b+1,U2-4,Vb-5}),d6=Z{c-1,Ue+6,X1+5}Q2 d6<d5)H ll h8=Vl,h0=Z5[d]Jp[c],hd=Vr,h2=Yk[d]Jz[c]R Vc[d-1],i=a?K5-J9,j=d==N?N:U[d],f=U[b],t=J3-1];Zn kz=qb[i][f K8[t][j]+Q8;Zn sub=qb[i][x K8[u][f K8[t][v K8[y][j]V wh=br/zr;Y qg=0;bn::nq ym;J h=d5;h<=d6;h U8 k=U[h-1],z=U[h];Zn A=kz+qb[k][x K8[y][z],B0=sub+qb[k][z];qx m;Jm=b;m.j=c;Xt=d-1;Ws=S(A&J5(B0&Ys;Wt=S(A J6(B0 V5;Vt=(Z5[h]Jp[b])*hd-(Yk[h]Jz[b])*h8+(Yk[c]Jz[h])*h0-(Z5[c]Jp[h])*h2;Y jk=p7[Uy&4095]*wh;Y g5=Ws*Xk*Ve-Wt*2.e-6-Vt*J7+jk;if(g5+qa*Jq<=qg)W qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;E no=[]V0{H}R zf=Hg,p,w.zj(p),no)X zf==w.q0 Xb q2=Hg,p2,w.zj(p2),no)X q2==w.q0 Vs q6=U5,qf)+jk-qa*(zf+q2)X q6<=qg||!qp(s,p)||!qp(s,p2))W qg=q6;ym={m,h,zf+q2,q6,q6}C!ym.mid)H bn::tp(s,w,ym)Qy}Zs Drift{Xu lag[32]K;S at=We bt=-1;Y yo(Yd,S n,Y nu,S kx,Y uc,Y kf I u4=0,xg=at++%n;Xn Vo=X6],v=Xv(Q7);u4+=lag[xg][u]!=v;lag[xg][u]=v C at<=n)Q 1.;Y u5=(u4+.05*N)/(kx+.05*N)V cf=(N*(1.-exp(-uc*8192*n*.46/N))+.05*N)/(nu+.05*N)V rel=Xp u5/cf,.35,2.5)X bt<0)bt=rel;bt+=.17*(rel-bt)W2 pow(bt,kf);}}bv;Zs Purse{Y c K,p K,rz K,bb K;Zy jv(){X5(v7,N,rz);X5(vj,N,bb);X5(v7,N,c);X5(vj,N,p)W7 bw(){X5(rz,N,v7);X5(bb,N,vj)W7 g6(Yd Uh v1=.05;Y wj=.92;Y r3=.1;J i=1;i<N;i++Vo=Qw,v=X6];Zn q=Q8 V g7=(q&Ys*Wp-(q V5*X3;Y err=g7-c[u]-p[v]V d=v1*Xp err,-xv,xv)V r=.5;c[u]+=r*d+r3*v1*(rz[u]-c[u]);p[v]+=(1.-r)*d+r3*v1*(bb[v]-p[v]);}Y y=0;Xn){v7[i]=rz[i]+wj*(c[i]-rz Qo+y*.5;vj[i]=bb[i]+wj*(p[i]-bb Qo+y*.5;}}}ud;Zs Filter{Y ue=-0.9926;G mo(Yb,Y g5,Y z9,Y q1,Y zr,Y qf,Y mp,G paid,P qc&w,Y qa T g5+z9<mp-1.78*xv)H E jb=Vw T i<0||j==N)Q 0.;S x=X6],y=U[j];Zn q=qb[x][y]W2(Kr-(q&Ys*Wp+(q V5*X3)/xv;};Yi=Uj;Y d0=jb(a-1,b),d1=jb(K6,c),d2=jb(c-1,a)V h=L{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})V q=(g5+z9)/xv;Y z2=(0.37025)*(1.)+(0.1487)*(q1)+(1.2146)*(1./(zr*xv))+(0.09235)*(Kl z9/xv))+(0.4611)*(Z 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xp Vt*J7/xv,-1.,1.))+(-0.46725)*Qr(q1>=kr))V p0=jb(a-1,a),p1=jb(K6,b),p2=jb(c-1,c);z2+=(1.4348)*(L{p0,p1,p2}));z2-=(0.273175)+.9926;G bx=z2>=ue;ue=Xp ue+.0022*(bx-(.72*(.45+q1))*paid),-6.,2.)W2 bx;}}nw;Zs Shuttle{S p K,at K,m,bz K={},b3=0;ll A K={},he K={Jk jy{S v[9],n=0;ll o=0,h=0,c=0;Zy kz(K1){v[n++]=u;c+=o*J8;o+=hh[u];h+=J8;}}x;Zs ew{S g=0,e=0;ll mq=We ny=0;}t;S r4(Yo Ua a<0||a>=m?N:p[a]W7 xg(){Yj<m;i++Vo=p[i];at[u]=i;A[Q7]=A[i]+hh[u];he[Q7]=he[i]+J8;}U6)at[x.v[i]]=-1;}ew j6 Yf,P jy&y)P{K1=r4(a-1),v=r4(b)Qs b4=[&](P jy&r Kk r.n?qb[u][r.v[0]K8[r.v[r.n-1]][v]:Q8;}Qs z5=[&](P jy&r W1&z=xw.z5;Q r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[Xs;};Zn l=b4(x),r=b4(y)W2{t.g+S(l&J5(r&Ys,t.e+S(l J6(r V5,t.mq+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(he[m]-he[b]),t.ny+(xw.zk?z5(x)-z5(y):0.)}W7 yp Yf,P jy&y,P ew&v){Uq+a+x.n,p+b,(m-b)*Yw);U6)bz[p[a+i]=x.v[i]]=b3;m+=x.n-y.n;x=y;t=v;xg();}G d4(Vz zr,Y6){++b3;S root=x4&&X7(2)?Qj:X7(N)R xx=4;m=N;x=jy{};t={0,0,Vp,0.};X5(Vv,N,p);X5(Z5.data(),N+1,A);X5(Yk.data(),N+1,he)R jf=0;ew jl;jy Vf;Y xn=-1e12;Yu<4;j U8 xm=1+X7(xx),a=Xp root+1-xm+X7(xm),0,N-xm);jy y;Yj<xm;i++)y.kz(p[a+i]);ew v=j6(a,a+xm,y)V qv=Wp*v.g-Ke+v7[p
[a+xm-1]]+vj[p[a]]+.3*r.d8()/zr;if(qv>xn)xn=qv,Vf=y,jl=v,jf=a;}yp(jf,jf+Vf.n,Vf,jl)V z9=p7[Uy&4095]/zr;J q9=0;q9<16;q9 U8 u2=0,xn=m,f=x.v[0],l=x.v[x.n-1];U6 Vo=x.v[i]F a:zx[u])u2=L u2,at[a]+K4 b:xq[u]Ux at[b]>=0)xn=Z xn,at[b])C u2>xn+xx Wf qg=-1,yq=-1,gq=We qv=-1.e12,d7=0;ew v1,U0;jy uk;S cu=5;E zw=Yg g8,S Wr){jy y;J n=0;n<=xx;n U8 a=g8-Wr*n,b=a+n;if(Wh>m)Yx if(n Vo=p[Wr?a:K6]X bz[u]==b3)Yx if(Wr){y=jy{}F q=a;q<b;q++)y.kz(p[q])U9 y.kz(u)C a>xn||b<u2||(!q9&&!n))W ew v=j6(a,b,y)V bq=Wp*v.g-Ke+z9 X!n Uh jj=us(s.hg,Xk,Ve*v.g)-Ke+z9-(v.mq-Vp)*q5*qf;if(jj+w.za*qa<=d7||vn.at-vn.go[vn.xg(v.mq,s.Gi+v.g,s.Ei+v.e)]<=32 Xb d=0 X!w.zu){Xn Vo=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.qs(u,i)X h>8){d=w.q0;Yx}d+=w.zi[u]*h;}}jj-=qa*(d-w.za)X d!=w.q0&&jj>d7)d7=jj,yq=a,U0=v,gq=d;W}Y d=0 X!w.zu)U6 Vo=x.v[i],r5=a+i;d+=w.zi[u]*L{0,U2-r5-n,r5-Ue});}ll mq=t.mq+x.c+A[a]*x.h+(he[m]-he[b])*x.o+Z x.o*y.h,y.o*x.h)V z2=bq+v7[y.v[n-1]]+vj[y.v[0]]-J7*(mq-Vp)-qa*d;if(z2<-.54*xv)W z2+=.26*r.d8()/zr;if(z2>qv)qg=a,uk=y,qv=z2,v1=v;}};zw(jf,0)X u2<=xn)zw(u2,0),zw(xn,1);Yj<Z cu,jr[l]);i U8 a=at[uo[l*24+i]Xl]X a>=0)zw(a,1);}Yj<Z cu,nr[f]);i U8 b=at[mi[f][i]]X b>=0)zw(b+1,0)C yq>=0){yp(yq,yq,jy{},U0);X5(p,N,Vv);s.Gi+=U0.g;s.Ei+=U0.e;Vp=U0.mq;s.km();s.zt(0,Wd);qx h;h.c=Wd;w.ji(s,h,gq-w.za);vn.ks(s)Qy}if(qg<0)H jf=qg+x.n;yp(qg,qg+uk.n,uk,v1);}H}S r6(Vz q1,Y zr,Y6 T q1<.065||q1>.958)Q 0;Q d4(s,w,r,zr,V9);}}nz;Y0 g9(Zw,X2,Q4,Y bo=Vj,Y mu0=Ju T bo>.5&&N>=50)ko(Wk);ud.jv();xw.jd()V uf=.12;Xr r7=0.11,b5=1,b6=0.982,CH=0.059,fade=.058;Vk ml=1,qo=4,wf=6;Xr ea=1.82,t5=.35,pEnd=0.747;nf=2;rf=.6;Y qq=1./pn;j7=29000/(qq*100+.002);Vx){xc[i]=0;Yu<N;++j)p5[Uo=S(j7*(qq*sv(K9)-Jl(K9)));}j7*=q5;Xr r8=0.874,fx=1.4,rho=.27,vi=.05;Y bt=-1;S eb K;Xn)eb[X6]]=Xv(Q7)R yr=8;Vk r9=256;cg=1.18;uy=1;rj=7;ch=5;if(N>=50)for(Y&d:ux Uh u=(Y5(1048576)+.5)/1048576.;d=-log(-log(u));}m8=.82;f3=.34;f4=.7;xv=Xy;yg=12;wm=1.63;ck=30;f5=5;kr=.039;Xr ec=0.76,ha=1,n5=1.5;Vk fk=8;m9=.30;p8=3;Xr lose=2.52;gk=f5;if(gk&&N>=50)z3()V qu=0;Xr ramp=lose*1.875,cv=.018;Vk liftR=7;wl=4;yf=6;fu=4;fv=GAP;Yj<4096;i++)p7[i]=-log((i+.5)/4096.);e3=13;ya=4;fr=2;GAP=6;ft=6;e4=1.5;kg=.06;e8=.05;P G b7=N>=20,q8=bo>0.5;if(q8){X8=qj.jf=0;Vm(zl,N,1);Vm(zo,N,1);}Y zn=0.001+38.0*Z 0.01,Xk)V T0=b7?zn*(q8?0.38:0.135):bo*pz(s,qw,1)V Tend=b7?zn*0.055:T0*1e-4;Y zr=Vj/T0,adj=Ju;long ze=We zb=Zq,ed=Vj/L 1e-9,qi-zb);Vh long zz=0,zh=0;qc ju;qd peak;Y xn=-Z9 R b4=0 Zi P E&ke:xq)b4+=S(ke Z3);P Zn qe=N<50?0u:(4*b4<N?6:13);Vk fq=15-ml;if(qe)fp(qe);G v5=W9&&Vp<=B;if(v5){Vm(ju.zi,N,4);ju.jd(s);ju.zu=Yv Wo if(U2||Ue!=Wd)ju.zu=Zl}Y ys=Vj;S z6=0;Xr m3=(W9)?k7(s):Ju;Y qa=Ju,qf=Vj;E k9=[&](){v5=Zl if(!Qa)Q;E p=ja(U)X q3(p)&&zy(p)<=B)s.jd(p);Yl s=xs;Qa=0;Vh}R yt=0,mid0=0,late0=We u6=.625;Y ts=.385;constexpr Y sens=.92,b8=1.1,b9=.28;Y7 tau=15;M bn n6;RNG db(qw.s^0xabb195c18ULL);RNG grow(qw.s^0xc0371793ULL)Zi;;zh++T(zh&255)Qq Uh t=Zq;gl=1+p8+S(zh>>10)Je*ed;qu=q1;eu.uw=q1;yg=q1<.44?12:12;yr=q1<.42?10:11;fr=3+(q1<.45?-1:1)*Qu(v5&&q1>=ts&&q1<.956&&!(zh&16383)){ts+=.25;uf=q1;ud.bw();g3(s,ju,qe);xe.xg();ud.jv();xn=-1e20;E dd=[](E ke I kq K;Vm(kq,N,-1);Xn)if(ke[i]>=0)kq[ke[i]]=i;X5(kq,N,ke);};dd(eb);Ye<Z tau,bv.at)Km dd(bv.lag[k])C v5&&q1>=uf){uf=q1+.052;if(q1>=.12&&q1<.959)xw.ji(s,q1);Yl xw.zk=0. C v5&&!(zh&2047)){zz+=nz.r6(s,ju,grow,q1,zr,V9)C v5&&q1>=t4&&!(zh&(u3-1)))Yu<L 1,256/u3);j++)zz+=arch
(s,ju,qw,zr,V9)X v5&&n6.ml&&q1>=n6.zb&&q1<.982&&!(zh&(n6.rw-1))&&n6.rx(s,ju,db,zr,V9))++zz;if(W9&&q1>=.08+xp.pr*.15)xp.ji(s)X W9&&!(zh&16383))v0.yo(s,q1)X W9 T!Hb&&q1>=wp.qm){ud.bw();ko(Xk);k6(Ht);ud.jv();}wp.gg(s,q1)C W9&&q1>=u6&&q1<.975&&!U4){u6+=.085;qd b=xs;Y f=xt;wp.tj(b,qi,J0,Hb-960)Q2 xt>f+V7&&xt-s.h7()+qa*Qa>(qf-1)*(xs.qr-Vp)*q5){s=xs;if(v5){Qa=0;ju.jd(s);}}Xd N>=20&&(zh&16383)Qq T!zh||(zh&Xo==0)ki(s);pw(s)C qe T q1>=.03 T!(zh&4095))ud.g6(s)C Kp)vk(s,qw)X q8&&(zh&4095)Qq Uh f=s.h7(Q2 f>xn){peak=s;xn=f C(zh&(xe.js?32767:Xo)Qq T xe.js&&X8==16 T!(yt%8))qj.jf=12+late0++%4;Xi!(yt%2))qj.jf=6+mid0++%6;Yl qj.jf=yt/2%6;}yt++;qj.gg(peak);xe.xg();xn=-Z9;}Xd(zh&511)Qq Vo=U1 zh>>8)%N);fm(s,u);fm(s,(u+1)%N);wk(s,u);wk(s,(u+1)%N);fo(u,qe);fo((u+1)%N,qe)C q8)qf=Vj+t5*m3*L Ju,Vj-q1/pEnd);Xi mu0>Ju)qf=Vj+mu0*L Ju,Vj-1.2*q1)C v5 Uh u=q1/b6;if(u>=Vj)k9();Yl{if(zh&&!Qa)++z6;if(zh&&Kp){ys=Xp ys*exp(.10*(CH*.18-z6/32.0)),.04,4.0);z6=0 X!ju.zu&&(zh Xl)Qq)ju.gh(s);}qa=zn*.075*.25*ys*pow(2.0/.075,u*u);}Xd b7&&zh&&Kp Uh rate=(zz-ze)/8192.0;Y decay=qe&&q8?fade:0.01;Y uc=ea*(qe?1.2:Vj)*(q8?0.019:0.003)*pow(decay,q1*(1+r7*(1-q1))*b5)R yu=0;Xn I&h=eb[X6]],v=Xv(Q7);yu+=h!=v;h=v;}Y nu=N*(1-exp(-fx*uc*8192/N))V u5=yu/(nu+.02)X W9){u5*=v0.wq;if(q1>=b9)u5*=b8*bv.yo(s,tau,nu,yu,uc,sens)C bt<0)bt=u5;bt+=(u5-bt)*rho;Y v1=Xp-vi*log(.025+r8*bt+(1-r8)*rate/(uc+1e-6)),-.06,.06);adj=Xp adj+v1,-1.8,Vj);ze=zz;}zr=Vj/(T0*pow(Tend/T0,q1)*exp(adj));}vl=wm/zr;qx m;Y x5=-Qu(qe&&zh%r9==0 T!f2(Wi,zr,qf,v5?qa:0,x5))W}Xi qe&&(qw.s>>60)<(Zn)ml T!((qw.s&7)?rg(Wi,qo,wf):four(Wi,qo,wf)))W}Xi qe&&U1 qw.s>>60))<ml+fq T V0(qw.s>>48&15)<yr T!fan(Wi,zr,V9*Z 10,Qa),x5))W}Xi!re(Wi))W}Xi!j6(Wi,qe)Vs d=U5,qf)X v5){d+=xw.kz(Xx R jt=ju.zj(m)V z9=Jg;E df=[&]Qr mp T V4||qu<cv)Q;Y wu=z9*(lose+qu*qu*ramp)X qu>=kr+.01&&d+wu<=mp&&U1 qw.s>>34)&15)<fk T d+wu+n5*xv<=mp&&d+z9+1.78*xv<=mp)Q;E jb=[&]Yf T Wh>=N)Q 0.;S Vc[b]Ja]W2 Kr-(e&Ys*Wp+(e V5*X3;}V d7=L{jb(D-1,Uu),jb(Xt,D),jb(Uu-1,Uj)});wu=ha*wu+ec*d7 C nw.mo(s,m,d,z9,qu,zr,qf,mp,d+wu>mp,ju,qa)&&qp(Xx){q7=qu>=kr?yg:J2(x6(s,ju,m,d+z9,V9,q7)){vn.ks(s);++zz X!Qa)Vh}}}X d+z9+qa*jt<=0){df(0);W}E xu=Yg x Kk d+z9<=qa*x;}R q6=ju.zq(s,m,jt,xu)X q6==qc::q0||xu(q6)T!V4&&qu>=cv I z0=U[D],z1=U[Uu]R gq=ju.zu?0:ju.qy[D]*ju.qs(z0,D+Uj-Uu)+ju.qy[Uu]*ju.qs(z1,D);df(qa*(gq-jt));}W}if(vn.ta(s,m,d+z9-qa*q6)Um!(V4==2?wg(Xx:V4?jq(Xx:qp(Xx)T!V4&&S(qw.s>>50&15)<liftR&&lift(s,m,ju,z9,V9,qw)){zz++X!Qa)Vh}W Xd!V4){G done=Zl if(qu>=kr&&qu<=.953&&d<qa*q6){q7=yg;done=x6(s,ju,m,qa*q6,V9,q7)C!done)vm(s,ju,m,q6)U9{xd(Xx;ju.ji(s,m,q6);}vn.ks(s)U9{if(d<0&&d+(Jg)<=0 Um!jg(Xx)W xd(Xx;}zz++X!Qa&&(d>0||v5||qf!=Vj)&&Vp<=B)Vh}ud.bw();k9();Vh x4=0;}M uint16_t jz W3;Xj zm=0;Y0 up(T!Hb){zm=0;Q;}Vx)memset(jz[i],0,Jh(uint16_t)*N)F r=0;r<Hb;++r){P Xe*ke=wp.p[r];Ye+1<Qd)jz[ke[k]][ke[Uc]++;}zm=Hb;}Q3 j2 Yf T Wh<0||a>=N||b>=N||!zm)Q Ju;Q Z Vj,Y(jz[a][b])/zm);}LX Zs Band{using t8=Zp;Zs vp{t8 a,b;vp operator&(vp x Ua{a&x.a,b&x.b};}vp operator|(vp x Ua{a|x.a,b|x.b}W7 t3(Qt){Hh|=Up(k&63)W7 del(Qt){Hh&=~(Up(k&63))V3 Vf(Ua a?Y8(a):64+Y8(b)V3 pop(T a I i=Y8(a);a&=a-1;Q i V3 i=Y8(b)+64;b&=K6;Q i;}G has(Qt Ua(Hh>>(k&63))&1 V3 qk(Ua Jw(a)+Jw(b);}operator G(Ua a||b;}};M vp qt(S i Kk{i<64?(Up i)-1:W5,i<=64?0ULL:(Up(i-64))-1};}M Y7 hl=128,he=1<<16,hf=1024,h9=24;Zs Job{S at,to,dh,t6,kc,ze,xm,qi;ll o,p;vp zx,ee;Jk Line{vp y2,et;S
tm,ze;Zn hash;Y qv;Jk Ed{Y g5,f;Zn code;S src;Xu vq;Jk Back{Xu ef,vq;}R qo=244,mr=15,xx=112,t7=6;Y x7=1.;Y rc=0.188,wt=.044,dj=.24,disp=.12;S ms[hf*(h9+8)]V eg=.11,bins=126;Y dk[4096]V eh=.1,mix=1.37,yr=0.81,grip=1;S brk K={}R tries=5,land=2;Y n7=1.04,dl=.6,wide=1.4;Qe>mo(J4 I n=Z{N,126,xx/2+Y5(xx)}Q2 Wb>=yr I zb=Y5(N-n+1)X Y5(5)Qq)zb=Y5(2)?0:N-n;Vm(brk,N,1)W2{zb,zb+n}V3 qk=Z land,(n+10)/11)V jw=Xy,dm K,vw K;S va K,vo[2]R zf=N,q2 Qn i=1;i<N;i U8 a=Qw,b=X6]V ev=sv(Uv*Xk-Jl(Uv;dm[i]=(ev-grip*(v7[a]+vj[b]))/jw+mix*(zm?j2(Uv:xp.zk(Uv);va[i-1]=i;}dm[0]=.5;Y g=1.e6;S Vf=Y5(N),Xc=Y5(N)F r=0;r<tries;r U8 i=1+Y5(Wd),a=Qw R ex=Z jr[a],14)X!ex Xb u=zd[a][Y5(ex)]R j=Wu X!j||abs(j-i)<n/6||abs(j-i)>dl*N Vs b=dm[i]+dm[j]+(v7[a]+vj[u]-sv(a,u)*Xk+Jl(a,u))/jw;if(b<g)Vf=i,Xc=j,g=b;}vo[0]=Vf;vo[1]=Xc;Y fuzz=eh*(.5+Wb)V w=wide*Z N,L n,S(n*(1+Wb))))F i=1;i<N;++i I d=N;Yu<qk;j++)d=Z d,abs(i-vo[j]))V z=(d*qk-.42*n)/w;Y near=z;vw[i]=near+n7*dm[i]-fuzz*ux[X4 Xl];brk[i-1]=0;}Uf(va,va+n-1,va+Wd,[&]Wg vw[a]<vw[b];});Ye<n-1;k U8 i=va[k];zf=Z i,zf);q2=L i,q2);brk[i-1]=1;}zf=J0,zf-1);q2=Z N,q2+1)X zf<n/6)zf=J2(N-q2<n/6)q2=N;Q{zf,q2}V3 kv=0,tab[he]={},loc[he],own K,j3[hl],xh;Zn z2[hl]V qv[hl][hl],dn[hl],kg[hl],z7,jw;ll po[hl],pp[hl]R pi[hl];Job vq[hl];Ed wb[hf*(h9+8)];Line Xf[hf],u1[hf];Back cw[hl][hf];Band(){RNG gen(212733)Zi E&x:z2)x=gen.qm();}Y w Yf)P{Zj e=qb[a][b]W2(e&Ys*z7-(e V5*X3 W7 n8(J4,S l,S r,G u9){jw=Xy;z7=Xk*Ve;S m=0;Vm(own,N,-K4 i=l;i<r;I j=Q7;Yt j<r&&!brk[j-1])++j;Job&z=vq[m++];z.at=i;z.to=j;i=j;}xh=m;if(u9)Ji(vq,vq+m);po[0]=pp[0]=pi[0]=0;Yj<m;i++W1&z=vq[i]R a=z.at,b=z.to;S u2=0,xn=N;Ub Vo=Y4;own[u]=i;u2=L u2,U2-k+a);xn=Z xn,Ue-k+a);}z.xm=b-a;z.dh=u9?r-xn-z.xm:u2-l;z.t6=u9?r-u2-z.xm:xn-l;z.o=Vl;z.p=Vr X u9)V2(z.o,z.p);z.kc=U[u9?K6:a];z.ze=U[u9?a:K6];po[Q7]=po[i]+z.o;pp[Q7]=pp[i]+z.p;pi[Q7]=pi[i]+z.xm;j3[i]=i;}sort(j3,j3+m,Vw Kk vq[i].t6<vq[j].t6;});Yj<m;i++)vq[j3[i]].qi=i;S zj=l?U[l-J9,qm=r<N?U[r]:N;vq[m].ze=u9?qm:zj;vq[m].kc=u9?zj:qm;E ej=[&]Wg u9?w(b,a):w(Uv;}F a=0;a<=m;a++Vo=vq[a].ze,b=a==m?0:a+1,v=vq[b].kc;Y z=ej(Wa;kg[b]=z;dn[a]=(u==N||v==N)?z*.5:((1-dj)*.5*(z+(u9?vj[u]-v7[v]:v7[u]-vj[v]))+dj*(u9?vj[u]:v7[u]));}Yj<=m;i++){Job&d=vq[i];d.ee={};d.zx={}X i<m)Yr=d.at;k<d.to;k U8 v=Y4 F a:(u9?xq[v]:zx[v])Ux own[a]>=0&&own[a]!=i)d.zx.t3(own[a]);}Y jp[h9]R nn=0,ind[h9]R k=i==m?0:Q7;Yu<=m;j++Uh zq=ej(d.ze,vq[j].kc)-kg[j]+dn[j?j-1:m]-dn[i];qv[Uo=zq/jw;if(zm&&j!=m&&j!=i&&j!=k Uh ns=u9?j2(vq[j].kc,d.ze):j2(d.ze,vq[j].kc)X ns>0.01)zq+=0.12*jw*ns C j==m||j==i||j==k Vs z=zq-disp*jw*(.014*abs(pi[k]-pi[j])+.2*Z 4,L{0,vq[j].dh-pi[k],pi[k]-vq[j].t6}))Q2 nn==mr&&jp[nn-1]>=z Xb t=Z nn,mr-1);Yt t&&jp Ko<z)jp[t]=jp Ko,ind[t]=ind Ko,--t;jp[t]=z;ind[t]=j;nn=Z nn+1,mr);}Yu<nn;j++)d.ee.t3(ind[j]);}}Zy nf(Zw,X2,S l,S r,G u9,Y kp){n8(s,qw,l,r,u9)R m=xh;Line*x=Xf,*y=u1;x[0]={qt(m),qt(m),0,m,0,0}R n=1,qg=-1,ix=We xn=1.e-12,u2=-1.;S wv=0,id0=-1;Y ev=rc*jw*(.4+1.2*Wb),eta=wt*jw*1.7*Wb V nk=x7*q5/jw;ev/=jw;eta/=jw;Yj<4096;i++)dk[i]=eta*ux[X4 Xl];Ye<m&&n;k++Hm S ex=0;kv++R yv[256]={}V floor=u2-eg;vp dq={~qt(k+1).a&qt(m).a,~qt(k+1).b&qt(m).b}F j=0;j<n;j++W1&t=x[j];vp a=t.y2;S w=j3[t.et.Vf()],yw=vq[w].t6,at=t.tm;if(yw<at Xb v=t.ze;vp u0={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u0.qk();vp vb=(u0|vq[v].ee)&a;S kn=u0.Vf(Q2 kn+1<m&&a.has(kn+1))vb.t3(kn+1)X yw==at)vb={},vb.t3(w);Yt vb I i=vb.pop()Qs&z=vq[i]X
z.dh>at||z.t6<at||(i!=w&&yw<at+z.xm)||(z.zx&a)Xb g=gaps+S(i&&a.has(i-1))+S(a.has(Q7))-Qu(g>t7)W ll hk=J2(i!=kn){vp b=a&qt(i);Yt b Vo=b.Vf()R e;if(u<64){t8 kk=(~b.a)&(W5<<u)X kk){e=Y8(kk);b.a&=(W5<<e)U9{e=64;b.a=0;}}Yl{t8 kk=(~b.b)&(W5<<(u-64));e=64+Y8(kk);b.b&=(W5<<(e-64));}hk+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qv+qv[v][i]-hk*nk;vp bh=a;bh.del(i)X bh.a==dq.a&&bh.b==dq.b Uh qr=d+qv[i][Uc X qr>xn)xn=qr,qg=k,wv=j,id0=i;}Zn h=t.hash^z2[i]R b=(h+z2[i]*13585u)W4;Y fit=d-ev*g+dk[X4&4095]X fit<floor&&n>qo/2&&h!=0 Xb e;if(tab[b]==kv&&wb[loc[b]].code==h&&wb[loc[b]].vq==i){e=loc[b]X d<=wb[e].g5)W yv[ms[e]]--U9 tab[b]=kv,loc[b]=e=ex++R bin=84+S(Xp(fit-u2)*bins,-84.,171.));yv[bin]++;ms[e]=bin;wb[e]={d,fit,h,j,(Xu)i};}}S t7=qo,vr=255;Yt vr>0&&t7>yv[vr])t7-=yv[vr--]X ex>=qo)u2+=(vr-84)/bins;Yl u2=L-2.5,u2-.2);n=0;Yz<ex&&n<qo;a U8 b=ms[a]X b<vr||(b==vr&&--t7<0)Xb j=n++Qs&c=wb[a]R i=c.vq;E&z=vq[i]Qs&t=y[j];t=x[c.src];cw[k][j]={(Xu)c.src,(Xu)i};t.qv=c.g5;t.y2.del(i);t.et.del(z.qi);t.tm+=z.xm;t.ze=i;t.hash=c.code;}V2(x,y)C qg>=0 I ids[hl];ids[qg]=id0;ix=wv;Yr=qg-1;k>=0;k--W1 z=cw[k][ix];ids[k]=z.vq;ix=z.ef;}E p=U;Yo=u9?r-pi[qg+1]:l;Ye<=qg;k++W1&z=vq[ids[u9?qg-k:k]]F j=z.at;j<z.to;j++)p[a++]=U[j]C!q3(p))Q;if(zy(p)>B)x7=Z 32.,x7*1.35);Yl{x7=L 1.,x7*.91)X w6(p)>s.h7()+1.e-12)s.jd(p),Vh}}}Zy tp(Zw,X2,Y kp){Yt Zq<kp W1[l,r]=mo(s,qw)R a=r-l;nf(s,qw,l,l+a,Y5(2),kp);}}};Y0 ds(Zw,Q4){O>u7(N),ww(N);G vc=Yv Yt vc&&Zq<qi){vc=Zl Yz<N&&Zq<qi;a++)J xm=1;xm<=4;xm++)J dir=0;dir<2;dir++)J d=1;d<N;d++){qx m;V4=J2(dir==0){Jm=a+xm;Xt=Uu+d-1 U9{Uu=a;Xt=a+xm-1;D=a-d C D<0||Xt>=N||Uu>Xt)Yx je(Xx X U5)>V7&&jg(Xx){xd(Xx;vc=Yv}Xd Hc)Yx Vx I fs=N,lp=-1;Wc:xq[X6]])fs=Z fs,Xw)F u:zx[X6]])lp=L lp,Wu);u7[i]=fs;ww[i]=lp;}Yz+2<N&&Zq<qi;++a I x=K5],cMax=Z{Wd,hi[x],u7[a]-1})F c=a+2;c<=cMax;++c I y=J3]X lo[y]>a||ww[c]>=a)W qx m{};V4=1;Jm=-1;Xt=c;uu(Xx X U5)>V7&&k4(Xx){xd(Xx;vc=Yv Yx}}}}Vh}Y0 x0(qd&x8,Uw&x3){qd x9;x9.jd(x3);G dt=x8.qr>B?x9.qr<x8.qr:x9.qr<=B&&x9.h7()>x8.h7()+V7;if(dt&&q3(x3)){x8=Q6(x9);ql(x8);}Jj wx(Zw,X2,S zf,S q2,Y kw){Zs cx{O>vd,wy;Zh<ll>xy{0};}xl[2];O>cy(N,-1),jp(N,0)R zg=0;Vk d4=1+Y5(6)F k=zf;k<q2;I kp=Z q2,k+1+Y5(d4))Zi;k<kp;++k Jy=Y4;cx&c=xl[zg];cy[v]=zg;c.vd.W0;jp[v]=S(c.vd Z3);c.xy.Zk c.xy.Wr()+U3);}zg^=1 C Qg.Y9)Q;J d=0;d<2;++d)Wc:xl[d].vd I yx=0;Uz Ux cy[u]==1-d)yx=L yx,jp[u]);xl[d].wy.Zk yx);}Vk n0=Kb Z3,n1=Qg Z3,ug=2*(n1+1);Xr q4=-1e100;J1>dp((n0+1)*ug,q4);Zh<Zn char>z4(dp Z3,0);Vk zj=Xv(zf-1),u1=Xv(q2);Xr mt=Wk;E ej=Yg u,Un mt*sv(Wa Vq(Wa;};dp[0]=dp[1]=0;Yj<=n0;++i)Yu<=n1;++j I xz=i*ug+2*j,k=zf+i+j;if(dp[xz]==q4&&dp[xz+1]==q4 Xb prev0=i?Kb[i-1]:zj,prev1=j?Qg[j-1]:zj;ll y3=L0+Z5[zf]+xl[0].xy[i]+xl[1].xy[j]F d=0;d<2;++d I h=d?j:i,other=d?i:j;P cx&c=xl[d]X h==S(c.vd Z3)||c.wy[h]>other Xb v=c.vd[h]X k<Vb||k>X1 Vs f0=dp[xz]+ej(prev0,v),f1=dp[xz+1]+ej(prev1,v)R v3=d?xz+3:xz+ug;dp[v3]=L f0,f1)-kw*Y(y3*Ul)/B;z4[v3]=f1>f0;}}S i=n0,j=n1,r5=i*ug+2*j;S d=dp[r5+1]+ej(Qg.Wr(),u1)>dp[r5]+ej(Kb.Wr(),u1);O>p=U;Yr=q2-1;k>=zf;--k I kq=z4[i*ug+2*j+d];Qb=d?Qg[--j]:Kb[--i];d=kq;}x0(s,p);Jj j4(Zw,X2,S qo,S ek,Y kw,Q4){Zs el{S Jx,U0,uh,mu;ll xy,qf;};Zh<el>xh;O>wv(N)Vd I b=Z N,a+1+Y5(ek));el u{a,b,0,N,Vl,Vr}F h=a;h<b;++h Jy=U[h];wv[v]=xh Z3;u.uh=L u.uh,Vb-(h-a));u.mu=Z u.mu,X1-(h-a));}xh.Zk u);a=b;}Vk n=xh Z3;qo=Z qo,n);Vk tt=1<<(qo-1),xx=2*qo,jm=tt*xx;Xr q4=-1e100;O>dw(n*qo,0)F Xf=0;Xf<n;
++Xf)Ka<qo&&Xf+t<n;++t){P el&u=xh[Xf+t]F h=u.Jx;h<u.U0;++h)J p:zx[U[h]]I np=wv[p]X np>=Xf&&np!=Xf+t)dw[Xf*qo+t]|=1<<(np-Xf);}}Xr z7=Wk;J1>bc(n*(4*qo+1))F a=0;a<n;++a)J b=J0,a-2*qo);b<Z n,a+2*qo+1);++b I x=U[xh[a].U0-1],y=U[xh[b].Jx];bc[a*(4*qo+1)+2*qo+b-a]=z7*sv(x,y)Vq(x,y);}J1>dp(jm,q4),qm(jm);Zh<Zn Xu>Wr((n+1)*jm);O>qk(tt),yy(1<<qo)F m=1;m<tt;++m)qk[m]=qk[m>>1]+(m&K4 m=1;m<(1<<qo);++m)yy[m]=(m&1)?1+yy[m>>1]:0;dp[qo-1]Qn kj=0;kj<n;++kj T(kj&7)Qq&&Hc)Q;fill(qm.Z0,qm.Ut,q4)F m=0;m<tt;++m I Xf=kj-qk[m]X Xf<0||Xf>=n Xb j5=m<<Qu(n-Xf<qo&&(j5>>(n-Xf))Xb qz=xh[Xf].Jx;ll y3=L0+Z5[qz]F kk=j5;kk;kk&=kk-1){P E&u=xh[Xf+Vn(kk)];qz+=u.U0-u.Jx;y3+=u.xy V3 j8=((1<<Z qo,n-Xf))-1)&~j5 Zi;j8;j8&=j8-1 I t=Vn(j8),b=Xf+t X(dw[Xf*qo+t]&~j5)||qz<xh[b].uh||qz>xh[b].mu Xb wz=j5|(1<<t),kh=yy[wz],v3=(wz>>(kh+1))*xx+qo+t-kh;Y qg=q4;S kg Qn z=0;z<xx;++z Uh vw=dp[m*xx+z]X vw==q4)W Yo=Xf+z-qo;if(a>=0)vw+=bc[a*(4*qo+1)+2*qo+b-a]X vw>qg){qg=vw;kg=m*xx+z;}Xd qg==q4)W qg-=kw*Y(y3*xh[b].qf)/B;if(qg>qm[v3]){qm[v3]=qg;Wr[(kj+1)*jm+v3]=kg;}}}dp.V2(qm)V3 z=max_element(dp.Z0,dp.Z0+xx)-dp.Z0 X dp[z]==q4)Q;O>p(N)R U0=N;J kj=n;kj>0;--kj I Xf=kj-qk[z/xx],np=Xf+z%xx-qo;P E&u=xh[np];U0-=u.U0-u.Jx Q5(W8+u.Jx,W8+u.U0,p.Z0+U0);z=Wr[kj*jm+z];}x0(s,p);Jj w0(Zw T N>18||Vp<=B)Q;Vk Jv=1<<N;Zh<ll>y3(Jv,L0),qg(Jv,B+1);Zh<Zn char>z4(Jv);O>yx(N,0)Qc)J p:zx[v])yx[v]|=1<<p;qg[0]Qn zv=0;zv<Jv;++zv T zv)y3[zv]=y3[zv&(zv-1)]+hh[Vn(zv)]X qg[zv]>B Xb qz=Kz(zv)F zf=(Jv-1)^zv;zf;zf&=zf-1 Jy=Vn(zf)X(yx[v]&~zv)||qz<Vb||qz>X1)W ll qr=qg[zv]+y3[zv]*Ul+U3*ty[v]R v3=zv|(1<<v)X qr<qg[v3]){qg[v3]=qr;z4[v3]=v;}}Xd qg.Wr()<=B){O>p(N)R zv=Jv-1;Yr=Wd;k>=0;--k){Qb=z4[zv];zv^=1<<Qb;}s.jd(p);Vh}}CW Wn w1(Zw,Q4){O>x3(N),yx(N)Qc)Uz)yx[v]|=1<<u;Zn em=0;G yz=Zl E ez=[&](E&&self,Qt,S zv,ll y3,ll qr,Y g,Y e)->Zy{if((++em&4095)Qq&&Hc)yz=Yv if(yz||qr>B)Q;if(k==N Uh f=w4(g)-Y(qr)/B-0.002*e;if(f>xt){s.jd(x3);Vh}Q;}Vu Ux!(zv&(1<<v))&&X1<k)Q;Vu T(zv&(1<<v))||(yx[v]&~zv)||Vb>k Xb ze=k?x3[k-1]:-1;x3[k]=v;self(self,k+1,zv|(1<<v),y3+U3,qr+Ul*y3+ty[v]*U3,g+sv(Hd,e+rv(Hd);}};ez(ez,0,0,L0,0,0,0)W2!yz;Jj uq(Zw,Q4 T N<=10||Hc)Q;Zh<O>>hk(N+1);Zh<ll>tu(N+1,L0)R en=0;Ye<=Qd){Vu T X1<k)tu[k]+=U3;Xi Vb<k&&X1>=k)hk[k].W0;}en=L en,V0 hk[k]Z3)X en>20)Q;}Zh<O>>ui(N+1,O>(N,-1));Ye<=Qd)J Qf<V0 hk[k]Z3;++b)ui[k][hk[k][b]]=b;E w2=[&]Qr z7,Y qf)->O>{Zs St{Zj zv;Xe ze;Y vw;S z4;};Zh<Zh<pair<Xe,Xe>>>vy(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,Ju,-1});Y7 dx=1<<20,mv=24000;Zh<Zp>dy(dx,W5);O>eo(dx,-1),pc;pc.reserve(16384);Ye<Qd T(k&7)Qq&&Hc)Q{}R vz=0,j9=-1;O>elig;Vu)if(Vb<=k&&X1>=k){elig.W0 X X1==k T ui[k][v]>=0)vz|=1<<ui[k][v];Yl j9=v;}}S szK=V0 hk[k]Z3,tv[22]F Qf<szK;++b)tv[b]=ui[Uc[hk[k][b]];Zs EI{S v,ob,nb;Zj n9;};Zh<EI>einf;Wc:elig){G blk=Zl Zj n9=0;Uz T Ue<k Xb bu=ui[k][u]X bu>=0)n9|=1u<<bu;Yl{blk=Yv Yx}Xd!blk)einf.Zk{v,ui[k][v],ui[Uc[v],n9});}E&curL=lay[k&1]Qs&ve=lay[!(k&1)];ve.clear()F qz:pc){dy[qz]=W5;eo[qz]=-1;}pc.clear()F si=0;si<V0 curL Z3;++si){P St&st=curL[si];Zj cz=Wz vz&~st.zv;S c2=Kz(cz)+(j9>=0?1:0)X c2>1)W ll y3=tu[k];Zj mm=st.zv,proj=0;Yt mm I b=Vn(mm);mm&=mm-1;y3+=hh[hk[k][b]]R nb=tv[b]X nb>=0)proj|=1u<<nb;}for(P E&ei:einf Jy=ei.v;if(ei.ob>=0&&((st.zv>>ei.ob)&1u)Um c2==1 T j9>=0 T v!=j9)W}Xi ei.ob<0||!((cz>>ei.ob)&1u))W Xd(ei.n9&~st.zv)!=0)W Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)V lk=st.ze>=0?(z7*sv(st.Hd Vq(st.Hd):Ju;Y nv=st.vw+lk-qf*Y(y3*Ul+
U3*ty[v])*q5;Zp z2=((Zp)nm<<10)|(Zp)(v+1)R h=U1 z2*Jo)>>(64-20));Yt dy[h]!=W5&&dy[h]!=z2)h=(h+1)&(dx-1)X dy[h]==W5){dy[h]=z2;eo[h]=V0 ve Z3;pc.Zk h);ve.Zk{nm,(Xe)v,nv,si})U9{S ix=eo[h]X nv>ve[ix].vw){ve[ix].vw=nv;ve[ix].z4=si;}}}Xd ve.Y9)Q{}X ve Z3>mv){Uf(ve.Z0,ve.Z0+mv,ve.Ut,[](P St&a,P St&b Kk a.vw>b.vw;});ve.V1(mv);}vy[Uc.reserve(ve Z3)Zi E&v:ve)vy[Uc.emplace_back(v.ze,v.z4);}E&fin=lay[N&1]X fin.Y9)Q{}R bi Qn i=1;i<V0 fin Z3;++i)if(fin[i].vw>fin[bi].vw)bi=i;O>ord(N)R ci=bi;Yr=N;k>=1;--k){ord[k-1]=vy[k][ci].Vf;ci=vy[k][ci].Xc;K0 ord;}V qf=Vj;J it=0;it<5&&Zq<qi;++it Uh z7=Vj/L Vj,vg+(U4?s.hg:xs.hg))Qs p=w2(z7,qf)X p.Y9)Yx ll c=zy(p)V dz=xt;x0(s,p)X c>B)qf=Z 1e6,qf*2.5+0.5);Xi qf>Vj)qf=L Vj,0.5*(Vj+qf));Xi it>=1&&fabs(xt-dz)<V7)Yx}}S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xr TL=atof(envs("ROUTE_TL","4.75"));RNG qw(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);d9();N Wv;L0=zs();B=zs();Qv.V1(N);hh.V1(N);jo.V1(N);ty.V1(N);vg=0;Xn){Qv[i]=t9();hh[i]=zs();jo[i]=zs();ty[i]=zs();vg+=Qv[i];pd+=jo[i]*L0+hh[i]*ty[i];}SR.assign(Zt)N*N,0)Jn[i]=Z ur(),100000u)Jn[i]|=Z ur(),1000u)<<17;S hl Wv;xq.Ui,{});zx.Ui,{})F e=0;e<hl;e++Vo Wv-1,v Wv-1;xq[u].W0;zx[v].Zk u);}lo.V1(N);hi.V1(N);Xn){lo[i]Wv-1;hi[i]Wv-1;}h3=vg+100.0*(Wd);q5=Vj/Qr)B;vh();Xn)fa[i]={S(hh Qo,Jf}V tw=0;Yz<N;a++Uh m Qn Qf<N;b++)m=L m,sv(Uv);tw+=m;}pn=L Vj,vg+0.7*tw);e2=.15;me();ko(Vj/pn);xf();Kq>kd;O>ep=kl([](S,Un zp(v);}Q2 ep.Y9||!q3(ep)){X9 none(N,0);ep.clear();nd(none,0,&ep);}He"edf",ep}Q2 N>1)He"sidney",ja(y6(Z TL*0.14,Zq+0.55)))}Q2 N>1)He"nn",kl([](S ze,Un ze<0?1e-9*zp(v):ff(Hd;})})V jc=J2(N>1&&N<=600)He"cc",ja(ps(jc))}Q2 N>10)w9(kd,qw,TL*0.13);qd k3;G er=Zl Y u8=-Z9;ll xa=numeric_limits<ll>::L)Zi E&[name,p]:kd T!q3(p))W ll c=zy(p)V f=w6(p);G es=!er||(c<=B&&(xa>B||f>u8))||(c>B&&xa>B&&c<xa)X es){k3.jd(p);er=Yv u8=f;xa=c;}Xd!er T!q3(ep))Q 1;k3.jd(ep);}ql(k3);G exact=N<=10&&w1(k3,TL*0.8)X N>=2&&!exact){w0(k3);uq(k3,Z TL*0.25,Zq+0.45)Q2 k3.qr>B){j4(k3,qw,7,1,1e10,TL*0.2)F k5=0;k5<8&&k3.qr>B&&Zq<TL*0.18;++k5)wx(k3,qw,0,N,1e6)F tx=0;k3.qr>B&&Zq<TL*0.96;++tx){qd zw=k3;if(tx%3==1){P E&p=kd[Y5(kd Z3)].Xc;if(q3(p))zw.jd(p);}wi(zw,qw,Z TL*0.96,Zq+TL*0.065)Q2 zw.qr<k3.qr)k3=Q6(zw)X k3.qr>B)j4(k3,qw,7,1+Y5(5),1e10,TL*0.96);}}ql(k3);{S uj=0;Vx)uj+=hi[i]-lo[i];xe.js=uj>.26*N*N&&hl<2*N;Y ub=N>=150&&uj>.22*N*N&&hl<3*N?.91:.82;g9(k3,qw,TL*(N<50?.962:ub),.7);k3=U4?k3:xs;if(N>=50&&!U4 Uh tm=Zq X Hb)wp.tj(k3,Z TL*.945,tm+TL*0.05));up()V preBF=xt;M Band w;w.tp(k3,qw,TL*.98)X Hb&&xt>preBF+V7&&Zq<TL*.990){k3=xs;wp.tj(k3,Z TL*.992,Zq+TL*0.015),J0,Hb-960));}}}qd s=U4?k3:xs;ds(s,TL*0.994)X!U4&&Zq<TL){s=xs;ds(s,TL);}}Uw&uk=(!U4&&q3(xs.p)&&zy(xs.p)<=B)?xs.p:k3.p;string buf Us){buf+=to_string(uk[x2?Wd-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)W2 0;}
