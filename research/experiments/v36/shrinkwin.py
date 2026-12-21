rep(' ,LOK[505],HIK[505],D[505],weight[505],multiplier[505];',' ,D[505],multiplier[505];\n alignas(32) int16_t LOK[528],HIK[528],weight[528];')
rep('  LOK[k]=lo[v];\n  HIK[k]=hi[v];','  LOK[k]=lo[v]-k;\n  HIK[k]=k-hi[v];')
cut('   const int j1=min(to,j0+15);','   if(mx>8)return false;', '''   int mx=0,sum=0;
   if(j0+15<=to){
    for(int j=j0;j<j0+16;j++){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh));mx=max(mx,w);sum+=w*weight[j];
    }
   }else{
    for(int j=j0;j<=to;j++){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh));mx=max(mx,w);sum+=w*weight[j];
    }
   }
''')
