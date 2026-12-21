"""Check the prespecified negative control with the same fresh panels.
When omitting it recompute ranks over the other entries. Include simple
leave-one-out correlations where only the correlation changes."""
from predict import *
def rows(start,end,tags,omit):
 o=order0();keys=list(o)[start:end]
 assert len(keys)==end-start and omit in keys
 cells={(t,c):r for t in tags for c,r in panel(t,keys).items()}
 assert len(cells)==25*len(tags)and all(set(r)==set(keys)for r in cells.values())
 data=raw(cells,keys)
 names=[k for k in keys if k!=omit]; reduced=raw(cells,names)
 for col in ('score','rank','lower bill','lower risk','quality','wall time'):
  u=data[col];p=reduced[col]
  full=corrs(u,[o[k]for k in keys])
  fixed=corrs([v for k,v in zip(keys,u)if k!=omit],[o[k]for k in names])
  partial=corrs(p,[o[k]for k in names])
  yield dict(signal=col,full=full[0],pairs=full[5],fixed=fixed[0],recomputed=partial[0],remaining=partial[5],rank=partial[1])
def display():
 p=d/'omitSwan99.csv'
 if not p.is_file():return ''
 a=list(csv.DictReader(p.open()))
 assert len(a)==6
 cells=[]
 for r in a:
  cells.append('<tr><td>'+r['signal'].capitalize()+'</td><td>%+.3f</td><td>%s</td><td>%+.3f</td><td>%s</td></tr>'%(float(r['full']),r['pairs'],float(r['recomputed']),r['remaining']))
 return '''<section class="panel" style="margin-bottom:16px"><h2>How much does one unusually weak version matter?</h2>
<p>We marked Swan as a negative control after a short local run, before reading its official score. Each of versions 76 through 99 ran on the same 50 fresh cases. The second group omits Swan and recomputes the local rankings. Each fraction counts pairs that the local measure ordered correctly, excluding ties.</p>
<div style="overflow-x:auto"><table style="min-width:620px"><thead><tr><th>Local measure</th><th>All 24, Pearson r</th><th>Pairs</th><th>Other 23, Pearson r</th><th>Pairs</th></tr></thead><tbody>'''+''.join(cells)+'</tbody></table></div></section>'
if __name__=='__main__':
 t=list(rows(75,99,['coveB','coveS'],'swan'))
 p=d/'omitSwan99.csv'
 with p.open('w')as f:
  w=csv.DictWriter(f,fieldnames=list(t[0]));w.writeheader();w.writerows(t)
 for r in t:print(r['signal'],'%+.3f'%r['full'],r['pairs'],'%+.3f'%r['recomputed'],r['remaining'])
