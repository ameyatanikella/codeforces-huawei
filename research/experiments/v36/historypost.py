from pathlib import Path
cmd=Path('runpost.py').read_text()
cmd=cmd.replace("dict(os.environ,ROUTE_TL=sec","dict(os.environ,HISTORY=str(root/'snapshots'/(k+'_'+r['arm']+'.err')),ROUTE_TL=sec")
cmd=cmd.replace("if r['arm']=='v27b' for a", "if r['arm'].startswith('snaps:') and int(r['file'].split('_N')[1])>=180 for a")
cmd=cmd.replace('round(sum(z[0]),5)','round(sum(z[0])*.25,5)')
exec(cmd)
