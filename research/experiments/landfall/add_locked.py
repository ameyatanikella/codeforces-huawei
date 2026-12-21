from pathlib import Path
p=Path(__file__).parent
f=p/'readout.py'
s=f.read_text()
a='''def locked():
 if not file('bay_stats'):return ''
 rs=rows('bay_stats')
 data=[[r['variant'],*['%+.5f'%float(r[k])for k in ('delta25','delta_worst25','91711','160823','425699','931423','lo95','hi95')],r['wins']+' / '+r['losses']]for r in rs[1:]]
 total=sum(int(r['legal'])for r in rows('coverage'))
 return """Independent validation after submission
---------------------------------------
The baseline, the highest new preliminary score and the latest positive
submission were frozen for a separate four-seed check on 100 fresh
instances. The four instances in each family use the same modeled size.
All three versions received 2.0 process CPU seconds per input with
seeds different from development. Figures are paired changes from
Tempo on the equivalent 25-case scale. Worst compares each solver's
minimum per instance. The final columns count family wins and losses.

"""+table(data,['Source','Mean','Worst','91711','160823','425699','931423','Low','High','W / L'])+"""

The independent validator checked all 1,200 outputs, including their
token bill and objective. The model approximates hidden families and
cannot predict the actual final standings. See bay_stats.csv and
bay_deltas.csv. The recorded runs in coverage.csv include these held-out
checks. They total """+f"{total:,}"+""" legal outputs. See releases.csv for exact
submitted sources, file hashes, scores and links.

"""
'''
s=s.replace("def comparison():",a+"def comparison():")
s=s.replace("Method\n------","'''+locked()+'''Method\n------")
f.write_text(s)
