from pathlib import Path
p=Path("runpost.py").read_text().replace("root/group/(k+'_'+r['arm']+'.out')","root/group/(k+'_'+r['arm']+'.bin')").replace("r['arm']=='v27b'","r['arm'].startswith('trellis:') and int(r['file'].split('_N')[-1])>=50 and r['file'].split('_')[0] in os.environ.get('ONLY','study0,study1,study2,study3').split(',')")
exec(p)
