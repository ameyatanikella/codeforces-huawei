"""Use more unused two-letter tokens, validating the expanded source."""
from pathlib import Path
import sys,os
file=Path('research/experiments/v36/packseq.py')
s=file.read_text().replace('ZYXVUWQJKHLTBCPGF','ZYXVUWQJKHLTBCPGFRDASOENIM')
exec(compile(s,str(file),'exec'),dict(__file__=str(file),__name__='__main__'))
