import os,sys,subprocess as sp
from pathlib import Path
d=Path(__file__).parent
b=Path('bin/sparrow')
def source():
 prev=(d/'fit.cpp').read_text()
 h=prev[:prev.index('struct Point{')]
 h+='struct Point{float keep,win,legal,miss,spent,levels,delta,rawF,links,output;float x[48];};\n'
 h+=prev[prev.index('double dot('):prev.index('vector<Point>training,testing;')]
 (b/'quill_fit.cpp').write_text(h+(d/'quill_fit_body.inc').read_text())
def collect():
 for g in ['C','L']:
  def files(k):
   rows=sorted((b/('quill'+k)).glob('*_quill.samples'))
   assert len(rows)==25,(k,len(rows))
   return rows
  args=[b/'quill_fit',*files(g),'--',*files('L'if g=='C'else 'C')]
  with (d/('quill'+g+'.dat')).open('x')as f:sp.run(args,check=True,stdout=f)
if __name__=='__main__':
 if 'collect'in sys.argv:collect()
 else:source()
