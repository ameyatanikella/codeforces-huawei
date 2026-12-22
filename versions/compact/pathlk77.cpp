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
#define P for(int
#define S int
#define Q return
#define Ze static
#define O continue;
#define J const
#define Zh vector
#define Zi ;for(
#define Zj uint32_t
#define Zk push_back(
#define Zl false;
#define X ;if(
#define M unsigned
#define F auto
#define Zp struct
#define Zq uint64_t
#define Zr elapsed()
#define U s.p
#define Zt (size_t
#define K [505]
#define Zv size_t
#define Zw qd&s
#define W bool
#define Zy i=0;i
#define Zz void
#define Z0 u=0;u<N;u++)
#define Z1 begin()
#define Z2 s.PO
#define Z3 v=0;v<N;
#define Z4 .size()
#define Z5 inline
#define H Q Zl
#define I ){S
#define G Zh<S
#define Z9 numeric_limits<Y>::infinity()
#define Ya Q true;
#define Yb J Zw,J qw&m
#define Yc Zw,J qw&m
#define Yd J Zw
#define Ye (S a,S b
#define Yf P k=0;k
#define Yg [&](S
#define Yh P Zy<N;i++)
#define Yi P Zy
#define Z min(
#define Yk S a=m.a,b=m.b,c
#define R ;S
#define Ym else
#define Yn s.PP
#define Yo S a
#define V ;P
#define T ){if(
#define Yr 524287)
#define Ys P k
#define Yt s.q0
#define Yu P j=0;j
#define Yv while(
#define Yw true;
#define Yx sizeof(S)
#define Yy break;
#define Yz Y qe,Y qa
#define Y0 a=m.a,b=m.b,c
#define Y1 P a=0;a
#define Y2 Yv IN[IP]>='0'&&IN[IP]<='9'
#define E max(
#define Y4 Ze Zz
#define Y5 Ze Z5
#define Y6 U[k]
#define Y7 qv.qh
#define Y8 empty()
#define Y9 constexpr S
#define C ;}if(
#define Xb __builtin_ctzll
#define Xc }if(
#define Xd )O S
#define Xe second
#define Xf int16_t
#define Xg front
#define L ;Y
#define Xi IN[IP]
#define Xj Ym if(
#define Xk s.qo
#define Xl Ze S
#define Xm clamp(
#define Xn &65535
#define Xo P Z3 v++
#define Xp .001
#define Xq ;}Ze
#define Xr 131071)
#define Xs Ze Y
#define Xt J Y
#define Xu u][v]
#define Xv m.c
#define Xw short
#define Xx .000002
#define Xy copy_n
#define Xz s.at
#define X0 .002*rv
#define X1 Yt[v]
#define X2 U[i
#define X3 s,m)
#define X4 first
#define X5 >>17)
#define D m.a
#define X7 hi[v]
#define X8 RNG&qv
#define X9 r.qh
#define Va qv.qn()
#define Vb qj.qk
#define Vc Zh<char>
#define Vd Xp+38*Z.01,Xk)
#define Ve qr+=m.dC;s.Gi+=m.un
#define Vf s,m
#define Vg lo[v]
#define Vh Zw,qc&w
#define Vi x=U[a],y=U
#define Vj V a=0;a<N;
#define Vk J S
#define Vl Yi<N;i++I
#define Vm (IN[IP++]-'0')
#define Vn I u
#define Vo ++I
#define Vp s.qr
#define Vq qm(s);
#define Vr s.Ei+=m.uo;s.kt();
#define Vs Z2[b]-Z2[a]
#define Vt fill_n
#define Vu __builtin_ctz
#define Vv data()
#define Vw Yn[b]-Yn[a]
#define Vx )O Y
#define Vy >>19)
#define Vz qe,qa
#define V0 P Z3++v
#define V1 Yg i,S j
#define V2 Yi<N;++i
#define V3 qj.qn[u]
#define V4 (S)
#define V5 resize
#define V6 swap
#define V7 ;}S
#define V8 m.xy
#define V9 1e-12
#define Ua Y5 W
#define Ub )J{Q
#define Uc Ys=a;k<b;k++
#define Ud k+1]
#define Ue memcpy(
#define Uf ){Y
#define Ug hi[u]
#define Uh nth_element
#define Ui assign(N
#define Uj Xv+1
#define Uk qc::ql
#define Ul jr[v]
#define Um S v){Q
#define Un i][j]
#define Uo 1ULL<<
#define Up >>32)
#define Uq memmove(p
#define Ur xm.p.Y8
#define Us v:xw[u]
#define Ut ;Yf<N;k++
#define Uu m.dC
#define Uv end()
#define Uw m.b
#define Ux J G>
#define Uy )if(
#define Uz a,b)
#define U0 hh[v]
#define U1 ;}Ym
#define U2 r.qn()
#define U3 P u:z3[v]
#define U4 end
#define U5 S((
#define U6 Xp*Xk
#define U7 lo[u]
#define U8 u,v)
#define U9 Yi<x.n;i++
#define Wa Vh,RNG&r,Y zq,Yz
#define Wb U[g-1],v=U[g]R
#define Wc N-1
#define Wd qv.nh()
#define We Ye){Q(a<0||b<0)?
#define Wf P v
#define Wg Zk v)
#define Wh 0;Y
#define Wi Ye){Q
#define Wj )O if(
#define Wk a<0||b
#define Wl s,qv,m
#define Wm s.zs(D,Xv);
#define Wn 1./E 1.,vl+s.hg)
#define Wo x=U[p1],y=U[p2
#define Wp P Z0
#define Wq ;F
#define Wr H S
#define Ws J Zj hl=0x1FFFFu;m.un=U5 n1&hl
#define Wt back
#define Wu ;Q
#define Wv m.un
#define Ww m.uo
#define Wx ){F
#define Wy Yt[u]
#define Wz =V4 zr()
#define W0 Xo)if(y5[v]
#define W1 jk(Vf,1,qe)
#define W2 i=Wc;i>=0;i--Vn
#define W3 y==x||y==x+1)H
#define W4 Vz,ze-1)){vy.tk
#define W5 (Zj)
#define W6 S k
#define W7 K K
#define W8 >>16
#define W9 ~0ULL
#define Qa template<class
#define Qb ;}Zz
#define Qc };Zp
#define Qd 1;if
#define Qe U.Z1
#define Qf up.n
#define Qg za&&qf
#define Qh j2.q9
#define Qi p[k]
#define Qj V Z3++v
#define Qk N;++k
#define Ql pair<S,S
#define Qm b=0;b
#define Qn xq[1].vi
#define Qo I p1=D,p2=Xv
#define Qp sv(Uz*Xk-X0(Uz
#define Qq I Y0=m.j,d=Uj
#define Qr Yt[yg[X9(x9)]]
#define Qs ;Ww=U5 n1 X5+(n2 X5+(n3 X5
#define Qt Ww+=U5 t X5+(z X5)-U5 l X5
#define Qu ==0
#define Qw =0;P
#define Qx [i])
#define Qy E 0.,ut.z5-wx)-vs-1.e-12
#define Qz (Y
#define Q0 i+1
#define Q1 X2-1]
#define Q2 ]X v<0)H
#define Q3 X!w.q9)Vq Ya
#define Q4 Yd,RNG&r,qw&m
#define Q5 v=0;Y2)v=v*10
#define Q6 Zi Zv Zy<q Z4;i++)for(F
#define Q7 qw m X!kf(Wl)Vx d=jk(Vf
#define Q8 )X
#define Q9 Ze G
#define Ja Y5 Y
#define Jb Y qi
#define Jc ;copy
#define Jd std::move
#define Je qb[Xu
#define Jf S(jr Qx,Xf(lo Qx,Xf(hi Qx
#define Jg qe*qy
#define Jh jr[u]
#define Ji p+x,Yx*y)
#define Jj ;Zj e=qb[x][y
#define Jk -U5 o1 X5+(o2 X5+(o3 X5
#define Jl Uw-D,y=Uj-Uw,t K X x
#define Jm X t>qi)Yy Y qx=(t-zd)
#define Jn ja>=0?ja:p8[Va&4095]/zq
#define Jo sizeof
#define Jp reverse
#define Jq }CW Y4
#define Jr Z 1.,
#define Js w.qu
#define Jt D=a;Uw
#define Ju Xy(U.Vv,N,p
#define Jv Zi Zv Zy<Zt)N*N;i++)SR
#define Jw 0x9e3779b97f4a7c15ULL
#define Jx -Z2
#define Jy w.q7(m)
#define Jz SR[Zt)a*N+b]
#define J0 Yb I Y0=Xv,gi=b-a,gj
#define J1 Wv+=U5 t&Xr+(z&Xr)-U5
#define J2 size
#define J3 __builtin_popcountll
#define J4 begin
#define J5 S u
#define J6 Ze W
#define J7 I v
#define J8 -Yn
#define J9 X2]
#define Ka E 0
#define Kb Zh<Y
#define Kc 0;if
#define Kd U[c
#define Ke Yd,X8
#define Kf Yr-S
#define Kg Vy-S
#define Kh Vy*Xx
#define Ki 1]:N
#define Kj P t=0;t
#define Kk xq[0].vi
#define Kl w[Zt)a*n
#define Km wk+(b-a)
#define Kn Xx*v.e+v.n9
#define Ko w=0;w<hf;w++
#define Kp u=0;u<N;++u
#define Kq t,Yx*x)U1{Ue t,Ji;Uq
#define Kr 56&15)<yf&&na)u=jw[(
#define Ks TL*
#define Kt ;k++)
#define Ku zi,v)
#define Kv &&Vb>=4
#define Kw [t-1]
#define Kx (zg&8191)Qu
#define Ky Zh<pair<string,G>>
#define Kz v9[x]+vo[y]
#define K0 ++k7){V2 Uf qg=-1e6
#define K1 ;Wm s.Ve;Vr w.jl(Vf
#define K2 Qz)Gi*Xp;h9=Qz)Ei*Xp
#define K3 U5 o1&hl)+(o2&hl)+(o3
#define K4 U.Vv+D,x=Jl<y){Ue
#define K5 H V8=2;Jt=b;Xv=d-1
#define K6 ;J1 l&Xr+(h&Xr);Qt+
#define K7 Uq,Ji;Ue p+y,Kq+y,p
#define K8 __builtin_popcount
#define K9 }Q
#define Ha e.to
#define Hb 0;S
#define Hc 1)V
#define Hd U[a
#define He b-1
#define Hf i,j
#define Hg qv.s
#define Hh Zr>=qi
#define Hi kl.Zk{
#define Hj array<ll,3
#define Hk &&!(zg&
#define Hl va.j4(s)
#define Hm qb[a][b]Wu
#define Hn (k<64?a:b)
#define Ho Vp+Uu,s.Gi+Wv,s.Ei
#define Hp T!(k&3)&&Zr>js)Yy
#define Hq g[q[i]]Uy e.fe>V9&&
#define Hr [i]-v9[j]:qz[Un-vo
#define Hs ;Zj l=sr(x,v),h=sr
#define Ht ,z=sr(y,v)K6(h X5)
#define Hu ((v>=B0)-(u>=B0)))
#define Hv vc(B0-1,B0);vz(a-1
#define Hw s);xh();fz(qf);z6(
#define Hx Yx*x);K7,Yx*x);Ue p
#define Hy p=K4 t,p,Hx,t,Yx*y
Zp RNG{Zq s;explicit RNG(Zq x):s(x?x:88172645463325252ULL){}Zq qn(){s^=s<<13;s^=s>>7;s^=s<<17;Q s;}Y nh(){Q(qn()>>11)*(1./9007199254740992.)V7 qh(S n){Q V4(((qn()Up*(Zq)W5 n)Up;}};Ze J char*envs(J char*k,J char*d){J char*v=getenv(k)Wu v?v:d Xq Vc IN;Ze Zv IP=0;Y4 ni(){IN.V5(1<<22);Zv xr=0 Zi;;T xr==IN Z4)IN.V5(IN Z4*2);Zv r=fread(IN.Vv+xr,1,IN Z4-xr,stdin)X r==0)Yy xr+=r;}IN.V5(xr);IN.Zk 0);}Y4 w7(){Yv Xi&&(Xi==' '||Xi=='\n'||Xi=='\r'||Xi=='\t'||Xi=='\v'||Xi=='\f'))IP++Xq ll zr(){w7();ll Q5+Vm;Q v Xq Zj ux(){w7();Zj Q5+W5 Vm;v*=1000;if(Xi=='.'){IP++;Zj zk=100;Y2){v+=zk*W5 Vm;zk/=10;}K9 v Xq Y fg(){w7()L Q5+Vm X Xi=='.'){IP++L f=.1;Y2){v+=Vm*f;f*=.1;}K9 v;}Xl N;Ze ll L0,B;Ze Kb>Qv;Ze Zh<ll>hh,jr,t5;Ze Zh<Zj>SR;Ze Zh<G>>xw,z3;Q9>lo,hi;Xs vl,h3;Y5 Zj sr We 0u:Jz;}Ja sv We.0:Qz)(Jz&0x1FFFFu)*Xp;}Ja rv We.0:Qz)(Jz X5*Xp;}Ja w8(Y hg){Q h3==0?.0:log(E vl+hg,V9))Xq Y qy=1.;Ja uy(Y hg,Y qo,Y dG T h3==0)Q.0;if(qo>1.||vl+hg+dG<1.)Q w8(hg+dG)-w8(hg)L x=dG*qo;if(x>=.05||x<=-.05)Q w8(hg+dG)-w8(hg)Wu x*(1.-x*(.5-x*(1./3.-x*.25)));}Ja w9(Y z Uf zc=z>-20.?z:-20.;zc=zc<.0?zc:.0;int32_t kr=(int32_t)(12102203.0f*(float)zc+1064986823.0f);float r;Ue&r,&kr,Jo r)L v=z>-20.?Qz)r:.0;Q z>=.0?1.:v Xq W x7;Ze ll pf;Ze ll z4(Ux&p){ll y6=0,c=pf;P a:p){c+=jr[a]*y6;y6+=hh[a];K9 c;}Y4 m2(Ux&p,ll&Gi,ll&Ei){Gi=Ei=0;Yf+1<N Kt{Zj v=SR[Zt)Qi*N+p[Ud];Gi+=v&0x1FFFFu;Ei+=v>>17;}}Y4 c9(Ux&p,Y&hg,Y&h9){ll Gi,Ei;m2(p,Gi,Ei);hg=K2 Xq Y ma(Ux&p Uf hg,h9;c9(p,hg,h9)Wu w8(hg)-Qz)z4(p)/Qz)B-.002*h9 Xq W q5(Ux&p T(S)p Z4!=N)H G>q0(N,-1)Ut T Qi<0||Qi>=N||q0[Qi]!=-1)H q0[Qi]=k;}Wp{if(q0[u]<U7||q0[u]>Ug)H P Us Uy q0[u]>=q0[v])H}Ya}Zp Data{S o,p;Xf e,l;};Ze Data fh K;Q9>y7;Xl pg=0;Ze Zh<Zq>ph,v8;Ua fi Wi(ph[Zt)a*pg+(b>>6)]>>(b&63))&1ULL;}Ua fj Ye){J Zq*da=&v8[Zt)a*pg],*ab=&ph[Zt)b*pg]V w=0;w<pg;++w)if(da[w]&ab[w])Ya H}Ua pj Wi a!=b&&!fi(Uz&&E lo[a]+1,lo[b])<=Z hi[a]+1,hi[b])&&!fj(Uz;Jq vm(){G>pk(N,0)V Z0 P Us)pk[v]++;y7.clear();G>st;Wp if(!pk[u])st.Zk u);Yv!st.Y8 Vn=st.Wt();st.pop_back();y7.Zk u)V Us Uy--pk[v]Qu)st.Wg V7 hf=(N+63)/64;pg=hf;Zh<Zq>fk(Zt)N*hf,0),e5(Zt)N*hf,0)V W2=y7[i]V Us){fk[Zt)u*hf+v/64]|=Uo(v%64)V Ko)fk[Zt)u*hf+w]|=fk[Zt)v*hf+w];}}Vl v=y7[i]V u:z3[v]){e5[Zt)v*hf+u/64]|=Uo(u%64)V Ko)e5[Zt)v*hf+w]|=e5[Zt)u*hf+w];}}ph=e5;v8=fk;F m3=[&](J Zh<Zq>&bs,J5){G>um;P Ko){Zq x=bs[Zt)u*hf+w];Yv x I b=Xb(x);um.Zk w*64+b);x&=x-1;}K9 um;}V round=0;round<4;round++){W kz=Zl P W2=y7[i];G>d=m3(fk,u)X d.Y8)O G>hs;Wf:d)hs.Zk X7);sort(hs.Z1,hs.Uv)R qg=Ug Zi Zv k=0;k<hs Z4 Kt qg=Z qg,hs[k]-V4(k+1)Q8 qg<Ug){Ug=qg;kz=Yw}}Vl v=y7[i];G>a=m3(e5,v)X a.Y8)O G>ls;P u:a)ls.Zk U7);sort(ls.rbegin(),ls.rend())R qg=Vg Zi Zv k=0;k<ls Z4 Kt qg=E qg,ls[k]+V4(k+1)Q8 qg>Vg){Vg=qg;kz=Yw}Xc!kz)Yy}}J6 nj(J Vc&pl,S zd,G>*um=nullptr){G>pk(N,0)V Z0 if(!pl[u])P Us)pk[v]++;Zh<G>>mb(N+1);priority_queue<Ql>,Zh<Ql>>,greater<Ql>>>y8;F m4=Yg v,W6 T Vg<=k)y8.push({X7,v});Ym mb[Vg].Wg;}V Z0 if(!pl[u]&&pk[u]Qu)m4(u,zd)V k=zd;k<N Kt{Wf:mb[k])y8.push({X7,v});mb[k].clear(Q8 y8.Y8)H F[h,v]=y8.top();y8.pop(Q8 h<k)H if(um)um->Wg V w:xw[v]Uy--pk[w]Qu)m4(w,k+1);}Ya}Qa fl,class ga>Q9>k2(fl pn,ga gb){G>pr(N),e1(N),x8;Vc pl(N)Qj){pr[v]=z3[v]Z4;++e1[X7];}Yf<Qk I qk=0,cg=k Zi;cg<N;++cg){qk+=e1[cg]X qk>=cg-k+1)Yy}S qg=-1,zi=k?x8.Wt():-1;Y qt=-Z9 Qj T pl[v]||pr[v]||Vg>k||X7>cg||X7<k Vx x=pn(Ku X x>qt){qg=v;qt=x;}Xc qg<0)Q{};x8.Zk qg);pl[qg]=1;--e1[hi[qg]]V v:xw[qg])--pr[v];
gb(qg);K9 x8 Xq G>ks(J function<Y(S,S)>&pn){Q k2(pn,[]V4{})Xq G>jf(Ux&nk){G>jt(N)Ut)jt[nk[k]]=k;Q ks(Yg,Um-Qz)jt[v];})Xq Y ps=1.;Ja fm Wi sv(Uz-.002*ps*rv(Uz Xq Y zm(Um U0==0?1e18:Qz)Ul/Qz)U0;}Zp ch{Zp h9{S to;Y fe;S ye;};Zh<Zh<h9>>g;G>d9,it;explicit ch(S n):g(n),d9(n),it(n){}Zz k3 Ye,Y c){g[a].Zk{b,c,V4 g[b]Z4});g[b].Zk{a,0,V4 g[a]Z4-1});}W bfs(S s,S t){fill(d9.Z1,d9.Uv,-1);d9[s]=0;G>q{s}Q6&e:Hq d9[Ha]<0){d9[Ha]=d9[q[i]]+1;q.Zk Ha);K9 d9[t]>=0;}Y e6(S v,S t,Y f T v==t)Q f;P&i=it[v];i<V4 g[v]Z4;i++){h9&e=g[v][i]X e.fe>V9&&d9[Ha]==d9[v]+1 Uf d=e6(Ha,t,Z f,e.fe)Q8 d>V9){e.fe-=d;g[Ha][e.ye].fe+=d;Q d;}}K9 0;}Y v3(S s,S t Uf f=0;Yv bfs(s,t)){fill(it.Z1,it.Uv,0);Yv Y d=e6(s,t,1e300))f+=d;K9 f;}Vc mc(S s){Vc pt(g Z4,0);G>q{s};pt[s]=1 Q6&e:Hq!pt[Ha]){pt[Ha]=1;q.Zk Ha);K9 pt;}};Q9>vw(J Vc&m5){G>q2(N,0)V Z3 v++Uy m5[v])U3 Uy m5[u])q2[v]++;priority_queue<pair<Y,S>>pq;Xo)if(m5[v]&&!q2[v])pq.push({zm(v),-v});G>um;Yv!pq.Y8 J7=-pq.top().Xe;pq.pop();um.Wg V w:xw[v]Uy m5[w]&&--q2[w]Qu)pq.push({zm(w),-w});K9 um;}CW Q9>y9(Jb){Vc y5(N,1)R k4=N;G>um;Yv k4>0&&Zr<qi){G>m6;W0){W ok=Yw U3 Uy y5[u]){ok=Zl Yy}if(ok)m6.Wg V7 wb=-1;Wf:m6)if(U0==0){wb=v;Yy}if(wb>=0){um.Zk wb);y5[wb]=0;k4--;O}S m7=m6[0]V v:m6)if(zm(v)>zm(m7))m7=v;Vc A(N,0);A[m7]=1;Y vn=zm(m7),zk=1;W0)zk+=Ul+vn*U0 V e7=0;e7<40;e7 Vo s=N,t=N+1;ch d(N+2)L q0=0;W0 Uf w=Ul-vn*U0 X w>0){d.k3(s,v,w);q0+=w;}Xj w<0)d.k3(v,t,-w)V u:z3[v]Uy y5[u])d.k3(v,u,1e300);}Y f=d.v3(s,t)X q0-f<=1e-9*zk)Yy Vc zj=d.mc(s),hk(N,0)L sp=0,so=Hb gc=0;W0&&zj[v]){hk[v]=1;sp+=Ul;so+=U0;gc++C!gc||so<=0)Yy Y nl=sp/so;if(nl<=vn*(1+V9))Yy vn=nl;A=hk;}G>part=vw(A)V v:part){um.Wg;y5[v]=0;k4--;}Xc k4>0)Wf:vw(y5))um.Wg;Q um;Jq md(Ky>&kl,X8,Jb){Zh<ll>m8(N*N),m9(N)V Kp)V0){ll uz=E 0LL,U0*Jh-hh[u]*Ul);m8[u*N+v]=uz;m9[v]+=uz;}Xt gd[]={1,4,.3,12,2,.75,.1,30,1.5,6,.5,1000}Zi Y qe:gd T Zr>qi)Yy F jg=m9;F qt=Yg zi,Um fm(Ku/ps-qe*Y(jg[v])/B+.04*Wd/N;}Wq gf=Yg u){V0)jg[v]-=m8[u*N+v];}Wq x8=k2(qt,gf)X q5(x8))Hi"joint",Jd(x8)});}}Q9>me(J Kb>&w,S n,Y sign){Xt INF=Z9;Kb>u(n+1,0),v(n+1,0),mf(n+1);G>p(n+1,0),t6(n+1,0);Vc fn(n+Hc i=1;i<=n;i++){p[0]=i;S j0=0;fill(mf.Z1,mf.Uv,INF);fill(fn.Z1,fn.Uv,0);do{fn[j0]=1;S i0=p[j0],j1=Wh zo=INF;Xt*km=&w[Zt)(i0-1)*n]V j=1;j<=n;j++Uy!fn[j]Uf k5=sign*km[j-1]-u[i0]-v[j]X k5<mf[j]){mf[j]=k5;t6[j]=j0 C mf[j]<zo){zo=mf[j];j1=j;}}Yu<=n;j++Uy fn[j]){u[p[j]]+=zo;v[j]-=zo U1 mf[j]-=zo;j0=j1;}Yv p[j0]!=0);do{S j1=t6[j0];p[j0]=p[j1];j0=j1;}Yv j0);K9 p;}CW Q9>pw(Y&jh I n=N+1;Xt gg=-1e7;Kb>w(Zt)n*n,gg)Vj a++)P Qm<N;b++T!pj(Uz)O Kl+b]=fm(Uz;}Xo T Vg==0)w[Zt)N*n+v]=Kc(X7==Wc)w[Zt)v*n+N]=0;}F p=me(w,n,-1);G>fo(n)V j=1;j<=n;j++)fo[p[j]-1]=j-1;jh=0;Y1<n;a++)jh+=Kl+fo[a]];G>gh(n,-1)Wq cj=[&](){fill(gh.Z1,gh.Uv,-1)R c Qw s=0;s<n;s++Uy gh[s]<0 I x=s;Yv gh[x]<0){gh[x]=c;x=fo[x];}c++;K9 c;}R e8=cj();Yv e8>1 Uf qg=-Z9 R ba=-1,bb=-1;Y1<n;a++Uf wa=Kl+fo[a]]V b=a+1;b<n;b++Uy gh[a]!=gh[b]Uf g=Kl+fo[b]]+w[Zt)b*n+fo[a]]-wa-w[Zt)b*n+fo[b]]X g>qg){qg=g;ba=a;bb=b;}}}V6(fo[ba],fo[bb]);e8=cj();}G>uq;P x=fo[N];x!=N;x=fo[x])uq.Zk x)Wu uq;}HX Zp qd{G>p,q0;Zh<ll>PO,PP;ll qr=0,Gi=0,Ei=Wh hg=0,h9=0,qo=1.;Zz kt(){hg=K2;qo=(vl+hg>=1.)?(1./(vl+hg)):2. Qb xx(Ux&perm){p=perm;q0.Ui,0);PO.Ui+1,0);PP.Ui+1,0);zs(0,Wc);qr=z4(p);m2(p,Gi,Ei);kt()Qb zs(Yo,S c){Ys=a;k<=c Kt{q0[Qi]=k;PO[Ud=PO[k]+hh[Qi];PP[Ud=PP[k]+jr[Qi];}}Y hb(Ub w8(hg)-Qz)qr*qy-.002*h9 V7 at(W6 Ub(k<0||k>=N)?-1:Qi;}Qc qw{
S xy=0,a=0,b=0,c=0,un=0,uo=0,j=0;ll dC=0;};Y5 Zz ji(Yd,qw&m I Y0=Xv;S pa=Xz(a-1),x1=Hd],xb=U[He],y1=U[b],yc=Kd],nc=Xz(c+1);Zj o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);Ws)+(n2&hl)+(n3&hl))-K3&hl))Qs)Jk);ll OA=Vs,PA=Vw,OB=Z2[c+1]Jx[b],PB=Yn[c+1]J8[b];Uu=OB*PA-OA*PB;}Ua qs(J0=c-b+Qd(gi<=gj){Uc)P y:xw[Y6]I q=Yt[y]X q>=b&&q<=c)H}}Ym{Ys=b;k<=c Kt P x:z3[Y6]I q=Yt[x]X q>=a&&q<b)H}}Ya}Ua ur(J0=c-b+1;Uc)if(k+gj>hi[Y6])H Ys=b;k<=c;k++Uy k-gi<lo[Y6])H Q qs(X3;}Y5 Zz mg(Yc I*Hy);}Wm}Y5 Zz u0(Yd,qw&m Qo;S Wo],a=Xz(p1-1),b=U[p1+1],c=U[p2-1],d=Xz(p2+1);Zj o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);Ws)+(n2&hl)+(n3&hl)+(n4&hl))-K3&hl)+(o4&hl))Qs+(n4 X5)Jk+(o4 X5);ll OM=Z2[p2]Jx[p1+1],PM=Yn[p2]J8[p1+1];Uu=(hh[y]-hh[x])*PM+hh[y]*jr[x]+OM*jr[x]-hh[x]*jr[y]-OM*jr[y];}Ua ju(Yb Qo,Wo]V z:xw[x]I q=Yt[z]X q>p1&&q<=p2)H}P z:z3[y]I q=Yt[z]X q>=p1&&q<p2)H}Ya}Ua k6(Yb Qo,Wo]X hi[x]<p2||lo[y]>p1)H Q ju(X3;}Y5 Zz t7(Yc){V6(U[D],U[Xv]);Wm}Y5 S wc(X8 T N<=1)Q 1;Zq r=Va;Zj hi32=W5(r Up,lo32=W5 r;S lim=(lo32<3435973837u)?Z Wc,12):(Wc)Wu 1+V4(((Zq)hi32*W5 lim)Up Xq Zh<G>>zh;Q9>us,jv;Xs v9 K,vo K,qz W7,kn,mh,pz;Xl ze;Xs ck W7,e9;Ze ll gk W7;Xl gl K,fp K;Y4 mi(){Wp{S l=0,n=0;ll a K;Xo)if(u!=v T fi(U8||X7<=U7)++l;Xj!fi(v,u)&&Vg<Ug)a[n++]=U0*Jh-hh[u]*Ul;}sort(a,a+n);ll*p=gk[u];p[l]=0;Yf<n;++k)p[l+Ud=p[l+k]+a[k]R x=gl[u]=E l,U7),y=fp[u]=Z l+n,Ug);ll ku=*min_element(p+x,p+y+Hc k=x;k<=y Kt Qi-=ku;}Wp Xo I l=E gl[u],gl[v]-1),r=Z fp[u],fp[v]-1)X l>r){ck[Xu=1e5;O}F f=Yg k){Q gk[u][k]+gk[v][Ud;};Yv l<r I m=(l+r)/2;if(f(m+1)<f(m))l=m+1;Ym r=m;}ck[Xu=qy*f(l);}}Y4 kv(Y t){kn=.72;mh=.55;pz=.48;ze=4;P Kp)V0)qz[Xu=pj(U8?sv(U8*t-X0(U8-e9*ck[Xu:-1e9;P k7=0;k7<ze;K0,Xe=qg;Yu<N;++j Uf q=k7%2?qz[j]Hr[j]X q>qg)Xe=qg,qg=q;Xj q>Xe)Xe=q C qg<-10)qg=Kc(Xe<-10)Xe=qg;Y&x=k7%2?vo[i]:v9[i];x=.55*x+.45*(mh*Xe+(1-mh)*qg);}}}Y4 k8(Yd){P k7=0;k7<2;K0;Yu<N;++j T Yt[k7%2?i:j]==1+Yt[k7%2?j:i]Vx q=k7%2?qz[j]Hr[j];qg=E q,qg)C qg<-10 Vx&x=k7%2?vo[i]:v9[i];x=(x+qg)*.5;}}}Y4 xh(){zh.Ui,{})Vj++a Wx&km=zh[a]V Qm<N;++b)if(pj(Uz)km.Zk b)R qk=Z 24,S(km Z4));partial_sort(km.Z1,km.Z1+qk,km.Uv,Yg x,S y){Q qz[a][x]-kn*vo[x]>qz[a][y]-kn*vo[y];});km.V5(qk);}us.assign(Zt)N*24,0);jv.Ui,0)Vj++a){jv[a]=V4 zh[a]Z4 Jc(zh[a].Z1,zh[a].Uv,us.Z1+Zt)a*24);}}Zp wd{S qn K[16];M char we K[16][16],xu K[16];Zz u1(){Yh Yu<qk;j Vo n=0;Yf<qk;k++Uy qn[i][k]>=0&&qn[i][k]!=qn[Un)we[Un[n++]=k;xu[Un=n;}}S wf(S i,S j,M wg I n=xu[Un;Q n?we[Un[(wg*n)>>8]:j V7 qk=0,xz=0;Zz gm(Yd){V2)qn[J9][xz]=Xz(Q0);xz=(xz+1)&15;qk=Z qk+1,16);u1();}};Ze wd qj;Xl zt K,zz K;Xl wh K,jw K,na;Xl ra,yf;Xs rb,xl;Y4 vp(Ke T N<4)Q;Xs ev K,fr K;Yi+1<N;++i I a=J9,b=X2+1];ev[i]=Qp R ft=0;Yu<Vb;j++)ft+=qj.qn[a][j]==b;wh[a]=ft;ev[i]+=rb*(Xp+40*Xk)*ft/16.;fr[i]=ev[i];}na=0;wh[U.Wt()]=0;Yu<N;j++Uy wh[j]<ra)jw[na++]=j;S rc=((Wc)*58)/100;Uh(fr,fr+rc,fr+(Wc))L thr=fr[rc]R zd=0;V2 T Q0==N||ev[i]<thr||i-zd+1>=16||!Y7(16)){Ys=zd;k<=i;++k){zt[Y6]=i-k+1;zz[Y6]=k-zd+1;}zd=Q0;}}}Xl yg K,x9=0;Xs ta K;Y4 p3(Yd){Ze pair<Y,S>z5 K;S n=0;Yf+1<Qk I a=Y6,b=U[Ud L v=Qp;z5[n++]={v-E v,ta[a])-pz*vo[b],a};}x9=E 1,Z n,N/10));Uh(z5,z5+x9-1,z5+n);Yi<x9;++i)yg[i]=z5[i].Xe Xq W kf(Ke,qw&m,M qf=0){Zq r0=Va;Zj b0=W5(r0 Up,b1=W5 r0;if(N>=5&&b0<(qf?3650722201u:2018634629u)I x=V4(((Zq)b1*W5 N)Up,y;{Vk xb=Yt[yg[((b1 W8)*W5 x9)W8]],msk=-V4
((x9!=0)&((b1&0xFFFFu)<16384u));x=(xb&msk)|(x&~msk);}Vk px=U[x];J Zj cs=Z qf?qf:24u,W5 jv[px]);Zq r1=Va R yh=Kc(qf Kv&&(r1 Up<1073741824u J7=qj.qn[px][Y7(Vb)Q2 y=X1;}Xj!cs||W5(r1 Up<687194767u)y=V4(((Zq)W5 r1*W5 N)Up;Ym{Zj k1=1u+W5(((Zq)W5 r1*cs)Up R tb=us[Zt)px*24+Y7(V4 k1)];y=Yt[tb&0xFFFF];yh=tb W8 C W3 Zq r2=Va R glim=(qf||W5(r2 Up<2576980378u)?Z 6,N):N;S vk=1+V4(((Zq)W5 r2*W5 glim)Up;J W lt=x<y;W sd=(r2&1ULL)!=Kc(yh&&((r2>>40)&3ULL))sd=(yh==2)X qf&&((r2>>42)&7ULL)<3ULL I clen=sd?zt[U[y]]:zz[px];vk=clen V7 a1=sd?x+1:Ka,x-vk+1),b1p=sd?y:x+1,c1=sd?Z Wc,y+vk-1):y-1;S b2=sd?Z x,y+vk):E y+1,x-vk+1);V8=0;D=lt?a1:y;Uw=lt?b1p:b2;Xv=lt?c1:x;ji(X3;Ya}if(N>=3&&b1<1073741824u I p1=Y7(N),d=1+wc(qv),p2=p1+d;if(p2>=N)H V8=1;D=p1;Xv=p2;Uw=-1;u0(X3;Ya}Zj rl=W5(Va Up R xr=1+(rl>=2362232013u)+(rl>=3435973837u)X rl>=3951369912u)xr=4+Y7(5)R d=wc(qv),i=Y7(N);J W fw=(Va&1ULL)!=0;V8=0;D=fw?i:i-d;Uw=fw?i+xr:i;Xv=fw?i+xr+d-1:i+xr-Qd(D<0||Uw<=D||Xv<Uw||Xv>=N)H ji(X3;Ya}Ua four(Ke,qw&m,S qp,S wi){Zq r=Va R x=Y7(N),y X(r&7)<2&&x9)x=Yt[yg[Y7(x9)]]R u=U[x]X(r&24)&&jv[u])y=Yt[us[24*u+Y7(1+Y7(Z 12,jv[u])))]Xn];Xj(r&32)Kv J7=V3[Y7(Vb)Q2 y=X1 U1 y=Y7(N)X W3 Yo=Z x+1,y),c=E x+1,y)R p=1+Y7(qp),q=1+Y7(qp)X(r&192)Qu)p=zt[U[y]],q=zz[u]X((r>>12)&15)<(M)wi)q=p;S b,d;if(r&512){b=a;d=c;a-=p;c-=q U1 b=a+p,d=c+q;if(Wk>=c||d>N)K5;m.j=c;F cl=V1 I x=Xz(i-1),y=Xz(j-1),v=Xz(i),w=Xz(j)Hs(y,w),t=sr(x,w)Ht;};cl(a,c);cl(b,d);Uu=(Z2[d]Jx[b])*(Yn[c]J8[a])-(Yn[d]J8[b])*(Z2[c]Jx[a]);Ya}Ua wj(Yb Qq;Uc)Wf:xw[Y6]Uy X1>=b&&X1<d)H Ys=c;k<d Kt Wf:z3[Y6]Uy X1>=b&&X1<c)H Ya}Ua fu(Yb Qq;Uc)if(k+d-b>hi[Y6])H Ys=c;k<d;k++Uy k+a-c<lo[Y6])Wr v4=d-c-(b-a)X v4)Ys=b;k<c;k++Uy k+v4<lo[Y6]||k+v4>hi[Y6])H Q wj(X3;}Y4 t8(Yc Qq;S wk K;F p=U.Vv Jc(p+a,p+b,wk)Jc(p+c,p+d,Km);Uq+a+(d-c),p+b,(c-b)*Yx)Jc(wk,Km,p+d-(b-a))Jc(Km,Km+(d-c),p+a);s.zs(a,d-1);}Ua jj(Yb){Q V8==2?fu(X3:V8==0?ur(X3:k6(X3;}Y5 Zz xf(Yc T V8==2)t8(X3;Xj V8==0)mg(X3;Ym t7(X3;s.Ve;Vr}Ja jk(Yb,S u2,Y qe=1. T u2==0)Q-Qz)Uu*qy;Xt v=uy(s.hg,Xk,Qz)Wv*Xp)-qe*Qz)Uu*qy-Qz)Ww*2e-6;Q(Vp+Uu>B&&Uu>0)?-Z9:v Xq Y p4(Ke,S u2 Uf mj=Hb gc Qw it=0;it<4000&&gc<600;it++){Q7,u2)X d<0&&isfinite(d)){mj+=-d;gc++;}K9 gc?(mj/gc)/.9:1e-6 Xq qd xm;Xs x0=-Z9;Y4 qm(Yd T Vp>B)Q;Y f=s.hb(Q8 f>x0){x0=f;xm=s;}}Y4 wl(Zw,X8,Jb){qd p5=s;Y T0=p4(s,qv,0),h5=T0,zq=1./h5,zd=Zr Zi long it=0;Vp>B;it++T(it&255)Qu Uf t=Zr Jm/E 1e-9,qi-zd);h5=T0*pow(1e-4,qx);zq=1./h5;}Q7,0)X d<0&&Wd>=w9(d*zq)Wj!jj(X3)O xf(X3 X Vp<p5.qr)p5=s;}s=Jd(p5);}Zp qc{Ze Y9 q1=1000000;W zu=Zl S q9=0,qu K={},hj K,q6 K;alignas(32)Xf rd[528]{},re[528]{},qz[528]{};Zz gn(Yd){Yf<Qk I&w=q6[Y6];w=Xm w+(hj[k]?2:-1),4,20);}xx(s);Yf<Qk)qu[Ud=qu[k]+hj[k];q9=qu[N];}Xl ql(S v,W6){Q E{0,Vg-k,k-X7})Qb pb(Yd,W6 J7=Y6;rd[k]=Vg-k;re[k]=k-X7;qz[k]=q6[v];hj[k]=qz[k]*ql(v,k)Qb xx(Yd){Yf<Qk)pb(s,k)V7 q7(J qw&m Ub q9?qu[Uj]-qu[D]:0;}using h6=Xw __attribute__((__vector_size__(16)));Qa mk>W nd(S kk,S to,S sh,S&zb,mk&x2)J{if(kk>to)Ya S i=kk;Ze J h6 id={0,1,2,3,4,5,6,7};h6 mj{},wb{}Wq go=[](J Xf*p){h6 v;Ue&v,p,Jo v)Wu v;}Zi;i<=to;i+=8){h6 x=go(rd+i)-Xw(sh),y=go(re+i)+Xw(sh);h6 d=x>y?x:y;d=d>wb?d:wb;if(i+7>to)d&=id<=Xw(to-i);h6 js=d>Xw(8)X __builtin_memcmp(&js,&wb,Jo js))H mj+=d*go(qz+i);}zb+=mj[0]+mj[1]+mj[2]+mj[3]+mj[4]+mj[5]+mj[6]+mj[7]Wu!x2(zb);}Qa mk>S zo(Yb,S jy,mk x2)J{if(zu)Q 0;J Yk=Xv;if(V8==2 I j=m.j,d=c+1,z=-jy X!nd(a,He,d-b,z,x2)||!nd(j,c,a-j,z,x2)||!nd
(b,j-1,d-j-b+a,z,x2))Q q1;Q z C V8 I Vi[c],u=ql(x,c),v=ql(y,a)X E U8>8)Q q1;Q qz[a]*u+qz[c]*v-hj[a]-hj[c]V7 zb=-jy;if(re[a]+c-b+1>8||rd[b]+b-a>8)Q q1 X!nd(a,He,c-b+1,zb,x2)||!nd(b,c,a-b,zb,x2))Q q1;Q zb Qb jl(Yb,S zb T zu)Q;Vk gp=q9;q9+=zb;J Yo=D,c=Xv;if(V8==1){pb(s,a);pb(s,c)U1 Ys=a;k<=c;++k)pb(s,k)X q9){Ys=gp?a:0;k<=(gp?c:Wc);++k)qu[Ud=qu[k]+hj[k]X gp&&zb)Ys=c+2;k<=N Kt qu[k]+=zb;}}};Xs rf;Ze Xt wm=.253,rg=1.29,ml=1.16;Ze Xt drop=2.4;Y4 fv(Yd,J5 I i=Wy,qk=Wh r=1./(Vd)L z5[24],zk=.002+100.*Xk;S*km=us.Vv+24*u;Wf:zh[u]I j=X1,p=Xz(j-1)L wn=sv(U8*Xk-X0(U8,lost=sv(p,v)*Xk-X0(p,v)R dv=Uk(v,i+(i<j)),du=Uk(u,j-(i<j));ll dCv,dCu;if(i<j){ll om=Z2[j]Jx[Q0],pm=Yn[j]J8[Q0];dCv=U0*pm-Ul*om;dCu=om*Jh-pm*hh[u]U1{ll om1=Z2[Q0]Jx[j+1],pm1=Yn[Q0]J8[j+1],om2=Z2[i]Jx[j],pm2=Yn[i]J8[j];dCv=om1*Ul-pm1*U0;dCu=hh[u]*pm2-Jh*om2;}Y rh=zk*Z.5,.06*dv)+Xm.65*Y(dCv)*qy,-.5*zk,2.*zk)L ri=zk*Z.5,.06*du)+Xm.65*Y(dCu)*qy,-.5*zk,2.*zk)R tb=((rh<=ri?2:1)<<16)|v;Y td=p<0?0:lost-v9[p]L qt=wn-rf*ck[Xu-pz*td-(1-pz)*vo[v]*kn-Z rh,ri)-zk*(.25*abs(i-j)/N)X p>=0)qt-=xl*zk*(wh[p]/16.)X v==zh[u].Xg())qt+=.35*zk;Y z=wn*r,reg=z-(vo[v]+v9[u])*r,di=abs(Q0-j),rj=r*ck[Xu L pu=dCu*(r*qy),pv=dCv*(r*qy)L jz=Xm Z pu+.1*du,pv+.1*dv),-1.,3.)L j2=.29*Z 8.,.2*Z du,dv))-.74*Jr.2*du)-.54*Jr.2*dv)L j3=1.9*z+3.02*reg-1.16*E 0.,reg)-1.18*td*r-1.37*Jr rj);j3+=j2-.4*Z 5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==zh[u].Xg());j3-=rg*(p>=0?wh[p]/16.:0.);j3-=ml*(.39*Xm pu,-1.,3.)+.25*Xm pv,-1.,3.)-.24*Xm Z pu,pv),-1.,2.)+.71*jz+.51*Xm jz,0.,2.));qt=(1.-wm)*qt*(r*4.9)+wm*j3-drop*(Q0==j)R k=qk++;Yv k&&z5[k-1]<qt){z5[k]=z5[k-1];km[k]=km[k-1];--k;}z5[k]=qt;km[k]=tb;}}Xs k9(Yd Uf mj=.0;V0)mj+=abs(Y(U0)*Yn[N]-Y(Ul)*Z2[N])*qy;Q Xm.003*N/(mj+.1),.45,4.);}Xl yl K[32],fx[25][32];Ze Zj qb W7;Y4 fy(J5,M sh I cs=Z sh,(M)jv[u]);Yi<32;++i I h=fx[cs][i];yl[u][i]=cs?us[u*24+h]:u;}}Y4 fz(M sh){Yi<=N;i++)qb[i][N]=qb[N][i]=0;Ys=1;k<=24;++k Uf rk=0,g=Hb j Qw i=1;i<=k;++i)g+=1./i;Yi<k;++i){rk+=g/k;g-=1./(Q0);Yv j<32&&(j+.5)<32*rk)fx[k][j++]=i;}}P Kp){fy(u,sh)Qj)Je=(sr(U8&Xr+((sr(U8 X5<<19);}}Xl f2=2,GAP=6,f3=3;Ua rm(Ke,qw&m){Zq r=Va R u=U5 Zq(Zj(r))*N)Up X S(r>>Kr(r W8 Xn)*na)W8];Xj(r&3)Qu&&x9)u=yg[((r W8 Xn)*x9)W8]R id=0,x=Wy,e=yl[u][(r>>35)&31]R v=e Xn;if(U5 r>>47)&7)<f2 Kv){id=((r>>56)*Vb)>>8;v=V3[id]X v<0||Xz(x+1)==v){id=qj.wf(u,id,(r>>4)&255);v=V3[id Q2}e=v V7 y=X1 X W3 W q2=x<y;W zj=((e W8)&&((r>>40)&3))?W(e X5:W(r>>42&1)R vk=1+U5(r>>50 Xn)*GAP)>>14)X U5 r>>43)&7)<f3)vk=zj?zt[v]:zz[u];{if(zj?(x+S(q2)<Vg-8||x+S(q2)>X7+8):(y-S(q2)<U7-8||y-S(q2)>Ug+8))H Xc!(e W8)&&f2>S(r>>47&7)Kv I cm=id;vk=Qd(zj){Yv y+vk<N&&qj.qn[U[y+vk-1]][cm]==U[y+vk])++vk U1{Yv x>=vk&&qj.qn[U[x-vk]][cm]==U[x+1-vk])++vk;}}S z=zj?y+vk:x+1-vk;Yo=D=q2?Z x+1,Ka,z)):y;S b=Uw=q2?(zj?y:x+1):Z x,E y+1,z))R c=q2?E y,Z N,z)):x+1;Xv=c-1;S i=a?Hd-Ki,j=U[He],k=Kd-1],A=Hd],hj=U[b],hk=c==N?N:Kd];Zj g=qb[i][hj]+qb[j][hk]+qb[k][A],h=qb[i][A]+qb[j][hj]+qb[k][hk];Wv=S(g&Kf(h&Yr;Ww=S(g Kg(h Vy;Uu=(Z2[c]Jx[b])*(Vw)-(Yn[c]J8[b])*(Vs);Ya}Xl pc K[6],xc K,np;Xs rn,kg;Ze Xf p6 W7;Y5 S p7(Yd,Yo,S c Vn=Hd-1],v=Kd-1],Vi[c]Wu p6[u][y]+p6[v][x]-p6[u][x]-p6[v][y];}Y4 wo(Yd,J5 I a=Wy+1,n=0,k[6]X a<N)P z=0;z<jv[u];z Vo b=Yt[us[24*u+z]Xn]R d=abs(b-a)X!b||d<2 Xd v=U[He],Vi[b]R A=Uk(x,b)+Uk(y,a)R B=Uk(u,He)+Uk(v,a-1)R g=p7(s,Uz-S(rn*28000*Qz(d)/N+.16*Z 9,Z A,B)))Q8 n>=6&&g<=k[5]Xd t=Z n,5);Yv t&&k
Kw<g)k[t]=k Kw,pc[u][t]=pc[u]Kw,--t;k[t]=g;pc[u][t]=y;n=Z 6,n+1);}xc[u]=n;}Ua ro(Q4,S qp,S wi Vn=X9(N),x=Wy+1 X!xc[u]||x>=N)Wr y=Yt[pc[u][X9(1+X9(xc[u]))]]X x>y)V6(x,y)X!x||x+1>=y)H Yo=0,b=0,c=0,d=Wh qg=-1e99;Yu<np;j++){Zq w=U2 R i=1+U5(w Up*qp)Up R k=(w&15)<(M)wi?i:1+U5(w>>8 Xn)*qp)W8)R A=x-(w&16?i:0),hk=y-(w&16?k:0),B=A+i,hj=hk+k X!A||A<0||B>=hk||hj>=N Xd f=w&16?p7(s,A,hk):p7(s,B,hj);ll qr=(Z2[hj]Jx[B])*(Yn[hk]J8[A])-(Yn[hj]J8[B])*(Z2[hk]Jx[A])L q=f-qr*kg;if(q>qg)qg=q,a=A,b=B,c=hk,d=hj,Uu=qr C!a)K5;m.j=c;F k3=V1 I x=Q1,y=U[j-1],v=J9,w=U[j]Hs(y,w),t=sr(x,w)Ht;};k3(a,c);k3(b,d);Ya}Xs p8[4096];Xl f4,f5;Ua fan(Q4,Y zq,Y qe,Y rp,Y&ja){Zq a=U2,b=U2 R u=U5 Zq(Zj(a))*N)Up X S(a>>Kr(a W8 Xn)*na)W8];Xj!(a&3)&&x9)u=yg[((a W8 Xn)*x9)W8]R i=Wy+1,e=yl[u][a>>35&31],v=e Xn;if(S(a>>46&7)<f2 Kv){v=V3[(a>>56)*Vb>>8 Q2 e=v V7 j=X1 X i==j||i-1==j)H W zj=e W8&&(a>>40&3)?W(e X5:W(a>>42&1)X zj?Uk(v,i-(i>j))>8:Uk(u,j-(i<=j))>8)Wr x=i==N?N:J9,y=!j?N:U[j-1];ll q=Z2[j]Jx[i],p=Yn[j]J8[i]L hd=qy*qe*p,h2=qy*qe*q;S vk=S(a>>43&7)<f3?(zj?zt[v]:zz[u]):1+U5(a>>50)*f5)>>14)R mn=i<j?(zj?j+1:0):j+1,mx=i<j?(zj?N:i-1):i-Qd(mn>mx)Wr k=zj?Z mx,j+vk):E mn,i-vk);Zj l=Je,h=qb[u][x]+qb[y][v];Xt zk=Xk*Xp;Y th=1/zq,qg=Hb f6=-1;Kj<f4;t Vo w=k+(zj?t:-t)X w>mx||w<mn)w=zj?mn+t-1:mx-t+Qd(w<mn||w>mx)Yy S o=w?U[w-Ki,d=w<N?U[w]:N;Zj ge=l+qb[y][d]+qb[o][x],jy=h+qb[o][d]R dg=S(ge&Kf(jy&Yr,dr=S(ge Kg(jy Vy L xd=p8[b&4095]*th;Y z=rp+dg*zk-dr*2e-6-(Z2[w]Jx Qx*hd+(Yn[w]J8 Qx*h2+xd;if(z>qg){qg=z;ja=xd;f6=w;Wv=dg;Ww=dr;Yy}b>>=12 C f6<0)H k=f6;D=Z{Hf,k});Xv=E{Hf,k})-1;Uw=i+j+k-D-Xv-1;Uu=(Z2[k]Jx Qx*p-(Yn[k]J8 Qx*q;Ya}Xl wp,ym;J6 lift(Yc,qc&w,Y xd,Yz,RNG&r I Y0=Uj;W q3=b-a<c-b;if(Z b-a,c-b)>4||c-a<3)H Zq rq[8]={}Wq&km=q3?v8:ph;F k3=Yg v Wx*p=&km[pg*v]V z=0;z<pg;z++)rq[z]|=p[z];}R l=q3?b:a,h=q3?c:b;Ys=q3?a:b;k<(q3?b:c)Kt k3(Y6)R p K,t K,n=0,f=0;W f7=ym&&X9(16)<ym;S xs=-1;P d=0;d<h-l;d Vo k=q3?l+d:h-d-1,x=Y6;W f8=rq[x>>6]>>(x&63)&1 X!f8&&f7&&k==xs){f8=Yw k3(x)C f8 T n>=wp)H t[n++]=x;if(f7&&((q3?zt[x]:zz[x])>1))xs=k+(q3?1:-1)U1 p[a+f++]=x C!n||!f)H if(q3){copy(Qe+a,Qe+b,p+a+f)Jc(t,t+n,p+c-n)U1{Jp(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);reverse_copy(t,t+n,p+a)Jc(Qe+b,Qe+c,p+a+n)V7 dg=0,de=0,zo=-Jy,u=Xz(a-1),v=u;ll po=Z2[a],dc Qw i=a;i<=c;i Vo x=i==c?Xz(c):p[i],y=Xz(i);Zj j=sr(u,x),k=sr(v,y);dg+=S(j&Xr-S(k&Xr;de+=S(j X5-S(k X5;u=x;v=y;if(i==c)Yy S d=Uk(x,i)X d>8)H zo+=d*w.q6[x];dc+=(po-Z2[Yt[x]])*jr[x];po+=hh[x]C Vp+dc>B||dg*U6-de*2e-6-qe*dc*qy+xd<=qa*zo)H copy(p+a,p+c,Qe+a);s.zs(a,c-1);Vp+=dc;s.Gi+=dg;s.Ei+=de;s.kt();w.jl(Vf,zo);Ya}Xs u3[65536],cn,u4;Xl rr,co;J6 f9(Q4,Y zq,Yz,Y&ja I a=(x9&&X9(4)Qu)?(Qr+1)%N:X9(N)R xr=Z N-a,X9(16)<co?zt[Hd]]:1+X9(rr))R b=a+xr,Vi[He],ne=0,nf=N-xr;P i=a;i<b;i++Vn=J9;ne=E ne,U7-i+a);nf=Z nf,Ug-i+a)V v:z3[u]Uy X1<a)ne=E ne,X1+Hc Us Uy X1>=b)nf=Z nf,X1-xr)C ne>nf)Wr l=Xz(a-1),h=Xz(b)Wq qt=V1){Zj z=sr(Hf)Wu S(z&Xr*Xk*Xp-S(z X5*2.e-6;}L kn=Jg*(Vw),cp=Jg*(Vs)L c0=qt(l,x)+qt(y,h)-qt(l,h)-kn*Z2[a]+cp*Yn[a];M zv=U2 Xn;Y h5=cn/zq,ss=Hb q0=-1;Y qg=c0+h5*u4*u3[U2 Xn]-Z 2.e-3,qa*8)V k=ne;k<=nf+xr;k++T(k>=a&&k<=b)||(k<a?k:k-xr)<ne||(k<a?k:k-xr)>nf Xd i=Xz(k-1),j=Xz(k)L z=qt(i,x)+qt(y,j)-qt(Hf)-kn*Z2[k]+cp*Yn[k]L nx=u3[(zv+k)Xn]*h5;if(z+nx>qg)qg=z+nx,q0=k,ss=nx C q0<0)H D=Z a,q0);Xv=E b,q0)-1;Uw=q0<a?a:b;ji(X3;ja=E 0.,ss);Ya}Xl gq,mo K[12],nr K;Y4 z6(){Xo I n=Wh jt[12]V Z0{if(qz[Xu<-1e6 Vx x=qz
[Xu-kn*v9[u]R t=Z 11,n)X n==12&&x<=jt[11])O Yv t&&x>jt Kw)jt[t]=jt Kw,mo[v][t]=mo[v]Kw,t--;jt[t]=x;mo[v][t]=u;n=Z 12,n+1);}nr[v]=n;}}Xl mp;Xs vq,vr,wq;Xs te,bc,bd,x3;Ze Hj>mq[24];Xl zp;Xl gr,p9;Xs tf;Xl nq W7;Xl cq,be;Y5 Zz v5(Vh,J qw&m,S zb T w.zu){xf(X3;Q V7*Hy)V7 gp=w.q9;w.q9+=zb;S zd=gp?Js[D]:0;ll o=Z2[D],r=Yn[D]V k=D;k<=Xv;k Vo v=Y6;F&z=fh[v];X1=k;Z2[Ud=o+=z.o;Yn[Ud=r+=z.p;S l=w.rd[k]=z.e-k,h=w.re[k]=k-z.l,b=w.qz[k]=w.q6[v];w.hj[k]=b*Ka,E l,h));Js[Ud=zd+=w.hj[k]C w.q9 T!gp)fill(Js+1,Js+D+1,0)X!gp)fill(Js+Xv+2,Js+N+1,zd);Xj zb)Ys=Xv+2;k<=N Kt Js[k]+=zb;}s.Ve;Vr}Zp u5{S zw K[16],xz=0;W jw=Zl Zz xn(){Wp Vt(zw[u],16,-Hc Z0 Kj<Vb;t Vo v=V3[t]X v>=0)zw[v][t]=u;}}Zp gs{S Hf,k;}R rs(Yd,S g,gs*v6,S ng T!jw||Vb<4)Q 0;Vk u=Wb m=0,l=0,r=0,jy[4],um[4],t=xz;F gt=V1,W6 T i<j?(k<i||k>j):(k>j&&k<i))v6[m++]={Hf,k};}X++xz>=Vb)xz=0;F k3=V1,S t I a=Q1,b=U[j]R h=i-1,k=j+1;h=Ka,i-zz[a]),k=Z N,j+zt[b]);gt(Hf,k);gt(Hf,h);};Y9 nt=2;P z=0;z<Vb;z++){t=(t+1==Vb?0:t+1)R a=zw[v][t],b=V3[t]X a==u||b==v Xd i=a==-1?-1:Yt[a]+1,j=b==-1?-1:Yt[b]X i==-1&&j==-1)O W p=l<nt&&a!=-1&&i!=g+1,q=r<nt&&b!=-1&&j+1!=g;P x=0;x<l;x++Uy jy[x]==a)p=Zl P x=0;x<r;x++Uy um[x]==b)q=Zl if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)gt(g,j,i)X p){jy[l++]=a;k3(i,g,t)C q){um[r++]=b;k3(g,j,t)C l>=nt&&r>=nt)Yy}Q m;}}xg;Zp Tide{S at=2048,gu[32768]R xn(ll c,ll g,ll e)J{Zq t=c*Jw+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;Q t>>49;}W tg(Yb,Y jm Ub at-gu[xn(Ho+Ww)]<=32 Qb j4(Yd){gu[xn(Vp,s.Gi,s.Ei)]=++at;}}va;Xl cr[24][3],u6[24][3];Zp Relief{Y zf=0,bf=0,z9,j5,vx,ku=0;float zn W7;Zz xx(){zf=0 Qb jl(Yd,Y qx){z9=U6;j5=Vd L jg K;F bg=Yg u,S v){M e=Je;Q v9[u]+vo[v]-(e&Yr*z9+(e Kh;};Yf<Wc Kt jg[k]=bg(Y6,U[Ud)R x=Wc-E 1,N/32);Uh(jg,jg+x,jg+Wc)L h=jg[x]+.035*j5 X!ku)ku=h;Ym ku+=.22*(h-ku);bf=E.03*j5,ku);zf=.855;zf*=Xm.958-qx,0.,.16)*6.25;vx=.70*j5;Wp Xo)zn[Xu=float(zf*Xm bg(U8-bf,0.,vx));}Z5 Y ti(S x,S y,S z,S A,S B,S hk Ub zn[x][B]+zn[y][hk]+zn[z][A]-zn[x][A]-zn[y][B]-zn[z][hk];}Z5 Y k3(Yb)J{if(!zf||V8)Q 0.;Yk=Xv;Q ti(a?Hd-Ki,U[He],Kd],Hd],U[b],c+1<N?Kd+Ki);}}z7;Zp ct{Zp Way{Xw a,b;S nu;Qc Ring{Way t6[2];};Ring mem W7;Zp tj{Xw Hf,x,y;};tj j4(Yb,S g I l=D,c=Uw,h=Uj;S q7=g==l?h:g==c?l:c,vb=g==l?c:g==c?h:l;Yo=U[g-1],b=U[g],x=Xz(q7-1),y=Xz(vb)Wu{(Xw)a,(Xw)b,(Xw)x,(Xw)y}Qb tk(tj u T x7)V6(u.i,u.j),V6(u.x,u.y)Wq&h=mem[u.i][u.j]R n=2;W6=0;Yv k<n-1&&(h.t6[k].a!=u.x||h.t6[k].b!=u.y))k++Zi;k;k--)h.t6[k]=h.t6[k-1];h.t6[0]={u.x,u.y,va.at}V7 nw(Yd,S g,u5::gs*ng,S tc I a=U[g-1],b=U[g]Wq&h=x7?mem[b][a]:mem[a][b]R n=2;Wf=0;v<n;v++Wx q=h.t6[v]X!q.nu)Yy S x=q.a,y=q.b;if(x7)V6(x,y)R i=x<0?0:Yt[x]+1,j=y<0?N:Yt[y]X i==g||j==g)O F k3=Yg p,S q,W6 T p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)Q;if(p<q?(p<k&&k<q):(k<=q||k>=p))Q;if(k==q||k==p)Q;ng[tc++]={p,q,k};}X j<N)k3(g,j,i);Xj i>0)k3(i,g,j);K9 tc;}}vy;Zp Memo{Zp Cell{M z5;S nu;float v7;}rt[65536];M t9(Yb){M x=U[D]*509+U[Uw],y=U[Xv]*509+U[Uw-1];M z=(Xz(D-1)+1)*509+Xz(Uj)+1;Q x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;}}ru;Xl kw;Zp gv{Y u2=0;Zp bh{Yo,A,b,B0,Hf,na,nb,x,y,fa;qw m;Y jp;S wr(S jy)J{if(a<=jy&&jy<A)Q x+(jy-a)X b<=jy&&jy<B0)Q y+(jy-b)Wu jy-na*(jy>=A)-nb*(jy>=B0)+na*(jy>=i)+nb*(jy>=j);}W rw(Yd,J qc&w,Yz,Y v7,Y qg,W gw){na=A-a;nb=B0-b;x=i-na*(i>=A)-nb*(i>=B0)+nb*(j<i);y=j-na*(j>=A)-nb*(j>=B0)+na*(i<=j)Wq&O0=Z2;F&hd=Yn;ll ox=O0[A]-O0[a],oy=O0[B0]-O0
[b],px=hd[A]-hd[a],py=hd[B0]-hd[b]Wq bj=Yg u,S v,ll o,ll p){Q(O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*Hu*p-(hd[v]-hd[u]-px*((v>=A)-(u>=A))-py*Hu*o;};Uu=bj(a,i,ox,px)+bj(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py)R dg=0,de=Wh jo=0.;F wt=Yg k,S l,S f T k<0||l>=N)Q;J5=Y6,v=U[l];M z=Je;dg+=f*S(z&Yr;de+=f*S(z Vy X z7.zf)jo+=f*z7.zn[Xu;}Wq vz=[&]Ye){wt(a,b,1);}Wq vc=[&]Ye){wt(a,b,-1);}X A==b){vc(a-1,a);vc(A-1,b);Hv,B0)U1{vc(a-1,a);vc(A-1,A);vc(He,b);Hv,A);vz(He,B0);}vc(i-1,i);vz(i-1,a);vz(B0-1,j)X i==j)vz(A-1,b);Ym vc(j-1,j),vz(j-1,b),vz(A-1,i);D=Z{a,b,Hf});Xv=E{A,B0,Hf})-1;Uw=A;Wv=dg;Ww=de;jp=v7+W1+jo;S n=-Jy X!gw&&(jp<=qg+qa*n||va.tg(Vf,jp)))H F bk=Yg l,S r){Ys=l;k<r;k++Vn=Y6,p=wr(k)R d=w.ql(u,p)X d>8)H n+=d*w.q6[u]V v:z3[u]Uy wr(X1)>=p)H P Us Uy wr(X1)<=p)H}Ya}X!bk(a,A)||!bk(b,B0))H if(!w.zu Wx js=[]V4{H}V k=D;k<=Xv;T k==a){k=A;O}if(k==b){k=B0;O}S r=Uj;if(k<a)r=Z r,a)X k<b)r=Z r,b)X k<i)r=Z r,i)X k<j)r=Z r,j)X!w.nd(k,r-1,wr(k)-k,n,js))H k=r;}}fa=n;jp-=qa*n;Ya}Zz zs(Yd,S*p)J{Ys=D;k<=Xv Kt p[wr(k)]=Y6;}};W gx(Vh,S g,Y v7,Yz,S ze T u2>.71)Wr u=Wb xo=2;S qp=Z nr[v],xo),gy=Z jv[u],xo);bh yo{},xa{}L top Qw v5=0;v5<2;v5++){W wn=v5==Qd(v5&&top>0)Yy P ix=0;ix<qp;ix Vo h4=Yt[mo[v][ix]]+1;P jx=0;jx<gy;jx Vo hc=Yt[us[u*24+jx]Xn]X h4==hc||h4==g||hc==g)O{S ka=1,kb=1;Yo=wn?hc:g-ka,b=wn?h4-kb:g,A=a+ka,hj=b+kb,i=wn?g:hc,j=wn?g:h4;if(Wk<0||A>N||hj>N Wj wn&&A>=b&&hj>=a)O F bl=Yg q){Q a<=q&&q<=A||b<=q&&q<=hj;}X bl(i)||bl(j))O xa.a=a;xa.A=A;xa.b=b;xa.B0=hj;xa.i=i;xa.j=j;W ok=xa.rw(s,w,Vz,v7,top,false)X!ok||xa.jp<=top||va.tg(s,xa.m,xa.jp))O F&m=xa.m;Hj>z5{Ho+Ww}R h=ze;Yv h<=zp&&mq[h]!=z5)++h;if(h<=zp)O top=xa.jp;yo=xa;}}}Xc top<=0)H F&m=yo.m;S uq K;yo.zs(s,uq)Jc(uq+D,uq+Uj,Qe+D)K1,yo.fa);Ya}}two;J6 pd;Ze Y9 rx=5;J6 kh(Vh,J qw&m,Y v7,Yz,S ze T ze==zp)pd=false,kw=8;M xn=ru.t9(X3;F&bm=ru.rt[xn W8];float gz=v7;if(bm.nu&&bm.z5==xn&&va.at-bm.nu<4800&&v7<=bm.v7+.024*x3)Wr jy=Jy;mq[ze]={Vp,s.Gi,s.Ei}Wq no=[]V4{H}R v=w.zo(Vf,jy,no)X v==w.q1)H v5(s,w,m,v);v7-=v*qa;S g0[3]={D,D+Uj-Uw,Uj}R g=-1;Y u7=1e5;F tl=Yg k T k<=0||k>=N)Q;S x=U[k-1],y=Y6 Jj]L z=(e&Yr*U6-.002*((e Vy*Xp)-v9[x]-vo[y]X z<u7)g=k,u7=z;}V t=0;t<3;t Vo k=g0[t];tl(k);cr[ze][t]=Xz(k-1);u6[ze][t]=Xz(k);}Ys=ze+1;k<=zp Kt Yu<3;j Vo x=cr[k][j]X x>=0&&Xz(Yt[x]+1)==u6[k][j])tl(Yt[x]+1)C g>0 Vn=Wb vx=Z jv[u],be)R n=Z gq,nr[v])L qg=ze?-vr:0.,mr=Wh ua=ze?-vr-bc*x3:0.;Y tn=ze?bd*x3:0.;qw wu,ub;S ry=N,rz=N;J W yp=ze&&!pd;Y Xe=qg,jo=0.;S xo=vx+n;S g1=xo?cq:Hb z0=0,xr=1;S a0=U[g-1],b0=U[g];Zj jy=qb[a0][b0];u5::gs xu[64]R tc=xg.rs(s,g,xu,rx);tc=vy.nw(s,g,xu,tc)V t=-tc;t<g1;t+=t<0?1:2 I z=vx==n?(z0>>1)+((z0&1)?vx:0):z0;S i=g,j=g;if(z<vx)j=Yt[us[u*24+z]Xn];Ym i=Yt[mo[v][z-vx]]+1;S vk=xr X++z0==xo)z0=0,++xr;if(t<0)i=xu[~t].Hf=xu[~t].j,z0=0,xr=Qd(i==j||i==j+1)O Yo=Z Hf),b=E Hf)R xi=i==g?a0:Q1,yi=i==g?b0:i==N?N:J9,xj=j==g?a0:j?U[j-Ki,yj=j==g?b0:U[j];Zj one=qb[xi][yj],two=jy+(i==g?qb[xj][yj]:qb[xi][yi]);ll po=Z2[i],pp=Yn[i],O2=Z2[j]-po,P2=Yn[j]-pp;S k0=i>j?E a+1,b-vk):Ka,a-vk),k1=i>j?Z He,a+vk):Z N,b+vk)V zj=0;zj<(t<0?1:2);zj Vo k=t<0?xu[~t].k:zj?k1:k0;if(k==a||k==b)O qw h;S h7=h.a=Z a,k),hj=E b,k),hk=h.b=a+b+k-h7-hj;h.c=hj-Qd(h7==D&&hj-1==Xv&&hk==g0[1]Wj!w.zu&&(w.re[h7]+hj-hk>8||w.rd[hk]+hk-h7>8)Xd xk=k?U[k-Ki,yk=k<N?Y6:N;Zj A=one+qb[xj][yk]+qb[xk][yi],h1=two+qb[xk][yk];h.un=S(A&Kf(h1&Yr;h.uo=S(A Kg(h1 Vy;h.dC=(Z2[k]-po)*P2-(Yn[k]-pp)*
O2;Y y5=v7+h.un*U6-Xx*h.uo-h.dC*Jg;S d=w.q7(h)L cu=Kc(z7.zf T y5+qa*d+.72*x3<=ua)O y5+=cu=z7.ti(xi,xj,xk,yi,yj,yk)C y5+qa*d<=ua Xd p=w.zo(s,h,d,Yg z){Q y5<=qa*z+ua;}Q8 p==w.q1||y5<=qa*p+ua Vx v0=v7+jk(s,h,1,qe)+cu;Y jm=v0-qa*p;if(jm<=ua)O Hj>z5{Vp+h.dC,s.Gi+h.un,s.Ei+h.uo}R ix=ze;Yv ix<=zp&&mq[ix]!=z5)ix++X ix<=zp Wj jm>0 T va.tg(s,h,jm)||!qs(s,h))O F xa=vy.j4(s,h,g)X ze&&kw){--kw;if(kh(s,w,h,p*qa,W4(xa);Ya}}vy.tk(xa);v5(s,w,h,p);Ya}{F g2=Yg x,S y T x==N||y==N)Q 0.;Y q=Kz Jj]Wu q-(e&Yr*U6+.002*((e Vy*Xp);}L ng=E{g2(xi,yj),g2(xj,yk),g2(xk,yi)});jm+=Z tn,te*ng)X jm<=(yp?Xe:qg)Xd x=U[h7],y=U[hj-1]X gr-nq[x][y]<p9)jm-=tf*x3;if(jm<=(yp?Xe:qg)||!qs(s,h)Wj jm>qg T yp)ub=wu,Xe=qg,jo=mr;qg=jm;wu=h;mr=v0;ry=x;rz=y;}Xj h.a!=wu.a||h.b!=wu.b||h.c!=wu.c){ub=h;Xe=jm;jo=v0;}ua=E ua,(yp?Xe:qg)-tn);}}Xc wu.b){ct::tj t6=vy.j4(s,wu,g)X kh(s,w,wu,mr,W4(t6);Ya}nq[ry][rz]=gr;if(ub.b&&!pd){pd=Yw ct::tj t6=vy.j4(s,ub,g)X kh(s,w,ub,jo,W4(t6);Ya}}Xc ze&&two.gx(s,w,g,v7,Vz,ze))Ya}qw ny;ny.a=D;ny.c=Xv;ny.b=g0[1];ny.dC=-Uu;ny.un=-Wv;ny.uo=-Ww;v5(s,w,ny,-v);bm={xn,va.at,gz};H}Zp bn{S pt=0,n K,zi K;Zz jl(Yd){++pt Ut Vn=Y6,v=Xz(k+1)X n[u]&&zi[u]==v)n[u]++;Ym n[u]=1,zi[u]=v;}}Y zf Ye Ub n[a]&&zi[a]==b?Jr Y(n[a])/E pt,1)):0.;}}xv;Zp tp{using ff=Zq;Ze Y9 hl=3841,he=8192,h8=12288,hc=4096;Zp Arc{Xw v,xs;Qc cv{S uc,qn;Y jp;Qc e2{ff z5;S bo;ll x4;ff sig;Qc Map{e2 jq[hl+1]R qk=Hb km[he]={};Xf X4[4][hc],qn[4][hl+1];Zz xx(){qk=0;memset(km,0,Jo(km));memset(X4,0,Jo X4)V7 xz(ff x){M g=(x*0x9e3779b97f4a7c15ull)>>(64-13);Yv km[g]&&jq[km[g]].z5!=x)g=(g+1)&(he-1)Wu g V7 k3(ff x,ff sig=0 I&i=km[xz(x)]X!i){i=++qk;jq[i]={x,-1,0,sig}V Qm<4;b++Wx&w=X4[b][(sig>>(b*12))&(hc-1)];qn[b][i]=w;w=i;}K9 i;}}bp[2];cv r3[2][h8];Arc bq K[h8];Xf p[hl]K;ff z5[512],kr[hl],tag K,v1[hl]R n=Hb J2=3840;Y zd=.283,qn=zd;tp(){RNG r(93979)V z=0;z<512;z++){z5[z]=(U2&~511ull)|z;if(z<505)tag[z]=U2&~(ff(hc-1)<<((z&3)*12));}}Zz gm(Yd,Y qx T qx<qn||n>=J2||n>=hl-1)Q;Ju[n++]);qn+=(.985-zd)/J2 Qb tq(Zw,Y js,S x5=0,Y qe=1.){Ju[n])R r=n+1-x5;Vt(kr,r,0);Vt(v1,r,0);Map*x=bp,*y=bp+1;cv*u=r3[0],*v=r3[1];x->xx();x->jq[x->k3(0)].bo=0;u[0]={N,-1,0}L z9=Xk*Xp;Y qg=V9;S U4=-1,nz=-1;Y ja=0;F w=[&]Ye){Zj h=Hm(h&Yr*z9-(h Kh;}R by[hl]Ut Hp y->xx()V j=0;j<r;j Vo v=p[j+x5][k];kr[j]^=z5[v];v1[j]^=tag[v];by[j]=y->k3(kr[j],v1[j])V7 q=Hb cm=Y6,xl=k?U[k-Ki;ja+=w(xl,cm)Jx[k]*jr[cm]*qy*qe;P h=1;h<=x->qk;h++){e2&kk=x->jq[h]X kk.bo<0)O P Qm<4;b++)P t=y->X4[b][(kk.sig>>(12*b))&(hc-1)];t;t=y->qn[b][t]){ff zb=kk.z5^y->jq[t].z5;S z=zb&511 X(z&3)!=b||z>=N||zb!=z5[z]||lo[z]>k||hi[z]<k Vx v0=-1e30;S arg Qw i=kk.bo;i>=0;i=u[i].qn Uf f=u[i].jp+w(u[i].uc,z)X f>v0)v0=f,arg=i;}v0-=kk.x4*jr[z]*qy*qe;e2&to=y->jq[t];to.x4=kk.x4+hh[z]X q>=h8)O bq[k][q]={(Xw)z,(Xw)arg};v[q]={z,to.bo,v0};to.bo=q;if(t==by[r-1]I zi=k+1<N?U[Ud:N;Y f=v0-ja+w(z,zi)-w(cm,zi)X f>qg)qg=f,U4=k,nz=q;}++q;}Xc!q)Yy V6(U8;V6(x,y)C U4<0)Q;F ut=U;Ys=U4;k>=0;k--Wx a=bq[k][nz];nz=a.xs;ut[k]=a.v C q5(ut)&&ma(ut)>s.hb()+V9 T z4(ut)<=B)s.xx(ut),Vq Xj qe<2.5&&Zr<js)tq(s,js,x5,qe==1.?1.5:2.5);}}};Ze tp up;Zp Flow{Zq tr K[8]={};Xf xs K={},jz K={}R ts=Wh v5=1.,nov=1.,wv=1.,ww=-1.;Zz yq(Yd,Y q4 I dif=0,k3=0,r4=0 Ut Vn=Y6,v=k==Wc?N:U[Ud;Zq&km=tr[u][v/64],h=Uo(v&63);dif+=v!=xs[u];k3+=!(km&h);km|=h;r4+=Z 12,abs(jz[u]-k));jz[u]=k;xs[u]=v C++ts==1)Q;Y z=dif+.03*N;v5+=.2*Qz(dif)/N-v5);nov+=.2*(k3/z-nov)L br=Xm r4/(9.*z)-(1.23-.46*q4),-.55
,.55);wv=exp(.5625*br)L g3=nov;if(ww<0&&q4<vq&&q4>=.18&&g3<.07){ww=q4;vq=q4;}}}v3;Zp bt{S ms=1,g4=12,r5=5;S r6=2048,wi=5;Y bv=.35,zd=.28;Zp bw{ll qr;Y z5;S cg,jm,bg,zb;Qc List{bw a[16]R n,bx;Zz put(bw q I j=n++;Yv j&&a[j-1].z5<q.z5)a[j]=a[j-1],--j;a[j]=q;}Qc n5{qw m;S mid=0,zb=Wh qt=0,z5=0;};Xs g5(Y amp,M wg,J5,Um amp*u3[((wg^M(u*509+v))*0x9e3779b9u)W8];}W g6(Yd,J qc&w,S h,Yz,Y xd,Y n6,M wg,n5&ut){List q2[41],q3[41]R tt[2]={};Xt z9=Xk*Xp;J W cw=vl+s.hg>=1.;Vk f=U[h-1],t=U[h];M ku=qb[f][t]V zj=0;zj<2;zj Vo n=zj?N-h:h;F g7=zj?q3:q2;P ko=0;ko<=Z n-1,g4);ko Vo i=zj?h+ko:h-ko;J5=zj?J9:Q1 X Uk(u,h-1+zj)>8||(!ko&&ms==2))O F&q=g7[tt[zj]];q.n=0;q.bx=u X!ko)q.put({0,0,h,0,0,0});Ym P xr=1;xr<=Z n-ko,r5);xr Vo c=zj?i+xr:i-xr;qw m;D=zj?h:c;Uw=i;Xv=(zj?c:h)-1 X!qs(X3)Yy S zb=w.zo(Vf,Jy,[]V4{H}Q8 zb==w.q1 Xd p=c?Kd-Ki,d=c<N?Kd]:N;M jy=qb[p][d]+qb[Q1][J9];M j3=zj?qb[p][t]+qb[Q1][d]:qb[p][J9]+qb[f][d]R g=S(j3&Kf(jy&Yr,r=S(j3 Kg(jy Vy;ll cx=(Z2[Uj]Jx Qx*(Yn[i]J8[D])-(Yn[Uj]J8 Qx*(Z2[i]Jx[D]);q.put({cx,g*z9-r*Xx-cx*Jg-zb*qa,c,g,r,zb})C q.n)++tt[zj];}}Y1<tt[0];a++)P Qm<tt[1];b++Wx&x=q2[a]Wq&y=q3[b]R u=x.bx,v=y.bx X(u==f&&v==t)||(ms==3&&u!=f&&v!=t))O M e=Je R g=S(e&Kf(ku&Yr,r=S(e Kg(ku Vy L vs=g*z9-r*Xx+xd;Y wx=g5(n6,wg,U8 L ud=Qy;U9 Wx&l=x.a[i]X cw&&l.z5+y.a[0].z5<ud)Yy Yu<y.n;j++Wx&z=y.a[j]X cw&&l.z5+z.z5<ud)Yy qw m;D=l.cg;Xv=z.cg-1;Uw=Wy+1;m.j=X1;Wv=g+l.jm+z.jm;Ww=r+l.bg+z.bg;Uu=l.qr+z.qr;S zb=l.zb+z.zb;Y d=W1-qa*zb;if(d+xd<=0 Vx q9=d+xd+wx;if(q9>ut.z5)ut={m,h,zb,d,q9},ud=Qy;}}K9 ut.mid!=0;}Y4 tu(Vh,J n5&ut Wx&m=ut.m;S h=ut.mid;F b=Qe X Uw<h)rotate(b+D,b+Uw,b+h)X m.j>h)rotate(b+h,b+m.j,b+Uj)K1,ut.zb);}W r7(Wa I h=1+X9(Wc)X x9&&X9(8)<wi)h=Z Wc,Qr+1);n5 a;M wg=U2 X!g6(s,w,h,Vz,p8[wg&4095]/zq,bv/zq,wg,a))H tu(s,w,a)Q3}};Y4 kp(Yd){Y1<N;++a){ta[a]=-1e9;P c:zh[a])ta[a]=E ta[a],sv(a,c)*Xk-X0(a,c)-pz*vo[c]);}}Y4 g8(Vh,M qf){x7=!x7;V6(hh,jr);V6(z3,xw);V6(ph,v8);Jp(y7.Z1,y7.Uv);Vl l=lo[i];lo[i]=Wc-hi[i];hi[i]=Wc-l;fh[i]={S(hh Qx,Jf};V6(v9[i],vo Qx;xc[i]=0;Yu<i;j++){V6(SR[i*N+j],SR[j*N+i]);V6(p6[Un,p6[j]Qx;V6(ck[Un,ck[j]Qx;V6(qz[Un,qz[j]Qx;V6(nq[Un,nq[j]Qx;}}Kj<Vb;t Vo a K;Vt(a,N,-Hc Z0{S v=V3[t]X v>=0)a[v]=u;}Wp V3[t]=a[u];}qj.u1()Wq r8=[&](qd&x){Jp(x.p.Z1,x.p.Uv);x.zs(0,Wc);};V6(zt,zz)X xv.pt){bn fr{};fr.pt=xv.pt;Vt(fr.zi,N,-1)Vj a Vo b=xv.zi[a]X b>=0)fr.zi[b]=a,fr.n[b]=xv.n[a];}xv=fr C v3.ts I jy K;Vt(jy,N,N)Vj a++){jy[v3.xs[a]]=a;v3.jz[a]=Wc-v3.jz[a];}Xy(jy,N,v3.xs)Vj a++){v3.tr[a][N/64]&=~(Uo(N%64))V Qm<a;b++Wx&x=v3.tr[a][b/64]Wq&y=v3.tr[b][a/64]X((x>>(b%64))^(y>>(a%64)))&1)x^=Uo(b%64),y^=Uo(a%64);}}}r8(s);r8(xm);w.xx(s)Ut)Js[Ud=Js[k]+w.hj[k];Yi<Qf;i++)Jp(up.p[i],up.p[i]+N)R cy K,cz K;Wp{Yo=U7,b=Ug V v:z3[u])a=E a,X1+Hc Us)b=Z b,X1-1);cy[u]=a;cz[u]=b;}Xt ti=.47,dis=.65,qr=.72;Wp Xo)if(qz[Xu>-100. I i=Wy,j=X1;F tv=Yg a,W6,S d I q0=k-(d<k)L g9=Y((Z2[k]Jx[d])*jr[a]-(Yn[k]J8[d])*hh[a])*qy;S vk=Ka,E cy[a]-q0,q0-cz[a]))Wu qr*Xm g9,-.4*x3,2.*x3)+dis*x3*Jr.24*vk);}L rj=Z tv(u,j,i),tv(v,Q0,j));qz[Xu=sv(U8*Xk-X0(U8-.075*ck[Xu-ti*(rj+x3*.55*abs(i-j)/N);}k8(Hw);kp(s);p3(s)Xq Y9 u8=32,tw=5;Ze constexpr Y fb=.29,bz=1.3;J6 arch(Wa Vn=X9(N)X x9&&X9(3)Qu)u=yg[X9(x9)]R v=yl[u][X9(32)]Xn;if(X9(3)Qu&&nr[u]){v=u;u=mo[v][X9(Z nr[v],5))]V7 b=Wy+1,c=X1 X b+2>c)Wr l=Z b,1+X9(tw)),q=Z N-c,1+X9(tw)Q8 X9(2))l=zz[u]X X9(2))q=zt[v]R a=b-l,d=c+q;if(a<0||d>N)Wr ne=E{b+1,U7-4,Vg-5}),nf=Z
{c-1,Ug+6,X7+5}Q8 nf<ne)H ll h7=Vs,h0=Z2[d]Jx[c],hd=Vw,h2=Yn[d]J8[c]R Vi[d-1],i=a?Hd-Ki,j=d==N?N:U[d],f=U[b],t=Kd-1];M k3=qb[i][f]+qb[t][j]+Je;M sub=qb[i][x]+qb[u][f]+qb[t][v]+qb[y][j]L wk=bz/zq;Y qg=0;bt::n5 ut;P h=ne;h<=nf;h Vo k=U[h-1],z=U[h];M A=k3+qb[k][x]+qb[y][z],B0=sub+qb[k][z];qw m;Jt=b;m.j=c;Xv=d-1;Wv=S(A&Kf(B0&Yr;Ww=S(A Kg(B0 Vy;Uu=(Z2[h]Jx[b])*hd-(Yn[h]J8[b])*h7+(Yn[c]J8[h])*h0-(Z2[c]Jx[h])*h2;Y jo=p8[U2&4095]*wk;Y ea=Wv*Xk*Xp-Ww*2.e-6-Uu*Jg+jo;if(ea+qa*Jy<=qg)O qw p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;F no=[]V4{H}R q2=w.zo(s,p,w.q7(p),no)X q2==w.q1 Xd q3=w.zo(s,p2,w.q7(p2),no)X q3==w.q1 Vx zb=W1+jo-qa*(q2+q3)X zb<=qg||!qs(s,p)||!qs(s,p2))O qg=zb;ut={m,h,q2+q3,zb,zb}C!ut.mid)H bt::tu(s,w,ut)Q3}Zp Drift{Xw lag[32]K;S at=Wh b3=-1;Y yq(Yd,S n,Y n7,S kz,Y ue,Y kn I jb=0,xn=at++%n;Vl u=J9,v=Xz(Q0);jb+=lag[xn][u]!=v;lag[xn][u]=v C at<=n)Q 1.;Y u9=(jb+.05*N)/(kz+.05*N)L cm=(N*(1.-exp(-ue*8192*n*.46/N))+.05*N)/(n7+.05*N)L rel=Xm u9/cm,.35,2.5)X b3<0)b3=rel;b3+=.17*(rel-b3)Wu pow(b3,kn);}}b4;Zp Purse{Y c K,p K,r9 K,bb K;Zz j3(){Xy(v9,N,r9);Xy(vo,N,bb);Xy(v9,N,c);Xy(vo,N,p)Qb b5(){Xy(r9,N,v9);Xy(bb,N,vo)Qb eb(Yd Uf v4=.05;Y wm=.92;Y ha=.1;P i=1;i<N;i++Vn=Q1,v=J9;M q=Je L ec=(q&Yr*U6-(q Kh;Y err=ec-c[u]-p[v]L d=v4*Xm err,-x3,x3)L r=.5;c[u]+=r*d+ha*v4*(r9[u]-c[u]);p[v]+=(1.-r)*d+ha*v4*(bb[v]-p[v]);}Y y=0;Yh{v9[i]=r9[i]+wm*(c[i]-r9 Qx+y*.5;vo[i]=bb[i]+wm*(p[i]-bb Qx+y*.5;}}}uf;Zp Filter{Y ug=-.9926;W mt(Yb,Y ea,Y xd,Y qx,Y zq,Y qe,Y mu,W paid,J qc&w,Y qa T ea+xd<mu-1.78*x3)H F jg=V1 T i<0||j==N)Q 0.;S x=J9,y=U[j];M q=qb[x][y]Wu(Kz-(q&Yr*U6+(q Kh)/x3;};Yk=Uj;Y d0=jg(a-1,b),d1=jg(He,c),d2=jg(c-1,a)L h=E{d0,d1,d2}),g=d0+d1+d2-h-Z{d0,d1,d2})L q=(ea+xd)/x3;Y z5=(.37025)*(1.)+(.1487)*(qx)+(1.2146)*(1./(zq*x3))+(.09235)*(Jr xd/x3))+(.4611)*(Z 2.,q))+(.2091)*(h)+(-.895)*(g)+(-.2493)*(Xm Uu*Jg/x3,-1.,1.))+(-.46725)*Qz(qx>=vq))L p0=jg(a-1,a),p1=jg(He,b),p2=jg(c-1,c);z5+=(1.4348)*(E{p0,p1,p2}));z5-=(.273175)+.9926;W b6=z5>=ug;ug=Xm ug+.0022*(b6-(.72*(.45+qx))*paid),-6.,2.)Wu b6;}}n8;Zp Shuttle{S p K,at K,m,b7 K={},b8=0;ll A K={},he K={Qc j6{S v[9],n=0;ll o=0,h=0,c=0;Zz k3(J5){v[n++]=u;c+=o*Jh;o+=hh[u];h+=Jh;}}x;Zp e3{S g=0,e=0;ll yr=Wh n9=0;}t;S node(Yo Ub a<0||a>=m?N:p[a]Qb xn(){Yi<m;i++Vn=p[i];at[u]=i;A[Q0]=A[i]+hh[u];he[Q0]=he[i]+Jh;}U9)at[x.v[i]]=-1;}e3 kf Ye,J j6&y)J{J5=node(a-1),v=node(b)Wq b9=[&](J j6&r){Q r.n?qb[u][r.v[0]]+qb[r.v[r.n-1]][v]:Je;}Wq zn=[&](J j6&r Wx&z=z7.zn;Q r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[Xu;};M l=b9(x),r=b9(y)Wu{t.g+S(l&Kf(r&Yr,t.e+S(l Kg(r Vy,t.yr+x.c-y.c+(x.h-y.h)*A[a]+(x.o-y.o)*(he[m]-he[b]),t.n9+(z7.zf?zn(x)-zn(y):0.)}Qb ys Ye,J j6&y,J e3&v){Uq+a+x.n,p+b,(m-b)*Yx);U9)b7[p[a+i]=x.v[i]]=b8;m+=x.n-y.n;x=y;t=v;xn();}W nd(Wa){++b8;S root=x9&&X9(2)?Qr:X9(N)R xo=4;m=N;x=j6{};t={0,0,Vp,0.};Ju);Xy(Z2.Vv,N+1,A);Xy(Yn.Vv,N+1,he)R xz=0;e3 jp;j6 X4;Y xt=-1e12;Yu<4;j Vo xr=1+X9(xo),a=Xm root+1-xr+X9(xr),0,N-xr);j6 y;Yi<xr;i++)y.k3(p[a+i]);e3 v=kf(a,a+xr,y)L qt=U6*v.g-Kn+v9[p[a+xr-1]]+vo[p[a]]+.3*r.nh()/zq;if(qt>xt)xt=qt,X4=y,jp=v,xz=a;}ys(xz,xz+X4.n,X4,jp)L xd=p8[U2&4095]/zq;P ze=0;ze<16;ze Vo u7=0,xt=m,f=x.v[0],l=x.v[x.n-1];U9 Vn=x.v[i]V a:z3[u])u7=E u7,at[a]+Hc b:xw[u]Uy at[b]>=0)xt=Z xt,at[b])C u7>xt+xo)Wr qg=-1,yt=-1,fa=Wh qt=-1.e12,ng=0;e3 v4,U4;j6 um;S c2=5;F z2=Yg ed,S Wt){j6 y;P n=0;n<=xo;n Vo a=ed-Wt*n,b=a+n;if(Wk>m)Yy if(n Vn=
p[Wt?a:He]X b7[u]==b8)Yy if(Wt){y=j6{}V q=a;q<b;q++)y.k3(p[q])U1 y.k3(u)C a>xt||b<u7||(!ze&&!n))O e3 v=kf(a,b,y)L bx=U6*v.g-Kn+xd X!n Uf jm=uy(s.hg,Xk,Xp*v.g)-Kn+xd-(v.yr-Vp)*qy*qe;if(jm+w.q9*qa<=ng||va.at-va.gu[va.xn(v.yr,s.Gi+v.g,s.Ei+v.e)]<=32 Xd d=0 X!w.zu){Vl u=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n]R h=w.ql(u,i)X h>8){d=w.q1;Yy}d+=w.q6[u]*h;}}jm-=qa*(d-w.q9)X d!=w.q1&&jm>ng)ng=jm,yt=a,U4=v,fa=d;O}Y d=0 X!w.zu)U9 Vn=x.v[i],off=a+i;d+=w.q6[u]*E{0,U7-off-n,off-Ug});}ll yr=t.yr+x.c+A[a]*x.h+(he[m]-he[b])*x.o+Z x.o*y.h,y.o*x.h)L z5=bx+v9[y.v[n-1]]+vo[y.v[0]]-Jg*(yr-Vp)-qa*d;if(z5<-.54*x3)O z5+=.26*r.nh()/zq;if(z5>qt)qg=a,um=y,qt=z5,v4=v;}};z2(xz,0)X u7<=xt)z2(u7,0),z2(xt,1);Yi<Z c2,jv[l]);i Vo a=at[us[l*24+i]Xn]X a>=0)z2(a,1);}Yi<Z c2,nr[f]);i Vo b=at[mo[f][i]]X b>=0)z2(b+1,0)C yt>=0){ys(yt,yt,j6{},U4);Xy(p,N,U.Vv);s.Gi+=U4.g;s.Ei+=U4.e;Vp=U4.yr;s.kt();s.zs(0,Wc);qw h;h.c=Wc;w.jl(s,h,fa-w.q9);Hl Q3}if(qg<0)H xz=qg+x.n;ys(qg,qg+um.n,um,v4);}H}S batch(Vh,RNG&r,Y qx,Y zq,Yz T qx<.065||qx>.958)Q 0;Q nd(s,w,r,zq,Vz);}}ca;Zp ee{Ze Y9 uu=1;Zp Mark{S vd,zw;Qc tx{Y qt;S X4,rec;Qc e2{tx a,b;S qk;ll mv;};Mark uq[255030];e2 j7[506]R q7 K,vb K,xs[506],qn[506],jz K;W fuse(Vh,Vk*ty,Yz I qk=0;Yu<=N;j++){xs[j]=j-1;qn[j]=j+Qd(j<N)jz[ty[j]]=j;}Vl j=jz[J9],b=q7[i]=xs[j],a=vb[i]=qn[j]X b>=0)qn[b]=a;xs[a]=b;}tx js{0.,N,-1};j7[N]={js,js,0,0}L zk=U6,yr=Jg;W zn=(uu&32)&&z7.zf;F wt=[&]Ye Wx e=Hm(e&Yr*zk-(e Kh+(zn?z7.zn[a][b]:0.);}Wq ef=Yg u,S xz,ll xl,J e2&d Uf l=d.a.qt+wt(u,d.a.X4),r=d.b.qt+wt(u,d.b.X4)R p=(l>=r?d.a:d.b).rec;S ql=w.ql(u,xz)L f=ql>8?-1.e50:E l,r)-Y(xl*Jh)*yr-ql*w.q6[u]*qa;uq[qk]={u,p}Wu tx{f,u,qk++};}V W2=J9,j=jz[u],h=vb[i];xs[h]=j;xs[j]=q7[i]Wq&uc=j7[h]R q2=uc.qk+1;ll mv=uc.mv+hh[u]Wq one=ef(u,N-q2,Z2[N]-mv,uc);j7[j]={one,one,q2,mv}V k=q7[i];k>=0;k=xs[k]J7=ty[k];mv+=U0;++q2;ll xl=Z2[N]-mv;F byA=ef(u,N-q2,xl,j7[k])Wq byB=ef(v,N-q2,xl,j7[j]);j7[k]={byA,byB,q2,mv};j=k;}}F x=j7[0].a,y=j7[0].b;tx ut=x.qt>=y.qt?x:y;S fa=0,uc=N,jb=0;G>p;p.reserve(N)V i=0,t=ut.rec;i<N;++i J7=uq[t].vd;J5=J9;p.Wg;jb+=v!=u;fa+=w.ql(v,i)*w.q6[v];t=uq[t].zw;uc=v C!jb)H qd q;q.xx(p)X q.qr>B)H if(!fa)qm(q)X q.hb()-s.hb()-(q.qr-Vp)*(qe-1.)*qy<=qa*(fa-w.q9)+1.e-13)H s=q;w.xx(s);w.q9=fa;if(fa)Yh Js[Q0]=Js[i]+w.hj[i];Hl;Ya}W draw(Vh,RNG&r,Yz I p K X!Qf||(uu&1)||(!(uu&2)&&X9(3)Qu)T Ur)H Xy(xm.p.Vv,N,p)U1{S xo=Z Qf,uu&4?Qf:uu&8?95:813);Xy(up.p[Qf-1-X9(xo)],N,p);}W ok=fuse(s,w,p,Vz)Wu ok;}}zy;Y4 eg(Zw,X8,Jb,Y bv=1.,Y mu0=.0 T bv>.5&&N>=50)kv(Wn);uf.j3();z7.xx()L uh=.12;Xt curve=.11,db=1,dd=.982,CH=.059,fade=.058;Vk ms=1,qp=4,wi=6;Xt eh=1.82,fc=.35,pEnd=.747;np=2;rn=.6;Y qq=1./ps;kg=29000/(qq*100+.002);V2){xc[i]=0;Yu<N;++j)p6[Un=S(kg*(qq*sv(Hf)-X0(Hf)));}kg*=qy;Xt live=.874,f6=1.4,rho=.27,vn=.05;Y b3=-1;S ej K;Yh ej[J9]=Xz(Q0)R yu=8;Vk GRate=256;cn=1.18;u4=1;rr=7;co=5;if(N>=50)for(Y&d:u3 Uf u=(Y7(1048576)+.5)/1048576.;d=-log(-log(u));}te=.82;bc=.34;bd=.7;x3=Vd;mp=12;wq=1.63;cq=30;be=5;vq=.039;Xt ek=.76,gateW=1,cb=1.5;Vk ft=8;tf=.30;p9=3;Xt lose=2.52;gq=be;if(gq&&N>=50)z6()L q4=0;Xt ramp=lose*1.875,c3=.018;Vk liftR=7;wp=4;ym=6;f4=4;f5=GAP;Yi<4096;i++)p8[i]=-log((i+.5)/4096.);ra=13;yf=4;f2=2;GAP=6;f3=6;rb=1.5;xl=.06;rf=.05;J W df=N>=20,za=bv>.5;if(za){Vb=qj.xz=0;Vt(zt,N,1);Vt(zz,N,1);}Y zk=Xp+38.*Z.01,Xk)L T0=df?zk*(za?.38:.135):bv*p4(s,qv,1)L Tend=df?zk*.055:T0*1e-4;Y zq=1./T0,adj=.0;long zi=Wh zd=Zr,el=1.
/E 1e-9,qi-zd);Vq long zx=0,zg=0;qc j2;qd peak;Y xt=-Z9 R b9=0 Zi J F&km:xw)b9+=S(km Z4);J M qf=N<50?0u:(4*b9<N?6:13);Vk fq=15-ms;if(qf)fz(qf);W vt=Qg&&Vp<=B;if(vt){Vt(j2.q6,N,4);j2.xx(s);j2.zu=Yw Wp if(U7||Ug!=Wc)j2.zu=Zl}Y yv=1.;S z8=0;Xt m8=(Qg)?k9(s):.0;Y qa=.0,qe=1.;F ve=[&](){vt=Zl if(!Qh)Q;F p=jf(U)X q5(p)&&z4(p)<=B)s.xx(p);Ym s=xm;Qh=0;Vq}R yw=0,mid0=0,late0=Wh ya=.625;Y tz=.385;constexpr Y sens=.92,dh=1.1,dj=.28;Y9 tau=15;RNG dk(Hg^0xcef8da413ULL);Ze bt cc;RNG dl(Hg^0xabb195c18ULL);RNG grow(Hg^0xc0371793ULL)Zi;;zg++T(zg&255)Qu Uf t=Zr;gr=1+p9+S(zg>>10)Jm*el;q4=qx;two.u2=qx;mp=qx<.44?12:12;yu=qx<.42?10:11;f2=3+(qx<.45?-1:1)*Qd(vt&&qx>=tz&&qx<.956 Hk 16383)){tz+=.25;uh=qx;uf.b5();g8(s,j2,qf);xg.xn();uf.j3();xt=-1e20;F dm=[](F km I xs K;Vt(xs,N,-1);Yh if(km[i]>=0)xs[km[i]]=i;Xy(xs,N,km);};dm(ej);Yf<Z tau,b4.at)Kt dm(b4.lag[k])C vt&&qx>=uh){uh=qx+.052;if(qx>=.12&&qx<.959)z7.jl(s,qx);Ym z7.zf=0. C vt Hk 2047)){zx+=ca.batch(s,j2,grow,qx,zq,Vz)C vt&&zy.uu&&qx>(zy.uu&64?.18:zy.uu&128?.68:.38)&&qx<.969 Hk(zy.uu&16?8191:zy.uu&256?131071:32767))){zx+=zy.draw(s,j2,dk,Vz)C vt&&qx>=fb Hk(u8-1)))Yu<E 1,256/u8);j++)zx+=arch(s,j2,qv,zq,Vz)X vt&&cc.ms&&qx>=cc.zd&&qx<.982 Hk(cc.r6-1))&&cc.r7(s,j2,dl,zq,Vz))++zx;if(Qg&&qx>=.08+xv.pt*.15)xv.jl(s)X Qg Hk 16383))v3.yq(s,qx)X Qg T!Qf&&qx>=up.qn){uf.b5();kv(Xk);k8(Hw);uf.j3();}up.gm(s,qx)C Qg&&qx>=ya&&qx<.975&&!Ur){ya+=.085;qd b=xm;Y f=x0;up.tq(b,qi,Ka,Qf-960)Q8 x0>f+V9&&x0-s.hb()+qa*Qh>(qe-1)*(xm.qr-Vp)*qy){s=xm;if(vt){Qh=0;j2.xx(s);}}Xc N>=20&&(zg&16383)Qu T!zg||(zg&Xr==0)kp(s);p3(s)C qf T qx>=.03 T!(zg&4095))uf.eb(s)C Kx)vp(s,qv)X za&&(zg&4095)Qu Uf f=s.hb(Q8 f>xt){peak=s;xt=f C(zg&(xg.jw?32767:Xr)Qu T xg.jw&&Vb==16 T!(yw%8))qj.xz=12+late0++%4;Xj!(yw%2))qj.xz=6+mid0++%6;Ym qj.xz=yw/2%6;}yw++;qj.gm(peak);xg.xn();xt=-Z9;}Xc(zg&511)Qu Vn=U5 zg>>8)%N);fv(s,u);fv(s,(u+1)%N);wo(s,u);wo(s,(u+1)%N);fy(u,qf);fy((u+1)%N,qf)C za)qe=1.+fc*m8*E.0,1.-qx/pEnd);Xj mu0>.0)qe=1.+mu0*E.0,1.-1.2*qx)C vt Uf u=qx/dd;if(u>=1.)ve();Ym{if(zg&&!Qh)++z8;if(zg&&Kx){yv=Xm yv*exp(.10*(CH*.18-z8/32.)),.04,4.);z8=0 X!j2.zu&&(zg Xn)Qu)j2.gn(s);}qa=zk*.075*.25*yv*pow(2./.075,u*u);}Xc df&&zg&&Kx Uf rate=(zx-zi)/8192.;Y decay=qf&&za?fade:.01;Y ue=eh*(qf?1.2:1.)*(za?.019:.003)*pow(decay,qx*(1+curve*(1-qx))*db)R yx=0;Vl&h=ej[J9],v=Xz(Q0);yx+=h!=v;h=v;}Y n7=N*(1-exp(-f6*ue*8192/N))L u9=yx/(n7+.02)X Qg){u9*=v3.wv;if(qx>=dj)u9*=dh*b4.yq(s,tau,n7,yx,ue,sens)C b3<0)b3=u9;b3+=(u9-b3)*rho;Y v4=Xm-vn*log(.025+live*b3+(1-live)*rate/(ue+1e-6)),-.06,.06);adj=Xm adj+v4,-1.8,1.);zi=zx;}zq=1./(T0*pow(Tend/T0,qx)*exp(adj));}vr=wq/zq;qw m;Y ja=-Qd(qf&&zg%GRate==0 T!f9(Wl,zq,qe,vt?qa:0,ja))O}Xj qf&&(Hg>>60)<(M)ms T!((Hg&7)?ro(Wl,qp,wi):four(Wl,qp,wi)))O}Xj qf&&U5 Hg>>60))<ms+fq T V4(Hg>>48&15)<yu T!fan(Wl,zq,Vz*Z 10,Qh),ja))O}Xj!rm(Wl))O}Xj!kf(Wl,qf)Vx d=W1 X vt){d+=z7.k3(X3 R jy=j2.q7(m)L xd=Jn;F dn=[&]Qz mu T V8||q4<c3)Q;Y wy=xd*(lose+q4*q4*ramp)X q4>=vq+.01&&d+wy<=mu&&U5 Hg>>34)&15)<ft T d+wy+cb*x3<=mu&&d+xd+1.78*x3<=mu)Q;F jg=[&]Ye T Wk>=N)Q 0.;S Vi[b]Jj]Wu Kz-(e&Yr*U6+(e Kh;}L ng=E{jg(D-1,Uw),jg(Xv,D),jg(Uw-1,Uj)});wy=gateW*wy+ek*ng C n8.mt(Vf,d,xd,q4,zq,qe,mu,d+wy>mu,j2,qa)&&qs(X3){zp=q4>=vq?mp:Kc(kh(s,j2,m,d+xd,Vz,zp)){Hl;++zx X!Qh)Vq}}}X d+xd+qa*jy<=0){dn(0);O}F x2=Yg x){Q d+xd<=qa*x;}R zb=j2.zo(Vf,jy,x2)X zb==qc::q1||x2(zb)T!V8&&q4>=c3 I z0=U[D],z1=U
[Uw]R fa=j2.zu?0:j2.qz[D]*j2.ql(z0,D+Uj-Uw)+j2.qz[Uw]*j2.ql(z1,D);dn(qa*(fa-jy));}O}if(va.tg(Vf,d+xd-qa*zb)Wj!(V8==2?wj(X3:V8?ju(X3:qs(X3)T!V8&&S(Hg>>50&15)<liftR&&lift(Vf,j2,xd,Vz,qv)){zx++X!Qh)Vq}O Xc!V8){v5(s,j2,m,zb)U1{xf(X3;j2.jl(Vf,zb);}Hl U1{if(d<0&&d+(Jn)<=0 Wj!jj(X3)O xf(X3;}zx++X!Qh&&(d>0||vt||qe!=1.)&&Vp<=B)Vq}uf.b5();ve();Vq x9=0 Xq uint16_t j8 W7;Xl zl=0;Y4 uv(T!Qf){zl=0;Q;}V2)memset(j8[i],0,Jo(uint16_t)*N)V r=0;r<Qf;++r){J Xf*km=up.p[r];Yf+1<Qk)j8[km[k]][km[Ud]++;}zl=Qf;}Ja j9 Ye T Wk<0||a>=N||b>=N||!zl)Q.0;Q Jr Y(j8[a][b])/zl);}LX Zp Band{using ff=Zq;Zp vu{ff a,b;vu operator&(vu x Ub{a&x.a,b&x.b};}vu operator|(vu x Ub{a|x.a,b|x.b}Qb t9(W6){Hn|=Uo(k&63)Qb del(W6){Hn&=~(Uo(k&63))V7 X4(Ub a?Xb(a):64+Xb(b)V7 pop(T a I i=Xb(a);a&=a-1;Q i V7 i=Xb(b)+64;b&=He;Q i;}W has(W6 Ub(Hn>>(k&63))&1 V7 qk(Ub J3(a)+J3(b);}operator W(Ub a||b;}};Ze vu qu(S i){Q{i<64?(Uo i)-1:W9,i<=64?0ULL:(Uo(i-64))-1}Xq Y9 hl=128,he=1<<16,hf=1024,h8=24;Zp Job{S at,to,dq,fd,kk,zi,xr,qi;ll o,p;vu z3,em;Qc Line{vu y5,e1;S tm,zi;M hash;Y qt;Qc Ed{Y ea,f;M code;S src;Xw vd;Qc Back{Xw en,vd;}R qp=244,mw=15,xo=112,fe=6;Y jc=1.;Y rj=.188,wx=.044,ds=.24,disp=.12;S my[hf*(h8+8)]L eo=.11,bins=126;Y dt[4096]L ep=.1,mix=1.37,yu=.81,grip=1;S brk K={}R tries=5,land=2;Y cd=1.04,dw=.6,wide=1.4;Ql>mt(Ke I n=Z{N,126,xo/2+Y7(xo)}Q8 Wd>=yu I zd=Y7(N-n+1)X Y7(5)Qu)zd=Y7(2)?0:N-n;Vt(brk,N,1)Wu{zd,zd+n}V7 qk=Z land,(n+10)/11)L j5=Vd,dx K,v0 K;S vf K,vs[2]R q2=N,q3 Qw i=1;i<N;i Vo a=Q1,b=X2]L ev=Qp;dx[i]=(ev-grip*(v9[a]+vo[b]))/j5+mix*(zl?j9(Uz:xv.zf(Uz);vf[i-1]=i;}dx[0]=.5;Y g=1.e6;S X4=Y7(N),Xe=Y7(N)V r=0;r<tries;r Vo i=1+Y7(Wc),a=Q1 R e4=Z jv[a],14)X!e4 Xd u=zh[a][Y7(e4)]R j=Wy X!j||abs(j-i)<n/6||abs(j-i)>dw*N Vx b=dx[i]+dx[j]+(v9[a]+vo[u]-sv(a,u)*Xk+X0(a,u))/j5;if(b<g)X4=i,Xe=j,g=b;}vs[0]=X4;vs[1]=Xe;Y fuzz=ep*(.5+Wd)L w=wide*Z N,E n,S(n*(1+Wd))))V i=1;i<N;++i I d=N;Yu<qk;j++)d=Z d,abs(i-vs[j]))L z=(d*qk-.42*n)/w;Y near=z;v0[i]=near+cd*dx[i]-fuzz*u3[Va Xn];brk[i-1]=0;}Uh(vf,vf+n-1,vf+Wc,[&]Wi v0[a]<v0[b];});Yf<n-1;k Vo i=vf[k];q2=Z i,q2);q3=E i,q3);brk[i-1]=1;}q2=Ka,q2-1);q3=Z N,q3+1)X q2<n/6)q2=Kc(N-q3<n/6)q3=N;Q{q2,q3}V7 kx=0,tab[he]={},loc[he],own K,kc[hl],xp;M z5[hl]L qt[hl][hl],dy[hl],xl[hl],z9,j5;ll po[hl],pp[hl]R pi[hl];Job vd[hl];Ed we[hf*(h8+8)];Line Xg[hf],vb[hf];Back c4[hl][hf];Band(){RNG gen(212733)Zi F&x:z5)x=gen.qn();}Y w Ye)J{Zj e=Hm(e&Yr*z9-(e Kh Qb ce(Ke,S l,S r,W ye){j5=Vd;z9=Xk*Xp;S m=0;Vt(own,N,-Hc i=l;i<r;I j=Q0;Yv j<r&&!brk[j-1])++j;Job&z=vd[m++];z.at=i;z.to=j;i=j;}xp=m;if(ye)Jp(vd,vd+m);po[0]=pp[0]=pi[0]=0;Yi<m;i++Wx&z=vd[i]R a=z.at,b=z.to;S u7=0,xt=N;Uc Vn=Y6;own[u]=i;u7=E u7,U7-k+a);xt=Z xt,Ug-k+a);}z.xr=b-a;z.dq=ye?r-xt-z.xr:u7-l;z.fd=ye?r-u7-z.xr:xt-l;z.o=Vs;z.p=Vw X ye)V6(z.o,z.p);z.kk=U[ye?He:a];z.zi=U[ye?a:He];po[Q0]=po[i]+z.o;pp[Q0]=pp[i]+z.p;pi[Q0]=pi[i]+z.xr;kc[i]=i;}sort(kc,kc+m,V1){Q vd[i].fd<vd[j].fd;});Yi<m;i++)vd[kc[i]].qi=i;S q7=l?U[l-Ki,qn=r<N?U[r]:N;vd[m].zi=ye?qn:q7;vd[m].kk=ye?q7:qn;F er=[&]Wi ye?w(b,a):w(Uz;}V a=0;a<=m;a++Vn=vd[a].zi,b=a==m?0:a+1,v=vd[b].kk;Y z=er(U8;xl[b]=z;dy[a]=(u==N||v==N)?z*.5:((1-ds)*.5*(z+(ye?vo[u]-v9[v]:v9[u]-vo[v]))+ds*(ye?vo[u]:v9[u]));}Yi<=m;i++){Job&d=vd[i];d.em={};d.z3={}X i<m)Ys=d.at;k<d.to;k Vo v=Y6 V a:(ye?xw[v]:z3[v])Uy own[a]>=0&&own[a]!=i)d.z3.t9(own[a]);}Y jt[h8]R nn=0,ind[h8]R k=i==m?0:Q0;Yu<=m;j++Uf zo=er(d.zi,vd[j]
.kk)-xl[j]+dy[j?j-1:m]-dy[i];qt[Un=zo/j5;if(zl&&j!=m&&j!=i&&j!=k Uf ns=ye?j9(vd[j].kk,d.zi):j9(d.zi,vd[j].kk)X ns>.01)zo+=.12*j5*ns C j==m||j==i||j==k Vx z=zo-disp*j5*(.014*abs(pi[k]-pi[j])+.2*Z 4,E{0,vd[j].dq-pi[k],pi[k]-vd[j].fd}))Q8 nn==mw&&jt[nn-1]>=z Xd t=Z nn,mw-1);Yv t&&jt Kw<z)jt[t]=jt Kw,ind[t]=ind Kw,--t;jt[t]=z;ind[t]=j;nn=Z nn+1,mw);}Yu<nn;j++)d.em.t9(ind[j]);}}Zz np(Zw,X8,S l,S r,W ye,Y js){ce(s,qv,l,r,ye)R m=xp;Line*x=Xg,*y=vb;x[0]={qu(m),qu(m),0,m,0,0}R n=1,qg=-1,ix=Wh xt=1.e-12,u7=-1.;S wz=0,id0=-1;Y ev=rj*j5*(.4+1.2*Wd),eta=wx*j5*1.7*Wd L ny=jc*qy/j5;ev/=j5;eta/=j5;Yi<4096;i++)dt[i]=eta*u3[Va Xn];Yf<m&&n;k++Hp S e4=0;kx++R yy[256]={}L floor=u7-eo;vu dz={~qu(k+1).a&qu(m).a,~qu(k+1).b&qu(m).b}V j=0;j<n;j++Wx&t=x[j];vu a=t.y5;S w=kc[t.e1.X4()],yz=vd[w].fd,at=t.tm;if(yz<at Xd v=t.zi;vu u6={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))}R gaps=u6.qk();vu vg=(u6|vd[v].em)&a;S ku=u6.X4(Q8 ku+1<m&&a.has(ku+1))vg.t9(ku+1)X yz==at)vg={},vg.t9(w);Yv vg I i=vg.pop()Wq&z=vd[i]X z.dq>at||z.fd<at||(i!=w&&yz<at+z.xr)||(z.z3&a)Xd g=gaps+S(i&&a.has(i-1))+S(a.has(Q0))-Qd(g>fe)O ll hk=Kc(i!=ku){vu b=a&qu(i);Yv b Vn=b.X4()R e;if(u<64){ff kr=(~b.a)&(W9<<u)X kr){e=Xb(kr);b.a&=(W9<<e)U1{e=64;b.a=0;}}Ym{ff kr=(~b.b)&(W9<<(u-64));e=64+Xb(kr);b.b&=(W9<<(e-64));}hk+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;}}Y d=t.qt+qt[v][i]-hk*ny;vu uc=a;uc.del(i)X uc.a==dz.a&&uc.b==dz.b Uf qr=d+qt[i][Ud X qr>xt)xt=qr,qg=k,wz=j,id0=i;}M h=t.hash^z5[i]R b=(h+z5[i]*13585u)W8;Y fit=d-ev*g+dt[Va&4095]X fit<floor&&n>qp/2&&h!=0 Xd e;if(tab[b]==kx&&we[loc[b]].code==h&&we[loc[b]].vd==i){e=loc[b]X d<=we[e].ea)O yy[my[e]]--U1 tab[b]=kx,loc[b]=e=e4++R bin=84+S(Xm(fit-u7)*bins,-84.,171.));yy[bin]++;my[e]=bin;we[e]={d,fit,h,j,(Xw)i};}}S fe=qp,vv=255;Yv vv>0&&fe>yy[vv])fe-=yy[vv--]X e4>=qp)u7+=(vv-84)/bins;Ym u7=E-2.5,u7-.2);n=0;Y1<e4&&n<qp;a Vo b=my[a]X b<vv||(b==vv&&--fe<0)Xd j=n++Wq&c=we[a]R i=c.vd;F&z=vd[i]Wq&t=y[j];t=x[c.src];c4[k][j]={(Xw)c.src,(Xw)i};t.qt=c.ea;t.y5.del(i);t.e1.del(z.qi);t.tm+=z.xr;t.zi=i;t.hash=c.code;}V6(x,y)C qg>=0 I ids[hl];ids[qg]=id0;ix=wz;Ys=qg-1;k>=0;k--Wx z=c4[k][ix];ids[k]=z.vd;ix=z.en;}F p=U;Yo=ye?r-pi[qg+1]:l;Yf<=qg;k++Wx&z=vd[ids[ye?qg-k:k]]V j=z.at;j<z.to;j++)p[a++]=U[j]C!q5(p))Q;if(z4(p)>B)jc=Z 32.,jc*1.35);Ym{jc=E 1.,jc*.91)X ma(p)>s.hb()+1.e-12)s.xx(p),Vq}}}Zz tu(Zw,X8,Y js){Yv Zr<js Wx[l,r]=mt(s,qv)R a=r-l;np(s,qv,l,l+a,Y7(2),js);}}};Y4 d3(Zw,Jb){G>yb(N),w0(N);W vh=Yw Yv vh&&Zr<qi){vh=Zl Y1<N&&Zr<qi;a++)P xr=1;xr<=4;xr++)P dir=0;dir<2;dir++)P d=1;d<N;d++){qw m;V8=Kc(dir==0){Jt=a+xr;Xv=Uw+d-1 U1{Uw=a;Xv=a+xr-1;D=a-d C D<0||Xv>=N||Uw>Xv)Yy ji(X3 X jk(Vf,1)>V9&&jj(X3){xf(X3;vh=Yw}Xc Hh)Yy V2 I fs=N,lp=-1;Wf:xw[J9])fs=Z fs,X1)V u:z3[J9])lp=E lp,Wy);yb[i]=fs;w0[i]=lp;}Y1+2<N&&Zr<qi;++a I x=Hd],cMax=Z{Wc,hi[x],yb[a]-1})V c=a+2;c<=cMax;++c I y=Kd]X lo[y]>a||w0[c]>=a)O qw m{};V8=1;Jt=-1;Xv=c;u0(X3 X jk(Vf,1)>V9&&k6(X3){xf(X3;vh=Yw Yy}}}}Vq}Y4 x6(qd&jd,Ux&x8){qd je;je.xx(x8);W d4=jd.qr>B?je.qr<jd.qr:je.qr<=B&&je.hb()>jd.hb()+V9;if(d4&&q5(x8)){jd=Jd(je);qm(jd);}Jq w1(Zw,X8,S q2,S q3,Y ky){Zp c5{G>vi,w2;Zh<ll>x4{0};}xq[2];G>c6(N,-1),jt(N,0)R zj=0;Vk nd=1+Y7(6)V k=q2;k<q3;I js=Z q3,k+1+Y7(nd))Zi;k<js;++k J7=Y6;c5&c=xq[zj];c6[v]=zj;c.vi.Wg;jt[v]=S(c.vi Z4);c.x4.Zk c.x4.Wt()+U0);}zj^=1 C Qn.Y8)Q;P d=0;d<2;++d)Wf:xq[d].vi I y2=0;U3 Uy c6[u]==1-d)y2=E y2,jt[u]);xq[d].w2.Zk y2);}
Vk n0=Kk Z4,n1=Qn Z4,ui=2*(n1+1);Xt q8=-1e100;Kb>dp((n0+1)*ui,q8);Zh<M char>zw(dp Z4,0);Vk q7=Xz(q2-1),vb=Xz(q3);Xt mz=Wn Wq er=Yg u,Um mz*sv(U8-X0(U8;};dp[0]=dp[1]=0;Yi<=n0;++i)Yu<=n1;++j I x5=i*ui+2*j,k=q2+i+j;if(dp[x5]==q8&&dp[x5+1]==q8 Xd prev0=i?Kk[i-1]:q7,prev1=j?Qn[j-1]:q7;ll y6=L0+Z2[q2]+xq[0].x4[i]+xq[1].x4[j]V d=0;d<2;++d I h=d?j:i,ty=d?i:j;J c5&c=xq[d]X h==S(c.vi Z4)||c.w2[h]>ty Xd v=c.vi[h]X k<Vg||k>X7 Vx f0=dp[x5]+er(prev0,v),f1=dp[x5+1]+er(prev1,v)R v6=d?x5+3:x5+ui;dp[v6]=E f0,f1)-ky*Y(y6*Ul)/B;zw[v6]=f1>f0;}}S i=n0,j=n1,off=i*ui+2*j;S d=dp[off+1]+er(Qn.Wt(),vb)>dp[off]+er(Kk.Wt(),vb);G>p=U;Ys=q3-1;k>=q2;--k I xs=zw[i*ui+2*j+d];Qi=d?Qn[--j]:Kk[--i];d=xs;}x6(s,p);Jq kd(Zw,X8,S qp,S es,Y ky,Jb){Zp et{S J4,U4,uj,m0;ll x4,qe;};Zh<et>xp;G>wz(N)Vj I b=Z N,a+1+Y7(es));et u{a,b,0,N,Vs,Vw}V h=a;h<b;++h J7=U[h];wz[v]=xp Z4;u.uj=E u.uj,Vg-(h-a));u.m0=Z u.m0,X7-(h-a));}xp.Zk u);a=b;}Vk n=xp Z4;qp=Z qp,n);Vk t0=1<<(qp-1),xo=2*qp,jq=t0*xo;Xt q8=-1e100;G>d5(n*qp,0)V Xg=0;Xg<n;++Xg)Kj<qp&&Xg+t<n;++t){J et&u=xp[Xg+t]V h=u.J4;h<u.U4;++h)P p:z3[U[h]]I nz=wz[p]X nz>=Xg&&nz!=Xg+t)d5[Xg*qp+t]|=1<<(nz-Xg);}}Xt z9=Wn;Kb>wt(n*(4*qp+1))V a=0;a<n;++a)P b=Ka,a-2*qp);b<Z n,a+2*qp+1);++b I x=U[xp[a].U4-1],y=U[xp[b].J4];wt[a*(4*qp+1)+2*qp+b-a]=z9*sv(x,y)-X0(x,y);}Kb>dp(jq,q8),qn(jq);Zh<M Xw>Wt((n+1)*jq);G>qk(t0),y3(1<<qp)V m=1;m<t0;++m)qk[m]=qk[m>>1]+(m&Hc m=1;m<(1<<qp);++m)y3[m]=(m&1)?1+y3[m>>1]:0;dp[qp-1]Qw kq=0;kq<n;++kq T(kq&7)Qu&&Hh)Q;fill(qn.Z1,qn.Uv,q8)V m=0;m<t0;++m I Xg=kq-qk[m]X Xg<0||Xg>=n Xd ke=m<<Qd(n-Xg<qp&&(ke>>(n-Xg))Xd q0=xp[Xg].J4;ll y6=L0+Z2[q0]V kr=ke;kr;kr&=kr-1){J F&u=xp[Xg+Vu(kr)];q0+=u.U4-u.J4;y6+=u.x4 V7 ki=((1<<Z qp,n-Xg))-1)&~ke Zi;ki;ki&=ki-1 I t=Vu(ki),b=Xg+t X(d5[Xg*qp+t]&~ke)||q0<xp[b].uj||q0>xp[b].m0 Xd w3=ke|(1<<t),ko=y3[w3],v6=(w3>>(ko+1))*xo+qp+t-ko;Y qg=q8;S xl Qw z=0;z<xo;++z Uf v0=dp[m*xo+z]X v0==q8)O Yo=Xg+z-qp;if(a>=0)v0+=wt[a*(4*qp+1)+2*qp+b-a]X v0>qg){qg=v0;xl=m*xo+z;}Xc qg==q8)O qg-=ky*Y(y6*xp[b].qe)/B;if(qg>qn[v6]){qn[v6]=qg;Wt[(kq+1)*jq+v6]=xl;}}}dp.V6(qn)V7 z=max_element(dp.Z1,dp.Z1+xo)-dp.Z1 X dp[z]==q8)Q;G>p(N)R U4=N;P kq=n;kq>0;--kq I Xg=kq-qk[z/xo],nz=Xg+z%xo-qp;J F&u=xp[nz];U4-=u.U4-u.J4 Jc(Qe+u.J4,Qe+u.U4,p.Z1+U4);z=Wt[kq*jq+z];}x6(s,p);Jq w4(Zw T N>18||Vp<=B)Q;Vk J2=1<<N;Zh<ll>y6(J2,L0),qg(J2,B+1);Zh<M char>zw(J2);G>y2(N,0)Qj)P p:z3[v])y2[v]|=1<<p;qg[0]Qw zv=0;zv<J2;++zv T zv)y6[zv]=y6[zv&(zv-1)]+hh[Vu(zv)]X qg[zv]>B Xd q0=K8(zv)V q2=(J2-1)^zv;q2;q2&=q2-1 J7=Vu(q2)X(y2[v]&~zv)||q0<Vg||q0>X7)O ll qr=qg[zv]+y6[zv]*Ul+U0*t5[v]R v6=zv|(1<<v)X qr<qg[v6]){qg[v6]=qr;zw[v6]=v;}}Xc qg.Wt()<=B){G>p(N)R zv=J2-1;Ys=Wc;k>=0;--k){Qi=zw[zv];zv^=1<<Qi;}s.xx(p);Vq}}CW J6 w5(Zw,Jb){G>x8(N),y2(N)Qj)U3)y2[v]|=1<<u;M eu=0;W y4=Zl F e6=[&](F&&self,W6,S zv,ll y6,ll qr,Y g,Y e)->Zz{if((++eu&4095)Qu&&Hh)y4=Yw if(y4||qr>B)Q;if(k==N Uf f=w8(g)-Y(qr)/B-.002*e;if(f>x0){s.xx(x8);Vq}Q;}V0 Uy!(zv&(1<<v))&&X7<k)Q;V0 T(zv&(1<<v))||(y2[v]&~zv)||Vg>k Xd zi=k?x8[k-1]:-1;x8[k]=v;self(self,k+1,zv|(1<<v),y6+U0,qr+Ul*y6+t5[v]*U0,g+sv(Ku,e+rv(Ku);}};e6(e6,0,0,L0,0,0,0)Wu!y4;Jq uw(Zw,Jb T N<=10||Hh)Q;Zh<G>>hk(N+1);Zh<ll>t1(N+1,L0)R ew=0;Yf<=Qk){V0 T X7<k)t1[k]+=U0;Xj Vg<k&&X7>=k)hk[k].Wg;}ew=E ew,V4 hk[k]Z4)X ew>20)Q;}Zh<G>>uk(N+1,G>(N,-1));Yf<=Qk)P Qm<V4 hk[k]Z4;++b)uk[k][hk[k][b]]=b;F w6=[&]Qz z9,Y qe)->G>{Zp St{Zj zv;Xf zi;Y v0;S zw;};Zh
<Zh<pair<Xf,Xf>>>v1(N+1);Zh<Zh<St>>lay(2);lay[0].Zk{0u,-1,.0,-1});Y9 d6=1<<20,m1=24000;Zh<Zq>d7(d6,W9);G>ex(d6,-1),pe;pe.reserve(16384);Yf<Qk T(k&7)Qu&&Hh)Q{}R v2=0,kj=-1;G>elig;V0)if(Vg<=k&&X7>=k){elig.Wg X X7==k T uk[k][v]>=0)v2|=1<<uk[k][v];Ym kj=v;}}S szK=V4 hk[k]Z4,t2[22]V Qm<szK;++b)t2[b]=uk[Ud[hk[k][b]];Zp EI{S v,ob,nb;Zj cf;};Zh<EI>einf;Wf:elig){W blk=Zl Zj cf=0;U3 T Ug<k Xd bu=uk[k][u]X bu>=0)cf|=1u<<bu;Ym{blk=Yw Yy}Xc!blk)einf.Zk{v,uk[k][v],uk[Ud[v],cf});}F&curL=lay[k&1]Wq&vj=lay[!(k&1)];vj.clear()V q0:pe){d7[q0]=W9;ex[q0]=-1;}pe.clear()V si=0;si<V4 curL Z4;++si){J St&st=curL[si];Zj c7=W5 v2&~st.zv;S c8=K8(c7)+(kj>=0?1:0)X c8>1)O ll y6=t1[k];Zj mm=st.zv,proj=0;Yv mm I b=Vu(mm);mm&=mm-1;y6+=hh[hk[k][b]]R nb=t2[b]X nb>=0)proj|=1u<<nb;}for(J F&ei:einf J7=ei.v;if(ei.ob>=0&&((st.zv>>ei.ob)&1u)Wj c8==1 T kj>=0 T v!=kj)O}Xj ei.ob<0||!((c7>>ei.ob)&1u))O Xc(ei.cf&~st.zv)!=0)O Zj nm=proj|(ei.nb>=0?(1u<<ei.nb):0u)L lk=st.zi>=0?(z9*sv(st.Ku-X0(st.Ku):.0;Y nv=st.v0+lk-qe*Y(y6*Ul+U0*t5[v])*qy;Zq z5=((Zq)nm<<10)|(Zq)(v+1)R h=U5 z5*Jw)>>(64-20));Yv d7[h]!=W9&&d7[h]!=z5)h=(h+1)&(d6-1)X d7[h]==W9){d7[h]=z5;ex[h]=V4 vj Z4;pe.Zk h);vj.Zk{nm,(Xf)v,nv,si})U1{S ix=ex[h]X nv>vj[ix].v0){vj[ix].v0=nv;vj[ix].zw=si;}}}Xc vj.Y8)Q{}X vj Z4>m1){Uh(vj.Z1,vj.Z1+m1,vj.Uv,[](J St&a,J St&b){Q a.v0>b.v0;});vj.V5(m1);}v1[Ud.reserve(vj Z4)Zi F&v:vj)v1[Ud.emplace_back(v.zi,v.zw);}F&fin=lay[N&1]X fin.Y8)Q{}R bi Qw i=1;i<V4 fin Z4;++i)if(fin[i].v0>fin[bi].v0)bi=i;G>ord(N)R ci=bi;Ys=N;k>=1;--k){ord[k-1]=v1[k][ci].X4;ci=v1[k][ci].Xe;K9 ord;}L qe=1.;P it=0;it<5&&Zr<qi;++it Uf z9=1./E 1.,vl+(Ur?s.hg:xm.hg))Wq p=w6(z9,qe)X p.Y8)Yy ll c=z4(p)L d8=x0;x6(s,p)X c>B)qe=Z 1e6,qe*2.5+.5);Xj qe>1.)qe=E 1.,.5*(1.+qe));Xj it>=1&&fabs(x0-d8)<V9)Yy}}S main(){T_START=CK::now();CPU_START=clock();CPU_BUDGET=getenv("ROUTE_TL")==nullptr;Xt TL=atof(envs("ROUTE_TL","4.75"));RNG qv(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);ni();N Wz;L0=zr();B=zr();Qv.V5(N);hh.V5(N);jr.V5(N);t5.V5(N);vl=0;Yh{Qv[i]=fg();hh[i]=zr();jr[i]=zr();t5[i]=zr();vl+=Qv[i];pf+=jr[i]*L0+hh[i]*t5[i];}SR.assign(Zt)N*N,0)Jv[i]=Z ux(),100000u)Jv[i]|=Z ux(),1000u)<<17;S hl Wz;xw.Ui,{});z3.Ui,{})V e=0;e<hl;e++Vn Wz-1,v Wz-1;xw[u].Wg;z3[v].Zk u);}lo.V5(N);hi.V5(N);Yh{lo[i]Wz-1;hi[i]Wz-1;}h3=vl+100.*(Wc);qy=1./Qz)B;vm();Yh fh[i]={S(hh Qx,Jf}L t3=0;Y1<N;a++Uf m Qw Qm<N;b++)m=E m,sv(Uz);t3+=m;}ps=E 1.,vl+.7*t3);e9=.15;mi();kv(1./ps);xh();Ky>kl;G>ey=ks([](S,Um zm(v);}Q8 ey.Y8||!q5(ey)){Vc none(N,0);ey.clear();nj(none,0,&ey);}Hi"edf",ey}Q8 N>1)Hi"sidney",jf(y9(Z Ks.14,Zr+.55)))}Q8 N>1)Hi"nn",ks([](S zi,Um zi<0?1e-9*zm(v):fm(Ku;})})L jh=Kc(N>1&&N<=600)Hi"cc",jf(pw(jh))}Q8 N>10)md(kl,qv,Ks.13);qd k5;W ez=Zl Y yd=-Z9;ll xe=numeric_limits<ll>::E)Zi F&[name,p]:kl T!q5(p))O ll c=z4(p)L f=ma(p);W e0=!ez||(c<=B&&(xe>B||f>yd))||(c>B&&xe>B&&c<xe)X e0){k5.xx(p);ez=Yw yd=f;xe=c;}Xc!ez T!q5(ey))Q 1;k5.xx(ey);}qm(k5);W exact=N<=10&&w5(k5,Ks.8)X N>=2&&!exact){w4(k5);uw(k5,Z Ks.25,Zr+.45)Q8 k5.qr>B){kd(k5,qv,7,1,1e10,Ks.2)V k7=0;k7<8&&k5.qr>B&&Zr<Ks.18;++k7)w1(k5,qv,0,N,1e6)V t4=0;k5.qr>B&&Zr<Ks.96;++t4){qd z2=k5;if(t4%3==1){J F&p=kl[Y7(kl Z4)].Xe;if(q5(p))z2.xx(p);}wl(z2,qv,Z Ks.96,Zr+Ks.065)Q8 z2.qr<k5.qr)k5=Jd(z2)X k5.qr>B)kd(k5,qv,7,1+Y7(5),1e10,Ks.96);}}qm(k5);{S ul=0;V2)ul+=hi[i]-lo[i];xg.jw=ul>.26*N*N&&hl<2*N;Y ud=N>=150&&ul>.22*N*N&&hl<3*N?.91:.82
;eg(k5,qv,Ks(N<50?.962:ud),.7);k5=Ur?k5:xm;if(N>=50&&!Ur Uf tm=Zr X Qf)up.tq(k5,Z Ks.945,tm+Ks.05));uv()L preBF=x0;Ze Band w;w.tu(k5,qv,Ks.98)X Qf&&x0>preBF+V9&&Zr<Ks.990){k5=xm;up.tq(k5,Z Ks.992,Zr+Ks.015),Ka,Qf-960));}}}qd s=Ur?k5:xm;d3(s,Ks.994)X!Ur&&Zr<TL){s=xm;d3(s,TL);}}Ux&um=(!Ur&&q5(xm.p)&&z4(xm.p)<=B)?xm.p:k5.p;string buf Ut){buf+=to_string(um[x7?Wc-k:k]+1);buf+=k+1<N?' ':'\n';}fputs(buf.c_str(),stdout)Wu 0;}
