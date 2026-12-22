import ast
from common import *
from spoonlink import fp
from capacity import gen
def create(n):
 a=ast.literal_eval(Path('bin/sparrow/'+n+'_min.map').read_text())
 a={k:a.get(k,k) for k in 'Qsum B U M N PIN O POUT anchorCost pred succ range readAll purse reset closeWindows offerBest iters accepted anneal cur rng BEST BEST_F cutoff fullCost validOrder'.split()}
 src=Path('versions/compact/'+n+'.cpp').read_text().strip()
 alpha={'kw':'Qsum','jq':'PIN','m6':'POUT','he':'O','vv':'anchorCost','xz':'succ','zv':'pred','qi':'range','M':'M'}
 b={k:a[t] for k,t in alpha.items()if a[t]!=k}
 one=re.sub(r'\b\w+\b',lambda x:b.get(x[0],x[0]),gen)
 start='{readAll}();N='.format(**a);mid='{U}={Qsum}+100.'.format(**a)
 code='{purse}.{reset}();{closeWindows}();{offerBest}(s);'.format(**a)
 end='{anneal}({cur},{rng},TL*'.format(**a)
 text=src[:src.index(start)]+one+src[src.index(mid):src.index(end)]
 assert text.count(code)==1
 text=text.replace(code,'printf("steps %ld accepted %ld ",{iters},{accepted});'.format(**a)+code)
 last='printf("init %.4f %.6f ",elapsed(),100*exp({BEST_F})/{U});{anneal}({cur},{rng},TL*{cutoff},.7);printf("end %.4f score %.8f valid %d",elapsed(),100*exp({BEST_F})/{U},int({validOrder}({BEST}.p)&&{fullCost}({BEST}.p)<=B));'.format(**a)+'}}return 0;}'
 z=text+last
 print('src',fp(src),'probe',fp(z),b,[start,mid,code,end,last])
 return z
if __name__=='__main__':
 n=sys.argv[1];write('testspeed'+n,create(n))
