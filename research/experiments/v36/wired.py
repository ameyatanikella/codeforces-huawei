from pathlib import Path
p=Path("runpost.py").read_text().replace("root/group/(k+'_'+r['arm']+'.out')","root/group/(k+'_'+r['arm']+'.bin')").replace("r['arm']=='v27b'","r['arm'].startswith('fabric:') and int(r['file'].split('_N')[-1])>=50")
exec(p)
