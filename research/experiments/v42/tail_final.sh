set -eu
D=research/experiments/v42
B=bin/v42_study
R=research/results/v42
python3 "$D"/panel.py tailfresh "$B"/tailfresh 2.0 8 4 v38_original v36d tail v38_original:ROUTE_TL=2.0 v38 tailtrace
python3 "$D"/report.py tailfresh >"$R"/tailfresh.log
python3 "$D"/trace.py tailfresh >>"$R"/tailfresh.log
cat "$R"/tailfresh.log
python3 "$D"/panel.py tailshadow research/experiments/research_v20/bench_shadow_holdout default 8 0 v38_original v36d tail v38_original:ROUTE_RNG=12345 v38 tailtrace
python3 "$D"/report.py tailshadow >"$R"/tailshadow.log
python3 "$D"/trace.py tailshadow >>"$R"/tailshadow.log
cat "$R"/tailshadow.log
