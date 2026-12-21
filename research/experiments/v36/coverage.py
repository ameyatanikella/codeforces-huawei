exec(open("adjusted.py").read())
rep('int main(){','int main(int argc,char**argv){')
s=s[:s.index(' vector<pair<string,vector<int>>>seeds;')]+r"""
 FILE*f=fopen(argv[1],"rb");if(!f)return 2;
 int n;static short samples[30000][505];
 if(fread(&n,4,1,f)!=1||n>30000||n<=1||fread(samples,sizeof(samples[0]),n,f)!=(size_t)n)return 3;
 fclose(f);
 vector<vector<int>>alts;
 for(int a=2;a<argc;a++){
  vector<int>q(N);f=fopen(argv[a],"r");if(!f)return 4;
  for(int&i:q){if(fscanf(f,"%d",&i)!=1)return 5;--i;}fclose(f);
  if(!validOrder(q))return 6;
  alts.push_back(q);
 }
 static int order[505][505],recent0[505][505],ret[505][505];
 for(int i=0;i<N;i++)for(int j=0;j<(int)preferred[i].size();j++)order[i][preferred[i][j]]=j+1;
 int m=0;
 for(int k:{16,50,78,92,99}){
  int id=(n-1)*k/100;
  while(m<=id){auto v=samples[m];for(int j=0;j<N-1;j++)recent0[v[j]][v[j+1]]++;m++;}
  State s;s.init(vector<int>(samples[id],samples[id]+N));
  edgePrices(s.invQG);prepareIncoming();
  recent.count=recent.slot=0;
  for(int j=0;j<16;j++){
   int x=max(0,id-n*j/113);State h;h.init(vector<int>(samples[x],samples[x]+N));recent.save(h);
  }
  conf=1.5;prior=.06;rare=13;rent=.05;updateCoalitions(s,rng);
  for(int u=0;u<N;u++)rerank(s,u);
  int t=-1;
  for(auto&q:alts){
   t++;State tar;tar.init(q);
   for(int j=0;j<N-1;j++){
    int u=q[j],v=q[j+1],x=s.pos[u],y=s.pos[v];if(x+1==y)continue;
    int d=0,e=0;
    for(int i=0;i<PREFN[u];i++)if((PREF[u*24+i]&65535)==v)d=i+1;
    for(int i=0;i<nr[v];i++)if(invQ[v][i]==u)e=i+1;
    int du=WindowPenalty::distance(u,y-int(x<y)),dv=WindowPenalty::distance(v,x+int(x<y));
    int h=0;for(int i=0;i<16;i++)h+=recent.next[u][i]==v;
    int di=abs(j-x),dj=abs(j+1-y);
    int aa=s.at(y-1),bb=s.at(x+1);
    auto val=[&](int a,int b){return s.invQG*sv(a,b)-.002*rv(a,b);};
    double cw=val(u,v)-.5*(val(aa,v)+val(u,bb));
    int illegal=0;for(int l=max(x+1,y+1);l<=max(x,y);l++)illegal++;
    double savings=0.;
    for(int z:{u,v}){
     ll dc=0;for(int w=0;w<N;w++)if((s.pos[z]<s.pos[w])!=(tar.pos[z]<tar.pos[w])){
      dc+=(O[z]*PIN[w]-O[w]*PIN[z])*(s.pos[z]<s.pos[w]?1:-1);
     }
     savings+=dc*.25*INV_B;
    }
    double scale=.001+38*min(.01,s.invQG);
    printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %.5f %.5f %.5f\n",k,t,u,v,order[u][v],d,e,du,dv,di,dj,abs(x-y),recent0[u][v],h,cw/scale,savings/scale,tax[u][v]/scale);
   }
  }
 }
 return 0;
}
"""
s=s.replace(',ret[505][505]','').replace('    int illegal=0;for(int l=max(x+1,y+1);l<=max(x,y);l++)illegal++;','')
