from pathlib import Path
src=Path('research/experiments/v56/panel.py').read_text()
a=src.index('tag=sys.argv')
b=src.index('dest=Path')
src=src[:a]+'''tag="holdout90";cases=sorted(Path('research/experiments/research_v20/bench_shadow_holdout').glob('shh_*.in'))
assert len(cases)==25
arms={'base':'hold90/v38_original','repeat':'hold90/v38_original','ctrl':'hold90/v36d','adaptive':'hold90/v90'}
'''+src[b:]
exec(src.replace("'ROUTE_TL':'2',","").replace("ThreadPoolExecutor(9)","ThreadPoolExecutor(6)").replace("timeout=8","timeout=14"))
