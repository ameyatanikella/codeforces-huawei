from pathlib import Path
s=Path('pack.py').read_text()
new="""aux=Path('upper.inc').read_text().split('static double bound')[0]
aux=aux.replace('static double match','static void match').replace(' double sum=0;', '').replace(',sum+=dv[j]','').replace('sum+=m;','').replace(' return sum;','')
s=s.replace('static void edgePrices(',aux+'''
// Solve a cycle cover with a dummy start/end. A reduced cost is a lower
// bound on the loss from requiring the arc in this relaxed assignment.
static double alt[505][505];
static void sensitivity(){
 for(int i=0;i<N;i++){
  for(int j=0;j<N;j++)arr[i][j]=weight[i][j]<-1e6?1e3:-weight[i][j]+(.55-toll)*tax[i][j];
  arr[N][i]=lowP[i]==0?.55*prof[i][0]*INV_B:1e3;
  arr[i][N]=highP[i]==N-1?.55*prof[i][N-1]*INV_B:1e3;
 }
 arr[N][N]=1e3;
 match(N+1);
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){
  alt[i][j]=clamp(arr[i][j]-du[i]-dv[j],0.,.004);
  weight[i][j]-=.55*alt[i][j];
 }
}
static void edgePrices(''')
s=s.replace(' makeCandidates();',' sensitivity();makeCandidates();')
s=s.replace('  double value=join-tax2','  double value=join-.07*alt[u][v]-tax2')
"""
s=s.replace('params={',new+'params={').replace("Path('candidate.cpp')","Path('dual.cpp')").replace("Path('compact.cpp')","Path('dualcompact.cpp')").replace('<=65000','<=65450')
exec(s)
