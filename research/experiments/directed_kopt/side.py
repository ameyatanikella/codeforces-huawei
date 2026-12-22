from book import *
def consider(idx,name,v,target,raw):
 assert fp(v)==target,fp(v)
 p=write('judge'+idx,v+'\n')
 if not raw:return
 u,shown,*rows=raw.split();assert u==idx
 analyze(raw)
 refs=k/'external.tsv'
 if refs.exists()and idx in refs.read_text():return
 fields=[x.split(',')for x in rows]
 label='spoonbill_'+name+'_'+idx+'_g23'
 ledger=Path('research/results/official_results.csv')
 groups={}
 for v in csv.DictReader(ledger.open()):groups.setdefault(v['version'],[]).append(v['points'])
 if not any(a==[x[-1]for x in fields]for a in groups.values()):
  assert label not in groups
  with ledger.open('a',newline='')as o:csv.writer(o).writerows([[label,*x]for x in fields])
 with refs.open('a')as o:print(idx,label,shown,digest(p),sep='\t',file=o)
def rebuild(a,changes):
 for i,j,c in reversed(changes):a=a[:i]+c+a[j:]
 return a
csr=rebuild(s,[
(11217,11218,'''
Z int16_t csr_e[2][260000]; Z I csr_o[2][506]; Z I csr_r=0;
Z K build_csr(){
  I p0=0,p1=0;
  X Zx{csr_o[0][u]=p0;X v:xz[u])csr_e[0][p0++]=(int16_t)v;csr_o[1][u]=p1;X v:zx[u])csr_e[1][p1++]=(int16_t)v;}
  csr_o[0][N]=p0; csr_o[1][N]=p1; csr_r=0;
}
Z'''),
(11266,11386,'U I*q2=s.q2.data(),*rp=R.data();if(cg<=ch){U I*oo=csr_o[csr_r];U int16_t*oe=csr_e[csr_r];X k=a;k<b;++k){I u=rp[k],e0=oo[u],e1=oo[u+1];X e=e0;e<e1;++e){I q=q2[oe[e]];if(q>=b&&q<=c)G}}}else{U I*io=csr_o[csr_r^1];U int16_t*ie=csr_e[csr_r^1];X k=b;k<=c;++k){I u=rp[k],e0=io[u],e1=io[u+1];X e=e0;e<e1;++e){I q=q2[ie[e]];if(q>=a&&q<b)G}'),
(12257,12316,'U I*q2=s.q2.data();U I*oo=csr_o[csr_r],*io=csr_o[csr_r^1];U int16_t*oe=csr_e[csr_r],*ie=csr_e[csr_r^1];X e=oo[x];e<oo[x+1];++e){I q=q2[oe[e]];if(q>p1&&q<=p2)G}X e=io[y];e<io[y+1];++e){I q=q2[ie[e]];if('),
(17188,17296,'U I*q2=s.q2.data(),*rp=R.data();U I*oo=csr_o[csr_r],*io=csr_o[csr_r^1];U int16_t*oe=csr_e[csr_r],*ie=csr_e[csr_r^1];X k=a;k<b;++k){I u=rp[k];X e=oo[u];e<oo[u+1];++e){I q=q2[oe[e]];if(q>=b&&q<d)G}}X k=c;k<d;++k){I u=rp[k];X e=io[u];e<io[u+1];++e){I q=q2[ie[e]];if(q>=b&&q<c)G}}'),
(39324,39325,'csr_r^=1;s'),(62626,62627,'build_csr();Z')])
if __name__=='__main__':consider('403040541','csr',csr,(65124,1320876493,2340940887),sys.stdin.read().strip())
