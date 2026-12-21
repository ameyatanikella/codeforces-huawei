set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/gradient_holdout.py evaluate > "$B"/gradient_holdout.dat
python3 "$D"/gradient_results.py gradientX gradientI gradientH > "$B"/gradient_reserve.dat
python3 "$D"/gradient_conditional.py > "$B"/gradient_choice.dat
python3 "$D"/gradient_results.py gradientC gradientL gradientB gradientX gradientI gradientH > "$B"/gradient_full.dat
python3 "$D"/paired.py gradientC gradientL gradientB gradientX gradientI gradientH > "$B"/gradient_control.dat
cat "$B"/gradient_holdout.dat "$B"/gradient_choice.dat "$B"/gradient_reserve.dat "$B"/gradient_full.dat "$B"/gradient_control.dat > "$D"/gradient_report.txt
