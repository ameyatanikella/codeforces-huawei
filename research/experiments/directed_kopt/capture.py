from common import *
def capture():
 z=base()
 a=' double fraction=0;'
 assert z.count(a)==1
 z=z.replace(a,''' auto snapshot=[](const State&s,int epoch){
  if(s.p.empty()||!validOrder(s.p)||s.cost>B)return;
  fprintf(stderr,"%d %.12f",epoch,100*exp(s.F())/U);
  for(int i=0;i<N;i++)fprintf(stderr," %d",1+s.p[mirrored?N-1-i:i]);
  fputc(10,stderr);
 };
 int watch=0;
'''+a)
 a='   double frac=(t-start)*invDur;fraction=frac;'
 z=z.replace(a,a+'''
   if(frac>=watch*.025&&watch<40){
    snapshot(BEST,watch);watch++;
   }''')
 a='purse.reset();closeWindows();'
 z=z.replace(a,a+'snapshot(BEST,40);')
 return z
if __name__=='__main__':
 write('startlk',capture());cc('startlk')
 for tag,group in [('starts1','one'),('starts2','two')]:
  trial(tag,group,0,['startlk'],3.4,12345)
  for (tag,c),r in read([tag]).items():
   records=[x.split()for x in (g/tag/(c+'_startlk.log')).read_text().splitlines()]
   assert len(records)==41
   for i,t in enumerate(records):assert int(t[0])==i and sorted(map(int,t[2:]))==list(range(1,len(t)-1))
  print('verified',tag,flush=True)
