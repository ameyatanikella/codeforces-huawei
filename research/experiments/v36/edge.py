from pathlib import Path
s=Path('../../sources/former_names/solver_v27b.cpp').read_text()
s=s.replace('int main(){','int main(int argc,char**argv){')
n=s.index(' vector<pair<string,vector<int>>>seeds;')
s=s[:n]+''' for(int k=1;k<argc;k++){
  vector<int>q(N);
  FILE*f=fopen(argv[k],"r");if(!f)return 1;
  for(int&x:q){if(fscanf(f,"%d",&x)!=1)return 1;--x;}
  fclose(f);State s;s.init(q);
  int count=0;
  for(int i=0;i+1<N;++i){
    int u=s.p[i],v=s.p[i+1];
    double z=sv(u,v)*s.invQG-.002*rv(u,v);
    int b=1,c=1,d=1,e=1,x=1,y=1,num=0;
    for(int j=0;j<N;j++){
     if(canBeAdj(u,j)){
      double a=sv(u,j)*s.invQG-.002*rv(u,j);num++;
      b+=a>z;
      c+=a>z&&lo[j]<=i+1&&hi[j]>=i+1;
      d+=weight[u][j]-alpha*bid[j]>weight[u][v]-alpha*bid[v];
      x+=a>z&&abs(s.pos[j]-i)<=15;
     }
     if(canBeAdj(j,v)){
      double a=sv(j,v)*s.invQG-.002*rv(j,v);
      y+=a>z&&abs(s.pos[j]-i)<=15;
      e+=weight[j][v]-alpha*res[j]>weight[u][v]-alpha*res[u];
     }
    }
    printf("%d %d %d %d %.1f %.3f %.2f %d %d %d %d %d %d %d %.2f %.2f %d %d %d %d\\n",k,i,u,v,sv(u,v),rv(u,v),z*1e6,b,c,d,e,x,y,num,1e6*tax[u][v],1e6*(res[u]+bid[v]-z),i-lo[u],hi[u]-i,i+1-lo[v],hi[v]-i-1);
    count+=i==lo[u]||i==hi[u];
  }
 }
}
'''
import os
Path(os.environ['D'],'edge.cpp').write_text(s)
