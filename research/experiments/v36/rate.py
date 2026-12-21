from pathlib import Path
import statistics as st,os,sys
def rate(name):
 fields=[]
 for t in sorted((Path(os.environ['D'])/name).glob('*_stages.err'),key=lambda p:p.stat().st_mtime):
  if '_N' not in str(t)or int(t.name.split('_N')[1].split('_')[0])<200:continue
  for s in t.read_text().splitlines():
   if s.startswith('LOOP '):
    v=s.split();fields.append(int(v[1])/float(v[-1])/1.e6)
 return fields
if __name__=='__main__':
 for name in sys.argv[1:]:
  a=rate(name)
  if a:print(name,len(a),'M it/s',round(st.mean(a),2),'per ten',*[round(st.mean(a[i:i+10]),1)for i in range(0,len(a),10)])
