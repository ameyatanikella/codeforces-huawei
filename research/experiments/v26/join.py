from pathlib import Path
def read(n):return Path(n+'.md').read_text().strip()
s=read('overview')+'\n\n'+read('b_notes')+'\n\n'+read('second_time')+'\n\n'+read('confirm_notes')+'\n\n'+read('time')+'\n\n'+read('mirrors')+'\n\n'+read('evidence').split('\n\n',1)[1]+'\n\n'+read('target')+'\n'
s=s.replace("The two previous official rows were added to the score history as groups of 25 tests.","Both posted official runs were added to the score history as groups of 25 tests.")
Path('../../results/analyses/v26_analysis.md').write_text(s)
