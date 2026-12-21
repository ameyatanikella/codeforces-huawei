from pathlib import Path
source=Path(__file__).with_name('edge_cases.py').read_text()
source=source.replace('edges2','edge_extra').replace('72812917','1745289161').replace('[160,200,244,300]','[152,176,200,228,260,292,336,392]')
exec(source)
