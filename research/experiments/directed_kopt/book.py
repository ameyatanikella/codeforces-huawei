from common import *
from external import analyze
from spoonlink import fp,t,s
r=s.replace('Z E vp;','Z I vp;').replace('vp=Zn Zl','vp=0; Zl').replace('uy=z5&&!vp;','uy=z5>=2&&vp<2;').replace('if(ph.b&&!vp){vp=true;','if(ph.b&&z5>=2&&vp<2){++vp;')
assert fp(r)==(64343,127364154,4085483848)
dual=s.replace('qf<2.5&&Zp<k4)mv(s,k4,xq,qf==1.?1.5:2.5)','qf<12.0&&Zp<k4)mv(s,k4,xq,qf<1.2?1.5:qf*2.2)').replace('Y y6.n)y6.mv(kh,J TL*.945,tm+TL*0.05));p5();','Y y6.n){y6.mv(kh,J TL*.940,tm+TL*0.03));if(Zp<TL*.945){qc dw;c6(kh,dw,0);y6.mv(kh,J TL*.948,Zp+TL*0.03));c6(kh,dw,0);kh=xf.p.empty()?kh:xf;}}p5();')
assert fp(dual)==(64440,553086892,468490214)
def log(raw):
 idx,shown,*rows=raw.split()
 y={'403039428':dual,'403038424':r,'403037804':r,'403035776':t,'403036636':t.replace('#define Yj else if(\n','#define Yj else if( \n')}[idx]
 if idx=='403036636':assert fp(y)==(64399,1100904651,3940503651)
 p=write('judge'+idx,y+'\n')
 analyze(raw)
 refs=k/'external.tsv'
 if refs.exists()and idx in refs.read_text():return
 fields=[x.split(',')for x in rows]
 label=('spoonbill_flip_' if idx=='403039428' else 'spoonbill_retry_' if idx in ['403037804','403038424'] else 'spoonbill_group_')+idx+'_g23'
 ledger=Path('research/results/official_results.csv')
 groups={}
 for v in csv.DictReader(ledger.open()):groups.setdefault(v['version'],[]).append(v['points'])
 if not any(a==[x[-1]for x in fields]for a in groups.values()):
  assert label not in groups
  with ledger.open('a',newline='')as o:csv.writer(o).writerows([[label,*x]for x in fields])
 with refs.open('a')as o:print(idx,label,shown,digest(p),sep='\t',file=o)
if __name__=='__main__':log(sys.stdin.read())
