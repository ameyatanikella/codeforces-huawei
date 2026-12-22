"""Rebuild a standalone paired score viewer from verified official records."""
from both import *
from datetime import datetime,timezone
import json,os
def build():
 rows=obs();items=[]
 latest=(d/'runs.tsv').read_text().splitlines()[-1].split()[1]
 for key,(sid,score,points)in rows.items():
  assert len(points)==25 and min(points)>0 and key.replace('_','').isalnum() and sid.isdigit()
  items.append([key,int(sid),str(score),points])
 items.sort(key=lambda z:-int(z[1]))
 payload=json.dumps([latest,items],separators=(',',':'))
 tpl=(d/'dualbook_template.html').read_text()
 out=tpl.replace('BOOKDATA',payload).replace('BOOKUTC',datetime.now(timezone.utc).strftime('%d %b %Y · %H%M UTC'))
 assert 'BOOKDATA' not in out and payload in out
 dst=d/'dualbook.html'
 tmp=dst.with_suffix('.html.part')
 with tmp.open('x')as fh:fh.write(out)
 os.replace(tmp,dst)
 print(len(rows),'receipts including Kagu repeat, latest',latest)
if __name__=='__main__':build()
