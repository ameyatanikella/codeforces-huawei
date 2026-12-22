from pathlib import Path
d=Path('research/experiments/arcflow')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('int main(){',(d/'flow.inc').read_text()+'\nint main(int argc,char**argv){')
s=s[:s.index(' offerBest(cur);\n bool exact=')]+'''
 double start=elapsed();model.infer(cur,5.);
 double spent=elapsed()-start;
 for(int b=1;b<argc;b++){
  FILE*fin=fopen(argv[b],"r");vector<int>p(N);
  for(int&u:p){if(fscanf(fin,"%d",&u)!=1)return 2;--u;}fclose(fin);
  int r[6]={};double m=0,d=0;
  for(int k=0;k<N-1;k++){
   int u=p[k],v=p[k+1];
   int a=0,c=0;
   for(int x=0;x<N;x++)if(x!=v){
    a+=weight[u][x]-alpha*bid[x]>weight[u][v]-alpha*bid[v];
    c+=model.prob[u][x]>model.prob[u][v]||!model.prob[u][v];
   }
   for(int i=0;i<3;i++){int cut=i==0?1:i==1?5:20;r[2*i]+=a<cut;r[2*i+1]+=c<cut;}
   m+=abs(k-model.centroid[u]);d+=abs(k-cur.pos[u]);
  }
  printf("%d %d %.3f",b,N-1,spent*1000);
  for(int z:r)printf(" %d",z);
  printf(" %.2f %.2f\\n",m/(N-1),d/(N-1));
 }
}
'''
(d/'measure.cpp').write_text(s)
