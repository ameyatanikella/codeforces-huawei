from pathlib import Path
exec(Path('build10.py').read_text().split("\nPath('lab.cpp')")[0])
insert('static void updateCoalitions(','''static int trust[505],preceding[505],active[505],na;
static int rare,activeP;
static double conf,prior;''')
rep('  tmp[i]=ev[i];','''  int freq=0;
  for(int j=0;j<recent.count;j++)freq+=recent.next[a][j]==b;
  trust[a]=freq;preceding[b]=a;
  ev[i]+=conf*(.001+40*s.invQG)*freq/16.;
  tmp[i]=ev[i];''')
rep(' int qidx=((N-1)*58)/100;', ''' preceding[s.p[0]]=-1;na=0;trust[s.p.back()]=0;
 for(int j=0;j<N;j++)if(trust[j]<rare)active[na++]=j;
 int qidx=((N-1)*58)/100;''')
rep('  if(v==preferred[u].front())value+=.35*scale;','''  if(p>=0)value-=prior*scale*(trust[p]/16.0);
  if(v==preferred[u].front())value+=.35*scale;''')
rep(' if((r&3)==0&&BADN)u=', ' if(int(r>>56&15)<activeP&&na)u=active[((r>>16&65535)*na)>>16];\n else if((r&3)==0&&BADN)u=')
rep(' if(!(a&3)&&BADN)u=', ' if(int(a>>56&15)<activeP&&na)u=active[((a>>16&65535)*na)>>16];\n else if(!(a&3)&&BADN)u=')
insert(' const bool adapt=', ''' rare=atoi(envs("RARE","12"));activeP=atoi(envs("ACT","5"));
 conf=atof(envs("CONF","1.5"));prior=atof(envs("PR",".09"));''')
s=s.replace('envs("CUT",".91")','envs("CUT",".932")').replace('envs("SPAN","22")','envs("SPAN","24")').replace('envs("CAP","3")','envs("CAP","2")').replace('envs("FACTOR","1")','envs("FACTOR","1.25")').replace('envs("EXTRA",".68")','envs("EXTRA",".58")')
Path('lab.cpp').write_text(s)
