set -eu
python3 candidate.py
python3 make_submit.py gap_experiment.cpp gap_compact.cpp --dedent --compact
clang++ -std=c++20 -Wall -Wextra -O3 gap_compact.cpp -o smoke
clang++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all gap_experiment.cpp -o san
for bin in smoke san; do
for f in smoke_inputs/ex/*.in dev/fp/f[abcd]_0.in dev/hard/h0[0125]a*.in smoke_inputs/tests/*.in; do
  ROUTE_TL=.35 ./$bin < "$f" > smoke.out
  ./score "$f" smoke.out > smoke.score
  grep -q 'valid: yes' smoke.score
  echo "$bin $f $(tail -1 smoke.score)"
done
done
