from pathlib import Path
src=Path('research/experiments/v56/panel.py').read_text()
a=src.index('tag=sys.argv')
b=src.index('dest=Path')
src=src[:a]+'''tag="holdoutChannel";cases=sorted(Path('research/experiments/research_v20/bench_shadow_holdout').glob('shh_*.in'))
assert len(cases)==25
arms={'base':'holdChannel/v38_original','repeat':'holdChannel/v38_original','ctrl':'holdChannel/v36d','channel':'holdChannel/channel'}
'''+src[b:]
exec(src.replace("'ROUTE_TL':'2',","").replace("ThreadPoolExecutor(9)","ThreadPoolExecutor(6)").replace("timeout=8","timeout=14"))
