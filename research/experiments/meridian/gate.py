"""Keep compiles and full preflight checks outside of measured intervals."""
from contextlib import contextmanager
from pathlib import Path
import fcntl,sys,subprocess
D=Path(__file__).parent
@contextmanager
def hold(exclusive=True):
 how=fcntl.LOCK_EX if exclusive else fcntl.LOCK_SH
 with (D/'measured.lock').open('a') as measured:
  with (D/'line.lock').open('a')as line:
   fcntl.flock(line,how)
   fcntl.flock(measured,how)
  yield
if __name__=='__main__':
 with hold():sys.exit(subprocess.call(sys.argv[1:]))
