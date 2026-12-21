from pathlib import Path
q=Path('bench.py').read_text()
exec(q.replace('for x in paths:\n  order=arms', '''for x in paths:
  with x.open()as f:
   n=int(next(f).split()[0])
   if n<180:continue
   for _ in range(3*n):next(f)
   e=int(next(f))
   if not e:continue
  order=arms'''))
