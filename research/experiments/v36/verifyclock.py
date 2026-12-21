from pathlib import Path
import os,sys
sys.argv=['verifyruns.py','graphclock']
os.environ['STRICT']='0'
exec(Path('verifyruns.py').read_text().replace("assert {'v20','v27b'}<=arms","assert arms=={'coldv20','coldv27b','coldv36','coldcountgraph'}"))
