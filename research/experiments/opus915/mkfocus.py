from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text()
def R(a,b,n=1):
    global s
    c=s.count(a);assert c==n,(c,a[:90]);s=s.replace(a,b)
R('static int oldP=2,GAP=6,coalP=3;\n','''static int oldP=2,GAP=6,coalP=3;
static short focus[4096];static double FF=ev("FF",.3),FS=ev("FS",2);static int FQ=ev("FQ",0);
// Spend more proposals where the installed link looks improbable.
static void aim(const State&s,double unit){
 double w[505],z=0;for(int u=0;u<N;u++){int v=s.at(s.pos[u]+1);z+=w[u]=FF+(v<0?0:min(1.,-odds[u][v]*FS/unit));}
 double c=0;int j=0;for(int u=0;u<N;u++){c+=w[u];while(j<4096&&(j+.5)*z<=4096*c)focus[j++]=u;}while(j<4096)focus[j++]=N-1;
}
''')
R(' int u=int((uint64_t(uint32_t(r))*N)>>32);\n',' int u=guided&&int(r>>60)<FQ?focus[uint32_t(r)>>20]:int((uint64_t(uint32_t(r))*N)>>32);\n')
R(' int u=int((uint64_t(uint32_t(a))*N)>>32);\n',' int u=guided&&int(a>>60)<FQ?focus[uint32_t(a)>>20]:int((uint64_t(uint32_t(a))*N)>>32);\n')
R('    if((iters&8191)==0)updateCoalitions(s,rng);','    if((iters&2047)==0&&guided&&FQ)aim(s,scal);\n    if((iters&8191)==0)updateCoalitions(s,rng);')
Path(sys.argv[2]).write_text(s)
