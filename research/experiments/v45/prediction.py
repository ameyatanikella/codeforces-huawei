"""Offline prediction from early v38 history with no influence on the judged code."""
from common import *
import replay,os,csv,subprocess
replay.b=b
replay.base=lambda:(b/'release_readable.cpp').read_text()
replay.build('','predict',r'''
 double maxRow=0;
 for(int u=0;u<N;u++){
  double mx=0;
  for(int v=0;v<N;v++)mx=max(mx,sv(u,v));
  maxRow+=mx;
 }
 QG_EST=max(1.,Qsum+.7*maxRow);
 toll=.15;slotPrices();edgePrices(1./QG_EST);makeCandidates();initQ(13);
 static int cnt[505][505];
 WindowPenalty win;fill_n(win.multiplier,N,4);
 State finalState;finalState.init(end);
 for(int pct:{25,50,75}){
  net.n=count*pct/100;
  int m=min(128,net.n+1);
  s.init(vector<int>(net.p[net.n-1],net.p[net.n-1]+N));
  scal=.001+38*min(.01,s.invQG);
  win.init(s);win.total=0;
  for(int i=0;i<N;i++)win.total+=win.D[i];
  advice.solve(s,win,1.,.1*scal,m);
  memset(cnt,0,sizeof(cnt));
  for(int j=1;j<m;j++){
   auto*r=net.p[net.n-1-(j-1)*(net.n-1)/max(1,m-2)];
   for(int i=1;i<N;i++)cnt[r[i-1]][r[i]]++;
  }
  int changed=0,top=0,frequent=0,qualified=0,pref=0,miss=0,found=0,outside=0,proposed=0,unseen=0,hits=0;
  for(int k=0;k+1<N;k++){
   int u=end[k],v=end[k+1],now=s.at(s.pos[u]+1);
   auto&row=preferred[u];
   for(int i=0;i<adviceN[u];i++){
    ++proposed;int z=adviceList[u][i];
    outside+=find(row.begin(),row.end(),z)==row.end();
    unseen+=!cnt[u][z];
   }
   if(now==v)continue;
   ++changed;
   int best=-1;
   for(int j=0;j<N;j++)if(j!=now&&cnt[u][j]&&(best<0||cnt[u][j]>cnt[u][best]))best=j;
   frequent+=best==v;
   top+=adviceN[u]&&adviceList[u][0]==v;
   bool hit=find(adviceList[u],adviceList[u]+adviceN[u],v)!=adviceList[u]+adviceN[u];
   qualified+=hit;
   if(find(row.begin(),row.end(),v)==row.end()){++miss;found+=hit;}
   hits+=hit&&!cnt[u][v];
   pref+=row.size()&&row.front()==v;
  }
  fprintf(stderr,"predict %d %d %d %d %d %d %d %d %d %d %d %d\n",pct,changed,top,frequent,qualified,pref,miss,found,outside,proposed,unseen,hits);
 }
''')
subprocess.run(['bash',d/'compile.sh','predict'],check=True)
data=[]
root=Path('bin/v44_study')
for f in sorted((root/'walk').glob('*.seq')):
 name=f.name.split('.')[0]
 prob=root/'dev'/(name+'.in')
 p=subprocess.run([b/'predict'],input=prob.read_bytes(),env=os.environ|dict(SEQ=str(f)),capture_output=True,check=True)
 for row in p.stderr.decode().splitlines():
  if row.startswith('predict '):data.append([name,*map(int,row.split()[1:])])
with (out/'predict.csv').open('w')as f:
 w=csv.writer(f);w.writerow('name percent changed dp1 count1 dp12 static1 missing recovered outside proposed novel novel_hits'.split());w.writerows(data)
for pct in (25,50,75):
 rows=[r[2:]for r in data if r[1]==pct]
 changed,top,usual,choice,first,missing,found,outer,num,novel,hits=map(sum,zip(*rows))
 print(pct,len(rows),changed,f'best DP {top/changed:.3%}, most frequent {usual/changed:.3%}, top 12 DP {choice/changed:.3%}, reached {found}/{missing} beyond static list, {outer}/{num} outside, {hits}/{novel} novel hints used by final answer')
