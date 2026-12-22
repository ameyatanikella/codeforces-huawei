from rank import *
plans=[0,1,2,4,8,16,32,64,128,256,512,1024,2048]
def model():
 z=rank_code();stop='static int learnRank(){'
 z=z.replace(stop,source('belief')+stop)
 z=z.replace('static constexpr int models=7;', 'static constexpr int models=7+'+str(len(plans)*2)+';')
 z=z.replace('  int chosen[models][4]={};','''  int chosen[models][4]={};
  static float scores['''+str(len(plans))+'''][505][505];
  int step=0;
  for(int plan:{'''+','.join(map(str,plans))+'''}){
   belief.compute(s,plan);
   memcpy(scores[step++],belief.ranked,sizeof(belief.ranked));
  }''')
 z=z.replace('    label[z]=v==y;', '''    for(int it=0;it<step;it++){
     row[7+2*it]=scores[it][u][v];
     row[8+2*it]=.7*row[5]+.3*max(-9.f,scores[it][u][v]);
    }
    label[z]=v==y;''')
 return z
def stats(label):
 raw=[list(map(int,r.split()[1:]))for r in (k/(label+'.txt')).read_text().splitlines()]
 print('method    winning successors   top5   top12   top24')
 val=[sum(y)for y in zip(*(v[1:]for v in raw))]
 rows=[]
 for i,method in enumerate(['raw','price','alpha','joint','bid','fitted','hand']+['m'+str(p)+key for p in plans for key in ('','fit')]):
  a=[100*val[j+4*i]/val[0]for j in range(1,5)]
  rows.append((method,a))
 for n,d in sorted(rows,key=lambda r:-r[1][1]):
  print('%10s'%n,*['%5.2f'%v for v in d])
 return rows
if __name__=='__main__':
 n='lkbeliefcheck';write(n,model());cc(n)
 process(n,'posterior',2,(k/'coefs.txt').read_text())
 stats('posterior')
