"""Encode a compact incoming and outgoing arc preference.
Both variants observe one walk up to a quarter of its budget. Wigeon
uses counts alone. Guillemot uses the cross-fitted model with ten terms."""
from cedar_live import *
def preference(z,model=False,strength='.84',forward='.155'):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 sub('static void makeCandidates(){','''static float belief[505][505];
static double cedarIn;
static void makeCandidates(){''')
 sub('  int k=count++;\n  while(k&&key[k-1]<value){','''  value+='''+strength+'''*belief[u][v];
  int k=count++;
  while(k&&key[k-1]<value){''')
 sub('double x=weight[u][v]-alpha*res[u];int t=min(11,n);','''double x=weight[u][v]-alpha*res[u]+cedarIn*belief[u][v];int t=min(11,n);''')
 sub('swap(weight[i][j],weight[j][i]);','swap(weight[i][j],weight[j][i]);swap(belief[i][j],belief[j][i]);')
 key='   if(soft&&frac>=reflect'
 if model:
  w=[float(u)for u in coefs().split('},{')[3].strip('{}').split(',')]
  A=['1.',None,'h',None,'min(2.,tax[u][v]/scal)',None,None,None,None,'log(1.+.125*abs(s.pos[u]+1-s.pos[v]))','(s.pos[u]+1==s.pos[v])','log(1.+r*a.n)','log(1.+1000.*a.late/max(1,late))',None,None,'log(1.+r*a.run)',None,'log(1.+abs(y-x+1)/(1.+sd))',None,'a.last/double(count)',None,None,None,None]
  assert all(bool(w[i])==(A[i]is not None)for i in range(24))
  expr=('%.6g'%w[0])+''.join(('%+.6g'%w[i])+'*'+A[i]for i in range(1,24)if A[i])
  sub(' const double curve=0.11,',''' struct Obs{int n,late,run,last;};
 static Obs rows[505][505];
 int count=0,late=0;
 double sum[505]={},sq[505]={};
 const double curve=0.11,''')
  sub(key,'''   if(soft&&!cedarIn&&frac>=.012&&!mirrored){
    if(!(iters&2047)){
     bool start=frac>=.14;
     count++;late+=start;
     for(int k=0;k<N;k++){
      int u=s.p[k];sum[u]+=k;sq[u]+=k*k;
      if(k+1<N){
       auto&a=rows[u][s.p[k+1]];
       a.n++;a.late+=start;a.run+=!a.last||a.last+1!=count;a.last=count;
      }
     }
    }
    if(frac>=.248&&count>=5){
     double r=1000./count;
     scal=.001+38*min(.01,s.invQG);
     for(int u=0;u<N;u++)for(int v=0;v<N;v++)if(u!=v&&weight[u][v]>-1.e6){
      auto a=rows[u][v];
      double y=sum[u]/count,x=sum[v]/count,sd=pow(max(0.,(sq[u]+sq[v])/count-y*y-x*x),.5);
      double h=clamp((sv(u,v)*s.invQG-.002*rv(u,v)-res[u]-bid[v])/scal,-4.,1.);
      belief[u][v]=log(1.+40./(1.+exp(-('''+expr+'''))));
     }
     cedarIn='''+forward+'''*scal;
     for(int u=0;u<N;u++){rerank(s,u);fillQ(u,shortlist);}
     prepareIncoming();
    }
   }
'''+key)
  # Updating the feature scale must not change the rescue mechanism.
  sub('     scal=.001+38*min(.01,s.invQG);','     double scal=.001+38*min(.01,s.invQG);')
 else:
  sub(' const double curve=0.11,',''' static int evidence[505][505];
 int count=0;
 const double curve=0.11,''')
  sub(key,'''   if(soft&&!cedarIn&&frac>=.012&&!mirrored){
    if(!(iters&2047)){
     count++;
     for(int k=1;k<N;k++)++evidence[s.p[k-1]][s.p[k]];
    }
    if(frac>=.248&&count>=5){
     for(int u=0;u<N;u++)for(int v=0;v<N;v++)if(evidence[u][v])belief[u][v]=log(1.+40.*evidence[u][v]/count);
     cedarIn='''+forward+'''*(.001+38*min(.01,s.invQG));
     for(int u=0;u<N;u++){rerank(s,u);fillQ(u,shortlist);}
     prepareIncoming();
    }
   }
'''+key)
 return z
def wigeon():return preference(loon())
def guillemot():return preference(loon(),True)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert 'testBit('not in z and 'gradientMask'not in z and 'cedarMode'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
