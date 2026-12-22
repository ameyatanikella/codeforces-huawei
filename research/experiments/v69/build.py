from pathlib import Path
d=Path('research/experiments/v69')
s=Path('research/sources/former_names/solver_v68.cpp').read_text().replace('envs("MIX",".45")','envs("MIX",".42")').replace('envs("INC",".35")','envs("INC",".15")')
t='''  float moveFeat[21]={float(logit[u][v]),float(z),float(reg),float(forgone*r),float(min(5.,fee)),
    float(di/N),float(i>j),float(di<12),float(di<30),float(min(10,dv)),float(min(10,du)),
    float(clamp(pu,-3.,3.)),float(clamp(pv,-3.,3.)),float(place),float(clamp(min(pu,pv),-3.,3.)),
    float(du==0),float(dv==0),float(du>8&&dv>8),float(scale*(r*4.9)),float(place<0),float(min(10.,abs(pu-pv)))};'''
pos='  value+=rankM*logit[u][v];'
x=s.replace('static void rerank(', 'static float inputs[505][21];\nstatic void rerank(').replace(pos,t+'\n  copy_n(moveFeat,21,inputs[v]);')
x=x[:x.index(' vector<pair<string,vector<int>>>seeds;')]+''' vector<int>p(N),label(N,-1);
 FILE*f=fopen(getenv("ANSWER"),"r");for(int&u:p){if(fscanf(f,"%d",&u)!=1)return 1;--u;}
 for(int i=1;i<N;i++)label[p[i-1]]=p[i];
 FILE*g=fopen(getenv("DATA"),"rb");
 while(fread(p.data(),sizeof(int),N,g)==N){
  State s;s.init(p);edgePrices(s.invQG);
  for(int u=0;u<N;u++){
   int y=label[u],cur=s.at(s.pos[u]+1);
   if(y<0||y==cur||find(preferred[u].begin(),preferred[u].end(),y)==preferred[u].end())continue;
   rerank(s,u);
   vector<int>z{y};for(int v:preferred[u])if(v!=y&&v!=cur)z.push_back(v);
   int n=z.size();if(n<2)continue;
   fwrite(&n,4,1,stdout);for(int v:z)fwrite(inputs[v],sizeof(float),21,stdout);
  }
 }
}'''
(d/'extract.cpp').write_text(x)
if (d/'params').exists():
 s=s.replace(pos,t+'''
  static const double coef[]={'''+(d/'params').read_text()+'''};
  double model=0;
  for(int h=0;h<21;h++)model+=moveFeat[h]*coef[h];
  value+=rankM*model;
 ''')
 Path('research/sources/former_names/solver_v69.cpp').write_text(s)
