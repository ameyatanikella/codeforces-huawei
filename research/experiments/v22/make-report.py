from pathlib import Path
sections=['reporthead','selection','table','decision','methods','research']
def clean(s):
 return s.strip().replace('the previous iteration','v21').replace('The bound covered all 200 measured','The bound covered all 200 first-set').replace('80 optima too.','80 optima too.').replace('All 675 timed orders','All 675 orders from the first fresh set and default comparison')
s='\n\n'.join(clean(Path(k+'.md').read_text()) for k in sections)+'\n'
Path('../../results/analyses/v22_analysis.md').write_text(s)
