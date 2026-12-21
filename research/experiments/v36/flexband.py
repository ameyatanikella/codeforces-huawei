exec(open('dual.py').read())
add(' int generation=0,tab[H]', ''' double gauss=atof(envs("AMP",".18")),prob=atof(envs("PROB",".25")),premium=atof(envs("PREMIUM","0")),
           imitate=atof(envs("IMITATE","0"));
 int method=atoi(envs("METHOD","1")),locked=atoi(envs("LOCK","0")),lace=atoi(envs("LACE","0"));
 double offset[M][M];
 int forbid[M],force[M];''')
add('  for(int a=0;a<=m;a++){\n   int u=job[a].last', '''  for(int a=0;a<=m;a++){
   force[a]=-1;forbid[a]=0;
  }
  double noise0=gauss*unit*(.2+1.4*rng.uni());''')
add('   for(int j=0;j<=m;j++){\n    double delta=value', '''   double moved=rng.uni()<prob?noise0:0;
   int fall=0;double best=-1e9;''')
add('    if(j==m||j==i||j==k)continue;', '''    double fee0=0;
    if(j!=k&&j<m&&j!=i){
     if(method==1)fee0=moved;
     else if(method==2)fee0=noise0*(shock[rng.next()&65535]-.57721);
     else if(method==3)fee0=moved*(.5+shock[rng.next()&65535]);
     if(lace){
      int u=d.last,v=job[j].from;
      if(rev)swap(u,v);
      if(u<N)for(int f=0;f<recent.count;f++)if(recent.next[u][f]==v)fee0+=imitate*unit/recent.count;
     }
     fee0+=premium*unit;
     if(locked&&delta>-.55*unit&&d.early+d.len<=job[j].late&&d.late+d.len>=job[j].early){
      double rank=delta+noise0*shock[rng.next()&65535];
      if(rank>best)best=rank,fall=j;
     }
    }
    offset[i][j]=fee0;''')
rep('   for(int j=0;j<nn;j++)d.pref.mark(ind[j]);', '''   for(int j=0;j<nn;j++)d.pref.mark(ind[j]);
   if(locked&&i<m&&moved&&best>-1&&force[i]<0&&!forbid[fall]){
    force[i]=fall;forbid[fall]=i+1;d.pref.mark(fall);
   }''')
rep('    if(expires==at)choices={},choices.mark(w);','''    if(expires==at)choices={},choices.mark(w);
    if(force[v]>=0)choices={},choices.mark(force[v]);''')
rep('     if(z.early>at||z.late<at||','     if((forbid[i]&&forbid[i]!=v+1)||!a.has(i)||z.early>at||z.late<at||')
rep('double q=c.f-ev*c.groups+eta*shock[rng.next()&65535];','double q=c.f-ev*c.groups+eta*shock[rng.next()&65535]+t.rank+offset[t.last][i];')
rep('    t.value=c.raw;','    t.rank+=offset[t.last][i];t.value=c.raw;')
rep('    if(gamma){\n     int u=t.last;int prev=i?i-1:m,head=u==m?0:u+1;\n     if(head!=i){','    if(false){\n     int u=t.last;int prev=i?i-1:m,head=u==m?0:u+1;\n     if(head!=i){')
