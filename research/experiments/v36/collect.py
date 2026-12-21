add('static void polish',inc('forecast'))
rep('int main(){','int main(int argc,char**argv){')
add(' vector<pair<string,vector<int>>>seeds;', ''' if(argc>1){
  FILE*f=fopen(argv[1],"r");if(!f)return 2;
  vector<int>q(N);for(int&x:q){if(fscanf(f,"%d",&x)!=1)return 3;--x;}fclose(f);if(!validOrder(q))return 4;
  State target;target.init(q);
  f=fopen(argv[2],"r");if(!f)return 5;
  FILE*outp=fopen(argv[3],"wb");int limit=atoi(envs("NEG","32"));
  int z=0;double t;
  static Guide stats;
  int scores[7][2][5]={};
  while(fscanf(f," SLICE %d %lf",&z,&t)==2){
   for(int&x:q){if(fscanf(f,"%d",&x)!=1)return 6;--x;}
   State current;current.init(q);
   edgePrices(current.invQG);stats.prepare(current);
   for(int i=0;i<N;i++)rerank(current,i);
   for(int i=1;i<N;i++){
    int u=target.p[i-1],v=target.p[i];
    if(current.pos[u]+1==current.pos[v])continue;
    for(int flip=0;flip<2;flip++){
     int n=0,want=flip?u:v;int row[505];int rk=1,pk=1,ck=1;
     for(int a=0;a<N;a++){
      int x=flip?a:u,y=flip?v:a;
      if(weight[x][y]<-10||current.pos[x]+1==current.pos[y]||a==want)continue;
      rk+=stats.raw[x][y]>stats.raw[u][v];
      pk+=flip?(weight[x][y]-alpha*res[x]>weight[u][v]-alpha*res[u]):(weight[x][y]-alpha*bid[y]>weight[u][v]-alpha*bid[v]);
      row[n++]=a;
     }
     ck=pk;
     if(!flip){
      ck=25;for(int k=0;k<PREFN[u];k++)if((PREF[24*u+k]&65535)==v)ck=k+1;
     }
     auto&c=scores[z][flip];c[0]++;c[1]+=pk<=5;c[2]+=rk<=5;c[3]+=ck<=5;c[4]+=pk<=24;
     if(!n)continue;
     int m=min(n,limit);int meta[4]={z,flip,m+1,ck};
     fwrite(meta,4,sizeof(int),outp);
     Vec features=stats.features(current,u,v);
     fwrite(&features,sizeof(Vec),1,outp);
     for(int j=0;j<m;j++){
      int k=rng.range(n-j)+j;swap(row[j],row[k]);
      int a=row[j];features=stats.features(current,flip?a:u,flip?v:a);
      fwrite(&features,sizeof(Vec),1,outp);
     }
    }
   }
  }
  for(int j=0;j<7;j++)for(int f=0;f<2;f++){
   printf("%d %d",j,f);for(int k:scores[j][f])printf(" %d",k);puts("");
  }
  fclose(outp);fclose(f);return 0;
 }''')
