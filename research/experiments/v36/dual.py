exec(open("rapid.py").read())
add(' int generation=0,tab[H]', ''' double pairing[M][M],regret[M]={};
 int rounds=atoi(envs("ROUNDS","3"));
 double potDist=atof(envs("PD",".14")),potWindow=atof(envs("PW",".18")),
 potCost=atof(envs("PC",".3")),eta0=atof(envs("ETA",".32")),gamma=atof(envs("GAMMA","0"));''')
add('  for(int i=0;i<=m;i++){\n   Job&d=job[i];',inc('balances'))
add('    c.f=q;', '''    if(gamma){
     int u=t.last;int prev=i?i-1:m,head=u==m?0:u+1;
     double d=t.rank;
     if(head!=i){
      d+=regret[u]*(head<m&&t.rem.has(head)?1:-1);
      d+=regret[prev]*(prev<m&&t.rem.has(prev)?1:-1);
     }
     q+=gamma*d;
    }''')
add('    t.value=c.raw;', '''    if(gamma){
     int u=t.last;int prev=i?i-1:m,head=u==m?0:u+1;
     if(head!=i){
      t.rank+=regret[u]*(head<m&&t.rem.has(head)?1:-1);
      t.rank+=regret[prev]*(prev<m&&t.rem.has(prev)?1:-1);
     }
    }''')
