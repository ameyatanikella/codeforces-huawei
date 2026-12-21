# Complete enumeration of the one-job differences between adjacent layers.
def projected_index(memory=(7168,24576,16384),diagnostic=False):
 m,cap,table=memory
 assert table&(table-1)==0 and cap<32768 and m<table*3//4
 rep('M=2048,H=8192,K=6400;',f'M={m},H={table},K={cap},J=4096;')
 rep('>>(64-13);',f'>>(64-{table.bit_length()-1});')
 rep('struct Set{U64 key;int head;ll tokens;};','struct Set{U64 key;int head;ll tokens;U64 sig;};')
 rep('  int row[H]={};', '''  int row[H]={};
  int16_t first[4][J],next[4][M+1];''')
 rep('  void init(){count=0;memset(row,0,sizeof(row));}', '  void init(){count=0;memset(row,0,sizeof(row));memset(first,0,sizeof first);}')
 rep('int add(U64 x){','int add(U64 x,U64 sig=0){')
 rep('if(!i){i=++count;cells[i]={x,-1,0};}', '''if(!i){
    i=++count;cells[i]={x,-1,0,sig};
    for(int b=0;b<4;b++){
     auto &w=first[b][(sig>>(b*12))&(J-1)];
     next[b][i]=w;w=i;
    }
   }''')
 rep('U64 key[505],bits[M];','U64 key[512],bits[M],tag[505],trace[M];')
 rep('Trellis(){RNG r(93979);for(U64&x:key)x=r.next();}', '''Trellis(){RNG r(93979);
  for(int z=0;z<512;z++){
   key[z]=(r.next()&~511ull)|z;
   if(z<505)tag[z]=r.next()&~(U64(J-1)<<((z&3)*12));
  }
 }''')
 rep('  fill_n(a,N,N);fill_n(b,N,0);fill_n(bits,r,0);','  fill_n(bits,r,0);fill_n(trace,r,0);')
 cut('  for(int j=0;j<r;j++)for(int k=0;k<N;k++){','  Map*x=tables,')
 rep('  int eligible[505];int by[M];','  int by[M];')
 rep('   int m=0;\n   for(int j=0;j<r;j++){','   for(int j=0;j<r;j++){')
 rep('    by[j]=y->add(bits[j]);','    trace[j]^=tag[v];by[j]=y->add(bits[j],trace[j]);')
 rep('   for(int j=0;j<N;j++)if(lo[j]<=k&&k<=hi[j]&&a[j]<=k&&k<=b[j])eligible[m++]=j;','')
 extra=''
 test=''
 if diagnostic:
  extra='''    int check0[505]={};
    if((cells&63)==1){
     for(int z=0;z<N;z++)if(lo[z]<=k&&k<=hi[z])check0[z]=y->row[y->slot(from.key^key[z])];
    }
'''
  test='''     if((cells&63)==1){
      if(check0[z]!=t)abort();
      check0[z]=0;
     }
'''
  rep('   if(!q)break;', '''   if(!q)abort();''')
  rep('     ++q;links++;\n    }','''     ++q;links++;
    }
    if((cells&63)==1)for(int z=0;z<N;z++)if(check0[z])abort();''')
 cut('    for(int j=0;j<m;j++){\n     ++steps;','     double val=-1e30;', extra+'''    for(int b=0;b<4;b++)for(int t=y->first[b][(from.sig>>(12*b))&(J-1)];t;t=y->next[b][t]){
     ++steps;
     U64 diff=from.key^y->cells[t].key;int z=diff&511;
     if((z&3)!=b||z>=N||diff!=key[z]||lo[z]>k||hi[z]<k)continue;
'''+test)
 rep(' int a[505],b[505],n=0,miss=0;', ' int n=0,miss=0;')
