from pathlib import Path
exec(Path('build16.py').read_text().split('\nPath("lab.cpp")')[0])
rep('static inline bool quick(','''// Follow defects across accepted boundary changes.
static int activeQ[8],nactive,odds,roll,duration;static long expiry;
static void pinDefects(const State&s,const Move&m,long tick){
 int best=-1;double low=1;
 auto see=[&](int k){
  if(k<=0||k>=N)return;
  int a=s.p[k-1],b=s.p[k];
  double w=sv(a,b)*s.invQG-.002*rv(a,b)-res[a]-bid[b];
  if(w<low)low=w,best=k;
 };
 see(m.a);see(m.c+1);
 if(m.type==0)see(m.c+1-m.b+m.a);
 else if(m.type==1){see(m.a+1);see(m.c);}
 else {see(m.c+1-m.j+m.a);see(m.c+1-m.b+m.a);}
 if(best<0)return;
 int x=s.p[best-1],y=s.p[best];
 nactive=0;
 if(!orientation[x])activeQ[nactive++]=x;
 if(orientation[y])activeQ[nactive++]=y;
 if(roll&&best>1&&orientation[x])activeQ[nactive++]=s.p[best-2];
 if(roll&&best+1<N&&!orientation[y])activeQ[nactive++]=s.p[best+1];
 expiry=tick+duration;
}
static inline bool quick(''')
rep(' if((r&3)==0&&BADN)u=', ''' if(int(r>>60)<odds&&nactive)u=activeQ[((r>>8&255)*nactive)>>8];
 else if((r&3)==0&&BADN)u=''')
rep(' share=atoi', ''' odds=atoi(envs("ODDS","5"));roll=atoi(envs("ROLL","1"));duration=atoi(envs("DUR","96"));nactive=0;
 const double heatK=atof(envs("HK","1"));
 share=atoi''')
rep('double target=(shortlist?','double target=heatK*(shortlist?')
rep('  Move m;\n  if(shortlist&&int', '  Move m;\n  if(iters>=expiry)nactive=0;\n  if(shortlist&&int')
rep('  accepted++;','  if(shortlist)pinDefects(s,m,iters);\n  accepted++;')
Path("lab.cpp").write_text(s)
