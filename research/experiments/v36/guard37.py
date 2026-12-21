"""Serialize v37 timed batches and compiler checks on a common host."""
import fcntl,os,sys
from contextlib import contextmanager
from pathlib import Path
@contextmanager
def reserve():
    with (Path(os.environ['D'])/'v37.exclusive').open('a') as f:
        fcntl.flock(f,fcntl.LOCK_EX)
        try:yield
        finally:fcntl.flock(f,fcntl.LOCK_UN)
if __name__=='__main__':
    import subprocess
    with reserve():
        raise SystemExit(subprocess.run(sys.argv[1:]).returncode)
