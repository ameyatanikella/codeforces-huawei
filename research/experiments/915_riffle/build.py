from pathlib import Path
import sys,subprocess as sp
from concurrent.futures import ThreadPoolExecutor
d=Path(__file__).parent
base=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
probe='''
struct Diversity{
 short row[1024][505];double score[1024];int n=0,period=-1;
 void sample(const State&s,double f){
  int j=int(1024*f);
  if(j==period||s.cost>B||n>=1024)return;
  period=j;
  for(int k=0;k<N;k++)row[n][s.p[k]]=s.at(k+1);
  if(mirrored)for(int k=0;k<N;k++)row[n][s.p[k]]=s.at(k-1);
  score[n++]=s.F();
 }
 void result(long iter,long accept){
  static unsigned char used[505][505];
  int cnt=0,all=0,near=0;long long equal=0;
  for(int j=0;j<n;j++)for(int u=0;u<N;u++){
   int v=row[j][u];if(v>=0&&!used[u][v]){used[u][v]=1;++all;}
  }
  memset(used,0,sizeof used);
  static short freq[505][505];
  for(int j=0;j<n;j++)if(score[j]>=BEST_F-.005){
   cnt++;
   for(int u=0;u<N;u++){
    int v=row[j][u];if(v<0)continue;
    if(!used[u][v]){used[u][v]=1;++near;}
    equal+=freq[u][v]++;
   }
  }
  fprintf(stderr,"%ld %ld %d %d %.7f %d\\n",iter,accept,all,near,cnt<2?0.:1.-2.*equal/(cnt*(cnt-1.)*(N-1)),cnt);
 }
} audit;
'''
def compile_cases(variants,names):
 def build(name):
  s=variants[name];(d/(name+'.cpp')).write_text(s)
  cpu=s.replace(' if(!CPU_BUDGET)return wall;\n double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;\n return max(cpu,wall*(4.75/4.82));',' return double(clock()-CPU_START)/CLOCKS_PER_SEC;')
  assert cpu!=s
  cpu=cpu.replace('static void anneal(',probe+'static void anneal(').replace('   layers=frac<.44?', '   if(!win.total&&N>=2)audit.sample(s,frac);\n   layers=frac<.44?').replace('purse.reset();closeWindows();\n offerBest(s);','purse.reset();closeWindows();\n offerBest(s);audit.result(iters,accepted);')
  (d/(name+'_cpu.cpp')).write_text(cpu)
  sp.run(['g++-16','-std=c++23','-O3','-march=native',d/(name+'_cpu.cpp'),'-o',d/name],check=True)
 with ThreadPoolExecutor(3) as pool:list(pool.map(build,names))
def replicas(s,interval,gate):
 return s.replace(' State peak;', ''' State peak;
 State peer=s;WindowPenalty other{};bool peerLive=false;''').replace('   if(soft&&frac>=reflect', '''   if(soft&&frac>=.19&&frac<GATE&&!(iters&INTERVAL)){
    if(!peerLive){peer=s;other=win;peerLive=true;}
    else{swap(peer,s);swap(other,win);}
   }
   if(peerLive&&frac>=GATE){
    if(peer.F()-other.total*pressure>s.F()-win.total*pressure){s=peer;win=other;}
    peerLive=false;
   }
   if(soft&&frac>=reflect'''.replace('INTERVAL',str(interval-1)).replace('GATE',str(gate))).replace('mirror(s,win,shortlist);chronicle.index();','''mirror(s,win,shortlist);chronicle.index();
    if(peerLive){
     reverse(peer.p.begin(),peer.p.end());peer.rebuild(0,N-1);other.init(peer);
     for(int i=0;i<N;i++)other.prefix[i+1]=other.prefix[i]+other.D[i];
    }''')
def repel(s,k):
 return s.replace('   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));','''   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));
  if(frac<.86&&recent.count>=4){
   double amount=UNIT*unit*min(1.,(.86-frac)*8)/recent.count;
   for(int u=0;u<N;u++)for(int i=0;i<recent.count;i++){
    int v=recent.next[u][i];if(v>=0)rebate[u][v]-=amount;
   }
  }'''.replace('UNIT',str(k)))
v={'memo':base,'duo':replicas(base,32768,.80),'relay':replicas(base,131072,.68),'push':repel(base,.034),'pulse':repel(base,.095)}
if __name__=='__main__':compile_cases(v,sys.argv[1:])
