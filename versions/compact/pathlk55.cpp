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
#define U1 M G
#define U2 S((
#define U3 lo[u]
#define U4 hh[v]
#define U5 xs.p.Y9
#define U6 jh(s,m,1
#define U7 Yj<x.n;i++
#define U8 U[g-1],v=U[g]R
#define U9 ++I
#define Wa ;}Yl
#define Wb u,v)
#define Wc qw.d9()
#define Wd J v
#define We N-1
#define Wf 0;Y
#define Wg )H S
#define Wh Yf){Q
#define Wi a<0||b
#define Wj s,qw,m
#define Wk s.zt(D,Xt);
#define Wl Vj/L Vj,vg+s.hg)
#define Wm x=U[p1],y=U[p2
#define Wn M O
#define Wo J Zz
#define Wp Ve*Xk
#define Wq P Zj hl=0x1FFFFu;m.ul=U2 n1&hl
#define Wr back
#define Ws m.ul
#define Wt m.um
#define Wu Yp[u]
#define Wv =V0 zs()
#define Ww Xm)if(y3[v]
#define Wx y==x||y==x+1)H
#define Wy V9,q9-1)){vu.tf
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
#define Ql ;Wt=U2 n1 Xz+(n2 Xz+(n3 Xz
#define Qm Wt+=U2 t Xz+(z Xz)-U2 l Xz
#define Qn =0;J
#define Qo [i])
#define Qp L 0.,yo.z2-wu)-vo-1.e-12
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
#define Jb -U2 o1 Xz+(o2 Xz+(o3 Xz
#define Jc Uu-D,y=Uj-Uu,t K X x
#define Jd qx m X!j6(Wj)Vs d=jh(s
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
#define Js Yb I Yy=Xt,gc=b-a,gd
#define Jt Ws+=U2 t&Xo+(z&Xo)-U2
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
#define Kd wi+(b-a)
#define Ke X3*v.e+v.nz
#define Kf w=0;w<hf;w++
#define Kg u=0;u<N;++u
#define Kh t,Yw*x)Wa{Ud t,Q9;Uq
#define Ki 56&15)<ya&&na)u=js[(
#define Kj ;Wk s.Va;Vi w.ji(s,m
#define Kk ){Q
#define Kl Z 1.,
#define Km ;k++)
#define Kn &&X8>=4
#define Ko [t-1]
#define Kp (zh&8191)Qq
#define Kq Zh<pair<string,O>>
#define Kr v7[x]+vj[y]
#define Ks ++k5){Vx Uh qg=-1e6
#define Kt ew.ku&128)&&vx())Ya
#define Ku e?(ku&256?2:Z 6,v2
#define Kv U2 o1&hl)+(o2&hl)+(o3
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
#define Hb wq.n
#define Hc Zq>=qi
#define Hd ze,v)
#define He kd.Zk{
#define Hf array<ll,3
#define Hg w.zq(s
#define Hh (k<64?a:b)
#define Hi *q5,-0.5*zn,2.0*zn
#define Hj Wh(Wi<0)?Ju:Qr)(Jr
#define Hk i=We;i>=0;i--Vo=y5
#define Hl Vp+Vt,s.Gi+Ws,s.Ei
#define Hm T!(k&3)&&Zq>kp)Yx
#define Hn g[q[i]]Ux e.t8>V7&&
#define Ho [i]-v7[j]:qy[Uo-vj
#define Hp ;Zj l=sr(x,v),h=sr
#define Hq ,z=sr(y,v)Ky(h Xz)
#define Hr ((v>=B0)-(u>=B0)))
#define Hs k8(B0-1,B0);vv(a-1
#define Ht s);xf();fr(qe);z3(
Zs RNG{Zp s;explicit RNG(Zp x):s(x?x:88172645463325252ULL){}Zp qm(){s^=s<<13;s^=s>>7;s^=s<<17;Q s;}Y d9(Kk(qm()>>11)*(Vj/9007199254740992.0)V3 qh(S n Kk V0(((qm()Ug*(Zp)Wz n)Ug;}};M P char*envs(P char*k,P char*d){P char*v=getenv(k)W2 v?v:d;}M X9 IN;M Zv IP=0;Y0 nd(){IN.V1(1<<22);Zv xm=0 Zi;;T xm==IN Z3)IN.V1(IN Z3*2);Zv r=fread(IN.data()+xm,1,IN Z3-xm,stdin)X r==0)Yx xm+=r;}IN.V1(xm);IN.Zk 0);}Y0 w4(){Yt Xh&&(Xh==' '||Xh=='\n'||Xh=='\r'||Xh=='\t'||Xh=='\v'||Xh=='\f'))IP++;}M ll zs(){w4();ll Q0+Vg;Q v;}M Zj ur(){w4();Zj Q0+Wz Vg;v*=1000;if(Xh=='.'){IP++;Zj zn=100;Y2){v+=zn*Wz Vg;zn/=10;}K0 v;}Xq fa(){w4()V Q0+Vg X Xh=='.'){IP++V f=0.1;Y2){v+=Vg*f;f*=0.1;}K0 v;}Xj N;M ll L0,B;M J1>Qv;M Zh<ll>hh,jo,tz;M Zh<Zj>SR;M Zh<O>>xq,zx;Wn>lo,hi;Xq vg,h3;Y1 Zj sr Wh(Wi<0)?0u:Jr;}Q3 sv Hj&0x1FFFFu)*0.001;}Q3 rv Hj Xz*0.001;}Q3 w5(Y hg Kk h3==0?Ju:log(L vg+hg,V7));}Xq q5=Vj;Q3 us(Y hg,Y qn,Y dG T h3==0)Q Ju;if(qn>Vj||vg+hg+dG<Vj)Q w5(hg+dG)-w5(hg)V x=dG*qn;if(x>=0.05||x<=-0.05)Q w5(hg+dG)-w5(hg)W2 x*(Vj-x*(0.5-x*(Vj/3.0-x*0.25)));}Q3 w6(Y z Uh zc=z>-20.0?z:-20.0;zc=zc<Ju?zc:Ju;int32_t kk=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Ud&r,&kk,Jh r)V v=z>-20.0?Qr)r:Ju;Q z>=Ju?Vj:v;}U1 x2;M ll pd;M ll zy(Uw&p){ll y4=0,c=pd;J a:p){c+=jo[a]*y4;y4+=hh[a];K0 c;}Y0 my(Uw&p,ll&Gi,ll&Ei){Gi=Ei=0;Ye+1<N Km{Zj v=SR[Zt)Qb*N+p[Uc];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y0 c4(Uw&p,Y&hg,Y&hb){ll Gi,Ei;my(p,Gi,Ei);hg=(Qk;}Xq w7(Uw&p Uh hg,hb;c4(p,hg,hb)W2 w5(hg)-Qr)zy(p)/Qr)B-0.002*hb;}U1 q3(Uw&p T(S)p Z3!=N)H O>qz(N,-1)Us T Qb<0||Qb>=N||qz[Qb]!=-1)H qz[Qb]=k;}Wo{if(qz[u]<U3||qz[u]>Ue)H J Ur Ux qz[u]>=qz[v])H}Ya}Zs Data{S o,p;Xe e,l;};M Data fb K;Wn>y5;Xj pe=0;M Zh<Zp>pf,v6;V8 fc Wh(pf[Zt)a*pe+(b>>6)]>>(b&63))&1ULL;}V8 fd Yf){P Zp*da=&v6[Zt)a*pe],*ab=&pf[Zt)b*pe]F w=0;w<pe;++w)if(da[w]&ab[w])Ya H}V8 pg Wh a!=b&&!fc(Uv&&L lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!fd(Uv;Jj vh(){O>ph(N,0)F Zz J Ur)ph[v]++;y5.clear();O>st;Wo if(!ph[u])st.Zk u);Yt!st.Y9 Vo=st.Wr();st.pop_back();y5.Zk u)F Ur Ux--ph[v]Qq)st.W0 V3 hf=(N+63)/64;pe=hf;Zh<Zp>fe(Zt)N*hf,0),ez(Zt)N*hf,0)F Hk[i]F Ur){fe[Zt)u*hf+v/64]|=Up(v%64)F Kf)fe[Zt)u*hf+w]|=fe[Zt)v*hf+w];}}Xn Jy=y5[i]F u:zx[v]){ez[Zt)v*hf+u/64]|=Up(u%64)F Kf)ez[Zt)v*hf+w]|=ez[Zt)u*hf+w];}}pf=ez;v6=fe;E mz=[&](P Zh<Zp>&bs,K1){O>uk;J Kf){Zp x=bs[Zt)u*hf+w];Yt x I b=Y8(x);uk.Zk w*64+b);x&=x-1;}K0 uk;}F round=0;round<4;round++){G kx=Zl J Hk[i];O>d=mz(fe,u)X d.Y9)W O>hs;Wd:d)hs.Zk X1);sort(hs.Z0,hs.Ut)R qg=Ue Zi Zv k=0;k<hs Z3 Km qg=Z qg,hs[k]-V0(k+1)Q2 qg<Ue){Ue=qg;kx=Yv}}Xn Jy=y5[i];O>a=mz(ez,v)X a.Y9)W O>ls;J u:a)ls.Zk U3);sort(ls.rbegin(),ls.rend())R qg=Vb Zi Zv k=0;k<ls Z3 Km qg=L qg,ls[k]+V0(k+1)Q2 qg>Vb){Vb=qg;kx=Yv}Xd!kx)Yx}}U1 ne(P X9&pj,S zb,O>*uk=nullptr){O>ph(N,0)F Zz if(!pj[u])J Ur)ph[v]++;Zh<O>>w8(N+1);priority_queue<Qe>,Zh<Qe>>,greater<Qe>>>y6;E m0=Yg v,Qt T Vb<=k)y6.push({X1,v});Yl w8[Vb].W0;}F Zz if(!pj[u]&&ph[u]Qq)m0(u,zb)F k=zb;k<N Km{Wd:w8[k])y6.push({X1,v});w8[k].clear(Q2 y6.Y9)H E[h,v]=y6.top();y6.pop(Q2 h<k)H if(uk)uk->W0 F w:xq[v]Ux--ph[w]Qq)m0(w,k+1);}Ya}W6 ff,class c5>Wn>ky(ff pk,c5 c6){O>pl(N),eu(N),x3;X9 pj(N)Qc){pl[v]=zx[v]Z3;++eu[X1];}Ye<Qd I qk=0,cb=k Zi;cb<N;++cb){qk+=eu[cb]X qk>=cb-k+1)Yx}S qg=-1,ze=k?x3.Wr():-1;Y qv=-Z9 Qc T pj[v]||pl[v]||Vb>k||X1>cb||X1<k Vs x=pk(Hd X x>qv){qg=v;qv=x;}Xd qg<0)Q{};x3.Zk qg);pj[qg]=1;--eu[hi[qg]]F v:xq[qg])--pl[v];c6
(qg);K0 x3;}Wn>kl(P function<Y(S,S)>&pk Kk ky(pk,[]V0{});}Wn>ja(Uw&nf){O>jp(N)Us)jp[nf[k]]=k;Q kl(Yg,Un-Qr)jp[v];});}Xq pn=Vj;Q3 fg Wh sv(Uv-0.002*pn*rv(Uv;}Xq zp(Un U4==0?1e18:Qr)Ul/Qr)U4;}Zs cc{Zs hb{S to;Y t8;S u9;};Zh<Zh<hb>>g;O>d4,it;explicit cc(S n):g(n),d4(n),it(n){}Zy kz Yf,Y c){g[a].Zk{b,c,V0 g[b]Z3});g[b].Zk{a,0,V0 g[a]Z3-1});}G bfs(S s,S t){fill(d4.Z0,d4.Ut,-1);d4[s]=0;O>q{s}Q1&e:Hn d4[K2]<0){d4[K2]=d4[q[i]]+1;q.Zk K2);K0 d4[t]>=0;}Y e0(S v,S t,Y f T v==t)Q f;J&i=it[v];i<V0 g[v]Z3;i++){hb&e=g[v][i]X e.t8>V7&&d4[K2]==d4[v]+1 Uh d=e0(K2,t,Z f,e.t8)Q2 d>V7){e.t8-=d;g[K2][e.u9].t8+=d;Q d;}}K0 0;}Y v0(S s,S t Uh f=0;Yt bfs(s,t)){fill(it.Z0,it.Ut,0);Yt Y d=e0(s,t,1e300))f+=d;K0 f;}X9 w9(S s){X9 pr(g Z3,0);O>q{s};pr[s]=1 Q1&e:Hn!pr[K2]){pr[K2]=1;q.Zk K2);K0 pr;}};Wn>vs(P X9&m1){O>zf(N,0)F Z2 v++Ux m1[v])Uz Ux m1[u])zf[v]++;priority_queue<pair<Y,S>>pq;Xm)if(m1[v]&&!zf[v])pq.push({zp(v),-v});O>uk;Yt!pq.Y9 Jy=-pq.top().Xc;pq.pop();uk.W0 F w:xq[v]Ux m1[w]&&--zf[w]Qq)pq.push({zp(w),-w});K0 uk;}CW Wn>y7(Q4){X9 y3(N,1)R k2=N;O>uk;Yt k2>0&&Zq<qi){O>m2;Ww){G ok=Yv Uz Ux y3[u]){ok=Zl Yx}if(ok)m2.W0 V3 y8=-1;Wd:m2)if(U4==0){y8=v;Yx}if(y8>=0){uk.Zk y8);y3[y8]=0;k2--;W}S m3=m2[0]F v:m2)if(zp(v)>zp(m3))m3=v;X9 A(N,0);A[m3]=1;Y vi=zp(m3),zn=1;Ww)zn+=Ul+vi*U4 F e1=0;e1<40;e1 U9 s=N,t=N+1;cc d(N+2)V qz=0;Ww Uh w=Ul-vi*U4 X w>0){d.kz(s,v,w);qz+=w;}Xi w<0)d.kz(v,t,-w)F u:zx[v]Ux y3[u])d.kz(v,u,1e300);}Y f=d.v0(s,t)X qz-f<=1e-9*zn)Yx X9 zg=d.w9(s),hk(N,0)V sp=0,so=K3 c7=0;Ww&&zg[v]){hk[v]=1;sp+=Ul;so+=U4;c7++C!c7||so<=0)Yx Y nl=sp/so;if(nl<=vi*(1+V7))Yx vi=nl;A=hk;}O>part=vs(A)F v:part){uk.W0;y3[v]=0;k2--;}Xd k2>0)Wd:vs(y3))uk.W0 W2 uk;Jj ma(Kq>&kd,X2,Q4){Zh<ll>m4(N*N),m5(N)F Kg)Vu){ll ut=L 0LL,U4*J8-hh[u]*Ul);m4[u*N+v]=ut;m5[v]+=ut;}Xr c8[]={1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000}Zi Y qf:c8 T Zq>qi)Yx E jb=m5;E qv=Yg ze,Un fg(Hd/pn-qf*Y(jb[v])/B+0.04*Wc/N;}Qs c9=Yg u){Vu)jb[v]-=m4[u*N+v];}Qs x3=ky(qv,c9)X q3(x3))He"joint",Q6(x3)});}}Wn>mb(P J1>&w,S n,Y sign){Xr INF=Z9;J1>u(n+1,0),v(n+1,0),mc(n+1);O>p(n+1,0),t0(n+1,0);X9 fh(n+K4 i=1;i<=n;i++){p[0]=i;S j0=0;fill(mc.Z0,mc.Ut,INF);fill(fh.Z0,fh.Ut,0);do{fh[j0]=1;S i0=p[j0],j1=Wf zq=INF;Xr*ke=&w[Zt)(i0-1)*n]F j=1;j<=n;j++Ux!fh[j]Uh k3=sign*ke[j-1]-u[i0]-v[j]X k3<mc[j]){mc[j]=k3;t0[j]=j0 C mc[j]<zq){zq=mc[j];j1=j;}}Yu<=n;j++Ux fh[j]){u[p[j]]+=zq;v[j]-=zq Wa mc[j]-=zq;j0=j1;}Yt p[j0]!=0);do{S j1=t0[j0];p[j0]=p[j1];j0=j1;}Yt j0);K0 p;}CW Wn>ps(Y&jc I n=N+1;Xr ga=-1e7;J1>w(Zt)n*n,ga)Vd a++)J Qf<N;b++T!pg(Uv)W Kc+b]=fg(Uv;}Xm T Vb==0)w[Zt)N*n+v]=J2(X1==We)w[Zt)v*n+N]=0;}E p=mb(w,n,-1);O>fi(n)F j=1;j<=n;j++)fi[p[j]-1]=j-1;jc=0;Yz<n;a++)jc+=Kc+fi[a]];O>gb(n,-1)Qs cd=[&](){fill(gb.Z0,gb.Ut,-1)R c Qn s=0;s<n;s++Ux gb[s]<0 I x=s;Yt gb[x]<0){gb[x]=c;x=fi[x];}c++;K0 c;}R e2=cd();Yt e2>1 Uh qg=-Z9 R ba=-1,bb=-1;Yz<n;a++Uh wa=Kc+fi[a]]F b=a+1;b<n;b++Ux gb[a]!=gb[b]Uh g=Kc+fi[b]]+w[Zt)b*n+fi[a]]-wa-w[Zt)b*n+fi[b]]X g>qg){qg=g;ba=a;bb=b;}}}V2(fi[ba],fi[bb]);e2=cd();}O>t1;J x=fi[N];x!=N;x=fi[x])t1.Zk x)W2 t1;}HX Zs qd{O>p,qz;Zh<ll>PO,PP;ll qr=0,Gi=0,Ei=Wf hg=0,hb=0,qn=Vj;Zy km(){hg=(Qk;qn=(vg+hg>=Vj)?(Vj/(vg+hg)):2.0 W7 jd(Uw&perm){p=perm;qz.Ui,0);PO.Ui+1,0);PP.Ui+1,0);zt(0,We);qr=zy(p);my(p,Gi,Ei);km()W7 zt(Yo,S c){Yr=a;k<=c Km{qz[Qb]=k;PO[Uc=PO[k]+hh[Qb];PP[Uc=PP[k]+jo[Qb];}}Y h7(Ua w5(hg)-Qr)qr*q5-0.002*hb V3 at(Qt Ua(k<0||k>=N)?-1:Qb;}Jk qx{
S xr=0,a=0,b=0,c=0,ul=0,um=0,j=0;ll dC=0;};Y1 Zy je(Yd,qx&m I Yy=Xt;S pa=Xv(a-1),x1=K5],xb=U[K6],y1=U[b],yc=J3],nc=Xv(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Wq)+(n2&hl)+(n3&hl))-Kv&hl))Ql)Jb);ll OA=Vl,PA=Vr,OB=Z5[c+1]Jp[b],PB=Yk[c+1]Jz[b];Vt=OB*PA-OA*PB;}V8 qp(Js=c-b+Qu(gc<=gd){Ub)J y:xq[Y4]I q=Yp[y]X q>=b&&q<=c)H}}Yl{Yr=b;k<=c Km J x:zx[Y4]I q=Yp[x]X q>=a&&q<b)H}}Ya}V8 un(Js=c-b+1;Ub)if(k+gd>hi[Y4])H Yr=b;k<=c;k++Ux k-gc<lo[Y4])H Q qp(Xx;}Y1 Zy md(Yc I*p=K7+y,Kh+y,p,Yw*x);Ud p,t,Yw*y);}Wk}Y1 Zy uu(Yd,qx&m Qh;S Wm],a=Xv(p1-1),b=U[p1+1],c=U[p2-1],d=Xv(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Wq)+(n2&hl)+(n3&hl)+(n4&hl))-Kv&hl)+(o4&hl))Ql+(n4 Xz)Jb+(o4 Xz);ll OM=Z5[p2]Jp[p1+1],PM=Yk[p2]Jz[p1+1];Vt=(hh[y]-hh[x])*PM+hh[y]*jo[x]+OM*jo[x]-hh[x]*jo[y]-OM*jo[y];}V8 jq(Yb Qh,Wm]F z:xq[x]I q=Yp[z]X q>p1&&q<=p2)H}J z:zx[y]I q=Yp[z]X q>=p1&&q<p2)H}Ya}V8 k4(Yb Qh,Wm]X hi[x]<p2||lo[y]>p1)H Q jq(Xx;}Y1 Zy t2(Yc){V2(U[D],U[Xt]);Wk}Y1 S y9(X2 T N<=1)Q 1;Zp r=X4;Zj hi32=Wz(r Ug,lo32=Wz r;S lim=(lo32<3435973837u)?Z We,12):(We)W2 1+V0(((Zp)hi32*Wz lim)Ug;}M Zh<O>>zd;Wn>uo,jr;Xq v7 K,vj K,qy W3,kf,me,pt;Xj q9;Xq ce W3,e3;M ll gf W3;Xj gg K,fj K;Y0 mf(){Wo{S l=0,n=0;ll a K;Xm)if(u!=v T fc(Wb||X1<=U3)++l;Xi!fc(v,u)&&Vb<Ue)a[n++]=U4*J8-hh[u]*Ul;}sort(a,a+n);ll*p=gf[u];p[l]=0;Ye<n;++k)p[l+Uc=p[l+k]+a[k]R x=gg[u]=L l,U3),y=fj[u]=Z l+n,Ue);ll kn=*min_element(p+x,p+y+K4 k=x;k<=y Km Qb-=kn;}Wo Xm I l=L gg[u],gg[v]-1),r=Z fj[u],fj[v]-1)X l>r){ce[Xs=1e5;W}E f=Yg k Kk gf[u][k]+gf[v][Uc;};Yt l<r I m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Yl r=m;}ce[Xs=q5*f(l);}}Y0 ko(Y t){kf=.72;me=.55;pt=.48;q9=4;J Kg)Vu)qy[Xs=pg(Wb?sv(Wb*t-Jl(Wb-e3*ce[Xs:-1e9;J k5=0;k5<q9;Ks,Xc=qg;Yu<N;++j Uh q=k5%2?qy[j]Ho[j]X q>qg)Xc=qg,qg=q;Xi q>Xc)Xc=q C qg<-10)qg=J2(Xc<-10)Xc=qg;Y&x=k5%2?vj[i]:v7[i];x=.55*x+.45*(me*Xc+(1-me)*qg);}}}Y0 k6(Yd){J k5=0;k5<2;Ks;Yu<N;++j T Yp[k5%2?i:j]==1+Yp[k5%2?j:i]Vs q=k5%2?qy[j]Ho[j];qg=L q,qg)C qg<-10 Vs&x=k5%2?vj[i]:v7[i];x=(x+qg)*.5;}}}Y0 xf(){zd.Ui,{})Vd++a W1&ke=zd[a]F Qf<N;++b)if(pg(Uv)ke.Zk b)R qk=Z 24,S(ke Z3));partial_sort(ke.Z0,ke.Z0+qk,ke.Ut,Yg x,S y Kk qy[a][x]-kf*vj[x]>qy[a][y]-kf*vj[y];});ke.V1(qk);}uo.assign(Zt)N*24,0);jr.Ui,0)Vd++a){jr[a]=V0 zd[a]Z3 Q5(zd[a].Z0,zd[a].Ut,uo.Z0+Zt)a*24);}}Zs wb{S qm K[16];Zn char wc K[16][16],xo K[16];Zy uv(){Xn)Yu<qk;j U9 n=0;Ye<qk;k++Ux qm[i][k]>=0&&qm[i][k]!=qm[Uo)wc[Uo[n++]=k;xo[Uo=n;}}S wd(S i,S j,Zn we I n=xo[Uo;Q n?wc[Uo[(we*n)>>8]:j V3 qk=0,jf=0;Zy gh(Yd){Vx)qm[X6]][jf]=Xv(Q7);jf=(jf+1)&15;qk=Z qk+1,16);uv();}};M wb qj;Xj zl K,zo K;Xj wf K,js K,na;Xj e4,ya;Xq e5,kg;Y0 vk(J4 T N<4)Q;Xq ev K,fk K;Yj+1<N;++i I a=X6],b=X6+1];ev[i]=sv(Uv*Xk Vq(Uv R fl=0;Yu<X8;j++)fl+=qj.qm[a][j]==b;wf[a]=fl;ev[i]+=e5*(Ve+40*Xk)*fl/16.;fk[i]=ev[i];}na=0;wf[U.Wr()]=0;Yu<N;j++Ux wf[j]<e4)js[na++]=j;S e6=((We)*58)/100;Uf(fk,fk+e6,fk+(We))V thr=fk[e6]R zb=0;Vx T Q7==N||ev[i]<thr||i-zb+1>=16||!Y5(16)){Yr=zb;k<=i;++k){zl[Y4]=i-k+1;zo[Y4]=k-zb+1;}zb=Q7;}}}Xj yb K,x4=0;Xq m6 K;Y0 pw(Yd){M pair<Y,S>z2 K;S n=0;Ye+1<Qd I a=Y4,b=U[Uc V v=sv(Uv*Xk Vq(Uv;z2[n++]={v-L v,m6[a])-pt*vj[b],a};}x4=L 1,Z n,N/10));Uf(z2,z2+x4-1,z2+n);Yj<x4;++i)yb[i]=z2[i].Xc;}U1 j6(J4,qx&m,Zn qe=0){Zp r0=X4;Zj b0=Wz(r0 Ug,b1=Wz r0;if(N>=5&&b0<(qe?3650722201u:2018634629u)I x=V0(((Zp)
b1*Wz N)Ug,y;{Vk xb=Yp[yb[((b1 W4)*Wz x4)W4]],msk=-V0((x4!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vk px=U[x];P Zj cs=Z qe?qe:24u,Wz jr[px]);Zp r1=X4 R yd=J2(qe Kn&&(r1 Ug<1073741824u Jy=qj.qm[px][Y5(X8)Qx y=Xw;}Xi!cs||Wz(r1 Ug<687194767u)y=V0(((Zp)Wz r1*Wz N)Ug;Yl{Zj k1=1u+Wz(((Zp)Wz r1*cs)Ug R m7=uo[Zt)px*24+Y5(V0 k1)];y=Yp[m7&0xFFFF];yd=m7 W4 C Wx Zp r2=X4 R glim=(qe||Wz(r2 Ug<2576980378u)?Z 6,N):N;S vf=1+V0(((Zp)Wz r2*Wz glim)Ug;P G lt=x<y;G sd=(r2&1ULL)!=J2(yd&&((r2>>40)&3ULL))sd=(yd==2)X qe&&((r2>>42)&7ULL)<3ULL I clen=sd?zl[U[y]]:zo[px];vf=clen V3 a1=sd?x+1:J0,x-vf+1),b1p=sd?y:x+1,c1=sd?Z We,y+vf-1):y-1;S b2=sd?Z x,y+vf):L y+1,x-vf+1);V4=0;D=lt?a1:y;Uu=lt?b1p:b2;Xt=lt?c1:x;je(Xx;Ya}if(N>=3&&b1<1073741824u I p1=Y5(N),d=1+y9(qw),p2=p1+d;if(p2>=N)H V4=1;D=p1;Xt=p2;Uu=-1;uu(Xx;Ya}Zj rl=Wz(X4 Ug R xm=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)xm=4+Y5(5)R d=y9(qw),i=Y5(N);P G fw=(X4&1ULL)!=0;V4=0;D=fw?i:i-d;Uu=fw?i+xm:i;Xt=fw?i+xm+d-1:i+xm-Qu(D<0||Uu<=D||Xt<Uu||Xt>=N)H je(Xx;Ya}V8 four(J4,qx&m,S qo,S wg){Zp r=X4 R x=Y5(N),y X(r&7)<2&&x4)x=Yp[yb[Y5(x4)]]R u=U[x]X(r&24)&&jr[u])y=Yp[uo[24*u+Y5(1+Y5(Z 12,jr[u])))]Xl];Xi(r&32)Kn Jy=Vy[Y5(X8)Qx y=Xw Wa y=Y5(N)X Wx Yo=Z x+1,y),c=L x+1,y)R p=1+Y5(qo),q=1+Y5(qo)X(r&192)Qq)p=zl[U[y]],q=zo[u]X((r>>12)&15)<(Zn)wg)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q Wa b=a+p,d=c+q;if(Wi>=c||d>N)Kx;m.j=c;E cf=Vw I x=Xv(i-1),y=Xv(j-1),v=Xv(i),w=Xv(j)Hp(y,w),t=sr(x,w)Hq;};cf(a,c);cf(b,d);Vt=(Z5[d]Jp[b])*(Yk[c]Jz[a])-(Yk[d]Jz[b])*(Z5[c]Jp[a]);Ya}V8 wh(Yb Qi;Ub)Wd:xq[Y4]Ux Xw>=b&&Xw<d)H Yr=c;k<d Km Wd:zx[Y4]Ux Xw>=b&&Xw<c)H Ya}V8 fm(Yb Qi;Ub)if(k+d-b>hi[Y4])H Yr=c;k<d;k++Ux k+a-c<lo[Y4]Wg v1=d-c-(b-a)X v1)Yr=b;k<c;k++Ux k+v1<lo[Y4]||k+v1>hi[Y4])H Q wh(Xx;}Y0 t3(Yc Qi;S wi K;E p=Vv Q5(p+a,p+b,wi)Q5(p+c,p+d,Kd);Uq+a+(d-c),p+b,(c-b)*Yw)Q5(wi,Kd,p+d-(b-a))Q5(Kd,Kd+(d-c),p+a);s.zt(a,d-1);}V8 jg(Yb Kk V4==2?fm(Xx:V4==0?un(Xx:k4(Xx;}Y1 Zy xd(Yc T V4==2)t3(Xx;Xi V4==0)md(Xx;Yl t2(Xx;s.Va;Vi}Q3 jh(Yb,S uw,Y qf=Vj T uw==0)Q-Qr)Vt*q5;Xr v=us(s.hg,Xk,Qr)Ws*0.001)-qf*Qr)Vt*q5-Qr)Wt*2e-6;Q(Vp+Vt>B&&Vt>0)?-Z9:v;}Xq pz(J4,S uw Uh mg=K3 c7 Qn it=0;it<4000&&c7<600;it++){Jd,m,uw)X d<0&&isfinite(d)){mg+=-d;c7++;}K0 c7?(mg/c7)/0.9:1e-6;}M qd xs;Xq xt=-Z9;Y0 ql(Yd T Vp>B)Q;Y f=s.h7(Q2 f>xt){xt=f;xs=s;}}Y0 wj(Zw,X2,Q4){qd p3=s;Y T0=pz(s,qw,0),h5=T0,zr=Vj/h5,zb=Zq Zi long it=0;Vp>B;it++T(it&255)Qq Uh t=Zq Je/L 1e-9,qi-zb);h5=T0*pow(1e-4,q1);zr=Vj/h5;}Jd,m,0)X d<0&&Wc>=w6(d*zr)Um!jg(Xx)W xd(Xx X Vp<p3.qr)p3=s;}s=Q6(p3);}Zs qc{M Y7 q0=1000000;G zu=Zl S za=0,qt K={},hj K,zi K;alignas(32)Xe e7[528]{},e8[528]{},qy[528]{};Zy gi(Yd){Ye<Qd I&w=zi[Y4];w=Xp w+(hj[k]?2:-1),4,20);}jd(s);Ye<Qd)qt[Uc=qt[k]+hj[k];za=qt[N];}Xj qs(S v,Qt Kk L{0,Vb-k,k-X1})W7 v8(Yd,Qt Jy=Y4;e7[k]=Vb-k;e8[k]=k-X1;qy[k]=zi[v];hj[k]=qy[k]*qs(v,k)W7 jd(Yd){Ye<Qd)v8(s,k)V3 zj(P qx&m Ua za?qt[Uj]-qt[D]:0;}using h6=Xu __attribute__((__vector_size__(16)));W6 mh>G d5(S kc,S to,S sh,S&q6,mh&xu)P{if(kc>to)Ya S i=kc;M P h6 id={0,1,2,3,4,5,6,7};h6 mg{},y8{}Qs gj=[](P Xe*p){h6 v;Ud&v,p,Jh v)W2 v;}Zi;i<=to;i+=8){h6 x=gj(e7+i)-Xu(sh),y=gj(e8+i)+Xu(sh);h6 d=x>y?x:y;d=d>y8?d:y8;if(i+7>to)d&=id<=Xu(to-i);h6 kp=d>Xu(8)X __builtin_memcmp(&kp,&y8,Jh kp))H mg+=d*gj(qy+i);}q6+=mg[0]+mg[1]+mg[2]+mg[3]+mg[4]+mg[5]+mg[6]+mg[7]W2!xu(q6);}W6 mh>S zq(Yb,S jt,mh xu)P{if(zu)Q 0;P Yi=Xt;if(V4==2 I j=m.j,d
=c+1,z=-jt X!d5(a,K6,d-b,z,xu)||!d5(j,c,a-j,z,xu)||!d5(b,j-1,d-j-b+a,z,xu))Q q0;Q z C V4 I Vc[c],u=qs(x,c),v=qs(y,a)X L Wb>8)Q q0;Q qy[a]*u+qy[c]*v-hj[a]-hj[c]V3 q6=-jt;if(e8[a]+c-b+1>8||e7[b]+b-a>8)Q q0 X!d5(a,K6,c-b+1,q6,xu)||!d5(b,c,a-b,q6,xu))Q q0;Q q6 W7 ji(Yb,S q6 T zu)Q;Vk gk=za;za+=q6;P Yo=D,c=Xt;if(V4==1){v8(s,a);v8(s,c)Wa Yr=a;k<=c;++k)v8(s,k)X za){Yr=gk?a:0;k<=(gk?c:We);++k)qt[Uc=qt[k]+hj[k]X gk&&q6)Yr=c+2;k<=N Km qt[k]+=q6;}}};Xq e9;M Xr wk=0.253,ra=1.29,mi=1.16;M Xr drop=2.4;Y0 fn(Yd,K1 I i=Wu,qk=Wf r=1./(Xy)V z2[24],zn=0.002+100.0*Xk;S*ke=uo.data()+24*u;Wd:zd[u]I j=Xw,p=Xv(j-1)V v2=sv(Wb*Xk Vq(Wb,lost=sv(p,v)*Xk Vq(p,v)R dv=Uk(v,i+(i<j)),du=Uk(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z5[j]Jp[Q7],pm=Yk[j]Jz[Q7];dCv=U4*pm-Ul*om;dCu=om*J8-pm*hh[u]Wa{ll om1=Z5[Q7]Jp[j+1],pm1=Yk[Q7]Jz[j+1],om2=Z5[i]Jp[j],pm2=Yk[i]Jz[j];dCv=om1*Ul-pm1*U4;dCu=hh[u]*pm2-J8*om2;}Y rb=zn*Z 0.5,0.06*dv)+Xp 0.65*Y(dCv)Hi)V rc=zn*Z 0.5,0.06*du)+Xp 0.65*Y(dCu)Hi)R m7=((rb<=rc?2:1)<<16)|v;Y m8=p<0?0:lost-v7[p]V qv=v2-e9*ce[Xs-pt*m8-(1-pt)*vj[v]*kf-Z rb,rc)-zn*(0.25*abs(i-j)/N)X p>=0)qv-=kg*zn*(wf[p]/16.0)X v==zd[u].Xf())qv+=.35*zn;Y z=v2*r,reg=z-(vj[v]+v7[u])*r,di=abs(Q7-j),rd=r*ce[Xs V pu=dCu*(r*q5),pv=dCv*(r*q5)V p4=Xp Z pu+.1*du,pv+.1*dv),-1.,3.)V ju=.29*Z 8.,.2*Z du,dv))-.74*Kl.2*du)-.54*Kl.2*dv)V jv=1.9*z+3.02*reg-1.16*L 0.,reg)-1.18*m8*r-1.37*Kl rd);jv+=ju-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zd[u].Xf());jv-=ra*(p>=0?wf[p]/16.:0.);jv-=mi*(.39*Xp pu,-1.,3.)+.25*Xp pv,-1.,3.)-.24*Xp Z pu,pv),-1.,2.)+.71*p4+.51*Xp p4,0.,2.));qv=(1.-wk)*qv*(r*4.9)+wk*jv-drop*(Q7==j)R k=qk++;Yt k&&z2[k-1]<qv){z2[k]=z2[k-1];ke[k]=ke[k-1];--k;}z2[k]=qv;ke[k]=m7;}}Xq k7(Yd Uh mg=Ju;Vu)mg+=abs(Y(U4)*Yk[N]-Y(Ul)*Z5[N])*q5;Q Xp 0.003*N/(mg+0.1),0.45,4.0);}Xj ye K[32],fo[25][32];M Zj qb W3;Y0 fp(K1,Zn sh I cs=Z sh,(Zn)jr[u]);Yj<32;++i I h=fo[cs][i];ye[u][i]=cs?uo[u*24+h]:u;}}Y0 fr(Zn sh){Yj<=N;i++)qb[i][N]=qb[N][i]=0;Yr=1;k<=24;++k Uh re=0,g=K3 j Qn i=1;i<=k;++i)g+=Vj/i;Yj<k;++i){re+=g/k;g-=Vj/(Q7);Yt j<32&&(j+.5)<32*re)fo[k][j++]=i;}}J Kg){fp(u,sh)Qc)Q8=(sr(Wb&Xo+((sr(Wb Xz<<19);}}Xj ft=2,GAP=6,fu=3;V8 rf(J4,qx&m){Zp r=X4 R u=U2 Zp(Zj(r))*N)Ug X S(r>>Ki(r W4 Xl)*na)W4];Xi(r&3)Qq&&x4)u=yb[((r W4 Xl)*x4)W4]R id=0,x=Wu,e=ye[u][(r>>35)&31]R v=e Xl;if(U2 r>>47)&7)<ft Kn){id=((r>>56)*X8)>>8;v=Vy[id]X v<0||Xv(x+1)==v){id=qj.wd(u,id,(r>>4)&255);v=Vy[id Qx}e=v V3 y=Xw X Wx G zf=x<y;G zg=((e W4)&&((r>>40)&3))?G(e Xz:G(r>>42&1)R vf=1+U2(r>>50 Xl)*GAP)>>14)X U2 r>>43)&7)<fu)vf=zg?zl[v]:zo[u];{if(zg?(x+S(zf)<Vb-8||x+S(zf)>X1+8):(y-S(zf)<U3-8||y-S(zf)>Ue+8))H Xd!(e W4)&&ft>S(r>>47&7)Kn I cg=id;vf=Qu(zg){Yt y+vf<N&&qj.qm[U[y+vf-1]][cg]==U[y+vf])++vf Wa{Yt x>=vf&&qj.qm[U[x-vf]][cg]==U[x+1-vf])++vf;}}S z=zg?y+vf:x+1-vf;Yo=D=zf?Z x+1,J0,z)):y;S b=Uu=zf?(zg?y:x+1):Z x,L y+1,z))R c=zf?L y,Z N,z)):x+1;Xt=c-1;S i=a?K5-J9,j=U[K6],k=J3-1],A=K5],hj=U[b],hk=c==N?N:J3];Zj g=qb[i][hj K8[j][hk K8[k][A],h=qb[i][A K8[j][hj K8[k][hk];Ws=S(g&J5(h&Ys;Wt=S(g J6(h V5;Vt=(Z5[c]Jp[b])*(Vr)-(Yk[c]Jz[b])*(Vl);Ya}Xj v9 K[6],xc K,ng;Xq rg,j7;M Xe p5 W3;Y1 S p6(Yd,Yo,S c Vo=K5-1],v=J3-1],Vc[c]W2 p5[u][y]+p5[v][x]-p5[u][x]-p5[v][y];}Y0 wl(Yd,K1 I a=Wu+1,n=0,k[6]X a<N)J z=0;z<jr[u];z U9 b=Yp[uo[24*u+z]Xl]R d=abs(b-a)X!b||d<2 Xb v=U[K6],Vc[b]R A=Uk(x,b)+Uk(y,a)R B=Uk(u,K6)+Uk(v,a-1)R g=p6(s,Uv-S(rg*28000*Qr(d)/N+.16*Z 9
,Z A,B)))Q2 n>=6&&g<=k[5]Xb t=Z n,5);Yt t&&k Ko<g)k[t]=k Ko,v9[u][t]=v9[u]Ko,--t;k[t]=g;v9[u][t]=y;n=Z 6,n+1);}xc[u]=n;}V8 rh(Qz,S qo,S wg Vo=X7(N),x=Wu+1 X!xc[u]||x>=N Wg y=Yp[v9[u][X7(1+X7(xc[u]))]]X x>y)V2(x,y)X!x||x+1>=y)H Yo=0,b=0,c=0,d=Wf qg=-1e99;Yu<ng;j++){Zp w=Uy R i=1+U2(w Ug*qo)Ug R k=(w&15)<(Zn)wg?i:1+U2(w>>8 Xl)*qo)W4)R A=x-(w&16?i:0),hk=y-(w&16?k:0),B=A+i,hj=hk+k X!A||A<0||B>=hk||hj>=N Xb f=w&16?p6(s,A,hk):p6(s,B,hj);ll qr=(Z5[hj]Jp[B])*(Yk[hk]Jz[A])-(Yk[hj]Jz[B])*(Z5[hk]Jp[A])V q=f-qr*j7;if(q>qg)qg=q,a=A,b=B,c=hk,d=hj,Vt=qr C!a)Kx;m.j=c;E kz=Vw I x=Qw,y=U[j-1],v=X6],w=U[j]Hp(y,w),t=sr(x,w)Hq;};kz(a,c);kz(b,d);Ya}Xq p7[4096];Xj fv,fx;V8 fan(Qz,Y zr,Y qf,Y ri,Y&x5){Zp a=Uy,b=Uy R u=U2 Zp(Zj(a))*N)Ug X S(a>>Ki(a W4 Xl)*na)W4];Xi!(a&3)&&x4)u=yb[((a W4 Xl)*x4)W4]R i=Wu+1,e=ye[u][a>>35&31],v=e Xl;if(S(a>>46&7)<ft Kn){v=Vy[(a>>56)*X8>>8 Qx e=v V3 j=Xw X i==j||i-1==j)H G zg=e W4&&(a>>40&3)?G(e Xz:G(a>>42&1)X zg?Uk(v,i-(i>j))>8:Uk(u,j-(i<=j))>8 Wg x=i==N?N:X6],y=!j?N:U[j-1];ll q=Z5[j]Jp[i],p=Yk[j]Jz[i]V hd=q5*qf*p,h2=q5*qf*q;S vf=S(a>>43&7)<fu?(zg?zl[v]:zo[u]):1+U2(a>>50)*fx)>>14)R mn=i<j?(zg?j+1:0):j+1,mx=i<j?(zg?N:i-1):i-Qu(mn>mx Wg k=zg?Z mx,j+vf):L mn,i-vf);Zj l=Q8,h=qb[u][x K8[y][v];Xr zn=Xk*Ve;Y th=1/zr,qg=K3 fy=-1;Ka<fv;t U9 w=k+(zg?t:-t)X w>mx||w<mn)w=zg?mn+t-1:mx-t+Qu(w<mn||w>mx)Yx S o=w?U[w-J9,d=w<N?U[w]:N;Zj ge=l+qb[y][d K8[o][x],jt=h+qb[o][d]R dg=S(ge&J5(jt&Ys,dr=S(ge J6(jt V5 V z9=p7[b&4095]*th;Y z=ri+dg*zn-dr*2e-6-(Z5[w]Jp Qo*hd+(Yk[w]Jz Qo*h2+z9;if(z>qg){qg=z;x5=z9;fy=w;Ws=dg;Wt=dr;Yx}b>>=12 C fy<0)H k=fy;D=Z{K9,k});Xt=L{K9,k})-1;Uu=i+j+k-D-Xt-1;Vt=(Z5[k]Jp Qo*p-(Yk[k]Jz Qo*q;Ya}Xj wm,yf;U1 lift(Yc,qc&w,Y z9,Y6,RNG&r I Yy=Uj;G q2=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)H Zp rj[8]={}Qs&ke=q2?v6:pf;E kz=Yg v W1*p=&ke[pe*v]F z=0;z<pe;z++)rj[z]|=p[z];}R l=q2?b:a,h=q2?c:b;Yr=q2?a:b;k<(q2?b:c)Km kz(Y4)R p K,t K,n=0,f=0;G fz=yf&&X7(16)<yf;S kq=-1;J d=0;d<h-l;d U9 k=q2?l+d:h-d-1,x=Y4;G f2=rj[x>>6]>>(x&63)&1 X!f2&&fz&&k==kq){f2=Yv kz(x)C f2 T n>=wm)H t[n++]=x;if(fz&&((q2?zl[x]:zo[x])>1))kq=k+(q2?1:-1)Wa p[a+f++]=x C!n||!f)H if(q2){copy(W8+a,W8+b,p+a+f)Q5(t,t+n,p+c-n)Wa{Ji(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Q5(W8+b,W8+c,p+a+n)V3 dg=0,de=0,zq=-Jq,u=Xv(a-1),v=u;ll po=Z5[a],dc Qn i=a;i<=c;i U9 x=i==c?Xv(c):p[i],y=Xv(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xo-S(k&Xo;de+=S(j Xz-S(k Xz;u=x;v=y;if(i==c)Yx S d=Uk(x,i)X d>8)H zq+=d*w.zi[x];dc+=(po-Z5[Yp[x]])*jo[x];po+=hh[x]C Vp+dc>B||dg*Wp-de*2e-6-qf*dc*q5+z9<=qa*zq)H copy(p+a,p+c,W8+a);s.zt(a,c-1);Vp+=dc;s.Gi+=dg;s.Ei+=de;s.km();w.ji(s,m,zq);Ya}Xq ux[65536],ch,uy;Xj rk,cj;U1 f3(Qz,Y zr,Y6,Y&x5 I a=(x4&&X7(4)Qq)?(Qj+1)%N:X7(N)R xm=Z N-a,X7(16)<cj?zl[K5]]:1+X7(rk))R b=a+xm,Vc[K6],d6=0,d7=N-xm;J i=a;i<b;i++Vo=X6];d6=L d6,U3-i+a);d7=Z d7,Ue-i+a)F v:zx[u]Ux Xw<a)d6=L d6,Xw+K4 Ur Ux Xw>=b)d7=Z d7,Xw-xm)C d6>d7 Wg l=Xv(a-1),h=Xv(b)Qs qv=Vw){Zj z=sr(K9)W2 S(z&Xo*Xk*Ve-S(z Xz*2.e-6;}V kf=J7*(Vr),ck=J7*(Vl)V c0=qv(l,x)+qv(y,h)-qv(l,h)-kf*Z5[a]+ck*Yk[a];Zn zv=Uy Xl;Y h5=ch/zr,ss=K3 qz=-1;Y qg=c0+h5*uy*ux[Uy Xl]-Z 2.e-3,qa*8)F k=d6;k<=d7+xm;k++T(k>=a&&k<=b)||(k<a?k:k-xm)<d6||(k<a?k:k-xm)>d7 Xb i=Xv(k-1),j=Xv(k)V z=qv(i,x)+qv(y,j)-qv(K9)-kf*Z5[k]+ck*Yk[k]V nx=ux[(zv+k)Xl]*h5;if(z+nx>qg)qg=z+nx,qz=k,ss=nx C qz<0)H D=Z a,qz);Xt=L b,qz)-1;Uu=qz<a?a:b;je(Xx;x5=L 0.,ss);Ya}Xj gl,mj K[12],nr K;Y0
z3(){Xm I n=Wf jp[12]F Zz{if(qy[Xs<-1e6 Vs x=qy[Xs-kf*v7[u]R t=Z 11,n)X n==12&&x<=jp[11])W Yt t&&x>jp Ko)jp[t]=jp Ko,mj[v][t]=mj[v]Ko,t--;jp[t]=x;mj[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xj yg;Xq kr,vl,wn;Xq m9,f4,f5,xv;M Hf>mk[24];Xj q7;Xj gm,p8;Xq ta;Xj nh W3;Xj cl,f6;Y1 Zy vm(V6,P qx&m,S q6 T w.zu){xd(Xx;Q V3*p=K7+y,Kh+y,p,Yw*x);Ud p,t,Yw*y)V3 gk=w.za;w.za+=q6;S zb=gk?Ha[D]:0;ll o=Z5[D],r=Yk[D]F k=D;k<=Xt;k U9 v=Y4;E&z=fb[v];Xw=k;Z5[Uc=o+=z.o;Yk[Uc=r+=z.p;S l=w.e7[k]=z.e-k,h=w.e8[k]=k-z.l,b=w.qy[k]=w.zi[v];w.hj[k]=b*J0,L l,h));Ha[Uc=zb+=w.hj[k]C w.za T!gk)fill(Ha+1,Ha+D+1,0)X!gk)fill(Ha+Xt+2,Ha+N+1,zb);Xi q6)Yr=Xt+2;k<=N Km Ha[k]+=q6;}s.Va;Vi}Zs uz{S z4 K[16],jf=0;G js=Zl Zy xg(){Wo Vm(z4[u],16,-K4 Zz Ka<X8;t U9 v=Vy[t]X v>=0)z4[v][t]=u;}}Zs gn{S K9,k;}R rm(Yd,S g,gn*v3,S d8 T!js||X8<4)Q 0;Vk u=U8 m=0,l=0,r=0,jt[4],uk[4],t=jf;E go=Vw,Qt T i<j?(k<i||k>j):(k>j&&k<i))v3[m++]={K9,k};}X++jf>=X8)jf=0;E kz=Vw,S t I a=Qw,b=U[j]R h=i-1,k=j+1;h=J0,i-zo[a]),k=Z N,j+zl[b]);go(K9,k);go(K9,h);};Y7 ni=2;J z=0;z<X8;z++){t=(t+1==X8?0:t+1)R a=z4[v][t],b=Vy[t]X a==u||b==v Xb i=a==-1?-1:Yp[a]+1,j=b==-1?-1:Yp[b]X i==-1&&j==-1)W G p=l<ni&&a!=-1&&i!=g+1,q=r<ni&&b!=-1&&j+1!=g;J x=0;x<l;x++Ux jt[x]==a)p=Zl J x=0;x<r;x++Ux uk[x]==b)q=Zl if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)go(g,j,i)X p){jt[l++]=a;kz(i,g,t)C q){uk[r++]=b;kz(g,j,t)C l>=ni&&r>=ni)Yx}Q m;}}xe;Zs Tide{S at=2048,gp[32768]R xg(ll c,ll g,ll e)P{Zp t=c*Jo+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Q t>>49;}G tb(Yb,Y jj Ua at-gp[xg(Hl+Wt)]<=32 W7 ks(Yd){gp[xg(Vp,s.Gi,s.Ei)]=++at;}}vn;Xj cm[24][3],u0[24][3];Zs Relief{Y zk=0,f7=0,z7,jw,vt,kn=0;float z5 W3;Zy jd(){zk=0 W7 ji(Yd,Y q1){z7=Wp;jw=Xy V jb K;E f8=Yg u,S v){Zn e=Q8;Q v7[u]+vj[v]-(e&Ys*z7+(e V5*X3;};Ye<We Km jb[k]=f8(Y4,U[Uc)R x=We-L 1,N/32);Uf(jb,jb+x,jb+We)V h=jb[x]+.035*jw X!kn)kn=h;Yl kn+=.22*(h-kn);f7=L.03*jw,kn);zk=.855;zk*=Xp.958-q1,0.,.16)*6.25;vt=.70*jw;Wo Xm)z5[Xs=float(zk*Xp f8(Wb-f7,0.,vt));}Z4 Y td(S x,S y,S z,S A,S B,S hk Ua z5[x][B]+z5[y][hk]+z5[z][A]-z5[x][A]-z5[y][B]-z5[z][hk];}Z4 Y kz(Yb)P{if(!zk||V4)Q 0.;Yi=Xt;Q td(a?K5-J9,U[K6],J3],K5],U[b],c+1<N?J3+J9);}}xw;Zs cn{Zs Way{Xu a,b;S nj;Jk Ring{Way t0[2];};Ring mem W3;Zs te{Xu K9,x,y;};te ks(Yb,S g I l=D,c=Uu,h=Uj;S zj=g==l?h:g==c?l:c,u1=g==l?c:g==c?h:l;Yo=U[g-1],b=U[g],x=Xv(zj-1),y=Xv(u1)W2{(Xu)a,(Xu)b,(Xu)x,(Xu)y}W7 tf(te u T x2)V2(u.i,u.j),V2(u.x,u.y)Qs&h=mem[u.i][u.j]R n=2;Qt=0;Yt k<n-1&&(h.t0[k].a!=u.x||h.t0[k].b!=u.y))k++Zi;k;k--)h.t0[k]=h.t0[k-1];h.t0[0]={u.x,u.y,vn.at}V3 nk(Yd,S g,uz::gn*d8,S tc I a=U[g-1],b=U[g]Qs&h=x2?mem[b][a]:mem[a][b]R n=2;Wd=0;v<n;v++W1 q=h.t0[v]X!q.nj)Yx S x=q.a,y=q.b;if(x2)V2(x,y)R i=x<0?0:Yp[x]+1,j=y<0?N:Yp[y]X i==g||j==g)W E kz=Yg p,S q,Qt T p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Q;if(p<q?(p<k&&k<q):(k<=q||k>=p))Q;if(k==q||k==p)Q;d8[tc++]={p,q,k};}X j<N)kz(g,j,i);Xi i>0)kz(i,g,j);K0 tc;}}vu;Zs Memo{Zs Cell{Zn z2;S nj;float v4;}rn[65536];Zn t4(Yb){Zn x=U[D]*509+U[Uu],y=U[Xt]*509+U[Uu-1];Zn z=(Xv(D-1)+1)*509+Xv(Uj)+1;Q x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}ro;Xj kt;U1 yh;Zs gq{M Y7 ku=2;Y uw=0;Zs f9{Yo,A,b,B0,K9,na,nb,x,y,gr;qx m;Y jl;S wo(S jt)P{if(a<=jt&&jt<A)Q x+(jt-a)X b<=jt&&jt<B0)Q y+(jt-b)W2 jt-na*(jt>=A)-nb*(jt>=B0)+na*(jt>=i)+nb*(jt>=j);}G rp(Yd,P qc&w,Y6,Y v4,Y qg,G gs){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*
(i>=B0)+nb*(j<i);y=j-na*(j>=A)-nb*(j>=B0)+na*(i<=j)Qs&O0=Z5;E&hd=Yk;ll ox=O0[A]-O0[a],oy=O0[B0]-O0[b],px=hd[A]-hd[a],py=hd[B0]-hd[b]Qs bc=Yg u,S v,ll o,ll p Kk(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*Hr*p-(hd[v]-hd[u]-px*((v>=A)-(u>=A))-py*Hr*o;};Vt=bc(a,i,ox,px)+bc(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=Wf jk=0.;E bd=Yg k,S l,S f T k<0||l>=N)Q;K1=Y4,v=U[l];Zn z=Q8;dg+=f*S(z&Ys;de+=f*S(z V5 X xw.zk)jk+=f*xw.z5[Xs;}Qs vv=[&]Yf){bd(a,b,1);}Qs k8=[&]Yf){bd(a,b,-1);}X A==b){k8(a-1,a);k8(A-1,b);Hs,B0)Wa{k8(a-1,a);k8(A-1,A);k8(K6,b);Hs,A);vv(K6,B0);}k8(i-1,i);vv(i-1,a);vv(B0-1,j)X i==j)vv(A-1,b);Yl k8(j-1,j),vv(j-1,b),vv(A-1,i);D=Z{a,b,K9});Xt=L{A,B0,K9})-1;Uu=A;Ws=dg;Wt=de;jl=v4+U6,qf)+jk;S n=-Jq X!gs&&(jl<=qg+qa*n||vn.tb(s,m,jl)))H E be=Yg l,S r){Yr=l;k<r;k++Vo=Y4,p=wo(k)R d=w.qs(u,p)X d>8)H n+=d*w.zi[u]F v:zx[u]Ux wo(Xw)>=p)H J Ur Ux wo(Xw)<=p)H}Ya}X!be(a,A)||!be(b,B0))H if(!w.zu W1 kp=[]V0{H}F k=D;k<=Xt;T k==a){k=A;W}if(k==b){k=B0;W}S r=Uj;if(k<a)r=Z r,a)X k<b)r=Z r,b)X k<i)r=Z r,i)X k<j)r=Z r,j)X!w.d5(k,r-1,wo(k)-k,n,kp))H k=r;}}gr=n;jl-=qa*n;Ya}Zy zt(Yd,S*p)P{Yr=D;k<=Xt Km p[wo(k)]=Y4;}};G gt(V6,S g,Y v4,Y6,S q9 T!ku||(!(ku&64)&&uw>.71)||((ku&32)&&q9!=q7)Wg u=U8 xx=ku&16?4:ku&512?1:2;S qo=Z nr[v],xx),gu=Z jr[u],xx);f9 yl{},z8{}V top Qn vm=0;vm<2;vm++){G v2=(ku&4)?vm==0:vm==1 X!v2&&!(ku&2)Um v2&&(ku&1024)Um vm&&top>0&&!(ku&2048))Yx J ix=0;ix<qo;ix U9 h4=Yp[mj[v][ix]]+1;J jx=0;jx<gu;jx U9 hc=Yp[uo[u*24+jx]Xl]X h4==hc||h4==g||hc==g)W J e=0;e<((ku&8||ku&256)?2:1);e U9 ka=Ku?zl[U[hc]]:zo[u])):1;S kb=Ku?zo[U[h4-1]]:zl[v])):Qu(e&&ka+kb<=2)W Yo=v2?hc:g-ka,b=v2?h4-kb:g,A=a+ka,hj=b+kb,i=v2?g:hc,j=v2?g:h4;if(Wi<0||A>N||hj>N Um v2&&A>=b&&hj>=a)W E bf=Yg q Kk a<=q&&q<=A||b<=q&&q<=hj;}X bf(i)||bf(j))W z8.a=a;z8.A=A;z8.b=b;z8.B0=hj;z8.i=i;z8.j=j;G ok=z8.rp(s,w,V9,v4,top,false)X!ok||z8.jl<=top||vn.tb(s,z8.m,z8.jl))W E&m=z8.m;Hf>z2{Hl+Wt}R h=q9;Yt h<=q7&&mk[h]!=z2)++h;if(h<=q7)W top=z8.jl;yl=z8;}}}Xd top<=0)H E&m=yl.m;S t1 K;yl.zt(s,t1)Q5(t1+D,t1+Uj,W8+D)Kj,yl.gr);Ya}}ew;U1 pb;M Y7 rq=5;U1 x6(V6,P qx&m,Y v4,Y6,S q9 T q9==q7)pb=false,kt=8;Zn xg=ro.t4(Xx;E&bg=ro.rn[xg W4];float gv=v4;if(bg.nj&&bg.z2==xg&&vn.at-bg.nj<4800&&v4<=bg.v4+.024*xv Wg jt=Jq;mk[q9]={Vp,s.Gi,s.Ei}Qs no=[]V0{H}R v=Hg,m,jt,no)X v==w.q0)H vm(s,w,m,v);v4-=v*qa;S gw[3]={D,D+Uj-Uu,Uj}R g=-1;Y u2=1e5;E tg=Yg k T k<=0||k>=N)Q;S x=U[k-1],y=Y4 Ja]V z=(e&Ys*Wp-.002*((e V5*Ve)-v7[x]-vj[y]X z<u2)g=k,u2=z;}F t=0;t<3;t U9 k=gw[t];tg(k);cm[q9][t]=Xv(k-1);u0[q9][t]=Xv(k);}Yr=q9+1;k<=q7 Km Yu<3;j U9 x=cm[k][j]X x>=0&&Xv(Yp[x]+1)==u0[k][j])tg(Yp[x]+1)C g>0 Vo=U8 vt=Z jr[u],f6)R n=Z gl,nr[v])V qg=q9?-vl:0.,ml=Wf p9=q9?-vl-f4*xv:0.;Y ti=q9?f5*xv:0.;qx wp,ua;S rr=N,rs=N;P G ym=q9&&!pb;Y Xc=qg,jk=0.;S xx=vt+n;S gx=xx?cl:K3 z0=0,xm=1;S a0=U[g-1],b0=U[g];Zj jt=qb[a0][b0];uz::gn xo[64]R tc=xe.rm(s,g,xo,rq);tc=vu.nk(s,g,xo,tc)F t=-tc;t<gx;t+=t<0?1:2 I z=vt==n?(z0>>1)+((z0&1)?vt:0):z0;S i=g,j=g;if(z<vt)j=Yp[uo[u*24+z]Xl];Yl i=Yp[mj[v][z-vt]]+1;S vf=xm X++z0==xx)z0=0,++xm;if(t<0)i=xo[~t].K9=xo[~t].j,z0=0,xm=Qu(i==j||i==j+1)W Yo=Z K9),b=L K9)R xi=i==g?a0:Qw,yi=i==g?b0:i==N?N:X6],xj=j==g?a0:j?U[j-J9,yj=j==g?b0:U[j];Zj one=qb[xi][yj],ew=jt+(i==g?qb[xj][yj]:qb[xi][yi]);ll po=Z5[i],pp=Yk[i],O2=Z5[j]-po,P2=Yk[j]-pp;S k0=i>j?L a+1,b-vf):J0,a-vf),k1=i>j?Z K6,a+vf):Z N,b+vf)F zg=0;zg<(t<0?1:2);zg U9 k=t
<0?xo[~t].k:zg?k1:k0;if(k==a||k==b)W qx h;S h8=h.a=Z a,k),hj=L b,k),hk=h.b=a+b+k-h8-hj;h.c=hj-Qu(h8==D&&hj-1==Xt&&hk==gw[1]Um!w.zu&&(w.e8[h8]+hj-hk>8||w.e7[hk]+hk-h8>8)Xb xk=k?U[k-J9,yk=k<N?Y4:N;Zj A=one+qb[xj][yk K8[xk][yi],h1=ew+qb[xk][yk];h.ul=S(A&J5(h1&Ys;h.um=S(A J6(h1 V5;h.dC=(Z5[k]-po)*P2-(Yk[k]-pp)*O2;Y y3=v4+h.ul*Wp-X3*h.um-h.dC*J7;S d=w.zj(h)V co=J2(xw.zk T y3+qa*d+.72*xv<=p9)W y3+=co=xw.td(xi,xj,xk,yi,yj,yk)C y3+qa*d<=p9 Xb p=Hg,h,d,Yg z Kk y3<=qa*z+p9;}Q2 p==w.q0||y3<=qa*p+p9 Vs vw=v4+jh(s,h,1,qf)+co;Y jj=vw-qa*p;if(jj<=p9)W Hf>z2{Vp+h.dC,s.Gi+h.ul,s.Ei+h.um}R ix=q9;Yt ix<=q7&&mk[ix]!=z2)ix++X ix<=q7 Um jj>0 T vn.tb(s,h,jj)||!qp(s,h))W E z8=vu.ks(s,h,g)X q9&&kt){--kt;if(x6(s,w,h,p*qa,Wy(z8);Ya}}vu.tf(z8);vm(s,w,h,p);Ya}{E gy=Yg x,S y T x==N||y==N)Q 0.;Y q=Kr Ja]W2 q-(e&Ys*Wp+.002*((e V5*Ve);}V d8=L{gy(xi,yj),gy(xj,yk),gy(xk,yi)});jj+=Z ti,m9*d8)X jj<=(ym?Xc:qg)Xb x=U[h8],y=U[hj-1]X gm-nh[x][y]<p8)jj-=ta*xv;if(jj<=(ym?Xc:qg)||!qp(s,h)Um jj>qg T ym)ua=wp,Xc=qg,jk=ml;qg=jj;wp=h;ml=vw;rr=x;rs=y;}Xi h.a!=wp.a||h.b!=wp.b||h.c!=wp.c){ua=h;Xc=jj;jk=vw;}p9=L p9,(ym?Xc:qg)-ti);}}}E vx=[&](Kk yh&&q9&&ew.gt(s,w,g,v4,V9,q9);}X(Kt if(wp.b){cn::te t0=vu.ks(s,wp,g)X x6(s,w,wp,ml,Wy(t0);Ya}nh[rr][rs]=gm;if(ua.b&&!pb){pb=Yv cn::te t0=vu.ks(s,ua,g)X x6(s,w,ua,jk,Wy(t0);Ya}}Xd!(Kt}qx np;np.a=D;np.c=Xt;np.b=gw[1];np.dC=-Vt;np.ul=-Ws;np.um=-Wt;vm(s,w,np,-v);bg={xg,vn.at,gv};H}Zs bh{S pr=0,n K,ze K;Zy ji(Yd){++pr Us Vo=Y4,v=Xv(k+1)X n[u]&&ze[u]==v)n[u]++;Yl n[u]=1,ze[u]=v;}}Y zk Yf Ua n[a]&&ze[a]==b?Kl Y(n[a])/L pr,1)):0.;}}xp;Zs tj{using t9=Zp;M Y7 hl=3841,he=8192,h9=12288,hc=4096;Zs Arc{Xu v,kq;Jk cp{S bj,qm;Y jl;Jk Set{t9 z2;S bk;ll xy;t9 sig;Jk Map{Set jm[hl+1]R qk=K3 ke[he]={};Xe Vf[4][hc],qm[4][hl+1];Zy jd(){qk=0;memset(ke,0,Jh(ke));memset(Vf,0,Jh Vf)V3 jf(t9 x){Zn g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yt ke[g]&&jm[ke[g]].z2!=x)g=(g+1)&(he-1)W2 g V3 kz(t9 x,t9 sig=0 I&i=ke[jf(x)]X!i){i=++qk;jm[i]={x,-1,0,sig}F Qf<4;b++W1&w=Vf[b][(sig>>(b*12))&(hc-1)];qm[b][i]=w;w=i;}K0 i;}}bl[2];cp rt[2][h9];Arc bm K[h9];Xe p[hl]K;t9 z2[512],kk[hl],tag K,vy[hl]R n=K3 Jv=3840;Y zb=0.283,qm=zb;tj(){RNG r(93979)F z=0;z<512;z++){z2[z]=(Uy&~511ull)|z;if(z<505)tag[z]=Uy&~(t9(hc-1)<<((z&3)*12));}}Zy gh(Yd,Y q1 T q1<qm||n>=Jv||n>=hl-1)Q;X5(Vv,N,p[n++]);qm+=(.985-zb)/Jv W7 tk(Zw,Y kp,S xz=0,Y qf=1.){X5(Vv,N,p[n])R r=n+1-xz;Vm(kk,r,0);Vm(vy,r,0);Map*x=bl,*y=bl+1;cp*u=rt[0],*v=rt[1];x->jd();x->jm[x->kz(0)].bk=0;u[0]={N,-1,0}V z7=Xk*Ve;Y qg=V7;S U0=-1,nq=-1;Y x5=0;E w=[&]Yf){Zj h=qb[a][b]W2(h&Ys*z7-(h V5*X3;}R by[hl]Us Hm y->jd()F j=0;j<r;j U9 v=p[j+xz][k];kk[j]^=z2[v];vy[j]^=tag[v];by[j]=y->kz(kk[j],vy[j])V3 q=K3 cg=Y4,kg=k?U[k-J9;x5+=w(kg,cg)Jp[k]*jo[cg]*q5*qf;J h=1;h<=x->qk;h++){Set&kc=x->jm[h]X kc.bk<0)W J Qf<4;b++)J t=y->Vf[b][(kc.sig>>(12*b))&(hc-1)];t;t=y->qm[b][t]){t9 q6=kc.z2^y->jm[t].z2;S z=q6&511 X(z&3)!=b||z>=N||q6!=z2[z]||lo[z]>k||hi[z]<k Vs vw=-1e30;S arg Qn i=kc.bk;i>=0;i=u[i].qm Uh f=u[i].jl+w(u[i].bj,z)X f>vw)vw=f,arg=i;}vw-=kc.xy*jo[z]*q5*qf;Set&to=y->jm[t];to.xy=kc.xy+hh[z]X q>=h9)W bm[k][q]={(Xu)z,(Xu)arg};v[q]={z,to.bk,vw};to.bk=q;if(t==by[r-1]I ze=k+1<N?U[Uc:N;Y f=vw-x5+w(z,ze)-w(cg,ze)X f>qg)qg=f,U0=k,nq=q;}++q;}Xd!q)Yx V2(Wb;V2(x,y)C U0<0)Q;E yo=U;Yr=U0;k>=0;k--W1 a=bm[k][nq];nq=a.kq;yo[k]=a.v C q3(yo)&&w7(yo)>s.h7()+V7 T zy(yo)<=B)s.jd(yo),Vh Xi qf<2.5&&Zq<kp)tk(s,kp,xz,qf==1.?1.5:2.5);}}};M tj
wq;Zs Flow{Zp tl K[8]={};Xe kq K={},p4 K={}R tn=Wf vm=1.,nov=1.,wr=1.,wt=-1.;Zy yp(Yd,Y qu I dif=0,kz=0,ru=0 Us Vo=Y4,v=k==We?N:U[Uc;Zp&ke=tl[u][v/64],h=Up(v&63);dif+=v!=kq[u];kz+=!(ke&h);ke|=h;ru+=Z 12,abs(p4[u]-k));p4[u]=k;kq[u]=v C++tn==1)Q;Y z=dif+.03*N;vm+=.2*Qr(dif)/N-vm);nov+=.2*(kz/z-nov)V bn=Xp ru/(9.*z)-(1.23-.46*qu),-.55,.55);wr=exp(0.5625*bn)V gz=nov;if(wt<0&&qu<kr&&qu>=.18&&gz<0.07){wt=qu;kr=qu;}}}v0;Zs bo{S mo=1,g0=12,rw=5;S rx=2048,wg=5;Y bp=.35,zb=.28;Zs bq{ll qr;Y z2;S cb,jj,f8,q6;Jk List{bq a[16]R n,br;Zy put(bq q I j=n++;Yt j&&a[j-1].z2<q.z2)a[j]=a[j-1],--j;a[j]=q;}Jk nt{qx m;S mid=0,q6=Wf qv=0,z2=0;};Xq g1(Y amp,Zn we,K1,Un amp*ux[((we^Zn(u*509+v))*0x9e3779b9u)W4];}G g2(Yd,P qc&w,S h,Y6,Y z9,Y nu,Zn we,nt&yo){List zf[41],q2[41]R tp[2]={};Xr z7=Xk*Ve;P G cq=vg+s.hg>=1.;Vk f=U[h-1],t=U[h];Zn kn=qb[f][t]F zg=0;zg<2;zg U9 n=zg?N-h:h;E g3=zg?q2:zf;J kh=0;kh<=Z n-1,g0);kh U9 i=zg?h+kh:h-kh;K1=zg?X6]:Qw X Uk(u,h-1+zg)>8||(!kh&&mo==2))W E&q=g3[tp[zg]];q.n=0;q.br=u X!kh)q.put({0,0,h,0,0,0});Yl J xm=1;xm<=Z n-kh,rw);xm U9 c=zg?i+xm:i-xm;qx m;D=zg?h:c;Uu=i;Xt=(zg?c:h)-1 X!qp(Xx)Yx S q6=Hg,m,Jq,[]V0{H}Q2 q6==w.q0 Xb p=c?J3-J9,d=c<N?J3]:N;Zn jt=qb[p][d K8[Qw][X6]];Zn jv=zg?qb[p][t K8[Qw][d]:qb[p][X6]K8[f][d]R g=S(jv&J5(jt&Ys,r=S(jv J6(jt V5;ll cr=(Z5[Uj]Jp Qo*(Yk[i]Jz[D])-(Yk[Uj]Jz Qo*(Z5[i]Jp[D]);q.put({cr,g*z7-r*X3-cr*J7-q6*qa,c,g,r,q6})C q.n)++tp[zg];}}Yz<tp[0];a++)J Qf<tp[1];b++W1&x=zf[a]Qs&y=q2[b]R u=x.br,v=y.br X(u==f&&v==t)||(mo==3&&u!=f&&v!=t))W Zn e=Q8 R g=S(e&J5(kn&Ys,r=S(e J6(kn V5 V vo=g*z7-r*X3+z9;Y wu=g1(nu,we,Wb V ub=Qp;U7 W1&l=x.a[i]X cq&&l.z2+y.a[0].z2<ub)Yx Yu<y.n;j++W1&z=y.a[j]X cq&&l.z2+z.z2<ub)Yx qx m;D=l.cb;Xt=z.cb-1;Uu=Wu+1;m.j=Xw;Ws=g+l.jj+z.jj;Wt=r+l.f8+z.f8;Vt=l.qr+z.qr;S q6=l.q6+z.q6;Y d=U6,qf)-qa*q6;if(d+z9<=0 Vs za=d+z9+wu;if(za>yo.z2)yo={m,h,q6,d,za},ub=Qp;}}K0 yo.mid!=0;}Y0 tq(V6,P nt&yo W1&m=yo.m;S h=yo.mid;E b=W8 X Uu<h)rotate(b+D,b+Uu,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uj)Kj,yo.q6);}G ry(Vz zr,Y6 I h=1+X7(We)X x4&&X7(8)<wg)h=Z We,Qj+1);nt a;Zn we=Uy X!g2(s,w,h,V9,p7[we&4095]/zr,bp/zr,we,a))H tq(s,w,a)Qy}};Y0 ki(Yd){Yz<N;++a){m6[a]=-1e9;J c:zd[a])m6[a]=L m6[a],sv(a,c)*Xk Vq(a,c)-pt*vj[c]);}}Y0 g4(V6,Zn qe){x2=!x2;V2(hh,jo);V2(zx,xq);V2(pf,v6);Ji(y5.Z0,y5.Ut);Xn I l=lo[i];lo[i]=We-hi[i];hi[i]=We-l;fb[i]={S(hh Qo,Jf};V2(v7[i],vj Qo;xc[i]=0;Yu<i;j++){V2(SR[i*N+j],SR[j*N+i]);V2(p5[Uo,p5[j]Qo;V2(ce[Uo,ce[j]Qo;V2(qy[Uo,qy[j]Qo;V2(nh[Uo,nh[j]Qo;}}Ka<X8;t U9 a K;Vm(a,N,-K4 Zz{S v=Vy[t]X v>=0)a[v]=u;}Wo Vy[t]=a[u];}qj.uv()Qs rz=[&](qd&x){Ji(x.p.Z0,x.p.Ut);x.zt(0,We);};V2(zl,zo)X xp.pr){bh fk{};fk.pr=xp.pr;Vm(fk.ze,N,-1)Vd a U9 b=xp.ze[a]X b>=0)fk.ze[b]=a,fk.n[b]=xp.n[a];}xp=fk C v0.tn I jt K;Vm(jt,N,N)Vd a++){jt[v0.kq[a]]=a;v0.p4[a]=We-v0.p4[a];}X5(jt,N,v0.kq)Vd a++){v0.tl[a][N/64]&=~(Up(N%64))F Qf<a;b++W1&x=v0.tl[a][b/64]Qs&y=v0.tl[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Up(b%64),y^=Up(a%64);}}}rz(s);rz(xs);w.jd(s)Us)Ha[Uc=Ha[k]+w.hj[k];Yj<Hb;i++)Ji(wq.p[i],wq.p[i]+N)R ct K,cu K;Wo{Yo=U3,b=Ue F v:zx[u])a=L a,Xw+K4 Ur)b=Z b,Xw-1);ct[u]=a;cu[u]=b;}Xr td=.47,dis=.65,qr=.72;Wo Xm)if(qy[Xs>-100. I i=Wu,j=Xw;E tr=Yg a,Qt,S d I qz=k-(d<k)V g5=Y((Z5[k]Jp[d])*jo[a]-(Yk[k]Jz[d])*hh[a])*q5;S vf=J0,L ct[a]-qz,qz-cu[a]))W2 qr*Xp g5,-.4*xv,2.*xv)+dis*xv*Kl.24*vf);}V rd=Z tr(u,j,i),tr(v,Q7,j));qy[Xs=sv(Wb*Xk-Jl(Wb-.075*ce[Xs
-td*(rd+xv*.55*abs(i-j)/N);}k6(Ht);ki(s);pw(s);}M Y7 u3=32,ts=5;M constexpr Y t5=.29,bt=1.3;U1 arch(Vz zr,Y6 Vo=X7(N)X x4&&X7(3)Qq)u=yb[X7(x4)]R v=ye[u][X7(32)]Xl;if(X7(3)Qq&&nr[u]){v=u;u=mj[v][X7(Z nr[v],5))]V3 b=Wu+1,c=Xw X b+2>c Wg l=Z b,1+X7(ts)),q=Z N-c,1+X7(ts)Q2 X7(2))l=zo[u]X X7(2))q=zl[v]R a=b-l,d=c+q;if(a<0||d>N Wg d6=L{b+1,U3-4,Vb-5}),d7=Z{c-1,Ue+6,X1+5}Q2 d7<d6)H ll h8=Vl,h0=Z5[d]Jp[c],hd=Vr,h2=Yk[d]Jz[c]R Vc[d-1],i=a?K5-J9,j=d==N?N:U[d],f=U[b],t=J3-1];Zn kz=qb[i][f K8[t][j]+Q8;Zn sub=qb[i][x K8[u][f K8[t][v K8[y][j]V wi=bt/zr;Y qg=0;bo::nt yo;J h=d6;h<=d7;h U9 k=U[h-1],z=U[h];Zn A=kz+qb[k][x K8[y][z],B0=sub+qb[k][z];qx m;Jm=b;m.j=c;Xt=d-1;Ws=S(A&J5(B0&Ys;Wt=S(A J6(B0 V5;Vt=(Z5[h]Jp[b])*hd-(Yk[h]Jz[b])*h8+(Yk[c]Jz[h])*h0-(Z5[c]Jp[h])*h2;Y jk=p7[Uy&4095]*wi;Y g6=Ws*Xk*Ve-Wt*2.e-6-Vt*J7+jk;if(g6+qa*Jq<=qg)W qx p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;E no=[]V0{H}R zf=Hg,p,w.zj(p),no)X zf==w.q0 Xb q2=Hg,p2,w.zj(p2),no)X q2==w.q0 Vs q6=U6,qf)+jk-qa*(zf+q2)X q6<=qg||!qp(s,p)||!qp(s,p2))W qg=q6;yo={m,h,zf+q2,q6,q6}C!yo.mid)H bo::tq(s,w,yo)Qy}Zs Drift{Xu lag[32]K;S at=Wf bv=-1;Y yp(Yd,S n,Y nw,S kx,Y uc,Y kf I u4=0,xg=at++%n;Xn Vo=X6],v=Xv(Q7);u4+=lag[xg][u]!=v;lag[xg][u]=v C at<=n)Q 1.;Y u5=(u4+.05*N)/(kx+.05*N)V cg=(N*(1.-exp(-uc*8192*n*.46/N))+.05*N)/(nw+.05*N)V rel=Xp u5/cg,.35,2.5)X bv<0)bv=rel;bv+=.17*(rel-bv)W2 pow(bv,kf);}}bw;Zs Purse{Y c K,p K,r3 K,bb K;Zy jv(){X5(v7,N,r3);X5(vj,N,bb);X5(v7,N,c);X5(vj,N,p)W7 bx(){X5(r3,N,v7);X5(bb,N,vj)W7 g7(Yd Uh v1=.05;Y wk=.92;Y r4=.1;J i=1;i<N;i++Vo=Qw,v=X6];Zn q=Q8 V g8=(q&Ys*Wp-(q V5*X3;Y err=g8-c[u]-p[v]V d=v1*Xp err,-xv,xv)V r=.5;c[u]+=r*d+r4*v1*(r3[u]-c[u]);p[v]+=(1.-r)*d+r4*v1*(bb[v]-p[v]);}Y y=0;Xn){v7[i]=r3[i]+wk*(c[i]-r3 Qo+y*.5;vj[i]=bb[i]+wk*(p[i]-bb Qo+y*.5;}}}ud;Zs Filter{Y ue=-0.9926;G mp(Yb,Y g6,Y z9,Y q1,Y zr,Y qf,Y mq,G paid,P qc&w,Y qa T g6+z9<mq-1.78*xv)H E jb=Vw T i<0||j==N)Q 0.;S x=X6],y=U[j];Zn q=qb[x][y]W2(Kr-(q&Ys*Wp+(q V5*X3)/xv;};Yi=Uj;Y d0=jb(a-1,b),d1=jb(K6,c),d2=jb(c-1,a)V h=L{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})V q=(g6+z9)/xv;Y z2=(0.37025)*(1.)+(0.1487)*(q1)+(1.2146)*(1./(zr*xv))+(0.09235)*(Kl z9/xv))+(0.4611)*(Z 2.,q))+(0.2091)*(h)+(-0.895)*(g)+(-0.2493)*(Xp Vt*J7/xv,-1.,1.))+(-0.46725)*Qr(q1>=kr))V p0=jb(a-1,a),p1=jb(K6,b),p2=jb(c-1,c);z2+=(1.4348)*(L{p0,p1,p2}));z2-=(0.273175)+.9926;G bz=z2>=ue;ue=Xp ue+.0022*(bz-(.72*(.45+q1))*paid),-6.,2.)W2 bz;}}ny;Zs Shuttle{S p K,at K,m,b3 K={},b4=0;ll A K={},he K={Jk jy{S v[9],n=0;ll o=0,h=0,c=0;Zy kz(K1){v[n++]=u;c+=o*J8;o+=hh[u];h+=J8;}}x;Zs ex{S g=0,e=0;ll mr=Wf nz=0;}t;S r5(Yo Ua a<0||a>=m?N:p[a]W7 xg(){Yj<m;i++Vo=p[i];at[u]=i;A[Q7]=A[i]+hh[u];he[Q7]=he[i]+J8;}U7)at[x.v[i]]=-1;}ex j6 Yf,P jy&y)P{K1=r5(a-1),v=r5(b)Qs b5=[&](P jy&r Kk r.n?qb[u][r.v[0]K8[r.v[r.n-1]][v]:Q8;}Qs z5=[&](P jy&r W1&z=xw.z5;Q r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[Xs;};Zn l=b5(x),r=b5(y)W2{t.g+S(l&J5(r&Ys,t.e+S(l J6(r V5,t.mr+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(he[m]-he[b]),t.nz+(xw.zk?z5(x)-z5(y):0.)}W7 yq Yf,P jy&y,P ex&v){Uq+a+x.n,p+b,(m-b)*Yw);U7)b3[p[a+i]=x.v[i]]=b4;m+=x.n-y.n;x=y;t=v;xg();}G d5(Vz zr,Y6){++b4;S root=x4&&X7(2)?Qj:X7(N)R xx=4;m=N;x=jy{};t={0,0,Vp,0.};X5(Vv,N,p);X5(Z5.data(),N+1,A);X5(Yk.data(),N+1,he)R jf=0;ex jl;jy Vf;Y xn=-1e12;Yu<4;j U9 xm=1+X7(xx),a=Xp root+1-xm+X7(xm),0,N-xm);jy y;Yj<xm;i++)y.kz(p[a+i]);ex v=j6(a,a+xm,y)V qv=Wp*v
.g-Ke+v7[p[a+xm-1]]+vj[p[a]]+.3*r.d9()/zr;if(qv>xn)xn=qv,Vf=y,jl=v,jf=a;}yq(jf,jf+Vf.n,Vf,jl)V z9=p7[Uy&4095]/zr;J q9=0;q9<16;q9 U9 u2=0,xn=m,f=x.v[0],l=x.v[x.n-1];U7 Vo=x.v[i]F a:zx[u])u2=L u2,at[a]+K4 b:xq[u]Ux at[b]>=0)xn=Z xn,at[b])C u2>xn+xx Wg qg=-1,yr=-1,gr=Wf qv=-1.e12,d8=0;ex v1,U0;jy uk;S cv=5;E zw=Yg g9,S Wr){jy y;J n=0;n<=xx;n U9 a=g9-Wr*n,b=a+n;if(Wi>m)Yx if(n Vo=p[Wr?a:K6]X b3[u]==b4)Yx if(Wr){y=jy{}F q=a;q<b;q++)y.kz(p[q])Wa y.kz(u)C a>xn||b<u2||(!q9&&!n))W ex v=j6(a,b,y)V br=Wp*v.g-Ke+z9 X!n Uh jj=us(s.hg,Xk,Ve*v.g)-Ke+z9-(v.mr-Vp)*q5*qf;if(jj+w.za*qa<=d8||vn.at-vn.gp[vn.xg(v.mr,s.Gi+v.g,s.Ei+v.e)]<=32 Xb d=0 X!w.zu){Xn Vo=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.qs(u,i)X h>8){d=w.q0;Yx}d+=w.zi[u]*h;}}jj-=qa*(d-w.za)X d!=w.q0&&jj>d8)d8=jj,yr=a,U0=v,gr=d;W}Y d=0 X!w.zu)U7 Vo=x.v[i],r6=a+i;d+=w.zi[u]*L{0,U3-r6-n,r6-Ue});}ll mr=t.mr+x.c+A[a]*x.h+(he[m]-he[b])*x.o+Z x.o*y.h,y.o*x.h)V z2=br+v7[y.v[n-1]]+vj[y.v[0]]-J7*(mr-Vp)-qa*d;if(z2<-.54*xv)W z2+=.26*r.d9()/zr;if(z2>qv)qg=a,uk=y,qv=z2,v1=v;}};zw(jf,0)X u2<=xn)zw(u2,0),zw(xn,1);Yj<Z cv,jr[l]);i U9 a=at[uo[l*24+i]Xl]X a>=0)zw(a,1);}Yj<Z cv,nr[f]);i U9 b=at[mj[f][i]]X b>=0)zw(b+1,0)C yr>=0){yq(yr,yr,jy{},U0);X5(p,N,Vv);s.Gi+=U0.g;s.Ei+=U0.e;Vp=U0.mr;s.km();s.zt(0,We);qx h;h.c=We;w.ji(s,h,gr-w.za);vn.ks(s)Qy}if(qg<0)H jf=qg+x.n;yq(qg,qg+uk.n,uk,v1);}H}S r7(Vz q1,Y zr,Y6 T q1<.065||q1>.958)Q 0;Q d5(s,w,r,zr,V9);}}n5;Y0 ea(Zw,X2,Q4,Y bp=Vj,Y mu0=Ju T bp>.5&&N>=50)ko(Wl);ud.jv();xw.jd()V uf=.12;Xr r8=0.11,b6=1,b7=0.982,CH=0.059,fade=.058;Vk mo=1,qo=4,wg=6;Xr eb=1.82,t6=.35,pEnd=0.747;ng=2;rg=.6;Y qq=1./pn;j7=29000/(qq*100+.002);Vx){xc[i]=0;Yu<N;++j)p5[Uo=S(j7*(qq*sv(K9)-Jl(K9)));}j7*=q5;Xr r9=0.874,fy=1.4,rho=.27,vi=.05;Y bv=-1;S ec K;Xn)ec[X6]]=Xv(Q7)R ys=8;Vk ha=256;ch=1.18;uy=1;rk=7;cj=5;if(N>=50)for(Y&d:ux Uh u=(Y5(1048576)+.5)/1048576.;d=-log(-log(u));}m9=.82;f4=.34;f5=.7;xv=Xy;yg=12;wn=1.63;cl=30;f6=5;kr=.039;Xr ed=0.76,gateW=1,n6=1.5;Vk fl=8;ta=.30;p8=3;Xr lose=2.52;gl=f6;if(gl&&N>=50)z3()V qu=0;Xr ramp=lose*1.875,cw=.018;Vk liftR=7;wm=4;yf=6;fv=4;fx=GAP;Yj<4096;i++)p7[i]=-log((i+.5)/4096.);e4=13;ya=4;ft=2;GAP=6;fu=6;e5=1.5;kg=.06;e9=.05;P G b8=N>=20,q8=bp>0.5;if(q8){X8=qj.jf=0;Vm(zl,N,1);Vm(zo,N,1);}Y zn=0.001+38.0*Z 0.01,Xk)V T0=b8?zn*(q8?0.38:0.135):bp*pz(s,qw,1)V Tend=b8?zn*0.055:T0*1e-4;Y zr=Vj/T0,adj=Ju;long ze=Wf zb=Zq,ee=Vj/L 1e-9,qi-zb);Vh long zz=0,zh=0;qc ju;qd peak;Y xn=-Z9 R b5=0 Zi P E&ke:xq)b5+=S(ke Z3);P Zn qe=N<50?0u:(4*b5<N?6:13);Vk fq=15-mo;if(qe)fr(qe);G v5=W9&&Vp<=B;if(v5){Vm(ju.zi,N,4);ju.jd(s);ju.zu=Yv Wo if(U3||Ue!=We)ju.zu=Zl}Y yt=Vj;S z6=0;Xr m4=(W9)?k7(s):Ju;Y qa=Ju,qf=Vj;E k9=[&](){v5=Zl if(!Qa)Q;E p=ja(U)X q3(p)&&zy(p)<=B)s.jd(p);Yl s=xs;Qa=0;Vh}R yu=0,mid0=0,late0=Wf u6=.625;Y tt=.385;constexpr Y sens=.92,b9=1.1,db=.28;Y7 tau=15;M bo n7;RNG dd(qw.s^0xabb195c18ULL);RNG grow(qw.s^0xc0371793ULL)Zi;;zh++T(zh&255)Qq Uh t=Zq;gm=1+p8+S(zh>>10)Je*ee;qu=q1;ew.uw=q1;yg=q1<.44?12:12;ys=q1<.42?10:11;ft=3+(q1<.45?-1:1)*Qu(v5&&q1>=tt&&q1<.956&&!(zh&16383)){tt+=.25;uf=q1;ud.bx();g4(s,ju,qe);xe.xg();ud.jv();xn=-1e20;E df=[](E ke I kq K;Vm(kq,N,-1);Xn)if(ke[i]>=0)kq[ke[i]]=i;X5(kq,N,ke);};df(ec);Ye<Z tau,bw.at)Km df(bw.lag[k])C v5&&q1>=uf){uf=q1+.052;if(q1>=.12&&q1<.959)xw.ji(s,q1);Yl xw.zk=0. C v5&&yh&&!(zh&2047)){zz+=n5.r7(s,ju,grow,q1,zr,V9)C v5&&q1>=t5&&!(zh&(u3-1)))Yu<L 1,256
/u3);j++)zz+=arch(s,ju,qw,zr,V9)X v5&&n7.mo&&q1>=n7.zb&&q1<.982&&!(zh&(n7.rx-1))&&n7.ry(s,ju,dd,zr,V9))++zz;if(W9&&q1>=.08+xp.pr*.15)xp.ji(s)X W9&&!(zh&16383))v0.yp(s,q1)X W9 T!Hb&&q1>=wq.qm){ud.bx();ko(Xk);k6(Ht);ud.jv();}wq.gh(s,q1)C W9&&q1>=u6&&q1<.975&&!U5){u6+=.085;qd b=xs;Y f=xt;wq.tk(b,qi,J0,Hb-960)Q2 xt>f+V7&&xt-s.h7()+qa*Qa>(qf-1)*(xs.qr-Vp)*q5){s=xs;if(v5){Qa=0;ju.jd(s);}}Xd N>=20&&(zh&16383)Qq T!zh||(zh&Xo==0)ki(s);pw(s)C qe T q1>=.03 T!(zh&4095))ud.g7(s)C Kp)vk(s,qw)X q8&&(zh&4095)Qq Uh f=s.h7(Q2 f>xn){peak=s;xn=f C(zh&(xe.js?32767:Xo)Qq T xe.js&&X8==16 T!(yu%8))qj.jf=12+late0++%4;Xi!(yu%2))qj.jf=6+mid0++%6;Yl qj.jf=yu/2%6;}yu++;qj.gh(peak);xe.xg();xn=-Z9;}Xd(zh&511)Qq Vo=U2 zh>>8)%N);fn(s,u);fn(s,(u+1)%N);wl(s,u);wl(s,(u+1)%N);fp(u,qe);fp((u+1)%N,qe)C q8)qf=Vj+t6*m4*L Ju,Vj-q1/pEnd);Xi mu0>Ju)qf=Vj+mu0*L Ju,Vj-1.2*q1)C v5 Uh u=q1/b7;if(u>=Vj)k9();Yl{if(zh&&!Qa)++z6;if(zh&&Kp){yt=Xp yt*exp(.10*(CH*.18-z6/32.0)),.04,4.0);z6=0 X!ju.zu&&(zh Xl)Qq)ju.gi(s);}qa=zn*.075*.25*yt*pow(2.0/.075,u*u);}Xd b8&&zh&&Kp Uh rate=(zz-ze)/8192.0;Y decay=qe&&q8?fade:0.01;Y uc=eb*(qe?1.2:Vj)*(q8?0.019:0.003)*pow(decay,q1*(1+r8*(1-q1))*b6)R yv=0;Xn I&h=ec[X6]],v=Xv(Q7);yv+=h!=v;h=v;}Y nw=N*(1-exp(-fy*uc*8192/N))V u5=yv/(nw+.02)X W9){u5*=v0.wr;if(q1>=db)u5*=b9*bw.yp(s,tau,nw,yv,uc,sens)C bv<0)bv=u5;bv+=(u5-bv)*rho;Y v1=Xp-vi*log(.025+r9*bv+(1-r9)*rate/(uc+1e-6)),-.06,.06);adj=Xp adj+v1,-1.8,Vj);ze=zz;}zr=Vj/(T0*pow(Tend/T0,q1)*exp(adj));}vl=wn/zr;qx m;Y x5=-Qu(qe&&zh%ha==0 T!f3(Wj,zr,qf,v5?qa:0,x5))W}Xi qe&&(qw.s>>60)<(Zn)mo T!((qw.s&7)?rh(Wj,qo,wg):four(Wj,qo,wg)))W}Xi qe&&U2 qw.s>>60))<mo+fq T V0(qw.s>>48&15)<ys T!fan(Wj,zr,V9*Z 10,Qa),x5))W}Xi!rf(Wj))W}Xi!j6(Wj,qe)Vs d=U6,qf)X v5){d+=xw.kz(Xx R jt=ju.zj(m)V z9=Jg;E dh=[&]Qr mq T V4||qu<cw)Q;Y wv=z9*(lose+qu*qu*ramp)X qu>=kr+.01&&d+wv<=mq&&U2 qw.s>>34)&15)<fl T d+wv+n6*xv<=mq&&d+z9+1.78*xv<=mq)Q;E jb=[&]Yf T Wi>=N)Q 0.;S Vc[b]Ja]W2 Kr-(e&Ys*Wp+(e V5*X3;}V d8=L{jb(D-1,Uu),jb(Xt,D),jb(Uu-1,Uj)});wv=gateW*wv+ed*d8 C ny.mp(s,m,d,z9,qu,zr,qf,mq,d+wv>mq,ju,qa)&&qp(Xx){q7=qu>=kr?yg:J2(x6(s,ju,m,d+z9,V9,q7)){vn.ks(s);++zz X!Qa)Vh}}}X d+z9+qa*jt<=0){dh(0);W}E xu=Yg x Kk d+z9<=qa*x;}R q6=ju.zq(s,m,jt,xu)X q6==qc::q0||xu(q6)T!V4&&qu>=cw I z0=U[D],z1=U[Uu]R gr=ju.zu?0:ju.qy[D]*ju.qs(z0,D+Uj-Uu)+ju.qy[Uu]*ju.qs(z1,D);dh(qa*(gr-jt));}W}if(vn.tb(s,m,d+z9-qa*q6)Um!(V4==2?wh(Xx:V4?jq(Xx:qp(Xx)T!V4&&S(qw.s>>50&15)<liftR&&lift(s,m,ju,z9,V9,qw)){zz++X!Qa)Vh}W Xd!V4){G done=Zl if(!yh&&qu>=kr&&qu<=.953&&d<qa*q6){q7=yg;done=x6(s,ju,m,qa*q6,V9,q7)C!done)vm(s,ju,m,q6)Wa{xd(Xx;ju.ji(s,m,q6);}vn.ks(s)Wa{if(d<0&&d+(Jg)<=0 Um!jg(Xx)W xd(Xx;}zz++X!Qa&&(d>0||v5||qf!=Vj)&&Vp<=B)Vh}ud.bx();k9();Vh x4=0;}M uint16_t jz W3;Xj zm=0;Y0 up(T!Hb){zm=0;Q;}Vx)memset(jz[i],0,Jh(uint16_t)*N)F r=0;r<Hb;++r){P Xe*ke=wq.p[r];Ye+1<Qd)jz[ke[k]][ke[Uc]++;}zm=Hb;}Q3 j2 Yf T Wi<0||a>=N||b>=N||!zm)Q Ju;Q Z Vj,Y(jz[a][b])/zm);}LX Zs Band{using t9=Zp;Zs vp{t9 a,b;vp operator&(vp x Ua{a&x.a,b&x.b};}vp operator|(vp x Ua{a|x.a,b|x.b}W7 t4(Qt){Hh|=Up(k&63)W7 del(Qt){Hh&=~(Up(k&63))V3 Vf(Ua a?Y8(a):64+Y8(b)V3 pop(T a I i=Y8(a);a&=a-1;Q i V3 i=Y8(b)+64;b&=K6;Q i;}G has(Qt Ua(Hh>>(k&63))&1 V3 qk(Ua Jw(a)+Jw(b);}operator G(Ua a||b;}};M vp qt(S i Kk{i<64?(Up i)-1:W5,i<=64?0ULL:(Up(i-64))-1};}M Y7 hl=128,he=1<<16,hf=1024,h9=24;Zs Job{S at,to,dj,t7,kc,ze,xm,qi;ll o,p;vp
zx,ef;Jk Line{vp y3,eu;S tm,ze;Zn hash;Y qv;Jk Ed{Y g6,f;Zn code;S src;Xu vq;Jk Back{Xu eg,vq;}R qo=244,ms=15,xx=112,t8=6;Y x7=1.;Y rd=0.188,wu=.044,dk=.24,disp=.12;S mt[hf*(h9+8)]V eh=.11,bins=126;Y dl[4096]V ej=.1,mix=1.37,ys=0.81,grip=1;S brk K={}R tries=5,land=2;Y n8=1.04,dm=.6,wide=1.4;Qe>mp(J4 I n=Z{N,126,xx/2+Y5(xx)}Q2 Wc>=ys I zb=Y5(N-n+1)X Y5(5)Qq)zb=Y5(2)?0:N-n;Vm(brk,N,1)W2{zb,zb+n}V3 qk=Z land,(n+10)/11)V jw=Xy,dn K,vw K;S va K,vo[2]R zf=N,q2 Qn i=1;i<N;i U9 a=Qw,b=X6]V ev=sv(Uv*Xk-Jl(Uv;dn[i]=(ev-grip*(v7[a]+vj[b]))/jw+mix*(zm?j2(Uv:xp.zk(Uv);va[i-1]=i;}dn[0]=.5;Y g=1.e6;S Vf=Y5(N),Xc=Y5(N)F r=0;r<tries;r U9 i=1+Y5(We),a=Qw R ey=Z jr[a],14)X!ey Xb u=zd[a][Y5(ey)]R j=Wu X!j||abs(j-i)<n/6||abs(j-i)>dm*N Vs b=dn[i]+dn[j]+(v7[a]+vj[u]-sv(a,u)*Xk+Jl(a,u))/jw;if(b<g)Vf=i,Xc=j,g=b;}vo[0]=Vf;vo[1]=Xc;Y fuzz=ej*(.5+Wc)V w=wide*Z N,L n,S(n*(1+Wc))))F i=1;i<N;++i I d=N;Yu<qk;j++)d=Z d,abs(i-vo[j]))V z=(d*qk-.42*n)/w;Y near=z;vw[i]=near+n8*dn[i]-fuzz*ux[X4 Xl];brk[i-1]=0;}Uf(va,va+n-1,va+We,[&]Wh vw[a]<vw[b];});Ye<n-1;k U9 i=va[k];zf=Z i,zf);q2=L i,q2);brk[i-1]=1;}zf=J0,zf-1);q2=Z N,q2+1)X zf<n/6)zf=J2(N-q2<n/6)q2=N;Q{zf,q2}V3 kv=0,tab[he]={},loc[he],own K,j3[hl],xh;Zn z2[hl]V qv[hl][hl],dq[hl],kg[hl],z7,jw;ll po[hl],pp[hl]R pi[hl];Job vq[hl];Ed wc[hf*(h9+8)];Line Xf[hf],u1[hf];Back cx[hl][hf];Band(){RNG gen(212733)Zi E&x:z2)x=gen.qm();}Y w Yf)P{Zj e=qb[a][b]W2(e&Ys*z7-(e V5*X3 W7 n9(J4,S l,S r,G u9){jw=Xy;z7=Xk*Ve;S m=0;Vm(own,N,-K4 i=l;i<r;I j=Q7;Yt j<r&&!brk[j-1])++j;Job&z=vq[m++];z.at=i;z.to=j;i=j;}xh=m;if(u9)Ji(vq,vq+m);po[0]=pp[0]=pi[0]=0;Yj<m;i++W1&z=vq[i]R a=z.at,b=z.to;S u2=0,xn=N;Ub Vo=Y4;own[u]=i;u2=L u2,U3-k+a);xn=Z xn,Ue-k+a);}z.xm=b-a;z.dj=u9?r-xn-z.xm:u2-l;z.t7=u9?r-u2-z.xm:xn-l;z.o=Vl;z.p=Vr X u9)V2(z.o,z.p);z.kc=U[u9?K6:a];z.ze=U[u9?a:K6];po[Q7]=po[i]+z.o;pp[Q7]=pp[i]+z.p;pi[Q7]=pi[i]+z.xm;j3[i]=i;}sort(j3,j3+m,Vw Kk vq[i].t7<vq[j].t7;});Yj<m;i++)vq[j3[i]].qi=i;S zj=l?U[l-J9,qm=r<N?U[r]:N;vq[m].ze=u9?qm:zj;vq[m].kc=u9?zj:qm;E ek=[&]Wh u9?w(b,a):w(Uv;}F a=0;a<=m;a++Vo=vq[a].ze,b=a==m?0:a+1,v=vq[b].kc;Y z=ek(Wb;kg[b]=z;dq[a]=(u==N||v==N)?z*.5:((1-dk)*.5*(z+(u9?vj[u]-v7[v]:v7[u]-vj[v]))+dk*(u9?vj[u]:v7[u]));}Yj<=m;i++){Job&d=vq[i];d.ef={};d.zx={}X i<m)Yr=d.at;k<d.to;k U9 v=Y4 F a:(u9?xq[v]:zx[v])Ux own[a]>=0&&own[a]!=i)d.zx.t4(own[a]);}Y jp[h9]R nn=0,ind[h9]R k=i==m?0:Q7;Yu<=m;j++Uh zq=ek(d.ze,vq[j].kc)-kg[j]+dq[j?j-1:m]-dq[i];qv[Uo=zq/jw;if(zm&&j!=m&&j!=i&&j!=k Uh ns=u9?j2(vq[j].kc,d.ze):j2(d.ze,vq[j].kc)X ns>0.01)zq+=0.12*jw*ns C j==m||j==i||j==k Vs z=zq-disp*jw*(.014*abs(pi[k]-pi[j])+.2*Z 4,L{0,vq[j].dj-pi[k],pi[k]-vq[j].t7}))Q2 nn==ms&&jp[nn-1]>=z Xb t=Z nn,ms-1);Yt t&&jp Ko<z)jp[t]=jp Ko,ind[t]=ind Ko,--t;jp[t]=z;ind[t]=j;nn=Z nn+1,ms);}Yu<nn;j++)d.ef.t4(ind[j]);}}Zy ng(Zw,X2,S l,S r,G u9,Y kp){n9(s,qw,l,r,u9)R m=xh;Line*x=Xf,*y=u1;x[0]={qt(m),qt(m),0,m,0,0}R n=1,qg=-1,ix=Wf xn=1.e-12,u2=-1.;S ww=0,id0=-1;Y ev=rd*jw*(.4+1.2*Wc),eta=wu*jw*1.7*Wc V np=x7*q5/jw;ev/=jw;eta/=jw;Yj<4096;i++)dl[i]=eta*ux[X4 Xl];Ye<m&&n;k++Hm S ey=0;kv++R yw[256]={}V floor=u2-eh;vp ds={~qt(k+1).a&qt(m).a,~qt(k+1).b&qt(m).b}F j=0;j<n;j++W1&t=x[j];vp a=t.y3;S w=j3[t.eu.Vf()],yx=vq[w].t7,at=t.tm;if(yx<at Xb v=t.ze;vp u0={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u0.qk();vp vb=(u0|vq[v].ef)&a;S kn=u0.Vf(Q2 kn+1<m&&a.has(kn+1))vb.t4(kn+1)X yx==at)vb={},vb.t4(w);Yt vb
I i=vb.pop()Qs&z=vq[i]X z.dj>at||z.t7<at||(i!=w&&yx<at+z.xm)||(z.zx&a)Xb g=gaps+S(i&&a.has(i-1))+S(a.has(Q7))-Qu(g>t8)W ll hk=J2(i!=kn){vp b=a&qt(i);Yt b Vo=b.Vf()R e;if(u<64){t9 kk=(~b.a)&(W5<<u)X kk){e=Y8(kk);b.a&=(W5<<e)Wa{e=64;b.a=0;}}Yl{t9 kk=(~b.b)&(W5<<(u-64));e=64+Y8(kk);b.b&=(W5<<(e-64));}hk+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qv+qv[v][i]-hk*np;vp bj=a;bj.del(i)X bj.a==ds.a&&bj.b==ds.b Uh qr=d+qv[i][Uc X qr>xn)xn=qr,qg=k,ww=j,id0=i;}Zn h=t.hash^z2[i]R b=(h+z2[i]*13585u)W4;Y fit=d-ev*g+dl[X4&4095]X fit<floor&&n>qo/2&&h!=0 Xb e;if(tab[b]==kv&&wc[loc[b]].code==h&&wc[loc[b]].vq==i){e=loc[b]X d<=wc[e].g6)W yw[mt[e]]--Wa tab[b]=kv,loc[b]=e=ey++R bin=84+S(Xp(fit-u2)*bins,-84.,171.));yw[bin]++;mt[e]=bin;wc[e]={d,fit,h,j,(Xu)i};}}S t8=qo,vr=255;Yt vr>0&&t8>yw[vr])t8-=yw[vr--]X ey>=qo)u2+=(vr-84)/bins;Yl u2=L-2.5,u2-.2);n=0;Yz<ey&&n<qo;a U9 b=mt[a]X b<vr||(b==vr&&--t8<0)Xb j=n++Qs&c=wc[a]R i=c.vq;E&z=vq[i]Qs&t=y[j];t=x[c.src];cx[k][j]={(Xu)c.src,(Xu)i};t.qv=c.g6;t.y3.del(i);t.eu.del(z.qi);t.tm+=z.xm;t.ze=i;t.hash=c.code;}V2(x,y)C qg>=0 I ids[hl];ids[qg]=id0;ix=ww;Yr=qg-1;k>=0;k--W1 z=cx[k][ix];ids[k]=z.vq;ix=z.eg;}E p=U;Yo=u9?r-pi[qg+1]:l;Ye<=qg;k++W1&z=vq[ids[u9?qg-k:k]]F j=z.at;j<z.to;j++)p[a++]=U[j]C!q3(p))Q;if(zy(p)>B)x7=Z 32.,x7*1.35);Yl{x7=L 1.,x7*.91)X w7(p)>s.h7()+1.e-12)s.jd(p),Vh}}}Zy tq(Zw,X2,Y kp){Yt Zq<kp W1[l,r]=mp(s,qw)R a=r-l;ng(s,qw,l,l+a,Y5(2),kp);}}};Y0 dt(Zw,Q4){O>u7(N),wx(N);G vc=Yv Yt vc&&Zq<qi){vc=Zl Yz<N&&Zq<qi;a++)J xm=1;xm<=4;xm++)J dir=0;dir<2;dir++)J d=1;d<N;d++){qx m;V4=J2(dir==0){Jm=a+xm;Xt=Uu+d-1 Wa{Uu=a;Xt=a+xm-1;D=a-d C D<0||Xt>=N||Uu>Xt)Yx je(Xx X U6)>V7&&jg(Xx){xd(Xx;vc=Yv}Xd Hc)Yx Vx I fs=N,lp=-1;Wd:xq[X6]])fs=Z fs,Xw)F u:zx[X6]])lp=L lp,Wu);u7[i]=fs;wx[i]=lp;}Yz+2<N&&Zq<qi;++a I x=K5],cMax=Z{We,hi[x],u7[a]-1})F c=a+2;c<=cMax;++c I y=J3]X lo[y]>a||wx[c]>=a)W qx m{};V4=1;Jm=-1;Xt=c;uu(Xx X U6)>V7&&k4(Xx){xd(Xx;vc=Yv Yx}}}}Vh}Y0 x0(qd&x8,Uw&x3){qd x9;x9.jd(x3);G dw=x8.qr>B?x9.qr<x8.qr:x9.qr<=B&&x9.h7()>x8.h7()+V7;if(dw&&q3(x3)){x8=Q6(x9);ql(x8);}Jj wy(Zw,X2,S zf,S q2,Y kw){Zs cy{O>vd,wz;Zh<ll>xy{0};}xl[2];O>cz(N,-1),jp(N,0)R zg=0;Vk d5=1+Y5(6)F k=zf;k<q2;I kp=Z q2,k+1+Y5(d5))Zi;k<kp;++k Jy=Y4;cy&c=xl[zg];cz[v]=zg;c.vd.W0;jp[v]=S(c.vd Z3);c.xy.Zk c.xy.Wr()+U4);}zg^=1 C Qg.Y9)Q;J d=0;d<2;++d)Wd:xl[d].vd I yy=0;Uz Ux cz[u]==1-d)yy=L yy,jp[u]);xl[d].wz.Zk yy);}Vk n0=Kb Z3,n1=Qg Z3,ug=2*(n1+1);Xr q4=-1e100;J1>dp((n0+1)*ug,q4);Zh<Zn char>z4(dp Z3,0);Vk zj=Xv(zf-1),u1=Xv(q2);Xr mu=Wl;E ek=Yg u,Un mu*sv(Wb Vq(Wb;};dp[0]=dp[1]=0;Yj<=n0;++i)Yu<=n1;++j I xz=i*ug+2*j,k=zf+i+j;if(dp[xz]==q4&&dp[xz+1]==q4 Xb prev0=i?Kb[i-1]:zj,prev1=j?Qg[j-1]:zj;ll y4=L0+Z5[zf]+xl[0].xy[i]+xl[1].xy[j]F d=0;d<2;++d I h=d?j:i,other=d?i:j;P cy&c=xl[d]X h==S(c.vd Z3)||c.wz[h]>other Xb v=c.vd[h]X k<Vb||k>X1 Vs f0=dp[xz]+ek(prev0,v),f1=dp[xz+1]+ek(prev1,v)R v3=d?xz+3:xz+ug;dp[v3]=L f0,f1)-kw*Y(y4*Ul)/B;z4[v3]=f1>f0;}}S i=n0,j=n1,r6=i*ug+2*j;S d=dp[r6+1]+ek(Qg.Wr(),u1)>dp[r6]+ek(Kb.Wr(),u1);O>p=U;Yr=q2-1;k>=zf;--k I kq=z4[i*ug+2*j+d];Qb=d?Qg[--j]:Kb[--i];d=kq;}x0(s,p);Jj j4(Zw,X2,S qo,S el,Y kw,Q4){Zs em{S Jx,U0,uh,mv;ll xy,qf;};Zh<em>xh;O>ww(N)Vd I b=Z N,a+1+Y5(el));em u{a,b,0,N,Vl,Vr}F h=a;h<b;++h Jy=U[h];ww[v]=xh Z3;u.uh=L u.uh,Vb-(h-a));u.mv=Z u.mv,X1-(h-a));}xh.Zk u);a=b;}Vk n=xh Z3;qo=Z qo,n);Vk tu=1<<(qo-1),xx=2*qo,jm=tu*xx;Xr q4=-1e100;
O>dx(n*qo,0)F Xf=0;Xf<n;++Xf)Ka<qo&&Xf+t<n;++t){P em&u=xh[Xf+t]F h=u.Jx;h<u.U0;++h)J p:zx[U[h]]I nq=ww[p]X nq>=Xf&&nq!=Xf+t)dx[Xf*qo+t]|=1<<(nq-Xf);}}Xr z7=Wl;J1>bd(n*(4*qo+1))F a=0;a<n;++a)J b=J0,a-2*qo);b<Z n,a+2*qo+1);++b I x=U[xh[a].U0-1],y=U[xh[b].Jx];bd[a*(4*qo+1)+2*qo+b-a]=z7*sv(x,y)Vq(x,y);}J1>dp(jm,q4),qm(jm);Zh<Zn Xu>Wr((n+1)*jm);O>qk(tu),yz(1<<qo)F m=1;m<tu;++m)qk[m]=qk[m>>1]+(m&K4 m=1;m<(1<<qo);++m)yz[m]=(m&1)?1+yz[m>>1]:0;dp[qo-1]Qn kj=0;kj<n;++kj T(kj&7)Qq&&Hc)Q;fill(qm.Z0,qm.Ut,q4)F m=0;m<tu;++m I Xf=kj-qk[m]X Xf<0||Xf>=n Xb j5=m<<Qu(n-Xf<qo&&(j5>>(n-Xf))Xb qz=xh[Xf].Jx;ll y4=L0+Z5[qz]F kk=j5;kk;kk&=kk-1){P E&u=xh[Xf+Vn(kk)];qz+=u.U0-u.Jx;y4+=u.xy V3 j8=((1<<Z qo,n-Xf))-1)&~j5 Zi;j8;j8&=j8-1 I t=Vn(j8),b=Xf+t X(dx[Xf*qo+t]&~j5)||qz<xh[b].uh||qz>xh[b].mv Xb w0=j5|(1<<t),kh=yz[w0],v3=(w0>>(kh+1))*xx+qo+t-kh;Y qg=q4;S kg Qn z=0;z<xx;++z Uh vw=dp[m*xx+z]X vw==q4)W Yo=Xf+z-qo;if(a>=0)vw+=bd[a*(4*qo+1)+2*qo+b-a]X vw>qg){qg=vw;kg=m*xx+z;}Xd qg==q4)W qg-=kw*Y(y4*xh[b].qf)/B;if(qg>qm[v3]){qm[v3]=qg;Wr[(kj+1)*jm+v3]=kg;}}}dp.V2(qm)V3 z=max_element(dp.Z0,dp.Z0+xx)-dp.Z0 X dp[z]==q4)Q;O>p(N)R U0=N;J kj=n;kj>0;--kj I Xf=kj-qk[z/xx],nq=Xf+z%xx-qo;P E&u=xh[nq];U0-=u.U0-u.Jx Q5(W8+u.Jx,W8+u.U0,p.Z0+U0);z=Wr[kj*jm+z];}x0(s,p);Jj w1(Zw T N>18||Vp<=B)Q;Vk Jv=1<<N;Zh<ll>y4(Jv,L0),qg(Jv,B+1);Zh<Zn char>z4(Jv);O>yy(N,0)Qc)J p:zx[v])yy[v]|=1<<p;qg[0]Qn zv=0;zv<Jv;++zv T zv)y4[zv]=y4[zv&(zv-1)]+hh[Vn(zv)]X qg[zv]>B Xb qz=Kz(zv)F zf=(Jv-1)^zv;zf;zf&=zf-1 Jy=Vn(zf)X(yy[v]&~zv)||qz<Vb||qz>X1)W ll qr=qg[zv]+y4[zv]*Ul+U4*tz[v]R v3=zv|(1<<v)X qr<qg[v3]){qg[v3]=qr;z4[v3]=v;}}Xd qg.Wr()<=B){O>p(N)R zv=Jv-1;Yr=We;k>=0;--k){Qb=z4[zv];zv^=1<<Qb;}s.jd(p);Vh}}CW U1 w2(Zw,Q4){O>x3(N),yy(N)Qc)Uz)yy[v]|=1<<u;Zn en=0;G y2=Zl E e0=[&](E&&self,Qt,S zv,ll y4,ll qr,Y g,Y e)->Zy{if((++en&4095)Qq&&Hc)y2=Yv if(y2||qr>B)Q;if(k==N Uh f=w5(g)-Y(qr)/B-0.002*e;if(f>xt){s.jd(x3);Vh}Q;}Vu Ux!(zv&(1<<v))&&X1<k)Q;Vu T(zv&(1<<v))||(yy[v]&~zv)||Vb>k Xb ze=k?x3[k-1]:-1;x3[k]=v;self(self,k+1,zv|(1<<v),y4+U4,qr+Ul*y4+tz[v]*U4,g+sv(Hd,e+rv(Hd);}};e0(e0,0,0,L0,0,0,0)W2!y2;Jj uq(Zw,Q4 T N<=10||Hc)Q;Zh<O>>hk(N+1);Zh<ll>tv(N+1,L0)R eo=0;Ye<=Qd){Vu T X1<k)tv[k]+=U4;Xi Vb<k&&X1>=k)hk[k].W0;}eo=L eo,V0 hk[k]Z3)X eo>20)Q;}Zh<O>>ui(N+1,O>(N,-1));Ye<=Qd)J Qf<V0 hk[k]Z3;++b)ui[k][hk[k][b]]=b;E w3=[&]Qr z7,Y qf)->O>{Zs St{Zj zv;Xe ze;Y vw;S z4;};Zh<Zh<pair<Xe,Xe>>>vy(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,Ju,-1});Y7 dy=1<<20,mw=24000;Zh<Zp>dz(dy,W5);O>ep(dy,-1),pc;pc.reserve(16384);Ye<Qd T(k&7)Qq&&Hc)Q{}R vz=0,j9=-1;O>elig;Vu)if(Vb<=k&&X1>=k){elig.W0 X X1==k T ui[k][v]>=0)vz|=1<<ui[k][v];Yl j9=v;}}S szK=V0 hk[k]Z3,tw[22]F Qf<szK;++b)tw[b]=ui[Uc[hk[k][b]];Zs EI{S v,ob,nb;Zj ca;};Zh<EI>einf;Wd:elig){G blk=Zl Zj ca=0;Uz T Ue<k Xb bu=ui[k][u]X bu>=0)ca|=1u<<bu;Yl{blk=Yv Yx}Xd!blk)einf.Zk{v,ui[k][v],ui[Uc[v],ca});}E&curL=lay[k&1]Qs&ve=lay[!(k&1)];ve.clear()F qz:pc){dz[qz]=W5;ep[qz]=-1;}pc.clear()F si=0;si<V0 curL Z3;++si){P St&st=curL[si];Zj c2=Wz vz&~st.zv;S c3=Kz(c2)+(j9>=0?1:0)X c3>1)W ll y4=tv[k];Zj mm=st.zv,proj=0;Yt mm I b=Vn(mm);mm&=mm-1;y4+=hh[hk[k][b]]R nb=tw[b]X nb>=0)proj|=1u<<nb;}for(P E&ei:einf Jy=ei.v;if(ei.ob>=0&&((st.zv>>ei.ob)&1u)Um c3==1 T j9>=0 T v!=j9)W}Xi ei.ob<0||!((c2>>ei.ob)&1u))W Xd(ei.ca&~st.zv)!=0)W Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)V lk=st.ze>=0?(z7*sv(st.Hd Vq(st.Hd):Ju;Y
nv=st.vw+lk-qf*Y(y4*Ul+U4*tz[v])*q5;Zp z2=((Zp)nm<<10)|(Zp)(v+1)R h=U2 z2*Jo)>>(64-20));Yt dz[h]!=W5&&dz[h]!=z2)h=(h+1)&(dy-1)X dz[h]==W5){dz[h]=z2;ep[h]=V0 ve Z3;pc.Zk h);ve.Zk{nm,(Xe)v,nv,si})Wa{S ix=ep[h]X nv>ve[ix].vw){ve[ix].vw=nv;ve[ix].z4=si;}}}Xd ve.Y9)Q{}X ve Z3>mw){Uf(ve.Z0,ve.Z0+mw,ve.Ut,[](P St&a,P St&b Kk a.vw>b.vw;});ve.V1(mw);}vy[Uc.reserve(ve Z3)Zi E&v:ve)vy[Uc.emplace_back(v.ze,v.z4);}E&fin=lay[N&1]X fin.Y9)Q{}R bi Qn i=1;i<V0 fin Z3;++i)if(fin[i].vw>fin[bi].vw)bi=i;O>ord(N)R ci=bi;Yr=N;k>=1;--k){ord[k-1]=vy[k][ci].Vf;ci=vy[k][ci].Xc;K0 ord;}V qf=Vj;J it=0;it<5&&Zq<qi;++it Uh z7=Vj/L Vj,vg+(U5?s.hg:xs.hg))Qs p=w3(z7,qf)X p.Y9)Yx ll c=zy(p)V d3=xt;x0(s,p)X c>B)qf=Z 1e6,qf*2.5+0.5);Xi qf>Vj)qf=L Vj,0.5*(Vj+qf));Xi it>=1&&fabs(xt-d3)<V7)Yx}}S main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xr TL=atof(envs("ROUTE_TL","4.75"));RNG qw(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);nd();N Wv;L0=zs();B=zs();Qv.V1(N);hh.V1(N);jo.V1(N);tz.V1(N);vg=0;Xn){Qv[i]=fa();hh[i]=zs();jo[i]=zs();tz[i]=zs();vg+=Qv[i];pd+=jo[i]*L0+hh[i]*tz[i];}SR.assign(Zt)N*N,0)Jn[i]=Z ur(),100000u)Jn[i]|=Z ur(),1000u)<<17;S hl Wv;xq.Ui,{});zx.Ui,{})F e=0;e<hl;e++Vo Wv-1,v Wv-1;xq[u].W0;zx[v].Zk u);}lo.V1(N);hi.V1(N);Xn){lo[i]Wv-1;hi[i]Wv-1;}h3=vg+100.0*(We);q5=Vj/Qr)B;vh();Xn)fb[i]={S(hh Qo,Jf}V tx=0;Yz<N;a++Uh m Qn Qf<N;b++)m=L m,sv(Uv);tx+=m;}pn=L Vj,vg+0.7*tx);e3=.15;mf();ko(Vj/pn);xf();Kq>kd;O>er=kl([](S,Un zp(v);}Q2 er.Y9||!q3(er)){X9 none(N,0);er.clear();ne(none,0,&er);}He"edf",er}Q2 N>1)He"sidney",ja(y7(Z TL*0.14,Zq+0.55)))}Q2 N>1)He"nn",kl([](S ze,Un ze<0?1e-9*zp(v):fg(Hd;})})V jc=J2(N>1&&N<=600)He"cc",ja(ps(jc))}Q2 N>10)ma(kd,qw,TL*0.13);qd k3;G es=Zl Y u8=-Z9;ll xa=numeric_limits<ll>::L)Zi E&[name,p]:kd T!q3(p))W ll c=zy(p)V f=w7(p);G et=!es||(c<=B&&(xa>B||f>u8))||(c>B&&xa>B&&c<xa)X et){k3.jd(p);es=Yv u8=f;xa=c;}Xd!es T!q3(er))Q 1;k3.jd(er);}ql(k3);G exact=N<=10&&w2(k3,TL*0.8)X N>=2&&!exact){w1(k3);uq(k3,Z TL*0.25,Zq+0.45)Q2 k3.qr>B){j4(k3,qw,7,1,1e10,TL*0.2)F k5=0;k5<8&&k3.qr>B&&Zq<TL*0.18;++k5)wy(k3,qw,0,N,1e6)F ty=0;k3.qr>B&&Zq<TL*0.96;++ty){qd zw=k3;if(ty%3==1){P E&p=kd[Y5(kd Z3)].Xc;if(q3(p))zw.jd(p);}wj(zw,qw,Z TL*0.96,Zq+TL*0.065)Q2 zw.qr<k3.qr)k3=Q6(zw)X k3.qr>B)j4(k3,qw,7,1+Y5(5),1e10,TL*0.96);}}ql(k3);{S uj=0;Vx)uj+=hi[i]-lo[i];xe.js=uj>.26*N*N&&hl<2*N;yh=N<=415&&hl>=N;Y ub=N>=150&&uj>.22*N*N&&hl<3*N?.91:.82;ea(k3,qw,TL*(N<50?.962:ub),.7);k3=U5?k3:xs;if(N>=50&&!U5 Uh tm=Zq X Hb)wq.tk(k3,Z TL*.945,tm+TL*0.05));up()V preBF=xt;M Band w;w.tq(k3,qw,TL*.98)X Hb&&xt>preBF+V7&&Zq<TL*.990){k3=xs;wq.tk(k3,Z TL*.992,Zq+TL*0.015),J0,Hb-960));}}}qd s=U5?k3:xs;dt(s,TL*0.994)X!U5&&Zq<TL){s=xs;dt(s,TL);}}Uw&uk=(!U5&&q3(xs.p)&&zy(xs.p)<=B)?xs.p:k3.p;string buf Us){buf+=to_string(uk[x2?We-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)W2 0;}
