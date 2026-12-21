from collect26 import *
def code():
 z=prog()
 z=replace(z,'alternatives(s);linkmap.prep(s);','''alternatives(s);linkmap.prep(s);makeCandidates();prior=.06;rent=.05;
 int match[5]={};''')
 z=replace(z,'  fwrite(&len,sizeof(len),1,stdout);','''  rerank(s,u);
  int rank=0;
  for(int r=0;r<PREFN[u];r++){
   int v=PREF[u*24+r]&65535;if(v==lm.last[u])continue;
   ++rank;
   if(find(candidates.begin(),candidates.begin()+len,v)==candidates.begin()+len)continue;
   match[0]+=y[v]*(rank<=1);
   match[1]+=y[v]*(rank<=3);
   match[2]+=y[v]*(rank<=5);
   match[3]+=y[v]*(rank<=9);
   match[4]+=y[v];
  }
  continue;
  fwrite(&len,sizeof(len),1,stdout);''')
 z=replace(z,'fprintf(stderr,"%d %d\\n",count,covered);','fprintf(stderr,"%d %d %d %d %d %d %d\\n",count,covered,match[0],match[1],match[2],match[3],match[4]);')
 return z.replace("count+=total;","count+=total*(60/num);").replace("covered+=n;","covered+=n*(60/num);").replace("+=y[v]", "+=y[v]*(60/num)")
def go():
 if 'build' in sys.argv:compile_one('gradecheck',code())
 def one(x):
  _,file,labels=x
  q=sp.run([B/'gradecheck'],input=file.read_bytes()+b'\n'+labels.encode(),capture_output=True,check=True)
  return list(map(int,q.stderr.split()))
 with concurrent.futures.ThreadPoolExecutor(4)as pool:values=list(pool.map(one,[x for x in groups()if x[0]]))
 a=[sum(z)for z in zip(*values)]; print(a,'static rerank overlap in pool',[round(i/a[1],4)for i in a[2:]])
if __name__=='__main__':go()
