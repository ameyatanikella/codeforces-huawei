from pathlib import Path
s=Path('default.py').read_text()
s=s.replace("src=Path(\"../research_v20/bench_shadow_holdout\")","src=base").replace("arms=['v20','v27b','v33']","arms=['v27b','v33b','v33c']").replace("sorted(src.glob('*.in'))","sorted(src.glob('proxy[45]/*.in'))").replace('assert len(paths)==25','assert len(paths)==50').replace('orders','external').replace('standard.csv','external.csv').replace('len(rows)==75','len(rows)==150').replace("min(6,int(os.environ.get('WORKERS','6')))","min(8,int(os.environ.get('WORKERS','8')))")
Path('external.py').write_text(s)
