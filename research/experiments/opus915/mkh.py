s=open('bk.cpp').read()
def R(a,b,n=1):
    global s
    c=s.count(a);assert c==n,(c,a[:90]);s=s.replace(a,b)
R('struct Guide{\n','''static float pen[505][505];static bool useU=false;static double EV(UP,4),EV(TAU,.002),EV(A1,.55),EV(B1,.2),EV(WM,.5),EV(W1,1000),EV(FR,.3),EV(NOB,0),EV(GSW,3),EV(HB,20);
static void pool(){
 // Links seen in archived routes stay free. Links never visited pay UP nats.
 for(int i=0;i<N;i++)fill_n(pen[i],N,0.f);int z=0;
 for(int t=int(net.n*FR);t<net.n;t++,z++)for(int k=0;k+1<N;k++)pen[net.p[t][k]][net.p[t][k+1]]++;
 for(int k=0;k+1<N;k++)pen[BEST.p[k]][BEST.p[k+1]]=1e9;int c=0;
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){float f=pen[i][j]/max(1,z);c+=f>0;pen[i][j]=UP*(1-min(1.,f/TAU));}
 if(DBG)fprintf(stderr,"links per agent %.2f from %d;",c/double(N),z);
 useU=true;
}
struct Guide{
''')
# move knob block before Guide
i=s.index('static double ev(const char*k,double d)');j=s.index('static bool DBG=getenv("DBG");',i)+len('static bool DBG=getenv("DBG");')
blk=s[i:j];s=s[:i]+s[j:];s=s.replace('static float pen[505][505];',blk+'\nstatic float pen[505][505];',1)
R('for(int j=0;j<N;j++)x[j]=c*float(sv(i,j))+d*float(rv(i,j))-b;','for(int j=0;j<N;j++)x[j]=c*float(sv(i,j))+d*float(rv(i,j))-b-(useU?pen[i][j]:0);')
R('L2[j][i]=L1[i][j]=c*float(sv(i,j))+d*float(rv(i,j))-float(G.beta);','L2[j][i]=L1[i][j]=c*float(sv(i,j))+d*float(rv(i,j))-float(G.beta)-(useU?pen[i][j]:0);')
R('LX\nint main(){','''static void rebuild(State&cur,double stop){
 pool();gd.start(1/(Qsum+BEST.G));bm.init();gd.mu=1;gd.curves(BEST.p.data());gd.setBeta(HB);gd.sweep(GSW,12,8,.6);bm.stop=W1>0?0:stop;bm.resolveEvery=80;
 bm.go(gd,W1>0?W1:30000);
 if(DBG)fprintf(stderr,"had %.4f beam %.4f t %.3f;",100*(Qsum+BEST.G)/U*exp(-BEST.cost*INV_B-.002*BEST.E),bm.best,elapsed());
 if(bm.best>0){cur.init(bm.route);offerBest(cur);}bm.hist.clear();
}
LX
int main(){''')
R('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);\n','''   if(getenv("HOP")&&N>=50){
    anneal(cur,rng,TL*A1,.7);cur=BEST;if(!NOB)rebuild(cur,TL*(A1+B1));cur=BEST;net.n=0;net.next=net.start;WARM=WM;
   }
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
''')
open('hop.cpp','w').write(s)
