add('static double initialExtraPrice',inc('learnfeat'))
rep('int main(){','int main(int argc,char**argv){')
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;')]+r'''
 if(N<180)return 0;
 FILE*f=fopen(argv[1],"rb");
 if(!f)return 2;
 static short samples[2048][505];
 int n;
 if(fread(&n,4,1,f)!=1||fread(samples,sizeof(samples[0]),n+1,f)!=(size_t)n+1)return 3;
 fclose(f);
 static int count[505][505],order[505][505],out[505][505],in[505][505];int m=0;
 for(int a=2;a<argc;a++){
  f=fopen(argv[a],"r");if(!f)return 4;
  vector<int>y(N);for(int&i:y){if(fscanf(f,"%d",&i)!=1)return 5;--i;}
  fclose(f);if(!validOrder(y))return 6;
  for(int i=0;i+1<N;i++)count[y[i]][y[i+1]]++;
  m++;
 }
 if(!m)return 7;
 for(int i=0;i<N;i++)for(int j=0;j<(int)preferred[i].size();j++)order[i][preferred[i][j]]=j+1;
 for(double f:{.15,.55,.86}){
  int it=n*f;
  vector<int>p(samples[it],samples[it]+N);State s;s.init(p);
  grange(s);
  fill_n(trust,N,0);
  for(int a=0;a<N;a++){
   int b=s.at(s.pos[a]+1);
   if(b<0)continue;
   for(int j=1;j<=16;j++){
    auto h=samples[max(0,it-2*j)];
    auto r=find(h,h+N,a);
    if(r+1<h+N)trust[a]+=*(r+1)==b;
   }
  }
  rent=.05;prior=.06;
  for(int a=0;a<N;a++)rerank(s,a);
  edgePrices(s.invQG);
  for(int u=0;u<N;u++)for(int j=0;j<2;j++){
   pair<double,int> ids[505];int nn=0;
   for(int v=0;v<N;v++){
    int a=j?v:u,b=j?u:v;
    if(weight[a][b]<-1)continue;
    ids[nn++]={weight[a][b]-alpha*(j?res[a]:bid[b]),v};
   }
   sort(ids,ids+nn,greater<pair<double,int>>());
   for(int k=0;k<nn;k++)(j?in[ids[k].second][u]:out[u][ids[k].second])=k+1;
  }
  int truth[505];fill_n(truth,N,-1);for(int i=0;i+1<N;i++)truth[samples[n][i]]=samples[n][i+1];
  for(int u=0;u<N;u++){
   int l=0;
   int v0=s.at(s.pos[u]+1);
   int show[505]={};
   for(int j=0;j<PREFN[u];j++)show[PREF[24*u+j]&65535]=j+1;
   struct Row{Hint h;float wt,same,base,orig,rank,inc;};Row rows[505];
   for(int v=0;v<N;v++)if(v!=v0&&out[u][v]&&(out[u][v]<=38||in[u][v]<=18||count[u][v]||v==truth[u])){
    int b=s.at(s.pos[v]-1);
    rows[l++]={attributes(s,u,v,b<0?0:trust[b],out[u][v],in[u][v]),float(count[u][v])/m,float(v==truth[u]),float(show[v]?show[v]:500),float(order[u][v]?order[u][v]:500),float(out[u][v]),float(in[u][v])};
   }
   if(l){
    int info=l+1000*int(f*100);
    fwrite(&info,4,1,stdout);fwrite(rows,sizeof(Row),l,stdout);
   }
  }
 }
 return 0;
}
'''
