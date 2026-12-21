exec(open('trellis.py').read())
rep('  int eligible[505];int by[M];', '''  static int pipe[65536],covered[65536];
  int prev[M],by[M];
  fill_n(prev,r,1);
  static int serial;
  ll finger[505]={};
  for(int j=0;j<N;j++)finger[j]=O[j];
''')
cut('   int m=0;\n   for(int j=0;j<r;j++){','   int q=0;', '''   ++serial;
   for(int j=0;j<r;j++){
    int v=p[j][k];bits[j]^=key[v];
    by[j]=y->add(bits[j]);
   }
''')
cut('   for(int h=1;h<=x->count;h++){','     double val=-1e30;', '''   cells+=x->count;
   for(int j=r-1;j>=0;--j){
     int h=prev[j],t=by[j];prev[j]=t;
     Set&from=x->cells[h];if(from.head<0)continue;
     int z=p[j][k];if(lo[z]>k||hi[z]<k)continue;
     unsigned id=(h<<10)+z;
     unsigned a=(id*2654435769u)>>16;
     if(covered[a]==serial&&pipe[a]==int(id))continue;
     covered[a]=serial;pipe[a]=id;
     ++steps;
''')
rep('    }\n   }\n   if(!q)break;', '   }\n   if(!q)break;')
rep('ll finger[505]={};\n  for(int j=0;j<N;j++)finger[j]=O[j];','')
