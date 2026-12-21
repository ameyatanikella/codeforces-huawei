exec(open('hist.py').read())
rep('envs("ALPHA",".24")','envs("ALPHA","0")')
add(' int generation=0,tab[H]', ''' struct Half{double value;unsigned h;Back path;short next;};
 Half partial[M][W];short first[M][2048];
 int done=0;
 ll matches=0,edits=0,strict=0;
 double gamma=atof(envs("SHARE","0")),orphan=atof(envs("ORPHAN","0"));
 ll rebate(Mask a,int m){
  ll op=0,pv=0,sum=0;int prev=0;
  while(a){
   int i=a.first();
   int j=i+1;
   while(j<m&&a.has(j))++j;
   sum+=pv*(po[i]-po[prev])-op*(pp[i]-pp[prev]);
   op+=po[j]-po[i];pv+=pp[j]-pp[i];prev=j;
   if(j<64)a.a&=~0ull<<j;else a.a=0,a.b&=~0ull<<(j-64);
  }
  return sum+pv*(po[m]-po[prev])-op*(pp[m]-pp[prev]);
 }''')
rep('  int m=units;', '''  int m=units;unsigned full=0;
  for(int i=0;i<m;i++)full^=key[i];
  if(!rev)done=0;
  int mate=-1;''')
rep('      if(cost>high)high=cost,best=k,owner=j,id0=i;', '      if(cost>high)high=cost,best=k,owner=j,id0=i,mate=-1;')
rep('unsigned h=t.hash^key[i];','unsigned h=t.hash^key[rev?m-1-i:i];')
rep('   n=0;\n   for(int a=0;a<num&&n<width;a++){','''   n=0;
   if(!rev)fill_n(first[k],2048,-1);
   for(int a=0;a<num&&n<width;a++){''')
rep('    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;', '''    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;
    if(!rev){
     int f=t.hash&2047;
     partial[k][j]={t.value,t.hash,route[k][j],first[k][f]};
     first[k][f]=j;done=k+1;
    }else if(k<m-1&&m-k-1<=done){
     unsigned h=full^t.hash;
     int a=m-k-2;
     bool eval=false;
     bool seam=t.rem.a==suffix.a&&t.rem.b==suffix.b;
     double refund=0;
     for(int z=first[a][h&2047];z>=0;z=partial[a][z].next){
      auto &q=partial[a][z];if(q.h!=h)continue;
      if(!eval){if(!seam)refund=rebate(t.rem,m)*inv;eval=true;}
      double test=q.value+t.value+value[i][m-1-q.path.job]+refund;
      ++matches;if(!seam)++strict;
      if(test>high)high=test,best=k,owner=c.src,id0=i,mate=z;
     }
    }''')
rep('   if(!validOrder(p))abort();', '''   if(mate>=0){
    int h=mate;
    for(int k=m-best-2;k>=0;k--){auto a=partial[k][h].path;h=a.father;p[l+k]=s.p[l+a.job];}
    if(!validOrder(p))return;
    ++edits;
   }
   if(!validOrder(p))abort();''')
rep('   scan(s,rng,l,l+a,dr==2?rng.range(2):dr,stop);', '''   ll old=won;
   scan(s,rng,l,l+a,false,stop);
   if(won==old&&elapsed()<stop)scan(s,rng,l,l+a,true,stop);''')
rep('w.calls,w.visits,w.checked,w.joined,w.won','w.calls,w.matches,w.strict,w.edits,w.won')
