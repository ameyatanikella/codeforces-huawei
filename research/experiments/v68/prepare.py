from pathlib import Path
d=Path('research/experiments/v68')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('int main(){',(d/'model.inc').read_text()+'\nint main(int argc,char**argv){')
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;')]+''' descriptors();FILE*f=fopen(argv[1],"r");
 vector<int>p(N);
 for(int&u:p){if(fscanf(f,"%d",&u)!=1)return 1;--u;}
 if(!validOrder(p))return 2;
 for(int i=0;i+1<N;i++){
  int u=p[i],v=p[i+1];vector<int>z={v};
  for(int w:preferred[u])if(w!=v)z.push_back(w);
  for(int j=0;j<20;j++){int w=rng.range(N);if(weight[u][w]>-1e5&&find(z.begin(),z.end(),w)==z.end())z.push_back(w);}
  int n=z.size();fwrite(&n,4,1,stdout);
  for(int w:z){Vec a=features(u,w);fwrite(a.data(),sizeof(a),1,stdout);}
 }
}'''
(d/'extract.cpp').write_text(s)
