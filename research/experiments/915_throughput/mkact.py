s=open('g_hyb3s.cpp').read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a[:80]);s=s.replace(a,b)
r('static inline bool quick(const State&s,RNG&rng,Move&m){','static int LU=0;static long chg[505],itNow=0;static int nx0[505];static long pk[10][16],ac[10][16],rs_[10][16],cs[10][16];static int PH=0;static inline int ageOf(int u){long a=(itNow-chg[u])/N;int b=0;while(a>0&&b<15)a>>=1,b++;return b;}\nstatic inline bool quick(const State&s,RNG&rng,Move&m){')
r(' int id=0,x=s.pos[u],e=tableQ[u][(r>>35)&31];',' LU=u;int id=0,x=s.pos[u],e=tableQ[u][(r>>35)&31];')
r(' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;',' LU=u;int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;')
r('  extension=recovery/invT;\n  Move m;','  extension=recovery/invT;itNow=iters;PH=min(9,int(fraction*10));if(accepted!=lastAcc){lastAcc=accepted;if(LU>=0)ac[PH][LA]++;for(int i=0;i<N;i++){int u=s.p[i],v=i+1<N?s.p[i+1]:N;if(nx0[u]!=v){chg[u]=iters;if(v<N)chg[v]=iters;if(nx0[u]<N)chg[nx0[u]]=iters;nx0[u]=v;}}}LU=-1;\n  Move m;')
r('  double d=deltaF(s,m,1,price);\n  if(soft){','  if(LU>=0){LA=ageOf(LU);pk[PH][LA]++;}\n  double d=deltaF(s,m,1,price);\n  if(soft){')
r('     prevDepth=fraction>=origin?layers:0;\n     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','     prevDepth=fraction>=origin?layers:0;if(LU>=0)rs_[PH][LA]++;\n     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){if(LU>=0)cs[PH][LA]++;')
r(' long accepted=0,iters=0;',' long accepted=0,iters=0,lastAcc=0;int LA=0;')
i=s.rindex(' string buf;\n')
s=s[:i]+' for(int p=0;p<10;p++){long P=0,A=0,R=0;for(int b=0;b<16;b++)P+=pk[p][b],A+=ac[p][b],R+=rs_[p][b];fprintf(stderr,"phase .%d picks %ld acc %ld rescue %ld |",p,P,A,R);for(int b=0;b<16;b++)if(pk[p][b])fprintf(stderr," %d:%.1f%%/%.2f%%/r%.0f%%",b?1<<(b-1):0,100.*pk[p][b]/P,100.*ac[p][b]/pk[p][b],100.*rs_[p][b]/pk[p][b]);fprintf(stderr,"\\n");}\n'+s[i:]
open('g_act.cpp','w').write(s)
