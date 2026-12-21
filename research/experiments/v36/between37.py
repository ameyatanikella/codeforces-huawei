"""Run a check at a boundary between two matched panels without overlapping them."""
import sys,os,subprocess,time
from pathlib import Path
from guard37 import reserve
from datetime import datetime,timezone
with reserve():
    D=Path(os.environ['D'])
    # The first panel was launched before the common guard existed.
    completed=D.parent/'cf_local'/'runs'/'confirm371'/'checksums.json'
    start=time.monotonic()
    while not completed.exists():
        if time.monotonic()-start>300:raise TimeoutError('First panel did not finish')
        time.sleep(1)
    print(datetime.now(timezone.utc),*sys.argv[1:],flush=True)
    raise SystemExit(subprocess.run(sys.argv[1:]).returncode)
