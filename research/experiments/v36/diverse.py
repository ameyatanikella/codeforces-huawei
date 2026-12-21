# Reuse the history reader in views.py. Drop the queue projections outside of ranking.
exec(open('views.py').read())
cut('// Project older priority orders',' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc('diverse'))
rep('  int m=units;Heads*vx=queue0,*vy=queue1;reset(vx[0],m,rng,rev,l,r);','''  int m=units;
  if(slots||structural)for(int j=0;j<m;j++){
   int b=job[j].from;
   for(int i=0;i<=m;i++){
    int a=job[i].last;known[i][j]=structural*(rev?net.rate[b][a]:net.rate[a][b]);
   }
   if(slots)for(int i=0;i<r-l;i++)placement[i][j]=slots*net.likely[rev?r-1-i:l+i][b];
  }
  int *line0=tags0,*line1=tags1;
  line0[0]=0;
''')
cut('    Mask group=vx[j].offered;','    int base=heads.first();','    Mask choices=(heads|job[v].pref)&a;\n')
rep('     fit+=direct*int(group.has(i))+structural*known[v][i]+slots*placement[at][i];','''     fit+=known[v][i]+placement[at][i];
     int root=line0[j];
     if(!root&&i!=k)root=1+(k*m+i);
     else if(tail.a==suffix.a&&tail.b==suffix.b)root=0;
     int code=kind0==1?root:kind0==2?i:kind0==3?(g?tail.first():m):kind0==4?(h>>8):kind0==5?i*m+v:kind0==6?(g?tail.first():m)*m+i:j;
     unsigned at0=(code*2635727577u)>>18;
     if(stamp[at0]==generation)fit-=weight0*bonus[min(511,counter[at0])];
''')
rep('     }else tab[b]=generation,loc[b]=e=num++;','''     }else {
      tab[b]=generation,loc[b]=e=num++;
      if(stamp[at0]!=generation)stamp[at0]=generation,counter[at0]=0;
      counter[at0]++;
     }
     tag0[e]=root;''')
rep('    advance(vy[j],vx[c.src],t.rem,i,m);','    line1[j]=tag0[a];')
rep('swap(x,y);swap(vx,vy);','swap(x,y);swap(line0,line1);')
rep('  for(int i=0;i<4096;i++)noise0[i]=eta*shock[rng.next()&65535];','''  for(int i=0;i<4096;i++)noise0[i]=eta*shock[rng.next()&65535];
  for(int i=0;i<512;i++)bonus[i]=log1p(i*growth);''')
