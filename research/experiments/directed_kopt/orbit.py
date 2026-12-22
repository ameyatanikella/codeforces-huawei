from common import *
def insert(code,name,call,log,at='8191'):
 z=base()
 z=z.replace('static void anneal(State&s',code+'\nstatic void anneal(State&s')
 a=' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);'
 z=z.replace(a,a+'RNG grow(rng.s^0xc0371793ULL);\n '+name+'.plan=atoi(envs("STUDY","0"));')
 a='   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))'
 z=z.replace(a,'''   if(soft&&!(iters&'''+at+''')){
    double startCall=elapsed();
    accepted+='''+call+''';
    '''+name+'''.spent+=elapsed()-startCall;
   }
'''+a)
 return z.replace('purse.reset();closeWindows();',log+'\n purse.reset();closeWindows();')
def build():
 return insert(source('alpha')+source('orbit'),'orbit','orbit.active(s,win,grow,frac,invT,price,pressure,deadline)',r"""
 auto&ex=orbit;
 fprintf(stderr,"orbit %.6f %ld %lld %lld %lld %lld %lld",ex.spent,iters,ex.starts,ex.attempts,ex.tries,ex.passed,ex.deep);
 for(auto x:ex.got)fprintf(stderr," %lld",x);
 for(auto x:ex.subs)fprintf(stderr," %lld",x);
 fprintf(stderr,"\n");""")
def stats(tag,prefix='lkorbit',head='orbit'):
 d=read([tag])
 def pick(t,c,n):return list(map(float,next(x for x in (g/t/(c+'_'+n+'.log')).read_text().splitlines()if x.startswith(head+' ')).split()[1:]))
 for n in sorted(next(iter(d.values()))):
  if not n.startswith(prefix+':'):continue
  a=[pick(t,c,n)for t,c in d]
  v=list(map(st.mean,zip(*a)));print(n,'ms %.1f it %.1f k starts %.1f checked %.0f pass %.0f max %d '%(v[0]*1000,v[1]/1e6,v[2]/1e3,v[4],v[5],max(x[6]for x in a)),[round(z)for z in v[8:13]],flush=True)
if __name__=='__main__':
 n='lkorbit'
 write(n,build());cc(n)
 trial('lkoproof','five',1,[n+':'+str(65536+x)for x in [1,68,41,256,514,2048]],.78,14929,[2,3,5,7,8,10,11,15,16,18,21,23])
 stats('lkoproof')
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048]
 trial('lkoscreen','six',0,[n+':'+str(i)for i in modes],2.25)
 stats('lkoscreen');report(['lkoscreen'])
