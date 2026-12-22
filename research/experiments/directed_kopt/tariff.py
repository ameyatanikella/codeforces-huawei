from common import *
def assemble():
 z=base()
 def sub(a,b,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a))
  z=z.replace(a,b)
 sub('struct Relief{',source('tariff')+'struct Relief{')
 sub('  double loss[505];\n  auto risk=', '''  opportunity.learn(s,frac,unit);
  double loss[505];
  auto risk=''')
 sub('   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));','''    rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle+((opportunity.plan&8192)?opportunity.factor*opportunity.weight[u][v]:0.),0.,limit)+opportunity.extra*opportunity.weight[u][v]);''')
 sub('-.002*((e>>19)*.001)-res[x]-bid[y];','-.002*((e>>19)*.001)-res[x]-bid[y]-opportunity.taxOf(x,y);')
 sub('return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);','return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001)+opportunity.taxOf(x,y);')
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  opportunity.plan=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"tariff %.7f %d %ld\n",opportunity.spent,opportunity.updates,iters);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 n='lktariff';write(n,assemble());cc(n)
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,8192,8196,4112,4128]
 tag='lktariff_a'
 trial(tag,'balance2',1,[n+':'+str(i)for i in modes]+['judge403035776','pathlk17','pathlk15'],2.86,1503541)
 for i in modes:
  vals=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,*[round(a*b,2)for a,b in zip(map(st.mean,zip(*vals)),[1e3,1,1e-6])])
 report([tag])
