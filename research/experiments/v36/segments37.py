"""Running totals for completed, prespecified batches. Separate from the final four-batch analysis."""
from matched37 import OUT,record,read_panel
from pairedc import report
from pathlib import Path
import json
group=json.loads(record('confirm37').read_text())
done=[q['tag']for q in group['panels'] if (OUT/'runs'/q['tag']/'checksums.json').is_file()]
for v in ['v36d','v36c','v27b']:
    report(done,v,['v37'],Path('../v37/matched'+str(len(done))+'_vs_'+v+'.csv'),65535)
