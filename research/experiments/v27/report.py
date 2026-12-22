from pathlib import Path
pieces=['headline','speednotes','fastresults','results','changes','notes','greedy','joint','joint_results','remaining','methods']
out='\n\n'.join(Path(f+'.md').read_text().strip() for f in pieces)+'\n'
assert not any(c in out for c in ['TODO','??','TBD'])
Path('../../results/analyses/v27_analysis.md').write_text(out)
print(len(out.split()),'words')
