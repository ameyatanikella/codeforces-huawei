"""Stage 2. Separate the effects of contracted endpoints and the feedback loop."""
from front import base,root,change
from contract import transform as contract
from batch import transform as batch
def geometry(s):
    # Backward geometry fixes without the supplementary credit experiment.
    alt=batch(s,dict())
    i='static inline bool quick('
    j='// A pair of cuts gets'
    s=s[:s.index(i)]+alt[alt.index(i):alt.index(j)]+s[s.index(j):]
    i='static inline bool fan('
    j=' double th=1/invT,best='
    s=s[:s.index(i)]+alt[alt.index(i):alt.index(j)]+s[s.index(j):]
    i='  if(w>mx||w<mn)w=side?'
    j='  int o=w?s.p[w-1]'
    s=s[:s.index(i)]+'''  if(w>mx||w<mn){
   if(t>mx-mn)break;
   w+=side?mn-mx-1:mx-mn+1;
  }
'''+s[s.index(j):]
    s=s.replace(' if(!b_guard)dst=left?dst:(side?x:y+1);\n','').replace('i<j||!b_guard','i<j').replace('i>j&&b_guard','i>j')
    return s
def fast(s):
    s=change(s,'  if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;', '''  // The shorter run has farther to go. Test it first.
  if(b-a>c+1-b){
   if(!run(b,c,a-b,diff,reject)||!run(a,b-1,c-b+1,diff,reject))return forbidden;
  }else if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;''')
    s=change(s,'   int p=w.delta(s,h,d,no);', '''   int p=w.delta(s,h,d,[&](int t){return rem<=pressure*t+bound;});''')
    s=change(s,'if(k==a||k==b)continue;','if(k==a||k==b||(side&&k0==k1))continue;')
    return s
def tune(src,conf=None):
    s=src
    for k,v in [('price',.71),('when',.747),('onset',.34),('fade',.05),('cap',1.0),('max',1.),('cut',.82),('target',2.09),('start',.018)]:
        expr=f'atof(envs("A_{k.upper()}","{v}"))' if conf is None else str(conf.get(k,v))
        term={'price':'initprice=0.71','when':'pEnd=0.747','onset':'origin=.34','fade':'fade=0.05','cap':'adj=clamp(adj+step,-1.8,1.0','max':'recovery=2.18','cut':'cutoff=.82','target':'factor=2.09','start':'pivot=.018'}[k]
        if k=='max':continue
        s=change(s,term,term.split('=')[0]+'='+expr if k!='cap' else 'adj=clamp(adj+step,-1.8,'+expr)
    return s
if __name__=='__main__':
    f=root/'bin/v42_study'
    (f/'fused.cpp').write_text(tune(contract(fast(geometry(base)))))
    (f/'tune.cpp').write_text(tune(base))
