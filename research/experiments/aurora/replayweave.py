from pathlib import Path
src=Path(__file__).with_name('recheck.py').read_text()
exec(src.replace("d/'same'","d/'loom'").replace('windows.csv','weave.csv').replace('verified','attempts'))
