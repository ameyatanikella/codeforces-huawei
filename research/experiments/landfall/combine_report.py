from pathlib import Path
p=Path(__file__).parent
f=p/'readout.py'
s=f.read_text().replace("['eddy','frost','rime','fjord','canal','tidal']","['eddy','frost','rime','fjord','canal','tidal','estuary']")
s=s.replace("The baseline, the highest new preliminary score and the latest positive\nsubmission were frozen for a separate four-seed check on 100 fresh","Tempo, Eddy and Tidal were frozen after the first five submissions\nfor a separate four-seed check on 100 fresh")
s=s.replace("Each comparison pairs every instance across four solver seeds using an\nequal 1.7 process CPU seconds.","The development comparisons below pair every instance across four solver\nseeds using an equal 1.7 process CPU seconds.")
s+=r"""
if file('coast_stats'):
 a=rows('coast_stats')
 print('''
Combined budget and repair trial
--------------------------------
Estuary combines the two changes to Tempo made in Eddy and Tidal.
They differ from the original at two places in anneal(). No weights
or thresholds were changed. This test uses another 100 cases of four
independent draws per family and four fresh solver seeds. Each solver
received 1.7 seconds of process CPU. The changes below are relative
to Tempo. See coast_stats.csv, coast_deltas.csv and coast100.json.
''')
 print(table([[r['variant'],*['%+.5f'%float(r[k])for k in ('delta25','delta_worst25','53431','267851','510817','836357','lo95','hi95')],r['wins']+' / '+r['losses']]for r in a[1:]],['Source','Mean','Worst','53431','267851','510817','836357','Low','High','W / L']))
 if (p/'estuary_note.txt').exists():print('\n'+(p/'estuary_note.txt').read_text())
"""
f.write_text(s)
