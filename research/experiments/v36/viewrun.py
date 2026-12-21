from pathlib import Path
s=Path('runpost.py').read_text()
s=s.replace("dict(os.environ,ROUTE_TL=sec","dict(os.environ,BATCHFILE=str(root/group/(k+'_'+r['arm']+'.bin')),ROUTE_TL=sec")
s=s.replace("if r['arm']=='v27b' for a", "if r['arm'].startswith('trellis:') and int(r['file'].split('_N')[1])>=180 for a")
s=s.replace("a=root/group/(k+'_'+r['arm']+'.out')","a=root/'ranks1'/(k+'_trellis:ROWS=1680.out')")
s=s.replace('round(sum(z[0]),5)','round(sum(z[0])*.25,5)')
exec(s)
