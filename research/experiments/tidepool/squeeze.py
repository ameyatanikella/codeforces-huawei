"""Minify solver identifiers only. Check that the mapping round-trips."""
from pathlib import Path
import sys,os,re
file=Path('research/experiments/v36/packseq.py')
env=dict(__file__=str(file),__name__='packseq')
exec(compile(file.read_text(),str(file),'exec'),env)
def shrink(src,dest):
 s=Path(src).read_text()
 ids=['WindowPenalty','Survival','State','LinkHistory','Trellis','junction','invQG','PREFN','tableQ','feasibleBlock','fraction','pressure','deadline','shortlist','activeP','deltaF','multipliers','slotPrices','alternatives','coins','merit','scoreF','elapsed','fullCost','mirrored','updateCoalitions','refreshBad','keepG','total','credit','extension','weightR','limitR','pruneR','retried','invK','pivotRng','fraction','coalFwd','coalBwd','distance','estimateT0','prevDepth','offerBest','edgeScale','archStart','archEvery','feasibleMove','fourPrec','fourFeas','precedenceBlock','warm','trust','wobble','weight','nextMerge','prepareIncoming','Window','tick','soft','invT','gain','feasibleSamples','recent','accepted','price','multiplier','initprice','validOrder','theta','passed','mainPass','maxRowS','data0','pred','succ','rebuild','numerator','flow','shortlist','solver','initialExtraPrice','firstSucc','lastPred','dlogqFast','repairToward','netEdgeTotal','slotPrices','scheduleBy','ranked','preferred','coverage','unit','chainStep','raw','scal','advanceRoute','netStrength','active','setPrice']
 ids=[k for k in dict.fromkeys(ids)if re.search(r'\b'+k+r'\b',s)]
 ids=[k for k in ids if k not in ('distance','total','unit','advanceRoute','Window','solver')]
 gen=iter(a+b for a in 'qzxjkvp'for b in 'abcdefghijklmnopqrstuvwxyz'if not re.search(r'\b'+a+b+r'\b',s))
 tab={k:next(gen)for k in ids}
 def sub(a,t):
  return re.sub(r'"(?:[^"\\]|\\.)*"|\b[A-Za-z_]\w*\b',lambda m:t.get(m[0],m[0]),a)
 y=sub(s,tab)
 assert sub(y,{v:k for k,v in tab.items()})==s
 z=env['solve'](y,64980)
 assert env['cr'](z)<=65536
 Path(dest).write_text(z)
if __name__=='__main__':shrink(*sys.argv[1:])
