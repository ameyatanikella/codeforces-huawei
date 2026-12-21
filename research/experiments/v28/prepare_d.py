from pathlib import Path
import re
for a in ('verify_c.cpp','trace_c.py','oracle_c.py','validation_c.sh','default_c.py','verify_c.py','paired_c.py','final_c.sh','holdout.py','verify_final.py','holdout.sh'):
 s=Path(a).read_text()
 s=re.sub(r'\b(verify|trace|pack|check|oracle|assembly|compact|release|instrumented|smoke|default|paired|standard|orders|terms|validation|final)_c\b',r'\1_d',s).replace('v28c','v28d')
 if a.startswith(('holdout','verify_final')):
  s=s.replace("['v27b','v28','v28b','v28d']","['v27b','v28d']").replace("holdout.csv","held_d.csv").replace("orders_final","held_d").replace('len(rows)==100','len(rows)==50').replace('len(r)==100','len(r)==50').replace('100 holdout','50 holdout').replace('holdout_stats.log','held_d.log').replace('holdout.py','held_d.py').replace('verify_final.py','verify_dheld.py')
 new={'holdout.py':'held_d.py','verify_final.py':'verify_dheld.py','holdout.sh':'held_d.sh'}.get(a,a.replace('_c.','_d.'))
 s=s.replace('release_b.cpp release_d.cpp','release.cpp release_d.cpp').replace('288907','289021')
 Path(new).write_text(s)
