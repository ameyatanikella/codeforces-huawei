"""Offline ceiling using actual route outputs as donors on locally generated cases only."""
from prefixpair import build
from common import *
from collections import defaultdict
from itertools import combinations
def create():
 z=build()
 z=z[:z.index(' double maxRowS=0;',z.index('int main(){'))]
 return z+r'''
 for(int u=0;u<N;u++)for(int v=0;v<N;v++)
  junction[u][v]=(sr(u,v)&131071)+((sr(u,v)>>17)<<19);
 int many=readInt();
 vector<State>arr(many);
 for(auto& a:arr){
  vector<int>v(N);
  for(int&u:v)u=readInt()-1;
  if(!validOrder(v)||fullCost(v)>B)abort();a.init(v);
 }
 double begin=elapsed();
 auto score=[](const State&s){return 100*exp(s.F())/U;};
 int cases=readInt();
 pairPrefix.plan=65536;
 for(int t=0;t<cases;t++){
  int l=readInt(),r=readInt();
  State s=arr[l];WindowPenalty win;fill_n(win.multiplier,N,4);
  win.init(s);win.total=0;
  long count=pairPrefix.nodes;
  bool ok=pairPrefix.fuse(s,win,arr[r].p.data(),1.,100.);
  if(win.total||!validOrder(s.p)||fullCost(s.p)>B)abort();
  int d=0,e=0;
  for(int i=0;i<N;i++){
   d+=s.at(s.pos[i]+1)!=arr[l].at(arr[l].pos[i]+1);
   e+=s.at(s.pos[i]+1)!=arr[r].at(arr[r].pos[i]+1);
  }
  printf("%d %d %.11f %.11f %.11f %d %d %ld\n",l,r,score(arr[l]),score(arr[r]),score(s),d,e,pairPrefix.nodes-count);
 }
 fprintf(stderr,"time %.7f\n",elapsed()-begin);
 return 0;
}
'''
def inputs():
 for tag in ['lkdeployed_d','lkdeployed_e','lkforkwalk_a']:
  meta=json.load((g/tag/'info.json').open())
  for a in profiles(meta['group'],meta['sibling']):
   versions=[t for t in meta['tags']if t not in ['v36d','v38','v38~'] and not t.startswith('lkforkwalk:')]+([f'lkforkwalk:{q}'for q in (1024,32768,1)]if tag=='lkforkwalk_a'else [])
   paths=[(g/tag/(a['id']+'_'+t+'.out')).read_text()for t in versions]
   test=[(u,v,'final')for u,v in combinations(range(len(paths)),2)]
   yield tag,a['id'],a['src'],versions,paths,test
 for name,group in [('starts1','one'),('starts2','two')]:
  for a in profiles(group,0):
   lines=(g/name/(a['id']+'_startlk.log')).read_text().splitlines()
   paths=[' '.join(r.split()[2:])for r in lines]
   test=[(u,v,f'epoch{v}')for v in (16,20,22,24,26,30,34,36,40) for u in range(max(0,v-10),v,2)]
   yield name,a['id'],a['src'],[str(i)for i in range(len(paths))],paths,test
def main():
 n='lkpairreplay'
 write(n,create());cc(n)
 def work(item):
  tag,i,src,ver,paths,test=item
  text=src.read_bytes()+b'\n'+('\n'.join([str(len(paths))]+paths+[str(len(test))]+[f'{a} {b}'for a,b,v in test])+'\n').encode()
  z=sp.run([g/n],input=text,stdout=sp.PIPE,stderr=sp.PIPE,env=dict(os.environ,ROUTE_TL='4.75'))
  if z.returncode:print(tag,i,z.stderr);z.check_returncode()
  lines=z.stdout.decode().splitlines()
  assert len(lines)==len(test)
  tm=float(z.stderr.split()[1])/len(test)
  results=[]
  for line,(a,b,mode) in zip(lines,test):
   x,y,p,q,t,h,j,c=line.split()
   assert int(x)==a and int(y)==b
   results.append([tag,i,ver[a],ver[b],mode,p,q,t,float(t)-max(float(p),float(q)),tm,h,j,c])
  return results
 ans=defaultdict(list)
 with ThreadPoolExecutor(6)as pool,(k/'pairreplay.csv').open('x')as out:
  w=csv.writer(out);w.writerow('tag id parentA parentB mode first second child extra time hammingA hammingB labels'.split())
  for rows in pool.map(work,inputs()):
   w.writerows(rows)
   for row in rows:ans[row[4]].append(row)
 for key,rows in ans.items():
  d=[r[8] for r in rows]
  print(key,len(d),'improved',sum(t>1e-8 for t in d),'novel',sum(min(int(r[10]),int(r[11]))>0 for r in rows),'avg %.6f maximum %.6f microseconds %.1f'%(25*st.mean(d),max(d),st.mean(r[9]for r in rows)*1.e6))
if __name__=='__main__':main()
