from study import *
def steer(s,cfg=None):
 s=policy(s,cfg)
 opts=dict(BID=1.8,COUNT=6,INCOMING=1,REPLACE=6)
 def arg(k):
  return 'op'+k if cfg is None else str(cfg.get(k,opts[k]))
 settings=''
 if cfg is None:
  for k,z in opts.items():
   settings+='static const '+('int 'if type(z)==int else 'double ')+arg(k)+'='+('atoi'if type(z)==int else 'atof')+'(envs("A_'+k+'","'+str(z)+'"));\n'
 s=sub(s,'static double advantage',settings+'''static int adviceList[505][16],adviceN[505];
static double advantage''')
 for ref,k in [(' int y=s.pos[v];\n if(y==x||y==x+1)return false;','r'),(' int j=s.pos[v];if(i==j||i-1==j)return false;','a')]:
  s=sub(s,ref,(''' if(adviceN[u]&&int(WORD>>22&15)<'''+arg('REPLACE')+'''){
  v=adviceList[u][((WORD>>6&65535)*adviceN[u])>>16];e=v;
 }
'''+ref).replace('WORD',k))
 s=sub(s,'    advantage[u][v]=b;\n   }\n  }\n }\n} advice;', '''    advantage[u][v]=b;
   }
   int cap=0;
   double best[16];
   for(int v=0;v<N;v++)if(stamp[u][v]==gen&&v!=current){
    double z=merit[u][v]+'''+arg('BID')+'''*scal*advantage[u][v];
    int m=min(cap,'''+arg('COUNT')+'''-1);
    if(cap=='''+arg('COUNT')+'''&&z<=best[m])continue;
    while(m&&best[m-1]<z){best[m]=best[m-1];adviceList[u][m]=adviceList[u][m-1];--m;}
    best[m]=z;adviceList[u][m]=v;
    cap=min(cap+1,'''+arg('COUNT')+''');
   }
   adviceN[u]=cap;
  }
  if('''+arg('INCOMING')+''')prepareIncoming();
 }
} advice;''')
 s=sub(s,'   double x=weight[u][v]-alpha*res[u];','   double x=weight[u][v]-alpha*res[u]+'+arg('BID')+'*advantage[u][v]*(.001+38./QG_EST);')
 return s
if __name__=='__main__':write('steer',steer(counts(base())))
