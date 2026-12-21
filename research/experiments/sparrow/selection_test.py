"""Exact one-sided within-trio null distribution for the single
primary rule. Scale by six to compare all tied choices exactly."""
from firstlook import *
from collections import Counter
from itertools import combinations
from html import escape
def analyze(start,stop):
 order=order0()
 dist=Counter({0:1})
 chosen=0
 data=[]
 for j in range(start,stop):
  t=rows[j].split()[0]
  keys=list(order)[51+3*j:54+3*j]
  assert len(keys)==3
  y=[round(1000*order[k])for k in keys]
  u=votes(keys,[t])[1]['rank'];n=len(u)
  a=sum(y[i]for i in u)*(6//n)-2*sum(y)
  chosen+=a
  new=Counter()
  for g in combinations(y,n):
   delta=sum(g)*(6//n)-2*sum(y)
   for m,l in dist.items():new[m+delta]+=l
  dist=new
  winners=[k for k in range(3)if y[k]==max(y)]
  data.append((j,t,[keys[i]for i in u],[keys[i]for i in winners],a/6000,st.mean(i in winners for i in u),max(y)/1000-st.mean(y)/1000))
 assert abs(sum(k*v for k,v in dist.items()))<1 and chosen in dist
 h=sum(v for k,v in dist.items()if k>=chosen);tot=sum(dist.values())
 lifts=[x[4]for x in data];n=len(lifts)
 return data,(st.mean(lifts),st.stdev(lifts)/n**.5 if n>1 else None,sum(r[5]for r in data),h,tot,h/tot,st.mean(r[6]for r in data))
def display():
 idx={r[1]:r[0]for r in (s.split()for s in (d/'runs.tsv').read_text().splitlines())}
 n=min(22,len(rows),(len(idx)-51)//3)
 if n<11:return ''
 out=['''<section class="panel" id="first25" style="margin-bottom:16px"><h2>Can local rankings pick the stronger program?</h2>
<p>For each group of three submissions, rank the programs on each of the first 25 local cases they shared. Select the best average rank and measure its Codeforces lead over a random choice from the same group. A tie splits credit equally. The first 11 groups suggested this rule after a comparison of 15 measures. The next 11 groups test the rule on new programs.</p>
<div style="overflow-x:auto"><table style="min-width:585px"><thead><tr><th>Group</th><th>Local choice</th><th>Judge winner</th><th>Lead over random</th><th>Best possible</th></tr></thead><tbody>''']
 def link(l):
  return ' / '.join(f'<a target="_blank" rel="noreferrer" href="https://codeforces.com/contest/2291/submission/{idx[k]}">{escape(k.capitalize())}</a>'for k in l)
 for group,a,b in [('Exploratory',0,11),('New programs',11,n)]:
  if a>=b:continue
  data,(lift,sd,w,h,tot,p,maxlift)=analyze(a,b)
  for j,t,choice,best,v,s,u in data:
   color='#e3f2e9'if v>0 else '#fae8de'if v<0 else 'transparent'
   out.append(f'<tr><td>{52+j*3}–{54+j*3} · {escape(t)}</td><td>{link(choice)}</td><td>{link(best)}</td><td style="background:{color}">{v:+.3f}</td><td>{u:+.3f}</td></tr>')
  cases='group' if b-a==1 else 'groups'
  hits='winner' if w==1 else 'winners'
  out.append(f'<tr style="font-weight:bold;background:#e7efed"><td>{group}</td><td>{b-a} {cases}</td><td>{w:g} {hits}</td><td>{lift:+.4f} mean</td><td>{maxlift:+.4f} mean</td></tr>')
 out.append('</tbody></table></div><p style="margin:13px 0 0">')
 out.append('In the first 11 groups the chance of seeing a lead this large from the strongest of 15 measures was about 33% under random ordering. ')
 if n>11:
  out.append(f'The new sample covers {n-11} of 11 planned groups. ')
  if n<22:out.append('Only the completed sample will count for the planned test. ')
  else:out.append(f'If judge labels were interchangeable in each group, {h:,} of {tot:,} assignments would match or beat the measured lead (one-sided p = {p:.4g}). ')
 out.append('Each program has one scored run. These estimates include timing variation.</p></section>')
 return ''.join(out)
if __name__=='__main__':
 data,stats=analyze(*map(int,sys.argv[1:]))
 for j,t,u,v,g,w,b in data:print(j+1,t,'+'.join(u),'+'.join(v),'%+.4f %+.4f'%(g,b))
 print('lift, SE, winners, tail, total, p, possible',*stats)
