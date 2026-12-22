set -eu
D=research/experiments/v45
R=research/results/v45
B=bin/v45_study
python3 "$D/lattice.py"
python3 "$D/partition.py"
g++ -O1 -std=c++23 -fsanitize=address,undefined -fno-sanitize-recover=all -DSOLVER="\"$PWD/research/sources/former_names/solver_v38_original.cpp\"" "$D/partCheck.cpp" -o "$B/checkPart" &
x=$!
bash "$D/compile.sh" laws part 2>"$B/replays.err" 
wait "$x"
"$B/checkPart" > "$R/partCheck.log"
python3 "$D/lawtest.py" > "$R/laws.log"
python3 "$D/partReplay.py" > "$R/partReplay.log"
cat "$R"/{partCheck,laws,partReplay}.log
