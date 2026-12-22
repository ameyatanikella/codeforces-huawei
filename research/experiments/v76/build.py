from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
def edit(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
edit('static bool chainStep(','''static int forks,level;
static long long calls,won;
static bool chainStep(''')
edit(' int old=w.before(m);\n oldKey',' ++calls;\n int old=w.before(m);\n oldKey')
edit('  Move more;int arg1','''  bool fork=forks&&depth>0&&prevDepth-depth<level;
  Move alt;double runner=-extension,credit=0;
  Move more;int arg1''')
edit('if(gain<=best)continue;\n    int x=s.p[L]', 'if(gain<=(fork?runner:best))continue;\n    int x=s.p[L]')
edit('if(gain<=best||!precedenceBlock(s,h))continue;', '''if(gain<=(fork?runner:best)||!precedenceBlock(s,h))continue;
    if(fork){
     if(gain<=best){
      if(h.a!=more.a||h.b!=more.b||h.c!=more.c)runner=gain,alt=h,credit=val;
      continue;
     }
     runner=best;alt=more;credit=remain;
    }''')
edit('best-ceiling);','(fork?runner:best)-ceiling);')
edit('   dead[arg1][arg2]=tick;', '''   dead[arg1][arg2]=tick;
   if(alt.b&&forks>0){
    --forks;
    if(chainStep(s,w,alt,credit,price,pressure,depth-1))return true;
   }''')
edit(' double nextMerge=.625;', ''' int tries=getenv("BR")?atoi(getenv("BR")):1;
 level=getenv("LV")?atoi(getenv("LV")):2;
 double nextMerge=.625;''')
edit('     if(chainStep(s,win,m','     forks=tries;\n     if(chainStep(s,win,m')
edit('      ++accepted;if(!win.total)offerBest(s);','      ++won;++accepted;if(!win.total)offerBest(s);')
edit(' BADN=0;\n}', ''' if(getenv("TRACE76"))fprintf(stderr,"%ld %lld %lld\\n",iters,calls,won);
 BADN=0;
}''')
Path('research/sources/former_names/solver_v76.cpp').write_text(s)
