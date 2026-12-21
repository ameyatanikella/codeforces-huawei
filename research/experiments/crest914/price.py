from pathlib import Path
s=Path('bin/crest914/tilt.cpp').read_text().replace(' int adjust0=atoi(envs("MODE","1"));','').replace('adjust0==1?.55:adjust0==2?1.3:adjust0==3?.22:.85','.55').replace('(adjust0==3?.48:.72)','.72')
s=s.replace('factor=2.09,initprice=0.71,pEnd=0.747;', 'factor=2.09;')
Path('bin/crest914/price914.cpp').write_text(s)
