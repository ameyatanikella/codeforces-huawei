from pathlib import Path
p=Path('verify.cpp')
s=p.read_text().replace('    Move attempt;','    tick=1+timeoutR+run*128+it/16;\n    Move attempt;')
p.write_text(s)
p=Path('trace.py');s=p.read_text().replace("cfg=cfg.replace('s.invQG','a.invQG')", """cfg=cfg.replace('s.invQG','a.invQG')
cfg=re.sub(r'^ *const .*?;\\n','',cfg,flags=re.M)""");p.write_text(s)
