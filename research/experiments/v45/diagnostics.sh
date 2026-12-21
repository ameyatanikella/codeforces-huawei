set -eu
D=research/experiments/v45
R=research/results/v45
B=bin/v45_study
bash "$D/oracle.sh" release_readable >"$R/oracle_release.log" 2>"$B/release_oracle.err" &
a=$!
python3 "$D/prediction.py" >"$R/predict.log" 2>"$B/prediction.err"
wait "$a"
cat "$R"/{oracle_release,predict}.log
