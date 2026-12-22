from coupled import *
def testbody():
 z=solver()
 a='routing.plan=atoi(envs("STUDY","0"));'
 z=z.replace(a,a[:-1]+'&1?33:0;')
 a=' double coverBound=0;'
 z=z.replace(a,' int study=atoi(envs("STUDY","0"));\n'+a)
 z=z.replace('if(N>1&&N<=600)seeds.push_back','if(!(study&4)&&N>1&&N<=600)seeds.push_back')
 z=z.replace('   anneal(cur,rng,TL*(N<50','   if(study&2)cutoff=.948;\n   anneal(cur,rng,TL*(N<50')
 z=z.replace('    double tm=elapsed();','''    double tm=elapsed();double startf=BEST_F;
    if(study&2){if(net.n)net.solve(cur,TL*.981);}
    else{''')
 z=z.replace('   }\n  }\n  State s=BEST.p.empty()', '''    }
    fprintf(stderr,"beam %.6f %.10f %.8f\\n",tm,(exp(BEST_F)-exp(startf))*100/U,elapsed()-tm);
   }
  }
  State s=BEST.p.empty()''')
 assert 'double startf=BEST_F' in z and '"beam ' in z
 return z
def stats(tags):
 d=read(tags)
 print('method init extra search beam gain over post SA beam ms')
 for t in range(8):
  n='lkablate:'+str(t)
  ab=lambda j,a:st.mean(float(next(q for q in (g/u/(v+'_'+n+'.log')).read_text().splitlines() if q.startswith(j)).split()[a])for u,v in d)
  print(t,' '.join('%.4f'%h for h in [ab('coupled',3),ab('beam',1),25*ab('beam',2),ab('beam',3)]),flush=True)
 print('contrast, pooled mean, paired SE in 25 test units')
 for label,mask in [('active k-opt',1),('remove beam',2),('remove cover',4)]:
  vals=[st.mean(float(h['lkablate:'+str(a+mask)]['points'])-float(h['lkablate:'+str(a)]['points'])for a in range(8) if not(a&mask))*25 for h in d.values()]
  print(label,'%.4f %.4f'%(st.mean(vals),st.stdev(vals)/len(vals)**.5))
if __name__=='__main__':
 n='lkablate'
 write(n,testbody());cc(n)
 trial('lkfactor','three',0,[n+':'+str(i)for i in range(8)],2.25)
 stats(['lkfactor']);report(['lkfactor'])
