from pathlib import Path
d=Path('research/experiments/v68')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
code=(d/'model.inc').read_text()+'''
static double blendM,rankM,inM;
static void predict(){
 descriptors();
 blendM=atof(envs("MIX",".45"));rankM=atof(envs("RANK",".18"));inM=atof(envs("INC",".35"));
 const double w[]={PARAMS};
 for(int u=0;u<N;u++)for(int v=0;v<N;v++)if(weight[u][v]>-1e5){
  Vec a=features(u,v);
  double f=0;for(int i=0;i<21;i++)f+=a[i]*w[i];
  logit[u][v]=f;
 }
}
'''.replace('PARAMS',(d/'params').read_text())
s=s.replace('static void makeCandidates(){',code+'static void makeCandidates(){')
s=s.replace('return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];','''return (1-blendM)*norm*((weight[a][x]-alpha*bid[x])-(weight[a][y]-alpha*bid[y]))+.32*blendM*(logit[a][x]-logit[a][y])>0;''')
s=s.replace('toll=.15;slotPrices();edgePrices(1.0/QG_EST);','toll=.15;slotPrices();edgePrices(1.0/QG_EST);predict();')
s=s.replace('  int k=count++;\n  while(k&&key','''  value+=rankM*logit[u][v];
  int k=count++;
  while(k&&key''')
s=s.replace('double x=weight[u][v]-alpha*res[u];','double x=(1-inM)*norm*(weight[u][v]-alpha*res[u])+.32*inM*logit[u][v];')
Path('research/sources/former_names/solver_v68.cpp').write_text(s)
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;')]+''' FILE*f=fopen(getenv("LABEL"),"r");
 vector<int>p(N);
 for(int&u:p){if(fscanf(f,"%d",&u)!=1)return 1;--u;}
 int c[4]={};for(int i=0;i<N-1;i++){
  int u=p[i],v=p[i+1];int k=find(preferred[u].begin(),preferred[u].end(),v)-preferred[u].begin();
  c[0]+=k==0;c[1]+=k<5;c[2]+=k<24;c[3]++;
 }
 printf("%d %d %d %d\\n",c[0],c[1],c[2],c[3]);
}'''
(d/'coverage.cpp').write_text(s)
