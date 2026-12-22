"""Archive the separate account entry, as displayed by Codeforces, using 65 as base."""
from common import *
from spoonlink import fp
extras="""#define W0 copy_n
#define W1 fill_n
#define W2 clamp
#define W3 swap
#define W5 memcpy
#define W6 memmove
#define W7 nth_element
#define W9 resize
#define V0 end()
#define V1 short
#define V2 s.at
#define V3 s.qp
#define V4 s.qs
#define V5 qu.qm()
#define V6 r.qm()
#define V7 qc::qv
#define V8 131071
#define V9 65535
#define Q2 0.002
#define Q4 1e-12
#define Q6 assign
#define Q9 data()
#define J3 m.xm
#define J4 m.dC
#define J5 m.ux
#define J6 m.uy
#define J7 lo[u]
#define J8 hi[u]
#define J9 lo[v]
#define K0 hi[v]
#define K3 qi.qk
#define K4 qi.qm
#define K5 qu.cd()
#define K9 qn(s)
#define M0 __builtin_ctz
#define M7 first
#define B1 R[i]
#define B2 O[v]
#define B4 hf[v]
#define B5 jv[v]
#define N0 qa[u][v]
#define N6 .000002
#define N7 1ULL<<
#define N9 >>19)
"""
edits=[[6851,6851," "],[7013,7013," "],[7218,7219,""],[9325,9325," "],[9401,9401," "],[10367,10368,""],[13522,13523,""],[15841,15841," "],[16086,16086," "],[16662,16663,""],[16814,16814," "],[19779,19780,""],[21841,21841," "],[22125,22128," X y"],[22739,22745," N9-I(h "],[22883,22884,""],[23440,23440," "],[24033,24033," "],[24243,24243," "],[24801,24810," N9-I(vq N9 "],[26003,26004,""],[28880,28880," "],[29093,29094,""],[30664,30664," "],[31901,31908," N9-I(r8 "],[32287,32288,""],[32508,32508," "],[34233,34233," "],[35492,35493,""],[36434,36441," N9-I(vq "],[36688,36688," "],[36712,36721," N9-I(ka N9 "],[37384,37384," "],[38486,38486," "],[38608,38609,""],[39118,39118," "],[39624,39631," N9-I(B0 "],[40529,40529," "],[40550,40550," "],[40944,40944," "],[41715,41716,""],[42051,42051," "],[42805,42805," "],[42918,42918,"Zu Shuttle{I p L,at L,m,bz L={},b3=0;ll AA L={},he L={};Zu jv_b{I v[9],n=0;ll o=0,h=0,c=0;Zz ky(I u){v[n++]=u;c+=o*jv[u];o+=hf[u];h+=jv[u];}}x;Zu ew{I g=0,e=0;ll mq=0;S ny=0;}t;I r4(I a)J{Y a<0||a>=m?N:p[a];}Zz xg(){Z8<m;++i){I u=p[i];at[u]=i;AA[i+1]=AA[i]+hf[u];he[i+1]=he[i]+jv[u];}Z8<x.n;++i)at[x.v[i]]=-1;}ew j4_s(I a,I b,J jv_b&y)J{I u=r4(a-1),v=r4(b);H b4=[&](J jv_b&r){Y r.n?qa[u][r.v[0]]+qa[r.v[r.n-1]][v]:N0;};H z5=[&](J jv_b&r){H&z=kg.kf;Y r.n?z[u][r.v[0]]+z[r.v[r.n-1]][v]:z[u][v];};Zn l=b4(x),r=b4(y);Y{t.g+I(l&Yx-I(r&Yx,t.e+I(l N9-I(r N9,t.mq+x.c-y.c+(x.h-y.h)*AA[a]+(x.o-y.o)*(he[m]-he[b]),t.ny+(kg.zq?z5(x)-z5(y):0.)};}Zz yo(I a,I b,J jv_b&y,J ew&v){W6(p+a+x.n,p+b,(m-b)*Yv);Z8<x.n;++i)bz[p[a+i]=x.v[i]]=b3;m+=x.n-y.n;x=y;t=v;xg();}W d4(Zx,qc&w,RNG&r,S zt,S qg,S qb){++b3;I root=xx&&Xf(2)?O[u1[Xf(xx)]]:Xf(N);I lim=4;m=N;x=jv_b{};t={0,0,V4,0.};W0(R.Q9,N,p);W0(G.Q9,N+1,AA);W0(Yl.Q9,N+1,he);I je=0;ew jk;jv_b Vf;S xn_s=-1e12;Yo<4;++j){I xm=1+Xf(lim),a=W2(root+1-xm+Xf(xm),0,N-xm);jv_b y;Z8<xm;++i)y.ky(p[a+i]);ew v=j4_s(a,a+xm,y);S qu=.001*V3*v.g-(N6*v.e+v.ny)+uc[p[a+xm-1]]+vp[p[a]]+.3*r.cd()/zt;if(qu>xn_s)xn_s=qu,Vf=y,jk=v,je=a;}yo(je,je+Vf.n,Vf,jk);S z9=pl[V6&4095]/zt;U q8=0;q8<16;++q8){I u2=0,xn_m=m,f=x.v[0],l=x.v[x.n-1];Z8<x.n;++i){I u=x.v[i];U a:zz[u])u2=K u2,at[a]+1);U b:x3[u])if(at[b]>=0)xn_m=Q xn_m,at[b]);}if(u2>xn_m+lim)A I qg_p=-1,yp=-1,gq=0;S qu=-1e12,d7=0;ew v1,U0;jv_b uk;I cu=5;H zw=[&](I g8,I Wr){jv_b y;U n=0;n<=lim;++n){I a=g8-Wr*n,b=a+n;if(a<0||b>m)Yy if(n){I u=p[Wr?a:b-1];if(bz[u]==b3)Yy if(Wr){y=jv_b{};U q=a;q<b;++q)y.ky(p[q]);}Yh y.ky(u);}if(a>xn_m||b<u2||(!q8&&!n))Zg ew v=j4_s(a,b,y);S bq=.001*V3*v.g-(N6*v.e+v.ny)+z9;if(!n){if(v.mq>B)Zg S ji=tj(s.hc,V3,.001*v.g)-(N6*v.e+v.ny)+z9-(v.mq-V4)*q4*qg;if(ji+w.zg*qb<=d7||ue.at-ue.eu[ue.jc(v.mq,s.Gi+v.g,s.Ei+v.e)]<=32)Zg I d=0;if(!w.xg){Z8<N;++i){I u=i<a?p[i]:i<a+x.n?x.v[i-a]:p[i-x.n];I h=w.qv(u,i);if(h>8){d=w.q6;Yy}d+=w.z9[u]*h;}}ji-=qb*(d-w.zg);if(d!=w.q6&&ji>d7)d7=ji,yp=a,U0=v,gq=d;Zg}S d=0;if(!w.xg)Z8<x.n;++i){I u=x.v[i],r5=a+i;d+=w.z9[u]*K{0,J7-r5-n,r5-J8});}ll mq=t.mq+x.c+AA[a]*x.h+(he[m]-he[b])*x.o+Q x.o*y.h,y.o*x.h);S z2=bq+uc[y.v[n-1]]+vp[y.v[0]]-qg*q4*(mq-V4)-qb*d;if(z2<-.54*xr)Zg z2+=.26*r.cd()/zt;if(z2>qu)qg_p=a,uk=y,qu=z2,v1=v;}};zw(je,0);if(u2<=xn_m)zw(u2,0),zw(xn_m,1);Z8<Q cu,jg[l]);++i){I a=at[uz[l*24+i]&V9];if(a>=0)zw(a,1);}Z8<Q cu,nr[f]);++i){I b=at[w5[f][i]];if(b>=0)zw(b+1,0);}if(yp>=0){yo(yp,yp,jv_b{},U0);W0(p,N,R.Q9);s.Gi+=U0.g;s.Ei+=U0.e;V4=U0.mq;s.pc();s.x8(0,N-1);qw h;h.a=0;h.c=N-1;w.kc(s,h,gq-w.zg);ue.jk(s);if(!w.zg)K9;Yf}if(qg_p<0)A je=qg_p+x.n;yo(qg_p,qg_p+uk.n,uk,v1);}A}I r6(Zx,qc&w,RNG&r,S q5,S zt,S qg,S qb){if(q5<.065||q5>.958)Y 0;Y d4(s,w,r,zt,qg,qb);}}sh_op;"],[44442,44442,";RNG grow(qu.s^0xc0371793ULL)"],[44889,44890,""],[44992,44992,"!(zh&2047)){zu+=sh_op.r6(s,ji,grow,q5,zt,qg,qb)Y6 vt&&"],[47150,47150," "],[48126,48127,""],[48620,48620," "],[49247,49247," "],[50168,50168," "],[51291,51292,""],[51779,51779," "],[54521,54522,""],[55135,55135," "],[57377,57377," "],[57689,57690,""],[60863,60864,""]]
def submitted():
 z=(root/'versions/compact/pathlk65.cpp').read_text().strip()
 s=z[3258:]
 for line in extras.splitlines():
  _,a,r=line.split()
  s=re.sub((r'\b'if re.match(r'\w',r)else '')+re.escape(r)+(r'\b'if re.search(r'\w$',r)else ''),a,s)
 s=z[:3258]+extras+s
 for a,b,c in edits[::-1]:s=s[:a]+c+s[b:]
 print(fp(s));assert fp(s)==(65192,2324175931,3867079353)
 return s+'\n'
if __name__=='__main__':
 z=submitted()
 for loc in [root/'versions/compact',g]:
  dst=loc/'donor100251.cpp'
  if dst.exists():assert dst.read_text()==z
  else:dst.write_text(z)
