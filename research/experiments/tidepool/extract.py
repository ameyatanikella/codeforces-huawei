from inventory import *
import collections
fs=names+files
def src(p):
 t=tokens(p.read_text());return t
outdir=out/'downloads'
def align(a,b):
 # use neighboring tokens rather than rare identifier names as anchors
 def anchors(t):
  return [hash(tuple(t[i:i+6])) for i in range(len(t))]
 x=y=0;rec=[]
 for i,j,n in difflib.SequenceMatcher(None,anchors(a),anchors(b)).get_matching_blocks():
  if i>x or j>y:
   rec.append((' '.join(a[max(0,x-7):x]),' '.join(a[x:i]),' '.join(b[y:j]),' '.join(a[i:i+4])))
  x=i+n+5;y=j+n+5
 return rec
def review():
 base=src(names[0])
 for p in files:
  if p.stat().st_size<60000:continue
  t=src(p)
  rec=align(base,t)
  count=collections.Counter(t)-collections.Counter(base)
  print(p.name,len(rec),' '.join(z for z in count if z.isidentifier() and len(z)>2 and z not in base)[:158])
  (outdir/(p.stem+'.diff')).write_text('\n'.join('   '.join([a,'[-'+b+']','[+'+c+']',e]) for a,b,c,e in rec if len(b)+len(c)<12000))
if __name__=='__main__':review()
