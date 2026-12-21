exec(open('b7.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static int layers;', '''static int fanout,chunk,full,anti;
static double rel;
static ll costHash[32];''')
rep('static long kk[10];','static long kk[32];')
pre(' nextK=atoi(envs("NK","48"));stepK=atoi(envs("SK","4"));',''' fanout=atoi(envs("F","3"));chunk=atoi(envs("C","3"));full=atoi(envs("L","4"));anti=atoi(envs("LOOP","1"));rel=atof(envs("REL",".0"));''')
rep(' int old=w.before(m);\n auto no=', ''' int old=w.before(m);
 if(anti)costHash[depth]=s.cost+137LL*s.Ei+119911LL*s.Gi;
 auto no=''')
rep('  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);','''  bool deep=depth<layers;
  int cnt=deep?fanout:stepK;
  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],cnt);''')
rep('  int n=min(invK,nr[v]);','  int n=min(deep?fanout:invK,nr[v]);')
rep('  for(int t=0;t<nextK&&span;++t){','''  int nt=deep?chunk*span*2:nextK;
  for(int t=0;t<nt&&span;++t){''')
rep('   best=gain;more=h;remain=val;', '''   if(anti){
    ll f=s.cost+h.dC+137LL*(s.Ei+h.dEi)+119911LL*(s.Gi+h.dGi);
    int ix=depth;while(ix<=layers&&costHash[ix]!=f)ix++;
    if(ix<=layers)continue;
   }
   best=gain;more=h;remain=val;''')
rep('  extension=recovery/invT;', '  extension=recovery/invT+rel*scale;')
rep('fraction>=origin?layers:0', 'fraction>=origin?layers:0')
s=s.replace('DP","2','DP","6').replace('START",".45','START",".45').replace('BOUND","2.8','BOUND","2.6').replace('SK","4','SK","3').replace('NK","48','NK","36')
put("lab.cpp")
