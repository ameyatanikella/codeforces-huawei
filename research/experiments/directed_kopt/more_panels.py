"""Only the main interpreter may launch the parallel generator on macOS."""
from balanced import build,g
def batches():
 for num in range(44,55):
  d=g/('balance'+str(num))
  if (d/'manifest.json').exists():continue
  if d.exists():
   assert not any(p.is_file()for p in d.rglob('*'))
   d.rename(g/(d.name+'_interrupted'))
  build([num])
if __name__=='__main__':batches()
